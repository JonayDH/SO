# Preguntas de Sistemas Operativos — PDF del profesor

Recopilación de las preguntas de **Preguntas_ssoo.pdf**, organizada por test. ✅ marca la respuesta que aparece en negrita en el PDF. Se mantienen las preguntas abiertas y los casos en que el original no muestra opciones o respuesta.

## 1. Primer test

### a. [5]
Los sistemas multiprogramados mantienen varios trabajos en la memoria principal al mismo tiempo. En esos sistemas, ¿dónde estaba el principal cuello de botella que motivó el desarrollo de los sistemas de tiempo compartido?

- i. En la CPU, que sigue parada durante las operaciones de E/S.
- ii. En los dispositivos de E/S, mucho más lentos que la CPU.
- iii. En el operador, que hace de intermediario con el programador.
- iv. En la memoria principal, que no da para tantos trabajos.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — En el operador, que hace de intermediario con el programador.</details>

### b. [6]
En un sistema multiprogramado clásico (anterior al tiempo compartido), ¿en qué momento deja un trabajo de ocupar la CPU?

- i. Cuando se agota la ventana de tiempo que tiene asignada.
- ii. Cuando otro trabajo termina su E/S y vuelve a estar listo.
- iii. Cuando lo decide el operador desde la consola del sistema.
- iv. Cuando termina o cuando solicita una operación de E/S.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - Cuando termina o cuando solicita una operación de E/S.</details>

### c. [7] Completar conceptos
A la cantidad de programas cargados en la memoria principal en un instante dado se la llama **grado de multiprogramación**. En los sistemas de tiempo compartido, el tiempo de CPU que se asigna a cada usuario antes de conmutar se denomina **ventana de tiempo o cuanto de CPU**. Elegir cuál de los trabajos que ya están en memoria se ejecuta a continuación en la CPU es tarea de la **planificación de la CPU**, mientras que decidir qué trabajo se carga desde el disco para mantener la memoria llena es tarea de la **planificación de trabajos**. Los sistemas de mano priorizan la **facilidad de uso** y la **duración de la batería**.

No hay opciones en el PDF; las respuestas se muestran integradas en el enunciado.

### d. [8]
Un clúster de 50 ordenadores conectados por una red local, con un balanceador que reparte el trabajo, ¿es un sistema multiprocesador?

- i. Sí: hay muchos procesadores cooperando en un mismo servicio.
- ii. Sí, asimétrico: el balanceador actúa como procesador principal.
- iii. No: cada ordenador tiene su memoria y sus periféricos propios.
- iv. No: solo lo sería si todos los nodos fueran idénticos.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - No: cada ordenador tiene su memoria y sus periféricos propios.</details>

### e. [9]
Un ordenador de escritorio actual tiene una CPU de 8 núcleos y una GPU dedicada. ¿Qué tipo de multiprocesamiento emplea?

- i. Solo simétrico (SMP): todos los núcleos son iguales.
- ii. Ambos: SMP entre los núcleos y AMP con la GPU.
- iii. Solo asimétrico (AMP): la CPU reparte trabajo a la GPU.
- iv. Ninguno: haría falta más de una CPU física.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - Ambos: SMP entre los núcleos y AMP con la GPU.</details>

### f. [11]
Mismo clúster, con un dato más: se dedicará al sistema de automatrícula, que recibe decenas de miles de peticiones concentradas en unos pocos días de septiembre y no puede quedarse fuera de servicio. ¿Qué arquitectura recomendarías ahora?

- i. Muchos nodos de hardware convencional que se monitorizan entre sí.
- ii. Pocos nodos muy potentes con una red de muy baja latencia.
- iii. Un único servidor muy potente, sin sincronización entre nodos.
- iv. Nodos repartidos por Internet sin ningún nodo central.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Muchos nodos de hardware convencional que se monitorizan entre sí.</details>

### g. [12]
Desde tu portátil montas una carpeta compartida del servidor del departamento y trabajas con esos archivos como si fueran locales. Sabes que están en el servidor y que sin red no puedes abrirlos. ¿Qué tipo de sistema operativo estás usando?

