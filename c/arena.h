#ifndef MURT_ARENA_H
#define MURT_ARENA_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>

// Simple linear arena that allocates from a fixed buffer.
// One-way allocation with optional reset to a previous mark.

typedef struct {
    uint8_t *base; // start of the backing memory block
    size_t cap;    // total capacity in bytes
    size_t pos;    // current offset (next allocation starts here)
} Arena;

// Initialize an arena from a caller-provided memory block.
static inline Arena arena_make(void *mem, size_t cap) {
    Arena a = { (uint8_t *)mem, cap, 0 };
    return a;
}

// Allocate `size` bytes aligned to `align`, zeroing the result.
static inline void *arena_push(Arena *a, size_t size, size_t align) {
    size_t p = (a->pos + (align - 1)) & ~(align - 1);
    if (p + size > a->cap) return NULL;
    void *out = a->base + p;
    a->pos = p + size;
    memset(out, 0, size);
    return out;
}

// Save a reset point, then restore it later with arena_reset.
static inline size_t arena_mark(Arena *a) { return a->pos; }
static inline void arena_reset(Arena *a, size_t mark) { if (mark <= a->pos) a->pos = mark; }
static inline void arena_clear(Arena *a) { a->pos = 0; }

// Convenience macros for typed allocations.
#define ARENA_PUSH_STRUCT(a, T) (T *)arena_push((a), sizeof(T), _Alignof(T))
#define ARENA_PUSH_ARRAY(a, T, n) (T *)arena_push((a), sizeof(T) * (n), _Alignof(T))

#endif
