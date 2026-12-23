#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#include "vault.h"
#include "input.h"
#include "cli.h"

int main(){
    int isRunning = 1;
    Vault vault = vault_init();
    char choice_buf[16];

    while(isRunning){
        clear_screen();
        printf("\n=== PASSWORD VAULT (%zu %s) ===\n", vault.count, vault.count == 1 ? "entry" : "entries");

        printf("  1. Add a credential\n");
        printf("  2. List credentials\n");
        printf("  3. Update a password\n");
        printf("  4. Delete a credential\n");
        printf("  5. Exit\n");
        printf("--------------------------------\n");

        InputStatus choice_status = read_line("Choice: ", choice_buf, sizeof(choice_buf));
        if(choice_status == INPUT_ERR_EOF) break;
        if(choice_status != INPUT_OK){
            fprintf(stderr, "\n[!] Input error.\n");
            break;
        }
        char* end;
        errno = 0;
        long val = strtol(choice_buf, &end, 10);
        int choice = -1;
        if(errno == 0 && end != choice_buf && *end == '\0' && val >= 1 && val <= 5){
            choice = (int)val;
        }       

        switch(choice){
            case 1: {
                printf("\n--- Add a credential ---\n");
                Credential newCred = {0};

                InputStatus in_status = read_line("Service: ", newCred.service, sizeof(newCred.service));
                if(in_status == INPUT_ERR_EOF){
                    isRunning = 0;
                    break;
                }
                if(in_status != INPUT_OK){
                    wait_enter();
                    break;
                }

                if(vault_find(&vault, newCred.service) != -1){
                    printf("\n[!] An entry for \"%s\" already exists.\n", newCred.service);
                    wait_enter();
                    break;
                }

                CliStatus cli_status = add_credential(&newCred);
                if(cli_status == CLI_ERR_EOF){
                    isRunning = 0;
                    break;
                }
                if(cli_status != CLI_OK){
                    wait_enter();
                    break;
                }

                VaultStatus v_status = vault_add(&vault, newCred);
                switch(v_status){
                    case VAULT_OK:
                        printf("\n[+] Entry \"%s\" added.\n", newCred.service);
                        break;
                    case VAULT_ERR_ALLOC:
                        fprintf(stderr, "\n[!] Memory allocation failed.\n");
                        break;
                    case VAULT_ERR_DUPLICATE:
                        printf("\n[!] An entry for \"%s\" already exists.\n", newCred.service);
                        break;
                    case VAULT_ERR_NULL:
                    default:
                        fprintf(stderr, "\n[!] Unexpected error while adding entry.\n");
                        break;
                }
                wait_enter();
                break;
            }
            case 2: {
                display_vault(&vault);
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
                InputStatus in_status = read_line("Service: ", service_update, sizeof(service_update));
                if(in_status == INPUT_ERR_EOF){
                    isRunning = 0;
                    break;
                }
                if(in_status != INPUT_OK){
                    wait_enter();
                    break;
                }
                int idx = vault_find(&vault, service_update);
                if(idx != -1){
                    CliStatus cli_status = change_password(&(vault.entries[idx]));
                    if(cli_status == CLI_ERR_EOF){
                        isRunning = 0;
                        break;
                    }
                }
                else{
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
                InputStatus in_status = read_line("Service: ", service_delete, sizeof(service_delete));
                if(in_status == INPUT_ERR_EOF){
                    isRunning = 0;
                    break;
                }
                if(in_status != INPUT_OK){
                    wait_enter();
                    break;
                }

                VaultStatus v_status = vault_delete(&vault, service_delete);
                switch(v_status){
                    case VAULT_OK:
                        printf("\n[+] Entry \"%s\" deleted.\n", service_delete);
                        break;
                    case VAULT_ERR_EMPTY:
                        printf("\n[!] The vault is empty. Nothing to delete.\n");
                        break;
                    case VAULT_ERR_NOT_FOUND:
                        printf("\n[!] No credential found for \"%s\".\n", service_delete);
                        break;
                    case VAULT_ERR_NULL:
                    default:
                        fprintf(stderr, "\n[!] Unexpected error while deleting entry.\n");
                        break;
                }
                wait_enter();
                break;
            }
            case 5: {
                isRunning = 0;
                printf("\nGoodbye!");
                break;
            }
            default:
                printf("\n[!] Invalid choice. Please enter a number between 1 and 5.\n");
                wait_enter();
                break;
        }
    }

    vault_free(&vault);
    printf("\n");

    return 0;
}