- i. Un sistema operativo distribuido, porque el acceso es transparente.
- ii. Un sistema operativo de red, porque tu ordenador es autónomo.
- iii. Un sistema operativo distribuido, porque el servidor controla tu portátil.
- iv. Ninguno de los dos: montar una carpeta es cosa de una aplicación.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - Un sistema operativo de red, porque tu ordenador es autónomo.</details>

### h. [13]
¿Qué requisitos de tiempo real puede satisfacer el sistema operativo de propósito general de tu ordenador de escritorio?

- i. Tiempo real estricto (hard real-time).
- ii. Tiempo real flexible (soft real-time).
- iii. Ambos tipos de tiempo real.
- iv. Ninguno de los dos tipos.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - Tiempo real flexible (soft real-time).</details>

### i. [14]
La unidad de control de un ABS debe ordenar que se alivie la presión del freno en menos de 20 ms desde que detecta que la rueda se bloquea. El sistema A responde en 5 ms de media, pero de vez en cuando tarda 60. El sistema B tarda siempre 15 ms, garantizados. ¿Cuál sirve?

- i. El A, porque es más rápido de media.
- ii. Cualquiera, si se le da máxima prioridad.
- iii. Ninguno: eso no lo decide el sistema operativo.
- iv. El B, porque cumple el plazo siempre.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - El B, porque cumple el plazo siempre.</details>

## 2. Segundo test

### a. [2]
Cambias el SSD por uno de otra marca con un funcionamiento interno distinto, y tus programas siguen funcionando sin recompilar. ¿Qué pieza del sistema de E/S es la única que necesita conocer las particularidades del disco nuevo?

- i. La interfaz genérica de acceso a los dispositivos.
- ii. El componente de gestión de memoria para la E/S.
- iii. El controlador de dispositivo (driver).
- iv. La biblioteca del sistema.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - El controlador de dispositivo (driver).</details>

### b. [3] Relacionar
Relaciona cada situación con la técnica del sistema de E/S que la explica.

- i. Vídeo en streaming: los datos de la red se acumulan en memoria y se entregan al reproductor en bloques mientras siguen llegando. → ✅ Buffering.
- ii. Guardas un archivo en un USB y, al releerlo justo después, no hace falta acceder al USB. → ✅ Caching.
- iii. Tres compañeros imprimen a la vez en la misma impresora; sus programas terminan el envío al instante y los trabajos salen de uno en uno. → ✅ Spooling.

### c. [4]
Varios procesos piden a la vez leer bloques en zonas distintas de un disco duro. ¿Qué componente decide en qué orden se atienden para que el acceso sea eficiente?

- ✅ Gestión del almacenamiento secundario.

### d. [5]
Dos procesos del mismo ordenador necesitan intercambiarse datos. ¿Qué componente es responsable de proporcionar los mecanismos para hacerlo?

- i. Gestión de procesos.
- ii. Gestión de red.
- iii. Gestión de la memoria principal.
- iv. Sistema de E/S.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Gestión de procesos.</details>

### e. [6]
Un programa en C++ escribe en un archivo con std::ofstream. Ordena las piezas por las que pasa la petición, desde el programa hasta el núcleo.

- i. ✅ Programa → biblioteca estándar del lenguaje → llamada al sistema → biblioteca del sistema → núcleo.

### f. [7]
Un programa en C para Linux llama a write(). ¿Qué es esa invocación, vista desde el código del programa?

- i. Una llamada a función normal; la excepción la lanza el código de write().
- ii. Una excepción lanzada directamente desde el código del programa.
- iii. Una llamada a función normal; write() hace el trabajo sin entrar en el núcleo.
- iv. Un salto directo a la dirección de write() dentro del núcleo.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Una llamada a función normal; la excepción la lanza el código de write().</details>

### g. [8]
Un programa escribe 1 MB con un millón de write(fd, &c, 1), y otro lo hace con una sola write() de 1 MB. El primero es muchísimo más lento. ¿Cuál es el motivo principal?

- i. Cada write() obliga al disco a hacer una escritura física.
- ii. Cada write() vuelve a buscar el archivo por su nombre.
- iii. Cada write() entra y sale del núcleo, y ese paso es costoso.
- iv. Cada write() de un byte ocupa un bloque entero del disco.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - Cada write() entra y sale del núcleo, y ese paso es costoso.</details>

