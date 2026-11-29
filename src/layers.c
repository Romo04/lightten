#include <stdio.h>
#include <stdlib.h>
#include "layers.h"

float *embedding_lookup(const float *table, int vocab_size, int embed_dim, int token_id)
{
    if (token_id >= vocab_size || token_id < 0)
    {
        fprintf(stderr, "Out of bounds token_id");
        return NULL;
    }

    int start = token_id * embed_dim;

    return (float*)table + start;
}

void linear_forward(
    const float* input,
    const float* weight,
    const float* bias,
    float* output,
    int in_dim,
    int out_dim
)
{
    for (int i = 0; i < out_dim; i++)
    {
        float sum = bias[i];

        for (int j = 0; j < in_dim; j++)
        {
            sum += weight[i * in_dim + j] * input[j];
        }

        output[i] = sum;

        printf("Output[%d]: %.1f\n", i, output[i]);
    }
}

void forward_pass(
    const float *emb_table,
    const float *weights,
    const float *bias,
    int token_id,
    float *output,
    int vocab_size,
    int embed_dim,
    int in_dim,
    int out_dim
)
{
    const float *vec = embedding_lookup(emb_table, vocab_size, embed_dim, token_id);

    if (vec == NULL)
    {
        fprintf(stderr, "Invalid token: %d\n", token_id);
        return;
    }

    linear_forward(vec, weights, bias, output, in_dim, out_dim);
}