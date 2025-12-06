/* jointhread.c */
/* pthread join example */

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>   // exit(), atoi()

void *join_thread(void *arg)
{
    // arg는 void* 이므로 long으로 변환해야 함
    pthread_exit(arg);
}

int main(int argc, char* argv[])
{
    pthread_t tid;
    int status;
    long arg;       // ★ int가 아니라 long 사용
    void *result;

    if (argc < 2) {
        fprintf(stderr, "Usage: jointhread number\n");
        exit(1);
    }

    arg = atol(argv[1]);  // ★ atoi → atol (long 변환)

    /* 쓰레드 생성 */
    status = pthread_create(&tid, NULL, join_thread, (void*)arg);
    if (status != 0) {
        fprintf(stderr, "Create thread: %d\n", status);
        exit(1);
    }

    status = pthread_join(tid, &result);
    if (status != 0) {
        fprintf(stderr, "Join thread: %d\n", status);
        exit(1);
    }

    return (int)(long)result;
}

