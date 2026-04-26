#include <pthread.h>

struct rw_mutex_t {
    pthread_mutex_t lock;
    pthread_cond_t readers_ok;
    pthread_cond_t writers_ok;
    int readers;
    int writers;
    int waiting_writers;
};

#include "rw_mutex.h"

int rw_mutex_init(rw_mutex_t *m) {
    if (pthread_mutex_init(&m->lock, NULL) != 0) {
        return -1;
    }
    if (pthread_cond_init(&m->readers_ok, NULL) != 0) {
        pthread_mutex_destroy(&m->lock);
        return -1;
    }
    if (pthread_cond_init(&m->writers_ok, NULL) != 0) {
        pthread_cond_destroy(&m->readers_ok);
        pthread_mutex_destroy(&m->lock);
        return -1;
    }
    
    m->readers = 0;
    m->writers = 0;
    m->waiting_writers = 0;
    
    return 0;
}

int rw_mutex_destroy(rw_mutex_t *m) {
    pthread_cond_destroy(&m->writers_ok);
    pthread_cond_destroy(&m->readers_ok);
    return pthread_mutex_destroy(&m->lock);
}

int rw_mutex_readlock(rw_mutex_t *m) {
    pthread_mutex_lock(&m->lock);
    
    // Espera mientras haya escritores activos o esperando
    while (m->writers > 0 || m->waiting_writers > 0) {
        pthread_cond_wait(&m->readers_ok, &m->lock);
    }
    
    m->readers++;
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}

int rw_mutex_writelock(rw_mutex_t *m) {
    pthread_mutex_lock(&m->lock);
    
    m->waiting_writers++;
    
    // Espera mientras haya lectores o escritores activos
    while (m->readers > 0 || m->writers > 0) {
        pthread_cond_wait(&m->writers_ok, &m->lock);
    }
    
    m->waiting_writers--;
    m->writers++;
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}

int rw_mutex_readunlock(rw_mutex_t *m) {
    pthread_mutex_lock(&m->lock);
    
    m->readers--;
    
    // Si no hay más lectores, despierta escritores
    if (m->readers == 0) {
        pthread_cond_signal(&m->writers_ok);
    }
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}

int rw_mutex_writeunlock(rw_mutex_t *m) {
    pthread_mutex_lock(&m->lock);
    
    m->writers--;
    
    // Despierta todos los escritores esperando y los lectores
    pthread_cond_broadcast(&m->writers_ok);
    pthread_cond_broadcast(&m->readers_ok);
    
    pthread_mutex_unlock(&m->lock);
    return 0;
}
