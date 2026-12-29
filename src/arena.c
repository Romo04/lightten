#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "arena.h"

void *arena_allocate(Arena *a, size_t bytes)
{
    if (a->offset + bytes > a->capacity)
    {
        fprintf(stderr, "Insufficient memory, try with less bytes\n");
        return NULL;
    }
    
    void *result = a->buffer + a->offset;

    a->offset += bytes;

    return result;
}

void arena_create(Arena *a, size_t bytes)
{
    a->buffer = malloc(bytes);
    a->offset = 0;
    a->capacity = bytes;
}

void arena_destroy(Arena* a)
{
    free(a->buffer);
    a->buffer = NULL;
    a->capacity = 0;
    a->offset = 0;
}
