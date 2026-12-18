#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// Buffer size
#define BUFFER_SIZE 128

// ===Shell messages and prompt components===
//Welcome
#define PROMPT "enseash % "
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA\n"
#define EXIT_PROMPT "Pour quitter, tapez 'exit'\n"

//Exit
#define BYE_MSG "Bye bye...\n"
#define EXIT_CMD "exit"


/*Write a message in the terminal
input : 
    const char*, the message
*/
void writeMessageTerminal(const char *message) {
    write(STDOUT_FILENO, message, strnlen(message, BUFFER_SIZE));
}

/*Read user command input 
inputs  : 
    char*, buffer storing shell input
    size_t, buffer size 
return : 
    ssize_t, size of bytes read
*/ 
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


    // Display welcome message and exit prompt
    writeMessageTerminal(WELCOME_MSG);
    writeMessageTerminal(EXIT_PROMPT);
    

    while (1){
        //Display prompt
        writeMessageTerminal(PROMPT);
        
        //Have a steady terminal
        bytes_read = readCommand(buffer, BUFFER_SIZE);

     }

    exit(EXIT_SUCCESS);

}