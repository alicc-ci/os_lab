#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(void) {
    int c2f[2];
    int f2c[2];
    int parent_pid;
    char buf;

    if (pipe(c2f) < 0 || pipe(f2c) < 0) {
        fprintf(2, "pipe creation failed\n");
        exit(1);
    }

    int pid = fork();
    if (pid < 0) {
        fprintf(2, "fork failed\n");
        exit(1);
    } else if (pid == 0) {
        close(f2c[1]);
        if (read(f2c[0], &parent_pid, sizeof(parent_pid)) != sizeof(parent_pid)) {
            fprintf(2, "child read parent pid failed\n");
            exit(1);
        }
        if (read(f2c[0], &buf, 1) != 1) {
            fprintf(2, "child read from f2c failed\n");
            exit(1);
        }
        close(f2c[0]);

        printf("%d: received ping from pid %d\n", getpid(), parent_pid);

        close(c2f[0]);
        if (write(c2f[1], &buf, 1) != 1) {
            fprintf(2, "child write to c2f failed\n");
            exit(1);
        }
        close(c2f[1]);
        exit(0);
    } else {
        close(f2c[0]);
        parent_pid = getpid();
        if (write(f2c[1], &parent_pid, sizeof(parent_pid)) != sizeof(parent_pid)) {
            fprintf(2, "parent write pid failed\n");
            exit(1);
        }
        if (write(f2c[1], &buf, 1) != 1) {
            fprintf(2, "parent write to f2c failed\n");
            exit(1);
        }
        close(f2c[1]);

        close(c2f[1]);
        if (read(c2f[0], &buf, 1) != 1) {
            fprintf(2, "parent read from c2f failed\n");
            exit(1);
        }
        close(c2f[0]);

        printf("%d: received pong from pid %d\n", getpid(), pid);

        wait(0);
    }

    exit(0);
}
