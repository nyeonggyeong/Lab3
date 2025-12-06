/* hellothreads.c */
/* pthread argument passing example */

#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

#define NUM_THREADS 3

void* hello_thread(void* arg)
{
    int id = (int)(long)arg;  // 안전한 형변환
    printf("Thread %d: Hello, World!\n", id);
    return arg;
}

int main()
{
    pthread_t tid[NUM_THREADS];
    int status;

    for (int i = 0; i < NUM_THREADS; i++) {
        status = pthread_create(
            &tid[i],
            NULL,
            hello_thread,
            (void*)(long)i    // 정수를 포인터로 전달하는 올바른 방식
        );
        if (status != 0) {
            fprintf(stderr, "Create thread %d: %d\n", i, status);
            exit(1);
        }
    }

    pthread_exit(NULL);
}

