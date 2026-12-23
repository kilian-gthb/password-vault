#include <stdio.h>
#include <stdlib.h>

#include "vault.h"

int main(){
    int isRunning = 1;
    Vault vault = vault_init();
    char choice_buf[16];

    while(isRunning){
        clear_screen();
        printf("\n=== PASSWORD VAULT (%zu %s) ===\n", vault.count, vault.count <= 1 ? "entry" : "entries");

        printf("  1. Add a credential\n");
        printf("  2. List credentials\n");
        printf("  3. Update a password\n");
        printf("  4. Delete a credential\n");
        printf("  5. Exit\n");
        printf("--------------------------------\n");

        if(read_line("Choice: ", choice_buf, sizeof(choice_buf)) == 1) break;
        int choice = atoi(choice_buf);

        switch(choice){
            case 1: {
                printf("\n--- Add a credential ---\n");
                Credential newCred = {0};
                if(add_credential(&newCred) == 1){
                    isRunning = 0;
                    break;
                }
                if(vault_add(&vault, newCred) == 0){
                    printf("\n[+] Entry \"%s\" added.\n", newCred.service);
                }
                wait_enter();
                break;
            }
            case 2: {
                vault_list(&vault);
                wait_enter();
                break;
            }
            case 3: {
                if (vault.count == 0) {
                    printf("\n[!] The vault is empty. Nothing to update.\n");
                    wait_enter();
                    break;
                }
                printf("\n--- Update a password ---\n");
                char service_update[MAX_LEN];
                if(read_line("Service: ", service_update, sizeof(service_update)) == 1){
                    isRunning = 0;
                    break;
                }
                int idx = vault_find(&vault, service_update);
                if (idx != -1){
                    if(change_password(&(vault.entries[idx])) == 1){
                        isRunning = 0;
                        break;
                    }
                }
                else {
                    printf("\n[!] No credential found for \"%s\".\n", service_update);
                }
                wait_enter();
                break;
            }
            case 4: {
                if (vault.count == 0) {
                    printf("\n[!] The vault is empty. Nothing to delete.\n");
                    wait_enter();
                    break;
                }
                printf("\n--- Delete a credential ---\n");
                char service_delete[MAX_LEN];
                if(read_line("Service: ", service_delete, sizeof(service_delete)) == 1){
                    isRunning = 0;
                    break;
                }
                vault_delete(&vault, service_delete);
                wait_enter();
                break;
            }
            case 5: {
                isRunning = 0;
                printf("\nGoodbye!\n");
                break;
            }
            default:
                printf("\n[!] Invalid choice. Please enter a number between 1 and 5.\n");
                wait_enter();
                break;
        }
    }

    vault_free(&vault);

    return 0;
}