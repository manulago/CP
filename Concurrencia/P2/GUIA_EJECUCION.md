# Guía de Ejecución - P2: Librerías Mutex y Semáforos

## 📍 Ubicación

```
/home/manulago/Escritorio/CP 2026/CP/Concurrencia/P2/p2-m-lago-tielas-maria-fontan1/
```

---

## 🏗️ Compilación

Todos los módulos ya están compilados. Para recompilar:

### Compilar Todo
```bash
cd /home/manulago/Escritorio/CP\ 2026/CP/Concurrencia/P2/p2-m-lago-tielas-maria-fontan1

cd rec_mutex && make clean && make
cd ../prio_mutex && make clean && make
cd ../rw_mutex && make clean && make
cd ../sem && make clean && make
```

### Compilar Módulo Individual

#### Mutex Recursivo
```bash
cd rec_mutex
make clean && make
```

#### Mutex con Prioridades
```bash
cd prio_mutex
make clean && make
```

#### Mutex Read/Write
```bash
cd rw_mutex
make clean && make
```

#### Semáforos (Barbero)
```bash
cd sem
make clean && make
```

---

## ▶️ Ejecución de Pruebas

### Test 1: Mutex Recursivo
```bash
cd rec_mutex
./test_rec_mutex
```

**Salida esperada**:
```
=== Test de Mutex Recursivo ===
Thread 0: intenta bloquear...
Thread 0: obtuvo el bloqueo (primer lock)
Thread 0: intenta bloquear recursivamente...
Thread 0: obtuvo el bloqueo recursivo (segundo lock)
[...]
=== Test completado exitosamente ===
```

---

### Test 2: Mutex con Prioridades
```bash
cd prio_mutex
./test_prio_mutex
```

**Salida esperada**:
```
=== Test de Mutex con Prioridades ===
Thread 0 (prioridad 0): intenta bloquear...
Thread 0 (prioridad 0): obtuvo el bloqueo
[...]
=== Test completado exitosamente ===
```

---

### Test 3: Mutex Read/Write
```bash
cd rw_mutex
./test_rw_mutex
```

**Salida esperada**:
```
=== Test de Mutex Read/Write ===

--- Fase 1: 3 lectores simultáneamente ---
Lector 1: intenta acceder...
Lector 0: está leyendo
Lector 2: está leyendo
[...]
=== Test completado exitosamente ===
```

---

### Test 4: Semáforos (básico)
```bash
cd sem
gcc -Wall -pthread -g -o test_sem test_sem.c sem.c
./test_sem
```

**Salida esperada**:
```
=== Test de Semáforos ===
Thread 0: intenta P
Thread 0: logró P
[...]
=== Test completado exitosamente ===
```

---

### Test 5: Problema del Barbero
```bash
cd sem
./barber [OPCIONES]
```

#### Opciones
```
-b n, --barbers=<n>    : número de barberos (default: 5)
-c n, --customers=<n>  : número de clientes (default: 1000)
-t n, --cut_time=<n>   : tiempo de corte en microsegundos (default: 3000)
-h, --help             : mostrar ayuda
```

#### Ejemplos de Ejecución

**Ejemplo 1: 2 barberos, 5 clientes, 100ms de corte**
```bash
./barber -b 2 -c 5 -t 100000
```

**Ejemplo 2: 5 barberos, 50 clientes, 50ms de corte**
```bash
./barber -b 5 -c 50 -t 50000
```

**Ejemplo 3: 3 barberos, 100 clientes, 10ms de corte**
```bash
./barber -b 3 -c 100 -t 10000
```

**Ejemplo 4: Ver ayuda**
```bash
./barber -h
```

#### Salida Esperada
```
Cliente 1 llega y espera
Cliente 1 recibe servicio
Barbero 0 está cortando cabello
Barbero 1 está cortando cabello
[...]
Todos los clientes han sido atendidos
```

---

## 📊 Cronometraje Aproximado

