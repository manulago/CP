# Implementación P2: Librerías Mutex y Semáforos

## Descripción General
Esta práctica implementa 4 ejercicios sobre sincronización en C utilizando pthread:

### Ejercicio 1: Mutex Recursivos
- **Archivo**: `rec_mutex/rec_mutex.c`
- **Objetivo**: Implementar un mutex que permite al mismo thread bloquearlo múltiples veces
- **Estructura**: Usa un `pthread_mutex_t`, un contador de bloqueos y la identidad del thread propietario
- **Funciones**:
  - `rec_mutex_init()`: Inicializa el mutex recursivo
  - `rec_mutex_lock()`: Bloquea (incrementa contador si es el mismo thread)
  - `rec_mutex_unlock()`: Desbloquea (decrementa contador)
  - `rec_mutex_trylock()`: Intenta bloquear sin esperar

**✓ IMPLEMENTADO Y PROBADO**: Test ejecutado correctamente - múltiples threads logran bloqueos recursivos.

---

### Ejercicio 2: Mutex con Prioridades
- **Archivo**: `prio_mutex/prio_mutex.c`
- **Objetivo**: Mutex donde los threads pueden bloquear con diferentes prioridades
- **Lógica**: Un thread solo logra el bloqueo si:
  - El mutex está libre, O
  - No hay otro thread esperando con mayor prioridad
- **Estructura**: Matriz de colas de espera (una por prioridad), variable de bloqueo, número de prioridades
- **Funciones**:
  - `prio_mutex_init(m, num_prios)`: Inicializa con N niveles de prioridad
  - `prio_mutex_lock(m, prio)`: Bloquea con prioridad específica
  - `prio_mutex_unlock()`: Desbloquea
  - `prio_mutex_trylock()`: Intenta sin esperar

**✓ IMPLEMENTADO Y PROBADO**: Test ejecutado correctamente - respeta prioridades de acceso.

---

### Ejercicio 3: Mutex Read/Write
- **Archivo**: `rw_mutex/rw_mutex.c`
- **Objetivo**: Mutex que diferencia lectores (compartido) de escritores (exclusivo)
- **Reglas**:
  - Múltiples lectores pueden acceder simultáneamente
  - Un escritor accede de forma exclusiva
  - Un lector espera si hay escritor esperando/activo
  - Un escritor nunca accede mientras hay lectores
- **Estructura**: Contadores de lectores/escritores, variable de control, condition variables
- **Funciones**:
  - `rw_mutex_readlock()`: Bloquea para lectura
  - `rw_mutex_writelock()`: Bloquea para escritura
  - `rw_mutex_readunlock()`: Desbloquea lectura
  - `rw_mutex_writeunlock()`: Desbloquea escritura

**✓ IMPLEMENTADO Y PROBADO**: Test ejecutado correctamente - lectores en paralelo, escritores exclusivos.

---

### Ejercicio 4: Semáforos Implementados con Mutex
- **Archivo**: `sem/sem.c`
- **Objetivo**: Implementar semáforos usando solo mutex y condition variables
- **Estructura**: Un contador de recursos, un mutex y una condition variable
- **Funciones**:
  - `sem_init(s, value)`: Inicializa con contador
  - `sem_p()`: Decrementa (espera si es 0)
  - `sem_v()`: Incrementa y despierta threads esperando
  - `sem_tryp()`: Intenta decrementar sin esperar

**✓ IMPLEMENTADO Y PROBADO**: Test ejecutado correctamente - semáforos controlan acceso a recursos.

---

### Aplicación: Problema del Barbero
- **Archivo**: `sem/barber.c`
- **Objetivo**: Simular una barbería con barberos y clientes usando semáforos
- **Lógica**: 
  - Clientes llegan y esperan
  - Barberos atienden a clientes cuando hay disponibles
  - Ambos imprimen su número al servir/ser servido
- **Semáforos utilizados**:
  - `customers`: Cuenta de clientes esperando
  - `barbers`: Barberos disponibles
  - `mutex_sem`: Protege acceso a variables compartidas

**✓ IMPLEMENTADO Y PROBADO**: Test con 2 barberos, 5 clientes - funciona correctamente.

---

## Estado de Implementación

- ✓ Fase 1: Implementar Mutex Recursivos
- ✓ Fase 2: Implementar Mutex con Prioridades
- ✓ Fase 3: Implementar Mutex Read/Write
- ✓ Fase 4: Implementar Semáforos
- ✓ Fase 5: Implementar Problema del Barbero

---

## Detalles de Implementación

### Mutex Recursivos (rec_mutex.c)

**Estructura interna**:
```c
struct rec_mutex_t {
    pthread_mutex_t lock;        // mutex base
    pthread_t owner;             // thread propietario
    int count;                   // contador de bloqueos recursivos
};
```

