#include <string.h>

#include "vault.h"

Creditential addCreditential(){
    Creditential newCred;

    readLine("Service: ", newCred.service, sizeof(newCred.service));
    readLine("Login: ", newCred.id, sizeof(newCred.id));
    readLine("Password: ", newCred.password, sizeof(newCred.password));
    
    return newCred;
}

void changePassword(Creditential* cred){
    char newPassword[MAX_LEN];
    char confirmation[MAX_LEN];
    readLine("New password: ", newPassword, sizeof(newPassword));
    readLine("Confirm new password: ", confirmation, sizeof(confirmation));
    if(strcmp(newPassword, confirmation) == 0){
        strcpy(cred->password, newPassword);
        printf("Password update successfully.\n");
    }
    else printf("Error: passwords do not match.\n");
}