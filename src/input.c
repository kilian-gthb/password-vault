#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

#include "input.h"

InputStatus read_line(char* prompt, char* buffer, size_t size){
    if(prompt == NULL || buffer == NULL || size < 2){
        return INPUT_ERR_INVALID_ARG;
    }

    int invalid = 1;

    do{
        printf("%s", prompt);
        if(fgets(buffer, size, stdin) == NULL) return INPUT_ERR_EOF;

        size_t len = strlen(buffer);
        if(len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
        else{
            int c;
            while((c = getchar()) != '\n' && c != EOF);
            if(c == EOF) return INPUT_ERR_EOF;
        }

        if(buffer[0] != '\0') invalid = 0;
        else printf("Invalid input.\n");
        
    } while(invalid);

    return INPUT_OK;
}

InputStatus yes_or_no(char* prompt, int* out){
    if(prompt == NULL || out == NULL) return INPUT_ERR_INVALID_ARG;

    char buf[4];

    while (1){
        InputStatus status = read_line(prompt, buf, sizeof(buf));
        if(status != INPUT_OK) return status;

        if(buf[1] == '\0'){
            if(buf[0] == 'y' || buf[0] == 'Y'){
                *out = 1;
                return INPUT_OK;
            } 
            if(buf[0] == 'n' || buf[0] == 'N'){
                *out = 0;
                return INPUT_OK;
            }
        }

        printf("[!] Invalid input. Please enter Y or N.\n");
    }
}

InputStatus get_length(int* out){
    if(out == NULL) return INPUT_ERR_INVALID_ARG;

    char buf[16];

    while (1) {
        InputStatus status = read_line("Which length for the password? [5-50]: ", buf, sizeof(buf));
        if(status != INPUT_OK) return status;

        char* end;
        errno = 0;
        long val = strtol(buf, &end, 10);

        if (errno == 0 && end != buf && *end == '\0' && val >= 5 && val <= 50) {
            *out = (int)val;
            return INPUT_OK;
        }

        printf("[!] Invalid input. Please enter a number between 5 and 50.\n");
    }
}

void clear_screen(){
    printf("\033[2J\033[3J\033[H");
}

void wait_enter(){
    printf("\nPress Enter to continue...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}