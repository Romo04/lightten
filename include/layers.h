#ifndef LAYERS_H
#define LAYERS_H

float *embedding_lookup(const float *table, int vocab_size, int embed_dim, int token_id);

void linear_forward(
    const float* input,
    const float* weight,
    const float* bias,
    float* output,
    int in_dim,
    int out_dim
);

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
);

#endif