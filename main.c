/*
    Name: Amit Singh
    Date: 16/05/2026
    Title: Minishell

    Algorithm

    STEP 1: Start the minishell program and initialize the shell prompt.
    STEP 2: Register signal handlers for SIGINT, SIGTSTP, and SIGCHLD.
    STEP 3: Read all external commands from external_command.txt and store them in an array.
    STEP 4: Enter into an infinite loop to continuously execute the shell.
    STEP 5: Display the shell prompt on the terminal.
    STEP 6: Read the complete command entered by the user.
    STEP 7: Check whether the user entered a PS1= command to change the shell prompt.
    STEP 8: If the PS1= format is valid, update the shell prompt; otherwise print an error message.
    STEP 9: Extract the first word from the input command using get_command().
    STEP 10: Check whether the extracted command is a builtin command.
    STEP 11: If not builtin, check whether it is an external command.
    STEP 12: If the command is invalid, print command not found.
    STEP 13: If the command is a builtin command, execute it directly using execute_internal_commands().
    STEP 14: If the command is an external command, create a child process using fork().
    STEP 15: Inside the child process, restore default signal behavior using SIG_DFL.
    STEP 16: Check whether the command contains pipes (|).
    STEP 17: If no pipe exists, split the command into arguments and execute it using execvp().
    STEP 18: If pipes exist, split the input into multiple commands using strtok().
    STEP 19: Create pipes using pipe() for communication between processes.
    STEP 20: Create child processes for every command in the pipeline using fork().
    STEP 21: Redirect standard input using dup2() for commands receiving input from previous pipes.
    STEP 22: Redirect standard output using dup2() for commands sending output to next pipes.
    STEP 23: Close unused pipe ends in both parent and child processes.
    STEP 24: Split each command into arguments and execute them using execvp().
    STEP 25: Parent process waits for all child processes using wait() or waitpid().
    STEP 26: When Ctrl + C is pressed, send SIGINT to the running child process using kill().
    STEP 27: When Ctrl + Z is pressed, send SIGTSTP to stop the foreground process.
    STEP 28: Use SIGCHLD handler with waitpid(WNOHANG) to avoid zombie processes.
    STEP 29: After command execution completes, display the prompt again.
    STEP 30: Continue the loop until the user enters the exit command.

*/
#include "main.h"

pid_t child_pid = 0;
char shell_prompt[100];

int main()
{
    strcpy(shell_prompt, "minishell$");
    
    char input_string[100];

    system("clear");
    scan_input(shell_prompt, input_string);
}