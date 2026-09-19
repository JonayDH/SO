# 🐚 Apuntes de BASH

> **Unidades 1, 2 y 3** · Shell, sistema de archivos, redirecciones, filtros y control de trabajos
>
> Apuntes reorganizados a partir de los tres documentos PDF proporcionados, conservando además las notas propias que ya había en `Apuntes.md`.

---

## 📚 Índice

- [Unidad 1 — Shell, terminal y comandos](#unidad-1--shell-terminal-y-comandos)
  - [1.1. Shell y terminal](#11-shell-y-terminal)
  - [1.2. Cómo funciona una shell al ejecutar un comando](#12-cómo-funciona-una-shell-al-ejecutar-un-comando)
  - [1.3. Tipos de comandos](#13-tipos-de-comandos)
  - [1.4. Búsqueda de comandos y `PATH`](#14-búsqueda-de-comandos-y-path)
  - [1.5. Argumentos y opciones](#15-argumentos-y-opciones)
  - [1.6. Varios comandos e historial](#16-varios-comandos-e-historial)
  - [1.7. `type`: identificar comandos](#17-type-identificar-comandos)
  - [1.8. Problemas frecuentes](#18-problemas-frecuentes)
  - [1.9. Cómo obtener ayuda](#19-cómo-obtener-ayuda)
- [Unidad 2 — Navegación y manipulación del sistema de archivos](#unidad-2--navegación-y-manipulación-del-sistema-de-archivos)
  - [2.1. Organización del sistema de archivos](#21-organización-del-sistema-de-archivos)
  - [2.2. Directorio de trabajo y directorio personal](#22-directorio-de-trabajo-y-directorio-personal)
  - [2.3. Rutas absolutas y relativas](#23-rutas-absolutas-y-relativas)
  - [2.4. Atajos y nombres de archivo](#24-atajos-y-nombres-de-archivo)
  - [2.5. Directorios importantes](#25-directorios-importantes)
  - [2.6. Exploración: `ls`, `find`, `less` y `file`](#26-exploración-ls-find-less-y-file)
  - [2.7. Manipulación: `cp`, `ln`, `mv`, `rm` y `mkdir`](#27-manipulación-cp-ln-mv-rm-y-mkdir)
  - [2.8. Comodines (`wildcards`)](#28-comodines-wildcards)
  - [2.9. Permisos](#29-permisos)
  - [2.10. `chmod` y notación octal](#210-chmod-y-notación-octal)
  - [2.11. Permisos de directorios](#211-permisos-de-directorios)
  - [2.12. Superusuario, `su` y `sudo`](#212-superusuario-su-y-sudo)
  - [2.13. `chown` y `chgrp`](#213-chown-y-chgrp)
- [Unidad 3 — Redirecciones, tuberías, filtros y control de trabajos](#unidad-3--redirecciones-tuberías-filtros-y-control-de-trabajos)
  - [3.1. Entrada y salidas estándar](#31-entrada-y-salidas-estándar)
  - [3.2. Redirecciones](#32-redirecciones)
  - [3.3. Tuberías](#33-tuberías)
  - [3.4. Filtros](#34-filtros)
  - [3.5. `grep` y expresiones regulares](#35-grep-y-expresiones-regulares)
  - [3.6. `sed`](#36-sed)
  - [3.7. `awk`](#37-awk)
  - [3.8. `printf`](#38-printf)
  - [3.9. Filtros + redirecciones](#39-filtros--redirecciones)
  - [3.10. Control de trabajos](#310-control-de-trabajos)
  - [3.11. Procesos, sesiones y grupos de procesos](#311-procesos-sesiones-y-grupos-de-procesos)
  - [3.12. Segundo plano y primer plano](#312-segundo-plano-y-primer-plano)
  - [3.13. `jobs`, `ps`, `fg`, `bg` y `kill`](#313-jobs-ps-fg-bg-y-kill)
  - [3.14. Señales de procesos](#314-señales-de-procesos)
- [📝 Notas adicionales del borrador original](#-notas-adicionales-del-borrador-original)
- [⚡ Chuleta final de comandos](#-chuleta-final-de-comandos)

---

# Unidad 1 — Shell, terminal y comandos

**Fuente:** *BASH Unidad 1 — Shell, terminal y trabajar con comandos* (18 páginas).

> 💡 **Idea clave:** la **shell** es el programa que interpreta los comandos que escribimos y utiliza los servicios del sistema operativo para atender nuestras peticiones.

## 1.1. Shell y terminal

### ¿Qué es la shell?

La **shell** proporciona una **interfaz de línea de comandos (CLI)**. Lee los comandos escritos mediante el teclado, los interpreta y usa los servicios del sistema operativo para ejecutarlos.

Al abrir una shell normalmente aparece un **prompt**, que indica que está lista para recibir un nuevo comando.

Ejemplo:

```bash
yo@mihost:~$ cat hola.txt
```

En este prompt:

| Parte | Significado |
|---|---|
| `yo` | Usuario actual |
| `mihost` | Nombre del equipo |
| `~` | Directorio de trabajo actual; `~` representa el directorio personal |
| `$` | Prompt habitual de un usuario no superusuario |

Para terminar de introducir un comando se pulsa `ENTER`.

### CLI frente a GUI

Las interfaces de línea de comandos siguen siendo útiles porque resultan cómodas para determinadas tareas y facilitan la creación de **scripts** para automatizar trabajos rutinarios.

En Linux y sistemas POSIX, una de las shells más utilizadas es **Bash**. También existen otras, como `ksh`, `tcsh` y `zsh`. En macOS actuales, la shell por defecto es `zsh`; en Windows aparecen tradicionalmente `cmd.exe` y PowerShell.

### ¿Qué es una terminal?

Tradicionalmente, una **terminal** o consola era la combinación de:

- un dispositivo de entrada, como un teclado;
- un dispositivo de salida, como una pantalla de caracteres alfanuméricos.

Actualmente lo habitual es utilizar un **emulador de terminal**: un programa que simula una terminal no gráfica dentro del entorno gráfico y permite interactuar con una shell.

Ejemplos citados en el material: `gnome-terminal`, `konsole`, `xterm`, `rxvt`, `kvt`, `nxterm`, `eterm` y las terminales integradas en IDE como Visual Studio Code, Eclipse, IntelliJ IDEA / CLion o Visual Studio.

### Consola del sistema y terminales virtuales

En Linux sin entorno gráfico puede aparecer una consola del sistema que permite trabajar con varias terminales virtuales.

Atajos mostrados en el material:

| Acción | Atajo |
|---|---|
| Cambiar de terminal virtual desde la consola | `ALT+F1`, `ALT+F2`, … |
| Cambiar desde el entorno gráfico | `CTRL+ALT+F1`, `CTRL+ALT+F2`, … |
| Volver al entorno gráfico en configuraciones donde sea la VT7 | `ALT+F7` |

> 📌 El diagrama de la **página 5** ilustra cómo se puede saltar entre varias terminales virtuales y volver al entorno gráfico mediante estas combinaciones.

---

## 1.2. Cómo funciona una shell al ejecutar un comando

La shell no suele realizar por sí misma todas las operaciones que solicitamos. Por ejemplo, para algo tan sencillo como:

```bash
cat hola.txt
```

la shell puede solicitar al sistema operativo que:

1. abra el fichero (`open()`),
2. lea su contenido (`read()`),
3. escriba el contenido en pantalla (`printf()`).

Una vez terminado el comando, la shell vuelve a mostrar el prompt.

---

## 1.3. Tipos de comandos

El material distingue cuatro tipos principales:

| Tipo | Descripción |
|---|---|
| Programa ejecutable | Un programa binario o un script disponible en el sistema de archivos. |
| Comando interno (*built-in*) | Forma parte de la propia Bash, como `cd`. |
| Función de la shell | Mini-script definido y cargado en el entorno de la shell. |
| Alias | Un nombre definido a partir de otro comando. |

Esto es importante porque **dos comandos con el mismo nombre pueden tener comportamientos diferentes** según sean un alias, un *built-in*, una función o un ejecutable localizado mediante `PATH`.

---

## 1.4. Búsqueda de comandos y `PATH`

La shell no busca un comando externo por todo el sistema de archivos. Busca en los directorios incluidos en la variable de entorno **`PATH`**.

Consultar `PATH`:

```bash
echo $PATH
```

En Linux/POSIX, los directorios se separan mediante `:`.

Ejemplo:

```text
/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games
```

Cuando se ejecuta un comando externo, la shell recorre los directorios de `PATH` **en el orden en el que aparecen** y utiliza el primer ejecutable con ese nombre que encuentra.

### Localizar un ejecutable

```bash
which cat
```

Ejemplo del material:

```text
/usr/bin/cat
```

Para asegurarnos de ejecutar un ejecutable concreto, podemos escribir su ruta completa:

```bash
/opt/bin/cat hola.txt
```

> 📌 El propio PDF señala que `which` es una utilidad con funcionamiento similar a `type -P`, pero que `which` no es un comando estándar POSIX. También se menciona `command -v comando` como forma recomendada por POSIX para conocer la ruta de un comando.

---

## 1.5. Argumentos y opciones

Al pulsar `ENTER`, la shell recibe la línea escrita. En el esquema básico del material, la primera palabra es el **comando** y las siguientes son sus **argumentos**.

Ejemplo:

```bash
cat -n -A hola.txt mundo.txt README.me
```

Aquí:

- `cat` → comando.
- `-n`, `-A` → opciones.
- `hola.txt`, `mundo.txt`, `README.me` → argumentos adicionales.

La shell **no sabe qué argumentos espera un comando concreto** ni qué significado tiene cada uno. Esa interpretación corresponde al propio programa.

En programas escritos en C/C++, los argumentos llegan a `main()` como cadenas:

```c
int main(int argc, char* argv[]) { ... }
```

### Convenciones habituales para las opciones

Aunque no son obligatorias, el material destaca varias convenciones:

- opciones cortas: `-n`;
- opciones largas: `--number`;
- varias opciones cortas pueden compactarse: `-n -A` → `-nA`;
- `-h` / `--help` suele mostrar ayuda;
- `-q` / `--quiet` suele indicar un modo silencioso;
- `-v` / `--verbose` suele activar más información;
- `-r` / `-R` suele emplearse para operaciones recursivas.

Ejemplo:

```bash
cat -n -A hola.txt
cat -nA hola.txt
cat --number --show-all hola.txt
```

**Importante:** estas convenciones no son obligatorias. El material pone como ejemplos `tar` y `find`, que no siguen exactamente todas ellas.

### Opciones que necesitan argumentos

Algunas opciones necesitan que después indiquemos un valor. Por ejemplo:

```bash
tar -zc -f archivo_comprimido.tgz /directorio/a/comprimir
```

La opción `-f` necesita el nombre del archivo que recibirá el resultado.

---

## 1.6. Varios comandos e historial

### Ejecutar varios comandos en una línea

Bash permite separar comandos mediante `;`:

```bash
cd /etc; cat passwd; cd
```

Se ejecutan de izquierda a derecha, esperando a que termine cada uno antes de ejecutar el siguiente.

### Historial

Los comandos ejecutados se guardan en el historial:

```bash
history
```

Atajos y expansiones mencionados en el PDF:

| Atajo / sintaxis | Función |
|---|---|
| `↑` | Retrocede por el historial. |
| `↓` | Avanza por el historial. |
| `CTRL+R` + texto | Busca hacia atrás en el historial. |
| `!posición` | Ejecuta el comando de esa posición del historial. |
| `!!` | Repite el último comando. |
| `!cadena` | Ejecuta el comando más reciente que empiece por esa cadena. |
| `!$` o `ALT+.` | Recupera el último argumento del comando anterior. |
| `!*` | Recupera todos los argumentos del comando anterior. |

---

## 1.7. `type`: identificar comandos

El comando interno `type` permite averiguar de qué tipo es un comando:

```bash
type cd
type ls
type cp
```

El material muestra casos como:

- `cd` → comando interno;
- `ls` → alias;
- `cp` → ejecutable.

Opciones especialmente útiles:

| Comando | Resultado |
|---|---|
| `type -t comando` | Muestra solo el tipo: `alias`, `builtin`, `file`, `keyword` o `function`. |
| `type -p comando` | Muestra la ruta del ejecutable si es un programa. |
| `type -P comando` | Busca la ruta en `PATH`, ignorando alias, funciones o built-ins con el mismo nombre. |
| `type -a comando` | Muestra todas las definiciones posibles del comando. |

Ejemplo:

```bash
type -P ls
```

Resultado del material:

```text
/usr/bin/ls
```

---

## 1.8. Problemas frecuentes

### `Command not found`

Significa que la shell no encuentra el comando solicitado.

Causas indicadas en el material:

1. error al escribir el nombre;
2. el programa no está instalado;
3. el programa está instalado, pero no está en ningún directorio de `PATH`.

Comprobaciones útiles:

```bash
type -P comando
echo $PATH
```

Si conocemos la ubicación, también podemos ejecutar el programa indicando su ruta completa:

```bash
/opt/mi_proyecto/bin/mi_comando
```

### `Permission denied`

Puede aparecer porque:

- el archivo no tiene permiso de ejecución para nuestro usuario;
- no tenemos permisos para acceder al directorio correspondiente;
- la operación requiere privilegios de administrador.

Ejemplo de comprobación:

```bash
type -P mi_comando
ls -l /usr/local/bin/mi_comando
```

El material relaciona este problema con los permisos que se estudian en la Unidad 2 y menciona `su` y `sudo`.

### Un comando parece "colgado"

| Atajo | Acción |
|---|---|
| `CTRL+C` | Interrumpe el comando actual. |
| `CTRL+Z` | Suspende el comando y lo deja detenido. |
| `CTRL+D` | Envía EOF; resulta útil cuando un programa está esperando entrada del usuario. |

### Pantalla desordenada

```text
CTRL+L
```

Limpia la pantalla.

También puede utilizarse:

```bash
reset
```

para reiniciar completamente el terminal a su estado inicial.

---

## 1.9. Cómo obtener ayuda

### `--help`

Muchos comandos proporcionan una ayuda rápida mediante:

```bash
mkdir --help
```

La sintaxis de ayuda también enseña convenciones como:

- `[elemento]` → elemento opcional;
- `A|B` → alternativas excluyentes.

Ejemplo del material:

```text
cd [-L|-P] [dir]
```

significa que `-L` o `-P` son opcionales, pero no ambas a la vez, y que `dir` también es opcional.

### `man`

Permite consultar la **página de manual** de un programa:

```bash
man ls
```

Atajos habituales dentro de `man`/`less`:

| Tecla / combinación | Acción |
|---|---|
| `RePág` / `b` | Página anterior |
| `AvPág` / `ESPACIO` | Página siguiente |
| `G` | Final |
| `1G` | Principio |
| `/texto` | Buscar |
| `n` | Repetir búsqueda |
| `h` | Ayuda de `less` |
| `q` | Salir |

Las páginas de manual están organizadas en secciones. Ejemplos del material:

```bash
man 1 write
man 2 write
man 3 printf
man -a write
```

Además, Bash tiene su propio manual:

```bash
man bash
```

Los comandos internos de Bash no tienen necesariamente una página de `man` independiente. Para ellos resulta especialmente útil `help`.

### `help`

Ayuda integrada para comandos internos de Bash:

```bash
help cd
help -m cd
```

### `apropos`

Cuando no conocemos el nombre exacto del programa, `apropos` busca el término en las descripciones de las páginas del manual:

```bash
apropos zip
```

---

# Unidad 2 — Navegación y manipulación del sistema de archivos

**Fuente:** *BASH Unidad 2 — Navegación y manipulación del sistema de archivos* (24 páginas).

> 💡 **Idea clave:** en Linux el sistema de archivos se organiza como un **único árbol** que parte del directorio raíz `/`. En la shell nos movemos por él mediante rutas absolutas o relativas.

## 2.1. Organización del sistema de archivos

Comandos básicos para navegar:

| Comando | Función |
|---|---|
| `pwd` | Mostrar el directorio de trabajo. |
| `cd` | Cambiar el directorio de trabajo. |
| `ls` | Listar archivos y directorios. |

En Linux y sistemas tipo UNIX:

- el primer directorio es `/` (**raíz**);
- no existe el concepto de letras de unidad como `C:` o `D:` para construir árboles independientes;
- distintos dispositivos pueden aparecer montados en diferentes ramas, pero todo forma parte del mismo árbol.

### La metáfora del laberinto

El material usa una imagen muy útil:

- el **directorio** es la habitación en la que estás;
- el contenido de esa habitación son sus archivos;
- el directorio padre y los subdirectorios son las puertas de salida;
- una ruta describe cómo llegar a otra habitación.

> 📌 El dibujo de la **página 3** compara visualmente una **ruta absoluta** y una **ruta relativa**: ambas pueden llevar al mismo destino, pero parten de referencias distintas.

---

## 2.2. Directorio de trabajo y directorio personal

El **directorio de trabajo** es el directorio en el que estamos situados en cada momento.

Consultar la ruta actual:

```bash
pwd
```

Cambiar de directorio:

```bash
cd /var/lib
pwd
```

Subir al directorio padre:

```bash
cd ..
pwd
```

El directorio de trabajo se **hereda**: si desde una shell cambiamos de directorio y después ejecutamos otro comando, ese comando parte del nuevo directorio de trabajo.

### Directorio personal

Al iniciar una sesión, el directorio de trabajo inicial es normalmente el **directorio personal** del usuario, por ejemplo:

```text
/home/tu_nombre_de_usuario
```

La elección concreta depende del administrador del sistema.

---

## 2.3. Rutas absolutas y relativas

### Ruta absoluta

Comienza en `/` y recorre el árbol hasta el destino.

Ejemplo:

```bash
cd /usr/bin
pwd
```

Resultado:

```text
/usr/bin
```

La ruta `/usr/bin` significa:

```text
/  → raíz
└── usr
    └── bin
```

### Ruta relativa

Comienza en el directorio de trabajo actual.

Dos referencias especiales:

| Símbolo | Significado |
|---|---|
| `.` | Directorio actual |
| `..` | Directorio padre |

Ejemplos:

```bash
cd ..
cd ./bin
cd bin
```

En casi todos los casos, `./` puede omitirse cuando la ruta es relativa.

> ✅ Regla práctica: si una ruta empieza por `/`, es **absoluta**. Si no empieza por `/`, es **relativa**.

---

## 2.4. Atajos y nombres de archivo

### Atajos de `cd`

```bash
cd
cd ~
```

→ van al directorio personal.

```bash
cd ~usuario
```

→ va al directorio personal del usuario indicado.

```bash
cd -
```

→ vuelve al directorio de trabajo anterior.

### Detalles importantes sobre los nombres

- Linux/POSIX distingue entre mayúsculas y minúsculas: `File1` y `file1` son nombres distintos.
- Los nombres que comienzan por `.` son **ocultos**. `ls` no los muestra normalmente, pero `ls -a` sí.
- Linux no entiende las extensiones como una propiedad especial del archivo: las aplicaciones pueden usarlas como convención, pero el sistema permite otros nombres.
- Aunque se admiten espacios y puntuación, el material recomienda limitarse a `.`, `-` y `_`, evitando especialmente espacios.

---

## 2.5. Directorios importantes

| Ruta | Función según el material |
|---|---|
| `/` | Directorio raíz del sistema de archivos. |
| `/boot` | Archivos del núcleo y del cargador de arranque. |
| `/etc` | Configuración del sistema. |
| `/etc/passwd` | Información esencial de los usuarios. |
| `/etc/group` | Información esencial de los grupos. |
| `/etc/fstab` | Tabla de dispositivos que se montan durante el arranque. |
| `/etc/hosts` | Nombres de red e IP conocidas localmente. |
| `/etc/init.d` | Scripts tradicionales de inicio de servicios; el material señala que está en desuso frente a `systemd`. |
| `/bin`, `/usr/bin` | Programas del sistema. |
| `/sbin`, `/usr/sbin` | Programas orientados al administrador del sistema. |
| `/usr` | Archivos de soporte de aplicaciones de usuario. |
| `/usr/share/doc` | Documentación. |
| `/usr/share/man` | Páginas de manual. |
| `/usr/src` | Código fuente. |
| `/usr/local` | Programas que no pertenecen a la distribución oficial. |
| `/var` | Datos que cambian durante el funcionamiento del sistema. |
| `/var/log` | Registros de actividad y errores. |
| `/var/spool` | Datos puestos en cola por distintos servicios. |
| `/lib` | Bibliotecas compartidas. |
| `/home` | Directorios personales de los usuarios. |
| `/root` | Directorio personal del administrador. |
| `/tmp` | Archivos temporales. |
| `/dev` | Dispositivos, tratados como archivos especiales. |
| `/proc` | Información dinámica relacionada con el núcleo y los procesos. |
| `/media`, `/mnt` | Puntos de montaje para dispositivos de almacenamiento. |

Para consultar los puntos de montaje en uso:

```bash
mount
```

---

## 2.6. Exploración: `ls`, `find`, `less` y `file`

### `ls`

Lista archivos y directorios.

Ejemplos:

```bash
ls
ls /bin
ls -l
ls -l /bin /etc
ls -la ..
```

`-l` usa el **formato largo** y `-a` incluye los archivos ocultos.

### Formato largo de `ls -l`

Ejemplo:

```text
-rw------- 1 jmtorres jmtorres 576 Apr 17 1998 weather.txt
```

El listado aporta información sobre:

1. permisos y tipo de archivo;
2. número asociado al enlace del archivo en el listado;
3. propietario;
4. grupo;
5. tamaño en bytes;
6. fecha/hora de modificación;
7. nombre.

En la parte de permisos, el primer carácter indica el tipo (`-` para archivo regular, `d` para directorio) y los nueve siguientes se agrupan en propietario, grupo y otros.

### `find`

Busca recursivamente archivos y directorios que cumplan determinadas condiciones.

Sintaxis simplificada:

```bash
find [directorio] [condiciones] [acciones]
```

Si no se indica directorio, se empieza en el directorio actual. Si no se especifica acción, la acción predeterminada es `-print`.

Ejemplos del PDF:

```bash
find /var -name "*.log"
find /tmp -size +200k -print
find -user yo
find /var/spool/mail -atime +30
find /var/tmp -empty -exec rm {} \;
find -type d
find /home -nouser -ls
```

Condiciones citadas:

- nombre o patrón;
- tipo (`f`, `d`, `l`, `p`, …);
- usuario o grupo;
- tamaño;
- permisos;
- tiempos de acceso/modificación;
- enlaces simbólicos, entre otras.

### `less`

Permite visualizar cómodamente archivos de texto:

```bash
less /etc/passwd
```

Las teclas de navegación coinciden en buena medida con las de `man`: `b`, `ESPACIO`, `G`, `1G`, `/texto`, `n`, `h`, `q`.

### `file`

Identifica el tipo de contenido de un archivo:

```bash
file /etc/hosts
```

Ejemplo del material:

```text
/etc/hosts: ASCII text
```

Puede reconocer, entre otros, scripts de Bash, ejecutables ELF, bibliotecas compartidas, archivos TAR, datos comprimidos con `gzip`, documentos HTML, imágenes JPEG, paquetes RPM/DEB y archivos ZIP.

---

## 2.7. Manipulación: `cp`, `ln`, `mv`, `rm` y `mkdir`

### `cp` — copiar

Archivo a archivo:

```bash
cp archivo1 archivo2
```

Varios archivos a un directorio:

```bash
cp archivo1 archivo2 archivo3 directorio_destino
```

Opciones destacadas:

```bash
cp -i archivo1 archivo2
cp -R directorio1 directorio2
```

- `-i` → pide confirmación antes de sobreescribir.
- `-R` → copia directorios y su contenido.

### Enlaces simbólicos

Un **enlace simbólico** es un archivo especial que apunta a otro archivo o directorio. Permite acceder al mismo destino mediante varios nombres.

Ejemplos del material:

```bash
ln -s algun_archivo enlace_simbolico
```

También aparece:

```bash
cp -s algun_archivo enlace_simbolico
```

### `mv` — mover o renombrar

Renombrar:

```bash
mv archivo1 archivo2
```

Mover:

```bash
mv archivo1 archivo2 archivo3 directorio
```

Opción útil:

```bash
mv -i archivo1 archivo2
```

Mover dentro del mismo sistema de archivos suele ser rápido; trasladar a otro dispositivo o sistema de archivos implica copiar y borrar el original, por lo que puede tardar más.

### `rm` — eliminar

```bash
rm archivo1 archivo2
rm -r directorio1 directorio2
```

Opción interactiva:

```bash
rm -i archivo1 archivo2
```

⚠️ El material insiste en que, desde la línea de comandos, no hay papelera ni un comando equivalente para recuperar automáticamente lo borrado.

Cuando se usan comodines con `rm`, recomienda comprobar primero qué elementos coinciden con `ls`.

### `mkdir` — crear directorios

```bash
mkdir directorio1 directorio2 directorio3
```

Con `-p` se crean también los directorios padre necesarios:

```bash
mkdir -p /home/yo/Documentos/SSOO/práctica1
```

---

## 2.8. Comodines (`wildcards`)

La shell puede realizar una **expansión de nombre de ruta** cuando un argumento contiene un comodín.

| Comodín | Significado |
|---|---|
| `*` | Cero o más caracteres. |
| `?` | Exactamente un carácter. |
| `[abc]` | Un carácter entre los indicados. |
| `[!abc]` | Un carácter que no sea ninguno de los indicados. |
| `[inicio-fin]` | Un carácter dentro del rango. |
| `[!inicio-fin]` | Un carácter fuera del rango. |
| `[[:clase:]]` | Clases POSIX como `[:digit:]`, `[:upper:]`, `[:lower:]`, etc. |

Ejemplos:

```text
*                  → todos los archivos
.*                 → nombres que empiezan por `.`
*.txt              → nombres que terminan en `.txt`
b*.txt             → empiezan por `b` y terminan en `.txt`
Data???            → `Data` + exactamente 3 caracteres
[aeiou]*           → empiezan por vocal
[A-Z]*             → empiezan por mayúscula
[0-9]*             → empiezan por dígito
foto[0-9][0-9].jpg → foto01.jpg, foto23.jpg, …
```

Ejemplos algo más avanzados del material:

```text
backup_????_??.tar
[A-Z]*[a-z]
.[!.]*
```

> 💡 **Diferencia importante:** los comodines de la shell sirven para la expansión de nombres de archivo; las expresiones regulares de `grep` usan otra sintaxis y otro propósito.

---

## 2.9. Permisos

Linux es un sistema multiusuario, por lo que cada archivo o directorio tiene permisos para tres grupos:

1. **propietario**;
2. **grupo propietario**;
3. **otros usuarios**.

Los tres permisos básicos son:

| Letra | Permiso |
|---|---|
| `r` | Leer |
| `w` | Escribir |
| `x` | Ejecutar |

Ejemplo:

```bash
ls -l /bin/bash
```

Salida del material:

```text
-rwxr-xr-x 1 root root ... /bin/bash
```

### Cómo leer `-rwxr-xr-x`

```text
- | rwx | r-x | r-x
  |     |     |
  |     |     └── otros
  |     └──────── grupo
  └────────────── propietario
```

- primer carácter `-` → archivo regular;
- `d` en esa posición → directorio;
- primeros 3 permisos → propietario;
- segundos 3 → grupo;
- últimos 3 → otros.

> 📌 El esquema de la **página 21** del PDF representa exactamente esta división en tipo de archivo + propietario + grupo + otros.

---

## 2.10. `chmod` y notación octal

`chmod` cambia los permisos de archivos y directorios.

```bash
chmod 600 hola.txt
```

El material se centra en la **notación octal**. Los permisos se pueden entender como bits:

| Permiso | Binario | Octal |
|---|---:|---:|
| `---` | `000` | `0` |
| `--x` | `001` | `1` |
| `-w-` | `010` | `2` |
| `-wx` | `011` | `3` |
| `r--` | `100` | `4` |
| `r-x` | `101` | `5` |
| `rw-` | `110` | `6` |
| `rwx` | `111` | `7` |

Cada dígito corresponde a **propietario / grupo / otros**.

### Valores frecuentes

| Valor | Permisos | Significado resumido |
|---:|---|---|
| `777` | `rwxrwxrwx` | Sin restricciones. |
| `755` | `rwxr-xr-x` | Propietario completo; grupo y otros pueden leer y ejecutar. |
| `700` | `rwx------` | Solo el propietario tiene acceso. |
| `666` | `rw-rw-rw-` | Todos pueden leer y escribir. |
| `644` | `rw-r--r--` | Propietario lee/escribe; resto solo lee. |
| `600` | `rw-------` | Solo el propietario lee/escribe. |

Ejemplo del borrador original, ahora expresado de forma más compacta:

```bash
chmod 600 hola.txt
```

produce permisos equivalentes a:

```text
-rw-------
```

---

## 2.11. Permisos de directorios

En un directorio, `r`, `w` y `x` tienen un significado específico:

| Permiso | En un directorio significa |
|---|---|
| `r` | Poder listar su contenido. |
| `w` | Poder crear, borrar y renombrar elementos dentro. |
| `x` | Poder entrar en el directorio, por ejemplo con `cd`. |

Configuraciones frecuentes del material:

- `777` → cualquiera puede listar, crear y borrar.
- `755` → propietario con acceso completo; otros pueden listar.
- `700` → acceso completo solo para el propietario.

---

## 2.12. Superusuario, `su` y `sudo`

### `su`

Permite obtener temporalmente una shell de superusuario:

```bash
su
```

El material muestra un prompt de superusuario con `#` en lugar de `$`.

Para salir:

```bash
exit
```

### `sudo`

En muchas distribuciones, especialmente las derivadas de Ubuntu, puede utilizarse `sudo` para ejecutar un comando concreto con privilegios de superusuario:

```bash
sudo vi /etc/passwd
```

El material destaca que de esta manera se puede usar la propia contraseña del usuario en lugar de la del superusuario.

> 🔐 Idea clave: los privilegios de administración deben utilizarse de forma temporal para las tareas que realmente los necesiten.

---

## 2.13. `chown` y `chgrp`

### Cambiar el propietario

```bash
sudo chown usuario hola.txt
```

El material señala que para cambiar el propietario hay que ser superusuario.

### Cambiar el grupo propietario

```bash
chgrp nuevo_grupo hola.txt
```

Según el material, en este caso no hace falta ser superusuario, pero sí ser el propietario del archivo.

---

# Unidad 3 — Redirecciones, tuberías, filtros y control de trabajos

**Fuente:** *BASH Unidad 3 — Redirecciones, tuberías, filtros y control de trabajos* (25 páginas).

> 💡 **Idea clave:** un proceso dispone de **entrada estándar**, **salida estándar** y **salida de error**. Bash permite redirigirlas y conectar comandos mediante tuberías.

## 3.1. Entrada y salidas estándar

Cada proceso trabaja con tres recursos básicos, tratados como archivos:

| Descriptor | Nombre | Uso |
|---:|---|---|
| `0` | Entrada estándar (`stdin`) | Datos que recibe el programa. Normalmente, el teclado. |
| `1` | Salida estándar (`stdout`) | Resultado normal. Normalmente, la pantalla. |
| `2` | Salida de error (`stderr`) | Mensajes de error. Normalmente, también la pantalla, pero por un canal separado. |

> 📌 El diagrama de la **página 2** representa esta relación como: `0 → proceso`, `1 ← salida estándar` y `2 ← salida de error`.

La ventaja de esta abstracción es que podemos cambiar el origen o destino de estas corrientes sin cambiar el programa.

---

## 3.2. Redirecciones

### Redirigir la salida estándar: `>`

```bash
ls -l > lista_archivos.txt
```

- el resultado de `ls` deja de aparecer en pantalla;
- pasa a `lista_archivos.txt`;
- si el archivo ya existe, su contenido se sobrescribe;
- si no existe, se crea.

### Añadir al final: `>>`

```bash
ls >> lista_archivos.txt
```

El contenido nuevo se añade al final en vez de sobrescribir lo anterior.

### Redirigir la salida de error: `2>` y `2>>`

```bash
ls -l 2> errores.txt
ls -l 2>> errores.txt
```

| Operador | Función |
|---|---|
| `>` | Redirige `stdout` sobrescribiendo. |
| `>>` | Redirige `stdout` añadiendo al final. |
| `2>` | Redirige `stderr` sobrescribiendo. |
| `2>>` | Redirige `stderr` añadiendo al final. |

### Redirigir ambas salidas

A archivos distintos:

```bash
ls -l > lista_archivos.txt 2> errores.txt
```

Al mismo archivo:

```bash
ls -l > lista_archivos.txt 2>&1
```

### Redirigir la entrada: `<`

```bash
sort < lista_archivos.txt
```

El contenido del archivo pasa a la entrada estándar de `sort`.

También podemos redirigir entrada y salida a la vez:

```bash
sort < lista_archivos.txt > lista_ordenada.txt
```

El material destaca que una redirección **no es un argumento del comando**: es la shell quien la prepara antes de ejecutar el proceso.

---

## 3.3. Tuberías

Una **tubería** (`|`) conecta la salida estándar de un comando con la entrada estándar del siguiente.

```bash
comando1 | comando2
```

Ejemplo:

```bash
ls -l | less
```

Aquí la salida de `ls` alimenta a `less`.

### Ejemplos del PDF

```bash
ls -lt | head
```

→ muestra las primeras 10 entradas del listado ordenado por tiempo.

```bash
du | sort -nr
```

→ obtiene tamaños con `du` y los ordena de mayor a menor mediante `sort`.

```bash
find . -type f -print | wc -l
```

→ cuenta los archivos encontrados, aprovechando que `wc -l` cuenta líneas.

> 🔗 **Modelo mental:** cada comando produce una salida que puede convertirse en la entrada del siguiente. Así se construyen operaciones complejas a partir de piezas pequeñas.

---

## 3.4. Filtros

Los **filtros** son comandos que leen datos desde la entrada estándar, los procesan y escriben el resultado en la salida estándar.

| Filtro | Función según el material |
|---|---|
| `sort` | Ordena la entrada. |
| `uniq` | Elimina líneas duplicadas de una entrada ordenada. |
| `cut` | Extrae columnas. |
| `grep` | Filtra líneas según un patrón. |
| `fmt` | Formatea texto. |
| `head` | Muestra las primeras líneas; por defecto, 10. |
| `tail` | Muestra las últimas líneas; por defecto, 10. |
| `tr` | Sustituye caracteres. |
| `wc` | Cuenta líneas, palabras y caracteres. |
| `sed` | Editor de flujo para transformaciones más complejas que `tr`. |
| `awk` | Lenguaje/intérprete para procesar flujos de texto de forma más compleja. |

### Ejemplo progresivo con `/etc/passwd`

El material propone extraer y ordenar los nombres de usuario de `/etc/passwd`.

Primero, `cut`:

```bash
cat passwd | cut -d: -f1
```

- `-d:` → `:` es el separador;
- `-f1` → primera columna.

Si hipotéticamente `cut` no pudiera cambiar el separador, el material muestra una solución con `tr`:

```bash
cat passwd | tr ':' ' ' | cut -f1
```

Después se añade `sort`:

```bash
cat passwd | cut -d: -f1 | sort
```

Y para orden descendente:

```bash
cat passwd | cut -d: -f1 | sort -r
```

---

## 3.5. `grep` y expresiones regulares

`grep` recibe líneas, las compara con un patrón y muestra las que encajan.

Ejemplo:

```bash
cat passwd | cut -d: -f1 | grep systemd
```

Con `-v` se invierte la selección:

```bash
grep -v patron archivo
```

### Patrones básicos de expresiones regulares

| Patrón | Significado | Ejemplo |
|---|---|---|
| `^` | Inicio de línea | `^root` |
| `$` | Final de línea | `bash$` |
| `.` | Cualquier carácter | `r.ot` |
| `*` | Cero o más repeticiones del elemento anterior | `ro*t` |
| `[]` | Un carácter de los indicados | `[abc]` |
| `[^]` | Un carácter distinto de los indicados | `[^abc]` |
| `+` | Una o más repeticiones | `ro+t` |
| `?` | Cero o una repetición | `colou?r` |
| `{n}` | Exactamente `n` repeticiones | `o{3}` |
| `{n,m}` | Entre `n` y `m` repeticiones | `o{2,4}` |
| `|` | Alternativa lógica | `root|admin` |
| `( )` | Agrupación | `(root|admin)user` |
| `[0-9]` | Un dígito | `user[0-9]` |
| `[a-z]` | Una minúscula | `[a-z]+` |
| `[A-Z]` | Una mayúscula | `[A-Z]+` |
| `\` | Escapa el carácter siguiente | `\$` |

Ejemplo para filtrar usuarios que comiencen por `systemd`:

```bash
cat passwd | cut -d: -f1 | grep '^systemd'
```

### ¿Por qué poner el patrón entre comillas?

Algunos caracteres de expresiones regulares también tienen significado para Bash. Por eso el material recomienda proteger patrones complejos con comillas simples:

```bash
grep 'ro+t' archivo
grep 'user[0-9]\{2\}' archivo
```

---

## 3.6. `sed`

`sed` es un **editor de flujo**. A diferencia de un editor interactivo, recibe el texto, aplica las transformaciones indicadas y produce el resultado por la salida estándar.

Ejemplo del PDF:

```bash
cat passwd | cut -d: -f1 | sort -r | sed 's/^uu/123/'
```

La operación:

```text
s/<expresión regular a buscar>/<cadena por la que sustituir>/
```

significa sustituir lo que coincida con la expresión regular por la nueva cadena.

En el ejemplo, se sustituyen los `uu` iniciales de cada línea por `123`.

---

## 3.7. `awk`

`awk` es un intérprete de un lenguaje diseñado para procesar documentos de texto línea a línea, seleccionar líneas mediante patrones, separar columnas y realizar operaciones sobre los datos.

### Como sustituto de `cut`

```bash
awk -F: '{print $1}' passwd
```

- `-F:` → separador de campos `:`;
- `$1` → primera columna;
- `$2`, `$3`, … → columnas posteriores;
- `$0` → línea completa.

### Filtrar por una condición

Ejemplo: usuarios cuyo identificador (`$3`) es mayor que 100:

```bash
awk -F: '$3 > 100 {print $1}' passwd
```

### Usar `NR`

`NR` contiene el número de línea que se está procesando.

```bash
awk -F: 'NR > 2 {print $1}' passwd
```

→ ignora las dos primeras líneas.

### Expresiones regulares en `awk`

Coincidencia:

```bash
awk -F: '$1 ~ /^sys/ {print $1}' passwd
```

No coincidencia:

```bash
awk -F: '$7 !~ /nologin/ {print $1, $7}' passwd
```

---

### Programas `awk` de varias líneas

La estructura general mostrada en el material es:

```awk
awk [opciones] '
condición1 { acción1 }
condición2 { acción2 }
...
' archivo
```

### `BEGIN` y `END`

| Bloque | Cuándo se ejecuta |
|---|---|
| `BEGIN` | Una sola vez, antes de procesar las líneas. |
| `END` | Una sola vez, después de procesarlas todas. |

`BEGIN` es útil para encabezados e inicialización:

```bash
awk -F: 'BEGIN {print "Lista de usuarios del sistema:"} {print $1}' passwd
```

También puede inicializar contadores:

```bash
awk -F: '
BEGIN {contador=0}
$3 > 100 {contador++; print $1}
' passwd
```

`END` resulta útil para totales y resúmenes:

```bash
awk -F: '
BEGIN {contador=0}
$3 > 100 {contador++; print $1}
END {printf "Usuarios totales (UID > 100): %d\n", contador}
' passwd
```

El material muestra además un ejemplo que distingue entre usuarios del sistema y usuarios normales según su identificador.

---

## 3.8. `printf`

`printf` permite generar salida formateada. Aparece en el material tanto dentro de `awk` como como comando de Bash.

Ejemplo:

```bash
printf "Apellido: %s\nNombre: %s\n", "Pedro", "Afonso"
```

Esquema general del formato:

```text
%[flag][ancho][.precisión]especificador
```

### Especificadores destacados

| Especificador | Uso |
|---|---|
| `%d`, `%i` | Entero |
| `%f` | Número en coma flotante |
| `%o` | Entero en octal |
| `%s` | Cadena |
| `%u` | Entero sin signo |
| `%x`, `%X` | Entero en hexadecimal |
| `%%` | Imprimir `%` |

### Modificadores destacados

| Modificador | Efecto |
|---|---|
| `+` | Muestra siempre el signo. |
| `-` | Alineación a la izquierda. |
| `0` | Rellena con ceros. |
| `#` | Prefijo alternativo para ciertas bases. |

Ejemplos:

```bash
printf "Número: %+d\n", 42
printf "|%-10s|\n", "hola"
printf "Número: %05d\n", 42
printf "|%10.3f|\n", 3.14159
```

---

## 3.9. Filtros + redirecciones

Las tuberías pueden combinarse con redirecciones.

Salida de toda la tubería a un archivo:

```bash
cat passwd | cut -d: -f1 | sort -r > usuarios.txt
```

Podemos evitar `cat` y alimentar directamente a `cut` mediante redirección:

```bash
cut -d: -f1 < passwd | sort -r > usuarios.txt
```

Y también separar la salida de errores:

```bash
cut -d: -f1 < passwd 2>> errores.log | sort -r > usuarios.txt 2>> errores.log
```

### Los filtros también pueden recibir un archivo como argumento

No es obligatorio usar siempre una tubería:

```bash
cut -d: -f1 passwd
```

El filtro abre el archivo por sí mismo.

También:

```bash
cut -d: -f1 passwd | sort -r
sort -r passwd
```

> 💡 Una tubería es una herramienta de composición, no una obligación. El mismo filtro puede utilizar su entrada estándar o un archivo indicado como argumento, según el comando y el caso.

---

## 3.10. Control de trabajos

Linux puede ejecutar múltiples procesos al mismo tiempo. Bash proporciona varios comandos para gestionarlos:

| Comando | Función |
|---|---|
| `ps` | Lista procesos. |
| `kill` | Envía una señal a uno o más procesos. |
| `jobs` | Lista los trabajos lanzados desde la shell actual. |
| `bg` | Envía un trabajo al segundo plano. |
| `fg` | Lleva un trabajo al primer plano. |

---

## 3.11. Procesos, sesiones y grupos de procesos

El material distingue entre:

- **sesiones**;
- **grupos de procesos**;
- procesos de **primer plano**;
- procesos de **segundo plano**.

Cuando el usuario inicia una sesión, se crea una sesión y la shell pasa a ser su líder. Los procesos descendientes pertenecen a esa sesión.

Cada sesión puede tener una **terminal de control**.

En una shell con control de trabajos, como Bash, cada comando se asigna a un grupo de procesos.

Ejemplo del PDF:

```bash
ls -a | sort -u | wc
```

Los procesos del mismo comando pertenecen al mismo grupo de procesos.

### Primer plano y segundo plano

- En una sesión solo puede existir **un grupo de procesos de primer plano**.
- Ese grupo está asociado a la terminal de control y recibe señales como `CTRL+C` y `CTRL+Z`.
- Los grupos de procesos en segundo plano no reciben esas señales de teclado y no pueden leer normalmente de la entrada estándar de la terminal; si intentan hacerlo, pueden ser detenidos.

---

## 3.12. Segundo plano y primer plano

### Lanzar directamente en segundo plano

Se añade `&` al final:

```bash
xload &
```

La shell muestra inmediatamente un nuevo prompt porque no espera a que termine el programa.

Otra forma es suspender un trabajo en primer plano con `CTRL+Z` y después enviarlo al segundo plano mediante `bg`:

```text
CTRL+Z
bg
```

El material muestra que los comandos compuestos por varios programas se gestionan como un grupo y pasan juntos a primer o segundo plano.

---

## 3.13. `jobs`, `ps`, `fg`, `bg` y `kill`

### `jobs`

Muestra los trabajos de la shell actual:

```bash
jobs
```

Ejemplo:

```text
[1]+  Ejecutando  xload &
```

Los números `[1]`, `[2]`, … son **números de trabajo** de esa shell.

### `ps`

Muestra procesos.

```bash
ps
```

Por defecto, el material indica que muestra los procesos del usuario actual asociados al terminal desde el que se ejecuta.

Opciones destacadas:

| Comando | Función |
|---|---|
| `ps a` | Amplía la selección más allá de los procesos del usuario actual. |
| `ps x` | Incluye procesos que no se lanzaron desde el terminal actual. |
| `ps ax` | Procesos de todos los usuarios y terminales. |
| `ps -A` | Todos los procesos del sistema. |
| `ps -j` | Información sobre sesión y grupo de procesos. |
| `ps -p 1287` | Solo el PID indicado. |
| `ps -u yo` | Procesos del usuario `yo`. |
| `ps u` | Formato más orientado al usuario. |
| `ps auxf` | Incluye representación jerárquica de procesos. |
| `ps -ouser,pid,ppid,cmd` | Selecciona los campos mostrados. |
| `ps -A --no-headers` | Todos los procesos sin cabecera. |

### `fg`

Trae un trabajo al primer plano:

```bash
fg 2
```

Si no se proporciona número, el material indica que `fg` y `bg` actúan sobre el último trabajo detenido o enviado al segundo plano.

### `bg`

Envía un trabajo detenido al segundo plano:

```bash
bg 2
```

### `kill`

El material insiste en que `kill` **envía señales**; no significa simplemente “borrar un proceso” de forma automática.

Con un número de trabajo:

```bash
kill %1
```

Con un PID:

```bash
kill 1293
```

---

## 3.14. Señales de procesos

El listado de señales puede consultarse con:

```bash
kill -l
```

Señales destacadas en el material:

| Nº | Señal | Función resumida |
|---:|---|---|
| `1` | `SIGHUP` | Se asocia, entre otras situaciones, al cierre de la terminal o pérdida de conexión. |
| `2` | `SIGINT` | Interrupción; es la señal asociada a `CTRL+C` en el primer plano. |
| `15` | `SIGTERM` | Solicita la terminación del proceso y es la señal usada por defecto por `kill`. |
| `9` | `SIGKILL` | Provoca la terminación forzada desde el núcleo; el proceso no puede interceptarla. |

### Procedimiento mostrado para un proceso problemático

1. localizar el proceso con `ps`;
2. enviar `SIGTERM`;
3. si no termina, usar `SIGKILL`.

Ejemplo:

```bash
ps x | grep programa_colgado
kill 2931
kill -SIGKILL 2931
```

También puede utilizarse el número de señal:

```bash
kill -9 2931
```

---

# 📝 Notas adicionales del borrador original

Esta sección conserva las ideas que ya estaban en tu `Apuntes.md` y que **no aparecen desarrolladas de forma explícita en los tres PDFs**. Se han reorganizado y limpiado para que encajen con el resto de los apuntes, pero no se han ampliado con teoría ajena a los documentos de estudio.

## Variables temporales en Bash

Una variable puede asignarse y después expandirse mediante `$`:

```bash
COLOR=verde
echo $COLOR
```

Resultado esperado en el ejemplo del borrador:

```text
verde
```

## Modo interactivo y no interactivo

- **Interactivo:** Bash recibe comandos directamente desde la terminal.
- **No interactivo:** Bash ejecuta un script, por ejemplo:

```bash
bash ./archivo
```

## Ejecución síncrona y asíncrona

- **Síncrona:** la shell espera a que termine el programa antes de continuar.
- **Asíncrona:** se añade `&` para enviar el trabajo al segundo plano.

Ejemplo:

```bash
./archivo &
```

> Esta idea encaja con la explicación de segundo plano de la **Unidad 3**.

## Separar varios comandos con `;`

```bash
echo hola; echo adios; ls; cd
```

La **Unidad 1** también muestra la ejecución secuencial de varios comandos separados por `;`.

## Estado de salida y operadores condicionales

Apunte original:

```bash
./programa argumento && echo "bien"
./programa argumento || echo "mal"
./programa argumento && echo "bien" || echo "mal"
```

Estos operadores formaban parte de tus notas originales, pero no se desarrollan en los tres PDFs proporcionados.

## Tuberías

Ejemplo de tu borrador:

```bash
cat codigo.cc | grep iostream
```

La idea coincide con la explicación de la **Unidad 3**: la salida del primer comando alimenta la entrada del segundo.

## Comandos considerados básicos en el borrador

| Comando | Idea principal |
|---|---|
| `cat` | Concatena archivos y muestra su contenido. |
| `ls` | Muestra información sobre archivos y directorios. |
| `man` | Consulta manuales. |

## Permisos resumidos del borrador

La interpretación queda condensada así:

```text
-rwxr-xr-x
│ └───┴───┴── permisos: propietario / grupo / otros
└────────── tipo de archivo
```

Y la equivalencia octal utilizada en el borrador:

```text
rw- = 110 = 6
r-- = 100 = 4
r-x = 101 = 5
rwx = 111 = 7
```

Ejemplo:

```bash
chmod 600 archivo
```

---

# ⚡ Chuleta final de comandos

## Unidad 1

| Comando | Para recordar |
|---|---|
| `echo $PATH` | Ver `PATH`. |
| `which comando` | Localizar el ejecutable usando `PATH`. |
| `type comando` | Saber qué tipo de comando es. |
| `type -a comando` | Ver todas sus definiciones. |
| `type -P comando` | Obtener la ruta del ejecutable buscándolo en `PATH`. |
| `history` | Ver historial. |
| `!!` | Repetir el último comando. |
| `man comando` | Consultar el manual. |
| `help comando` | Ayuda de un *built-in* de Bash. |
| `apropos palabra` | Buscar páginas por descripción. |
| `comando --help` | Obtener ayuda rápida. |

## Unidad 2

| Comando | Para recordar |
|---|---|
| `pwd` | ¿Dónde estoy? |
| `cd ruta` | Cambiar de directorio. |
| `cd ..` | Subir al padre. |
| `cd` / `cd ~` | Ir al directorio personal. |
| `cd -` | Volver al directorio anterior. |
| `ls` | Listar. |
| `ls -la` | Listar en largo e incluir ocultos. |
| `find ...` | Buscar recursivamente. |
| `less archivo` | Leer un archivo de texto cómodamente. |
| `file archivo` | Identificar el tipo de archivo. |
| `cp origen destino` | Copiar. |
| `ln -s destino enlace` | Crear enlace simbólico. |
| `mv origen destino` | Mover o renombrar. |
| `rm archivo` | Eliminar. |
| `mkdir directorio` | Crear directorio. |
| `mkdir -p ruta` | Crear también los padres necesarios. |
| `chmod 600 archivo` | Cambiar permisos en octal. |
| `su` | Obtener una shell de superusuario. |
| `sudo comando` | Ejecutar un comando con privilegios de superusuario. |
| `chown usuario archivo` | Cambiar propietario. |
| `chgrp grupo archivo` | Cambiar grupo propietario. |

## Unidad 3

| Operador / comando | Para recordar |
|---|---|
| `>` | `stdout` → archivo, sobrescribe. |
| `>>` | `stdout` → archivo, añade al final. |
| `2>` | `stderr` → archivo, sobrescribe. |
| `2>>` | `stderr` → archivo, añade al final. |
| `<` | Archivo → `stdin`. |
| `2>&1` | Une `stderr` con `stdout` en la redirección indicada. |
| `\|` | `stdout` → `stdin` del siguiente comando. |
| `sort` | Ordenar. |
| `uniq` | Quitar duplicados de una entrada ordenada. |
| `cut` | Extraer columnas. |
| `grep` | Filtrar por patrón. |
| `sed` | Transformar texto mediante reglas. |
| `awk` | Procesar texto por campos y patrones. |
| `head` | Primeras líneas. |
| `tail` | Últimas líneas. |
| `tr` | Sustituir caracteres. |
| `wc` | Contar líneas, palabras y caracteres. |
| `ps` | Ver procesos. |
| `jobs` | Ver trabajos de la shell. |
| `bg` | Pasar un trabajo a segundo plano. |
| `fg` | Traer un trabajo al primer plano. |
| `kill PID` | Enviar la señal por defecto al proceso. |
| `kill -9 PID` | Enviar `SIGKILL`. |
| `CTRL+C` | Interrumpir el trabajo en primer plano. |
| `CTRL+Z` | Suspender el trabajo en primer plano. |
| `&` | Lanzar el trabajo en segundo plano. |

---

## 🧠 Resumen mental de las tres unidades

```text
SHELL
  │
  ├── interpreta comandos
  ├── busca ejecutables mediante PATH
  ├── distingue built-ins, funciones, alias y programas
  ├── permite opciones, argumentos e historial
  └── ofrece ayuda con --help, man, help y apropos

SISTEMA DE ARCHIVOS
  │
  ├── árbol desde /
  ├── pwd / cd / ls
  ├── rutas absolutas y relativas
  ├── find / less / file
  ├── cp / ln / mv / rm / mkdir
  ├── comodines
  └── permisos + chmod + su/sudo + chown/chgrp

ENTRADA / SALIDA
  │
  ├── stdin  (0)
  ├── stdout (1)
  ├── stderr (2)
  ├── > / >> / 2> / 2>> / < / 2>&1
  └── |  → construir tuberías

FILTROS
  │
  ├── sort / uniq / cut / grep
  ├── head / tail / tr / wc
  ├── sed
  └── awk + BEGIN / END / printf

PROCESOS
  │
  ├── ps / jobs
  ├── foreground / background
  ├── bg / fg / &
  └── kill + señales
```

---

> **Licencia de los materiales fuente:** los tres PDF indican que la obra de Jesús Torres está bajo una licencia **Creative Commons Atribución 4.0 Internacional (CC BY 4.0)**.
