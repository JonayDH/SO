# Autoevaluaciones de los apuntes de Sistemas Operativos

Recopilación literal de las preguntas y opciones de los temas 1 al 14, excluido el tema 3 («Historia»). No incluye las preguntas del PDF adjunto.

**Fuente:** [Apuntes de Sistemas Operativos — Jesús Torres, ULL](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/).
**Licencia de la fuente:** [Creative Commons Atribución 4.0 Internacional](https://creativecommons.org/licenses/by/4.0/deed.es).

---

## Tema 1: Definiciones

### Autoevaluación 1

1. Un sistema operativo microkernel implementa el sistema de archivos fuera del núcleo. Si se define el sistema operativo como «aquel programa que se ejecuta continuamente en el ordenador», ¿qué conclusión se obtiene sobre el sistema de archivos?
   - Que forma parte del sistema operativo, porque es necesario para su funcionamiento.
   - Que forma parte del núcleo, porque un microkernel concentra los servicios básicos.
   - Que queda fuera del sistema operativo, aunque sea un servicio básico.

      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Que queda fuera del sistema operativo, aunque sea un servicio básico.</details>

2. ¿Por qué la perspectiva comercial no da una definición precisa de sistema operativo?
   - Porque lo que se incluye varía enormemente de un sistema a otro.
   - Porque deja fuera los servicios que no se ejecutan en el núcleo.
   - Porque son los tribunales quienes deciden qué incluye cada sistema.

      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Porque lo que se incluye varía enormemente de un sistema a otro.</details>

3. Desde la perspectiva del sistema informático, ¿cuáles son funciones del sistema operativo? Marca todas las correctas.
   - Gestionar los recursos computacionales y asignarlos a los programas.
   - Proporcionar una interfaz gráfica o de línea de comandos.
   - Controlar la ejecución de los programas y el acceso a la E/S.
   - Hacer el trabajo directamente útil para los usuarios del sistema.

      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Gestionar los recursos computacionales y asignarlos a los programas.; opción 3 — Controlar la ejecución de los programas y el acceso a la E/S.</details>

4. En un mainframe, muchos usuarios trabajan desde terminales conectadas a un gran ordenador central. ¿Qué objetivo prioriza el diseño de su sistema operativo?
   - La facilidad de uso, porque cada usuario tiene su propia terminal.
   - El aprovechamiento de los recursos compartidos entre los usuarios.
   - La mínima interacción con los usuarios sentados ante las terminales.

      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El aprovechamiento de los recursos compartidos entre los usuarios.</details>

5. ¿Qué tienen en común los sistemas operativos de escritorio, de mainframe y empotrados?
   - La interfaz de usuario con la que se ejecutan y supervisan los programas.
   - La forma en que reparten exactamente la memoria y el tiempo de CPU.
   - Los objetivos de diseño que guían la implementación del sistema.
   - Sus funciones desde la perspectiva del sistema informático.

      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Sus funciones desde la perspectiva del sistema informático.</details>

## Tema 2: Tipos de sistemas operativos

### Autoevaluación 1

1. ¿Qué aportó el monitor del sistema a los primeros mainframes?
   - Ejecutar otro programa mientras el anterior espera una operación de E/S.
   - Cargar y ejecutar un lote de programas, uno tras otro, sin el operador.
   - Permitir a los programadores interactuar con sus programas en ejecución.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Cargar y ejecutar un lote de programas, uno tras otro, sin el operador.</details>

2. En un sistema multiprogramado, el trabajo A pide una operación de E/S y el sistema operativo cede la CPU al trabajo B. Mientras B se ejecuta, termina la operación de E/S de A. ¿Qué ocurre entonces?
   - A interrumpe a B y recupera la CPU de inmediato.
   - A recupera la CPU cuando se agote la ventana de tiempo de B.
   - A vuelve a la cola de trabajos en el disco magnético.
   - A espera hasta que B termine o pida una operación de E/S.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — A espera hasta que B termine o pida una operación de E/S.</details>

3. ¿Cuál de estas tareas no tenía que realizar el sistema operativo de un sistema multiprogramado?
   - Planificación de trabajos, para elegir el siguiente que se carga en memoria.
   - Reparto del tiempo de CPU entre los usuarios mediante ventanas de tiempo.
   - Planificación de la CPU, para elegir el siguiente trabajo que se ejecuta.
   - Gestión de la memoria, para repartirla entre los trabajos cargados en ella.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Reparto del tiempo de CPU entre los usuarios mediante ventanas de tiempo.</details>

4. ¿Qué hace un sistema de tiempo compartido que no hacía un sistema multiprogramado?
   - Cambiar de trabajo en la CPU cuando se agota la ventana de tiempo.
   - Cambiar de trabajo en la CPU cuando el trabajo pide una operación de E/S.
   - Mantener varios trabajos cargados en la memoria principal al mismo tiempo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Cambiar de trabajo en la CPU cuando se agota la ventana de tiempo.</details>

5. ¿Por qué hoy no se suele llamar sistemas de tiempo compartido a los sistemas de propósito general, sino sistemas multitarea?
   - Porque ya no usan técnicas de multiprogramación.
   - Porque solo los usa un único usuario a la vez.
   - Porque reparten la CPU entre trabajos y no solo entre usuarios.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque reparten la CPU entre trabajos y no solo entre usuarios.</details>

### Autoevaluación 2

1. ¿Qué objetivo de diseño comparten los sistemas de escritorio y los de mano, pero no los de mainframe?
   - Maximizar la utilización eficiente de los recursos del hardware.
   - Maximizar el tiempo de vida de la batería del dispositivo.
   - Maximizar la facilidad de uso para el usuario del equipo.
   - Maximizar la fiabilidad para funcionar años sin interrupciones.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Maximizar la facilidad de uso para el usuario del equipo.</details>

2. ¿Por qué los primeros sistemas operativos de escritorio no tenían sistemas de archivos con permisos?
   - Porque se diseñaron para que los usara un único usuario.
   - Porque esa técnica aún no se había inventado en aquella época.
   - Porque sus microprocesadores no eran capaces de gestionarlos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Porque se diseñaron para que los usara un único usuario.</details>

3. Un smartphone tiene una única CPU con ocho núcleos. ¿Es un sistema multiprocesador?
   - No, porque un sistema multiprocesador necesita varias CPU.
   - Sí, porque sus núcleos son procesadores que comparten bus y reloj.
   - No, porque es un sistema de mano y no de alto rendimiento.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Sí, porque sus núcleos son procesadores que comparten bus y reloj.</details>

4. ¿Por qué un sistema con 𝑁 CPU no es 𝑁 veces más rápido que uno con una sola?
   - Porque solo uno de los procesadores ejecuta el núcleo del sistema.
   - Porque los procesadores adicionales solo se usan si otro falla.
   - Porque coordinar el acceso a los recursos compartidos consume tiempo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque coordinar el acceso a los recursos compartidos consume tiempo.</details>

5. ¿Qué caracteriza a un sistema de multiprocesamiento simétrico (SMP) frente a uno asimétrico (AMP)?
   - Todos los procesadores son iguales y cada uno ejecuta una copia del núcleo.
   - Un procesador principal planifica y entrega las tareas a los demás.
   - Los procesadores no comparten memoria y se comunican por la red.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Todos los procesadores son iguales y cada uno ejecuta una copia del núcleo.</details>

### Autoevaluación 3

1. ¿Qué distingue a un sistema distribuido de un sistema multiprocesador?
   - Que tiene más procesadores trabajando a la vez.
   - Que cada ordenador tiene su propia memoria y se comunica por red.
   - Que sus procesadores comparten el bus del sistema y el reloj.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Que cada ordenador tiene su propia memoria y se comunica por red.</details>

2. ¿Por qué las redes P2P son tan populares para distribuir archivos de gran tamaño, como imágenes de Blu-ray?
   - Porque sus nodos tienen más potencia de cálculo que un servidor.
   - Porque sus nodos comparten la memoria y no tienen que transmitir datos.
   - Porque la carga se reparte entre todos los nodos de la red.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque la carga se reparte entre todos los nodos de la red.</details>

3. En un clúster que da servicio web, los nodos se monitorizan entre sí para que uno pueda sustituir a otro si falla. ¿Qué propiedad del servicio mejora este mecanismo?
   - La disponibilidad del servicio.
   - La escalabilidad del servicio.
   - El rendimiento de cálculo del servicio.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — La disponibilidad del servicio.</details>

4. En una oficina, cada ordenador funciona aunque se desconecte de la red, y para usar un archivo de otro equipo el usuario abre la carpeta que ese equipo comparte. ¿Qué tipo de sistema operativo tienen esos ordenadores?
   - Un sistema operativo distribuido, porque forman un sistema distribuido.
   - Un sistema operativo de red, porque cada equipo es autónomo.
   - Un sistema operativo de tiempo compartido, porque comparten recursos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Un sistema operativo de red, porque cada equipo es autónomo.</details>

### Autoevaluación 4

1. ¿Qué convierte al sistema antibloqueo de frenos (ABS) en un sistema de tiempo real estricto?
   - Que necesita un procesador muy potente para hacer sus cálculos.
   - Que sus tareas tienen más prioridad que el resto de tareas del sistema.
   - Que sus órdenes deben llegar siempre dentro de un plazo estricto.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Que sus órdenes deben llegar siempre dentro de un plazo estricto.</details>

2. ¿Por qué los sistemas de tiempo real estricto suelen carecer de memoria virtual?
   - Porque introduce retrasos que no se pueden acotar de antemano.
   - Porque reduce el rendimiento del sistema operativo.
   - Porque son sistemas empotrados con muy poca memoria.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Porque introduce retrasos que no se pueden acotar de antemano.</details>

3. Un reproductor de vídeo en un sistema de escritorio debe procesar cada fotograma en unos 33 ms para mostrar 30 fotogramas por segundo. ¿Qué tipo de tiempo real necesita?
   - Tiempo real estricto, porque cada fotograma tiene un plazo fijo.
   - Tiempo real flexible, porque perder algún fotograma no es crítico.
   - Ninguno, porque un sistema de escritorio no admite tareas de tiempo real.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Tiempo real flexible, porque perder algún fotograma no es crítico.</details>

## Tema 4: Componentes del sistema

### Autoevaluación 1

1. Dos usuarios abren a la vez el mismo editor de textos, cargado desde el mismo archivo ejecutable. ¿Cuántos procesos hay en el sistema por ese editor?
   - Uno solo, porque los dos usuarios ejecutan el mismo programa.
   - Dos, porque cada ejecución lleva su propio contador de programa y su estado.
   - Dos, porque el sistema copia el ejecutable en dos archivos distintos del disco.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Dos, porque cada ejecución lleva su propio contador de programa y su estado.</details>

2. A mitad de su ejecución, un proceso necesita más memoria de la que recibió al crearse. ¿Qué ocurre?
   - No puede conseguirla, porque los recursos se asignan todos al crear el proceso.
   - Solo la consigue cuando otro proceso termina y el sistema reclama la suya.
   - Puede pedirla al sistema mientras se ejecuta, igual que otros recursos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Puede pedirla al sistema mientras se ejecuta, igual que otros recursos.</details>

3. ¿Por qué necesita el sistema operativo un componente de gestión de la memoria principal?
   - Porque solo carga un programa a la vez y debe vaciar la memoria entre uno y otro.
   - Porque varios programas deben estar a la vez en memoria y compartirla.
   - Porque la memoria principal guarda los programas aunque se apague el equipo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque varios programas deben estar a la vez en memoria y compartirla.</details>

4. Un proceso quiere sumar unos números guardados en un archivo de una memoria USB. ¿Qué tiene que ocurrir antes de que la CPU pueda operar con ellos?
   - Que los datos se copien a la memoria principal.
   - Nada: la CPU los lee directamente de la memoria USB cuando los necesita.
   - Que los datos se copien primero al disco duro del equipo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Que los datos se copien a la memoria principal.</details>

### Autoevaluación 2

1. Al grabar sonido, el proceso no recibe las muestras una a una, sino en bloques de varios miles. ¿Por qué?
   - El controlador las acumula en una zona de memoria y las entrega juntas cuando se llena.
   - El sistema guarda copia de las muestras recientes por si el proceso vuelve a pedirlas.
   - El sistema guarda las muestras en un archivo y las encola hasta que el proceso esté libre.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — El controlador las acumula en una zona de memoria y las entrega juntas cuando se llena.</details>

2. Varias aplicaciones envían documentos a la misma impresora casi a la vez y ninguna tiene que esperar a que quede libre. ¿Qué servicio del sistema de E/S lo hace posible?
   - El caching, que mantiene en memoria una copia de los datos enviados a la impresora.
   - El spooling, que copia cada trabajo a un archivo y los imprime de uno en uno desde una cola.
   - El buffering, que acumula en un búfer los datos de todas las aplicaciones juntas.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El spooling, que copia cada trabajo a un archivo y los imprime de uno en uno desde una cola.</details>

3. ¿Qué componente conoce realmente las peculiaridades de un modelo concreto de tarjeta de sonido?
   - La interfaz genérica de acceso a los dispositivos.
   - El proceso que graba o reproduce el sonido.
   - El controlador de dispositivo.
   - El gestor de memoria especializado en E/S.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — El controlador de dispositivo.</details>

4. En un sistema tipo UNIX, ¿qué operaciones se resuelven solo con open(), read(), write() y close(), sin recurrir a ioctl()? Marca todas las correctas.
   - Recibir datos de un microcontrolador por el puerto serie /dev/ttyUSB0.
   - Cambiar la paridad y la velocidad de transmisión de /dev/ttyUSB0.
   - Eyectar la bandeja del lector de DVD /dev/sr0.
   - Leer en crudo, bloque a bloque, el contenido del disco del lector /dev/sr0.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Recibir datos de un microcontrolador por el puerto serie /dev/ttyUSB0.; opción 4 — Leer en crudo, bloque a bloque, el contenido del disco del lector /dev/sr0.</details>

### Autoevaluación 3

1. ¿Por qué los ordenadores necesitan almacenamiento secundario además de la memoria principal? Marca todas las correctas.
   - Porque la memoria principal es demasiado pequeña para todos los datos y programas del sistema.
   - Porque los datos de la memoria principal se pierden si falla la alimentación.
   - Porque la CPU no puede acceder directamente a la memoria principal.
   - Porque la memoria principal solo puede contener programas y no datos.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Porque la memoria principal es demasiado pequeña para todos los datos y programas del sistema.; opción 2 — Porque los datos de la memoria principal se pierden si falla la alimentación.</details>

2. Una aplicación de fotografía guarda una imagen en formato JPEG. ¿A quién le incumbe cómo se codifica la imagen dentro del archivo?
   - Al sistema de archivos, que conoce el formato de cada tipo de archivo.
   - A la aplicación, que es la que da sentido a los bytes del archivo.
   - Al gestor del almacenamiento secundario, que organiza el espacio del disco.
   - Al controlador de dispositivo del disco donde se guarda.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — A la aplicación, que es la que da sentido a los bytes del archivo.</details>

3. Varios procesos piden a la vez bloques dispersos de un mismo disco duro. ¿Qué componente se encarga de ordenar esas operaciones para que se hagan de forma eficiente?
   - El sistema de archivos.
   - El gestor de la memoria principal.
   - El gestor del almacenamiento secundario.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — El gestor del almacenamiento secundario.</details>

4. ¿Qué mecanismo de protección impide que un proceso atrapado en un bucle infinito se quede con la CPU por tiempo indefinido?
   - El temporizador.
   - El hardware de direccionamiento de memoria.
   - Los permisos sobre los archivos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — El temporizador.</details>

5. Un sistema tiene bien configurados los permisos de todos sus archivos. ¿Basta eso para defenderlo de un ataque de denegación de servicio?
   - Sí, porque los permisos impiden cualquier uso indebido del sistema.
   - No, porque la protección no está pensada para defender el sistema de ataques.
   - No, porque los permisos son un mecanismo de seguridad y no de protección.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — No, porque la protección no está pensada para defender el sistema de ataques.</details>

## Tema 5: Servicios del sistema

### Autoevaluación 1

1. Un programa necesita imprimir un documento. ¿Por qué no escribe directamente en el controlador de la impresora?
   - Porque la impresora es un recurso que solo asigna el planificador de la CPU.
   - Porque, por eficiencia y protección, el acceso a los dispositivos lo media el sistema operativo.
   - Porque la E/S forma parte de la interfaz de usuario y solo la shell puede pedirla.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque, por eficiencia y protección, el acceso a los dispositivos lo media el sistema operativo.</details>

2. Una universidad quiere cobrar a cada departamento por el tiempo de CPU que consumen sus usuarios y limitar el espacio en disco que puede ocupar cada uno. ¿Qué servicio del sistema operativo lo hace posible?
   - La asignación de recursos.
   - La protección y seguridad.
   - La monitorización.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — La monitorización.</details>

3. En un sistema multiusuario, un usuario intenta leer un archivo de otro usuario y el sistema se lo impide. ¿Qué servicio está actuando?
   - La protección, porque controla el acceso a los recursos del sistema.
   - La seguridad, porque defiende el sistema de los agentes exteriores.
   - La manipulación de sistemas de archivos, porque el recurso es un archivo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — La protección, porque controla el acceso a los recursos del sistema.</details>

4. ¿Por qué la interfaz de usuario no se suele considerar un componente básico del sistema operativo, sino un servicio?
   - Porque siempre se implementa como un programa aparte del núcleo, la shell.
   - Porque puede variar de un sistema a otro, e incluso entre usuarios del mismo sistema.
   - Porque es uno más de los programas del sistema, como los compiladores.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque puede variar de un sistema a otro, e incluso entre usuarios del mismo sistema.</details>

5. ¿Qué afirmaciones sobre la interfaz de proceso por lotes son correctas? Marca todas las correctas.
   - Los comandos se listan en archivos que después se ejecutan.
   - Solo existe en sistemas no interactivos, como los antiguos sistemas por lotes.
   - La shell de UNIX la ofrece, junto a la línea de comandos, mediante scripts.
   - Los comandos se introducen uno a uno y se ejecutan conforme se escriben.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Los comandos se listan en archivos que después se ejecutan.; opción 3 — La shell de UNIX la ofrece, junto a la línea de comandos, mediante scripts.</details>

## Tema 6: Interfaz de programación de aplicaciones

### Autoevaluación 1

1. Un programa en C para GNU/Linux usa mkstemp(), introducida en POSIX.1-2008, y el compilador dice que la función no está declarada. ¿Qué hay que hacer para que compile?
   - Enlazar el programa con una librería adicional, porque mkstemp() no está en libc.
   - Definir _POSIX_C_SOURCE con el valor de POSIX.1-2008 antes de los #include.
   - Nada, porque solo compila en sistemas donde mkstemp() sea una extensión propia del fabricante.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Definir _POSIX_C_SOURCE con el valor de POSIX.1-2008 antes de los #include.</details>

2. Un programa usa una función de la librería del sistema que es una extensión de GNU, no incluida en el estándar POSIX. ¿En qué sistemas se podrá compilar y ejecutar?
   - En cualquier sistema compatible POSIX, aunque no sea GNU/Linux.
   - En cualquier sistema compatible con la revisión más reciente de POSIX.
   - Solo en GNU/Linux, que es el sistema que ofrece esa extensión.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Solo en GNU/Linux, que es el sistema que ofrece esa extensión.</details>

3. En un sistema POSIX como GNU/Linux, ¿qué relación hay entre la librería estándar de C y la librería del sistema?
   - La librería estándar de C forma parte de la librería del sistema.
   - Son dos librerías separadas, igual que ocurre en Microsoft Windows.
   - La librería del sistema forma parte de la librería estándar de C.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — La librería estándar de C forma parte de la librería del sistema.</details>

### Autoevaluación 2

1. ¿Por qué un proceso no puede invocar un servicio del núcleo del sistema como si fuera una función más del programa?
   - Porque el núcleo está escrito en un lenguaje distinto al de los programas.
   - Porque una llamada a función sería demasiado lenta para acceder al núcleo.
   - Porque desconoce dónde está el código del núcleo, que además está protegido.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque desconoce dónde está el código del núcleo, que además está protegido.</details>

2. Un programa para Linux x86-64 abre un archivo cargando el número 2 en el registro rax y ejecutando syscall. Si ese mismo código máquina se ejecuta sobre otro sistema operativo para x86-64, ¿hará la misma operación?
   - Sí, porque el número de cada llamada al sistema lo fija la arquitectura de la CPU.
   - No necesariamente, porque la numeración de las llamadas depende del sistema operativo.
   - Sí, porque open() es la misma operación en cualquier sistema operativo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — No necesariamente, porque la numeración de las llamadas depende del sistema operativo.</details>

3. Un programador del núcleo Linux quiere añadir una llamada al sistema que necesita 8 parámetros. ¿Cómo debe hacerlo?
   - Definiendo una struct con todos los parámetros y pasando un puntero a ella.
   - Pasando los 6 primeros en registros de la CPU y los 2 restantes en la pila del proceso.
   - Dividiéndola en dos llamadas al sistema, cada una con la mitad de los parámetros.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Definiendo una struct con todos los parámetros y pasando un puntero a ella.</details>

4. Sobre los métodos para pasar argumentos a una llamada al sistema, marca todas las afirmaciones correctas.
   - Pasarlos en registros de la CPU es lo más eficiente, pero limita el número de argumentos.
   - Pasarlos en la pila del proceso limita el número de argumentos igual que los registros.
   - Con una tabla en memoria, en un registro solo se pasa la dirección de la tabla.
   - Con la tabla o la pila, el sistema operativo no necesita comprobar los argumentos.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Pasarlos en registros de la CPU es lo más eficiente, pero limita el número de argumentos.; opción 3 — Con una tabla en memoria, en un registro solo se pasa la dirección de la tabla.</details>

### Autoevaluación 3

1. ¿En qué se diferencia invocar una función de la librería del sistema de hacer directamente una llamada al sistema?
   - La función de la librería se ejecuta en el núcleo, porque la librería del sistema es parte del sistema operativo.
   - La función de la librería se invoca como cualquier otra función, porque está cargada en la memoria del proceso.
   - No hay diferencia, porque cada función de la librería es una traducción literal de una llamada al sistema.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — La función de la librería se invoca como cualquier otra función, porque está cargada en la memoria del proceso.</details>

2. Un programa en Python ejecutado en Microsoft Windows abre un archivo con la función open() de la librería estándar de Python. ¿Qué camino sigue la petición hasta llegar al sistema operativo?
   - open() hace directamente la llamada al sistema, sin pasar por la librería del sistema.
   - open() invoca CreateFile(), que se ejecuta como una función más dentro del núcleo.
   - open() invoca CreateFile() de la librería del sistema, que hace la llamada al sistema.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — open() invoca CreateFile() de la librería del sistema, que hace la llamada al sistema.</details>

3. Un programa en C escribe una línea en un archivo con fprintf(), que trabaja sobre un flujo. ¿Qué ocurre con esos caracteres justo después de la llamada?
   - La librería estándar puede acumularlos en memoria para enviarlos más tarde en bloque.
   - El sistema operativo los guarda en el búfer del flujo hasta que este se llena.
   - Se escriben en el archivo inmediatamente con una llamada al sistema por cada fprintf().
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — La librería estándar puede acumularlos en memoria para enviarlos más tarde en bloque.</details>

4. Un programa en C para GNU/Linux necesita crear un archivo con unos permisos concretos. ¿Qué opción es la adecuada?
   - Usar fopen(), que ofrece las mismas opciones que la librería del sistema y es más portable.
   - Usar open() de la librería del sistema, aunque así el programa pierde portabilidad.
   - Usar open(), que es tan portable como fopen() porque ambas están en libc.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Usar open() de la librería del sistema, aunque así el programa pierde portabilidad.</details>

5. ¿Qué hace la librería de tiempo de ejecución de un programa en C antes de que empiece a ejecutarse main()?
   - Inicializa las variables globales, los flujos estándar y los argumentos de la línea de comandos.
   - Arranca el recolector de basura que liberará la memoria dinámica del programa.
   - Arranca la máquina virtual que interpretará el código del programa.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Inicializa las variables globales, los flujos estándar y los argumentos de la línea de comandos.</details>

## Tema 7: Operación del sistema operativo

### Autoevaluación 1

1. Un proceso necesita leer un archivo y hace una llamada al sistema. ¿Cómo pasa a ejecutarse el código del núcleo?
   - El núcleo, que está siempre en ejecución, encuentra la petición al revisar los procesos.
   - El proceso llama a la función del núcleo que necesita, igual que a una de una librería.
   - El disco genera una interrupción que avisa al núcleo de que tiene una petición pendiente.
   - El proceso ejecuta una instrucción que lanza una excepción, y la CPU salta al núcleo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — El proceso ejecuta una instrucción que lanza una excepción, y la CPU salta al núcleo.</details>

2. ¿Quién cambia la CPU a modo privilegiado cuando un proceso hace una llamada al sistema?
   - El propio proceso, con una instrucción que ejecuta justo antes de la llamada.
   - La CPU, al producirse la excepción y antes de empezar a ejecutar el código del núcleo.
   - El núcleo, con la primera instrucción de la rutina que trata la excepción.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — La CPU, al producirse la excepción y antes de empezar a ejecutar el código del núcleo.</details>

3. ¿Cuál de estas instrucciones no suele ser una instrucción privilegiada?
   - La que desactiva las interrupciones.
   - La que lanza una llamada al sistema.
   - La que conmuta de modo privilegiado a modo usuario.
   - La que lee un registro de la controladora de un dispositivo de E/S.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — La que lanza una llamada al sistema.</details>

4. Un programa en modo usuario intenta ejecutar la instrucción privilegiada mtc0 de un procesador MIPS. ¿Qué ocurre, por lo general?
   - La CPU la ignora y el programa continúa en la instrucción siguiente.
   - La CPU genera una excepción, pasa a modo privilegiado y la ejecuta.
   - La CPU genera una excepción y el sistema operativo termina el programa.
   - La CPU la ejecuta y el sistema operativo deshace después sus efectos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — La CPU genera una excepción y el sistema operativo termina el programa.</details>

5. Linux se ejecuta en un procesador x86, que admite cuatro niveles de privilegio, del 0 al 3. ¿Cuáles de ellos usa?
   - Los cuatro: el núcleo en el 0, los controladores en el 1 y el 2, y los procesos en el 3.
   - Solo dos: el núcleo en el 3 y los procesos de usuario en el 0.
   - Solo dos: el núcleo en el 0 y los procesos de usuario en el 3.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Solo dos: el núcleo en el 0 y los procesos de usuario en el 3.</details>

### Autoevaluación 2

1. En una CPU de 32 bits se ejecutan a la vez dos procesos, A y B, y los dos leen de la dirección virtual 0x00400000. ¿Qué datos obtiene cada uno?
   - Los mismos, porque los dos leen de la misma posición de la memoria física.
   - Los suyos, porque el núcleo traduce la dirección con una rutina en cada acceso.
   - Los suyos, porque la MMU traduce la dirección a una posición física distinta en cada uno.
   - Solo el primero, porque la CPU genera una excepción al segundo por acceder a memoria ajena.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Los suyos, porque la MMU traduce la dirección a una posición física distinta en cada uno.</details>

2. Un proceso entra en un bucle infinito en el que no hace llamadas al sistema ni comete errores. ¿Cómo recupera el núcleo el control de la CPU?
   - No lo recupera hasta que el proceso cometa un error o haga una llamada al sistema.
   - El temporizador interrumpe a la CPU a intervalos regulares y el control pasa al núcleo.
   - El núcleo, que se ejecuta a la vez en segundo plano, detecta el bucle y detiene el proceso.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El temporizador interrumpe a la CPU a intervalos regulares y el control pasa al núcleo.</details>

3. El núcleo de un sistema operativo virtualizado ejecuta una instrucción de E/S para pedir a la controladora de disco que lea un bloque. ¿Qué ocurre?
   - Llega a la controladora real, porque la ejecuta un núcleo y no un proceso normal.
   - El anfitrión la intercepta y el hipervisor simula la lectura en una controladora virtual.
   - El anfitrión la intercepta, la trata como un error y termina la máquina virtual.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El anfitrión la intercepta y el hipervisor simula la lectura en una controladora virtual.</details>

4. ¿Por qué la paravirtualización mejora el rendimiento de una máquina virtual?
   - Porque deja al sistema virtualizado usar el hardware real sin que el anfitrión intercepte nada.
   - Porque aprovecha las extensiones VT-x y AMD-V para simular más rápido el hardware virtual.
   - Porque sus controladores hacen sus peticiones al hipervisor sin pasar por hardware simulado.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque sus controladores hacen sus peticiones al hipervisor sin pasar por hardware simulado.</details>

### Autoevaluación 3

1. ¿Por qué el bootstrap tiene que estar almacenado en una memoria no volátil, como ROM o Flash?
   - Porque ejecutar código desde ROM o Flash es más rápido que hacerlo desde la RAM.
   - Porque solo el código guardado en ROM o Flash puede ejecutarse en modo privilegiado.
   - Porque en el momento del arranque el contenido de la RAM está en un estado indeterminado.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque en el momento del arranque el contenido de la RAM está en un estado indeterminado.</details>

2. Un PC con BIOS y particiones MBR lee el primer bloque del disco, de solo 512 bytes, pero el gestor de arranque completo no cabe en él. ¿Cómo consigue cargarlo?
   - La BIOS interpreta el sistema de archivos de la partición y localiza los archivos del gestor.
   - Ese bloque solo contiene el código necesario para localizar y cargar el resto del gestor.
   - La BIOS se salta el gestor de arranque y carga directamente el núcleo desde el disco.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Ese bloque solo contiene el código necesario para localizar y cargar el resto del gestor.</details>

3. Al terminar de iniciarse, el núcleo de un sistema tipo UNIX crea el proceso init y el planificador toma el control de la CPU. ¿Por qué es init el primer proceso en ejecutarse?
   - Porque es el único proceso que el planificador puede escoger en ese momento.
   - Porque tiene el PID 1 y el planificador escoge los procesos en orden de PID.
   - Porque forma parte del núcleo y se ejecuta antes que los procesos de usuario.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Porque es el único proceso que el planificador puede escoger en ese momento.</details>

4. En una terminal de texto de un sistema tipo UNIX, el usuario escribe su nombre en el proceso getty. ¿Qué ocurre a continuación?
   - getty comprueba el nombre y la contraseña y lanza el intérprete de comandos.
   - getty le pasa el nombre a init, que crea un proceso login para autenticarlo.
   - getty se sustituye a sí mismo por login, que recibe el nombre y pide la contraseña.
   - getty crea un proceso hijo login y espera a que termine para pedir otro nombre.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — getty se sustituye a sí mismo por login, que recibe el nombre y pide la contraseña.</details>

## Tema 8: Sistemas operativos por su estructura

### Autoevaluación 1

1. OS/2 compartimenta su núcleo en tres capas: subsistemas, núcleo y controladores de dispositivo. Según cuánta funcionalidad se ejecuta en el núcleo, ¿cómo se clasifica?
   - Como microkernel, porque separa sus componentes en capas aisladas.
   - Como híbrido, porque combina varias capas dentro de un mismo núcleo.
   - Como monolítico, porque casi toda su funcionalidad está en el núcleo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Como monolítico, porque casi toda su funcionalidad está en el núcleo.</details>

2. En MS-DOS, un programa erróneo cualquiera podía corromper el sistema completo. ¿Cuál era la causa de fondo?
   - Que su núcleo era un único bloque de código sin componentes bien separados.
   - Que el Intel 8086 no ofrecía un modo dual de operación.
   - Que los programas no disponían de funciones del sistema para usar el hardware.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Que el Intel 8086 no ofrecía un modo dual de operación.</details>

3. Al diseñar un sistema en capas, el planificador de la CPU necesita al gestor del almacenamiento secundario para guardar información en el disco, y este necesita al planificador para ceder la CPU durante la E/S. ¿Cómo se resuelve esta dependencia?
   - Colocando el gestor del almacenamiento secundario por debajo del planificador.
   - Permitiendo que el gestor llame, solo en este caso, a la capa superior.
   - Colocando el planificador y el gestor en la misma capa.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Colocando el planificador y el gestor en la misma capa.</details>

4. ¿Por qué un sistema en capas es algo menos eficiente que uno de estructura sencilla?
   - Porque las capas se comunican entre sí mediante paso de mensajes.
   - Porque cada capa transforma los argumentos y transfiere los datos a la inferior.
   - Porque cada capa se ejecuta en su propio modo de privilegio del procesador.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque cada capa transforma los argumentos y transfiere los datos a la inferior.</details>

### Autoevaluación 2

1. En MINIX 3, un proceso llama a open() de la librería del sistema. ¿Quién implementa realmente la apertura del archivo?
   - El núcleo, al que open() invoca con una llamada al sistema equivalente.
   - La propia librería del sistema, que accede al disco desde el modo usuario.
   - El servidor del sistema de archivos, que recibe un mensaje de la librería.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — El servidor del sistema de archivos, que recibe un mensaje de la librería.</details>

2. ¿Qué ventajas tiene la estructura microkernel según el capítulo? Marca todas las correctas.
   - Se pueden añadir servicios nuevos sin modificar el núcleo.
   - El núcleo, al ser muy pequeño, es fácil de portar a otras plataformas.
   - Las peticiones a los servicios tienen menos sobrecarga que en un monolítico.
   - Un servicio que falla puede reiniciarse sin afectar a los demás.
   - Puede ejecutarse en hardware sin modo dual de operación.
   - Un error en el núcleo no puede bloquear el sistema, porque el núcleo es muy pequeño.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Se pueden añadir servicios nuevos sin modificar el núcleo.; opción 2 — El núcleo, al ser muy pequeño, es fácil de portar a otras plataformas.; opción 4 — Un servicio que falla puede reiniciarse sin afectar a los demás.

3. En Windows NT 4.0 los diseñadores trasladaron más servicios al espacio del núcleo. ¿Qué problema intentaban resolver?
   - El pobre rendimiento, sobre todo en las operaciones gráficas.
   - La falta de seguridad de los subsistemas que se ejecutaban en modo usuario.
   - La imposibilidad de ejecutar aplicaciones POSIX u OS/2 desde los subsistemas.
      
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — El pobre rendimiento, sobre todo en las operaciones gráficas.</details>

4. En MINIX 3 los controladores de dispositivo se ejecutan en modo usuario. ¿Cómo pueden acceder al hardware?
   - No pueden, así que cada acceso al dispositivo lo hace un controlador del núcleo.
   - El núcleo les dirige interrupciones y les mapea el hardware, o intermedia usando mensajes.
   - Como en MS-DOS, cualquier proceso de usuario puede acceder al hardware directamente.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El núcleo les dirige interrupciones y les mapea el hardware, o intermedia usando mensajes.</details>

### Autoevaluación 3

1. En un núcleo modular, el módulo del sistema de archivos necesita un servicio del gestor de memoria. ¿Cómo puede obtenerlo?
   - Solo si el gestor de memoria está en un nivel inferior al suyo.
   - Enviando un mensaje al gestor mediante un mecanismo de comunicación entre procesos.
   - Accediendo directamente a las estructuras de datos internas del gestor.
   - Llamando directamente a las funciones de la interfaz del gestor de memoria.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Llamando directamente a las funciones de la interfaz del gestor de memoria.</details>

2. ¿Cuál es el orden de las estructuras de la más eficiente a la menos eficiente?
   - Modular, sencilla y microkernel.
   - Sencilla, modular y microkernel.
   - Sencilla, microkernel y modular.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Sencilla, modular y microkernel.</details>

3. Un controlador de dispositivo tiene un error grave. ¿Qué ocurre si es un módulo cargado en Linux y qué si es un proceso en MINIX 3?
   - En Linux puede hacer caer el sistema; en MINIX 3, el proceso se puede reiniciar.
   - En ambos queda aislado, porque los dos se comunican por una interfaz bien definida.
   - En ambos puede caer el sistema, porque un controlador siempre necesita acceder al hardware.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — En Linux puede hacer caer el sistema; en MINIX 3, el proceso se puede reiniciar.</details>

## Tema 9: Procesos

### Autoevaluación 1

1. Dos usuarios ejecutan a la vez el mismo editor de textos, desde el mismo archivo ejecutable. ¿Qué tienen en común los dos procesos?
   - La pila, porque los dos ejecutan las mismas funciones.
   - El contador de programa, porque los dos ejecutan el mismo código.
   - El contenido del segmento de código, porque proceden del mismo programa.
   - El montón, porque los dos reservan memoria con las mismas instrucciones.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — El contenido del segmento de código, porque proceden del mismo programa.</details>

2. Un programa en C declara la variable global int tabla[100000];, sin inicializarla. ¿Qué guarda de ella el archivo ejecutable?
   - Los 100 000 enteros a cero, dentro del segmento de datos.
   - Nada, porque se reserva en el montón al empezar la ejecución.
   - Nada, porque se crea en la pila al entrar en main().
   - Solo el tamaño que debe ocupar en la memoria, en el segmento BSS.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Solo el tamaño que debe ocupar en la memoria, en el segmento BSS.</details>

3. Un proceso en estado esperando había pedido leer del disco, y la lectura acaba de completarse. ¿A qué estado pasa?
   - A ejecutando, porque ya tiene lo que necesitaba para continuar.
   - A preparado, a la espera de que el planificador le asigne la CPU.
   - Sigue en esperando hasta que el planificador de la CPU lo escoja.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — A preparado, a la espera de que el planificador le asigne la CPU.</details>

4. Mientras un proceso está en estado ejecutando, ¿dónde está el valor actual de su contador de programa?
   - En su PCB, que se actualiza tras ejecutar cada instrucción.
   - En la pila del proceso, junto a las direcciones de retorno.
   - En el registro correspondiente de la CPU que lo ejecuta.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — En el registro correspondiente de la CPU que lo ejecuta.</details>

5. ¿Cuál de estos datos no se guarda en el PCB de un proceso?
   - La prioridad del proceso.
   - La lista de archivos abiertos.
   - La dirección de la tabla de páginas.
   - Los valores de las variables locales.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Los valores de las variables locales.</details>

### Autoevaluación 2

1. Un proceso se está ejecutando cuando la interrupción del temporizador indica que lleva demasiado tiempo en la CPU. ¿A qué cola va?
   - A la cola de dispositivo del temporizador.
   - A una cola de espera, hasta que el temporizador vuelva a avisar.
   - A la cola de preparados, en estado preparado.
   - A la cola de trabajo, para que vuelva a cargarse en la memoria.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — A la cola de preparados, en estado preparado.</details>

2. ¿Por qué los sistemas de propósito general modernos no usan planificador de medio plazo?
   - Porque tienen tanta memoria que nunca necesitan sacar un proceso de ella.
   - Porque los programas se cargan directamente en la memoria cuando el usuario lo pide.
   - Porque la memoria virtual mueve al disco solo parte de la memoria de los procesos.
   - Porque el planificador de corto plazo ya saca procesos de la memoria cuando escasea.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque la memoria virtual mueve al disco solo parte de la memoria de los procesos.</details>

3. Si un sistema pasa a hacer el doble de cambios de contexto por segundo, ¿qué ocurre con el tiempo de CPU que dedica a ejecutar los procesos?
   - Aumenta, porque los procesos se reparten la CPU con más frecuencia.
   - No cambia, porque el estado de los procesos lo guarda el propio hardware.
   - Disminuye, porque durante cada cambio no se hace trabajo útil.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Disminuye, porque durante cada cambio no se hace trabajo útil.</details>

4. ¿Por qué los juegos de registros reducen el coste del cambio de contexto?
   - Porque el cambio de contexto ya no necesita conservar los registros del proceso.
   - Porque los registros de cada proceso se quedan en el banco, sin copiarlos al PCB.
   - Porque la CPU guarda todos los registros en el PCB con una sola instrucción.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque los registros de cada proceso se quedan en el banco, sin copiarlos al PCB.</details>

### Autoevaluación 3

1. ¿Qué muestra el proceso padre al ejecutar este fragmento? int x = 10; pid_t child = fork(); if (child == 0) { x = 20; _exit( 0 ); } int status; wait( &status ); std::println( "{}", x ); Copiar al portapapeles
   - 20, porque el padre espera a que el hijo haya cambiado x.
   - 10, porque el hijo modificó su propia copia de x.
   - 10 o 20, según cuál de los dos procesos se ejecute antes.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — 10, porque el hijo modificó su propia copia de x.</details>

2. Un proceso POSIX llama a fork() y la llamada tiene éxito. ¿Qué recibe el hijo del padre? Marca todas las correctas.
   - Los archivos que el padre tenía abiertos, incluida la salida estándar.
   - El mismo PID que el padre, porque es una copia exacta de él.
   - Una copia de las variables de entorno del padre.
   - El mismo valor de retorno de fork() que recibe el padre.
   
      <details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Los archivos que el padre tenía abiertos, incluida la salida estándar.; opción 3 — Una copia de las variables de entorno del padre.</details>

3. En el hijo, justo después de una llamada a execl(), hay una línea que imprime un mensaje. ¿Cuándo llega a ejecutarse esa línea?
   - Cuando el programa cargado termina su ejecución.
   - Justo después de cargar el nuevo programa.
   - Solo si la llamada a execl() falla.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Solo si la llamada a execl() falla.</details>

4. ¿Por qué un hijo creado con fork() que no ha cargado otro programa no debe terminar con exit()?
   - Porque exit() terminaría también al proceso padre.
   - Porque exit() no permite devolver un valor de estado al padre.
   - Porque el hijo quedaría como zombi en la tabla de procesos.
   - Porque ejecutaría el cierre del programa sobre recursos compartidos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Porque ejecutaría el cierre del programa sobre recursos compartidos.</details>

5. Un servidor POSIX crea un proceso hijo por cada conexión y nunca llama a wait() ni a waitpid(). ¿Qué ocurre con los hijos que terminan mientras el servidor sigue ejecutándose?
   - El proceso init los adopta y los espera para liberar sus recursos.
   - Se quedan en la tabla de procesos como zombis.
   - El sistema operativo los elimina por completo al terminar.
   - Siguen ejecutándose hasta que el padre los espera.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Se quedan en la tabla de procesos como zombis.</details>

6. Un programa lanza ls -l /foo con fork() y execl(), y el hijo termina con _exit(127) si execl() falla. El padre obtiene 2 con WEXITSTATUS(status). ¿Qué puede deducir?
   - Que execl() falló porque no encontró el programa ls.
   - Que el hijo falló antes de llegar a llamar a execl().
   - Que ls se ejecutó, pero terminó con un error.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Que ls se ejecutó, pero terminó con un error.</details>

## Tema 10: Planificación de la CPU

### Autoevaluación 1

1. ¿En qué situaciones invoca al planificador un sistema operativo con planificación cooperativa? Marca todas las correctas.
   - El proceso en ejecución se pone a esperar a que termine uno de sus hijos.
   - Salta la interrupción del temporizador mientras se ejecuta un proceso.
   - El proceso que tiene asignada la CPU termina su ejecución.
   - Termina la operación de E/S por la que esperaba otro proceso.
   
      <details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — El proceso en ejecución se pone a esperar a que termine uno de sus hijos.; opción 3 — El proceso que tiene asignada la CPU termina su ejecución.</details>

2. Un proceso está ejecutando una llamada al sistema cuando pasa a preparado otro proceso que debería expropiarlo. Si el núcleo usa la solución más sencilla que describe el capítulo, ¿qué ocurre?
   - La llamada al sistema se aborta y se repite cuando el proceso recupere la CPU.
   - El cambio de contexto se retrasa hasta que la llamada termina o se bloquea.
   - El cambio de contexto se hace en el acto, porque la expropiación es inmediata.
   - La llegada se ignora hasta la siguiente interrupción del temporizador.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El cambio de contexto se retrasa hasta que la llamada termina o se bloquea.</details>

3. ¿Qué intervalo mide la latencia de asignación?
   - Desde que un proceso entra en la cola de preparados hasta que obtiene la CPU.
   - Desde que se invoca al planificador hasta que este decide qué proceso ejecutar.
   - Desde que el planificador escoge un proceso hasta que el asignador le da la CPU.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Desde que el planificador escoge un proceso hasta que el asignador le da la CPU.</details>

### Autoevaluación 2

1. Hay que escoger el planificador de la CPU para el servidor de un videojuego en línea, que debe reaccionar enseguida a las acciones de los jugadores. ¿Qué criterio conviene usar para comparar los algoritmos?
   - La tasa de procesamiento, porque mide cuántos procesos se completan por segundo.
   - El tiempo de respuesta, porque mide lo que se tarda en reaccionar a un evento.
   - El tiempo de ejecución, porque mide lo que tarda cada proceso en terminar.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El tiempo de respuesta, porque mide lo que se tarda en reaccionar a un evento.</details>

2. Un proceso llega a la cola de preparados y espera en ella 5 ms. Después se ejecuta 3 ms, espera 10 ms a que termine una lectura de disco, vuelve a la cola de preparados, espera en ella 2 ms y se ejecuta otros 4 ms hasta terminar. ¿Cuál es su tiempo de espera?
   - 17 ms.
   - 24 ms.
   - 5 ms.
   - 7 ms.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — 7 ms.</details>

3. En un sistema de escritorio, el planificador A da un tiempo de respuesta medio de 50 ms, casi siempre entre 45 y 55 ms. El planificador B da un tiempo medio de 30 ms, pero de vez en cuando tarda 400 ms. ¿Cuál es preferible?
   - A, porque en un sistema interactivo importa más una respuesta predecible.
   - B, porque tiene el tiempo de respuesta promedio más bajo de los dos.
   - Ninguno, porque en un escritorio conviene medir la tasa de procesamiento.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — A, porque en un sistema interactivo importa más una respuesta predecible.</details>

### Autoevaluación 3

1. El proceso A alterna muchas ráfagas de CPU de pocos milisegundos con operaciones de E/S. El proceso B tiene pocas ráfagas de CPU, de varios segundos cada una. Si ambos están en la cola de preparados, ¿cuál conviene planificar antes?
   - B, porque está limitado por la CPU y es el que más partido le saca.
   - A, porque está limitado por la CPU y necesita usarla más veces.
   - A, porque está limitado por la E/S y enseguida volverá a usar los dispositivos.
   - B, porque al tener pocas ráfagas apenas volverá a la cola de preparados.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — A, porque está limitado por la E/S y enseguida volverá a usar los dispositivos.</details>

2. ¿Qué ocurre en el efecto convoy?
   - Los procesos limitados por la CPU se acumulan en las colas de dispositivos y la CPU queda ociosa.
   - Los procesos limitados por la E/S se acumulan en la cola de preparados y los dispositivos quedan ociosos.
   - Hay tantos procesos con ráfagas cortas que la CPU pierde mucho tiempo en cambios de contexto.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Los procesos limitados por la E/S se acumulan en la cola de preparados y los dispositivos quedan ociosos.</details>

### Autoevaluación 4

1. Tres procesos llegan a la cola de preparados en el instante 0, en este orden: P1 con una ráfaga de CPU de 8 ms, P2 con una de 4 ms y P3 con una de 2 ms. ¿Cuál es el tiempo de espera promedio si se planifican con SJF?
   - 2,67 ms.
   - 6,67 ms.
   - 7,33 ms.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — 2,67 ms.</details>

2. Con RR y un cuanto de 3 ms, tres procesos llegan a la cola de preparados en el instante 0, en este orden: P1 con una ráfaga de CPU de 5 ms, P2 con una de 2 ms y P3 con una de 4 ms. ¿En qué instante termina P1?
   - 5 ms.
   - 7 ms.
   - 10 ms.
   - 11 ms.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — 10 ms.</details>

3. Con SRTF, P1 llega en el instante 0 con una ráfaga de CPU de 10 ms. En el instante 6 llega P2, con una ráfaga de 5 ms. ¿Qué ocurre en ese momento?
   - P2 expropia a P1, porque su ráfaga de 5 ms es menor que la de 10 ms de P1.
   - P1 sigue en la CPU, porque le quedan 4 ms, menos que los 5 ms de P2.
   - P1 sigue en la CPU, porque SRTF solo replanifica cuando P1 la libera.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — P1 sigue en la CPU, porque le quedan 4 ms, menos que los 5 ms de P2.</details>

4. En un sistema con planificación con prioridades y envejecimiento, un proceso de baja prioridad lleva mucho tiempo en la cola de preparados porque siempre hay otros más prioritarios demandando CPU. ¿Cómo consigue finalmente la CPU?
   - El planificador le cede la CPU durante un cuanto cada cierto tiempo, sin cambiar su prioridad.
   - Los procesos más prioritarios pierden prioridad al agotar su cuanto, hasta quedar por debajo de él.
   - Su prioridad aumenta mientras espera y conserva el valor alcanzado el resto de su ejecución.
   - Su prioridad aumenta mientras espera y vuelve a su valor original cuando se le asigna la CPU.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Su prioridad aumenta mientras espera y vuelve a su valor original cuando se le asigna la CPU.</details>

5. En la planificación RR, ¿qué ocurre si se elige un cuanto mayor que cualquier ráfaga de CPU de los procesos?
   - RR se comporta como FCFS, y el tiempo de espera promedio tiende a crecer.
   - RR se comporta como SJF, porque los procesos cortos terminan dentro de su cuanto.
   - El tiempo de espera promedio mejora, porque se reducen los cambios de contexto.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — RR se comporta como FCFS, y el tiempo de espera promedio tiende a crecer.</details>

6. En el planificador de colas multinivel realimentadas que usa el capítulo como ejemplo, ¿por qué los procesos limitados por la E/S pasan la mayor parte del tiempo en las colas de más prioridad?
   - Porque se clasifican al crearlos y se asignan para siempre a la cola más prioritaria.
   - Porque las colas de mayor prioridad les dan un cuanto más grande que a los demás.
   - Porque no agotan el cuanto y, al volver de esperando, entran con la prioridad más alta.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque no agotan el cuanto y, al volver de esperando, entran con la prioridad más alta.</details>

7. Con planificación equitativa ponderada como la de Zircon, 𝐿 = 5 ms y 𝑀 = 1 ms, dos procesos entran en la cola de preparados en el instante 0: A con peso 1 y B con peso 4. ¿Cuál se planifica primero y con qué cuanto?
   - A, con un cuanto de 1 ms.
   - B, con un cuanto de 4 ms.
   - B, con un cuanto de 5 ms.
   - B, con un cuanto de 1,25 ms.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — B, con un cuanto de 4 ms.</details>

### Autoevaluación 5

1. ¿Por qué el tiempo real estricto no es compatible con un sistema operativo de propósito general?
   - Porque no admite planificación con prioridades fijas para los procesos críticos.
   - Porque la memoria virtual y el almacenamiento secundario impiden acotar cuánto tarda cada operación.
   - Porque su núcleo no es expropiable, así que la latencia de asignación es demasiado alta.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque la memoria virtual y el almacenamiento secundario impiden acotar cuánto tarda cada operación.</details>

2. ¿Qué necesita un sistema operativo de propósito general para dar soporte de tiempo real flexible? Marca todas las correctas.
   - Planificación con prioridades, con prioridad fija y máxima para los procesos de tiempo real.
   - Conocer el tiempo máximo que tarda cada una de las funciones del sistema operativo.
   - Baja latencia de asignación, para que el proceso empiece pronto tras ser elegido.
   - Rechazar las tareas cuyas restricciones de tiempo no se puedan garantizar.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 1 — Planificación con prioridades, con prioridad fija y máxima para los procesos de tiempo real.; opción 3 — Baja latencia de asignación, para que el proceso empiece pronto tras ser elegido.</details>

3. ¿Por qué los puntos de expropiación no siempre bastan para conseguir una latencia de asignación baja?
   - Porque obligan a proteger todas las estructuras del núcleo con mecanismos de sincronización.
   - Porque en cada punto se expropia la CPU, haya o no un proceso de mayor prioridad.
   - Porque solo se pueden colocar en lugares seguros, y algunas operaciones largas tienen muy pocos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque solo se pueden colocar en lugares seguros, y algunas operaciones largas tienen muy pocos.</details>

4. En un núcleo completamente expropiable, un proceso L de baja prioridad está modificando una estructura del núcleo cuando lo expropia H, de alta prioridad. H intenta acceder a la misma estructura y se bloquea, mientras otros procesos de más prioridad que L ocupan la CPU. ¿Cómo lo resuelve el protocolo de herencia de la prioridad?
   - H recibe la prioridad de L hasta que la estructura queda libre.
   - La prioridad de L aumenta poco a poco mientras H espera.
   - L recibe la prioridad de H y la conserva desde entonces.
   - L recibe la prioridad de H hasta que libera la estructura.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — L recibe la prioridad de H hasta que libera la estructura.</details>

### Autoevaluación 6

1. ¿Por qué es sencillo el esquema de multiprocesamiento asimétrico?
   - Solo el maestro ejecuta el núcleo, así que sus estructuras no se comparten entre procesadores.
   - Cada procesador tiene su propia cola de preparados, así que no hay que sincronizar su acceso.
   - Todos los procesadores son idénticos, así que cualquier proceso puede ejecutarse en cualquiera.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Solo el maestro ejecuta el núcleo, así que sus estructuras no se comparten entre procesadores.</details>

2. En un sistema SMP con una cola de preparados común, ¿por qué conviene evitar que un proceso migre de un procesador a otro?
   - Porque cada procesador solo puede ejecutar los procesos que ya ha ejecutado antes.
   - Porque cada migración obliga a sincronizar el acceso a la cola de preparados.
   - Porque en el nuevo procesador la caché no tiene sus datos, y el rendimiento cae.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Porque en el nuevo procesador la caché no tiene sus datos, y el rendimiento cae.</details>

3. En un sistema SMP con una cola de preparados por procesador, la CPU 0 se queda sin procesos y toma uno que esperaba en la cola de la CPU 3. ¿Qué mecanismo de balanceo de carga es este?
   - Migración comandada (push migration).
   - Migración solicitada (pull migration).
   - Afinidad al procesador.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Migración solicitada (pull migration).</details>

## Tema 11: Comunicación mediante paso de mensajes

### Autoevaluación 1

1. Un proceso escribe periódicamente en un archivo de registro y otro proceso lee ese archivo para mostrar estadísticas. Ninguno de los dos usa memoria compartida ni paso de mensajes. ¿Cómo se clasifican estos procesos?
   - Independientes, porque no usan ningún mecanismo de comunicación entre procesos.
   - Cooperativos, porque los dos comparten datos a través del archivo.
   - Independientes, porque nunca acceden al archivo al mismo tiempo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Cooperativos, porque los dos comparten datos a través del archivo.</details>

2. Un cálculo que no hace E/S se reparte entre cuatro procesos cooperativos, cada uno con una cuarta parte de los datos. Si el sistema tiene una sola CPU, ¿cuánto antes termina que con un único proceso?
   - No termina antes: con una sola CPU, los cuatro procesos se turnan en ella.
   - Hasta cuatro veces antes, porque cada proceso hace la cuarta parte del trabajo.
   - Algo antes, porque el sistema operativo ejecuta los procesos de forma concurrente.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — No termina antes: con una sola CPU, los cuatro procesos se turnan en ella.</details>

### Autoevaluación 2

1. Varios procesos cliente envían trabajos a un servidor de impresión con send( P, message ), donde P es un puerto creado por el servidor. Si el servidor se reinicia y obtiene un PID distinto, ¿qué hay que cambiar en los clientes?
   - Nada, porque los clientes nombran el puerto y no al proceso servidor.
   - El PID del servidor en cada cliente, porque cada enlace se asocia a dos procesos concretos.
   - El nombre del puerto, porque cada puerto queda ligado al PID del proceso que lo creó.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Nada, porque los clientes nombran el puerto y no al proceso servidor.</details>

2. Los procesos A, B y C comparten una cola de mensajes POSIX. A envía un único mensaje mientras B y C están bloqueados en mq_receive() sobre esa cola. ¿Qué ocurre?
   - B y C reciben cada uno una copia del mensaje.
   - Lo recibe solo uno de los dos, el que escoja el sistema operativo.
   - La llamada falla en los dos, porque no pueden recibir a la vez de la misma cola.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Lo recibe solo uno de los dos, el que escoja el sistema operativo.</details>

3. Un proceso abre una cola de mensajes POSIX con O_RDONLY | O_NONBLOCK y llama a mq_receive() cuando la cola está vacía. ¿Qué ocurre?
   - El proceso queda en estado esperando hasta que llega un mensaje.
   - La llamada devuelve 0, que indica que se ha recibido un mensaje vacío.
   - La llamada devuelve -1 y deja EAGAIN en errno.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — La llamada devuelve -1 y deja EAGAIN en errno.</details>

### Autoevaluación 3

1. Un proceso escribe en una tubería primero los 4 bytes de «HOLA» y después los 5 de «MUNDO». El proceso del otro extremo llama a read() con un búfer de 100 bytes. ¿Qué puede obtener en esa primera lectura?
   - Siempre «HOLA», y «MUNDO» en la siguiente llamada a read().
   - «HOLA» o «HOLAMUNDO», según lo que se haya escrito hasta entonces.
   - Un error, porque el búfer no coincide con el tamaño de los mensajes.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — «HOLA» o «HOLAMUNDO», según lo que se haya escrito hasta entonces.</details>

2. ¿Cómo se clasifica el envío de señales con kill() según las propiedades del paso de mensajes?
   - Comunicación indirecta, porque es el sistema operativo quien entrega la señal.
   - Comunicación directa con mensajes de tamaño variable, porque hay muchas señales distintas.
   - Comunicación directa con mensajes de tamaño fijo, porque cada señal es solo un número.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Comunicación directa con mensajes de tamaño fijo, porque cada señal es solo un número.</details>

3. Un proceso tiene que enviar datos a otro proceso que se ejecuta en otro ordenador de la misma red. ¿Qué mecanismo de los vistos en el capítulo le sirve?
   - Una tubería con nombre, porque cualquier proceso con permisos puede abrirla.
   - Una cola de mensajes POSIX con un nombre que conozcan ambos.
   - Un socket de dominio UNIX, porque los sockets se diseñaron para la red.
   - Un socket de la familia AF_INET, que usa los protocolos TCP/IP.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Un socket de la familia AF_INET, que usa los protocolos TCP/IP.</details>

## Tema 12: Memoria compartida

### Autoevaluación 1

1. ¿Quién determina cómo se organizan los datos dentro de una región de memoria compartida?
   - El sistema operativo, igual que fija el formato de los mensajes en el paso de mensajes.
   - Los procesos que se comunican, que deben ponerse de acuerdo de antemano.
   - La llamada a mmap(), que la reparte según los permisos PROT_READ y PROT_WRITE.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Los procesos que se comunican, que deben ponerse de acuerdo de antemano.</details>

2. Un proceso reserva una región con mmap() y MAP_ANONYMOUS | MAP_PRIVATE, sin escribir nada en ella. Después crea un hijo con fork() y el hijo escribe 42 al principio de la región. ¿Qué lee el padre en esa posición?
   - 42, porque el hijo hereda la región de memoria del padre.
   - Nada, porque el hijo no puede acceder a una región privada del padre.
   - 0, porque el hijo escribe en su propia copia de la región.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — 0, porque el hijo escribe en su propia copia de la región.</details>

3. Dos programas lanzados por separado desde terminales distintas necesitan compartir memoria en un sistema POSIX. ¿Qué deben hacer?
   - Abrir con shm_open() un objeto con el mismo nombre y mapearlo con mmap().
   - Llamar los dos a mmap() con MAP_ANONYMOUS | MAP_SHARED y el mismo tamaño.
   - Que uno reserve memoria anónima con MAP_SHARED y el otro la herede con fork().
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Abrir con shm_open() un objeto con el mismo nombre y mapearlo con mmap().</details>

4. En el ejemplo de este capítulo, ¿qué ocurriría si el padre no llamara a sem_wait() antes de leer value?
   - Mostraría los mismos valores, porque la memoria compartida ya hace visibles las escrituras del hijo.
   - Se bloquearía al leer value hasta que el hijo escribiera, como mq_receive() con la cola vacía.
   - Podría leer value antes de que el hijo hiciera el x2 y mostrar valores repetidos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Podría leer value antes de que el hijo hiciera el x2 y mostrar valores repetidos.</details>

## Tema 13: Hilos

### Autoevaluación 1

1. ¿Cuál de estos recursos no tiene cada hilo por separado, sino que lo comparte con los demás hilos de su proceso?
   - La pila.
   - El contador de programa.
   - El montón.
   - Los valores de los registros de la CPU.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — El montón.</details>

2. Uno de los cuatro hilos de un proceso intenta acceder a una zona de memoria para la que no tiene permiso. ¿Qué ocurre, por lo general?
   - El sistema operativo detiene el proceso completo, con todos sus hilos.
   - Solo termina el hilo que ha causado el error, y los demás siguen ejecutándose.
   - El hilo se bloquea hasta que otro hilo libere esa zona de memoria.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — El sistema operativo detiene el proceso completo, con todos sus hilos.</details>

3. En un sistema con hilos a nivel de núcleo, ¿qué escoge el planificador de la CPU y dónde se guardan los registros de lo que saca de la CPU?
   - Escoge un proceso y guarda sus registros en el PCB.
   - Escoge un hilo, de cualquier proceso, y guarda sus registros en el TCB.
   - Escoge un proceso y la librería de hilos guarda los registros en el espacio de usuario.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Escoge un hilo, de cualquier proceso, y guarda sus registros en el TCB.</details>

4. Un servidor atiende peticiones de muchos clientes, y se quiere que un fallo grave al procesar una de ellas no afecte a las demás. ¿Qué diseño es el más adecuado?
   - Un hilo por petición, porque los hilos son más económicos de crear.
   - Un único hilo con comunicaciones asíncronas, porque así nunca se bloquea.
   - Un proceso por petición, porque cada uno tiene su propio espacio de direcciones.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Un proceso por petición, porque cada uno tiene su propio espacio de direcciones.</details>

### Autoevaluación 2

1. Un programa usa una librería de hilos del modelo muchos a uno en un sistema con 4 CPU. Uno de sus hilos invoca directamente la llamada al sistema read() y tiene que esperar a que lleguen los datos. ¿Qué ocurre con los demás hilos del proceso?
   - Siguen ejecutándose en las otras CPU mientras ese hilo espera.
   - La librería de hilos asigna otro hilo de usuario al hilo de núcleo del proceso.
   - Ninguno puede ejecutarse hasta que la lectura termine.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Ninguno puede ejecutarse hasta que la lectura termine.</details>

2. ¿Qué problema resuelve la activación del planificador en el modelo muchos a muchos?
   - Permite que los hilos de usuario de un proceso se ejecuten en paralelo en varias CPU.
   - Evita que una llamada al sistema bloqueante deje sin hilos de núcleo a los hilos de usuario.
   - Abarata la creación de hilos de usuario, que pasan a crearse directamente en el núcleo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Evita que una llamada al sistema bloqueante deje sin hilos de núcleo a los hilos de usuario.</details>

3. ¿Por qué la mayor parte de los sistemas operativos actuales han optado por el modelo uno a uno en lugar del muchos a muchos?
   - Porque coordinar dos planificadores es complejo y crear hilos de núcleo se ha abaratado.
   - Porque el modelo muchos a muchos no aprovecha los sistemas multiprocesador.
   - Porque en el modelo uno a uno crear hilos es, por diseño, más barato que en los demás.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Porque coordinar dos planificadores es complejo y crear hilos de núcleo se ha abaratado.</details>

### Autoevaluación 3

1. Un objeto std::jthread se destruye al salir de su ámbito sin que se haya llamado ni a join() ni a detach(). ¿Qué ocurre?
   - El programa termina abruptamente con std::terminate().
   - El destructor pide la cancelación del hilo y espera a que termine.
   - El hilo queda separado y sigue ejecutándose por su cuenta.
   - El hilo termina inmediatamente, esté en la instrucción que esté.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — El destructor pide la cancelación del hilo y espera a que termine.</details>

2. Un hilo de POSIX Threads ejecuta un bucle largo que solo hace cálculos, sin llamar a ninguna función del sistema. Otro hilo invoca pthread_cancel() sobre él, sin haber cambiado el tipo de cancelación. ¿Cuándo termina el hilo?
   - Inmediatamente, en la instrucción que esté ejecutando.
   - Al empezar la siguiente iteración del bucle.
   - Cuando llegue a un punto de cancelación, que puede no haber hasta que acabe el bucle.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Cuando llegue a un punto de cancelación, que puede no haber hasta que acabe el bucle.</details>

3. En el ejemplo del factorial, main() llama a request_stop() sobre los dos hilos y a continuación quiere leer thread1_result. ¿Qué falta antes de leerlo?
   - Nada, porque request_stop() no retorna hasta que el hilo ha terminado.
   - Esperar a que el hilo termine, con join().
   - Llamar a detach(), para que el sistema libere los recursos del hilo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Esperar a que el hilo termine, con join().</details>

4. Un programa crea hilos con pthread_create() y nunca llama ni a pthread_join() ni a pthread_detach(). ¿Qué ocurre con cada hilo cuando termina?
   - El sistema libera todos sus recursos en cuanto retorna de su función principal.
   - Queda bloqueado hasta que otro hilo lo espere.
   - Sus recursos siguen retenidos hasta que termina el proceso.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Sus recursos siguen retenidos hasta que termina el proceso.</details>

### Autoevaluación 4

1. Un programa con varios hilos llama a fork(), y el hijo reserva memoria con malloc() antes de llamar a exec(). A veces el hijo se queda bloqueado para siempre. ¿Por qué?
   - Porque malloc() no es segura en hilos y en el hijo varios hilos la usan a la vez.
   - Porque el hijo heredó adquirido el mutex interno de malloc(), y el hilo que lo adquirió no existe en él.
   - Porque fork() solo duplica la pila del hilo que lo llama, y el montón no se copia al hijo.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque el hijo heredó adquirido el mutex interno de malloc(), y el hilo que lo adquirió no existe en él.</details>

2. Un proceso multihilo no bloquea ninguna señal. Uno de sus hilos divide un entero por cero y, al mismo tiempo, el usuario pulsa Ctrl+C. ¿Qué hilo recibe cada señal?
   - El hilo principal recibe ambas, porque es el que representa al proceso.
   - Ambas se entregan a todos los hilos del proceso.
   - SIGFPE va al hilo que dividió por cero, y SIGINT a cualquiera de los hilos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — SIGFPE va al hilo que dividió por cero, y SIGINT a cualquiera de los hilos.</details>

3. Un programa quiere que solo un hilo dedicado atienda SIGINT y SIGTERM, usando sigwait(). ¿Dónde conviene bloquear esas señales para el resto de los hilos?
   - Al principio de la función principal de cada hilo, con pthread_sigmask().
   - En main(), antes de crear ningún hilo.
   - En main(), con sigprocmask(), después de crear todos los hilos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — En main(), antes de crear ningún hilo.</details>

## Tema 14: Sincronización

### Autoevaluación 1

1. Con count = 5, el productor ejecuta ++count y el consumidor --count al mismo tiempo. ¿Qué valores puede tener count al terminar ambos?
   - Solo 5, porque el incremento y el decremento se anulan.
   - 4 o 6, porque las dos sentencias siempre se pisan.
   - 4, 5 o 6, según cómo se entrelacen las dos sentencias.
   - Cualquier valor entre 3 y 7, porque el resultado es impredecible.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — 4, 5 o 6, según cómo se entrelacen las dos sentencias.</details>

2. Supón que back() y pop_back() fueran, cada una por separado, indivisibles. ¿Podrían dos consumidores ejecutar a la vez item = shared_vector.back(); seguido de shared_vector.pop_back(); sin problemas?
   - Sí, porque ninguna de las dos operaciones puede interrumpirse a la mitad.
   - No, porque ambos pueden obtener el mismo elemento antes de que alguno lo extraiga.
   - Sí, siempre que el vector no tenga que cambiar de tamaño durante la operación.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — No, porque ambos pueden obtener el mismo elemento antes de que alguno lo extraiga.</details>

3. Varios hilos usan el mismo std::vector, sin ningún mecanismo de sincronización. ¿En qué casos lo permite el estándar de C++? Marca todas las correctas.
   - Un hilo hace push_back() mientras los demás solo leen.
   - Todos los hilos solo leen el vector.
   - Cada hilo hace push_back() de un elemento distinto.
   - Cada hilo modifica un elemento distinto, que ya estaba en el vector.
   
      <details><summary>Mostrar respuesta</summary><details><summary>Mostrar respuesta</summary>**Respuestas correctas:** opción 2 — Todos los hilos solo leen el vector.; opción 4 — Cada hilo modifica un elemento distinto, que ya estaba en el vector.</details>

### Autoevaluación 2

1. ¿Cuál de estos accesos necesita estar dentro de una sección crítica?
   - Un hilo incrementa una variable local de su función.
   - Varios hilos leen una tabla global que nadie modifica después de crearla.
   - Un hilo incrementa con fetch_add() una variable global de tipo std::atomic<int>.
   - Un hilo lee un contador global que otro hilo incrementa.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 4 — Un hilo lee un contador global que otro hilo incrementa.</details>

2. Dos hilos protegen sus accesos a shared_vector con el mismo mecanismo de exclusión mutua. Un tercer hilo accede sin usarlo, porque solo hace una escritura rápida. ¿Qué ocurre?
   - Solo el tercer hilo corre el riesgo de ver datos inconsistentes.
   - Nada, porque los otros dos hilos están protegidos y el tercero nunca coincide con ellos.
   - Hay una condición de carrera, por mucho cuidado que tengan los otros dos.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Hay una condición de carrera, por mucho cuidado que tengan los otros dos.</details>

3. ¿Por qué en el espacio de usuario la espera a que se cumpla una condición debe ser bloqueante y no activa?
   - Porque la espera activa no funciona en sistemas multiprocesador.
   - Porque no se sabe cuánto va a durar, y mientras tanto se gasta CPU sin hacer trabajo útil.
   - Porque el sistema operativo no permite que un hilo itere sin hacer llamadas al sistema.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque no se sabe cuánto va a durar, y mientras tanto se gasta CPU sin hacer trabajo útil.</details>

### Autoevaluación 3

1. ¿Por qué bloquear las interrupciones no sirve para garantizar la exclusión mutua en un sistema multiprocesador?
   - Porque bloquearlas no impide que el sistema operativo saque al hilo de la CPU.
   - Porque los hilos de las otras CPU siguen ejecutándose y pueden entrar en su sección crítica.
   - Porque las instrucciones de la sección crítica se ejecutarían más despacio.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque los hilos de las otras CPU siguen ejecutándose y pueden entrar en su sección crítica.</details>

2. Se declara una variable std::atomic<Data>, siendo Data una estructura de 32 bytes, y su is_lock_free() devuelve false. ¿Qué implica?
   - Que la variable no se puede usar de forma segura desde varios hilos.
   - Que cada operación se divide en varias instrucciones atómicas, una por palabra.
   - Que es segura, pero por dentro usa un mutex en lugar de instrucciones atómicas.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Que es segura, pero por dentro usa un mutex en lugar de instrucciones atómicas.</details>

### Autoevaluación 4

1. Un semáforo inicializado a 3 controla el acceso a una sección crítica. ¿Qué garantiza?
   - Que como mucho 3 hilos ejecutan la sección crítica al mismo tiempo.
   - Que hay exclusión mutua entre los 3 hilos que ejecutan la sección crítica.
   - Que cada hilo puede llamar a acquire() 3 veces antes de quedarse esperando.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Que como mucho 3 hilos ejecutan la sección crítica al mismo tiempo.</details>

2. En la solución con semáforos del productor-consumidor, el productor llama a mutex.acquire() antes que a empty_count.acquire(). ¿Qué ocurre cuando el vector está lleno?
   - El productor espera un poco más, hasta que el consumidor extrae un elemento.
   - El consumidor despierta al productor al llamar a empty_count.release().
   - El productor y el consumidor quedan bloqueados para siempre.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — El productor y el consumidor quedan bloqueados para siempre.</details>

3. ¿Por qué el consumidor llama a consume_item() después de mutex.release() y no dentro de la sección crítica?
   - Porque, dentro de la sección crítica, el resultado del programa sería incorrecto.
   - Porque no toca datos compartidos, y retener mutex haría esperar al productor sin motivo.
   - Porque consume_item() podría llamar a fill_count.acquire() y quedarse bloqueado. Incorrecto
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque no toca datos compartidos, y retener mutex haría esperar al productor sin motivo.</details>

### Autoevaluación 5

1. ¿Por qué un mutex por sí solo no sirve para que el productor avise al consumidor de que ha dejado un elemento?
   - Porque un mutex solo se puede usar entre hilos del mismo proceso.
   - Porque solo puede liberarlo el hilo que lo adquirió, no otro hilo que quiera avisar.
   - Porque el hilo que espera para adquirirlo hace espera activa y no se duerme.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 2 — Porque solo puede liberarlo el hilo que lo adquirió, no otro hilo que quiera avisar.</details>

2. ¿En qué situación es preferible un spinlock a un mutex que bloquea al hilo?
   - En un sistema monoprocesador, porque solo se ejecuta un hilo cada vez.
   - Cuando la sección crítica es larga, para que el hilo que espera no pierda la CPU.
   - En un sistema multiprocesador, cuando la sección crítica es muy corta.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — En un sistema multiprocesador, cuando la sección crítica es muy corta.</details>

3. ¿Por qué el productor comprueba count == VECTOR_SIZE en un while alrededor de wait(), y no en un if?
   - Porque el hilo puede salir de wait() sin que la condición se cumpla.
   - Porque wait() no vuelve a adquirir el mutex, y hay que comprobar la condición tras adquirirlo.
   - Porque con un if el hilo haría espera activa.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 1 — Porque el hilo puede salir de wait() sin que la condición se cumpla.</details>

4. ¿Qué ocurre con mutex mientras el productor está dormido dentro de no_full.wait( lock )?
   - Sigue adquirido por el productor, para que nadie cambie count mientras espera.
   - Queda liberado, y el productor sigue sin él al retornar de wait().
   - Queda liberado mientras duerme, y el productor lo vuelve a adquirir antes de retornar.
   
      <details><summary>Mostrar respuesta</summary>**Respuesta correcta:** opción 3 — Queda liberado mientras duerme, y el productor lo vuelve a adquirir antes de retornar.</details>