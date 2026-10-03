tokens: son los argumentos de un comando

	- words: son palabras
	- operando: son caracteres especiales que modifican el comportamiento de la shell

Podemos añadir "variables" temporales:

	usamos algo=otro y cuando ponemos $algo se sustiye por otro:

		ejemplo: 

		COLOR=verde
		echo $COLOR -> se imprime "verde"

Bash puede funcionar de dos formas:

	- Modo interactivo: es decir, la manera normal y "grafica"
	- Modo no interactivo: que bash ejecute scripts (archivos .sh) -> bash ./archivo

La ejecución puede ser de dos formas:

	- Síncrona: Hasta que no termine el programa no puedes volver a interactuar con la terminal
	- Asíncrona: Se le añade un & al final del ./archivo para que se ejecute en segundo plano y podamos seguir usando la terminal`

Bash lo que trata de ejecutar son grupos de comandos aunque nosotros pongamos un comando simple, esto implica que en un mismo prompt / linea
de comandos podemos enviar varios comandos a la vez usando ; (echo hola; echo adios; ls; cd...)

Estado de salida (return x):

	./programa argumento && echo "bien" -> si el primer programa tuvo un estado de salida 0 (return 0) entonces se ejecuta el echo
	                                       esto se puede ampliar y poner mas programas a la vez. (Programa salió bien)

	./programa argumento || echo "mal" -> si el primer programa tuvo un estado de salida 1 (return 1) entonces se ejecuta el echo
	                                       esto se puede ampliar y poner mas programas a la vez. (Programa salió mal)

se pueden combinar los dos para tener un mensaje distinto dependiendo de si salio bien o mal:

	./programa argumento && echo "bien" || echo "mal"

Tambien podemos redirigir la salida de un comando a la entrada de otro usando "|":

	comando1 | comando2  -> cat codigo.cc | grep iostream  (cat muestra el codigo por pantalla, pero en vez de mostrarlo se lo envia
																													a grep, que busca palabras, para que busque iostream en el codigo)


Comandos importantes:

	- cat -> concatena archivos y los imprime por pantalla
	- ls -> muestra información sobre los archivos
	- man -> muestra un manual de los comandos


Permisos de archivos:

cuando nosotros usamos el comando ls -l a la izquierda de cada archivo/carpeta pone lo siguiente:

---------- 1 jonay jonay 44 may 6 12:31 archivo

cada uno de esos - tiene un significado:

 - El primero indica si es un archivo o es un directorio (d -> directorio, - -> archivo)
 - Los otros 9 que quedan son los permisos, que agrupan en grupos de tres 

 existen tres permisos: r -> leer, w -> escribir, x -> ejecutar.

 - Las siguientes tres - indican los permisos que tiene el dueño del archivo
 - Las otras los permisos del grupo
 - Las ultimas los permisos del grupo

Supongamos que queremos darnos permisos de leer y escribir (rw-  -> 110 -> 6) y al resto no le queremos dar nada (--- -> 000 -> 0), 
entonces usariamos el comando chmod 600 y los 10 guiones se quedarian asi: -rw-------. De esta forma se pueden cambiar los permisos
usando chmod

Tambien se puede cambiar el dueño del archivo usando chown


/// Video 3

Redirecciones de la salida:

Se puede redireccionar la salida de un comando a un fichero usando ">", esto sobreescribe el fichero
cada vez que ejecutemos el comando, por lo que lo tenía anteriormente es borrado:

ls -l > fichero.txt

Esto se puede "arreglar" poniendo ">>" para que lo que haga sea añadir contenido al fichero
en vez de borrar lo que ya estaba y escribir denuevo:

ls -l >> fichero.txt

Si queremos redireccionar los errores podemos usar "2>" o "2>>" para añadir contenido al fichero

ls -l 2> errores.txt
ls -l 2>> errores.txt

> -> Redirige la salida estandar sobreescribiendo el fichero
>> -> Redirige la salida estandar añadidendo lineas al fichero
2> -> Redigire la salida de errores sobreescribiendo el fichero
2>> -> Redirige la salida de errores añadiendo líneas al fichero

Redirecciones de entrada:

También se puede redireccionar la entrada para poder usar un fichero como
argumento de entrada para un comando usando "<":

sort < fichero.txt (Esto ordena fichero.txt)

Dobles redirecciones:

No solo se puede hacer o direccionar salida o direccionar entrada, se puede hacer ambas
a la vez:

sort < ordenar.txt > ordenado.txt  (Ordena el fichero "ordenar.txt" y lo guarda en "ordenado.txt")


Tuberias:

Las tuberias nos permiten conectar la salida estandar de un comando con la entrada de otro,
para esto se usa el símbolo "|":

Lo que se hace es poner un primer comando que es una fuente de información y luego se
va filtrando la información añadiendo otros comandos con |

Filtros:

sort: ordena los elementos
uniq: elimina caracteres repetidos
cut: permite seleccionar columnas
grep: selecciona las líneas que cumplan alguna expresión regular
fmt: formatea las salidas
head: muestra solo las n primeras lineas
tail: muestras solo las n ultimas lineas
tr: transforma/cambia caracteres por otros
wc: permite contar palabras, líneas, etc

avanzados:

sed: editor de flujo mas potente que tr
awk: interprete de comandos que permite procesar el texto de manera compleja


Control de trabajos:

Son las herramientas que nos da el sistema operativos para gestionar los procesos

Comandos:

ps: ver el listado de procesos
kill: manda una señal que "mata" / termina la ejecución de un proceso
jobs: muestra los procesos que nosotros mismos hemos iniciado
bg: manda un proceso a segundo plano
fg: devuelve el proceso a primer plano (la terminal se queda bloqueada
hasta que termine la ejecución de ese comando)

Se puede lanzar un proceso en segundo plano añadiendo un " &" al final del comando:

Ejemplo: code . &

Atajos de teclado con procesos:

ctrl + c : termina el comando
ctrl + z : para el comando pero no lo cierra


Comando Kill:

usando kill "id" podemos cerrar procesos


La primera shell que te aparece al encender el ordenador es la shell de login y el resto son de no-login