# lightten

> Light Implementation of General Highly Tiny Efficient (questionable) Networks

Lightweight Tensors library for C - built from scratch to learn how neural networks actually work under the hood.

# Overview

lightten is a minimal tensor library that im building step by step to deepen my understanding of machine learning internals in just plain C code.

# Example of Current Progress

```c
Arena arena;
arena_init(&arena, 4096);

int shape[] = {2, 3};
Tensor* t = tensor_create(&arena, shape, 2);

tensor_zeros(t);
tensor_print(t);

int pos[] = {1, 0};
tensor_set(t, pos, 1.0f);

printf("t[1][0] = %.2f\n", tensor_get(t, pos));
tensor_print(t);

arena_destroy(&arena);
```

# Current Features

## Tensors

- *Tensor:* Basic tensor structure that can calculate its strides, fill and print its data, shape and stride.

## Memory Management

- *Arena Allocator:* one single memory block, that you reuse throughout the program.

## Layers

- *Embedding Layer:* vector lookup through token IDs
- *Linear Layer:* fully connected forward pass ($y = xW^T + b$)
- *End-to-end forward pass:* Token -> Embedding -> Linear -> Output

# Roadmap of sorts

## Core
- [ ] Proper Tensor structure
    - [x] Basic structure
    - [x] Index access
    - [X] Tensor fill
    - [ ] Reshape
- [ ] Basic operations
- [ ] Activation functions
- [ ] Autograd/backpropagation

## Layers
- [x] Embedding Layer
- [x] Linear Layer
- [ ] More layers

# Goal
To learn by building from scratch (I'm not touching assembly yet). Looking for simplicity and clarity as of right now.