# Simulacro práctico: `logresumen`

**Duración:** 2 horas  
**Puntuación total:** 10 puntos

## Objetivo

Implementar en C++ un programa llamado `logresumen` que analice un lote de archivos de registro de texto. El programa calculará para cada archivo el tamaño en bytes y el número de caracteres de salto de línea (`
`), guardará los resultados en `resumen.txt` y generará también `resumen.txt.gz` ejecutando `gzip` como proceso hijo.

El análisis del lote se realizará en un hilo de trabajo. Un hilo dedicado atenderá señales de forma síncrona para consultar el progreso o cancelar el análisis de manera ordenada.

## Ejecución

```text
./logresumen DIRECTORIO_SALIDA registro1.log registro2.log [...]
```

Ejemplo:

```text
./logresumen resultados ./logs/servidor.log ./logs/accesos.log
```

Si la operación termina correctamente, se crearán estos archivos dentro de `resultados`:

```text
resultados/resumen.txt
resultados/resumen.txt.gz
```

El directorio de salida debe existir. Debe indicarse al menos un archivo de entrada. Si `resumen.txt` o `resumen.txt.gz` ya existe en el directorio de salida, el programa debe informar del conflicto y terminar sin sobrescribirlos.

Durante el análisis se podrá enviar `SIGUSR1` para consultar el progreso y `SIGTERM` para cancelar el trabajo. Si el usuario cancela el análisis, no se generará ninguno de los dos archivos de salida.

---

## Parte 1. Validación y análisis de los archivos — 3,5 puntos

### 1.a. Validación de argumentos y rutas — 1 punto

- Comprobar que se han indicado un directorio de salida y uno o más archivos de entrada.
- Comprobar que el directorio de salida existe y es un directorio.
- Comprobar que no existen ya `resumen.txt` ni `resumen.txt.gz` en el directorio de salida.
- Comprobar que cada archivo de entrada existe y es un archivo regular.
- Ante argumentos incorrectos o rutas no válidas, mostrar un mensaje de error y terminar con un código distinto de `EXIT_SUCCESS`.

### 1.b. Lectura y estadísticas — 1,5 puntos

- Leer cada archivo de entrada con `open()`, `read()` y `close()`.
- Procesar los archivos uno tras otro en el orden recibido por la línea de comandos.
- Usar un búfer de tamaño fijo para leer cada archivo.
- Calcular para cada archivo el número total de bytes leídos y el número de bytes con valor de salto de línea (`
`).
- Tener en cuenta lecturas parciales y errores de lectura.
- Cerrar el descriptor abierto si se produce un error.

### 1.c. Informe de texto — 1 punto

Cuando termine correctamente el análisis, crear `resumen.txt` con `open()` y escribir su contenido con `write()`. El informe debe incluir una línea por cada archivo y mostrar su ruta, tamaño en bytes y número de saltos de línea. Debe incluir también una línea final con los totales del lote.

Gestionar escrituras parciales y errores. Si no se puede generar el informe, mostrar el error correspondiente y terminar con un código distinto de `EXIT_SUCCESS`.

---

## Parte 2. Comprimir el informe con un proceso hijo — 3 puntos

Esta parte se realiza únicamente cuando el análisis y la creación de `resumen.txt` hayan terminado correctamente.

### 2.a. Crear la tubería y el proceso hijo — 0,75 puntos

- Crear una tubería anónima con `pipe()`.
- Crear un proceso hijo con `fork()`.
- Cerrar en cada proceso los extremos de la tubería que no utilice.

### 2.b. Preparar la entrada y salida del hijo — 1 punto

En el proceso hijo:

- Redirigir la entrada estándar al extremo de lectura de la tubería mediante `dup2()`.
- Abrir `resumen.txt.gz` para crearlo y redirigir la salida estándar al archivo mediante `dup2()`.
- Cerrar los descriptores originales que ya no sean necesarios.
- Ejecutar `gzip -c` con una función de la familia `exec`.
- Si alguna operación previa a `exec` falla, terminar el proceso hijo con un código de error.

### 2.c. Enviar el informe y recoger al hijo — 1,25 puntos

En el proceso padre:

- Abrir `resumen.txt` para lectura, leer su contenido por bloques con `read()` y enviarlo por el extremo de escritura de la tubería con `write()`. Gestionar las lecturas parciales y cerrar el descriptor del informe al terminar.
- Cerrar el extremo de escritura al terminar para que el hijo reciba el fin de la entrada.
- Bloquear `SIGPIPE` mientras se escribe en la tubería, para que un cierre prematuro del lector no termine el programa de forma inesperada. Gestionar el error devuelto por `write()`.
- Gestionar escrituras parciales en la tubería.
- Esperar al hijo con `waitpid()` y comprobar si `gzip` terminó correctamente.
- Si falla la compresión, eliminar los archivos de salida generados durante esta ejecución y terminar con un código distinto de `EXIT_SUCCESS`.

