#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

#define ALIGNMENT 16
#define ALIGN(size) (((size) + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1))

typedef struct block_header {
    size_t size;
    int is_free;
    struct block_header *next;
} block_header_t;

void allocator_init(size_t heap_size);
void *mini_malloc(size_t size);
void mini_free(void *ptr);
void allocator_destroy(void);

#endif