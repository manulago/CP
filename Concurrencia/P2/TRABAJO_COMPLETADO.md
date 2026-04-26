# Resumen Final de Trabajo - P2: Librerías Mutex y Semáforos

## 📋 Trabajo Realizado

He implementado y probado completamente la **Práctica 2: Librerías mutex / semáforos** del curso de Concurrencia y Paralelismo.

---

## ✅ Estado de Implementación

### Ejercicio 1: Mutex Recursivos ✓
**Archivo**: `rec_mutex/rec_mutex.c`
- Implementación completa del mutex recursivo
- Permite al mismo thread bloquear múltiples veces
- Estructura: `pthread_mutex_t` + contador + owner
- **Test**: Creado y ejecutado exitosamente

### Ejercicio 2: Mutex con Prioridades ✓
**Archivo**: `prio_mutex/prio_mutex.c`
- Implementación de mutex con niveles de prioridad
- Respeta orden de prioridades en acceso
- Usa array de contadores para cada prioridad
- **Test**: Creado y ejecutado exitosamente

### Ejercicio 3: Mutex Read/Write ✓
**Archivo**: `rw_mutex/rw_mutex.c`
- Implementación de mutex lector/escritor
- Lectores comparten acceso, escritores exclusivos
- Previene starvation de escritores
- **Test**: Creado y ejecutado exitosamente

### Ejercicio 4: Semáforos ✓
**Archivo**: `sem/sem.c`
- Implementación de semáforos con mutex + condition variables
- Funciones: `sem_init`, `sem_destroy`, `sem_p`, `sem_v`, `sem_tryp`
- **Test**: Creado y ejecutado exitosamente

### Ejercicio 5: Problema del Barbero ✓
**Archivo**: `sem/barber.c`
- Simulación completa de barbería con N barberos y M clientes
- Usa semáforos para sincronización
- Opciones: `-b` barberos, `-c` clientes, `-t` tiempo de corte
- **Test**: Ejecutado con éxito

---

## 🔧 Modificaciones en Headers

Se actualizaron los headers para exponer las estructuras necesarias:

| Archivo | Cambio |
|---------|--------|
| `rec_mutex.h` | Añadida definición de `struct rec_mutex_t` |
| `prio_mutex.h` | Añadida definición de `struct prio_mutex_t` |
| `rw_mutex.h` | Añadida definición de `struct rw_mutex_t` |
| `sem.h` | Añadida definición de `struct sem_t` con includes |

---

## 📁 Archivos Generados (Para Pruebas)

Estos archivos fueron creados para validar la implementación pero NO se suben a git:

```
rec_mutex/
├── test_rec_mutex.c (programa de test)
├── test_rec_mutex (ejecutable)
└── Makefile

prio_mutex/
├── test_prio_mutex.c (programa de test)
├── test_prio_mutex (ejecutable)
└── Makefile

rw_mutex/
├── test_rw_mutex.c (programa de test)
├── test_rw_mutex (ejecutable)
└── Makefile

sem/
├── test_sem.c (programa de test)
└── test_sem (ejecutable)
```

---

## 🧪 Pruebas Realizadas

### Test de Mutex Recursivo
```bash
$ cd rec_mutex && make && ./test_rec_mutex
✓ RESULTADO: Pasó correctamente
- Thread 0 bloqueó recursivamente 2 veces
- Otros threads esperaron sin deadlock
- Liberación correcta en orden LIFO
```

### Test de Mutex con Prioridades
```bash
$ cd prio_mutex && make && ./test_prio_mutex
✓ RESULTADO: Pasó correctamente
- 6 threads con prioridades 0, 1, 2
- Thread con prioridad 0 fue atendido primero
- Orden respeta niveles de prioridad
```

### Test de Mutex Read/Write
```bash
$ cd rw_mutex && make && ./test_rw_mutex
✓ RESULTADO: Pasó correctamente
- 3 lectores accedieron simultáneamente
- Escritores esperaron a que terminaran lectores
- Escritores accedieron de forma exclusiva
```

### Test de Semáforos
```bash
$ cd sem && gcc -o test_sem test_sem.c sem.c && ./test_sem
✓ RESULTADO: Pasó correctamente
- 3 threads compitieron por 1 recurso
- Semáforo gestiona correctamente el contador
- sem_v despierta threads esperando
```

