/* chat_server.c
 * select()를 이용한 다중 클라이언트 채팅 서버
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <sys/socket.h>

#define PORT 9002
#define BUF_SIZE 1024

int main() {
    int listener, newfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen;
    char buf[BUF_SIZE];

    fd_set master, read_fds;
    int fdmax;
    int i, j, nbytes;

    /* 1. 리스닝 소켓 생성 */
    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) {
        perror("socket");
        exit(1);
    }

    /* 소켓 재사용 옵션 설정 (서버 재실행 편하게) */
    int opt = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    /* 2. 서버 주소 설정 및 bind */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listener, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    /* 3. listen */
    if (listen(listener, 10) < 0) {
        perror("listen");
        exit(1);
    }

    printf("채팅 서버 시작 (포트 %d)\n", PORT);

    /* 4. fd_set 초기화 */
    FD_ZERO(&master);
    FD_ZERO(&read_fds);

    FD_SET(listener, &master);
    fdmax = listener;

    /* 5. 메인 루프: select로 소켓 이벤트 감시 */
    while (1) {
        read_fds = master;

        if (select(fdmax + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(1);
        }

        /* 어떤 소켓에 이벤트가 생겼는지 확인 */
        for (i = 0; i <= fdmax; i++) {
            if (FD_ISSET(i, &read_fds)) {
                /* 새 연결 요청 */
                if (i == listener) {
                    addrlen = sizeof(client_addr);
                    newfd = accept(listener, (struct sockaddr *)&client_addr, &addrlen);
                    if (newfd == -1) {
                        perror("accept");
                    } else {
                        FD_SET(newfd, &master);
                        if (newfd > fdmax) fdmax = newfd;

                        printf("새 클라이언트 접속: fd=%d, %s:%d\n",
                               newfd,
                               inet_ntoa(client_addr.sin_addr),
                               ntohs(client_addr.sin_port));

                        snprintf(buf, BUF_SIZE, "서버: 새로운 사용자가 입장했습니다. (fd=%d)\n", newfd);
                        /* 다른 클라이언트들에게 입장 메시지 브로드캐스트 */
                        for (j = 0; j <= fdmax; j++) {
                            if (FD_ISSET(j, &master)) {
                                if (j != listener && j != newfd) {
                                    send(j, buf, strlen(buf), 0);
                                }
                            }
                        }
                    }
                }
                /* 기존 클라이언트의 메시지 */
                else {
                    nbytes = recv(i, buf, BUF_SIZE, 0);
                    if (nbytes <= 0) {
                        /* 연결 종료 또는 에러 */
                        if (nbytes == 0) {
                            printf("클라이언트 종료: fd=%d\n", i);
                        } else {
                            perror("recv");
                        }
                        close(i);
                        FD_CLR(i, &master);
                    } else {
                        buf[nbytes] = '\0';
                        printf("fd=%d 로부터 수신: %s", i, buf);

                        /* 모든 다른 클라이언트에게 브로드캐스트 */
                        for (j = 0; j <= fdmax; j++) {
                            if (FD_ISSET(j, &master)) {
                                if (j != listener && j != i) {
                                    send(j, buf, nbytes, 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    close(listener);
    return 0;
}

