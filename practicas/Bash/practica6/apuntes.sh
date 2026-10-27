#!/bin/bash

# Si queremos hacer que la salida de un comando no muestre el error del comando
# si no que mostremos nosotros uno propio podemos hacer esto

ls 2> /dev/null

# o si no queremos que salga nada de lo del comando por pantalla

ls > /dev/null 2>&1

# Consejos:

# Es mejor usar comillas en los if y los [[ ]]
if [[ "$number" == "1" ]]; then

  echo "Holi"
fi

# Podemos activar set -e para que cuando una linea falle no se ejecuten las otras lineas
# luego debemos poner set +e para restablecer el comportamiento estandar de bash

# Podemos ejecutar nuestro script con bash -x ./script
# para hacer una traza de nuestro código


# Como podemos generar nombres de fichero aleatorios

TEMPFILE=$(mktemp -t tmp.XXXXXXX.sysinfo.$$)
echo ${TEMPFILE}

# Buscar fichero que cumplan con algún criterio --> comando find

find ${HOME} # Busca desde el home del usuario
# find "ruta desde donde empezar a buscar" "opciones"

# Ejemplos:

# Buscar todos los fichero que pertenecen al usuario
find ${HOME} -u ${USER}

# Buscar todos los ficheros de tipo directorio
find ${HOME} -type d

# Buscar todos los ficheros que sean enlaces simbólicos del usuario y que pesen mas de 200k
find ${HOME} -type l -u ${USER} -size +200K

# Esta el manual (man find) para ver los comandos