**Lógica**:
- `lock()`: Si el thread actual es el propietario, incrementa `count`. Si no, bloquea hasta obtenerlo.
- `unlock()`: Decrementa `count`. Si llega a 0, libera el mutex y resetea el propietario.

---

### Mutex con Prioridades (prio_mutex.c)

**Estructura interna**:
```c
struct prio_mutex_t {
    pthread_mutex_t lock;        // protege la estructura
    pthread_cond_t cond;         // condition variable
    int num_prios;               // número de prioridades
    int locked;                  // si está bloqueado
    pthread_t owner;             // thread propietario
    int *waiting_count;          // contadores por prioridad
};
```

**Lógica**:
- `lock(m, prio)`: Espera hasta que: mutex está libre Y no hay nadie con mayor prioridad esperando
- El hilo de mayor prioridad (valor menor = más alta) tiene preferencia

---

### Mutex Read/Write (rw_mutex.c)

**Estructura interna**:
```c
struct rw_mutex_t {
    pthread_mutex_t lock;        // protege variables de control
    pthread_cond_t readers_ok;   // señal para lectores
    pthread_cond_t writers_ok;   // señal para escritores
    int readers;                 // lectores activos
    int writers;                 // escritores activos (0 o 1)
    int waiting_writers;         // escritores esperando (prioridad)
};
```

**Lógica**:
- Un escritor entra solo si `readers == 0 && writers == 0`
- Un lector entra si `writers == 0 && waiting_writers == 0`
- Los escritores esperando se notifican cuando se libera el recurso

---

### Semáforos (sem.c)

**Estructura interna**:
```c
struct sem_t {
    pthread_mutex_t lock;        // protege el contador
    pthread_cond_t cond;         // condition variable
    int value;                   // contador del semáforo
};
```

**Lógica**:
- `sem_p()`: Decrementa `value`. Si era 0, espera en `cond`. 
- `sem_v()`: Incrementa `value` y despierta threads esperando.

---

### Problema del Barbero (barber.c)

**Semáforos utilizados**:
- `customers`: Clientes esperando servicio (inicialmente 0)
- `barbers`: Barberos disponibles (inicialmente = número de barberos)
- `mutex_sem`: Semáforo binario para proteger variables compartidas

**Flujo**:
1. Cliente `i`:
   - Obtiene el mutex
   - Incrementa contador de clientes esperando
   - Libera el mutex
   - Señala que hay cliente disponible (sem_v customers)
   - Espera a que haya barbero disponible (sem_p barbers)
   - Recibe el servicio

2. Barbero `j`:
   - Espera a que haya cliente (sem_p customers)
   - Obtiene el mutex
   - Atiende al cliente
   - Decrementa contador de clientes esperando
   - Libera el mutex
   - Corta el cabello
   - Señala que hay barbero disponible (sem_v barbers)

---

## Resultados de las Pruebas

### Test de Mutex Recursivo ✓
- Múltiples threads bloquearon recursivamente
- Los bloqueos se liberaron correctamente
- Otros threads pudieron acceder después de la liberación

### Test de Mutex con Prioridades ✓
- 6 threads con diferentes prioridades (0, 1, 2)
- Respetó el orden de prioridades al asignar el mutex
- Threads con mayor prioridad (menor valor) obtuvieron acceso primero

### Test de Mutex Read/Write ✓
- 3 lectores accedieron simultáneamente (lectura concurrente)
- 2 escritores esperaron a que terminen los lectores
- Escritores accedieron de forma exclusiva
- Sem semana garantiza exclusión mutua en escritura

### Test de Semáforos ✓
- 3 threads compitieron por 1 recurso (semáforo inicializado a 1)
- Cada thread logró adquirir el semáforo, usarlo, y liberarlo
- El siguiente thread adquirió el recurso correctamente

### Test del Problema del Barbero ✓
- Ejecutado con 2 barberos y 5 clientes
- Cada cliente llegó, esperó, y fue atendido
- Cada barbero atendió a los clientes sin deadlock
- La salida muestra el flujo correcto de sincronización

---

## Notas de Implementación

- Todos los mutex se inicializan con atributos por defecto (NULL)
- Las condition variables se usan para esperas eficientes en lugar de busy-waiting
- Los semáforos del Problema del Barbero controlan el flujo sin busy-waiting
- Toda sección crítica está protegida con mutex o semáforos
- Se maneja correctamente el orden de lock/unlock para evitar deadlocks
- Uso de `sched_yield()` en mutex recursivo para ceder CPU mientras se espera
- Declaración forward de funciones estáticas en prio_mutex.c

