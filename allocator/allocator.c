#include "allocator.h"
#include <sys/mman.h>

static block_header_t *free_list = NULL;
static void *heap_start = NULL;
static size_t heap_total = 0;

static void split_block(block_header_t *block, size_t size) {
    if (block->size < size + sizeof(block_header_t) + ALIGNMENT) {
        return;
    }
    block_header_t *remainder =
        (block_header_t *)((char *)block + sizeof(block_header_t) + size);
    remainder->size = block->size - size - sizeof(block_header_t);
    remainder->is_free = 1;
    remainder->next = block->next;
    block->size = size;
    block->next = remainder;
}

void allocator_init(size_t heap_size) {
    heap_start = mmap(NULL, heap_size, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANON, -1, 0);
    if (heap_start == MAP_FAILED) {
        heap_start = NULL;
        return;
    }
    heap_total = heap_size;
    free_list = (block_header_t *)heap_start;
    free_list->size = heap_size - sizeof(block_header_t);
    free_list->is_free = 1;
    free_list->next = NULL;
}

void *mini_malloc(size_t size) {
    if (size == 0) {
        return NULL;
    }
    size = ALIGN(size);
    block_header_t *curr = free_list;
    while (curr != NULL) {
        if (curr->is_free && curr->size >= size) {
            curr->is_free = 0;
            return (char *)curr + sizeof(block_header_t);
        }
        curr = curr->next;
    }
    return NULL;
}

void mini_free(void *ptr) {
    if (ptr == NULL) {
        return;
    }
    block_header_t *block = (block_header_t *)((char *)ptr - sizeof(block_header_t));
    block->is_free = 1;
}

void allocator_destroy(void) {
    if (heap_start != NULL) {
        munmap(heap_start, heap_total);
    }
    heap_start = NULL;
    heap_total = 0;
    free_list = NULL;
}