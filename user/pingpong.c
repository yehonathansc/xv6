//
// Created by yehonathan on 12/06/2026.
//
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    char passed_byte = 'B';
    int fd_1[2], fd_2[2];
    pipe(fd_1); pipe(fd_2);
    int pid = fork();
    if (pid == 0) {
        char c;
        read(fd_1[0], &c, 1);
        if (c == passed_byte)
            printf("%d: received ping\n", getpid());
        else {
            fprintf(2, "Error: failure exchanging bytes\n");
            exit(1);
        }
        write(fd_2[1], &c, 1);
        close(fd_1[0]);
        close(fd_1[1]);
        close(fd_2[0]);
        close(fd_2[1]);
        exit(0);
    }
    else {
        char c;
        write(fd_1[1], &passed_byte, 1);
        int exit_code;
        wait(&exit_code);
        if (exit_code == 1) exit(1);
        read(fd_2[0], &c, 1);
        if (c == passed_byte)
            printf("%d: received pong\n", getpid());
        else {
            fprintf(2, "Error: failure exchanging bytes\n");
            exit(1);
        }
        close(fd_1[0]);
        close(fd_1[1]);
        close(fd_2[0]);
        close(fd_2[1]);
        exit(0);
    }
}