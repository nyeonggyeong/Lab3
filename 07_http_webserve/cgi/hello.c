#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("Content-Type: text/html; charset=UTF-8\r\n\r\n");
    printf("<h1>CGI 실행 성공!</h1>");
    printf("<p>REQUEST_METHOD = %s</p>", getenv("REQUEST_METHOD"));
    return 0;
}
