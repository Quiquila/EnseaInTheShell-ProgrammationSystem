#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <sys/wait.h>
#include <sys/types.h>

// Buffer size
#define BUFFER_SIZE 128

//Shell status
#define CONTINUE_SHELL 1
#define STOP_SHELL 0

// Time constant for 'enter' command
#define TIME_BUF_SIZE 128
#define TIME_FORMAT "%a %b %d %H:%M:%S %Z\n"

//EOF for ctrl+d
#define NO_STRING_EOF 0

// ===Shell messages and prompt components===
//Welcome
#define PROMPT "enseash % "
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA\n"
#define EXIT_PROMPT "Pour quitter, tapez 'exit'\n"

//Exit
#define BYE_MSG "Bye bye...\n"
#define EXIT_CMD "exit"

//Fortune
#define FORTUNE_CMD "fortune"
#define FORTUNE_MSG "Today is what happened to yesterday.\n"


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



/*Display day, date, and timezone on an empty command
inputs  : 
   void
return : 
    void
*/
void writeCurrentDateTime() {
    time_t now = time(NULL);
    struct tm local_tm;
    char time_buf[TIME_BUF_SIZE];

    //test of time() function
    if (now == (time_t)-1) {
        return;
    }
    //Timestamp converts to tm struct
    if (localtime_r(&now, &local_tm) == NULL) {
        return;
    }

    //Converts to pratical reading string
    if (strftime(time_buf, TIME_BUF_SIZE, TIME_FORMAT, &local_tm) > 0) {
        writeMessageTerminal(time_buf);
    }
}

/*Print command message
inputs  : 
   const char*, command input
return : 
    int, Shell constants
    
*/
int handleCommand(const char *command) {
    // <enter> input
    if (strnlen(command, BUFFER_SIZE) == 0) {
        writeCurrentDateTime();
        return CONTINUE_SHELL;
    }

   // "fortune" input
    if (strncmp(command, FORTUNE_CMD, BUFFER_SIZE) == 0) {
        writeMessageTerminal(FORTUNE_MSG);
        return CONTINUE_SHELL;
    }

    // "exit" input
    if (strncmp(command, EXIT_CMD, BUFFER_SIZE) == 0) {
        writeMessageTerminal(BYE_MSG);
        return STOP_SHELL;
    }
    
    return CONTINUE_SHELL;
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
        
        //Has a steady terminal
        bytes_read = readCommand(buffer, BUFFER_SIZE);
        
        //exit of the shell is 'exit' command 
        if (handleCommand(buffer) == STOP_SHELL) {
            break;
        }
        

        // Ctrl+D sends EOF
        if (bytes_read == NO_STRING_EOF) {
            writeMessageTerminal(BYE_MSG);
            break;
        }
        
    }
    exit(EXIT_SUCCESS);

}