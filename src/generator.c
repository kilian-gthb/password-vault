#include <string.h>
#include <sys/random.h>

#include "generator.h"

GeneratorStatus random_index(unsigned int max, unsigned int* out){
    if(max == 0 || out == NULL) return GEN_ERR_INVALID_ARG;

    unsigned int num;
    ssize_t bytes_read = getrandom(&num, sizeof(num), 0);
    if(bytes_read != (ssize_t)sizeof(num)) return GEN_ERR_RANDOM;

    *out = num % max;
    return GEN_OK;
}

GeneratorStatus generate_password(char* out, size_t out_size, size_t length, int use_lower, int use_upper, int use_digits, int use_special){
    if(out == NULL || length == 0) return GEN_ERR_INVALID_ARG;
    if(length >= out_size) return GEN_ERR_BUFFER_TOO_SMALL;

    const char lower[] = "abcdefghijklmnopqrstuvwxyz";
    const char upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char digits[] = "0123456789";
    const char special[] = "&$*?#!";

    char pool[128] = "";

    if(use_lower) strcat(pool, lower);
    if(use_upper) strcat(pool, upper);
    if(use_digits) strcat(pool, digits);
    if(use_special) strcat(pool, special);

    size_t pool_len = strlen(pool);
    if(pool_len == 0) return GEN_ERR_EMPTY_POOL;

    unsigned int idx;
    for(size_t i = 0; i < length ; i++){
        GeneratorStatus status = random_index((unsigned int)pool_len, &idx);
        if(status != GEN_OK) return status;
        out[i] = pool[idx];
    }
    out[length] = '\0';

    return GEN_OK;
}