# Modificación: Modo de descompresión

## Objetivo

Ampliar el programa de copia de archivos para permitir descomprimir un archivo previamente comprimido mediante una nueva opción de línea de comandos `-d`.

## Descripción

Se añade un nuevo modo de funcionamiento que permite descomprimir un archivo de origen y guardar el resultado en una ruta de destino indicada por el usuario.

La opción `-d` debe ser incompatible con las opciones de compresión existentes:

- `-z`: compresión con gzip.
- `-j`: compresión con bzip2.
- `-x`: compresión con xz.

## Uso

```bash
./copy -d archivo_comprimido destino



