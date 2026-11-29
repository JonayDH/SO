# Modificación: copia concurrente de varios archivos

## Objetivo

Modificar el programa `copy` de la práctica de Sistemas Operativos para que, cuando se indiquen varios archivos de origen, estos se copien de forma concurrente, utilizando un hilo de ejecución independiente para cada archivo.

## Requisitos

- El programa aceptará varios archivos de origen en la línea de comandos.
- Cuando se indiquen varios archivos, el destino deberá ser un directorio existente.
- Se creará un hilo de copia (`std::jthread`) por cada archivo de origen.
- Cada hilo será responsable de copiar un único archivo, utilizando la función `copy_file()` o `copy_file_compressed()`, según las opciones indicadas.
- Los archivos se copiarán en paralelo, sin esperar a que termine la copia de un archivo para comenzar la de otro.
- Cada archivo tendrá su propia estructura `CopyProgress`, que permitirá consultar individualmente el progreso de su copia.
- El progreso de cada archivo se actualizará mediante un contador atómico, de manera que pueda ser consultado por el hilo encargado de atender las señales.
- Si falla la copia de un archivo, se informará del error y los demás hilos continuarán con sus respectivas copias.
- Si se solicita la cancelación mediante `SIGINT` o `SIGTERM`, todas las copias en curso deberán cancelarse cooperativamente, eliminando los archivos de destino que hayan quedado incompletos.
- La señal `SIGUSR1` mostrará el progreso de todos los archivos, indicando los bytes copiados, el tamaño total y el porcentaje correspondiente.
- El programa terminará con un código distinto de `EXIT_SUCCESS` si alguna de las copias falla o es cancelada.
- Antes de que termine el programa, todos los hilos deberán haber finalizado y todos los recursos utilizados deberán haberse liberado correctamente.

## Consideraciones:

- Se utilizarán `std::jthread`, `std::stop_source`, `std::stop_token` y `std::atomic` para gestionar la concurrencia y la cancelación.
- Las señales se bloquearán antes de crear los hilos y se atenderán síncronamente mediante `sigtimedwait()` en un hilo dedicado.
- La creación de procesos hijos para realizar copias comprimidas deberá ser segura en un programa multihilo, siguiendo las precauciones necesarias entre `fork()` y `exec()`.
- No se utilizará `detach()` ni mecanismos de cancelación forzada de hilos.