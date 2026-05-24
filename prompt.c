#include "main.h"
#include "buil_command.h"

char *external_cmd[155];

int status;

void scan_input(char *prompt, char *input_string)
{
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    signal(SIGCHLD, signal_handler);

    extract_external_commands(external_cmd);

    while (1)
    {
        printf(CYAN "%s" RESET " : ", prompt);

        fflush(stdout);

        scanf(" %[^\n]", input_string);

        if (strstr(input_string, "PS1") != NULL)
        {
            if (strchr(input_string, ' ') != NULL)
            {
                printf(RED "PS1: command not found\n" RESET);
                continue;
            }

            if (strncmp(input_string, "PS1=", 4) == 0)
            {
                strcpy(prompt, input_string + 4);
                strcpy(shell_prompt, prompt);
                continue;
            }

            printf(RED "PS1: command not found\n" RESET);
            continue;
        }

        char *command = get_command(input_string);

        int ret = check_command_type(command);

        if (ret == BUILTIN)
        {
            execute_internal_commands(input_string);
        }
        else if (ret == EXTERNAL)
        {
            child_pid = fork();

            if (child_pid == 0)
            {
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);

                execute_external_commands(input_string);
            }
            else if (child_pid > 0)
            {
                waitpid(child_pid, &status, WUNTRACED);

                if (WIFSTOPPED(status))
                {
                    printf(YELLOW "\nProcess stopped : %d\n" RESET, child_pid);
                }

                child_pid = 0;
            }
        }
        else
        {
            printf(RED "command not found\n" RESET);
        }
    }
}

void extract_external_commands(char **external_commands)
{
    char temp[100], ch;

    int fd, res, i = 0, j = 0;

    fd = open("external_command.txt", O_RDONLY);

    if (fd < 0)
    {
        printf(RED "Unable to open file\n" RESET);
        return;
    }

    while ((res = read(fd, &ch, 1)) > 0)
    {
        if (ch != '\n' && ch != '\r')
        {
            temp[j++] = ch;
        }
        else if (ch == '\n')
        {
            temp[j] = '\0';
            external_commands[i] = malloc(strlen(temp) + 1);
            strcpy(external_commands[i], temp);
            i++; j = 0;
        }
    }

    if (j > 0)
    {
        temp[j] = '\0';
        external_commands[i] = malloc(strlen(temp) + 1);
        strcpy(external_commands[i], temp);
        i++;
    }

    external_commands[i] = NULL;
    close(fd);
}

char *get_command(char *input_string)
{
    static char temp[100];

    int i = 0;

    while (input_string[i] != ' ' &&
           input_string[i] != '\0')
    {
        temp[i] = input_string[i];

        i++;
    }

    temp[i] = '\0';
    return temp;
}

int check_command_type(char *command)
{
    int i = 0;

    while (builtins[i] != NULL)
    {
        if (strcmp(builtins[i], command) == 0)
        {
            return BUILTIN;
        }
        i++;
    }

    i = 0;

    while (external_cmd[i] != NULL)
    {
        if (strcmp(external_cmd[i], command) == 0)
        {
            return EXTERNAL;
        }
        i++;
    }

    return NO_COMMAND;
}

void execute_internal_commands(char *input_string)
{
    if (strncmp(input_string, "exit", 4) == 0)
    {
        exit(0);
    }

    else if (strncmp(input_string, "cd", 2) == 0)
    {
        if (input_string[2] == '\0')
        {
            printf(RED "cd: missing argument\n" RESET);
        }
        else
        {
            char *path = input_string + 3;

            if (chdir(path) != 0)
            {
                perror("cd");
            }
        }
    }

    else if (strncmp(input_string, "pwd", 3) == 0)
    {
        char buff[100];

        getcwd(buff, sizeof(buff));

        printf(BLUE "%s\n" RESET, buff);
    }

    else if (strcmp(input_string, "echo $$") == 0)
    {
        printf(MAGENTA "%d\n" RESET, getpid());
    }

    else if (strcmp(input_string, "echo $?") == 0)
    {
        if (WIFEXITED(status))
        {
            printf(GREEN "%d\n" RESET, WEXITSTATUS(status));
        }
    }

    else if (strcmp(input_string, "echo $SHELL") == 0)
    {
        printf(CYAN "%s\n" RESET, getenv("SHELL"));
    }

    else
    {
        printf(RED "No command found\n" RESET);
    }
}

void execute_external_commands(char *input)
{
    char *cmd_list[10];

    int cmd_count = 0;

    char input_copy[100];

    strcpy(input_copy, input);

    char *part = strtok(input_copy, "|");

    while (part)
    {
        while (*part == ' ')
        {
            part++;
        }

        cmd_list[cmd_count++] = part;

        part = strtok(NULL, "|");
    }

    if (cmd_count == 1)
    {
        char *args[20];

        int index = 0;

        char cmd_copy[100];

        strcpy(cmd_copy, cmd_list[0]);

        char *word = strtok(cmd_copy, " ");

        while (word)
        {
            args[index++] = word;

            word = strtok(NULL, " ");
        }

        args[index] = NULL;

        execvp(args[0], args);

        printf(RED "ERROR : WRONG COMMAND USAGE\n" RESET);

        exit(1);
    }

    int pipe_fd[2];

    int old_read_fd = 0;

    for (int cmd_index = 0; cmd_index < cmd_count; cmd_index++)
    {
        pipe(pipe_fd);

        pid_t pid = fork();

        if (pid == 0)
        {
            if (cmd_index > 0)
            {
                dup2(old_read_fd, STDIN_FILENO);

                close(old_read_fd);
            }

            if (cmd_index < cmd_count - 1)
            {
                dup2(pipe_fd[1], STDOUT_FILENO);
            }

            close(pipe_fd[0]);

            char *args[20];

            int arg_index = 0;

            char cmd_copy[100];

            strcpy(cmd_copy, cmd_list[cmd_index]);

            char *word = strtok(cmd_copy, " ");

            while (word)
            {
                args[arg_index++] = word;

                word = strtok(NULL, " ");
            }

            args[arg_index] = NULL;

            execvp(args[0], args);

            printf(RED "ERROR : WRONG COMMAND USAGE\n" RESET);

            exit(1);
        }
        else
        {
            close(pipe_fd[1]);

            if (cmd_index > 0)
            {
                close(old_read_fd);
            }

            old_read_fd = pipe_fd[0];
        }
    }

    for (int i = 0; i < cmd_count; i++)
    {
        wait(NULL);
    }
}

void signal_handler(int sig_num)
{
    if (sig_num == SIGINT)
    {
        if (child_pid != 0)
        {
            kill(child_pid, SIGINT);
        }
        else
        {
            printf("\n" CYAN "%s" RESET " : ", shell_prompt);

            fflush(stdout);
        }
    }

    if (sig_num == SIGTSTP)
    {
        if (child_pid != 0)
        {
            kill(child_pid, SIGTSTP);

            printf(YELLOW "\nProcess stopped : %d\n" RESET, child_pid);
        }
        else
        {
            printf("\n" CYAN "%s" RESET " : ", shell_prompt);

            fflush(stdout);
        }
    }

    if (sig_num == SIGCHLD)
    {
        while (waitpid(-1, NULL, WNOHANG) > 0);
    }
}