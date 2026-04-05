/* 接收端：通过 unix socket 接收 eventfd */
#include <stdio.h>
#include <unistd.h>
#include <sys/eventfd.h>
#include <sys/socket.h>
#include <sys/un.h>

int main(void)
{
    unlink("/tmp/eventfd_test");
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr = { .sun_family = AF_UNIX, .sun_path = "/tmp/eventfd_test" };
    bind(sock, (struct sockaddr *)&addr, sizeof(addr));
    listen(sock, 1);
    int client = accept(sock, NULL, NULL);

    struct msghdr msg = {0};
    char cmsgbuf[CMSG_SPACE(sizeof(int))];
    msg.msg_control = cmsgbuf;
    msg.msg_controllen = sizeof(cmsgbuf);
    msg.msg_iovlen = 1;
    recvmsg(client, &msg, 0);
    int efd = *(int *)CMSG_DATA(CMSG_FIRSTHDR(&msg));

    uint64_t u;
    read(efd, &u, sizeof(u));
    printf("收到\n");
}
