# Ejercicio práctico: `open_files`

## Objetivo

Implementar un programa de Bash llamado `open_files` que genere un resumen por usuario con su UID, el PID de su proceso más antiguo y el número de archivos regulares que tiene abiertos. El resumen debe poder limitarse a usuarios conectados o desconectados, a una lista de usuarios, a las rutas que coincidan con una expresión regular y, opcionalmente, a los archivos de un directorio.

## Ejecución

```text
./open_files [-h | --help] [-f regexp] [-o | --offline] [-u usuario...] [-s | --sort]
```

Las opciones pueden indicarse en cualquier orden. Después de `-u` o `--user` se pueden proporcionar varios nombres de usuario; la lista termina al encontrar otra opción.

## Opciones

### `-h`, `--help`

Mostrar la sintaxis de uso y terminar correctamente.

### `-f regexp`

Contar únicamente los archivos cuyas rutas coincidan con la expresión regular extendida indicada. Si no se especifica, se cuentan todas las rutas de archivos regulares consideradas por el programa.

### `-o`, `--offline`

Mostrar los usuarios sin sesiones conectadas. El programa obtiene las cuentas del sistema de `/etc/passwd` y las compara con los usuarios conectados que informa `who`. Sin esta opción, muestra los usuarios conectados.

### `-u usuario...`, `--user usuario...`

Limitar el resumen a uno o más usuarios existentes. Cada usuario indicado debe existir. La selección se combina con `-o`: se muestran únicamente los usuarios solicitados que estén conectados, o los que estén desconectados si se usa esa opción.

### `-s`, `--sort`

Ordenar la tabla por número de archivos abiertos de mayor a menor y, en caso de empate, por nombre de usuario.

## Directorio opcional mediante variable de entorno

Si se define `OPEN_FILES_FOLDER`, contar solo los archivos abiertos dentro de ese directorio y sus subdirectorios. La ruta debe corresponder a un directorio existente. Si la variable no está definida, se consideran los archivos abiertos del usuario sin limitar por directorio.

## Formato de salida

Mostrar una tabla con las columnas siguientes:

| Columna | Contenido |
| --- | --- |
| `USUARIO` | Nombre de la cuenta |
| `UID` | Identificador numérico del usuario |
| `PID_ANTIGUO` | PID del proceso más antiguo del usuario; mostrar `NA` si no tiene procesos |
| `N_ARCHIVOS` | Número de archivos regulares abiertos que cumplen los filtros |

## Funcionamiento y errores

Comprobar que `lsof` está instalado y validar el directorio indicado en `OPEN_FILES_FOLDER`, si existe. Comprobar también que cada usuario solicitado es válido. Ante una opción desconocida, argumentos no válidos, una expresión regular ausente, un usuario inexistente, un directorio no válido o una dependencia ausente, mostrar un mensaje de error y terminar con un código distinto de cero.

Se requiere Bash en un sistema tipo Unix y los comandos `lsof`, `who`, `id`, `pgrep`, `sort`, `comm`, `grep`, `awk`, `cut`, `cat`, `wc` y `mktemp`.