# Banco de preguntas de Sistemas Operativos

Autoevaluaciones de los temas 1–14 de los apuntes (se excluye el tema 3, Historia) y preguntas del PDF adjunto **Preguntas_ssoo.pdf**.

✅ indica la respuesta correcta que marca el sitio o, en la sección del PDF, la opción en negrita. En las preguntas de los apuntes he abreviado la redacción de las opciones conservando su sentido. Las del PDF se incluyen como texto extraído, seguidas de una clave. Las preguntas sin opciones o sin solución visible se indican en la clave.

**Recuento:** apuntes: 154 preguntas. PDF: 54 entradas/preguntas.

## Apuntes

### Tema 1 — Definiciones
Fuente: [Tema 1](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/introduccion/definiciones/)

**Autoevaluación 1**

1. Microkernel con sistema de archivos fuera del núcleo y definición «programa que se ejecuta continuamente»: ¿qué conclusión? a) Parte del SO porque es necesario; b) parte del núcleo por ser microkernel; c) ✅ queda fuera del SO según esa definición.
2. ¿Por qué la perspectiva comercial no define con precisión el SO? a) ✅ Lo incluido varía mucho entre sistemas; b) excluye servicios fuera del núcleo; c) lo deciden los tribunales.
3. Funciones del SO desde la perspectiva del sistema informático (marca todas): a) ✅ gestionar/asignar recursos; b) ofrecer GUI o CLI; c) ✅ controlar programas y acceso a E/S; d) hacer directamente el trabajo útil para usuarios.
4. ¿Qué prioriza el SO de un mainframe multiusuario? a) facilidad de uso; b) ✅ aprovechamiento eficiente de recursos compartidos; c) mínima interacción.
5. ¿Qué comparten los SO de escritorio, mainframe y empotrados? a) interfaz; b) forma exacta de repartir memoria/CPU; c) objetivos de diseño; d) ✅ funciones desde la perspectiva del sistema informático.

### Tema 2 — Tipos de sistemas operativos
Fuente: [Tema 2](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/introduccion/tipos-de-sistemas-operativos/)

**Autoevaluación 1**

1. Aporte del monitor a los primeros mainframes: a) ejecutar otro programa durante E/S; b) ✅ procesar lotes de programas sin operador; c) interacción directa con programadores.
2. Multiprogramación: A pide E/S, B usa CPU y termina la E/S de A. ¿Qué ocurre? a) A interrumpe a B; b) recupera CPU al agotarse el cuanto; c) vuelve a cola de disco; d) ✅ espera a que B termine o pida E/S.
3. ¿Qué tarea no necesitaba el SO multiprogramado clásico? a) planificación de trabajos; b) ✅ reparto de CPU entre usuarios mediante cuantos; c) planificación de CPU; d) gestión de memoria.
4. ¿Qué añade el tiempo compartido? a) ✅ cambiar de trabajo al agotarse la ventana de tiempo; b) cambiar al pedir E/S; c) mantener varios trabajos en memoria.
5. ¿Por qué hoy se prefiere «multitarea» a «tiempo compartido»? a) ya no hay multiprogramación; b) solo hay un usuario; c) ✅ la CPU se reparte entre trabajos, no solo entre usuarios.

**Autoevaluación 2**

6. Objetivo común de escritorio y mano, distinto de mainframe: a) uso eficiente del hardware; b) duración de batería; c) ✅ facilidad de uso; d) fiabilidad por años.
7. ¿Por qué los primeros SO de escritorio no tenían permisos? a) ✅ eran para un solo usuario; b) no se conocía la técnica; c) el hardware no permitía disco.
8. Smartphone con ocho núcleos que comparten bus/reloj: a) ✅ multiprocesador; b) distribuido; c) asimétrico por tener varios núcleos; d) monoprocesador por estar en un chip.
9. ¿Por qué N CPU no dan necesariamente N veces más rendimiento? a) velocidad de cada una baja a 1/N; b) ✅ costes de sincronización/coordinación; c) solo se usa una CPU; d) memoria pasa a ser de solo lectura.
10. ¿Qué caracteriza SMP? a) un maestro ejecuta el núcleo; b) ✅ CPU equivalentes pueden ejecutar el núcleo; c) memoria privada por CPU; d) solo una CPU ejecuta usuario.

**Autoevaluación 3**

11. Diferencia distribuido/multiprocesador: a) más procesadores; b) ✅ cada ordenador tiene memoria propia y comunica por red; c) procesadores comparten bus/reloj.
12. ¿Por qué P2P sirve para distribuir archivos grandes? a) potencia de cálculo; b) memoria común; c) ✅ reparto de carga entre nodos.
13. ¿Qué aporta failover en clúster? a) elimina redundancia; b) ✅ disponibilidad si falla un nodo; c) memoria física compartida; d) elimina comunicación.
14. Carpeta remota visible pero el equipo sigue autónomo: a) distribuido por transparencia; b) ✅ SO de red; c) multiprocesador; d) no interviene el SO.

**Autoevaluación 4**

15. ¿Qué hace al ABS de tiempo real estricto? a) CPU potente; b) prioridad superior; c) ✅ plazo que debe cumplirse siempre; d) mucho rendimiento.
16. ¿Por qué se evita memoria virtual en tiempo real estricto? a) ✅ puede introducir retrasos no acotables; b) reduce rendimiento medio; c) solo funciona en sistemas pequeños.
17. Vídeo a 30 fotogramas/s con alguna pérdida ocasional: a) estricto; b) ✅ flexible, se toleran algunos incumplimientos; c) no es tiempo real.

### Tema 4 — Componentes del sistema
Fuente: [Tema 4](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/organizacion/componentes-del-sistema/)

**Autoevaluación 1**

1. Dos usuarios ejecutan el mismo editor: ¿cuántos procesos? a) uno por compartir ejecutable; b) ✅ dos, con estado/contador propios; c) dos archivos distintos en disco.
2. Proceso necesita más memoria durante su ejecución: a) no puede, todo se asigna al inicio; b) solo cuando otro termina; c) ✅ puede pedirla mientras corre.
3. ¿Por qué hace falta gestión de memoria? a) CPU no accede directamente; b) ✅ varios programas deben compartir memoria; c) es permanente.
4. Para procesar datos de un USB, ¿dónde deben estar? a) controlador; b) caché únicamente; c) ✅ primero en memoria principal; d) solo memoria virtual.

**Autoevaluación 2**

5. Muestras de sonido llegan en bloques porque: a) ✅ se acumulan en búfer temporal; b) se guarda copia para reutilizar; c) se encolan como impresiones.
6. Varias aplicaciones imprimen y no esperan: a) caching; b) ✅ spooling, cola de trabajos; c) buffering de una transferencia.
7. ¿Quién conoce peculiaridades de una tarjeta de sonido? a) aplicación; b) interfaz genérica; c) ✅ controlador; d) planificador.
8. En UNIX, sin ioctl, ¿qué operaciones caben con open/read/write/close? (marca todas): a) ✅ leer puerto serie; b) cambiar velocidad/paridad; c) ✅ leer CD/DVD como dispositivo; d) expulsar bandeja.

