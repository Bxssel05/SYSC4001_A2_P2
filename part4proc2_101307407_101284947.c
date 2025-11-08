#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main() {
    key_t key = 1234;
    int shmid;
    int *shared;

    shmid = shmget(key, 2 * sizeof(int), 0666);
    if (shmid < 0) {
        perror("shmget failed");
        exit(1);
    }

    shared = (int *)shmat(shmid, NULL, 0);
    if (shared == (int *)-1) {
        perror("shmat failed");
        exit(1);
    }

    printf("[PROCESS 2 PID=%d] Attached to shared memory (key=%d)\n", getpid(), key);

    while (1) {
        int multiple = shared[0];
        int counter  = shared[1];

        if (counter > 500) {
            printf("[PROCESS 2 PID=%d] counter>500 → exiting.\n", getpid());
            break;
        }

        if (counter > 100) {
            if (counter % multiple == 0)
                printf("[PROCESS 2 PID=%d] counter=%d (multiple of %d)\n",
                       getpid(), counter, multiple);
            else
                printf("[PROCESS 2 PID=%d] counter=%d\n", getpid(), counter);
        }

        sleep(1);
    }

    shmdt(shared);
    return 0;
}
