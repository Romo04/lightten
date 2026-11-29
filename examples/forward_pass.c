#include <stdio.h>
#include <stdlib.h>

#include "arena.h"
#include "layers.h"

#define VOCAB_SIZE 8
#define EMB_DIM 4
#define IN_DIM 4
#define OUT_DIM 2
#define ARENA_SIZE 4098

int main()
{
    Arena arena;
    arena.buffer = malloc(ARENA_SIZE);

    if (arena.buffer == NULL)
    {
        fprintf(stderr, "No memory\n");
        return -1;
    }
    arena.offset = 0;
    arena.capacity = ARENA_SIZE;

    size_t emb_bytes = sizeof(float) * VOCAB_SIZE * EMB_DIM;
    float *emb_table = (float*)arena_allocate(&arena, emb_bytes);

    size_t weight_bytes = sizeof(float) * IN_DIM * OUT_DIM;
    float *weights = (float*)arena_allocate(&arena, weight_bytes);

    size_t bias_bytes = sizeof(float) * OUT_DIM;
    float *bias = (float*)arena_allocate(&arena, bias_bytes);

    for (int t = 0; t < VOCAB_SIZE; t++)
    {
        for (int f = 0; f < EMB_DIM; f++)
        {
            int idx = t * EMB_DIM + f;
            emb_table[idx] = (float)t + (float)f * 0.1;
        }
    }

    for (int i = 0; i < OUT_DIM; i++)
    {
        for (int j = 0; j < IN_DIM; j++)
        {
            int idx = i * IN_DIM + j;
            weights[idx] = (float)(j + 1) * 10.0f;
        }
    }

    for (int i = 0; i < OUT_DIM; i++) 
    {
        bias[i] = 0.5f;
    }

    float *output = (float*)arena_allocate(&arena, sizeof(float) * OUT_DIM);

    int test = 1;

    printf("Full Forward Pass: Token %d\n", test);
    forward_pass(emb_table, weights, bias, test, output, VOCAB_SIZE, EMB_DIM, IN_DIM, OUT_DIM);

    printf("Final Output: [ %.2f, %.2f ]\n", output[0], output[1]);

    free(arena.buffer);
    return 0;
}