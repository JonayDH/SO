# Ejercicio práctico: `popenfiles`

## Objetivo

Implementar un programa de Bash llamado `popenfiles` que muestre los archivos abiertos por los procesos del sistema. El programa debe permitir limitar la consulta a un directorio, añadir procesos identificados por su nombre de comando y elegir entre una salida tabular o una salida por campos que incluya la fecha de modificación de cada archivo.

## Ejecución

```text
./popenfiles [-h] [-d directorio] [-f] [-sc]
```

Las opciones pueden combinarse, salvo `-f` y `-sc`, que son incompatibles.

## Opciones

### `-h`

Mostrar la sintaxis de uso y terminar correctamente.

### `-d directorio`

Limitar la consulta a los archivos abiertos que se encuentren directamente dentro del directorio indicado. El directorio debe existir. Si no se especifica esta opción, se consultarán los archivos abiertos sin aplicar ese filtro.

### `-f`

Mostrar la información de `lsof` en formato de campos, usando los registros de nombre de archivo (`-F n`). Para cada ruta de archivo, añadir una línea con su última fecha de modificación. Si no se puede obtener esa fecha, indicarlo mediante el marcador `wNoModificationDate`; si se obtiene, mostrarla con el marcador `y` seguido de la fecha.

### `-sc`

Ordenar las filas de la salida tabular por el nombre del comando, conservando la cabecera de `lsof`. Esta opción no se puede utilizar junto con `-f`.

## Funcionamiento

- Obtener inicialmente los identificadores de proceso con `ps`.
- Consultar los archivos abiertos por esos procesos mediante `lsof`.
- Si está definida la variable de entorno `OPEN_FILES_COMM`, añadir a la consulta los procesos cuyo nombre de comando coincida con su valor.
- Si se indica `-d`, restringir `lsof` al directorio indicado.
- En el modo normal, mostrar la tabla de `lsof`; con `-sc`, ordenar sus filas por comando.
- En el modo `-f`, mostrar los nombres de archivo como registros de campo y añadir la fecha de modificación cuando se pueda consultar.

## Errores y requisitos

El programa debe informar de las opciones o argumentos no válidos, de la falta de un directorio después de `-d`, de un directorio inexistente y de la ausencia del comando `lsof`. Los errores deben terminar con un código distinto de cero.

Se requiere Bash en un sistema tipo Unix y los comandos `lsof`, `ps`, `awk`, `grep`, `sort`, `stat` y `realpath`.