Con parámetros `-b 2 -c 5 -t 100000`:
- Tiempo total: ~250ms
- Ratio: 2 barberos × 100ms por cliente = 5 clientes en 250ms

Con parámetros `-b 5 -c 1000 -t 3000`:
- Tiempo total: ~600ms
- Ratio: 5 barberos × 3ms por cliente = 1000 clientes en 600ms

---

## 🧹 Limpiar

Para eliminar los archivos compilados:

```bash
cd rec_mutex && make clean
cd ../prio_mutex && make clean
cd ../rw_mutex && make clean
cd ../sem && make clean
```

O eliminar todos los archivos de un módulo:

```bash
cd rec_mutex
rm -f test_rec_mutex *.o *~
```

---

## 📋 Checklist de Validación

- [ ] Mutex Recursivo compila sin errores
- [ ] Mutex Recursivo test ejecuta correctamente
- [ ] Mutex con Prioridades compila sin errores
- [ ] Mutex con Prioridades test ejecuta correctamente
- [ ] Mutex Read/Write compila sin errores
- [ ] Mutex Read/Write test ejecuta correctamente
- [ ] Semáforos compilan sin errores
- [ ] Semáforos test ejecuta correctamente
- [ ] Barbero compila sin errores
- [ ] Barbero ejecuta sin deadlock (todos los clientes atendidos)

---

## 🐛 Troubleshooting

### Error: "No se puede encontrar el ejecutable"
```bash
# Asegurate de estar en el directorio correcto
pwd
cd /home/manulago/Escritorio/CP\ 2026/CP/Concurrencia/P2/p2-m-lago-tielas-maria-fontan1
```

### Error: "Permission denied"
```bash
# Los ejecutables generados deberían ser ejecutables automáticamente
# Si no, hazlos ejecutables:
chmod +x test_rec_mutex test_prio_mutex test_rw_mutex test_sem barber
```

### Error de compilación
```bash
# Asegúrate de tener pthread disponible
# En Linux generalmente está instalado por defecto

# Si hay problemas, recompila todo:
make clean && make
```

### El programa del barbero no termina
```bash
# Esto es normal si especificaste muchos clientes
# Presiona Ctrl+C para detenerlo
# Usa valores menores para pruebas rápidas:
./barber -b 2 -c 5 -t 100000
```

---

## 📚 Documentación Adicional

Ver los siguientes archivos para más información:

- **IMPLEMENTACION.md** - Detalles técnicos de cada módulo
- **PRUEBAS_RESUMEN.md** - Resumen de todas las pruebas
- **TRABAJO_COMPLETADO.md** - Resumen general del trabajo

---

## ✅ Validación Rápida

Para validar que todo funciona correctamente, ejecuta:

```bash
#!/bin/bash
cd /home/manulago/Escritorio/CP\ 2026/CP/Concurrencia/P2/p2-m-lago-tielas-maria-fontan1

echo "=== Compilando todos los módulos ==="
cd rec_mutex && make clean && make
cd ../prio_mutex && make clean && make
cd ../rw_mutex && make clean && make
cd ../sem && make clean && make

echo -e "\n=== Ejecutando pruebas ==="
cd ../rec_mutex && timeout 5 ./test_rec_mutex && echo "✓ Mutex Recursivo OK"
cd ../prio_mutex && timeout 5 ./test_prio_mutex && echo "✓ Mutex Prioridades OK"
cd ../rw_mutex && timeout 5 ./test_rw_mutex && echo "✓ Mutex Read/Write OK"
cd ../sem && gcc -o test_sem test_sem.c sem.c && timeout 5 ./test_sem && echo "✓ Semáforos OK"
cd sem && timeout 5 ./barber -b 2 -c 5 -t 100000 > /dev/null && echo "✓ Barbero OK"

echo -e "\n✅ Todas las pruebas completadas"
```

---

**Última actualización**: 24 de febrero de 2026
**Estado**: Todos los módulos compilados y probados ✅
