#ifndef VAULT_H
#define VAULT_H

#include <stddef.h>

#define MAX_LEN 64

typedef struct{
    char service[MAX_LEN];
    char id[MAX_LEN];
    char password[MAX_LEN];
} Creditential;

typedef struct{
    Creditential* entries;
    size_t count;
    size_t capacity;
} Vault;

void read_line(char* prompt, char* buffer, size_t size);
Creditential add_creditential();
void change_password(Creditential* cred);
void vault_list(Vault* v);
Vault vault_init();
void vault_add(Vault* v, Creditential c);
int vault_find(Vault* v, char* service);
void vault_delete(Vault* v, char* service);
void vault_free(Vault* v);
void clear_screen();
void wait_enter();

#endif