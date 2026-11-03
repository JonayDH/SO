#!/bin/bash

# script que vaya al directorio temporal, busque con lsof que procesos tiene abierto ese fichero y me muestre usando el PID del proceso el % de 
# memoria que esta construyendo ese proceso
# y si pongo -d puedo tener un tmp, comprobando si al poner tmp

# --- Variables ---

ficheros=$()
opcion_fichero="/tmp"

# --- Constantes ---

PROGNAME="$(basename "$0")"

# --- Funciones ---


function print_help {

  echo "./porcentaje [-h] [-d directorio]"
}


function error_exit() {

#	--------------------------------------------------------------
#	Función para salir en caso de error fatal
#		Acepta 1 argumento:
#			cadena conteniendo un mensaje descriptivo del error
#	--------------------------------------------------------------

  echo "${PROGNAME}: ${1:-Error desconocido}" >&2
  exit 1
}


function es_directorio {

  if [[ ! -d $1 ]]; then

    error_exit "No se ha encontrado el directorio"
  fi
}


function get_memory {

  ps -aux -q $1 --no-header 2> /dev/null | awk '{print $4}' 
}


# --- Programa principal ---

while [[ $1 != "" ]]; do

  case $1 in

    -h )

      print_help
      exit 0
    ;;

    -d )

      shift

      if [[ -z $1 ]]; then

        error_exit "No se ha especificado directorio"
      else

        es_directorio $1
        opcion_fichero=$1
      fi

      shift
    ;;

    -* )

      print_help
      error_exit "Opción desconocida"
    ;;

    * )

      print_help
      error_exit "Argumento desconocido"
    ;;

  esac

done

ficheros=$(lsof "$opcion_fichero" | awk '{print $2}' | sort | uniq)

echo "PID       %memory"

for fichero in ${ficheros}; do

  aux=$(get_memory ${fichero})

  echo "${fichero} --> ${aux}"
done