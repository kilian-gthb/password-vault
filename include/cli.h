#ifndef CLI_H
#define CLI_H

#include "vault.h"

typedef enum {
    CLI_OK = 0,
    CLI_ERR_INVALID_ARG,
    CLI_ERR_EOF,
    CLI_ERR_GEN
} CliStatus;

CliStatus add_credential(Credential* cred);
CliStatus change_password(Credential* cred);
void display_vault(Vault* v);

#endif