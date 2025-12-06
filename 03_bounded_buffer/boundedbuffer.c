/* boundedbuffer.c */
/* bounded buffer example - multi producer / consumer version
 * PDF 10장 boundedbuffer.c 예제를 기반으로,
 * 생산자/소비자 쓰레드를 각각 2개 이상으로 확장한 코드
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE 20
#define NUM_PRODUCERS 2
#define NUM_CONSUMERS 2

typedef struct {
    int item[BUFFER_SIZE];
    int totalitems;
    int in, out;
    pthread_mutex_t mutex;
    pthread_cond_t full;   // 버퍼에 데이터가 하나 이상 있음
    pthread_cond_t empty;  // 버퍼에 빈 공간이 하나 이상 있음
} buffer_t;

/* 전역 버퍼 (PDF 스타일 초기화) */
buffer_t bb = {
    .item = {0},
    .totalitems = 0,
    .in = 0,
    .out = 0,
    .mutex = PTHREAD_MUTEX_INITIALIZER,
    .full = PTHREAD_COND_INITIALIZER,
    .empty = PTHREAD_COND_INITIALIZER
};

/* 랜덤 아이템 생성 (PDF: produce_item과 비슷하게 구성) */
int produce_item(void)
{
    int item = (int)(100.0 * rand() / (RAND_MAX + 1.0));
    sleep((unsigned long)(5.0 * rand() / (RAND_MAX + 1.0))); // 0~5초 사이 sleep
    printf("produce_item: item=%d\n", item);
    return item;
}

/* 소비 시 딜레이 + 출력 (PDF: consume_item과 유사) */
void consume_item(int item)
{
    sleep((unsigned long)(5.0 * rand() / (RAND_MAX + 1.0)));
    printf("\t\tconsume_item: item=%d\n", item);
}

/* 버퍼에 아이템 삽입 (PDF insert_item 로직 기반) */
int insert_item(int item)
{
    int status;

    status = pthread_mutex_lock(&bb.mutex);
    if (status != 0) return status;

    /* 버퍼가 가득 차면(empty가 아니므로) empty 조건변수에서 대기 */
    while (bb.totalitems >= BUFFER_SIZE) {
        status = pthread_cond_wait(&bb.empty, &bb.mutex);
        if (status != 0) {
            pthread_mutex_unlock(&bb.mutex);
            return status;
        }
    }

    bb.item[bb.in] = item;
    bb.in = (bb.in + 1) % BUFFER_SIZE;
    bb.totalitems++;

    /* 소비자에게 "데이터 있음" 신호 */
    status = pthread_cond_signal(&bb.full);
    if (status != 0) {
        pthread_mutex_unlock(&bb.mutex);
        return status;
    }

    return pthread_mutex_unlock(&bb.mutex);
}

/* 버퍼에서 아이템 꺼내기 (PDF remove_item 로직 기반) */
int remove_item(int *temp)
{
    int status;

    status = pthread_mutex_lock(&bb.mutex);
    if (status != 0) return status;

    /* 버퍼가 비었으면(full이 아니므로) full 조건변수에서 대기 */
    while (bb.totalitems <= 0) {
        status = pthread_cond_wait(&bb.full, &bb.mutex);
        if (status != 0) {
            pthread_mutex_unlock(&bb.mutex);
            return status;
        }
    }

    *temp = bb.item[bb.out];
    bb.out = (bb.out + 1) % BUFFER_SIZE;
    bb.totalitems--;

    /* 생산자에게 "빈 공간 있음" 신호 */
    status = pthread_cond_signal(&bb.empty);
    if (status != 0) {
        pthread_mutex_unlock(&bb.mutex);
        return status;
    }

    return pthread_mutex_unlock(&bb.mutex);
}

/* 생산자 쓰레드 함수 (PDF producer() 기반, 다중 ID 출력) */
void *producer(void *arg)
{
    long id = (long)arg;
    int item;

    while (1) {
        item = produce_item();
        if (insert_item(item) != 0) {
            fprintf(stderr, "Producer %ld: insert_item error\n", id);
        } else {
            printf("Producer %ld: inserted %d (totalitems=%d)\n",
                   id, item, bb.totalitems);
        }
    }
    return NULL;
}

/* 소비자 쓰레드 함수 (PDF consumer() 기반, 다중 ID 출력) */
void *consumer(void *arg)
{
    long id = (long)arg;
    int item;

    while (1) {
        if (remove_item(&item) != 0) {
            fprintf(stderr, "Consumer %ld: remove_item error\n", id);
        } else {
            printf("Consumer %ld: removed %d (totalitems=%d)\n",
                   id, item, bb.totalitems);
            consume_item(item);
        }
    }
    return NULL;
}

int main(void)
{
    pthread_t prod_tid[NUM_PRODUCERS];
    pthread_t cons_tid[NUM_CONSUMERS];
    int status;

    srand(time(NULL));

    /* 생산자 쓰레드 생성 (최소 2개) */
    for (long i = 0; i < NUM_PRODUCERS; i++) {
        status = pthread_create(&prod_tid[i], NULL, producer, (void *)i);
        if (status != 0) {
            fprintf(stderr, "Create producer thread %ld: %d\n", i, status);
            exit(1);
        }
    }

    /* 소비자 쓰레드 생성 (최소 2개) */
    for (long i = 0; i < NUM_CONSUMERS; i++) {
        status = pthread_create(&cons_tid[i], NULL, consumer, (void *)i);
        if (status != 0) {
            fprintf(stderr, "Create consumer thread %ld: %d\n", i, status);
            exit(1);
        }
    }

    /* 이 프로그램은 무한 루프 구조라, 메인도 종료되지 않도록 pthread_exit 사용 */
    pthread_exit(NULL);
}

