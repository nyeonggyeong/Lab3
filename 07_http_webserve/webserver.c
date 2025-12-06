#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>

#define PORT 8080

void run_cgi(int client, const char* path, const char* method, const char* body) {
    pid_t pid = fork();

    if (pid == 0) {
        dup2(client, STDOUT_FILENO);

        setenv("REQUEST_METHOD", method, 1);
        if (body) setenv("CONTENT_LENGTH", body ? "1" : "0", 1);

        execl(path, path, NULL);
        perror("execl 실패");
        exit(1);
    }
    else if (pid > 0) {
        waitpid(pid, NULL, 0);
    }
}

// HTTP 요청 처리 함수
void handle_client(int client) {
    char buffer[4096];
    int read_size = read(client, buffer, sizeof(buffer) - 1);

    if (read_size <= 0) return;
    buffer[read_size] = '\0';

    printf("===== 요청 수신 =====\n%s\n====================\n", buffer);

    char method[10], path[256];
    sscanf(buffer, "%s %s", method, path);

    char* body = strstr(buffer, "\r\n\r\n");
    if (body) body += 4;

    // CGI 처리
    if (strncmp(path, "/cgi/", 5) == 0) {
        char cgi_path[256];
        sprintf(cgi_path, "./cgi/%s", path + 5);

        dprintf(client, 
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=UTF-8\r\n\r\n"
        );

        run_cgi(client, cgi_path, method, body);
        return;
    }

    // GET 요청 처리
    if (strcmp(method, "GET") == 0) {
        dprintf(client,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=UTF-8\r\n\r\n"
            "<h1>GET 요청을 받았습니다!</h1>"
            "<p>요청된 경로: %s</p>",
            path
        );
    }
    
    // POST 요청 처리
    else if (strcmp(method, "POST") == 0) {
        dprintf(client,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: text/html; charset=UTF-8\r\n\r\n"
            "<h1>POST 요청 수신!</h1>"
            "<p>Body 데이터: %s</p>",
            body ? body : "(빈 본문)"
        );
    }
    
    else {
        dprintf(client,
            "HTTP/1.1 400 Bad Request\r\n"
            "Content-Type: text/html; charset=UTF-8\r\n\r\n"
            "<h1>지원하지 않는 메소드입니다.</h1>"
        );
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t len = sizeof(client_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_fd, 5);

    printf("웹서버 실행 중... http://localhost:%d\n", PORT);

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &len);
        handle_client(client_fd);
        close(client_fd);
    }

    close(server_fd);
    return 0;
}