### h. [9]
Frente a pasar los argumentos en registros de la CPU, ¿qué tienen en común los métodos de tabla en memoria y de pila del proceso?

- i. Son más eficientes que usar registros.
- ii. No necesitan usar ningún registro de la CPU.
- iii. Los argumentos quedan en la memoria del núcleo, no en la del proceso.
- iv. No limitan el número de argumentos.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - No limitan el número de argumentos.</details>

### i. [10]
Supón que la función write() de la biblioteca del sistema ya comprueba sus argumentos antes de hacer la llamada al sistema. ¿Debe el núcleo volver a comprobarlos al atenderla?

- i. No: repetiría una comprobación que ya está hecha.
- ii. No: la excepción solo se lanza si los argumentos son válidos.
- iii. Sí: el proceso podría invocar la llamada sin usar la biblioteca.
- iv. Solo si el proceso pertenece a un usuario sin privilegios.    
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - Sí: el proceso podría invocar la llamada sin usar la biblioteca.</details>

### j. [11]
En un programa en C, ¿qué código se ejecuta antes de que empiece main() y, al acabar, recoge el valor que devuelve para terminar el proceso con él?

- i. La shell desde la que lanzas el programa.
- ii. La biblioteca de tiempo de ejecución.
- iii. El núcleo, que salta directamente a main().
- iv. El compilador, que añade ese código al principio.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - La biblioteca de tiempo de ejecución.</details>

### k. [12]
Tu programa en C guarda sus resultados en un archivo y debe compilarse y funcionar en Linux y en Windows. ¿Con qué función creas el archivo?

- i. open(): sirve para Linux, pero puede dar permisos.
- ii. fopen(): sirve para ambos, pero no puede conceder permisos.
- iii. CreateFile(): solo sirve para Windows.
- iv. Invocar la llamada al sistema directamente.   
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - fopen(): sirve para ambos, pero no puede conceder permisos.</details>

### l. [13]
Ahora el programa solo se usará en Linux, pero el archivo debe crearse con permisos que solo permitan leerlo a su propietario. ¿Con qué función lo creas?

- i. open().
- ii. fopen().
- iii. CreateFile().
- iv. Invocar la llamada al sistema directamente.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - open()</details>

## 3. Tercer test

### a. [2]
Un proceso llama a read() para leer de un archivo. ¿Qué hace que la CPU pase a ejecutar código del núcleo en ese momento?

- i. El controlador de disco genera una interrupción.
- ii. La biblioteca salta directamente a la función del núcleo.
- iii. El núcleo, que vigila los procesos, detecta la petición.
- iv. La biblioteca ejecuta una instrucción que provoca una excepción.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - La biblioteca ejecuta una instrucción que provoca una excepción.</details>

### b. [3]
Un proceso provoca a propósito una excepción (por ejemplo, haciendo una llamada al sistema) para que, ya en modo privilegiado, se ejecute su propio código. ¿Qué ocurre?

- i. La CPU pasa a modo privilegiado y continúa con la siguiente instrucción del proceso.
- ii. La CPU pasa a modo privilegiado y salta a la rutina que configuró el núcleo.
- iii. La CPU no cambia de modo: las llamadas al sistema se ejecutan en modo usuario.
- iv. La CPU pasa a modo privilegiado y salta a la dirección que indique el proceso.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - La CPU pasa a modo privilegiado y salta a la rutina que configuró el núcleo.</details>

### c. [4]
Un proceso en modo usuario ejecuta cada una de estas operaciones. ¿Cuál provoca una excepción?

- i. Escribir en una variable global del propio proceso.
- ii. Saltar a una función de una biblioteca que ha cargado.
- iii. Leer de la región del núcleo de su espacio de direcciones.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - Leer de la región del núcleo de su espacio de direcciones.</details>

### d. [5]
Dos procesos en ejecución guardan cada uno un dato propio en su dirección virtual 0x1000. ¿Qué ocurre?

