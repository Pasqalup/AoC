#include "HashMap.h"

#include <stdint.h>
#include <stdlib.h>

#define INITIAL_CAPACITY 16

typedef struct HashMapEntry {
    int key;
    void *value;
    struct HashMapEntry *next;
} HashMapEntry;

struct HashMap {
    HashMapEntry **buckets;
    size_t capacity;
    size_t size;
};

static size_t hash_key(int key, size_t capacity) {
    uint32_t value = (uint32_t)key;
    value ^= value >> 16;
    value *= UINT32_C(0x7feb352d);
    value ^= value >> 15;
    value *= UINT32_C(0x846ca68b);
    value ^= value >> 16;
    return (size_t)value % capacity;
}

static bool hashmap_resize(HashMap *map, size_t capacity) {
    HashMapEntry **buckets = calloc(capacity, sizeof(*buckets));
    if (!buckets) {
        return false;
    }

    for (size_t i = 0; i < map->capacity; i++) {
        HashMapEntry *entry = map->buckets[i];
        while (entry) {
            HashMapEntry *next = entry->next;
            size_t index = hash_key(entry->key, capacity);
            entry->next = buckets[index];
            buckets[index] = entry;
            entry = next;
        }
    }

    free(map->buckets);
    map->buckets = buckets;
    map->capacity = capacity;
    return true;
}

HashMap *hashmap_create(void) {
    HashMap *map = malloc(sizeof(*map));
    if (!map) {
        return NULL;
    }

    map->buckets = calloc(INITIAL_CAPACITY, sizeof(*map->buckets));
    if (!map->buckets) {
        free(map);
        return NULL;
    }

    map->capacity = INITIAL_CAPACITY;
    map->size = 0;
    return map;
}

bool hashmap_set(HashMap *map, int key, void *value) {
    if (!map) {
        return false;
    }

    size_t index = hash_key(key, map->capacity);
    for (HashMapEntry *entry = map->buckets[index]; entry; entry = entry->next) {
        if (entry->key == key) {
            entry->value = value;
            return true;
        }
    }

    if (map->size >= map->capacity - map->capacity / 4) {
        if (map->capacity > SIZE_MAX / 2 ||
            !hashmap_resize(map, map->capacity * 2)) {
            return false;
        }
        index = hash_key(key, map->capacity);
    }

    HashMapEntry *entry = malloc(sizeof(*entry));
    if (!entry) {
        return false;
    }
    entry->key = key;
    entry->value = value;
    entry->next = map->buckets[index];
    map->buckets[index] = entry;
    map->size++;
    return true;
}

bool hashmap_get(const HashMap *map, int key, void **value) {
    if (!map || !value) {
        return false;
    }

    size_t index = hash_key(key, map->capacity);
    for (const HashMapEntry *entry = map->buckets[index]; entry; entry = entry->next) {
        if (entry->key == key) {
            *value = entry->value;
            return true;
        }
    }
    return false;
}

void hashmap_free(HashMap *map) {
    if (!map) {
        return;
    }

    for (size_t i = 0; i < map->capacity; i++) {
        HashMapEntry *entry = map->buckets[i];
        while (entry) {
            HashMapEntry *next = entry->next;
            free(entry);
            entry = next;
        }
    }
    free(map->buckets);
    free(map);
}