**Autoevaluación 3**

9. ¿Por qué almacenamiento secundario? (marca todas): a) ✅ memoria principal es pequeña; b) ✅ memoria principal es volátil; c) CPU no accede directamente a memoria principal; d) memoria principal solo guarda programas.
10. ¿A quién incumbe la codificación JPEG? a) sistema de archivos; b) ✅ aplicación, el SO ve bytes; c) controlador.
11. ¿Quién ordena solicitudes al disco? a) gestión de memoria; b) procesos; c) ✅ almacenamiento secundario; d) compilador.
12. ¿Qué protege el temporizador? a) ✅ impide retener CPU indefinidamente; b) protege archivos; c) conserva datos apagado.
13. ¿Por qué la protección no basta contra DoS? a) permisos solo en archivos; b) ✅ protección controla accesos legítimos, seguridad defiende de ataques; c) temporizador no funciona en usuario.

### Tema 5 — Servicios del sistema
Fuente: [Tema 5](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/organizacion/servicios-del-sistema/)

**Autoevaluación 1**

1. ¿Por qué una aplicación no controla directamente la impresora? a) planificador asigna dispositivos; b) ✅ mediación del SO por eficiencia/protección; c) solo la shell puede pedir E/S.
2. Cobrar CPU y limitar disco por usuario: a) asignación; b) protección; c) ✅ monitorización.
3. Impedir que un usuario lea archivo ajeno: a) ✅ protección; b) seguridad externa; c) manipulación de archivos.
4. GUI/CLI es servicio y no componente básico porque: a) siempre está fuera del núcleo; b) ✅ varía entre sistemas/usuarios; c) es un compilador.
5. Interfaz por lotes (marca todas): a) ✅ comandos en archivos ejecutados después; b) solo sistemas antiguos no interactivos; c) ✅ shell UNIX tiene scripts; d) comandos se ejecutan conforme se escriben.

### Tema 6 — Interfaz de programación de aplicaciones
Fuente: [Tema 6](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/organizacion/interfaz-de-programacion-de-aplicaciones/)

**Autoevaluación 1**

1. mkstemp() POSIX.1-2008 no declarada por compilador: a) enlazar otra biblioteca; b) ✅ definir _POSIX_C_SOURCE=200809L antes de includes; c) es extensión propietaria.
2. Función exclusiva GNU: a) cualquier POSIX; b) cualquier revisión reciente POSIX; c) ✅ sistemas que implementan esa extensión, como GNU/Linux.
3. Relación C estándar y biblioteca del sistema en POSIX: a) ✅ C estándar es subconjunto de biblioteca del sistema; b) siempre separadas; c) sistema es subconjunto de C estándar.

**Autoevaluación 2**

4. ¿Por qué no invocar núcleo como función normal? a) lenguaje distinto; b) sería más lento; c) ✅ dirección desconocida y código protegido.
5. Igual número de syscall en dos SO x86-64: a) siempre misma operación, número de arquitectura; b) ✅ depende de numeración de cada SO; c) mismo nombre de función asegura igual número.
6. Linux syscall con ocho parámetros: a) ✅ pasar puntero a estructura; b) seis registros y dos pila; c) dividir siempre en dos syscalls.
7. Métodos de argumentos (marca correctas): a) ✅ registros eficientes pero limitados; b) pila también limitada como registros; c) ✅ tabla en memoria usa puntero y permite muchos; d) tabla evita validar.

**Autoevaluación 3**

8. Función de biblioteca del sistema vs syscall: a) corre en núcleo; b) ✅ se invoca como función normal desde el proceso; c) cada función es una traducción literal.
9. Python Windows open(): a) llamada directa al núcleo; b) CreateFile dentro del núcleo; c) ✅ biblioteca estándar → CreateFile de biblioteca del sistema → syscall.
10. fprintf() en flujo: a) ✅ biblioteca estándar puede guardar en búfer; b) SO conserva el búfer del flujo; c) siempre escribe de inmediato.
11. Crear archivo POSIX con permisos concretos: a) ✅ open(); b) fopen() ofrece permisos POSIX; c) CreateFile es POSIX.
12. Código que se ejecuta antes de main() y recoge su retorno: a) shell; b) ✅ biblioteca de tiempo de ejecución; c) núcleo salta directamente; d) compilador durante ejecución.

### Tema 7 — Operación del sistema operativo
Fuente: [Tema 7](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/organizacion/operacion-del-sistema-operativo/)

**Autoevaluación 1**

1. Proceso pide leer archivo: ¿cómo entra el núcleo? a) vigilancia continua; b) llamada directa a función de núcleo; c) interrupción del disco; d) ✅ instrucción provoca excepción.
2. ¿Quién cambia CPU a modo privilegiado? a) proceso; b) ✅ hardware durante excepción; c) núcleo tras código usuario; d) cargador.
3. Instrucción para solicitar syscall: a) instrucción privilegiada prohibida; b) ✅ instrucción que provoca excepción; c) interrupción de dispositivo; d) salto directo al núcleo.
4. Usuario ejecuta mtc0 privilegiada en MIPS: a) se ejecuta normal; b) proceso se cambia a kernel; c) ✅ excepción y SO suele terminar programa; d) firmware reinicia.
5. Niveles habituales x86: a) kernel 3/usuario 0; b) ✅ kernel 0, usuario 3; c) kernel 1/usuario 2; d) mismo nivel.

**Autoevaluación 2**

6. Dos procesos leen la misma dirección virtual: a) misma dirección física; b) SO traduce cada acceso; c) ✅ MMU traduce según espacio de cada proceso; d) segundo obtiene excepción.
7. ¿Qué detiene bucle infinito? a) controlador; b) ✅ interrupción periódica del temporizador; c) syscall voluntaria.
8. Núcleo invitado hace E/S: a) accede a disco físico; b) anfitrión termina VM; c) ✅ hipervisor intercepta/simula; d) pasa a proceso usuario.
9. ¿Por qué puede usar hardware virtual? a) invitado controla dispositivos físicos; b) ✅ anfitrión/hipervisor intercepta y emula; c) VM no ejecuta E/S.

**Autoevaluación 3**

10. Bootstrap en ROM/Flash porque: a) más rápida que RAM; b) solo desde allí modo privilegiado; c) ✅ RAM no tiene contenido válido al arrancar; d) guarda FS.
11. Primer bloque MBR contiene: a) ✅ código para iniciar/cargar resto del gestor; b) núcleo completo; c) init; d) tabla de páginas.
12. ¿Por qué init empieza primero? a) firmware lo ejecuta; b) gestor lo ejecuta; c) ✅ planificador lo elige, único proceso; d) temporizador lo arranca.
13. getty/login: a) getty autentica, login muestra terminal; b) ✅ getty recibe usuario y se reemplaza por login, que pide contraseña; c) init pide clave; d) shell autentica.

