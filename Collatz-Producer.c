#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

#define SHM_NAME "/collatz_shm"
#define SIZE 4096

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s <positive integer>\n", argv[0]);
        return 1;
    }

    int number = atoi(argv[1]);

    if (number <= 0) {
        printf("Error: Input must be a positive integer.\n");
        return 1;
    }

    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd < 0) {
        perror("shm_open");
        return 1;
    }

    ftruncate(shm_fd, SIZE);

    void *ptr = mmap(0, SIZE, PROT_WRITE, MAP_SHARED, shm_fd, 0);

    if (ptr == MAP_FAILED) {
        perror("mmap");
        return 1;
    }

    char buffer[SIZE];
    buffer[0] = '\0';

    int current = number;
    char temp[64];

    while (1) {
        sprintf(temp, "%d", current);
        strcat(buffer, temp);

        if (current == 1)
            break;

        strcat(buffer, ", ");

        if (current % 2 == 0)
            current = current / 2;
        else
            current = 3 * current + 1;
    }

    sprintf(ptr, "%s", buffer);

    printf("Producer: Writing the sequence to the shared-memory object is done!\n");

    return 0;
}
