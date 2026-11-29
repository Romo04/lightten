# lightten

> Light Implementation of General Highly Tiny Efficient (questionable) Networks

Lightweight Tensors library for C - built from scratch to learn how neural networks actually work under the hood.

# Overview

lightten is a minimal tensor library that im building step by step to deepen my understanding of machine learning internals in just plain C code.

# Current Features

## Memory Management

- *Arena Allocator:* one single memory block, that you reuse throughout the program.

## Layers

- *Embedding Layer:* vector lookup through token IDs
- *Linear Layer:* fully connected forward pass ($y = xW^T + b$)
- *End-to-end forward pass:* Token -> Embedding -> Linear -> Output

# Roadmap of sorts

- [ ] Proper Tensor struct
- [ ] Basic operations
- [ ] Activation functions
- [ ] Autograd/backpropagation
- [ ] More layers

# Goal
To learn by building from scratch (I'm not touching assembly yet). Looking for simplicity and clarity as of right now.