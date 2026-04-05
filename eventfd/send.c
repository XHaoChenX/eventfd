/* 发送端：通过 unix socket 发送 eventfd */
#include <stdio.h>
#include <unistd.h>
#include <sys/eventfd.h>
#include <sys/socket.h>
#include <sys/un.h>

int main(void)
{
    int sock = socket(AF_UNIX, SOCK_STREAM, 0);
    struct sockaddr_un addr = { .sun_family = AF_UNIX, .sun_path = "/tmp/eventfd_test" };
    connect(sock, (struct sockaddr *)&addr, sizeof(addr));

    int efd = eventfd(0, 0);

    struct msghdr msg = {0};
    char cmsgbuf[CMSG_SPACE(sizeof(int))];
    msg.msg_control = cmsgbuf;
    msg.msg_controllen = sizeof(cmsgbuf);
    struct cmsghdr *cmsg = CMSG_FIRSTHDR(&msg);
    cmsg->cmsg_level = SOL_SOCKET;
    cmsg->cmsg_type = SCM_RIGHTS;
    cmsg->cmsg_len = CMSG_LEN(sizeof(int));
    *(int *)CMSG_DATA(cmsg) = efd;
    sendmsg(sock, &msg, 0);

    write(efd, &(uint64_t){1}, sizeof(uint64_t));
    printf("已发送\n");

    close(efd);
    close(sock);
}
