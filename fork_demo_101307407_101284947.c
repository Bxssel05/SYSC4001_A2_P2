#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main(){
	pid_t pid;
	int count = 0;
	
	pid = fork();

	if (pid < 0) {
		perror("fork failed");
		exit(1);
	}
	else if (pid == 0) {
		while (1) {
			printf("[CHILD PID=%d] Count = %d\n", getpid(), count++);
			sleep(1);
		}
	}
	else {
		while (1) {
			printf("[PARENT PID=%d] Count = %d\n", getpid(), count++);
			sleep(1);
		}
	}

	return 0;
}
