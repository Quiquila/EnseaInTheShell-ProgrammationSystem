#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <time.h>
#include <sys/wait.h>
#include <sys/types.h>

// Buffer size
#define BUFFER_SIZE 128

//Shell constants
#define CONTINUE_SHELL 1
#define STOP_SHELL 0

//Erro constants 
#define READ_ERROR -1
#define FORK_ERROR -1
#define CHILD_PID 0
#define EXIT_SUCCESS 0

// Numeric formatting constants 
#define DECIMAL_BASE 10
#define ASCII_ZERO '0'

// Time constant for 'enter' command
#define TIME_BUF_SIZE 128
#define TIME_FORMAT "%a %b %d %H:%M:%S %Z\n"

// ===Shell messages and prompt components===
//Welcome
#define PROMPT "enseash % "
#define WELCOME_MSG "Bienvenue dans le Shell ENSEA\n"
#define EXIT_PROMPT "Pour quitter, tapez 'exit'\n"

//Exit
#define BYE_MSG "Bye bye...\n"
#define NEWLINE_STR "\n"
#define EXIT_CMD "exit"
//#define CTRL_D_CMD "^D"

//Fork failed
#define ERR_CMD_MSG "Command not found\n"
#define ERR_FORK_MSG "Fork failed\n"

//Fortune
#define FORTUNE_CMD "fortune"
#define FORTUNE_MSG "Today is what happened to yesterday.\n"


#define RETURN_CODE_SUCCESS_MSG "[exit:0]\n"
// Status messages for external commands
#define EXIT_MSG_START "[exit:"
#define SIGN_MSG_START "[sign:"
#define STATUS_MSG_END "]\n"


/*Writes a message in the terminal
input : 
    const char*, the message
*/
void writeMessageTerminal(const char *message) {
    write(STDOUT_FILENO, message, strnlen(message, BUFFER_SIZE));
}

/*Reads user command input 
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

/*Fortune command
inputs  : 
    char*, buffer storing shell input
    int, buffer size 
return : 
    void
*/
void writeFortuneCommad(char* buffer, int bufferSize){
    if (strncmp(buffer, FORTUNE_CMD, bufferSize) == 0) {
            writeMessageTerminal(FORTUNE_CMD);
            
        }
}

/*Displays day, date, and timezone on an empty command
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
    //Timestamp converses to tm struct
    if (localtime_r(&now, &local_tm) == NULL) {
        return;
    }

    //Converses to pratical reading string
    if (strftime(time_buf, TIME_BUF_SIZE, TIME_FORMAT, &local_tm) > 0) {
        writeMessageTerminal(time_buf);
    }
}


/* Writes a positive integer in terminal
input : 
    int, number to write
return: 
    void
*/
void writeUInt( int number) {
    char digit;

    if (number >= DECIMAL_BASE) {
        writeUInt(number / DECIMAL_BASE);
    }
    digit = (char)((number % DECIMAL_BASE) + ASCII_ZERO);
    write(STDOUT_FILENO, &digit, sizeof(digit));
}

/* Displays child exit code or terminating signal
input : 
    int, number to write
return: 
    void
*/
void writeChildTermination(int status) {
    if (WIFEXITED(status)) {
        writeMessageTerminal(EXIT_MSG_START);
        writeUInt(WEXITSTATUS(status));
        writeMessageTerminal(STATUS_MSG_END);
    } else if (WIFSIGNALED(status)) {
        writeMessageTerminal(SIGN_MSG_START);
        writeUInt(WTERMSIG(status));
        writeMessageTerminal(STATUS_MSG_END);
    }
}

/* Executes linux command with fork
input : 
    const char*, linux command
return: 
    void
*/ 
void executeExternalCommand(const char *command) {
    pid_t pid = fork();
    int status;

    //Cloning process failed
    if (pid == FORK_ERROR) {
        writeMessageTerminal(ERR_FORK_MSG);
    } 
    //Cloning process succeeded
    else if (pid == CHILD_PID) {
        execlp(command, command, (char *)NULL);
        //writes error command message if execlp did not succeed k
        writeMessageTerminal(ERR_CMD_MSG);
        exit(EXIT_FAILURE);
    } else {
        if (wait(&status) != READ_ERROR) {
            writeChildTermination(status);
        }
    }
}

//
/*Printing command message
inputs  : 
   const char*, command input
return : 
    int, Shell constants
    
*/
int handleCommand(const char *command) {
    //if enter input
    if (strnlen(command, BUFFER_SIZE) == 0) {
        writeCurrentDateTime();
        writeMessageTerminal(RETURN_CODE_SUCCESS_MSG);
        return CONTINUE_SHELL;
    }

   // if 'fortune' input
    if (strncmp(command, FORTUNE_CMD, BUFFER_SIZE) == 0) {
        writeMessageTerminal(FORTUNE_MSG);
        writeMessageTerminal(RETURN_CODE_SUCCESS_MSG);
        return CONTINUE_SHELL;
    }

    // if 'exit' input
    if (strncmp(command, EXIT_CMD, BUFFER_SIZE) == 0)   {
        writeMessageTerminal(BYE_MSG);
        writeMessageTerminal(RETURN_CODE_SUCCESS_MSG);
        return STOP_SHELL;
    }

    // Otherwise, execute external Linux command  
    executeExternalCommand(command);
    //writeMessageTerminal(RETURN_CODE_SUCCESS_MSG);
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
        
        // Ctrl+D sends EOF (0) or read fails (< 0)
        if (bytes_read == 0) {
            writeMessageTerminal(BYE_MSG);
            writeMessageTerminal(RETURN_CODE_SUCCESS_MSG);
            break;
        }
        if (bytes_read < 0) {
            break;
        }

        //exit of the shell is 'exit' command 
        if (handleCommand(buffer) == STOP_SHELL) {
            break;
        }
        
    }
    return (EXIT_SUCCESS);

}