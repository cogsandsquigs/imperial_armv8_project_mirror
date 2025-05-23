#include "common/map.h"

#include <stdlib.h>
#include <string.h>

static map_node_t* allocate_map_node(char* const key, void* const value) {
    map_node_t* node = malloc(sizeof(map_node_t));
    node->key = key;
    node->value = value;
    node->left = nullptr;
    node->right = nullptr;

    return node;
}

static void free_map_node(map_node_t* node) {
    free(node->key);
    free(node->value);
    if (node->left != nullptr) {
        free_map_node(node->left);
    }
    if (node->right != nullptr) {
        free_map_node(node->right);
    }
    free(node);
}

void free_map(map_t map) {
    if (map != nullptr) {
        free_map_node(map);
    }
}

static map_node_t* map_insert_node(map_node_t* node, char* const key,
                                   void* const value) {
    if (node == nullptr) {
        return allocate_map_node(key, value);
    }
    const int cmp_res = strcmp(node->key, key);
    if (cmp_res == 0) {
        free(node->value);
        node->value = value;
    } else {
        map_node_t** target = (cmp_res < 0) ? &node->left : &node->right;
        *target = map_insert_node(*target, key, value);
    }
    return node;
}

void map_insert(map_t* map, char* const key, void* const value) {
    *map = map_insert_node(*map, key, value);
}

void* map_find(map_t node, const char* const key) {
    if (node == nullptr) {
        return nullptr;
    }
    const int cmp_res = strcmp(key, node->key);
    if (cmp_res == 0) {
        return node->value;
    }
    if (cmp_res < 0) {
        return map_find(node->left, key);
    }
    return map_find(node->right, key);
}
