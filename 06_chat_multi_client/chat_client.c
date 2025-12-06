/* chat_client.c
 * select()를 사용해 키보드 입력과 서버 소켓을 동시에 처리하는 채팅 클라이언트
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
    int sock;
    struct sockaddr_in server_addr;
    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];

    fd_set read_fds;
    int fdmax;

    /* 1. 소켓 생성 */
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    /* 2. 서버 주소 설정 */
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // 필요시 서버 IP로 수정
    server_addr.sin_port = htons(PORT);

    /* 3. 서버 접속 */
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    printf("채팅 서버 접속 완료 (포트 %d)\n", PORT);
    printf("메시지를 입력하세요. 종료하려면 /quit 입력.\n");

    /* 4. 메인 루프: stdin(키보드) + 소켓을 select로 감시 */
    while (1) {
        FD_ZERO(&read_fds);
        FD_SET(0, &read_fds);      // stdin
        FD_SET(sock, &read_fds);   // 서버 소켓
        fdmax = sock;

        if (select(fdmax + 1, &read_fds, NULL, NULL, NULL) == -1) {
            perror("select");
            exit(1);
        }

        /* 1) 사용자 입력 처리 */
        if (FD_ISSET(0, &read_fds)) {
            if (fgets(send_buf, BUF_SIZE, stdin) == NULL) {
                continue;
            }

            if (strcmp(send_buf, "/quit\n") == 0) {
                printf("연결을 종료합니다.\n");
                break;
            }

            send(sock, send_buf, strlen(send_buf), 0);
        }

        /* 2) 서버에서 온 메시지 처리 */
        if (FD_ISSET(sock, &read_fds)) {
            int n = recv(sock, recv_buf, BUF_SIZE, 0);
            if (n <= 0) {
                if (n == 0) {
                    printf("서버와의 연결이 종료되었습니다.\n");
                } else {
                    perror("recv");
                }
                break;
            }
            recv_buf[n] = '\0';
            printf("[SERVER/BROADCAST] %s", recv_buf);
        }
    }

    close(sock);
    return 0;
}