- i. Ambos escriben en la misma posición de la RAM y se pisan.
- ii. La MMU traduce cada una a una dirección física distinta.
- iii. El segundo recibe una excepción por usar una dirección ocupada.
- iv. El núcleo cambia la dirección de uno de ellos al cargarlo.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - La MMU traduce cada una a una dirección física distinta.</details>

### e. [6]
El núcleo de un sistema invitado, dentro de una máquina virtual, ejecuta una instrucción de E/S para leer un bloque del disco. ¿Qué ocurre?

- i. Accede directamente a la controladora real, porque se ejecuta como núcleo.
- ii. Se produce una excepción y el anfitrión termina la máquina virtual.
- iii. El núcleo invitado la traduce en una llamada al sistema del anfitrión.
- iv. Se produce una excepción; el hipervisor simula la E/S y el invitado sigue.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - Se produce una excepción; el hipervisor simula la E/S y el invitado sigue.</details>

### f. [7]
Si comparamos un PC con BIOS y disco MBR con otro con UEFI y disco GPT, ¿qué necesita saber hacer la UEFI que la BIOS no necesita?

- i. Interpretar el sistema de archivos de una partición.
- ii. Hacer el diagnóstico del hardware (POST).
- iii. Ejecutarse desde una memoria no volátil.
- iv. Cargar el núcleo sin pasar por un gestor de arranque.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Interpretar el sistema de archivos de una partición.</details>

### g. [8]
En un PC, ¿quién lee el núcleo del sistema operativo del disco y lo carga en memoria?

- i. El gestor de arranque.
- ii. El bootstrap del firmware (BIOS/UEFI).
- iii. El código del primer bloque del disco (MBR).
- iv. El proceso init.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - El gestor de arranque.</details>

### h. [9]
El núcleo ha terminado de configurarse y acaba de crear el proceso init. ¿Qué hace que init empiece a ejecutarse?

- i. El núcleo salta directamente a la primera instrucción de init.
- ii. El gestor de arranque le cede el control al terminar.
- iii. El planificador lo elige porque es el único proceso que hay.
- iv. Una interrupción del temporizador lo pone en marcha.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - El planificador lo elige porque es el único proceso que hay.</details>

### i. [10]
Linux tiene estructura modular y puede cargar módulos en tiempo de ejecución. Según cuánta funcionalidad se ejecuta en el núcleo, ¿qué tipo de sistema es?

- i. Monolítico.
- ii. Microkernel.
- iii. Híbrido.
- iv. Ninguno: «modular» es una categoría distinta.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Monolítico</details>

### j. [11]
En un diseño en capas, el planificador de la CPU necesita guardar datos en disco, y el gestor de almacenamiento necesita pedir al planificador que ceda la CPU. ¿Cómo se resuelve?

- i. Permitiendo que, en este caso, una capa llame a la superior.
- ii. Separándolos en dos capas que se comunican por mensajes.
- iii. Moviendo uno de ellos a un proceso en modo usuario.
- iv. Colocando ambos componentes en la misma capa.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - Colocando ambos componentes en la misma capa.</details>

### k. [12]
Un fabricante diseña el sistema operativo de un termostato: microcontrolador con muy poca memoria y sin modo dual de operación. ¿Qué estructura encaja mejor?

- i. Microkernel.
- ii. En capas.
- iii. Modular.
- iv. Sencilla.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - Sencilla.</details>

### l. [13]
El mismo fabricante diseña ahora el sistema operativo de una bomba de insulina: CPU con modo dual, y un fallo en un controlador no puede tumbar el sistema. ¿Qué estructura encaja mejor?

- i. Microkernel.
- ii. En capas.
- iii. Modular.
- iv. Sencilla.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Microkernel.</details>

### m. [14]
Un controlador de red con un bug hace un acceso a memoria inválido. ¿Qué ocurre en Linux (modular) y en MINIX 3 (microkernel)?

- i. En ambos termina solo el controlador, aislado del resto.
- ii. En Linux puede caer el sistema; en MINIX 3 solo falla ese proceso.
- iii. En ambos cae el sistema, porque el controlador accede al hardware.
- iv. En Linux se descarga el módulo; en MINIX 3 cae el núcleo.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - En Linux puede caer el sistema; en MINIX 3 solo falla ese proceso.</details>

## 4. Cuarto test

