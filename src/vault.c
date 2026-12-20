#include "vault.h"

Creditential addCreditential(){
    Creditential newCred;

    readLine("Login: ", newCred.id, sizeof(newCred.id));
    readLine("Password: ", newCred.password, sizeof(newCred.password));
    
    return newCred;
}