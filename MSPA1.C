#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main() {
    pid_t pid;

    pid = fork(); // Create child process

    if (pid < 0) {
        printf("Fork failed\n");
        return 1;
    }
    else if (pid == 0) {
        // Child process
        printf("Child PID before exec: %d\n", getpid());

        // Replace child process with 'date' command
        execl("/bin/date", "date", NULL);

        // This line executes only if exec fails
        printf("Exec failed\n");
    }
    else {
        // Parent process
        wait(NULL); // Wait for child to finish
        printf("Parent PID: %d\n", getpid());
        printf("Child process completed\n");
    }

    return 0;
}

