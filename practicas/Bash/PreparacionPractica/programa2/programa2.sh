#!/bin/bash

# --- Variables ---

usuario=""
num_procesos="0"
procesos=""

comando_lsof=""
comando_head="cat"
contador="1"

nombre_fichero=""

# --- Constantes ---

PROGNAME="$(basename "$0")"
FORMATO_PRINT="%40s|%10s|%10s|\n"
SORT_CMD="sort -n -k 2,2"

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

function fichero_existe() {

  respuesta=""

  if [[ -f $1 ]]; then

    echo -n "El fichero existe, desea sobreescribirlo [S/N]: "
    read respuesta

    if [[ "${respuesta}" != "S" ]]; then

      echo "Programa abortado"
      exit 2
    fi
  fi
}

function print_help() {

  echo "USO: ./programa1.sh [-h] [-u | --user usuario] [-p | --primeros n] [-s | --sort] [-f | --file fichero]"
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

  aux=$(ps -aux -q $1 --no-header | awk '{print $3}')

  if [[ -z "${aux}" ]]; then

    echo "N/A"
  else

    echo $aux
  fi
}

function get_nombre() {

  aux=$(ps -aux -q $1 --no-header | awk '{print $11}')

  if [[ -z "${aux}" ]]; then

    echo "N/A"
  else

    echo $aux
  fi
}

# --- Programa principal ---

while [[ $1 != "" ]]; do

  case $1 in

    -h )

      print_help
      exit 0
    ;;

    -f | --fichero )

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha especificado fichero"
      fi

      fichero_existe $1

      nombre_fichero=$1

      shift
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

    -p | --primeros )

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha proporcionado un número"
      fi

      check_numero $1

      num_procesos=$1

      shift
    ;;

    -s | --sort )

      SORT_CMD="sort -nr -k 3,3"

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

if [[ $num_procesos -gt "0" ]]; then

  comando_head="head -n ${num_procesos}"
fi

procesos=$(lsof ${comando_lsof} | awk '{print $2}' | sort -n | uniq | tail -n +2 | ${comando_head})

if [[ ! -z ${nombre_fichero} ]]; then

  printf "${FORMATO_PRINT}" "NOMBRE" "PID" "%CPU" > ${nombre_fichero}

  for proceso in $procesos; do

    printf "${FORMATO_PRINT}" $(get_nombre $proceso) ${proceso} $(get_cpu $proceso)

  done | ${SORT_CMD} >> ${nombre_fichero}
else

  printf "${FORMATO_PRINT}" "NOMBRE" "PID" "%CPU"

  for proceso in $procesos; do

    printf "${FORMATO_PRINT}" $(get_nombre $proceso) ${proceso} $(get_cpu $proceso)

  done | ${SORT_CMD}
fi