### Tema 8 — Sistemas operativos por su estructura
Fuente: [Tema 8](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/organizacion/sistemas-operativos-por-su-estructura/)

**Autoevaluación 1**

1. OS/2 en capas: clasificación según función en núcleo: a) microkernel por capas; b) híbrido; c) ✅ monolítico, casi todo en modo privilegiado.
2. ¿Por qué MS-DOS no protegía procesos? a) no había archivos; b) ✅ Intel 8086 no tenía modo dual; c) no había programas de sistema.
3. Dependencia circular entre capas: a) uno por debajo; b) permitir llamada superior excepcional; c) ✅ misma capa.
4. Menor eficiencia que estructura sencilla: a) mensajes entre capas; b) ✅ cada capa transforma argumentos/transfiere datos; c) niveles de privilegio separados.

**Autoevaluación 2**

5. MINIX 3 open(): ¿quién abre el archivo? a) núcleo monolítico; b) biblioteca accede disco en usuario; c) ✅ servidor de archivos recibe mensaje.
6. Ventajas de microkernel (marca todas): a) ✅ añadir servicios sin cambiar núcleo; b) ✅ pequeño y portable; c) ✅ servicio fallido aislable/reiniciable; d) más rápido que llamada directa; e) error del núcleo nunca tumba sistema.
7. Windows NT 4 movió servicios al núcleo para: a) aislamiento; b) ✅ mejorar rendimiento, sobre todo gráficos; c) hacerlo microkernel pequeño.
8. Drivers de usuario en MINIX 3 acceden al hardware: a) directamente sin límites; b) ✅ mediación del núcleo mediante permisos/interrupciones/mensajes; c) solo con funciones de aplicación.

**Autoevaluación 3**

9. Módulo necesita gestor de memoria: a) solo si está debajo; b) mensajes; c) datos internos; d) ✅ llamar a interfaz.
10. Eficiencia, de mayor a menor: a) microkernel, modular, sencillo; b) ✅ sencillo, modular, microkernel; c) modular, sencillo, microkernel; d) sencillo, microkernel, modular.
11. Driver con error: a) ✅ Linux puede caer; MINIX 3 puede aislar el proceso; b) ambos solo driver; c) ambos núcleo; d) Linux siempre lo reinicia.

### Tema 9 — Procesos
Fuente: [Tema 9](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/procesos/procesos/)

**Autoevaluación 1**

1. Dos usuarios abren mismo editor: ¿qué comparten? a) pila; b) contador; c) ✅ segmento de código; d) montón.
2. Global grande sin inicializar: a) pila; b) montón; c) ✅ BSS, el ejecutable guarda tamaño; d) bytes inicializados en ejecutable.
3. Termina E/S de disco: a) esperando→ejecución directa; b) ✅ esperando→preparado; c) preparado→terminado; d) ejecución→nuevo.
4. Dónde está contador de programa mientras corre: a) PCB solamente; b) ✅ registro CPU; c) pila; d) ejecutable.
5. ¿Qué no guarda PCB? a) estado; b) registros al cambiar contexto; c) memoria; d) ✅ valores de variables locales como tales.

**Autoevaluación 2**

6. Temporizador expropia proceso que puede continuar: a) cola temporizador; b) espera; c) ✅ preparados; d) trabajos en disco.
7. ¿Por qué no hay planificador de medio plazo en SO modernos? a) nunca falta RAM; b) programas bajo demanda; c) ✅ memoria virtual mueve partes al disco sin suspender todo proceso; d) planificador corto plazo saca procesos de RAM.
8. Se duplican cambios de contexto: a) aumenta tiempo útil; b) no cambia, hardware gratis; c) ✅ disminuye tiempo de ejecución útil; d) desaparece planificación.
9. Banco de registros abarata cambio porque: a) ya no conserva registros; b) ✅ cambia juego activo sin copiar al PCB; c) copia a disco.

**Autoevaluación 3**

10. fork(); hijo cambia x de 10 a 20; padre espera. ¿Qué imprime padre? a) 20; b) ✅ 10, copia independiente; c) 10 o 20 según orden.
11. ¿Qué hereda hijo POSIX fork()? (marca todas): a) ✅ archivos abiertos/stdout; b) mismo PID; c) ✅ entorno; d) mismo retorno que padre.
12. Código después de execl(): a) al terminar el programa nuevo; b) tras cargarlo; c) ✅ solo si execl falla.
13. ¿Por qué hijo debe usar _exit() y no exit()? a) exit termina padre; b) no devuelve estado; c) evita zombis; d) ✅ evita repetir cierres/destructores sobre recursos compartidos.
14. Servidor nunca llama wait()/waitpid(): a) init adopta de inmediato; b) ✅ hijos terminados quedan zombis hasta recoger estado; c) SO los elimina; d) siguen ejecutándose.
15. ls devuelve estado 2, execl fallaría con 127: a) execl no encontró ls; b) error previo del hijo; c) ✅ ls se ejecutó y falló.

### Tema 10 — Planificación de la CPU
Fuente: [Tema 10](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/procesos/planificacion-de-la-cpu/)

**Autoevaluación 1**

1. ¿Cuándo planifica sistema cooperativo? (marca todas): a) ✅ proceso espera hijo; b) llega temporizador; c) ✅ proceso termina; d) acaba E/S de otro proceso.
2. Proceso preparado debería expropiar durante syscall: a) abortar y repetir; b) ✅ posponer cambio hasta llamada termina/se bloquea; c) cambiar inmediatamente; d) ignorar hasta otro temporizador.
3. Latencia de asignación: a) entrada en preparados hasta CPU; b) invocación de planificador hasta decisión; c) ✅ elección de proceso hasta que asignador le entrega CPU.

**Autoevaluación 2**

4. Servidor videojuego que reacciona a jugadores: a) tasa de procesamiento; b) ✅ tiempo de respuesta; c) tiempo de ejecución.
5. Espera 5 ms, CPU 3, disco 10, espera 2, CPU 4: tiempo de espera: a) 17; b) 24; c) 5; d) ✅ 7 ms.
6. A: 50 ms casi siempre; B: media 30 pero a veces 400. Preferible: a) ✅ A por predecible; b) B por media; c) ninguno, usar throughput.

**Autoevaluación 3**

7. A limitado por E/S y B por CPU, ambos listos: a) B para aprovechar CPU; b) A limitado por CPU; c) ✅ A por E/S y respuesta/dispositivos; d) B por pocas ráfagas.
8. Efecto convoy: a) procesos CPU esperan E/S; b) ✅ procesos E/S se acumulan listos mientras dispositivos quedan ociosos; c) disco atiende fuera de orden.

