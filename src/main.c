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

        printf("  1. Add a creditential\n");
        printf("  2. List creditentials\n");
        printf("  3. Update a password\n");
        printf("  4. Delete a creditential\n");
        printf("  5. Exit\n");
        printf("--------------------------------\n");

        read_line("Choice: ", choice_buf, sizeof(choice_buf));
        int choice = atoi(choice_buf);

        switch(choice){
            case 1: {
                printf("\n--- Add a credential ---\n");
                Creditential newCred = add_creditential();
                vault_add(&vault, newCred);
                printf("\n[+] Entry \"%s\" added.\n", newCred.service);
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
                read_line("Service: ", service_update, sizeof(service_update));
                int idx = vault_find(&vault, service_update);
                if (idx != -1){
                    change_password(&(vault.entries[idx]));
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
                read_line("Service: ", service_delete, sizeof(service_delete));
                vault_delete(&vault, service_delete);
                wait_enter();
                break;
            }
            case 5: {
                vault_free(&vault);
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

    return 0;
}