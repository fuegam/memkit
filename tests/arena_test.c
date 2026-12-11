#include <stdio.h>

#include "arena.h"

int main() {
    Arena ar;
    int size = 32;

    unsigned char mem[size];
    arena_init(&ar, mem, size);
    
    // Тестируем
    char* a = (char*)arena_alloc_align(&ar, sizeof(char), 1);
    int* b = (int*)arena_alloc_align(&ar, sizeof(int), 4);
    int* c = (int*)arena_alloc_align(&ar, sizeof(int), 4);

    if(a == NULL || b == NULL) {
        printf("Buffer overflow\n");
        return 1;
    }

    *a = 'a';
    *b = 2;
    *c = 1488;
    
    //printf("%i \n", (int)sizeof(unsigned int));

    printf("%c %i %i\n", *a, *b, *c);
    printf("%p %p %p\n", (void*)a, (void*)b, (void*)c);
    

    return 0;
}