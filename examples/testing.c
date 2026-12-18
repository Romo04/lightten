#include <stdio.h>

#include "arena.h"
#include "tensor.h"

int main()
{
    Arena arena;
    arena_create(&arena, 4098);

    int shape[] = {2, 4};

    Tensor *t = tensor_create_zeroes(&arena, shape, 2);

    t->data[0] = 5.0f;

    tensor_print(t);

    int new_shape[] = {1,1,1,1,8};

    tensor_reshape(&arena, t, new_shape, 5);

    tensor_print(t);

    printf("\ndata[0]: %f\n", t->data[0]);

    arena_destroy(&arena);
}