Al finalizar, no deben quedar descriptores de la tubería abiertos ni procesos hijo sin esperar.

---

## Parte 3. Hilos, progreso y señales síncronas — 3,5 puntos

El programa utilizará un hilo de trabajo para analizar los archivos y un hilo dedicado a esperar y atender señales.

### 3.a. Preparación de señales e hilos — 1 punto

- Preparar un conjunto con `SIGUSR1` y `SIGTERM`.
- Bloquear ambas señales con `pthread_sigmask()` antes de crear los hilos .
- Crear los hilos con `std::jthread`.
- Hacer que el hilo de señales espere las señales con `sigtimedwait()` para poder detectar también cuándo debe terminar.
- Utilizar `std::stop_source` y `std::stop_token` para solicitar y comprobar la cancelación cooperativa del análisis.
- No utilizar manejadores instalados con `sigaction()` ni separar los hilos con `detach()`.

### 3.b. Consultar el progreso con `SIGUSR1` — 1 punto

Al recibir `SIGUSR1` durante el análisis, el hilo de señales debe mostrar:

- cuántos archivos se han terminado de analizar;
- qué archivo se está analizando, si hay uno en curso;
- cuántos bytes se han procesado del archivo actual y cuál es su tamaño total.

Los datos compartidos entre el hilo de trabajo y el hilo de señales deben protegerse frente a condiciones de carrera. Utilizar tipos atómicos para los contadores de progreso compartidos.

### 3.c. Cancelación con `SIGTERM` — 1 punto

Al recibir `SIGTERM` durante el análisis:

- El hilo de señales debe solicitar la parada mediante `std::stop_source`.
- El hilo de trabajo debe comprobar periódicamente el `std::stop_token`, entre operaciones de lectura.
- Si se cancela el análisis, el hilo debe cerrar el archivo que tenga abierto y terminar de forma ordenada.
- El programa debe terminar con un código distinto de `EXIT_SUCCESS` y no crear `resumen.txt` ni `resumen.txt.gz`.

### 3.d. Finalización ordenada — 0,5 puntos

Esperar a que ambos hilos terminen antes de continuar o salir del programa. La compresión del informe solo debe comenzar si el análisis terminó sin cancelación ni errores. Cerrar todos los descriptores de archivo en los caminos de éxito y error.

---

## Requisitos generales

- El programa debe compilarse como C++20 en un sistema POSIX.
- Para leer y escribir archivos se deben usar llamadas POSIX como `open()`, `read()`, `write()` y `close()`.
- Para consultar atributos de archivos se pueden usar `stat()` y las macros POSIX correspondientes.
- Para crear el proceso de compresión se deben usar `pipe()`, `fork()`, `dup2()`, una función de la familia `exec` y `waitpid()`.
- Antes de crear hilos, bloquear `SIGPIPE` con `sigprocmask()` para el uso de la tubería. El hilo de señales debe esperar únicamente `SIGUSR1` y `SIGTERM`.
- No se permite usar `std::ifstream` ni `std::ofstream` para leer los registros o escribir el informe.
- Los errores de llamadas al sistema deben comunicarse con mensajes comprensibles y un código de salida distinto de `EXIT_SUCCESS`.

## Pruebas recomendadas

1. **Lote válido:** analizar dos o más archivos y comprobar que el informe contiene una línea por archivo y los totales correctos.
2. **Compresión:** comprobar que `resumen.txt.gz` se genera y que al descomprimirlo se obtiene el contenido de `resumen.txt`.
3. **Consulta de progreso:** durante el análisis de un lote grande, enviar `SIGUSR1` varias veces y comprobar que el progreso cambia y que el programa continúa trabajando.
4. **Cancelación:** durante el análisis de un lote grande, enviar `SIGTERM`; comprobar que el programa termina con error, cierra sus recursos y no deja ninguno de los archivos de salida.
5. **Argumentos incompletos:** ejecutar el programa sin entradas o sin directorio de salida.
6. **Entrada inexistente o no regular:** indicar una ruta que no existe y una ruta que corresponda a un directorio.
7. **Directorio de salida no válido:** indicar una ruta inexistente o una ruta que no sea un directorio.
8. **Conflicto de nombres:** crear previamente `resumen.txt` o `resumen.txt.gz` y comprobar que el programa no lo sobrescribe.
9. **Error del compresor:** ejecutar en un entorno donde no se pueda iniciar `gzip` y comprobar que el programa informa del error, recoge al hijo y limpia las salidas generadas.

Para probar `SIGUSR1` y `SIGTERM`, utilizar suficientes archivos o archivos suficientemente grandes para que el análisis dure varios segundos.



