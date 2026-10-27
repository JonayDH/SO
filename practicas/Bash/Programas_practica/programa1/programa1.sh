#!/bin/bash

# --- Variables ---

usuario=""
num_procesos="0"
procesos=""

comando_lsof=""
contador="1"

# --- Constantes ---

PROGNAME="$(basename "$0")"

# --- Funciones ---

function error_exit() {

#	--------------------------------------------------------------
#	Función para salir en caso de error fatal
#		Acepta 1 argumento:
#			cadena conteniendo un mensaje descriptivo del error
#	--------------------------------------------------------------

  echo "${PROGNAME}: ${1:-Error desconocido}" >&2
  exit 1
}

function print_help() {

  echo "USO: ./programa1.sh [-h] [-u | --user usuario] [-f | --first n]"
}

function user_existe() {

  id $1 > /dev/null 2>&1

  if [[ $? != 0 ]]; then

    error_exit "El usuario no existe"
  fi
}

function check_numero() {

  if [[ $1 -le "0" ]]; then

    error_exit "El número no puede ser menor igual a 0"
  fi
}

function get_cpu() {

  ps -aux -q $1 --no-header | awk '{print $3}'
}

# --- Programa principal ---

while [[ $1 != "" ]]; do

  case $1 in

    -h )

      print_help
      exit 0
    ;;

    -u | --user )

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha proporcionado usuario"
      fi

      user_existe $1

      usuario=$1

      shift
    ;;

    -f | --first )

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha proporcionado un número"
      fi

      check_numero $1

      num_procesos=$1

      shift
    ;;

    -* )

      error_exit "Opción desconocida"
    ;;

    * )

      error_exit "Argumento desconocido"
    ;;
  esac
done

if [[ ! -z ${usuario} ]]; then

  comando_lsof="-u ${usuario}"
fi

echo "PID --- %CPU"

if [[ $num_procesos -gt "0" ]]; then

  procesos=$(lsof ${comando_lsof} | awk '{print $2}' | sort -n | uniq | tail -n +2)

  for proceso in $procesos; do

    if [[ ${contador} -gt ${num_procesos} ]]; then

      exit 0
    fi

    aux=$(get_cpu $proceso)

    echo "${proceso} --> ${aux}"

    contador=$(( $contador + 1 ))
  done

else 

  procesos=$(lsof ${comando_lsof} | awk '{print $2}' | sort -n | uniq | tail -n +2)

  for proceso in $procesos; do

    aux=$(get_cpu $proceso)

    echo "${proceso} --> ${aux}"
  done
fi












# ps -aux -q 6730 --no-header | awk '{print $3}'
# lsof -u ${usuario} | awk '{print $2}' | sort -n | uniq | tail -n +2