#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int counter = 0;

    pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        printf("[CHILD] Executing Process 2 (part3proc2)\n");
        execl("./part3proc2_101307407_101284947", "part3proc2_101307407_101284947", NULL);
        perror("exec failed");
        exit(1);
    }
    else {
        int status;
        printf("[PARENT PID=%d] Waiting for child to finish...\n", getpid());
        wait(&status);
        printf("[PARENT PID=%d] Child has finished. Parent exiting.\n", getpid());
    }

    return 0;
}
