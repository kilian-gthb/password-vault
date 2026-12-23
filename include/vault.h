#ifndef VAULT_H
#define VAULT_H

#include <stddef.h>

#define MAX_LEN 64

typedef struct{
    char service[MAX_LEN];
    char id[MAX_LEN];
    char password[MAX_LEN];
} Credential;

typedef struct{
    Credential* entries;
    size_t count;
    size_t capacity;
} Vault;

typedef enum {
    VAULT_OK = 0,
    VAULT_ERR_NULL,
    VAULT_ERR_ALLOC,
    VAULT_ERR_EMPTY,
    VAULT_ERR_NOT_FOUND,
    VAULT_ERR_DUPLICATE
} VaultStatus;

VaultStatus vault_add(Vault* v, Credential c);
VaultStatus vault_delete(Vault* v, char* service);
Vault vault_init();
void vault_free(Vault* v);
int vault_find(Vault* v, char* service);

#endif