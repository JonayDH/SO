Actividad 3 sobre la shell Bash

1. Escribe un script de bash que utilice dos funciones para mostrar en la salida
estándar:

- Ruta del ejecutable du (se puede mostrar con which du). Si el comando which du
produce un estado de salida diferente de 0 debes mostrar el mensaje “No se
encontró ruta de du” y terminar el script con un estado diferente de 0. Ayuda:
parámetro con el estado de salida del último comando: $?
Ayuda: Opción de test para comparar enteros: -eq (igual) -ne (no igual), ejemplo:
if [ $? -ne 0 ]; then echo “algo fue mal”; fi

- Información proporcionada por du de la ocupación del directorio “home” del usuario
(la variable con la ruta del directorio home es HOME. Nos interesa el total, así que
debes llamar a du con la opción -c (du -c ruta) y quedarte con la última fila de la
primera columna)

Cada apartado lo resolverás en una función diferente. Antes de llamar a las funciones, en el
script debes mostrar el mensaje “Bienvenido” seguido del nombre de usuario (variable de
entorno USER).

Recuerda poner al principio del script la línea necesaria para poder ejecutar el script como
un archivo ejecutable (línea shebang)
NOTA: Estos ejercicios no tiene porqué ser iguales, ya que pueden haber
modificaciones en las exigencias según tu grupo de prácticas.