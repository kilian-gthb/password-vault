#ifndef GENERATOR_H
#define GENERATOR_H

#include <stddef.h>

typedef enum {
    GEN_OK = 0,
    GEN_ERR_INVALID_ARG,
    GEN_ERR_BUFFER_TOO_SMALL,
    GEN_ERR_EMPTY_POOL,
    GEN_ERR_RANDOM
} GeneratorStatus;

GeneratorStatus random_index(unsigned int max, unsigned int* out);
GeneratorStatus generate_password(char* out, size_t out_size, size_t length, int use_lower, int use_upper, int use_digits, int use_special);

#endif