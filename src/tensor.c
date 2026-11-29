#include <stdio.h>

#include "tensor.h"
#include "arena.h"

Tensor *tensor_create(Arena *a, const int *shape, int ndim)
{
    Tensor *tensor = arena_allocate(a, sizeof(Tensor));
    if (!tensor)
    {
        return NULL;
    }

    tensor->ndim = ndim;

    tensor->shape = arena_allocate(a, sizeof(int) * ndim);
    if (!tensor->shape)
    {
        return NULL;
    }

    int total = 1;

    for (int i = 0; i < ndim; i++)
    {
        total *= shape[i];
        tensor->shape[i] = shape[i];
    }

    tensor->stride = arena_allocate(a, sizeof(int) * ndim);
    if (!tensor->stride)
    {
        return NULL;
    }

    tensor_compute_strides(tensor);

    tensor->data = arena_allocate(a, sizeof(float) * total);
    if (!tensor->data)
    {
        return NULL;
    }

    return tensor;
}

void tensor_compute_strides(Tensor *t)
{
    t->stride[t->ndim-1] = 1;

    for (int i = t->ndim-2; i >= 0; i--)
    {
        t->stride[i] = t->stride[i+1] * t->shape[i+1];
    }
}

void tensor_print(Tensor *t)
{
    printf("Tensor: shape = [");
    for (int i = 0; i < t->ndim; i++)
    {
        printf("%d%s", t->shape[i], (i < t->ndim - 1) ? "," : "");
    }

    printf("], strides = [");
    for (int i = 0; i < t->ndim; i++)
    {
        printf("%d%s", t->stride[i], (i < t->ndim - 1) ? ",": "");
    }
    printf("]\n");

    int total = 1;
    for (int i = 0; i < t->ndim; i++)
    {
        total *= t->shape[i];
    }

    printf("Data: ");
    for (int i = 0; i < total; i++)
    {
        printf("%.2f ", t->data[i]);
    }

    printf("\n");
}