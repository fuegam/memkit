#pragma once

#include <stddef.h>
#include <inttypes.h>

typedef struct {
    unsigned char*  buf;
    size_t          buf_size;
    size_t          offset;  
} Arena;

uintptr_t align_forward(uintptr_t curr_ptr, size_t align);
void arena_init(Arena* arena, unsigned char* mem, size_t size);
void* arena_alloc_align(Arena* arena, size_t size, size_t align);
void arena_reset(Arena* arena);

