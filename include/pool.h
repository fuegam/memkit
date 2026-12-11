#pragma once

#include <stddef.h>
#include <inttypes.h>

typedef struct Free_Node Free_Node;
struct Free_Node {
    Free_Node* next;
};

typedef struct {
    unsigned char*  buf;
    size_t          buf_size;
    size_t          chunk_size;
    Free_Node*      next_free;
} Pool;

uintptr_t align_forward(uintptr_t curr_ptr, size_t align);

void pool_init(Pool* p, unsigned char* buf, 
    size_t buf_size, size_t chunk_size, size_t align);