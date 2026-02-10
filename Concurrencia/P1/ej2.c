#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#ifndef NUM_THREADS_A
#define NUM_THREADS_A 4
#endif
#ifndef NUM_THREADS_B
#define NUM_THREADS_B NUM_THREADS_A
#endif
#ifndef ITERATIONS
#define ITERATIONS 10000
#endif
#ifndef SLEEP_NS
#define SLEEP_NS 1000L
#endif

typedef struct {
    volatile int *inc;
    volatile int *dec;
    int iterations;
    long sleep_ns;
    int id;
    int on_heap;
} thread_args_t;

static void *thread_worker(void *arg){
    thread_args_t *args = (thread_args_t *)arg;
    struct timespec ts = {0, args->sleep_ns};
    for(int i = 0; i < args->iterations; ++i){
        (*args->inc)++;
        (*args->dec)--;
        if (args->sleep_ns > 0) nanosleep(&ts, NULL);
    }
    if (args->on_heap) free(args);
    return NULL;
}

int main(void){
    volatile int a = 0;
    volatile int b = 0;
    pthread_t threads_a[NUM_THREADS_A];
    pthread_t threads_b[NUM_THREADS_B];

    for(int i = 0; i < NUM_THREADS_A; ++i){
        thread_args_t *args = malloc(sizeof(thread_args_t));
        if (!args){ perror("malloc"); return EXIT_FAILURE; }
        args->inc = &a; args->dec = &b; args->iterations = ITERATIONS; args->sleep_ns = SLEEP_NS; args->id = i; args->on_heap = 1;
        if (pthread_create(&threads_a[i], NULL, thread_worker, args) != 0){ perror("pthread_create"); free(args); return EXIT_FAILURE; }
    }

    thread_args_t args_b[NUM_THREADS_B];
    for(int i = 0; i < NUM_THREADS_B; ++i){
        args_b[i].inc = &b; args_b[i].dec = &a; args_b[i].iterations = ITERATIONS; args_b[i].sleep_ns = SLEEP_NS; args_b[i].id = i; args_b[i].on_heap = 0;
        if (pthread_create(&threads_b[i], NULL, thread_worker, &args_b[i]) != 0){ perror("pthread_create"); return EXIT_FAILURE; }
    }

    for(int i = 0; i < NUM_THREADS_B; ++i) pthread_join(threads_b[i], NULL);
    for(int i = 0; i < NUM_THREADS_A; ++i) pthread_join(threads_a[i], NULL);

    printf("Final values (ej2): a=%d b=%d\n", a, b);
    return 0;
}
