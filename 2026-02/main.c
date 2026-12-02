#include <stdio.h>
#include <stdlib.h>
#include "HashMap.h"
int calculateDistance(char input[], int bytesRead);
int charToIndex(char c);
int indexToChar(int index);

typedef struct DLLNode {
    char value;
    struct DLLNode *next;
    struct DLLNode *prev;
} DLLNode;
typedef struct DLL {
    DLLNode *head;
    DLLNode *tail;
} DLL;
void DLL_Insert(DLL *dll, HashMap *map, int index, char value) {
    DLLNode *newNode = (DLLNode *)malloc(sizeof(DLLNode));
    if (!newNode) {
        fprintf(stderr, "Failed to allocate memory for new node\n");
        return;
    }
    newNode->value = value;
    newNode->next = NULL;
    newNode->prev = NULL;
    if (!dll->head || !dll->tail) { // empty list, insert as the first node
        dll->head = newNode;
        dll->tail = newNode;
    } else if (index == 0) { // insert at the beginning
        newNode->next = dll->head;
        dll->head->prev = newNode;
        dll->head = newNode;
    } else { // not empty list, insert at index
        void *node;
        if (hashmap_get(map, index - 1, &node)) {
            DLLNode *toInsertAfter = node;
            newNode->prev = toInsertAfter;
            newNode->next = toInsertAfter->next;
            if(toInsertAfter->next) {
                toInsertAfter->next->prev = newNode;
            } else {
                dll->tail = newNode;
            }
            toInsertAfter->next = newNode;
        } else {
            fprintf(stderr, "Failed to find node before insertion index %d\n", index);
            free(newNode);
            return;
        }
    }

    int currentIndex = 0;
    for (DLLNode *current = dll->head; current; current = current->next) {
        if (!hashmap_set(map, currentIndex++, current)) {
            fprintf(stderr, "Failed to update node index in hashmap\n");
            return;
        }
    }
}
void DLL_Get(DLL *dll, HashMap *map, int index, void **node) {
    if (!hashmap_get(map, index, node)) {
        fprintf(stderr, "Failed to retrieve node from hashmap\n");
        *node = NULL;
    }
}
int main() {
    char input[2048];
    //load the chars from file into input buffer
    FILE *file = fopen("2026-02/input.txt", "r");
    int bytesRead;
    if (!file) {
        perror("Failed to open input.txt");
        return 1;
    }
    bytesRead = fread(input, 1, sizeof(input), file);
    if (bytesRead == 0) {
        perror("Failed to read from input.txt");
        fclose(file);
        return 1;
    }
    fclose(file);
    input[bytesRead] = '\0'; // Null-terminate the input buffer

    printf("Input: %s\n", input);


    int position = calculateDistance(input, bytesRead);
    
    printf("Final position (part 1): %d\n", position);



    //PART TWO
    // double linked list for O(1) insertion and removal
    DLL dll = {NULL, NULL};
    // hashmap for O(1) lookup of nodes
    HashMap *map = hashmap_create();
    int lastR = 0;
    int lastO = 0;
    int lastY = 0;
    int lastG = 0;
    int lastB = 0;
    int lastV = 0;
    for (int i = 0; i < bytesRead; i++) {
        char currentChar = input[i];
        int charIndex = charToIndex(currentChar);
        if (charIndex == -1) {
            fprintf(stderr, "Unknown character: %c\n", currentChar);
        }
        else {
            switch (charIndex) {
                case 0:
                    DLL_Insert(&dll, map, lastR, charIndex);
                    lastR++;
                    lastO++;
                    lastY++;
                    lastG++;
                    lastB++;
                    lastV++;
                    break;
                case 5:
                    DLL_Insert(&dll, map, lastV, charIndex);
                    lastV++;
                    lastB++;
                    lastG++;
                    lastY++;
                    lastO++;
                    break;
                case 4:
                    DLL_Insert(&dll, map, lastB, charIndex);
                    lastB++;
                    lastG++;
                    lastY++;
                    lastO++;
                    break;
                case 3:
                    DLL_Insert(&dll, map, lastG, charIndex);
                    lastG++;
                    lastY++;
                    lastO++;
                    break;
                case 2:
                    DLL_Insert(&dll, map, lastY, charIndex);
                    lastY++;
                    lastO++;
                    break;
                case 1:
                    DLL_Insert(&dll, map, lastO, charIndex);
                    lastO++;
                    break;
            }

        }

    }
    char result[2048];
    DLLNode *current = dll.head;
    int resultIndex = 0;
    while (current) {
        result[resultIndex++] = indexToChar(current->value);
        current = current->next;
    }
    result[resultIndex] = '\0';

    int distance = calculateDistance(result, resultIndex);

    printf("Final position (Part 2): %d\n", distance);


    return 0;
}


int charToIndex(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return -1;
    }
}
int indexToChar(int index) {
    switch (index) {
        case 0: return 'r';
        case 1: return 'o';
        case 2: return 'y';
        case 3: return 'g';
        case 4: return 'b';
        case 5: return 'v';
        default: return '\0';
    }
}
int calculateDistance(char input[], int bytesRead){
    int currentIndex = 1;
    char currentChar = input[currentIndex];
    int position = 0;
    for (int i = 0; i < bytesRead; i++) {
        currentChar = input[i];
        int charIndex = charToIndex(currentChar);
        if (charIndex == -1) {
            fprintf(stderr, "Unknown character: %c\n", currentChar);
        }
        else {
            if(charIndex > position % 6){
                position += charIndex - position % 6;
            } else{
                position += -position % 6 + charIndex + 6;
            }
        }

    }
    return position;
}