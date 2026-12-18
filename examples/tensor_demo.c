#include <stdio.h>

#include "arena.h"
#include "tensor.h"

int main()
{
    Arena arena;
    arena_create(&arena, 4098);

    int shape[] = {2, 4};
    int shape1[] = {4, 2, 2};

    Tensor *t1 = tensor_create(&arena, shape, 2);
    Tensor *t2 = tensor_create(&arena, shape1, 3);

    tensor_zeros(t1);
    tensor_ones(t2);

    tensor_print(t1);
    tensor_print(t2);

    int pos1[] = {1, 0};
    int pos2[] = {1, 1, 1};

    printf("t1[1][0] = %.2f\n", tensor_get(t1, pos1));
    printf("t2[1][1][1] = %.2f\n", tensor_get(t2, pos2));

    tensor_set(t1, pos1, 99.0f);
    tensor_set(t2, pos2, 199.0f);
    printf("\nSetting up new value\n");
    printf("t1[1][0] = %.2f\n", tensor_get(t1, pos1));
    printf("t2[1][1][1] = %.2f\n", tensor_get(t2, pos2));

    tensor_print(t1);
    printf("\n");
    tensor_print(t2);

    printf("\nReshaping tensor\n");
    printf("\nBefore reshape:\n");
    
    tensor_print(t1);
    
    int new_shape[] = {2, 2, 2};
    tensor_reshape(&arena, t1, new_shape, 3);

    printf("\nAfter reshape:\n ");
    tensor_print(t1);

    arena_destroy(&arena);
    return 0;
}