### a. [1] Etiquetar las partes
Etiqueta las diferentes partes del esquema de memoria.

- ✅ Código: 1.
- ✅ Datos: 2.
- ✅ Montón/heap: 3.
- ✅ Pila: 4.

### b. [2] Cambio de contexto
En un cambio de contexto de P1 a P2, el sistema carga el contador de programa y los registros de P2, pero por un fallo no carga su información de gestión de la memoria. ¿Qué ocurre?

- iii. ✅ Accede por error a la memoria de P1.
- El PDF no muestra las demás opciones.

### c. [3] fork()
Un programa ejecuta: if (fork() > 0) fork(); std::println("hola"). Si ningún fork() falla, ¿cuántas veces se imprime “hola”?

- i. 2.
- ii. 3.
- iii. 4.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - 3.</details>

### d. [4] CreateProcess()
Frente a fork() seguido de exec(), ¿qué ventaja tiene crear el proceso con CreateProcess() de Windows?

- i. No duplica el espacio de direcciones del padre.
- ii. Da más flexibilidad para configurar el hijo.
- iii. El hijo hereda por defecto [opción incompleta en el PDF].
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - No duplica el espacio de direcciones del padre.</details>

### e. [5] Redirección
Una shell ejecuta ls > salida.txt. ¿Qué recibe el programa ls para que su salida acabe en el archivo?

- i. El nombre del archivo en argv.
- ii. El nombre del archivo en una variable de entorno.
- iii. Nada: la shell copia luego lo que ls muestra.
- iv. La salida estándar ya redirigida, por herencia.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - La salida estándar ya redirigida, por herencia.</details>

### f. [6] exec() y archivos abiertos
Para ejecutar ls > salida.txt, el hijo de la shell pone salida.txt como su salida estándar y llama a exec(). Si exec() libera la memoria del proceso para cargar ls, ¿por qué ls sigue escribiendo en salida.txt?

- i. exec() crea un proceso nuevo que hereda los archivos abiertos.
- ii. exec() copia los archivos abiertos en la memoria de ls.
- iii. La shell vuelve a redirigir la salida cuando ls arranca.
- iv. Los archivos abiertos están en el PCB, no en esa memoria.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 - Los archivos abiertos están en el PCB, no en esa memoria.</details>

### g. Adopción de procesos
Un padre crea un hijo, nunca llama a wait() y termina mientras el hijo sigue ejecutándose. Más tarde el hijo termina. ¿Qué ocurre con él?

- i. Queda como zombi, porque su padre nunca llamó a wait().
- ii. Lo adopta init, que recoge su estado de salida.
- iii. Lo adopta init, pero se queda como zombi.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - Lo adopta init, que recoge su estado de salida.</details>

### h. [9] Inanición
¿Con cuál de estos algoritmos puede un proceso quedarse esperando la CPU indefinidamente (muerte por inanición)?

- ✅ SJF.
- El PDF no muestra otras opciones.

### i. [10] Round Robin
Con RR y un cuanto de 50 ms, un editor de texto con ráfagas de CPU de 1 ms comparte la CPU con tres procesos que siempre agotan el cuanto. ¿Qué le ocurre al editor?

- El PDF no muestra opciones ni una respuesta marcada.

## 5. Quinto test

### a. [2] Hilos 1:1
H1 y H2 son hilos del mismo proceso, en un núcleo de hilos uno a uno. En un cambio de contexto de H1 a H2, el sistema carga el contador de programa y los registros de H2, pero por un fallo no carga su información de gestión de la memoria. ¿Qué ocurre cuando H2 continúa?

- i. Usa por error la pila de H1.
- ii. Continúa sin problemas.
- iii. Provoca un fallo de acceso a memoria.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - Continúa sin problemas.</details>

### b. [3] Reparto de CPU
Una sola CPU, planificación RR y un núcleo con hilos uno a uno (1:1). El proceso A tiene 2 hilos del sistema; el proceso B, 4 hilos de una biblioteca muchos a uno (N:1). Los seis calculan sin parar y nunca se bloquean. ¿Qué parte del tiempo de CPU recibe el proceso A?

- i. Dos tercios.
- ii. La mitad.
- iii. Un tercio.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Dos tercios.</details>

