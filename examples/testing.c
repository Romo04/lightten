#include <stdio.h>

#include "arena.h"
#include "tensor.h"

int main()
{
    Arena arena;
    arena_create(&arena, 4098);

    int shape[] = {2, 4};

    Tensor *t = tensor_create_ones(&arena, shape, 2);

    if (!t)
    {
        fprintf(stderr, "Couldnt create tensor\n");
        return -1;
    }

    // Tensor RESHAPE Test
    // t->data[0] = 5.0f;

    // tensor_print(t);

    // int new_shape[] = {2, 2, 2};

    // tensor_reshape(t, new_shape, 3);

    // tensor_print(t);

    // printf("\ndata[0]: %f\n", t->data[0]);

    // Out of range coord test

    int cord_t[] = {99, 0};
    tensor_set(t, cord_t, 3.0f);

    arena_destroy(&arena);

    // TODO: Transpose Test
    // TODO: Transpose plus reshape Test
}