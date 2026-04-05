#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/fcntl.h>
#include <sys/file.h>
#include <sys/types.h>

#define SHM_SIZE 128

int main() {
    int fd = open("tmp", O_CREAT | O_RDWR, 0666);
    if (fd == -1) { perror("open"); exit(1); }

    if (ftruncate(fd, SHM_SIZE) == -1) { perror("ftruncate"); exit(1); }

    char *ptr = mmap(NULL, SHM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); exit(1); }

    /* 加锁 */
    flock(fd, LOCK_EX);

    strcpy(ptr, "Hello from server!");
    printf("已写入 tmp\n");

    /* 解锁 */
    flock(fd, LOCK_UN);

    sleep(2);

    munmap(ptr, SHM_SIZE);
    close(fd);
    return 0;
}
