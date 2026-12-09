#include <stdio.h>
#include <string.h>

#include "tensor.h"
#include "arena.h"

void tensor_print_shape(Tensor *t)
{
    printf("Tensor: shape = [");
    for (int i = 0; i < t->ndim; i++)
    {
        printf("%d%s", t->shape[i], (i < t->ndim - 1) ? "," : "");
    }
    printf("]\n");
}

void tensor_print_stride(Tensor *t)
{
    printf("Tensor: stride = [");
    for (int i = 0; i < t->ndim; i++)
    {
        printf("%d%s", t->stride[i], (i < t->ndim - 1) ? "," : "");
    }
    printf("]\n");
}

static int tensor_total_elements(const Tensor *t)
{
    int total = 1;
    for (int i = 0; i < t->ndim; i++)
    {
        total *= t->shape[i];
    }

    return total; 
}

void tensor_compute_strides(Tensor *t)
{
    t->stride[t->ndim-1] = 1;

    for (int i = t->ndim-2; i >= 0; i--)
    {
        t->stride[i] = t->stride[i+1] * t->shape[i+1];
    }
}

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

Tensor *tensor_create_zeroes(Arena *a, const int *shape, int ndim)
{
    Tensor *t = tensor_create(a, shape, ndim);

    if (!t)
    {
        return NULL;
    }

    tensor_zeros(t);

    return t;
}

Tensor *tensor_create_ones(Arena *a, const int *shape, int ndim)
{
    Tensor *t = tensor_create(a, shape, ndim);

    tensor_ones(t);
    
    return t;
}

void tensor_fill(Tensor *t, float value)
{
    int total = tensor_total_elements(t);

    for (int i = 0; i < total; i++)
    {
        t->data[i] = value;
    }
}

void tensor_zeros(Tensor *t)
{
    tensor_fill(t, 0.0f);
}

void tensor_ones(Tensor *t)
{
    tensor_fill(t, 1.0f);
}

size_t tensor_get_index(const Tensor *t, const int *coords)
{
    size_t idx = 0; 
    for (int i = 0; i < t->ndim; i++)
    {
        idx += (size_t)coords[i] * t->stride[i];
    }

    return idx;
}

float tensor_get(const Tensor *t, const int *coords)
{
    size_t idx = tensor_get_index(t, coords);

    return t->data[idx];
}

void tensor_set(Tensor *t, const int *coords, float value)
{
    size_t idx = tensor_get_index(t, coords);
    t->data[idx] = value;
}

void tensor_print(Tensor *t)
{
    tensor_print_shape(t);
    tensor_print_stride(t);

    int total = tensor_total_elements(t);

    printf("Data: ");
    for (int i = 0; i < total; i++)
    {
        printf("%.2f ", t->data[i]);
    }

    printf("\n");
}