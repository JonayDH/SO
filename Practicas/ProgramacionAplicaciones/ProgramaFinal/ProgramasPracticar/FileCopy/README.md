# Ejercicio práctico: `filecopy`

**Duración orientativa:** 2 horas\
**Puntuación total:** 10 puntos

## Objetivo

Implementar un programa en C++ llamado `filecopy` que copie un archivo a
un directorio de destino. Durante la copia, debe permitir consultar el
progreso mediante `SIGUSR1` y cancelar la operación mediante `SIGTERM`.

Cuando la copia termine correctamente, el programa creará un proceso
hijo que ejecutará `wc -c` sobre el archivo copiado y guardará la salida
en un archivo `.info`.

## Ejecución

``` bash
./filecopy archivo_origen directorio_destino
```

Por ejemplo, `./filecopy documento.txt /tmp/copias` debe generar:

``` text
/tmp/copias/documento.txt
/tmp/copias/documento.txt.info
```

El archivo `.info` solo se genera si la copia termina correctamente.

------------------------------------------------------------------------

## Parte 1. Validación de argumentos y copia --- 4 puntos

### 1.a. Validación de argumentos y destino --- 0,75 puntos

-   Recibir exactamente dos argumentos: archivo de origen y directorio
    de destino.
-   Comprobar que el destino existe y es un directorio.
-   Ante argumentos incorrectos o destino no válido, mostrar un error y
    terminar con un código distinto de `EXIT_SUCCESS`.

### 1.b. Obtener el nombre del archivo --- 0,5 puntos

Implementar una función que reciba una ruta y devuelva únicamente el
nombre del archivo, sin los directorios de la ruta.

### 1.c. Construir la ruta de destino --- 0,5 puntos

Implementar una función que construya la ruta completa del archivo
copiado dentro del directorio de destino, utilizando el nombre obtenido
en el apartado anterior.

### 1.d. Copiar el archivo --- 2,25 puntos

Implementar `copy_file()` utilizando las llamadas POSIX `open()`,
`read()`, `write()` y `close()`.

Requisitos:

-   Abrir el origen en modo lectura.
-   Crear o sobrescribir el destino con permisos `0600`.
-   Copiar el contenido en bloques de 512 bytes.
-   Gestionar correctamente lecturas y escrituras parciales.
-   Comprobar y gestionar los errores de entrada/salida.
-   Cerrar los descriptores tanto si la operación termina correctamente
    como si falla.

No se permite utilizar `std::ifstream` ni `std::ofstream` para realizar
la copia.

------------------------------------------------------------------------

## Parte 2. Crear un proceso hijo para ejecutar `wc` --- 2,5 puntos

Esta parte se realiza únicamente cuando la copia termina correctamente.

### 2.a. Crear un proceso hijo --- 0,75 puntos

Crear un proceso hijo mediante `fork()`.

### 2.b. Ejecutar `wc -c` --- 0,75 puntos

El proceso hijo debe ejecutar `wc -c archivo_copiado`, utilizando una
función de la familia `exec`.

### 2.c. Redirigir la salida estándar --- 0,5 puntos

Redirigir la salida estándar del hijo al archivo `archivo_copiado.info`,
utilizando `open()` y `dup2()`. El archivo debe crearse o
sobrescribirse.

### 2.d. Esperar al proceso hijo --- 0,5 puntos

El padre debe esperar al hijo mediante `waitpid()` y comprobar cómo ha
terminado, incluyendo los errores y el código de salida.

------------------------------------------------------------------------

## Parte 3. Concurrencia y manejo síncrono de señales --- 3,5 puntos

La copia debe realizarse en un hilo independiente. Otro hilo debe
encargarse de esperar y atender las señales.

### 3.a. Preparación y creación de los hilos --- 1 punto

-   Bloquear `SIGUSR1` y `SIGTERM` antes de crear los hilos.
-   Utilizar `pthread_sigmask()` para bloquear las señales.
-   Crear los hilos con `std::jthread`.
-   Dedicar un hilo a esperar las señales mediante `sigtimedwait()`.
-   Utilizar `std::stop_source` y `std::stop_token` para gestionar la
    cancelación cooperativa de la copia y la finalización de los hilos.

### 3.b. Consultar el progreso con SIGUSR1 --- 1 punto

Cuando llegue `SIGUSR1`, el hilo de señales debe mostrar los bytes
copiados y el tamaño total del archivo.

El hilo de copia debe actualizar el contador de bytes copiados. Como
ambos hilos acceden a ese contador, debe utilizarse `std::atomic`.

### 3.c. Cancelar la copia con SIGTERM --- 1 punto

Cuando llegue `SIGTERM`:

-   El hilo de señales debe solicitar la cancelación de la copia.
-   El hilo de copia debe comprobar periódicamente si se ha solicitado
    la cancelación.
-   Si se cancela, deben cerrarse los descriptores abiertos.
-   Debe eliminarse el archivo de destino incompleto.
-   El programa debe terminar indicando que la copia ha sido cancelada.

### 3.d. Finalización y limpieza --- 0,5 puntos

Asegurarse de que todos los hilos terminan correctamente, los
descriptores quedan cerrados y el proceso hijo es recogido por el padre.
No deben quedar archivos de destino incompletos tras una cancelación.

------------------------------------------------------------------------

## Pruebas recomendadas

1.  **Copia normal:** comprobar que el contenido del origen y del
    destino es idéntico.
2.  **Archivo `.info`:** comprobar que contiene la salida de `wc -c`
    para el archivo copiado.
3.  **Consulta de progreso:** enviar `SIGUSR1` durante la copia y
    comprobar que el contador aumenta.
4.  **Cancelación:** enviar `SIGTERM` durante la copia y comprobar que
    el archivo incompleto se elimina.
5.  **Argumentos incorrectos:** ejecutar el programa con un número
    incorrecto de argumentos.
6.  **Destino inválido:** indicar un directorio inexistente o una ruta
    que no sea un directorio.
7.  **Origen inexistente:** comprobar el error al abrir el archivo de
    origen.

Para probar las señales y la cancelación, conviene utilizar archivos
suficientemente grandes como para que la copia tarde varios segundos.

------------------------------------------------------------------------

## Distribución orientativa del tiempo

  Parte                                                         Tiempo
  -------------------------------------------------- -----------------
  Parte 1: validación y copia                               40 minutos
  Parte 2: `fork`, `exec`, redirección y `waitpid`          30 minutos
  Parte 3: hilos y señales                                  40 minutos
  Pruebas finales                                           10 minutos
  **Total**                                            **120 minutos**

## Resumen de puntuación

  Apartado      Puntos
  ----------- --------
  Parte 1            4
  Parte 2          2,5
  Parte 3          3,5
  **Total**     **10**
