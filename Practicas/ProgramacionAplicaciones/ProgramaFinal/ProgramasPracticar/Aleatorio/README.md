# Ejercicio práctico: señales, contador y recuento de líneas

## Objetivo

Desarrollar un programa en C++ que combine dos ejercicios de sistemas operativos: mantener un contador controlado mediante señales y contar las líneas de un archivo usando un proceso hijo. El programa debe utilizar hilos, señales POSIX, una tubería anónima y las llamadas de entrada y salida de bajo nivel.

## Ejecución

```text
./robert archivo_origen archivo_resultado
```

El archivo de resultado se crea o sobrescribe y contiene la salida de `wc -l` aplicada al contenido de `archivo_origen`.

## Parte 1. Contador y señales

- Mantener un contador numérico compartido entre el hilo de trabajo y el hilo que atiende señales.
- Incrementar el contador continuamente mientras no se solicite la parada.
- Bloquear `SIGUSR1`, `SIGUSR2`, `SIGTERM` y `SIGPIPE` antes de crear los hilos.
- Esperar las señales de forma síncrona con `sigtimedwait()`.
- Al recibir `SIGUSR1`, mostrar el valor actual del contador.
- Al recibir `SIGUSR2`, dividir el contador entre dos y mostrar el nuevo valor.
- Al recibir `SIGTERM`, mostrar el valor final y solicitar la parada del hilo contador.
- Utilizar `std::atomic` para compartir el contador y `std::stop_source` / `std::stop_token` para coordinar la parada.

## Parte 2. Contar líneas mediante un proceso hijo

Implementar una función que reciba las rutas del archivo de origen y del archivo de resultado y realice estas operaciones:

1. Crear una tubería anónima con `pipe()` y un proceso hijo con `fork()`.
2. En el hijo, redirigir la entrada estándar al extremo de lectura de la tubería, redirigir la salida estándar al archivo de resultado y ejecutar `wc -l` con una función de la familia `exec`.
3. En el padre, leer el archivo de origen con `open()` y `read()` en bloques de tamaño fijo, y enviar el contenido al hijo mediante `write()`.
4. Cerrar los descriptores que ya no se utilicen y esperar al hijo con `waitpid()`.
5. Informar de errores al abrir, leer o escribir archivos, crear la tubería o el proceso, ejecutar `wc` y esperar al hijo.

## Requisitos generales

- Usar las llamadas POSIX para las operaciones con archivos y tuberías.
- Gestionar correctamente lecturas y escrituras parciales.
- Cerrar los descriptores abiertos en los caminos de éxito y error, y recoger el proceso hijo.
- Usar `std::jthread` para los hilos y evitar accesos simultáneos sin protección al contador.

## Observación sobre el código de esta carpeta

La rutina `CountInfinite()` está implementada, pero la creación de su hilo aparece comentada en `robert.cc`. Por tanto, en la versión actual el contador no aumenta durante la ejecución aunque el hilo de señales puede mostrarlo o dividirlo. La llamada a `CheckLineFile()` sí se ejecuta con las dos rutas recibidas.