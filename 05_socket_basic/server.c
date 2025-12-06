#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 9000
#define BUF_SIZE 1024

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buf[BUF_SIZE];

    /* 1. 소켓 생성 */
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket error");
        exit(1);
    }

    /* 2. 서버 주소 설정 */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    /* 3. bind */
    if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind error");
        exit(1);
    }

    /* 4. listen */
    if (listen(server_fd, 5) < 0) {
        perror("listen error");
        exit(1);
    }

    printf("TCP 서버 실행 중… 포트 %d\n", PORT);

    while (1) {
        client_len = sizeof(client_addr);

        /* 5. accept */
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept error");
            continue;
        }

        printf("클라이언트 접속: %s\n", inet_ntoa(client_addr.sin_addr));

        while (1) {
            int n = read(client_fd, buf, BUF_SIZE);
            if (n <= 0) break;

            buf[n] = '\0';
            printf("수신: %s", buf);

            /* 에코 전송 */
            write(client_fd, buf, n);
        }

        close(client_fd);
        printf("클라이언트 연결 종료\n");
    }

    close(server_fd);
    return 0;
}

