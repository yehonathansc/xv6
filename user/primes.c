//
// Created by yehonathan on 12/06/2026.
//
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int fd[2], prev, p, num;
    pipe(fd);
    for (int j = 2; j < 35; j++) {
        write(fd[1], &j, 4);
    }
    close(fd[1]);
    prev = fd[0];
    while (read(prev, &p, 4) == 4) {
        printf("prime %d\n", p);
        pipe(fd);
        int pid = fork();
        if (pid == 0) {
            close(prev);
            close(fd[1]);
            prev = fd[0];
        }
        else {
            while (read(prev, &num, 4) == 4) {
                if (num % p != 0) write(fd[1], &num, 4);
            }
            close(prev);
            close(fd[0]);
            close(fd[1]);
            int e;
            wait(&e);
            exit(0);
        }
    }
    close(prev);
    close(fd[0]);
    close(fd[1]);
    exit(0);
}