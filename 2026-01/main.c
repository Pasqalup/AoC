#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


#define TABLE_SIZE 2024

typedef struct Entry {
    int key;
    int value;
    struct Entry *next;
} Entry;

typedef struct {
    Entry *buckets[TABLE_SIZE];
} HashTable;

unsigned long hash(int key) {
    uint32_t x = (uint32_t)key;
    x ^= x >> 16;
    x *= 0x85ebca6b;
    x ^= x >> 13;
    x *= 0xc2b2ae35;
    x ^= x >> 16;
    return x % TABLE_SIZE;
}

HashTable *ht_create(void) {
    return calloc(1, sizeof(HashTable));
}
void ht_set(HashTable *ht, int key, int value) {
    unsigned long index = hash(key);
    Entry *entry = ht->buckets[index];
    while (entry) {
        if (entry->key == key) {
            entry->value = value;
            return;
        }
        entry = entry->next;
    }
    Entry *new_entry = calloc(1, sizeof(Entry));
    new_entry->key = key;
    new_entry->value = value;
    new_entry->next = ht->buckets[index];
    ht->buckets[index] = new_entry;
}

int ht_get(HashTable *ht, int key) {
    unsigned long index = hash(key);
    Entry *entry = ht->buckets[index];
    while (entry) {
        if (entry->key == key) {
            return entry->value;
        }
        entry = entry->next;
    }
    return -1; // key not found
}

void ht_free(HashTable *ht) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        Entry *entry = ht->buckets[i];
        while (entry) {
            Entry *next = entry->next;
            free(entry);
            entry = next;
        }
    }
    free(ht);
}


int main() {

    //initialize input. read from input.txt and store each line as int in array
    int input[2024]; //2024 lines
    FILE *file = fopen("2026-01/input.txt", "r");
    if (!file) {
        return 1; //error opening file
    }
    for (int i = 0; i < 2024; i++) {
        fscanf(file, "%d", &input[i]);
    }
    fclose(file);
    // REAL CODE START

    HashTable *ht = ht_create();

    for (int i = 0; i < 2024; i++) {
        if(ht_get(ht, input[i]) == -1) {
            ht_set(ht, input[i], 1);
        }
        else {
            ht_set(ht, input[i], ht_get(ht, input[i]) + 1);
        }
    }

    Entry min1 = {0, 2147483647, NULL};
    Entry min2 = {0, 2147483647, NULL};
    Entry min3 = {0, 2147483647, NULL};
    for (int i = 0; i <TABLE_SIZE; i++) {
        Entry *entry = ht->buckets[i];
        while (entry) {
            if (entry->value < min1.value) {
                min3 = min2;
                min2 = min1;
                min1 = *entry;
            } else if (entry->value < min2.value) {
                min3 = min2;
                min2 = *entry;
            } else if (entry->value < min3.value) {
                min3 = *entry;
            }
            entry = entry->next;
        }
    }
    int result = min1.key * min2.key * min3.key;
    printf("Result: %d\n", result);
    ht_free(ht);



    return 0;
}