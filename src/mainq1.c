#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <sys/wait.h>
#include <sys/types.h>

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

#define EXIT_SUCCESS 0

//writes a message in the terminal
void writeMessageTerminal(const char *message) {
    write(STDOUT_FILENO, message, strnlen(message, BUFFER_SIZE));
}

/* Reads user command input and return a string */
ssize_t readCommand(char *buffer, size_t max_size) {
    ssize_t bytes_read = read(STDIN_FILENO, buffer, max_size - 1);

    if (bytes_read <= 0) {
        return bytes_read;
    }

    buffer[bytes_read] = '\0';
    if (buffer[bytes_read - 1] == '\n') {
        buffer[bytes_read - 1] = '\0';
    }

    return bytes_read;
}

int main(int argc, char *argv[]) {
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;


    // Displays welcome message and exit prompt
    writeMessageTerminal(WELCOME_MSG);
    
    writeMessageTerminal(EXIT_PROMPT);
    

    while (1){
        //Dsiplay prompt
        
        writeMessageTerminal(PROMPT);
        
        //Has a steady terminal
        bytes_read = readCommand(buffer, BUFFER_SIZE);
        

        // If user input is exit
        if (strncmp(buffer, EXIT_CMD,BUFFER_SIZE) == 0) {
            writeMessageTerminal(BYE_MSG);
            break;
        }
    }

    return (EXIT_SUCCESS);

}