#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <ctype.h>

#define SIZE 1024

int main() {

    int pipe1[2];
    int pipe2[2];

    pipe(pipe1);
    pipe(pipe2);

    pid_t pid = fork();

    if (pid > 0) {
        // Parent
        close(pipe1[0]);
        close(pipe2[1]);

        char message[SIZE];

        printf("Please input a character string:\n");
        fgets(message, SIZE, stdin);

        message[strcspn(message, "\n")] = '\0';

        printf("Parent:  Write the message to the Pipe 1.\n");
        write(pipe1[1], message, strlen(message) + 1);

        char modified[SIZE];
        read(pipe2[0], modified, SIZE);

        printf("Parent:  Read the modified message from the Pipe 2: %s.\n", modified);

        wait(NULL);

    } else if (pid == 0) {
        // Child
        close(pipe1[1]);
        close(pipe2[0]);

        char message[SIZE];
        read(pipe1[0], message, SIZE);

        printf("Child:  Read the message from the Pipe 1: %s.\n", message);

        for (int i = 0; message[i] != '\0'; i++) {
            if (isupper(message[i]))
                message[i] = tolower(message[i]);
            else if (islower(message[i]))
                message[i] = toupper(message[i]);
        }

        printf("Child:  Write the modified message to the Pipe 2.\n");
        write(pipe2[1], message, strlen(message) + 1);

        exit(0);
    }

    return 0;
}
