#ifndef TENSOR_H
#define TENSOR_H

#include "arena.h"

typedef struct
{
    float *data;
    int *shape;
    int ndim;
    int *stride;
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

int tensor_reshape(Arena *a, Tensor *t, const int *shape, int ndim);

#endif