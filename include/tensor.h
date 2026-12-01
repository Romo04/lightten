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

void tensor_compute_strides(Tensor *t);

size_t tensor_get_index(const Tensor *t, const int *coords);

float tensor_get(const Tensor *t, const int *coords);

void tensor_set(Tensor *t, const int *coords, float value);

void tensor_print(Tensor *t);

#endif