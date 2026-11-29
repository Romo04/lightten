#include <stdio.h>

#include "arena.h"
#include "tensor.h"

int main()
{
    Arena arena;
    arena_create(&arena, 4098);

    int shape[] = {2, 2};
    int shape1[] = {4, 2, 2};

    Tensor *t1 = tensor_create(&arena, shape, 2);
    Tensor *t2 = tensor_create(&arena, shape1, 3);

    for (int i = 0; i < 4; i++)
    {
        t1->data[i] = (float)i;
    }

    for (int i = 0; i < 16; i++)
    {
        t2->data[i] = (float)i;
    }

    tensor_print(t1);
    tensor_print(t2);

    arena_destroy(&arena);
    return 0;
}