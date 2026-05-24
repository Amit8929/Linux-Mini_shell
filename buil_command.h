#include "main.h"

char *builtins[] = {"echo", "printf", "read", "cd", "pwd", "pushd", "popd", "dirs", "let", "eval",
					"set", "unset", "export", "declare", "typeset", "readonly", "getopts", "source",
					"exit", "exec", "shopt", "caller", "true", "type", "hash", "bind", "help", NULL};


                // while(1)

    // print the prompt
    // read the input string from the user
    // check the input string is PS1 or not
    // if yes validate for new_prompt
        // if valid update the prompt with input string
        // invalid command not found, back to prompting
    // if no continue

    // char *cmd = get_cmd(inputstring);
        // declare static char str[100];
        // inside get_cmd get the cmd from inputstring
        // return the cmd to the function address
    // int ret = check_cmd_type(cmd);
        // check the cmd in builtin or not if found return BUILTIN
        // if not found check in external_cmd or not if foudn return EXTERNAL else NO_COMMAND