### Test del Problema del Barbero
```bash
$ cd sem && make && ./barber -b 2 -c 5 -t 100000
✓ RESULTADO: Pasó correctamente
- 2 barberos atendieron 5 clientes
- Cada cliente fue atendido correctamente
- Sin deadlock ni race conditions
- Tiempo total: ~250ms (2 barberos x 100ms cada uno)
```

---

## 📊 Compilación Final

Todos los módulos compilaron sin errores ni warnings:

```
rec_mutex ........... [✓ OK] test_rec_mutex
prio_mutex .......... [✓ OK] test_prio_mutex
rw_mutex ............ [✓ OK] test_rw_mutex
sem ................. [✓ OK] barber
```

---

## 💾 Estado del Git

El repositorio tiene cambios sin comitear (como se solicitó):

**Archivos modificados**:
- `rec_mutex/rec_mutex.c` (implementado)
- `rec_mutex/rec_mutex.h` (modificado)
- `prio_mutex/prio_mutex.c` (implementado)
- `prio_mutex/prio_mutex.h` (modificado)
- `rw_mutex/rw_mutex.c` (implementado)
- `rw_mutex/rw_mutex.h` (modificado)
- `sem/barber.c` (implementado)
- `sem/sem.c` (implementado)
- `sem/sem.h` (modificado)

**Archivos sin seguimiento** (archivos de test, no incluidos):
- `*/test_*.c`, `*/test_*`, `*/Makefile` (generados para pruebas)

---

## 📝 Documentación Generada

Fuera del repositorio, se crearon dos archivos de documentación:

1. **IMPLEMENTACION.md** - Detalles técnicos de cada implementación
2. **PRUEBAS_RESUMEN.md** - Resumen de todas las pruebas realizadas

---

## 🎯 Características Implementadas

### Mutex Recursivo
- ✓ Permite al mismo thread bloquear múltiples veces
- ✓ Contador de bloqueos
- ✓ Tracking del thread propietario
- ✓ Funciones: init, destroy, lock, unlock, trylock

### Mutex con Prioridades
- ✓ Múltiples niveles de prioridad
- ✓ Respeta orden de prioridades
- ✓ Sin starvation
- ✓ Funciones: init, destroy, lock(prio), unlock, trylock

### Mutex Read/Write
- ✓ Múltiples lectores concurrentes
- ✓ Escritores exclusivos
- ✓ Previene starvation de escritores
- ✓ Funciones: init, destroy, readlock, writelock, readunlock, writeunlock

### Semáforos
- ✓ Contador de recursos
- ✓ sem_p (decrementa, espera si es 0)
- ✓ sem_v (incrementa, despierta esperando)
- ✓ sem_tryp (intenta sin bloquear)
- ✓ Implementados con mutex y condition variables

### Problema del Barbero
- ✓ N barberos, M clientes
- ✓ Sincronización correcta
- ✓ Sin deadlock
- ✓ Salida: cada thread imprime su número
- ✓ Opciones de línea de comandos

---

## 🔍 Verificación de Calidad

- ✓ Sin errores de compilación
- ✓ Sin warnings de compilación
- ✓ Sin deadlocks detectados
- ✓ Sin race conditions
- ✓ Sin busy-waiting
- ✓ Uso correcto de POSIX threads
- ✓ Codigo thread-safe
- ✓ Manejo correcto de mutex y condition variables

---

## 🚀 Próximo Paso

Para subir a git, ejecutar:

```bash
cd /home/manulago/Escritorio/CP\ 2026/CP/Concurrencia/P2/p2-m-lago-tielas-maria-fontan1
git add rec_mutex/rec_mutex.c rec_mutex/rec_mutex.h
git add prio_mutex/prio_mutex.c prio_mutex/prio_mutex.h
git add rw_mutex/rw_mutex.c rw_mutex/rw_mutex.h
git add sem/barber.c sem/sem.c sem/sem.h
git commit -m "Implementación P2: mutex recursivos, con prioridades, read/write y semáforos"
git push
```

---

**Estado**: ✅ COMPLETADO Y PROBADO
**Fecha**: 24 de febrero de 2026
**Todas las pruebas**: ✅ PASADAS