### c. [4] Captura de variable
main() declara int i y un std::vector<std::jthread> v, y hace for (i = 0; i < 4; ++i) v.emplace_back(f, &i). Cada hilo imprime el entero al que apunta su argumento. ¿Qué se puede afirmar de lo que imprimen?

- i. Dos hilos pueden imprimir el mismo número.
- ii. Cada hilo imprime un número distinto, de 0 a 3.
- iii. Puede salir basura: i está en la pila de main().
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 - Dos hilos pueden imprimir el mismo número.</details>

### d. [5] Destrucción de jthread
main() ejecuta for (int i = 0; i < 4; ++i) { std::jthread t(f, i); } y cada llamada f(i) tarda un segundo de cálculo. En un sistema con 4 CPU libres, ¿cuánto tarda el bucle?

- i. Casi nada.
- ii. Alrededor de 1 segundo.
- iii. Unos 4 segundos.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - Unos 4 segundos.</details>

### e. [6] detach()
main() crea un hilo con std::jthread, llama a detach() sobre él y retorna de inmediato. Al hilo le quedaban 10 segundos de trabajo. ¿Qué ocurre?

- i. El hilo acaba su trabajo y luego termina el proceso.
- ii. El hilo sigue ejecutándose como huérfano.
- iii. El proceso termina, y el hilo con él.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - El proceso termina, y el hilo con él.</details>

### f. [7] Cancelación con variable compartida
Para cancelar un hilo, main() pone a true la variable global bool stop. El hilo ejecuta while (!stop) ++n. ¿Qué se puede afirmar?

- i. Saldrá del bucle en la siguiente comprobación de stop.
- ii. Saldrá, pero stop puede quedar con un valor corrupto.
- iii. Puede que no salga nunca del bucle.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - Puede que no salga nunca del bucle.</details>

### g. [8] Cancelación POSIX
Un hilo está bloqueado en read() sobre una tubería en la que nadie escribe. ¿Qué petición de cancelación lo hace terminar sin esperar a que lleguen los datos?

- i. request_stop() de std::jthread, si su bucle consulta el token.
- ii. pthread_cancel(), con la cancelación diferida.
- iii. Cualquiera de las dos.
- iv. Ninguna de las dos.   
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - pthread_cancel(), con la cancelación diferida.</details>

### h. [9] Espera activa
Una sola CPU con planificación no expropiativa. El hilo A espera con while (!ready) {} a que el hilo B ponga a true ready, que es un std::atomic<bool>. A obtiene la CPU antes que B. ¿Qué ocurre?

- i. A gasta CPU en el bucle hasta que B pone ready.
- ii. A itera para siempre y B nunca llega a ejecutarse.
- iii. A agota su cuanto y la CPU pasa a B.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 - A itera para siempre y B nunca llega a ejecutarse.</details>

### i. [10] Orden entre pasos
El hilo B no debe hacer su paso 2 hasta que el hilo A haya hecho su paso 1, y cualquiera de los dos puede arrancar antes. ¿Qué solución lo garantiza?

- i. Semáforo a 1; A lo libera tras el paso 1 y B lo adquiere antes del 2.
- ii. Mutex: A lo adquiere al empezar y lo libera tras el paso 1; B lo adquiere antes del paso 2.
- iii. Semáforo a 0; A lo libera tras el paso 1 y B lo adquiere antes del paso 2.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - Semáforo a 0; A lo libera tras el paso 1 y B lo adquiere antes del paso 2.</details>

### j. [11] release() duplicado
Por un error, un hilo llama dos veces a release() al salir de una sección crítica protegida por un std::counting_semaphore inicializado a 1. ¿Qué ocurre a partir de entonces?

- i. Nada: el segundo release() no tiene efecto.
- ii. El hilo se queda bloqueado en el segundo release().
- iii. Pueden entrar dos hilos a la vez en la sección crítica.
    <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 - Pueden entrar dos hilos a la vez en la sección crítica.</details>

### k. [12] Sección crítica
Si la siguiente función pudiera ejecutarse en varios hilos, marca la primera línea de código de la sección crítica.

- ✅ En la línea 10.
