#include "pool.h"
#include <stdio.h>

uintptr_t align_forward(uintptr_t curr_ptr, size_t align) {
    uintptr_t a, p, module;

    p = curr_ptr;
    a = (uintptr_t)align;

    module = p & (a-1);
    if(module != 0) {
        p += a - module; 
    }
    return p;
}

void pool_free_all(Pool* p) {
    size_t total_chunks = p->buf_size / p->chunk_size;

    unsigned char* start = p->buf;
    Free_Node* head = (Free_Node*)start;
    Free_Node* prev = head;
    for(size_t i = 1; i < total_chunks; i++) {
        Free_Node* node = (Free_Node*)&start[i * p->chunk_size];
        prev->next = node;
        prev = node;
    }
    prev->next = NULL;
}

void pool_init(Pool* p, unsigned char* buf, size_t buf_size, size_t chunk_size, size_t align) {
    uintptr_t buf_aligned = align_forward((uintptr_t)buf, align);
    size_t remaining_buf_size = buf_size - (size_t)(buf_aligned - (uintptr_t)buf);
    size_t chunk_size_aligned = align_forward(chunk_size, align);

    p->buf = (unsigned char*)buf_aligned;
    p->buf_size = remaining_buf_size;
    p->chunk_size = chunk_size_aligned;
    p->next_free = NULL;

    pool_free_all(p);
}

void* pool_alloc(Pool* p) {
    if(p->next_free == NULL) {
        return NULL;
    }
    Free_Node* ptr = p->next_free;
    p->next_free = ptr->next;
    return (void*)ptr;
}

void pool_free(Pool* p, void* ptr) {
    Free_Node* node = (Free_Node*)ptr;
    node->next = p->next_free;
    p->next_free = node;
}
