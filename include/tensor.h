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

void tensor_print(Tensor *t);

#endif