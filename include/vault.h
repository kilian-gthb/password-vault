#ifndef VAULT_H
#define VAULT_H

#include "stddef.h"

#define MAX_LEN 64

typedef struct{
    char* service;
    char id[MAX_LEN];
    char password[MAX_LEN];
} Creditential;

void readLine(char* prompt, char* buffer, size_t size);
Creditential addCreditential();

#endif