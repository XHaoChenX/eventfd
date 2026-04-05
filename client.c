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
    int fd = open("tmp", O_RDONLY);
    if (fd == -1) { perror("open"); exit(1); }

    char *ptr = mmap(NULL, SHM_SIZE, PROT_READ, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); exit(1); }

    /* 加锁 */
    flock(fd, LOCK_SH);

    printf("从 tmp 读取: %s\n", ptr);

    /* 解锁 */
    flock(fd, LOCK_UN);

    munmap(ptr, SHM_SIZE);
    close(fd);
    return 0;
}
