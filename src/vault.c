#include <string.h>
#include <stdlib.h>
#include <stdio.h>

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

int vault_add(Vault* v, Credential c){
    if(v == NULL) return 1;
    if(v->count == v->capacity){
        size_t new_cap; 
        if(v->capacity == 0) new_cap = 4;
        else new_cap = v->capacity * 2;

        Credential* tmp = realloc(v->entries, new_cap * sizeof(Credential));
        if(tmp == NULL){
            fprintf(stderr, "Memory allocation failed.\n");
            return 1;
        }
        v->entries = tmp;
        v->capacity = new_cap;
    }

    v->entries[v->count] = c;
    v->count++;

    return 0;
}

void vault_list(Vault* v){
    if (v == NULL || v->entries == NULL || v->count == 0) {
        printf("\n[!] The vault is empty.\n");
        return;
    }

    printf("\n--- Saved credentials (%zu) ---\n", v->count);
    for(size_t i = 0; i < v->count ; i++){
        printf("[%zu] %s\n", i + 1, v->entries[i].service);
        printf("    Login    : %s\n", v->entries[i].id);
        printf("    Password : %s\n", v->entries[i].password);
        if (i < v->count - 1) {
            printf("\n");
        }
    }
    printf("-------------------------------\n");
}

int vault_find(Vault* v, char* service){
    if (v == NULL || v->entries == NULL || v->count == 0 || service == NULL) {
        return -1;
    }

    for(size_t i = 0; i < v->count; i++){
        if(strcmp(v->entries[i].service, service) == 0){
            return (int)i;
        }
    }

    return -1;
}

void vault_delete(Vault* v, char* service){
    if (v == NULL || service == NULL) {
        return;
    }
    if (v->entries == NULL || v->count == 0) {
        printf("\n[!] The vault is empty. Nothing to delete.\n");
        return;
    }

    int idx = vault_find(v, service);
    if(idx == -1){
        printf("\n[!] No credential found for \"%s\".\n", service);
        return;
    }

    for(size_t i = (size_t)idx; i < v->count - 1; i++){
        v->entries[i] = v->entries[i + 1];
    }

    v->count--;
    printf("\n[+] Entry \"%s\" deleted.\n", service);
}

int add_credential(Credential* cred){
    if(cred == NULL) return 1;

    if(read_line("Service: ", cred->service, sizeof(cred->service)) == 1) return 1;
    if(read_line("Login: ", cred->id, sizeof(cred->id)) == 1) return 1;
    if(read_line("Password: ", cred->password, sizeof(cred->password)) == 1) return 1;
    
    return 0;
}

int change_password(Credential* cred){
    if(cred == NULL) return 1;
    char newPassword[MAX_LEN];
    char confirmation[MAX_LEN];
    if(read_line("New password: ", newPassword, sizeof(newPassword)) == 1) return 1;
    if(read_line("Confirm new password: ", confirmation, sizeof(confirmation)) == 1) return 1;
    if(strcmp(newPassword, confirmation) == 0){
        strcpy(cred->password, newPassword);
        printf("[+] Password updated successfully.\n");
    }
    else printf("[!] Error: passwords do not match.\n");

    return 0;
}