**Autoevaluación 4**

9. P1=8, P2=4, P3=2 ms, SJF: a) ✅ 2,67 ms; b) 6,67; c) 7,33.
10. RR, P1 termina a t=10 ms: a) ✅ termina su ráfaga antes de otra vuelta; b) ejecuta continuamente hasta terminar todo; c) cuanto le da prioridad máxima.
11. SRTF, actual 4 ms restantes y llega otro de 5: a) expropia por antigüedad; b) ✅ actual continúa; c) nuevo siempre va primero.
12. Aging: a) baja prioridad al esperar; b) ✅ la sube mientras espera y restaura al ejecutarse; c) reinicia proceso.
13. RR con cuanto superior a todas las ráfagas: a) ✅ equivale a FCFS; b) SJF; c) cambia por instrucción.
14. MLFQ, proceso E/S no agota cuanto: a) baja al fondo; b) ✅ vuelve a prioridad alta; c) se elimina.
15. Planificación ponderada A=1, B=4: a) A recibe cuatro veces; b) ✅ B recibe porción proporcional mayor; c) igual.

**Autoevaluación 5**

16. Tiempo real estricto y SO general: a) prioridades fijas incompatibles; b) ✅ VM/almacenamiento impiden acotar todas las operaciones; c) núcleo no expropiable.
17. Tiempo real flexible (marca todas): a) ✅ prioridades; b) ✅ baja latencia de asignación; c) quitar interrupciones; d) cuanto ilimitado.
18. ¿Por qué limitar puntos de expropiación del núcleo? a) usuario no puede syscall; b) ✅ mantener secciones críticas consistentes; c) desactivar temporizador.
19. H alta prioridad espera mutex de L baja: a) reducir H; b) ✅ elevar temporalmente L hasta liberar; c) terminar L.

**Autoevaluación 6**

20. ¿Por qué SMP asimétrico es sencillo? a) ✅ solo maestro ejecuta núcleo y sus estructuras no se comparten; b) cada CPU tiene cola; c) CPU idénticas.
21. SMP cola común, evitar migración porque: a) proceso nunca use otro núcleo; b) ✅ conservar caché local; c) otros núcleos no pueden ejecutarlo.
22. CPU ociosa extrae tarea de cola de otra: a) push; b) afinidad; c) ✅ pull migration.

### Tema 11 — Comunicación mediante paso de mensajes
Fuente: [Tema 11](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/procesos/comunicacion-mediante-paso-de-mensajes/)

**Autoevaluación 1**

1. ¿Qué permite un archivo compartido entre procesos cooperantes? a) comunicación entre procesos; b) ✅ leer/escribir datos comunes; c) solo funciona entre máquinas.
2. Cuatro procesos dividen trabajo en una sola CPU: a) ✅ no necesariamente acelera, no hay paralelismo real; b) cuatro veces más rápido; c) todos ejecutan simultáneamente.

**Autoevaluación 2**

3. Puerto con nombre estable y PID de servidor cambiante: a) clientes actualizan PID; b) ✅ identidad del puerto no depende del PID; c) servidor no recibe mensajes.
4. Cola POSIX con varios receptores: a) todos reciben cada mensaje; b) ✅ lo recibe un receptor; c) siempre PID menor.
5. Cola vacía O_NONBLOCK: a) espera; b) ✅ -1 / EAGAIN; c) mensaje vacío.

**Autoevaluación 3**

6. Tubería escribe “HOLA” y luego “MUNDO”: a) siempre dos mensajes; b) ✅ lectura puede devolver HOLA o HOLAMUNDO según bytes disponibles; c) conserva límites de escritura.
7. kill() envía: a) mensaje variable; b) ✅ señal de tamaño fijo a proceso; c) archivo adjunto.
8. IPC entre máquinas: a) pipe anónimo; b) cola POSIX local; c) ✅ socket de red, p. ej. AF_INET.

### Tema 12 — Memoria compartida
Fuente: [Tema 12](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/procesos/memoria-compartida/)

**Autoevaluación 1**

1. ¿Quién define estructura de datos en memoria compartida? a) núcleo; b) ✅ procesos que cooperan; c) gestor según página.
2. fork() y MAP_PRIVATE anónimo; hijo cambia a 2, ¿padre ve? a) 2; b) ✅ 0, copia privada; c) indefinido.
3. Dos programas POSIX independientes comparten memoria: a) variable global; b) ✅ shm_open() común y mmap(); c) solo fork().
4. Padre no espera con sem_wait() antes de leer value: a) ve siempre resultado final; b) ✅ puede leer antes del x2 del hijo y repetir salida; c) hijo no puede escribir memoria compartida.

### Tema 13 — Hilos
Fuente: [Tema 13](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/procesos/hilos/)

**Autoevaluación 1**

1. Recurso compartido por los hilos de un proceso: a) pila; b) contador de programa; c) ✅ montón; d) registros.
2. Un hilo accede a memoria sin permiso: a) ✅ suele terminar el proceso; b) termina solo hilo; c) queda esperando.
3. Hilos de núcleo: CPU planifica y registra estado en: a) proceso/PCB; b) ✅ hilo/TCB; c) proceso/espacio usuario.
4. Aislar fallos graves por petición: a) hilo por petición; b) un hilo asíncrono; c) ✅ proceso por petición.

**Autoevaluación 2**

5. Muchos-a-uno: hilo hace read() bloqueante: a) otros hilos corren en paralelo; b) biblioteca crea hilo de núcleo; c) ✅ todos esperan al fin de lectura.
6. Activación del planificador muchos-a-muchos: a) crea paralelismo que no existía; b) ✅ evita que syscall bloqueante deje sin hilo de núcleo a los hilos usuario; c) crea usuario en núcleo.
7. SO actuales prefieren uno-a-uno porque: a) ✅ coordinar planificadores es complejo y crear hilo núcleo se abarató; b) muchos-a-muchos no es paralelo; c) uno-a-uno siempre es más barato por diseño.

**Autoevaluación 3**

8. Destruir jthread sin join/detach: a) terminate; b) ✅ solicita parada y espera; c) detach; d) finaliza inmediatamente en cualquier instrucción.
9. pthread_cancel diferido en bucle de cómputo sin syscalls: a) inmediato; b) próxima iteración; c) ✅ punto de cancelación, quizá al acabar bucle.
10. request_stop() y lectura del resultado del hilo: a) ya espera; b) ✅ join(); c) detach().
11. Hilo POSIX sin join/detach al terminar: a) libera recursos inmediato; b) queda bloqueado; c) ✅ recursos retenidos hasta join o fin de proceso.

**Autoevaluación 4**

