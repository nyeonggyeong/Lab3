#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

/* 0 = parent 차례, 1 = child 차례 */
int flag = 0;   

void* parent_thread(void* arg)
{
    for (int i = 0; i < 10; i++) {
        pthread_mutex_lock(&mutex);

        /* parent 차례가 아닐 경우 기다림 */
        while (flag != 0)
            pthread_cond_wait(&cond, &mutex);

        printf("hello parent\n");

        flag = 1;  // child 차례로 변경
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void* child_thread(void* arg)
{
    for (int i = 0; i < 10; i++) {
        pthread_mutex_lock(&mutex);

        /* child 차례가 아닐 경우 기다림 */
        while (flag != 1)
            pthread_cond_wait(&cond, &mutex);

        printf("hello child\n");

        flag = 0;  // parent 차례로 변경
        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main()
{
    pthread_t parent_tid, child_tid;

    /* 쓰레드 생성 */
    pthread_create(&parent_tid, NULL, parent_thread, NULL);
    pthread_create(&child_tid, NULL, child_thread, NULL);

    /* 쓰레드 종료 대기 */
    pthread_join(parent_tid, NULL);
    pthread_join(child_tid, NULL);

    return 0;
}

