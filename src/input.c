#include <stdio.h>
#include <string.h>
#include "vault.h"

void read_line(char* prompt, char* buffer, size_t size){
    int invalid = 1;

    do{
        printf("%s", prompt);
        if(fgets(buffer, size, stdin) == NULL) continue;

        size_t len = strlen(buffer);
        if(len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
        else{
            int c;
            while((c = getchar()) != '\n' && c != EOF);
        }

        if(buffer[0] != '\0') invalid = 0;
        else printf("Invalid input.\n");
        
    } while(invalid);
}

void clear_screen(){
    printf("\033[2J\033[3J\033[H");
}

void wait_enter(){
    printf("\nPress Enter to continue...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}