12. Hijo tras fork() en programa multihilo se bloquea en malloc() antes de exec(): a) varios hilos hijos usan malloc; b) ✅ hereda mutex interno adquirido por hilo que ya no existe; c) fork no copia heap.
13. SIGFPE por un hilo y Ctrl-C/SIGINT: a) ambas hilo principal; b) todas a todos; c) ✅ SIGFPE al hilo causante y SIGINT a hilo elegible.
14. Bloquear SIGINT/SIGTERM para hilo sigwait(): a) cada hilo al inicio; b) ✅ main antes de crear hilos; c) después, con sigprocmask.

### Tema 14 — Sincronización
Fuente: [Tema 14](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/procesos/sincronizacion/)

**Autoevaluación 1**

1. count=5; ++count y --count concurrentes: a) solo 5; b) siempre 4/6; c) ✅ 4, 5 o 6; d) cualquier 3–7.
2. back() y pop_back() atómicos por separado, ¿dos consumidores sin problema? a) sí; b) ✅ no, pueden obtener el mismo elemento; c) sí si no cambia tamaño.
3. Operaciones concurrentes permitidas sobre vector sin sincronizar (marca todas): a) push_back y lectores; b) ✅ solo lecturas; c) varios push_back; d) ✅ modificar elementos distintos ya existentes.

**Autoevaluación 2**

4. Acceso que requiere sección crítica: a) variable local; b) tabla global inmutable; c) fetch_add() atómico; d) ✅ leer contador global mientras otro lo incrementa.
5. Dos hilos usan mutex para vector, un tercero escribe sin mutex: a) solo tercero arriesga; b) nada; c) ✅ condición de carrera.
6. Espera en usuario debe ser bloqueante: a) activa no funciona en multiprocesador; b) ✅ duración desconocida y consume CPU sin trabajo; c) SO prohíbe iterar sin syscall.

**Autoevaluación 3**

7. Desactivar interrupciones no excluye otras CPU porque: a) no impide expropiación local; b) ✅ hilos de otras CPU siguen ejecutándose; c) instrucciones se ralentizan.
8. atomic<Data> de 32 bytes no lock-free: a) insegura; b) varias operaciones atómicas visibles; c) ✅ segura, implementada internamente con mutex.

**Autoevaluación 4**

9. Semáforo inicial 3: a) ✅ máximo tres hilos dentro; b) exclusión mutua; c) cada hilo puede adquirir tres veces.
10. Productor adquiere mutex antes de empty_count con vector lleno: a) espera hasta hueco; b) consumidor despierta productor; c) ✅ interbloqueo.
11. consume_item() fuera del mutex: a) dentro sería incorrecto; b) ✅ no usa datos compartidos y liberar mutex evita bloquear productor; c) debe adquirir fill_count.

**Autoevaluación 5**

12. Mutex no basta para avisar al consumidor: a) solo entre procesos; b) ✅ solo lo libera su dueño, no señala eventos; c) espera activa.
13. Spinlock preferible: a) monoprocesador; b) sección larga; c) ✅ multiprocesador, sección muy corta.
14. while alrededor de condition_variable::wait(), no if: a) ✅ despertares espurios y condición puede seguir falsa; b) wait no reacquire mutex; c) if causa espera activa.
15. Mutex mientras productor duerme en wait(): a) sigue adquirido; b) se libera y no reacquire; c) ✅ liberado mientras duerme y reacquirido antes de retornar.

## PDF del profesor

El siguiente bloque contiene el texto extraído de **Preguntas_ssoo.pdf**, con las opciones originales. La extracción puede perder negritas; usa la clave que sigue. ✅ significa negrita/correcta en el PDF. Cuando el PDF no trae opciones, se deja el enunciado y se refleja en la clave.

