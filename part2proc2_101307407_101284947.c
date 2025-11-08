#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {
    int counter = 0;

    printf("[PROCESS 2 PID=%d] Starting decrementing loop\n", getpid());

    while (1) {
        if (counter % 3 == 0) {
            printf("[PROCESS 2 PID=%d] Cycle=%d -> %d is a multiple of 3\n",
                   getpid(), counter, counter);
        } else {
            printf("[PROCESS 2 PID=%d] Cycle=%d\n", getpid(), counter);
        }
        counter--;
        sleep(1);
    }

    return 0;
}
