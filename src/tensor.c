#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tensor.h"
#include "arena.h"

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

// Horrible name but im testing
static int tensor_total_elements_no_t(const int *shape, const int ndim)
{
    int total = 1;
    for (int i = 0; i < ndim; i++)
    {
        total *= shape[i];
    }

    return total; 
}

static int tensor_allocate_shape(Arena *a, Tensor *t, const int *shape, const int ndim)
{
    t->shape = arena_allocate(a, sizeof(int) * ndim);
    if (!t->shape)
    {
        return -1;
    }

    for (int i = 0; i < ndim; i++)
    {
        t->shape[i] = shape[i];
    }

    return 1;
}

static int tensor_allocate_stride(Arena *a, Tensor *t, const int ndim)
{
    t->stride = arena_allocate(a, sizeof(int) * ndim);
    if (!t->stride)
    {
        return -1;
    }

    return 0;
}

static int tensor_allocate_data(Arena *a, Tensor *t)
{
    int total = tensor_total_elements(t);

    t->data = arena_allocate(a, sizeof(float) * total);
    if (!t->data)
    {
        return -1;
    }

    return 0;
}

static void tensor_compute_strides(Tensor *t)
{
    t->stride[t->ndim-1] = 1;

    for (int i = t->ndim-2; i >= 0; i--)
    {
        t->stride[i] = t->stride[i+1] * t->shape[i+1];
    }
}

// Once again a horrible name
static void tensor_compute_strides_no_t(const int *shape, int *stride, const int ndim)
{
    stride[ndim-1] = 1;

    for (int i = ndim-2; i >= 0; i--)
    {
        stride[i] = stride[i+1] * shape[i+1];
    }
}

Tensor *tensor_create(Arena *a, const int *shape, int ndim)
{
    if (ndim < 1)
    {
        // TODO: i should make a shape validation later
        return NULL;
    }

    Tensor *tensor = arena_allocate(a, sizeof(Tensor));
    if (!tensor)
    {
        return NULL;
    }

    tensor->ndim = ndim;

    int result_shape = tensor_allocate_shape(a, tensor, shape, ndim);

    if (result_shape == -1)
    {
        return NULL;
    }

    int result_stride = tensor_allocate_stride(a, tensor, ndim);

    if (result_stride == -1)
    {
        return NULL;
    }

    tensor_compute_strides(tensor);

    int result_data = tensor_allocate_data(a, tensor);

    if (result_data == -1)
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

int tensor_reshape(Arena *a, Tensor *t, const int *shape, int ndim)
{
    int old_total = tensor_total_elements(t);
    int new_total = tensor_total_elements_no_t(shape, ndim);

    // Reshaping to a one dimensional/tensor should be fine (i think..)
    if (ndim < 1 || old_total != new_total)
    {
        fprintf(stderr, "Can't reshape\n");
        return -1;
    }

    int *new_shape = arena_allocate(a, sizeof(int) * ndim);

    if (new_shape)
    {
        for (int i = 0; i < ndim; i++)
        {
            new_shape[i] = shape[i];
        }
    }

    int *new_stride = arena_allocate(a, sizeof(int) * ndim);

    if (new_shape && new_stride)
    {
        tensor_compute_strides_no_t(new_shape, new_stride, ndim);

        t->shape = new_shape;
        t->stride = new_stride;

        t->ndim = ndim;

        tensor_compute_strides(t);

        return 0;
    }
    else
    {
        return -1;
    }

}