#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

#define ALIGNMENT 16
// TODO: ALIGN(size) macro, rounding size up to a multiple of ALIGNMENT

typedef struct block_header {
  // TODO: size, is_free, next
} block_header_t;

// TODO: declare allocator_init, mini_malloc, mini_free, allocator_destroy

#endif