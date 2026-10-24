#!/bin/bash

# ---- Opciones ----

sort="0"
offline="0"
usuarios_introducidos=""
expresion_regular=".*"

# ---- Variables ----

usuarios_finales=""
users_totales="$(cat /etc/passwd | cut -d ':' -f 1 | sort)"
usuarios_conectados="$(who | awk '{print $1}' | sort | uniq)"

# ---- Constantes ----

DIR_TEMP_USR_ONLINE=$(mktemp -t tmp.XXXXXXXXXX.openfiles.$$)
DIR_TEMP_USR_TOTAL=$(mktemp -t tmp.XXXXXXXXXX.openfiles.$$)
DIR_TEMP_USR_OFFLINE=$(mktemp -t tmp.XXXXXXXXXX.openfiles.$$)
DIR_TEMP_USR_INTRODUCIDOS=$(mktemp -t tmp.XXXXXXXXXX.openfiles.$$)
DIR_TEMP_USR_INTRODUCIDOS_SORT=$(mktemp -t tmp.XXXXXXXXXX.openfiles.$$)
trap 'rm -f "$DIR_TEMP_USR_ONLINE" "$DIR_TEMP_USR_TOTAL" "$DIR_TEMP_USR_OFFLINE" "$DIR_TEMP_USR_INTRODUCIDOS" "$DIR_TEMP_USR_INTRODUCIDOS_SORT"' EXIT

SORT_CMD="sort -k1,1"

PROGNAME="$(basename $0)"
FORMATO_PRINT="%-20s %7s %6s %12s\n"

# ---- Funciones ----


# Función que calcula los users que están offline
function calcular_users_offline {

  for usuario in $usuarios_conectados; do

    echo "${usuario}" >> "${DIR_TEMP_USR_ONLINE}"
  done

  for usuario in $users_totales; do

    echo "${usuario}" >> "${DIR_TEMP_USR_TOTAL}"
  done

  comm -31 "${DIR_TEMP_USR_ONLINE}" "${DIR_TEMP_USR_TOTAL}"
}


# Función que calcula los usuarios que además de ser introducidos están online
function calcular_online_introducidos {

  for usuario in $usuarios_conectados; do

    echo "${usuario}" >> "${DIR_TEMP_USR_ONLINE}"
  done

  for usuario in $usuarios_introducidos; do

    echo "${usuario}" >> "${DIR_TEMP_USR_INTRODUCIDOS}"
  done

  sort "${DIR_TEMP_USR_INTRODUCIDOS}" > "${DIR_TEMP_USR_INTRODUCIDOS_SORT}"

  comm -12 "${DIR_TEMP_USR_ONLINE}" "${DIR_TEMP_USR_INTRODUCIDOS_SORT}"
}


# Función que calcula los usuarios que además de ser introducidos están offline
function calcular_offline_introducidos {

  calcular_users_offline >> "${DIR_TEMP_USR_OFFLINE}"

  for usuario in $usuarios_introducidos; do

    echo "${usuario}" >> "${DIR_TEMP_USR_INTRODUCIDOS}"
  done

  sort "${DIR_TEMP_USR_INTRODUCIDOS}" > "${DIR_TEMP_USR_INTRODUCIDOS_SORT}"

  comm -12 "${DIR_TEMP_USR_OFFLINE}" "${DIR_TEMP_USR_INTRODUCIDOS_SORT}"
}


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

  echo "Uso: ./open_files [-h | --help] [-f regexp] [-o | --offline] [-u usuario...] [-s | --sort]"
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
  aux=$(pgrep -u $1 -o 2> /dev/null)

  if [[ -z "${aux}" ]]; then

    echo "NA"
  else

    echo $aux
  fi
}


# Función que devuelve cuantos procesos tiene un usuario abierto
# Acepta 1 parámetro: $1 -- Nombre del usuario
function get_num_procesos {

  user_existe $1

  if [[ -n "${OPEN_FILES_FOLDER}" ]]; then

    lsof -a -u "$1" +D "${OPEN_FILES_FOLDER}" 2> /dev/null | grep "REG" | awk '{print $9}' | grep -E "${expresion_regular}" | wc -l 2> /dev/null
  else

    lsof -a -u "$1" 2> /dev/null | grep "REG" | awk '{print $9}' | grep -E "${expresion_regular}" | wc -l 2> /dev/null
  fi
}


# Función que comprueba si una carpeta existe
# Acepta 1 parámetro: $1 -- rutra de la carpeta
function folder_exists {

  if [[ ! -d $1 ]]; then

    error_exit "La ruta de la carpeta no es válida"
  fi
}


# Función que comprueba si las dependencias del programa están instaladas o no
function comprobar_dependencias {

  type lsof > /dev/null 2>&1

  if [[ "$?" != "0" ]]; then

    error_exit "El comando lsof no está instalado"
  fi
}


# Función que comprueba si la variable de entorno OPEN_FILES_FOLDER
function comprobar_file_folder {

  if [[ -n ${OPEN_FILES_FOLDER} ]]; then
  
    folder_exists $OPEN_FILES_FOLDER
  fi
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

      expresion_regular="$1"
      shift
    ;;

    -o | --offline)

      offline="1"
      shift
    ;;

    -u | --user)

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha especificado usuario"
      fi

      while [[ $1 != "" && $1 != -* ]]; do

        user_existe $1
        usuarios_introducidos="$usuarios_introducidos $1"
        shift
      done
    ;;

    -s | --sort)

      sort="1"
      shift
    ;;

    -*)

      usage
      error_exit "Opcion $1 desconocida"
    ;;

    *)

      usage
      error_exit "Argumento invalido"
    ;;
  esac
done

comprobar_dependencias
comprobar_file_folder

if [[ "${sort}" == 1 ]]; then

  SORT_CMD="sort -k4,4nr -k1,1"
fi

if [[ "${offline}" == 1 ]]; then

  if [[ ! -z $usuarios_introducidos ]]; then

    usuarios_finales=$(calcular_offline_introducidos)
  else

    usuarios_finales=$(calcular_users_offline)
  fi
else 

  if [[ ! -z $usuarios_introducidos ]]; then

    usuarios_finales=$(calcular_online_introducidos)
  else

    usuarios_finales=${usuarios_conectados}
  fi
fi

printf "${FORMATO_PRINT}" "USUARIO" "UID" "PID_ANTIGUO" "N_ARCHIVOS"

for usuario in $usuarios_finales; do

  printf "${FORMATO_PRINT}" ${usuario} $(get_user_id $usuario) $(get_pid_antiguo $usuario) $(get_num_procesos $usuario)

done | ${SORT_CMD}