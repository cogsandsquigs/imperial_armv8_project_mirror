#include "common/map.h"
#include "common/utils.h"

#include <stdlib.h>
#include <string.h>

typedef struct map_node map_node_t;

typedef struct map_node {
    char* key;
    void* value;
    map_node_t* left;
    map_node_t* right;
    int depth;
} map_node_t;

void new_map(void (*deallocator)(void*), map_t* map) {
    map->root              = nullptr;
    map->value_deallocator = deallocator;
}

static map_node_t* allocate_map_node(char* const key, void* const value) {
    map_node_t* node = malloc(sizeof(map_node_t));
    node->key        = key;
    node->value      = value;
    node->left       = nullptr;
    node->right      = nullptr;
    node->depth      = 0;

    return node;
}

static void free_map_node(map_node_t* node, void (*deallocator)(void*)) {
    free(node->key);
    if (deallocator) {
        deallocator(node->value);
    } else {
        free(node->value);
    }
    if (node->left != nullptr) {
        free_map_node(node->left, deallocator);
    }
    if (node->right != nullptr) {
        free_map_node(node->right, deallocator);
    }
    free(node);
}

void free_map(map_t map) {
    if (map.root != nullptr) {
        free_map_node(map.root, map.value_deallocator);
    }
}

static map_node_t*
map_insert_node(map_node_t* node, char* const key, void* const value) {
    if (node == nullptr) {
        return allocate_map_node(key, value);
    }
    const int cmp_res = strcmp(node->key, key);
    if (cmp_res == 0) {
        free(node->value);
        node->value = value;
    } else {
        map_node_t** target = (cmp_res < 0) ? &node->left : &node->right;
        *target             = map_insert_node(*target, key, value);
        if ((*target)->depth + 1 > node->depth) {
            node->depth = (*target)->depth + 1;
        }
    }
    return node;
}

void map_insert(map_t* map, char* const key, void* const value) {
    map->root = map_insert_node(map->root, key, value);
}

static map_node_t* map_find_node(map_node_t* node, const char* const key) {
    if (node == nullptr) {
        return nullptr;
    }
    const int cmp_res = strcmp(node->key, key);
    if (cmp_res == 0) {
        return node;
    }
    if (cmp_res < 0) {
        return map_find_node(node->left, key);
    }
    return map_find_node(node->right, key);
}

void* map_find(map_t map, const char* const key) {
    map_node_t* res = map_find_node(map.root, key);
    if (res) {
        return res->value;
    }
    return res;
}

void* map_delete_node(map_node_t** node_addr, const char* key) {
    map_node_t* node = *node_addr;
    if (node == nullptr) {
        return nullptr;
    }
    int cmp_res     = strcmp(node->key, key);
    int left_score  = (node->left == nullptr) ? 0 : node->left->depth;
    int right_score = (node->right == nullptr) ? 0 : node->right->depth;
    if (cmp_res != 0) {
        void* res = map_delete_node(
            (cmp_res < 0) ? &(node->left) : &(node->right), key
        );
        if (res == nullptr) {
            return nullptr;
        }
        node->depth = max(left_score, right_score) + 1;
        return res;
    }
    free(node->key);
    void* res                   = node->value;
    int is_left_promoting       = (left_score > right_score);
    map_node_t* needs_inserting = is_left_promoting ? node->right : node->left;
    *node_addr                  = is_left_promoting ? node->left : node->right;
    node                        = *node_addr;
    if (needs_inserting == nullptr) {
        return res;
    }

    // if we promoted the left, then the entire right tree is bigger than
    // everything on the left, so we find the rightmost open slot and vice versa
    // for right
    map_node_t** candidate = node_addr;
    while (*candidate != nullptr) {
        candidate =
            is_left_promoting ? &((*candidate)->right) : &((*candidate)->left);
    }
    *candidate = needs_inserting;

    return res;
}

void* map_delete(map_t* map, const char* key) {
    return map_delete_node(&(map->root), key);
}
