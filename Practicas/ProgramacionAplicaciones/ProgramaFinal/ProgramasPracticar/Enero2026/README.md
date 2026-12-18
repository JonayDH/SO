# Ejercicio práctico: ejecutar un script al recibir una señal

## Objetivo

Implementar un programa en C++ llamado `execscript` que permanezca esperando señales. Cada vez que reciba `SIGUSR1`, debe copiar el script indicado, identificar el intérprete de su línea *shebang* y ejecutarlo como proceso hijo. `SIGTERM` debe finalizar el servidor de forma ordenada.

## Ejecución

```text
./execscript ruta_script directorio_salida
```

El directorio de salida debe existir. Por ejemplo, al ejecutar:

```text
./execscript ./tarea.sh ./resultados
```

cada `SIGUSR1` inicia una ejecución del script y genera archivos con estos nombres:

```text
resultados/tarea.sh.last
resultados/tarea.sh.out
resultados/tarea.sh.err
```

La copia `.last` se crea con permisos solicitados `0600`. La salida estándar y la salida de error de la ejecución se redirigen, respectivamente, a los archivos `.out` y `.err`; si se vuelve a recibir `SIGUSR1`, esos archivos se sobrescriben.

## Funcionamiento

1. Comprobar que se han indicado la ruta del script y el directorio de salida, y validar que el directorio existe.
2. Bloquear `SIGUSR1` y `SIGTERM` y esperar ambas señales mediante `sigwaitinfo()`.
3. Al recibir `SIGUSR1`, copiar el script en el directorio de salida añadiendo `.last` al nombre base. Leer su primera línea para obtener la ruta del intérprete indicada por `#!`.
4. Si el script no tiene una línea *shebang*, informar del problema y volver a esperar una señal.
5. Crear un proceso hijo con `fork()`. El hijo debe redirigir su salida estándar y su salida de error a los archivos correspondientes y ejecutar el intérprete con el script.
6. El proceso padre debe esperar al hijo con `waitpid()` e informar si terminó con error o fue terminado por una señal. Un error en una ejecución no debe impedir que el servidor atienda solicitudes posteriores. El código actual usa la primera línea de la copia `.last` para obtener el intérprete, pero entrega al intérprete la ruta original del script.
7. Al recibir `SIGTERM`, dejar el bucle y terminar.

## Gestión de errores y recursos

- Devolver o comunicar los errores de lectura, escritura y apertura de archivos, creación de procesos, redirección y ejecución del intérprete.
- Cerrar los descriptores abiertos si una operación falla.
- No continuar con la ejecución cuando no se pueda identificar un intérprete válido.
- Usar las llamadas POSIX `open()`, `read()`, `write()`, `close()`, `stat()`, `fork()`, `execv()` y `waitpid()` según corresponda.

## Comprobación manual

Probar con un script ejecutable que tenga una línea `#!` válida y que escriba tanto en la salida estándar como en la salida de error. Enviar varias veces `SIGUSR1` y comprobar los archivos generados; enviar `SIGTERM` para detener el servidor.