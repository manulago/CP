# [cite_start]Práctica 2: Librerías mutex / semáforos [cite: 3]

[cite_start]**Asignatura:** Concurrencia y Paralelismo [cite: 1]
[cite_start]**Curso:** Grado en Informática 2026 [cite: 2]
[cite_start]**Fecha límite:** 6 de marzo [cite: 24]

---

## [cite_start]Ejercicio 1: Mutex recursivos [cite: 4]
[cite_start]Un mutex recursivo permite al thread que ha bloqueado un mutex volver a bloquearlo un número arbitrario de veces[cite: 4].
* [cite_start]**Condición de desbloqueo:** El mutex solo queda libre cuando se ha hecho el mismo número de `unlocks` que de `locks`[cite: 5].
* [cite_start]**Implementación:** Se debe realizar en `rec_mutex.c` siguiendo la interfaz de `rec_mutex.h`[cite: 7].
* [cite_start]**Herramientas:** Utilizar la librería `pthread` y la función `pthread_self()`[cite: 6].
* [cite_start]**Prueba:** Crear un programa donde varios threads intercambien posiciones aleatorias en un array[cite: 8]. [cite_start]Cada posición debe estar protegida por su propio `rec_mutex`[cite: 9].

---

## [cite_start]Ejercicio 2: Mutex de prioridades [cite: 10]
[cite_start]Implementar una librería donde se puedan bloquear mutex con distinta prioridad[cite: 10].
* [cite_start]**Configuración:** El número de prioridades se define al crear el mutex[cite: 11].
* [cite_start]**Lógica de bloqueo:** La función `mutex_prio_lock(mutex_t *m, int prio)` intenta el bloqueo[cite: 12]. [cite_start]Solo tiene éxito si el mutex está libre o si no hay ningún otro thread con mayor prioridad intentando bloquearlo[cite: 13].
* [cite_start]**Prueba:** Implementar un programa que compruebe el funcionamiento correcto[cite: 14].

---

## [cite_start]Ejercicio 3: Mutex Read/Write [cite: 15]
[cite_start]Implementar un mutex que diferencie entre bloqueos de lectura y escritura[cite: 15].
* [cite_start]**Reglas de acceso:** * El bloqueo de escritura (`mutex_write_lock`) es exclusivo[cite: 16].
    * [cite_start]El bloqueo de lectura (`mutex_read_lock`) es compatible con otros bloqueos de lectura[cite: 16].
* [cite_start]**Interfaz:** Seguir la definición en `rw_mutex.h`[cite: 17].

---

## [cite_start]Ejercicio 4: Semáforos [cite: 18]
[cite_start]Implementar una librería de semáforos propia utilizando únicamente mutex y condiciones de `pthread`[cite: 18].
* [cite_start]**Restricciones:** En la estructura `sem_t` solo pueden usarse tipos básicos de C, mutex y condiciones[cite: 20].
* [cite_start]**Ficheros:** Implementar la interfaz de `sem.h` en `sem.c`[cite: 19].
* [cite_start]**Aplicación:** Resolver el problema del barbero en `barber.c`[cite: 21]. [cite_start]Tanto barberos como clientes deben imprimir su número al realizar el servicio[cite: 22].

---

## [cite_start]Entrega y Repositorio [cite: 23]
* [cite_start]**GitHub Classroom:** [https://classroom.github.com/a/wA902tAy](https://classroom.github.com/a/wA902tAy) [cite: 25]
* [cite_start]**Formato de Grupo:** El nombre del grupo debe ser el login de ambos integrantes separados por un guion (ej: `login1-login2`)[cite: 26].