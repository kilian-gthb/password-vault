#include <stdio.h>
#include <string.h>

#include "cli.h"
#include "input.h"
#include "generator.h"

void display_vault(Vault* v){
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

static CliStatus get_generate_password(Credential* cred){
    if(cred == NULL) return CLI_ERR_INVALID_ARG;

    int length = 0;
    InputStatus in_status = get_length(&length);
    if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
    if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

    int lower = 0, upper = 0, digits = 0, special = 0;

    do{
        in_status = yes_or_no("Lowercase letters? [Y/N]: ", &lower);
        if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
        if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

        in_status = yes_or_no("Uppercase letters? [Y/N]: ", &upper);
        if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
        if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

        in_status = yes_or_no("Digits? [Y/N]: ", &digits);
        if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
        if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

        in_status = yes_or_no("Special characters? [Y/N]: ", &special);
        if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
        if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

        if (lower == 0 && upper == 0 && digits == 0 && special == 0) {
            printf("[!] Select at least one character type.\n");
        }
    } while(lower == 0 && upper == 0 && digits == 0 && special == 0);

    char tmp[MAX_LEN] = {0};
    GeneratorStatus gen_status = generate_password(tmp, sizeof(tmp), (size_t)length, lower, upper, digits, special);

    if(gen_status != GEN_OK){
        switch(gen_status){
            case GEN_ERR_BUFFER_TOO_SMALL:
                printf("[!] Password buffer is too small.\n");
                break;
            case GEN_ERR_EMPTY_POOL:
                printf("[!] No character set selected.\n");
                break;
            case GEN_ERR_RANDOM:
                printf("[!] Failed to read system entropy.\n");
                break;
            case GEN_ERR_INVALID_ARG:
            default:
                printf("[!] Invalid generator arguments.\n");
                break;
        }
        return CLI_ERR_GEN;
    }

    strcpy(cred->password, tmp);
    printf("Generated password: %s\n", cred->password);
    return CLI_OK;
}

CliStatus add_credential(Credential* cred){
    if(cred == NULL) return CLI_ERR_INVALID_ARG;

    InputStatus in_status = read_line("Login: ", cred->id, sizeof(cred->id));
    if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
    if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

    int answer = 0;
    in_status = yes_or_no("Generate password? [Y/N]: ", &answer);
    if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
    if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

    if(answer == 1){
        return get_generate_password(cred);
    }

    in_status = read_line("Password: ", cred->password, sizeof(cred->password));
    if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
    if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

    return CLI_OK;
}

CliStatus change_password(Credential* cred){
    if(cred == NULL) return CLI_ERR_INVALID_ARG;

    int answer = 0;
    InputStatus in_status = yes_or_no("Generate password? [Y/N]: ", &answer);
    if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
    if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

    if(answer == 1){
        CliStatus cli_status = get_generate_password(cred);
        if(cli_status != CLI_OK) return cli_status;

    }
    else{
        char newPassword[MAX_LEN];
        char confirmation[MAX_LEN];
        int error = 1;
        do{
            in_status = read_line("New password: ", newPassword, sizeof(newPassword));
            if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
            if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

            in_status = read_line("Confirm new password: ", confirmation, sizeof(confirmation));
            if(in_status == INPUT_ERR_EOF) return CLI_ERR_EOF;
            if(in_status != INPUT_OK) return CLI_ERR_INVALID_ARG;

            if(strcmp(newPassword, confirmation) == 0){
                strcpy(cred->password, newPassword);
                error = 0;
            }
            else printf("[!] Error: passwords do not match.\n\n");
        } while(error);
    }

    printf("[+] Password updated successfully.\n");   
    return CLI_OK;
}