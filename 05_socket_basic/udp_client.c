#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9001
#define BUF_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buf[BUF_SIZE];

    /* 1. UDP 소켓 생성 */
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket error");
        exit(1);
    }

    /* 2. 서버 주소 설정 */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(PORT);

    printf("UDP 클라이언트 실행\n");

    while (1) {
        printf("메시지 입력: ");
        fgets(buf, BUF_SIZE, stdin);

        if (strcmp(buf, "exit\n") == 0)
            break;

        /* sendto 사용 */
        sendto(sock, buf, strlen(buf), 0,
               (struct sockaddr*)&server_addr, sizeof(server_addr));

        /* 서버 응답 받기 */
        int n = recvfrom(sock, buf, BUF_SIZE, 0, NULL, NULL);
        buf[n] = '\0';

        printf("서버 응답: %s", buf);
    }

    close(sock);
    return 0;
}

