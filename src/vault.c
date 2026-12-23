#include <strings.h>
#include <stdlib.h>

#include "vault.h"

Vault vault_init(){
    Vault new;
    new.entries = NULL;
    new.capacity = 0;
    new.count = 0;
    return new;
}

void vault_free(Vault* v){
    if(v == NULL) return;
    free(v->entries);
    v->entries = NULL;
    v->count = 0;
    v->capacity = 0;
}

VaultStatus vault_add(Vault* v, Credential c){
    if(v == NULL) return VAULT_ERR_NULL;
    if(vault_find(v, c.service) != -1){
        return VAULT_ERR_DUPLICATE;
    }
    if(v->count == v->capacity){
        size_t new_cap; 
        if(v->capacity == 0) new_cap = 4;
        else new_cap = v->capacity * 2;

        Credential* tmp = realloc(v->entries, new_cap * sizeof(Credential));
        if(tmp == NULL){
            return VAULT_ERR_ALLOC;
        }
        v->entries = tmp;
        v->capacity = new_cap;
    }

    v->entries[v->count] = c;
    v->count++;

    return VAULT_OK;
}

int vault_find(Vault* v, char* service){
    if (v == NULL || v->entries == NULL || v->count == 0 || service == NULL) {
        return -1;
    }

    for(size_t i = 0; i < v->count; i++){
        if(strcasecmp(v->entries[i].service, service) == 0){
            return (int)i;
        }
    }

    return -1;
}

VaultStatus vault_delete(Vault* v, char* service){
    if (v == NULL || service == NULL) {
        return VAULT_ERR_NULL;
    }
    if (v->entries == NULL || v->count == 0) {
        return VAULT_ERR_EMPTY;
    }

    int idx = vault_find(v, service);
    if(idx == -1){
        return VAULT_ERR_NOT_FOUND;
    }

    for(size_t i = (size_t)idx; i < v->count - 1; i++){
        v->entries[i] = v->entries[i + 1];
    }

    v->count--;
    return VAULT_OK;
}