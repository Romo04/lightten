#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tensor.h"
#include "arena.h"

static int shape_is_valid(const int *shape, const int ndim)
{
    if (ndim >= 1 && ndim <= MAX_DIM)
    {
        int n_total = 0;

        for (int i = 0; i < ndim; i++)
        {
            if (shape[i] >= 1)
            {
                n_total++;
            }
        }

        if (n_total == ndim)
        {
            return 0;
        }
    }

    return -1;
}

static int tensor_is_contiguous(const Tensor *t)
{
    int expected = 1;

    for (int i = 1; i < t->ndim; i++)
    {
        expected *= t->shape[i];
    }
    
    if (t->shape[0] == expected)
    {
        return 0;
    }
    else
    {
        return -1;
    }
}

void shape_copy(Tensor *t, const int *shape, const int ndim)
{
    for (int i = 0; i < ndim; i++)
    {
        t->shape[i] = shape[i];
    }
}

static void tensor_print_shape(Tensor *t)
{
    printf("Tensor: shape = [");
    for (int i = 0; i < t->ndim; i++)
    {
        printf("%d%s", t->shape[i], (i < t->ndim - 1) ? "," : "");
    }
    printf("]\n");
}

static void tensor_print_stride(Tensor *t)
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

static int tensor_allocate_data(Arena *a, Tensor *t)
{
    int total = tensor_total_elements(t);

    t->data = arena_allocate(a, sizeof(float) * total);
    if (!t->data)
    {
        fprintf(stderr, "error: tensor_allocate_data\n");
        return -1;
    }

    return 0;
}

static void tensor_compute_strides(const int *shape, int *stride, const int ndim)
{
    stride[ndim-1] = 1;

    for (int i = ndim-2; i >= 0; i--)
    {
        stride[i] = stride[i+1] * shape[i+1];
    }
}

Tensor *tensor_create(Arena *a, const int *shape, int ndim)
{
    if (shape_is_valid(shape, ndim) != 0)
    {
        return NULL;
    }

    Tensor *tensor = arena_allocate(a, sizeof(Tensor));
    if (!tensor)
    {
        return NULL;
    }

    shape_copy(tensor, shape, ndim);

    tensor->ndim = ndim;

    tensor_compute_strides(tensor->shape, tensor->stride, ndim);

    int result_data = tensor_allocate_data(a, tensor);

    if (result_data == -1)
    {
        return NULL;
    }

    tensor->offset = 0;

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

    if (!t)
    {
        return NULL;
    }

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
    size_t idx = t->offset; 
    for (int i = 0; i < t->ndim; i++)
    {
        if (coords[i] >= 0 && coords[i] < t->shape[i])
        {
            idx += (size_t)coords[i] * t->stride[i];
        }
        else
        {
            fprintf(stderr, "error: tensor_get_index\n");
            return (size_t)-1;
        }
    }

    return idx;
}

float tensor_get(const Tensor *t, const int *coords)
{
    size_t idx = tensor_get_index(t, coords);

    if (idx == -1)
    {
        fprintf(stderr, "error: tensor_get\n");
        return -1;
    }

    return t->data[idx];
}

void tensor_set(Tensor *t, const int *coords, float value)
{
    size_t idx = tensor_get_index(t, coords);

    if (idx == -1)
    {
        fprintf(stderr, "error: tensor_set\n");
    }
    else
    {
        t->data[idx] = value;
    }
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

int tensor_reshape(Tensor *t, const int *shape, int ndim)
{
    if (shape_is_valid(shape, ndim) == -1)
    {
        fprintf(stderr, "error: tensor_shape - invalid shape\n");
        return -1;
    }

    if (tensor_is_contiguous(t) == -1)
    {
        fprintf(stderr, "error: tensor-reshape - non-contiguous reshape not supported\n");
        return -1;
    }

    int old_total = tensor_total_elements(t);
    int new_total = 1;

    for (int i = 0; i < ndim; i++)
    {
        new_total *= shape[i];
    }

    if (old_total != new_total)
    {
        fprintf(stderr, "error: tensor_shape - invalid total\n");
        return -1;
    }

    shape_copy(t, shape, ndim);

    t->ndim = ndim;

    tensor_compute_strides(t->shape, t->stride, t->ndim);

    t->offset = 0;

    return 0;
}