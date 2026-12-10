#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <sys/wait.h>
#include <sys/types.h>

//return 0; for the main
#define EXIT_SUCCESS 0

/* Buffer size*/
#define BUFFER_SIZE 128

/* Numeric formatting constants */
#define DECIMAL_BASE 10
#define ASCII_ZERO '0'

/* Shell messages and prompt components */
#define PROMPT "enseash % "
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA\n"
#define EXIT_PROMPT "Pour quitter, tapez 'exit'\n"
#define BYE_MSG "Bye bye...\n"
#define NEWLINE_STR "\n"
#define EXIT_CMD "exit"

#define FORTUNE_CMD "fortune"



int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;


    // Display welcome and exit message 
    write(STDOUT_FILENO,WELCOME_MSG, strnlen(WELCOME_MSG, sizeof(WELCOME_MSG)));
    write(STDOUT_FILENO,EXIT_PROMPT, strnlen(EXIT_PROMPT, sizeof(EXIT_PROMPT)));

    while (1){
        //Dsiplay prompt
        write(STDOUT_FILENO, PROMPT, strnlen(PROMPT, sizeof(PROMPT)));

        
        // End of file or read error
        bytes_read = read(STDIN_FILENO, buffer, BUFFER_SIZE - 1);
        if (bytes_read <= 0) { 
            write(STDOUT_FILENO, "\n", 1);
            break;
        }

        // \0 terminates the string and remove '\n'
        buffer[bytes_read] = '\0';
        if (buffer[bytes_read - 1] == '\n') {
            buffer[bytes_read - 1] = '\0';
        }
        

        // If user input is exit
        if (strcmp(buffer, EXIT_CMD) == 0) {
            write(STDOUT_FILENO, BYE_MSG, strnlen(BYE_MSG, sizeof(BYE_MSG)));
            break;
        }
    }

    return (EXIT_SUCCESS);

}
