#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>
#include <sys/wait.h>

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

    shmid = shmget(key, 2 * sizeof(int), 0666 | IPC_CREAT);
    if (shmid < 0) { perror("shmget failed"); exit(1); }

    shared = (int *)shmat(shmid, NULL, 0);
    if (shared == (int *)-1) { perror("shmat failed"); exit(1); }

    shared[0] = 3;
    shared[1] = 0;

    semid = semget(key, 1, 0666 | IPC_CREAT);
    if (semid < 0) { perror("semget failed"); exit(1); }

    if (semctl(semid, 0, SETVAL, 1) < 0) {
        perror("semctl failed");
        exit(1);
    }

    printf("[PARENT PID=%d] Shared memory + semaphore initialized.\n", getpid());

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }
    else if (pid == 0) {
        printf("[CHILD] Executing part5proc2...\n");
        execl("./part5proc2_101307407_101284947", "part5proc2_101307407_101284947", NULL);
        perror("exec failed");
        exit(1);
    }
    else {
        while (1) {
            sem_wait(semid);
            shared[1]++;

            printf("[PARENT PID=%d] counter=%d\n", getpid(), shared[1]);
            fflush(stdout);

            if (shared[1] > 500) {
                sem_signal(semid);
                break;
            }

            sem_signal(semid);
            usleep(100000);
        }

        wait(NULL);
        shmdt(shared);
        shmctl(shmid, IPC_RMID, NULL);
        semctl(semid, 0, IPC_RMID);
        printf("[PARENT] Cleanup complete. Exiting.\n");
    }

    return 0;
}
