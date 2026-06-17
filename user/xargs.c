//
// Created by yehonathan on 15/06/2026.
//
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

#include <stddef.h>


int
main(int argc, char *argv[])
{
    if (argc == 1) {
        fprintf(2, "Error: no arguments given\n");
        exit(0);
    }
    char buf[512], *read_to = buf, *arg_start = buf, **args = malloc(sizeof(void*)* 256);
    int last_arg;
    for (last_arg = 0; last_arg< argc-1; last_arg++) {
        args[last_arg] = malloc(strlen(argv[last_arg + 1]) + 1);
        strcpy(args[last_arg], argv[last_arg + 1]);
    }
    while(read(0, read_to, 1) == 1) {
        if (*read_to == '\n') {
            *read_to = '\0';
            args[last_arg] = malloc(strlen(arg_start) + 1);
            strcpy(args[last_arg], arg_start);
            last_arg++;
            arg_start = read_to+1;
        }
        read_to++;
    }
    *read_to = '\0';
    args[last_arg] = arg_start;
    args[last_arg+1] = NULL;
    exec(argv[1], args);
    fprintf(2, "Error: exec failed\n");
    exit(0);
}
