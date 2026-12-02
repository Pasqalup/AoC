#ifndef HASH_MAP_H
#define HASH_MAP_H

#include <stdbool.h>

typedef struct HashMap HashMap;

HashMap *hashmap_create(void);
/* Values are borrowed pointers; the caller retains ownership. */
bool hashmap_set(HashMap *map, int key, void *value);
bool hashmap_get(const HashMap *map, int key, void **value);
void hashmap_free(HashMap *map);

#endif