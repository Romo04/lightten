#ifndef ARENA_H
#define ARENA_H

#include <stdlib.h>

typedef struct
{
    char *buffer;
    size_t offset;
    size_t capacity;
} Arena;

void *arena_allocate(Arena *a, size_t bytes);

void arena_create(Arena *a, size_t bytes);

void arena_destroy(Arena* a);

#endif