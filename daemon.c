#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    pid_t pid;

    pid = fork();

    if (pid < 0) {
        printf("Fork failed\n");
        exit(1);
    }

    if (pid > 0) {
        printf("Parent process exiting. Child PID = %d\n", pid);
        exit(0); 
    }

    // Child becomes session leader (daemonize)
    if (setsid() < 0) {
        exit(1);
    }

    // Optional: change working directory to root
    chdir("/");

    // Optional: redirect file descriptors
    fclose(stdin);
    fclose(stdout);
    fclose(stderr);

    // Now daemon (child) keeps working
    while (1) {
        FILE *f = fopen("/tmp/daemon.log", "a+");
        if (f) {
            fprintf(f, "Daemon is alive. PID: %d\n", getpid());
            fclose(f);
        }
        sleep(5);
    }

    return 0;
}