```text
Preguntas Wooclap SSOO
1. Primer test
a. [5]: Los sistemas multiprogramados mantienen varios trabajos en la memoria
principal al mismo tiempo. En esos sistemas, ¿dónde estaba el principal cuello de
botella que motivó el desarrollo de los sistemas de tiempo compartido?
i. En la CPU, que sigue parada durante las operaciones de E/S
ii. En los dispositivos de E/S, mucho más lentos que la CPU
iii. En el operador, que hace de intermediario con el programador
iv. En la memoria principal, que no da para tantos trabajos
b. [6]: En un sistema multiprogramado clásico (anterior al tiempo compartido), ¿en qué
momento deja un trabajo de ocupar la CPU?
i. Cuando se agota la ventana de tiempo que tiene asignada
ii. Cuando otro trabajo termina su E/S y vuelve a estar listo
iii. Cuando lo decide el operador desde la consola del sistema
iv. Cuando termina o cuando solicita una operación de E/S
c. [7]: A la cantidad de programas cargados en la memoria principal en un instante
dado se la llama grado de multiprogramación. En los sistemas de tiempo
compartido, el tiempo de CPU que se asigna a cada usuario antes de conmutar se
denomina ventana de tiempo o cuanto de CPU. Elegir cuál de los trabajos que ya
están en memoria se ejecuta a continuación en la CPU es tarea de la planificación
de la CPU, mientras que decidir qué trabajo se carga desde el disco para mantener
la memoria llena es tarea de la planificación de trabajos. Los sistemas de mano
priorizan la facilidad de uso y la duración de la batería.
d. [8] Un clúster de 50 ordenadores conectados por una red local, con un balanceador
que reparte el trabajo, ¿es un sistema multiprocesador?
i. Sí: hay muchos procesadores cooperando en un mismo servicio
ii. Sí, asimétrico: el balanceador actúa como procesador principal
iii. No: cada ordenador tiene su memoria y sus periféricos propios
iv. No: solo lo sería si todos los nodos fueran idénticos
e. [9]: Un ordenador de escritorio actual tiene una CPU de 8 nucleos y una GPU
dedicada. ¿Qué tipo de multiprocesamiento emplea?
i. Solo simétrico (SMP): todos los núcleos son iguales
ii. Ambos: SMP entre los núcleos y AMP con la GPU
iii. Solo asimétrico (AMP): la CPU reparte trabajo a la GPU
iv. Ninguno: haría falta más de una CPU física
f. [11]: Mismo clúster, con un dato más: se dedicará al sistema de automatrícula, que
recibe decenas de miles de peticiones concentradas en unos pocos días de
septiembre y no puede quedarse fuera de servicio. ¿Que arquitectura
recomendarías ahora?
i. Muchos nodos de hardware convencional que se monitorizan entre sí
ii. Pocos nodos muy potentes con una red de muy baja latencia
iii. Un único servidor muy potente, sin sincronización entre nodos
iv. Nodos repartidos por Internet sin ningún nodo central
g. [12]: Desde tu portátil montas una carpeta compartida del servidor del departamento
y trabajas con esos archivos como si fueran locales. Sabes que están en el servidor
y que sin red no puedes abrirlos. ¿Qué tipo de sistema operativo estás usando?
i. Un sistema operativo distribuido, porque el acceso es transparente
ii. Un sistema operativo de red, porque tu ordenador es autónomo
iii. Un sistema operativo distribuido, porque el servidor controla tu portátil
iv. Ninguno de los dos: montar una carpeta es cosa de una aplicación
h. [13] ¿Qué requisitos de tiempo real puede satisfacer el sistema operativo de
propósito general de tu ordenador de escritorio?
i. Tiempo real estricto (hard real-time)
ii. Tiempo real flexible (soft real-time)
iii. Ambos tipos de tiempo real
iv. Ninguno de los dos tipos
i. [14]: La unidad de control de un ABS debe ordenar que se alivie la presión del freno
en menos de 20 ms desde que detecta que la rueda se bloquea. El sistema A
responde en 5 ms de media, pero de vez en cuando tarda 60. El sistema B tarda
siempre 15 ms, garantizados. ¿Cuál sirve?
i. El A, porque es más rápido de media
ii. Cualquiera, si se le da maxima prioridad
iii. Ninguno: eso no lo decide el sistema operativo
iv. El B, porque cumple el plazo siempre
2. Segundo test
a. [2]: Cambias el SSD por uno de otra marca con un funcionamiento interno distinto, y
tus programas siguen funcionando sin recompilar. ¿Qué pieza del sistema de E/S es
la única que necesita conocer las particularidades del disco nuevo?
i. La interfaz genérica de acceso a los dispositivos
ii. El componente de gestion de memoria para la E/S
iii. El controlador de dispositivo (driver)
iv. La librería del sistema
b. [3] Relaciona cada situacion con la técnica del sistema de E/S que la explica
i. Video en streaming: los datos de la red se acumulan en memoria y se
entregan al reproductor en bloques mientras siguen llegando (cid:0) Buffering
ii. Guardas un archivo en un USB y, al releerlo justo después, no hace falta
acceder al USB (cid:0) Caching
iii. Tres companeros imprimen a la vez en la misma impresora; sus programas
terminan el envio al instante y los trabajos salen de uno en uno (cid:0) Spooling
c. [4]: Varios procesos piden a la vez leer bloques en zonas distintas de un disco duro.
¿Qué componente decide en qué orden se atienden para que el acceso sea
eficiente? (cid:0) Gestión del almacenamiento secundario
d. [5]: Dos procesos del mismo ordenador necesitan intercambiarse datos. ¿Qué
componente es responsable de proporcionar los mecanismos para hacerlo?
i. Gestión de procesos
ii. Gestión de red
iii. Gestión de la memoria principal
iv. Sistema de E/S
e. [6]: Un programa en C++ escribe en un archivo con std :: ofstream. Ordena las
piezas por las que pasa la petición, desde el programa hasta el núcleo.
i. Programa → Librería estándar del lenguaje → Llamada al sistema → Librería
del sistema → Núcleo
f. [7]: Un programa en C para Linux llama a write(). ¿Qué es esa invocación, vista
desde el código del programa?
i. Una llamada a función normal; la excepción la lanza el código de write()
ii. Una excepción lanzada directamente desde el código del programa
iii. Una llamada a funcion normal; write() hace eltrabajo sin entrar en el núcleo
iv. Un salto directo a la dirección de write() dentro del núcleo
g. [8]: Un programa escribe 1 MB con un millón de write(fd, &c, 1), y otro lo hace con
una sola write() de 1 MB. El primero es muchísimo mas lento. ¿Cual es el motivo
principal?
i. Cada write() obliga al disco a hacer una escritura física
ii. Cada write() vuelve a buscar el archivo por su nombre
iii. Cada write() entra y sale del núcleo, y ese paso es costoso (probablemente)
iv. Cada write() de un byte ocupa un bloque entero del disco
h. [9]: Frente a pasar los argumentos en registros de la CPU, ¿qué tienen en común
los métodos de tabla en memoria y de pila del proceso?
i. Son más eficientes que usar registros
ii. No necesitan usar ningún registro de la CPU
iii. Los argumentos quedan en la memoria del núcleo, no en la del proceso
iv. No limitan el número de argumentos
i. [10]: Supón que la función write() de la librería del sistema ya comprueba sus
argumentos antes de hacer la llamada al sistema. ¿Debe el núcleo volver a
comprobarlos al atenderla?
i. No: repetiría una comprobación que ya está hecha
ii. No: la excepción solo se lanza si los argumentos son válidos
iii. Si: el proceso podría invocar la llamada sin usar la librería
iv. Solo si el proceso pertenece a un usuario sin privilegios
j. [11]: En un programa en C, ¿qué código se ejecuta antes de que empiece main() y,
al acabar, recoge el valor que devuelve para terminar el proceso con él?
i. La shell desde la que lanzas el programa
ii. La librería de tiempo de ejecución
iii. El núcleo, que salta directamente a main()
iv. El compilador, que añade ese código al principio
k. [12]: Tu programa en C guarda sus resultados en un archivo y debe compilarse y
funcionar en Linux y en Windows. ¿Con que funcion creas el archivo?
i. open() (cid:0) sirve para Linux, pero puede dar permisos
ii. fopen() (cid:0) sirve para ambos, pero no puede conceder permisos
iii. CreateFile() (cid:0) solo sirve para Windows
iv. Invocar la llamada al sistema directamente
l. [13]: Ahora el programa solo se usará en Linux, pero el archivo debe crearse con
permisos que solo permitan leerlo a su propietario. ¿Con qué función lo creas?
i. open()
ii. fopen()
iii. CreateFile()
iv. Invocar la llamada al sistema directamente
3. Tercer test
a. [2]: Un proceso llama a read() para leer de un archivo. ¿Qué hace que la CPU pase
a ejecutar código del núcleo en ese momento?
i. El controlador de disco genera una interrupción
ii. La librería salta directamente a la función del núcleo
iii. El núcleo, que vigila los procesos, detecta la petición
iv. La librería ejecuta una instrucción que provoca una excepción
b. [3]: Un proceso provoca a propósito una excepción (por ejemplo, haciendo una
llamada al sistema) para que, ya en modo privilegiado, se ejecute su propio código.
¿Qué ocurre?
i. La CPU pasa a modo privilegiado y continúa con la siguiente instrucción del
proceso
ii. La CPU pasa a modo privilegiado y salta a la rutina que configuró el núcleo
iii. La CPU no cambia de modo: las llamadas al sistema se ejecutan en modo
usuario
iv. La CPU pasa a modo privilegiado y salta a la dirección que indique el proceso
c. [4]: Un proceso en modo usuario ejecuta cada una de estas operaciones. ¿Cuál
provoca una excepción?
i. Escribir en una variable global del propio proceso
ii. Saltar a una función de una librería que ha cargado
iii. Leer de la región del núcleo de su espacio de direcciones
d. [5]: Dos procesos en ejecución guardan cada uno un dato propio en su dirección
virtual 0x1000. ¿Qué ocurre?
i. Ambos escriben en la misma posición de la RAM y se pisan
ii. La MMU traduce cada una a una dirección física distinta
iii. El segundo recibe una excepción por usar una dirección ocupada
iv. El núcleo cambia la dirección de uno de ellos al cargarlo
e. [6]: El núcleo de un sistema invitado, dentro de una máquina virtual, ejecuta una
instrucción de E/S para leer un bloque del disco. ¿Qué ocurre?
i. Accede directamente a la controladora real, porque se ejecuta como núcleo
ii. Se produce una excepción y el anfitrión termina la máquina virtual
iii. El núcleo invitado la traduce en una llamada al sistema del anfitrión
iv. Se produce una excepción; el hipervisor simula la E/S y el invitado sigue
f. [7]: Si comparamos un PC con BIOS y disco MBR con otro con UEFI y disco GPT,
¿qué necesita saber hacer la UEFI que la BIOS no necesita?
i. Encender el sistema de archivos de una partición
ii. Hacer el diagnóstico del hardware (POST)
iii. Ejecutarse desde una memoria no volátil
iv. Cargar el núcleo sin pasar por un gestor de arranque
g. [8]: En un PC, ¿quién lee el núcleo del sistema operativo del disco y lo carga en
memoria?
i. El gestor de arranque
ii. El bootstrap del firmware (BIOS/UEFI)
iii. El código del primer bloque del disco (MBR)
iv. El proceso init
h. [9]: El núcleo ha terminado de configurarse y acaba de crear el proceso init. ¿Qué
hace que init empiece a ejecutarse
i. El núcleo salta directamente a la primera instrucción de init
ii. El gestor de arranque le cede el control al terminar
iii. El planificador lo elige porque es el único proceso que hay
iv. Una interrupción del temporizador lo pone en marcha.
i. [10]: Linux tiene estructura modular y puede cargar módulos en tiempo de
ejecución. Según cuánta funcionalidad se ejecuta en el núcleo, ¿qué tipo de sistema
es?
i. Monolítico
ii. Microkernel
iii. Híbrido
iv. Ninguno: <<modular>> es una categoría distinta.
j. [11]: En un diseño en capas, el planificador de la CPU necesita guardar datos en
disco, y el gestor de almacenamiento necesita y pedir al planificador que ceda la
CPU. ¿Cómo se resuelve?
i. Permitiendo que, en este caso, una capa llame a la superior.
ii. Separándolos en dos capas que se comunican por mensajes
iii. Moviendo uno de ellos a un proceso en modo usuario
iv. Colocando ambos componentes en la misma capa
k. [12]: Un fabricante diseña el sistema operativo de un termostato: microcontrolador
con muy poca memoria y sin modo dual de operación. ¿Qué estructura encaja
mejor?
i. Microkernel
ii. En capas
iii. Modular
iv. Sencilla
l. [13]: El mismo fabricante diseña ahora el de una bomba de insulina: CPU con modo
dual, y un fallo en un controlador no puede tumbar el sistema. ¿Qué estructura
encaja mejor?
i. Microkernel
ii. En capas
iii. Modular
iv. Sencilla
m. [14]: Un controlador de red con un bug hace un acceso a memoria inválido. ¿Qué
ocurre en Linux (modular) y en MINIX 3 (microkernel)?
i. En ambos termina solo el controlador, aislado del resto
ii. En Linux puede caer el sistema, en MINIX 3 solo falla ese proceso
iii. En ambos cae el sistema, porque el controlador accede al hardware
iv. En Linux se descarga el módulo, en MINIX 3 cae el núcleo
4. Cuarto test.
a. [1] Etiqueta las diferente partes
b. [2] En un cambio de contexto de P1 a P2, el sistema carga el contador de programa
y los registros de P2, pero por un fallo no carga su información de gestión
i. ..
ii. ..
iii. Accede por error a la memoria de P1
c. [3] Un programa ejecuta: “if fork() > 0) fork(); std::println(“hola”)” Si ningún fork() falla,
¿cuántas veces se imprime “hola”?
i. 2
ii. 3 (for crea 2, 2 hijos y 1 padre → 3 prints)
iii. 4
d. [4] Frente a fork() seguido de exec(), ¿qué ventaja tiene crear el proceso con
CreateProcess() de Windows?
i. No duplica el espacio de direcciones del padre
ii. Da más flexibilidad para configurar el hijo
iii. El hijo hereda por defecto
e. [5] Una shell ejecuta ls > salida.txt ¿Qué recibe el programa ls para que su salida
acabe en el archivo?
i. El nombre del archivo, en argv
ii. El nombre del archivo, en una variable de entorno
iii. Nada: la shell copia luego lo que ls muestra
iv. La salida estándar ya redirigida, por herencia
f. [6] Para ejecutar ls > salida.txt, el hijo de la shell pone salida.txt como su salida
estándar y llama a exec(). Si exec() libera la memoria del proceso para cargar ls,
¿por qué ls sigue escribiendo en salida.txt?
i. exec() crea un proceso nuevo que hereda los archivos abiertos
ii. exec() copia los archivos abiertos en la memoria de ls
iii. La shell vuelve a redirigir la salida cuando ls arranca
iv. Los archivos abiertos están en el PCB, no en esa memoria
g. Un padre crea un hijo, nunca llama a wait() y termina mientras el hijo sigue
ejecutándose. Más tarde el hijo termina. ¿Qué ocurre con él?
i. Queda como zombi, porque su padre nunca llamó a wait()
ii. Lo adopta init, que recoge su estado de salida → una vez que el padre
muere, el PID del hijo da 1, que es el del init
iii. Lo adopta init, pero se queda como zombi
h. [9] ¿Con cuál de estos algoritmos pued un proceso quedarse esperando la CPU
indefinidamente (muerte por inanición)
i. SJF
i. [10] Con RR y un cuanto de 50ms, un editor de texto con ráfagas de CPU de 1ms
comparte la CPU con tres procesos que siempre agotan el cuanto. ¿Qué le ocurre al
editor?
5. Quinto test.
a. [2] H1 y H2 son hilos del mismo proceso, en un núcleo de hilos uno a uno. En un
cambio de contexto de H1 a H2, el sistema carga el contador de programa y los
registros de H2, pero por un fallo no carga su información de gestión de la memoria.
¿Qué ocurre cuando H2 continúa?
i. Usa por error la pila de H1
ii. Continúa sin problemas
iii. Provoca un fallo de acceso a memoria
b. [3] Una sola CPU, planificación RR y un núcleo con hilos uno a uno (1:1). El proceso
A tiene 2 hilos del sistema; el proceso B, 4 hilos de una librería muchos a uno (N:1).
Los seis calculan sin parar y nunca se bloquean. ¿Qué parte del tiempo de CPU
recibe el proceso A?
i. Dos tercios
ii. La mitad
iii. Un tercio
c. [4] main() declara int i y un std::vector<std::jthread> v, y hace for (i = 0; i < 4; ++i)
v.emplace_back(f,&i); Cada hilo imprime el entero al que apunta su argumento.
¿Que se puede afirmar de lo que imprimen?
i. Dos hilos pueden imprimir el mismo número
ii. Cada hilo imprime un número distinto, de 0 a 3
iii. Puede salir basura: i está en la pila de main()
d. [5] main() ejecuta for (int i = 0; i < 4; ++i) { std::jthread t(f,i); } y cada llamada f(i) tarda
un segundo de cálculo. En un sistema con 4 CPU libres, ¿cuánto tarda el bucle?
i. Casi nada
ii. Alrededor de 1 segundo
iii. Unos 4 segundos
e. [6] main() crea un hilo con std::jthread, llama a detach() sobre él y retorna de
inmediato. Al hilo le quedaban 10 segundos de trabajo. ¿Qué ocurre?
i. El hilo acaba su trabajo y luego termina el proceso
ii. El hilo sigue ejecutándose como huérfano
iii. El proceso termina, y el hilo con él
f. [7] Para cancelar un hilo, main() pone a true la variable global bool stop. El hilo
ejecuta while (!stop) ++n; ¿Qué se puede afirmar?
i. Saldrá del bucle en la siguiente comprobación de stop.
ii. Saldrá, pero stop puede quedar con un valor corrupto.
iii. Puede que no salga nunca del bucle.
g. [8] Un hilo está bloqueado en read() sobre una tubería en la que nadie escribe.
¿Qué petición de cancelación lo hace terminar sin esperar a que lleguen los datos?
i. request_stop() de std::jthread, si su bucle consulta el token
ii. pthread_cancel(), con la cancelación diferida
iii. cualquiera de las dos
iv. ninguna de las dos
h. [9] Una sola CPU con planificación no expropiativa. El hilo A espera con while
(!ready) {} a que el hilo B ponga a true ready, que es un std::atomic<bool>. A obtiene
la CPU antes que B. ¿Qué ocurre?
i. A gasta CPU en el bucle hasta que B pone ready
ii. A itera para siempre y B nunca llega a ejecutarse
iii. A agota su cuanto y la CPU pasa a B
i. [10] El hilo B no debe hacer su paso 2 hasta que el hilo A haya hecho su paso 1, y
cualquiera de los dos puede arrancar antes. ¿Qué solución lo garantiza?
i. Semáforo a 1; A lo libera tras el paso 1 y B lo adquiere antes del 2
ii. Mutex; A lo adquiere al empezar y lo libera tras el paso 1; B, antes del 2
iii. Semáforo a 0; A lo libera tras el paso 1 y B lo adquiere antes del 2
j. [11] Por un error, un hilo llama dos veces a release() al salir de una sección crítica
protegida por un std::counting_semaphore inicializado a 1. ¿Qué ocurre a partir de
entonces?
i. Nada: el segundo release() no tiene efecto
ii. El hilo se queda bloqueado en el segundo release()
iii. Pueden entrar dos hilos a la vez en la sección crítica
k. [12] Si la siguiente función pudiera ejecutarse en varios hilos, marca la primera línea
de código de la sección crítica.
En la línea 10


```

