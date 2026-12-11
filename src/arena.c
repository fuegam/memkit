#include "arena.h"

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <assert.h>

uintptr_t align_forward(uintptr_t curr_ptr, size_t align) {
    assert(align > 0 && (align & (align - 1)) == 0);
    uintptr_t a, p, module;

    p = curr_ptr;
    a = (uintptr_t)align;

    module = p & (a-1);
    if(module != 0) {
        p += a - module; 
    }
    return p;
}

void arena_init(Arena* a, unsigned char* mem, size_t size) {
    a->buf = mem;
    a->buf_size = size;
    a->offset = 0;
}

void* arena_alloc_align(Arena* arena, size_t size, size_t align) {
    uintptr_t currptr = (uintptr_t)arena->buf + arena->offset;
    uintptr_t offset = align_forward(currptr, align);
    offset -= (uintptr_t)arena->buf;

    if(offset + size <= arena->buf_size) {
        arena->offset = offset + size;
        void* ptr = arena->buf + offset;

        return ptr;
    }
    return NULL;
} 

void arena_reset(Arena* arena) {
    arena->offset = 0;
}

