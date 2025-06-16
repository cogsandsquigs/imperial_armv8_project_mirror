#ifndef COMMON_MAP_H
#define COMMON_MAP_H

typedef struct map_node map_node_t;

typedef struct map {
    map_node_t* root;
    void (*value_deallocator)(void*);
} map_t;

/// Creates a new map.
void new_map(void (*deallocator)(void*), map_t* map);

/// Deallocates (frees) all keys and values of a given map
void free_map(map_t map);

/// Find a key's value in a map, or nullptr if it's not present.
void* map_find(map_t map, const char* key);

/// Deletes a key/value pair if present and returns value, freeing the stored
/// key, else does nothing and returns nullptr
void* map_delete(map_t* map, const char* key);

/// Insert a key/value pair into a map.
///
/// This takes ownership of the key and value, i.e. you should *not* try to free
/// them.
///
/// You should also not store nullptrs directly in the map. Use some other form
/// of not-present instead.
void map_insert(map_t* map, char* key, void* value);

#endif // !COMMON_MAP_H
