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

    int pos1[] = {1, 0};
    int pos2[] = {1, 1, 1};

    printf("t1[1][0] = %.2f\n", tensor_get(t1, pos1));
    printf("t2[1][1][1] = %.2f\n", tensor_get(t2, pos2));

    tensor_set(t1, pos1, 99.0f);
    tensor_set(t2, pos2, 199.0f);
    printf("Setting up new value\n");
    printf("t1[1][0] = %.2f\n", tensor_get(t1, pos1));
    printf("t2[1][1][1] = %.2f\n", tensor_get(t2, pos2));

    tensor_print(t1);
    tensor_print(t2);


    arena_destroy(&arena);
    return 0;
}