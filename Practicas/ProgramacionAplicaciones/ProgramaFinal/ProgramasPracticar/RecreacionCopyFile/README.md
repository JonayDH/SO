# Ejercicio práctico: recrear una utilidad de copia de archivos

## Objetivo

Implementar un programa en C++ llamado `prueba` que copie un archivo de origen a un archivo de destino utilizando llamadas POSIX. Si el destino indicado es un directorio, la copia debe conservar el nombre base del archivo de origen dentro de ese directorio.

## Ejecución

```text
./prueba ORIGEN DESTINO
```

Ejemplos:

```text
./prueba documento.txt copia.txt
./prueba documento.txt ./copias
```

En el segundo caso, el destino efectivo será `./copias/documento.txt`.

## Requisitos

### 1. Resolver y validar el destino

- Recibir la ruta del archivo de origen y la ruta de destino.
- Si el destino es un directorio, construir la ruta final combinando el directorio con el nombre base del origen.
- Comprobar que el origen y el destino final no identifican el mismo archivo. Para ello, comparar el dispositivo y el número de inodo obtenidos con `stat()`.

### 2. Copiar el contenido

Implementar una función `Copy()` que:

- Abra el origen para lectura.
- Cree el destino si no existe o lo trunque si ya existe.
- Solicite permisos `0644` para el archivo creado.
- Lea y escriba el contenido por bloques de 2048 bytes con `read()` y `write()`.
- Gestione lecturas y escrituras parciales, y devuelva un `std::expected` que indique éxito o el error del sistema.
- Cierre ambos descriptores tanto al terminar correctamente como ante un error.

No se deben utilizar flujos de archivo de C++ ni funciones de E/S de alto nivel para realizar la copia.

## Errores y requisitos generales

Si la copia falla, mostrar el motivo por la salida de error y terminar con un código distinto de cero. Si finaliza correctamente, devolver `EXIT_SUCCESS`. El programa utiliza `stat()`, `open()`, `read()`, `write()` y `close()` en un sistema POSIX; `std::expected` requiere compilar con una versión de C++23 compatible.

## Comprobación recomendada

Copiar un archivo pequeño y otro de varios bloques, y compararlos con `cmp`. Probar también un destino que sea un directorio, una ruta de destino equivalente al origen y errores de apertura por rutas inexistentes o permisos insuficientes.

## Observación sobre el código de esta carpeta

El programa actual asume que se proporcionan los dos argumentos; el enunciado describe la interfaz prevista. La validación explícita de cantidad de argumentos puede añadirse como parte del ejercicio.