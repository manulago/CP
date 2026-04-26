#include <pthread.h>
#include <stdlib.h>

struct prio_mutex_t {
    pthread_mutex_t lock;
    pthread_cond_t cond;
    int num_prios;
    int locked;
    pthread_t owner;
    int *waiting_count;  // contador de threads esperando por cada prioridad
};

#include "prio_mutex.h"

// Declaración forward
static int has_higher_priority_waiter(prio_mutex_t *m, int current_prio);

int prio_mutex_init(prio_mutex_t *m, int num_prios) {
    if (pthread_mutex_init(&m->lock, NULL) != 0) {
        return -1;
    }
    if (pthread_cond_init(&m->cond, NULL) != 0) {
        pthread_mutex_destroy(&m->lock);
        return -1;
    }
    
    m->num_prios = num_prios;
    m->locked = 0;
    m->owner = (pthread_t) -1;
    
    m->waiting_count = (int *) malloc(num_prios * sizeof(int));
    if (m->waiting_count == NULL) {
        pthread_cond_destroy(&m->cond);
        pthread_mutex_destroy(&m->lock);
        return -1;
    }
    
    for (int i = 0; i < num_prios; i++) {
        m->waiting_count[i] = 0;
    }
    
    return 0;
}

int prio_mutex_destroy(prio_mutex_t *m) {
    free(m->waiting_count);
    pthread_cond_destroy(&m->cond);
    return pthread_mutex_destroy(&m->lock);
}

int prio_mutex_lock(prio_mutex_t *m, int prio) {
    pthread_mutex_lock(&m->lock);
    
    // Incrementa contador de threads esperando en esta prioridad
    m->waiting_count[prio]++;
    
    // Espera mientras:
    // 1. El mutex esté bloqueado, O
    // 2. Haya alguien con mayor prioridad esperando
    while (m->locked || has_higher_priority_waiter(m, prio)) {
        pthread_cond_wait(&m->cond, &m->lock);
    }
    
    // Decrementa contador
    m->waiting_count[prio]--;
    
    // Bloquea el mutex
    m->locked = 1;
    m->owner = pthread_self();
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}

int prio_mutex_unlock(prio_mutex_t *m) {
    pthread_mutex_lock(&m->lock);
    
    m->locked = 0;
    m->owner = (pthread_t) -1;
    
    // Despierta todos los threads esperando
    pthread_cond_broadcast(&m->cond);
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}

int prio_mutex_trylock(prio_mutex_t *m) {
    if (pthread_mutex_trylock(&m->lock) != 0) {
        return -1;
    }
    
    // Solo logra el bloqueo si está libre y no hay nadie esperando con mayor prioridad
    if (m->locked || has_higher_priority_waiter(m, -1)) {
        pthread_mutex_unlock(&m->lock);
        return -1;
    }
    
    m->locked = 1;
    m->owner = pthread_self();
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}

// Función auxiliar: comprueba si hay alguien con mayor prioridad esperando
static int has_higher_priority_waiter(prio_mutex_t *m, int current_prio) {
    // Recorre todas las prioridades mayores (valores menores = mayor prioridad)
    for (int i = 0; i < current_prio; i++) {
        if (m->waiting_count[i] > 0) {
            return 1;
        }
    }
    return 0;
}