## Clave de respuestas del PDF

✅ indica la opción correcta en negrita del original. En las entradas sin alternativas se anota la respuesta dada o se señala que el PDF no la muestra.

| Test | Ítem | Respuesta correcta indicada en el PDF |
|---|---|---|
| 1 | a [5] | iii |
| 1 | b [6] | iv |
| 1 | c [7] | Grado de multiprogramación; ventana de tiempo/cuanto de CPU; planificación de la CPU; planificación de trabajos; facilidad de uso; duración de la batería |
| 1 | d [8] | iii |
| 1 | e [9] | ii |
| 1 | f [11] | i |
| 1 | g [12] | ii |
| 1 | h [13] | ii |
| 1 | i [14] | iv |
| 2 | a [2] | iii |
| 2 | b [3] | Buffering; caching; spooling, respectivamente |
| 2 | c [4] | Gestión del almacenamiento secundario |
| 2 | d [5] | i |
| 2 | e [6] | i, marcada en negrita; véase la nota de cotejo |
| 2 | f [7] | i |
| 2 | g [8] | iii |
| 2 | h [9] | iv |
| 2 | i [10] | iii |
| 2 | j [11] | ii |
| 2 | k [12] | ii |
| 2 | l [13] | i |
| 3 | a [2] | iv |
| 3 | b [3] | ii |
| 3 | c [4] | iii |
| 3 | d [5] | ii |
| 3 | e [6] | iv |
| 3 | f [7] | i |
| 3 | g [8] | i |
| 3 | h [9] | iii |
| 3 | i [10] | i |
| 3 | j [11] | iv |
| 3 | k [12] | iv |
| 3 | l [13] | i |
| 3 | m [14] | ii |
| 4 | a [1] | Código=1; datos=2; montón=3; pila=4 |
| 4 | b [2] | iii: accede por error a la memoria de P1 |
| 4 | c [3] | ii |
| 4 | d [4] | i |
| 4 | e [5] | iv |
| 4 | f [6] | iv |
| 4 | g | ii |
| 4 | h [9] | SJF (única opción visible) |
| 4 | i [10] | El PDF no muestra opciones ni respuesta marcada |
| 5 | a [2] | ii |
| 5 | b [3] | i |
| 5 | c [4] | i |
| 5 | d [5] | iii |
| 5 | e [6] | iii |
| 5 | f [7] | iii |
| 5 | g [8] | ii |
| 5 | h [9] | ii |
| 5 | i [10] | iii |
| 5 | j [11] | iii |
| 5 | k [12] | En la línea 10 |

### Nota de cotejo

En el ítem 2.e, el PDF destaca la secuencia «programa → biblioteca estándar → syscall → biblioteca del sistema → núcleo». El orden que describen los apuntes es «programa → biblioteca estándar → biblioteca del sistema → syscall → núcleo». He conservado como respuesta del PDF la que está en negrita y dejo señalada la discrepancia para comprobarla con el profesor.

## Fuentes y atribución

Los temas 1, 2 y 4–14 proceden de los [Apuntes de Sistemas Operativos de Jesús Torres](https://ull-esit-sistemas-operativos.github.io/ssoo-apuntes/), licenciados bajo [Creative Commons Atribución 4.0 Internacional](https://creativecommons.org/licenses/by/4.0/). Se excluyó el tema 3, Historia, como se pidió. Las preguntas adicionales proceden del PDF aportado por el usuario.
