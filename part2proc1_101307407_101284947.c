#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    pid_t pid;
    int counter = 0;

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        printf("[CHILD] Executing Process 2 (proc2)\n");
        execl("./part2proc2_101307407_101284947", "part2proc2_101307407_101284947", NULL);
        perror("exec failed");
        exit(1);
    }
    else {
        while (1) {
            if (counter % 3 == 0) {
                printf("[PARENT PID=%d] Cycle=%d -> %d is a multiple of 3\n",
                       getpid(), counter, counter);
            } else {
                printf("[PARENT PID=%d] Cycle=%d\n", getpid(), counter);
            }
            counter++;
            sleep(1);
        }
    }

    return 0;
}
