# lightten

> Light Implementation of General Highly Tiny Efficient (questionable) Networks

Lightweight Tensors library for C - built from scratch to learn how neural networks actually work under the hood.

# Overview

lightten is a minimal tensor library that im building step by step to deepen my understanding of machine learning internals in just plain C code.

The goal: have every tool needed to follow "Build a Large Language Model (From Scratch)" (Raschka), chapter by chapter, using only this library + C.

# Example of Current Progress

```c
Arena arena;
arena_create(&arena, 4096);

int shape[] = {3, 2};
Tensor* t = tensor_create(&arena, shape, 2);

if (!t)
{
    fprintf(stderr, "Couldn't create tensor");
}

tensor_zeros(t);
tensor_print(t);

int pos[] = {1, 0};
tensor_set(t, pos, 1.0f);

printf("t[1][0] = %.2f\n", tensor_get(t, pos));
tensor_print(t);

int new_shape[] = {2, 3, 1};

int r = tensor_reshape(t, new_shape, 3);   // tensor, shape, dimension

if (r != 0)
{
    fprintf(stderr, "Couldn't reshape");
}

tensor_print(t);

arena_destroy(&arena);
```

# Current Features

## Tensors

- *Tensor:* Basic tensor structure that can calculate its strides, fill and print its data, shape and stride. You can also reshape it to any dimension as long as the number of total elements remains the same.

## Memory Management

- *Arena Allocator:* one single memory block, that you reuse throughout the program.

## Layers

- *Embedding Layer:* vector lookup through token IDs
- *Linear Layer:* fully connected forward pass ($y = xW^T + b$)
- *End-to-end forward pass:* Token -> Embedding -> Linear -> Output

# Design decisions
### Why in C?
I like C, and it demystifies many things

### Error convention
- Functions that return a status: 0=success, -1 = failure
- Functions that return a pointer: NULL = failure
- Failures print to stderr. If a call fails the caller decides.

### Memory
- Currently using Arenas and my own allocation functions to manage memory. 
- All tensor data lives in the/an arena; tensors are never freed individually and at the end just call arena_destroy to get all memory back at once.
- The arena owns all the data, and the allocation logic is in one place. 
- (Later on) two arenas: weights vs scratch. The scratch gets reset every training step.

### Tensors (thus far)
- Data is contiguous and row-major. (Later on) Views (transpose/slice) are allowed as read-only handles: shape+stride rewrites, no data touched.
- (Later on) matmul is stride-aware; every other kernel will check if contiguous or not..
- Shape/stride stored inline in the struct
- Float (32-bit)

### Dimensions
- Fixed capacity with a max dimension of 8, so ndim from 1 to 8.

### Layers
- They take raw float pointers and no arena. 
- It doesnt operate on tensors but rather raw float buffers.

### Scope
- This library will have the tools to assemble an LLM made from following "Build a Large Language Model (From Scratch)" by Sebastian Raschka.
- Inference will be done first, then manual backprop.
- I won't do autograd.
- I won't do the tokenizer either.

### Keep in mind (for me)
- Broadcasting rules
- Batched matmul
- Negative indexing
- -1 shape inference
- serialization of weights


# Roadmap
Rule of thumb: A box is done when it compiles, has a demo
or test that proves it works, and is committed. If i want to jump
ahead, it goes to "Keep in mind" instead.

I will probably change the naming and structure of this in the future but so far i think this covers most of what i will have to do.

## Phase 0: Cleanup (rebuild the tensor properly) (A success i believe)
- [x] Re-implement tensor.c (kill the spaguetti as much as i can)
    - [x] Fixed-dim struct: shape/stride inline, no arena param in reshape
    - [x] Uniform error codes everywhere
    - [x] shape_is_valid() shared by tensor_create and tensor_reshape
    - [x] Reshape unspaguettified (no double stride compute, no per-op leaks)
    - [x] tensor_is_contiguous() safeguard 

## Phase 1: Tools (core ops)
- [ ] tensor_copy / tensor_contiguous
- [ ] Elementwise add/mul with the broadcasting rule
- [ ] Scalar add/mul (masks, scaling by 1/sqrt(d))
- [ ] Matmul 2D
- [ ] Matmul batched + strided (the workhorse: takes shape+stride per operand)
- [ ] Views: transpose, slice (free — shape/stride rewrites)
- [ ] Softmax (row-wise, subtract the max — do it right the first time)
- [ ] Grad-check harness in testing.c (finite differences)

## Phase 2: Attention
- [ ] Causal mask as a precomputed buffer (app-side, not a library op)
- [ ] CausalAttention built from library ops only
goal: reproduce the book's exact numbers on the same inputs

## Phase 3: GPT model tools
- [ ] Layernorm
- [ ] Gelu
- [ ] Dropout (train/eval flag)
- [ ] Linear over 3D input (batched)
- [ ] Full GPT forward pass

## Phase 4: Training
- [ ] Two arenas: weights vs scratch (reset per step)
- [ ] Backward per op: matmul, layernorm, gelu, add, embedding (scatter-add)
- [ ] Fused softmax + cross-entropy (dlogits = probs - onehot)
- [ ] Grad convention
- [ ] AdamW
- [ ] Overfit-one-batch test, then train on real data
- [ ] Save/load checkpoint format

## Phase 5: After i'm done
- [ ] Classification fine-tuning
- [ ] Tokenizer (maybe, inference-only BPE)
- [ ] Speed (only after correct)

# Goal
To learn by building from scratch (I'm not touching assembly yet). Looking for simplicity and clarity as of right now.