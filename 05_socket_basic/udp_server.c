#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9001
#define BUF_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr, client_addr;
    char buf[BUF_SIZE];
    socklen_t client_len = sizeof(client_addr);

    /* 1. UDP 소켓 생성 */
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket error");
        exit(1);
    }

    /* 2. 서버 주소 설정 */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    /* 3. bind */
    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind error");
        exit(1);
    }

    printf("UDP 서버 시작… 포트 %d\n", PORT);

    /* 4. 메시지 수신 */
    while (1) {
        int n = recvfrom(sock, buf, BUF_SIZE, 0,
                         (struct sockaddr*)&client_addr, &client_len);

        buf[n] = '\0';
        printf("클라이언트(%s:%d) → %s",
            inet_ntoa(client_addr.sin_addr),
            ntohs(client_addr.sin_port),
            buf);

        /* 필요하면 sendto로 다시 응답 가능 */
        sendto(sock, buf, n, 0,
               (struct sockaddr*)&client_addr, client_len);
    }

    close(sock);
    return 0;
}

