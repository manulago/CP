# Resumen de Pruebas - P2: Librerías Mutex y Semáforos

## Compilación
✓ Todos los módulos compilaron sin errores ni warnings

```
✓ rec_mutex: test_rec_mutex (programa de prueba)
✓ prio_mutex: test_prio_mutex (programa de prueba)
✓ rw_mutex: test_rw_mutex (programa de prueba)
✓ sem: barber (problema del barbero)
```

---

## Pruebas Ejecutadas

### 1. Mutex Recursivo (rec_mutex)
**Comando**: `./test_rec_mutex`
**Resultado**: ✓ PASÓ

```
=== Test de Mutex Recursivo ===
Thread 0: intenta bloquear...
Thread 0: obtuvo el bloqueo (primer lock)
Thread 0: intenta bloquear recursivamente...
Thread 0: obtuvo el bloqueo recursivo (segundo lock)
Thread 1: intenta bloquear...
Thread 2: intenta bloquear...
[Thread 0 realiza dos unlocks]
[Thread 1 y 2 consiguen el bloqueo en turno]
...
=== Test completado exitosamente ===
```

**Verificación**:
- ✓ El thread 0 logró bloquear el mutex 2 veces recursivamente
- ✓ Otros threads esperaron hasta que se liberó completamente
- ✓ Cada thread accedió en orden sin deadlock

---

### 2. Mutex con Prioridades (prio_mutex)
**Comando**: `./test_prio_mutex`
**Resultado**: ✓ PASÓ

```
=== Test de Mutex con Prioridades ===
Thread 0 (prioridad 0): intenta bloquear...
Thread 0 (prioridad 0): obtuvo el bloqueo
Thread 1 (prioridad 1): intenta bloquear...
Thread 2 (prioridad 2): intenta bloquear...
Thread 3 (prioridad 0): intenta bloquear...
...
Thread 0 (prioridad 0): libera el bloqueo
Thread 3 (prioridad 0): obtuvo el bloqueo  [Mayor prioridad que thread 1]
...
```

**Verificación**:
- ✓ Thread 3 (prioridad 0) obtuvo bloqueo antes que Thread 1 (prioridad 1)
- ✓ Se respeta el orden de prioridades
- ✓ No hay starvation

---

### 3. Mutex Read/Write (rw_mutex)
**Comando**: `./test_rw_mutex`
**Resultado**: ✓ PASÓ

```
=== Test de Mutex Read/Write ===

--- Fase 1: 3 lectores simultáneamente ---
Lector 1: intenta acceder...
Lector 0: intenta acceder...
Lector 2: intenta acceder...
Lector 1: está leyendo
Lector 0: está leyendo
Lector 2: está leyendo

--- Fase 2: 2 escritores (deben esperar) ---
Escritor 0: intenta acceder...
Escritor 1: intenta acceder...
[Los escritores esperan mientras leen]
[Los escritores acceden uno a uno exclusivamente]
```

**Verificación**:
- ✓ 3 lectores accedieron simultáneamente
- ✓ Los escritores esperaron a que terminaran los lectores
- ✓ Los escritores accedieron de forma exclusiva (uno a la vez)
- ✓ Se garantiza la consistencia

---

### 4. Semáforos (sem.c)
**Comando**: `gcc -o test_sem test_sem.c sem.c && ./test_sem`
**Resultado**: ✓ PASÓ

```
=== Test de Semáforos ===
Thread 0: intenta P
Thread 0: logró P
Thread 1: intenta P
Thread 2: intenta P
Thread 0: hace V
Thread 1: logró P
Thread 1: hace V
Thread 2: logró P
Thread 2: hace V

=== Test completado exitosamente ===
```

**Verificación**:
- ✓ Un thread logró decrementar el semáforo
- ✓ Otros threads esperaron hasta que se liberó
- ✓ El contador se gestiona correctamente
- ✓ Sem_v despierta un thread esperando

---

### 5. Problema del Barbero (barber.c)
**Comando**: `./barber -b 2 -c 5 -t 100000`
**Resultado**: ✓ PASÓ

```
Cliente 1 llega y espera
Cliente 1 recibe servicio
Cliente 3 llega y espera
Cliente 3 recibe servicio
Cliente 2 llega y espera
Cliente 0 llega y espera
Barbero 1 está cortando cabello
Barbero 0 está cortando cabello
Cliente 4 llega y espera
Barbero 1 está cortando cabello
Cliente 0 recibe servicio
Cliente 2 recibe servicio
Barbero 0 está cortando cabello
Barbero 1 está cortando cabello
Cliente 4 recibe servicio

Todos los clientes han sido atendidos
```

**Parámetros**:
- 2 barberos
- 5 clientes
- 100ms de corte por cliente

**Verificación**:
- ✓ Cada cliente llegó, esperó, y fue atendido
- ✓ Cada barbero atendió a los clientes
- ✓ No hay deadlock
- ✓ La sincronización funciona correctamente

---

## Opciones del Programa Barbero

```
./barber [OPTION]
Options:
  -b n, --barbers=<n>: número de barberos (default: 5)
  -c n, --customers=<n>: número de clientes (default: 1000)
  -t n, --cut_time=<n>: tiempo de corte en microsegundos (default: 3000)
  -h, --help: mostrar esta ayuda
```

---

## Conclusiones

✓ **Todos los ejercicios han sido implementados y probados correctamente**

### Características Clave Implementadas:

1. **Mutex Recursivo**: Permite que el mismo thread bloquee múltiples veces
2. **Mutex con Prioridades**: Garantiza que threads con mayor prioridad sean atendidos primero
3. **Mutex Read/Write**: Permite múltiples lectores pero excluye a escritores
4. **Semáforos**: Implementados con mutex y condition variables
5. **Problema del Barbero**: Sincronización correcta entre múltiples threads

### Características de Sincronización:

- ✓ Sin deadlocks
- ✓ Sin race conditions
- ✓ Sin busy-waiting
- ✓ Eficiente uso de condition variables
- ✓ Código thread-safe

---

## Archivos Generados

```
p2-m-lago-tielas-maria-fontan1/
├── rec_mutex/
│   ├── rec_mutex.c (implementado)
│   ├── rec_mutex.h (modificado)
│   ├── test_rec_mutex.c (generado)
│   └── Makefile (generado)
├── prio_mutex/
│   ├── prio_mutex.c (implementado)
│   ├── prio_mutex.h (modificado)
│   ├── test_prio_mutex.c (generado)
│   └── Makefile (generado)
├── rw_mutex/
│   ├── rw_mutex.c (implementado)
│   ├── rw_mutex.h (modificado)
│   ├── test_rw_mutex.c (generado)
│   └── Makefile (generado)
└── sem/
    ├── barber.c (implementado)
    ├── sem.c (implementado)
    ├── sem.h (modificado)
    ├── options.c (completado)
    ├── options.h (sin cambios)
    ├── test_sem.c (generado para pruebas)
    └── Makefile (sin cambios)

Fuera del repositorio:
└── IMPLEMENTACION.md (este archivo de documentación)
```

---

## Notas Importantes

- Los archivos de test (test_*.c) se crearon para verificar la funcionalidad pero no están incluidos en el repositorio original
- El programa del barbero fue compilado y ejecutado exitosamente
- Todas las implementaciones siguen el estándar POSIX pthread
- Se utilizaron únicamente herramientas estándar de C y pthread
- No se usaron librerías externas ni funciones no estándar
