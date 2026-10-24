#!/bin/bash

# ---- Opciones ----

sort="0"
regexp=""
usuarios="$(who | awk '{print $1}' | sort | uniq)"

# ---- Constantes ----

OPEN_FILES_FOLDER="/"
PROGNAME="$(basename $0)"
FORMATO_PRINT="%-12s %10s %6s %12s\n"

TEMPORAL_SALIDA=$(mktemp -t tmp.XXXXXXXX.openfiles.$$)

# ---- Funciones ----


# Función que muestra un error por pantalla
# Acepta 1 parámetro: $1 -- Mensaje del error
function error_exit {

  echo "${PROGNAME}: ${1:-"Error desconocido"}" 1>&2
  exit 1
}


# Función que comprueba si un usuario existe
# Acepta 1 parámetro: $1 -- Nombre del usuario
function user_existe {

  id $1 > /dev/null 2>&1

  if [[ "$?" != "0" ]]; then

    error_exit "El usuario no existe"
  fi
}


# Función que muestra como se usa el programa
function usage {

  echo "Uso: ./open_file [-h | --help] [-f regexp] [-o | --ofline] [-u usuario...] [-s | --sort]"
}


# Función que devuelve la ID del usuario
# Acepta 1 parámetro: $1 -- Nombre del usuario
function get_user_id {

  user_existe $1
  id -u $1 2> /dev/null
}


# Función que devuelve el PID del proceso más antiguo del usuario
# Acepta 1 parámetro: $1 -- Nombre del usuario
function get_pid_antiguo {

  user_existe $1
  pgrep -u $1 -o 2> /dev/null
}


# Función que devuelve cuantos procesos tiene un usuario abierto
# Acepta 1 parámetro: $1 -- Nombre del usuario
function get_num_procesos {

  user_existe $1
  lsof -u $1 | grep "REG" | wc -l 2> /dev/null
}


# Función que comprueba si un archivo existe
# Acepta 1 parámetro: $1 -- Nombre del archivo
function file_exists {

  if [[ ! -e $1 ]]; then

    error_exit "El archivo no existe"
  fi
}


# Función que mete la información de los usuarios en un fichero temporal
# Acepta un parámetro: $1 -- Usuarios
function rellenar_salida {

  for usuario in $1; do

    printf "${FORMATO_PRINT}" ${usuario} $(get_user_id $usuario) $(get_pid_antiguo $usuario) $(get_num_procesos $usuario) > ${TEMPORAL_SALIDA}

  done
}

# --- Programa principal ---

while [[ "$1" != "" ]]; do

  case $1 in

    -h | --help)

      usage
      exit 0
    ;;

    -f)

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha especificado expresión regular"
      fi

      regexp="$1"
      shift
    ;;

    -o | --offline)

    ;;

    -u | --user)

      usuarios=""

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha especificado usuario"
      fi

      while [[ $1 != "" && $1 != -* ]]; do

        user_existe $1
        usuarios="$usuarios $1"
        shift
      done
    ;;

    -s | --sort)

      sort="1"
      shift
    ;;

    -*)

      error_exit "Opcion $1 desconocida"
    ;;

    *)

      usage
      error_exit "Argumento invalido"
    ;;
  esac

done

if [[ "${sort}" == 0 ]]; then

  rellenar_salida $usuarios

  printf "${FORMATO_PRINT}" "USUARIO" "UID" "PID_ANTIGUO" "N_ARCHIVOS"
  cat ${TEMPORAL_SALIDA} | sort -k 1
else

  rellenar_salida $usuarios

  printf "${FORMATO_PRINT}" "USUARIO" "UID" "PID_ANTIGUO" "N_ARCHIVOS"
  cat ${TEMPORAL_SALIDA} | sort -n -k 4
fi