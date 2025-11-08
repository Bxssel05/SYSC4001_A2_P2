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

    shmid = shmget(key, 2 * sizeof(int), 0666 | IPC_CREAT);
    if (shmid < 0) {
        perror("shmget failed");
        exit(1);
    }

    shared = (int *)shmat(shmid, NULL, 0);
    if (shared == (int *)-1) {
        perror("shmat failed");
        exit(1);
    }

    shared[0] = 3;
    shared[1] = 0;

    printf("[PARENT PID=%d] Shared memory created (key=%d, id=%d)\n", getpid(), key, shmid);
    printf("[PARENT] multiple=%d  counter=%d\n", shared[0], shared[1]);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        printf("[CHILD] Executing part4proc2...\n");
        execl("./part4proc2_101307407_101284947", "part4proc2_101307407_101284947", NULL);
        perror("exec failed");
        exit(1);
    }
    else {
        while (shared[1] <= 500) {
            shared[1]++;
            printf("[PARENT PID=%d] counter=%d\n", getpid(), shared[1]);
            sleep(1);
        }
        printf("[PARENT] counter exceeded 500 → ending.\n");

        shmdt(shared);
        shmctl(shmid, IPC_RMID, NULL);
    }

    return 0;
}
