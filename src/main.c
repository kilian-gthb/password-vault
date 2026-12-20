#include <stdio.h>

#include "vault.h"

int main(){

    Creditential new = addCreditential();

    printf("%s : %s\n", new.id, new.password);

    return 0;
}