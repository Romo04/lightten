#ifndef TENSOR_H
#define TENSOR_H

#include "arena.h"

#define MAX_DIM 8

typedef struct
{
    float *data;
    int offset;             // 0: owned; non-zero: slice view
    int shape[MAX_DIM];
    int stride[MAX_DIM];
    int ndim;
} Tensor;

Tensor *tensor_create(Arena *a, const int *shape, int ndim);

Tensor *tensor_create_zeroes(Arena *a, const int *shape, int ndim);

Tensor *tensor_create_ones(Arena *a, const int *shape, int ndim);

void tensor_fill(Tensor *t, float value);

void tensor_zeros(Tensor *t);

void tensor_ones(Tensor *t);

size_t tensor_get_index(const Tensor *t, const int *coords);

float tensor_get(const Tensor *t, const int *coords);

void tensor_set(Tensor *t, const int *coords, float value);

void tensor_print(Tensor *t);

int tensor_reshape(Tensor *t, const int *shape, int ndim);

#endif