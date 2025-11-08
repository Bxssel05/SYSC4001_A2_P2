#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

void sem_wait(int semid) {
    struct sembuf op = {0, -1, 0};
    semop(semid, &op, 1);
}

void sem_signal(int semid) {
    struct sembuf op = {0, 1, 0};
    semop(semid, &op, 1);
}

int main() {
    key_t key = 5678;
    int shmid, semid;
    int *shared;

    shmid = shmget(key, 2 * sizeof(int), 0666);
    if (shmid < 0) { perror("shmget failed"); exit(1); }

    semid = semget(key, 1, 0666);
    if (semid < 0) { perror("semget failed"); exit(1); }

    shared = (int *)shmat(shmid, NULL, 0);
    if (shared == (int *)-1) { perror("shmat failed"); exit(1); }

    printf("[PROCESS 2 PID=%d] Attached to shared memory + semaphore.\n", getpid());

    while (1) {
        sem_wait(semid);

        int multiple = shared[0];
        int counter = shared[1];

        if (counter > 100) {
            if (counter % multiple == 0)
                printf("[PROCESS 2 PID=%d] counter=%d (multiple of %d)\n", getpid(), counter, multiple);
            else
                printf("[PROCESS 2 PID=%d] counter=%d\n", getpid(), counter);
        }

        if (counter > 500) {
            sem_signal(semid);
            printf("[PROCESS 2] counter>500 → exiting.\n");
            break;
        }

        sem_signal(semid);
        usleep(150000);
    }

    shmdt(shared);
    return 0;
}
