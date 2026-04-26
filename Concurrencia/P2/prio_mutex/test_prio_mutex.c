#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#include "prio_mutex.h"

prio_mutex_t mutex;

void *thread_func(void *arg) {
    int id = (intptr_t)arg;
    int prio = id % 3;  // Prioridades 0, 1, 2
    
    printf("Thread %d (prioridad %d): intenta bloquear...\n", id, prio);
    prio_mutex_lock(&mutex, prio);
    printf("Thread %d (prioridad %d): obtuvo el bloqueo\n", id, prio);
    
    sleep(1);
    
    printf("Thread %d (prioridad %d): libera el bloqueo\n", id, prio);
    prio_mutex_unlock(&mutex);
    
    return NULL;
}

int main() {
    pthread_t threads[6];
    
    printf("=== Test de Mutex con Prioridades ===\n");
    
    prio_mutex_init(&mutex, 3);  // 3 niveles de prioridad
    
    // Crea 6 threads con diferentes prioridades
    for (int i = 0; i < 6; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *)(intptr_t)i);
        usleep(100000);  // Pequeño delay para que se ordenen
    }
    
    // Espera a que terminen
    for (int i = 0; i < 6; i++) {
        pthread_join(threads[i], NULL);
    }
    
    prio_mutex_destroy(&mutex);
    
    printf("\n=== Test completado exitosamente ===\n");
    
    return 0;
}
