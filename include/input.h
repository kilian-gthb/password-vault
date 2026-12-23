#ifndef INPUT_H
#define INPUT_H

#include <stddef.h>

typedef enum {
    INPUT_OK = 0,
    INPUT_ERR_EOF,
    INPUT_ERR_INVALID_ARG
} InputStatus;

InputStatus read_line(char* prompt, char* buffer, size_t size);
InputStatus yes_or_no(char* prompt, int* out);
InputStatus get_length(int* out);
void clear_screen();
void wait_enter();

#endif