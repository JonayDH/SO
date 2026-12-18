# Ejercicio práctico: contador concurrente controlado por señales

## Objetivo

Crear un programa en C++ que incremente un contador en un hilo de trabajo y permita consultar o detenerlo mediante señales POSIX atendidas de forma síncrona en otro hilo.

## Ejecución

```text
./celeste
```

El programa no recibe argumentos. Una vez iniciado, queda ejecutándose hasta que se solicite la parada del contador.

## Requisitos

1. Crear un conjunto de señales con `SIGUSR1` y `SIGUSR2`, y bloquearlas con `pthread_sigmask()` antes de crear los hilos.
2. Mantener el contador como `std::atomic<int>` para que ambos hilos puedan acceder a él sin una condición de carrera.
3. Crear un hilo de trabajo que incremente el contador mientras su `std::stop_token` no indique una solicitud de parada.
4. Crear un hilo dedicado a esperar señales mediante `sigtimedwait()`.
5. Cuando llegue `SIGUSR1`, mostrar el valor actual del contador.
6. Cuando llegue `SIGUSR2`, solicitar la parada del hilo de trabajo y mostrar el valor final.
7. Esperar la finalización de los hilos antes de terminar el proceso.

## Funciones auxiliares

El archivo `funciones.cc` también contiene dos operaciones finitas sobre un contador: incrementarlo cien veces y multiplicarlo por ocho mediante tres duplicaciones sucesivas. Se pueden utilizar como ejercicios complementarios de acceso concurrente a datos; la ejecución principal actual utiliza el contador infinito.

## Consideraciones

- La fuente de parada debe compartirse entre el hilo de señales y el hilo de trabajo mediante `std::stop_source` y `std::stop_token`.
- El hilo de señales debe usar una espera con tiempo límite para poder revisar periódicamente si debe finalizar.
- Los errores al bloquear o esperar señales deben tratarse de forma controlada.
- Compilar en un sistema POSIX con soporte para hilos de C++20.

## Comprobación manual

Iniciar el programa y, desde otra terminal, enviar `SIGUSR1` al proceso para consultar el contador. Enviar después `SIGUSR2` para detener el contador y comprobar que el programa finaliza de forma ordenada.