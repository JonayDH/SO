#!/bin/bash

# Este script es una primera aproximación al enunciado de la práctica preparatoria de bash
# open_files -s -u jttoledo dabreu -f archivo.txt

# procesar la linea de comandos

# Funciones

# - archivo existe

function directory_exist() {

  if [[ -d "$1" ]]; then

    return 0
  else 

    return 1
  fi
}

# - lsof instalado
function lsof_is_installed() {

  type lsof > /dev/null 2> /dev/null
}

# - los usuarios existen
function user_exists() {

  id "$1" > /dev/null 2> /dev/null
}

function get_user_id() {

  id -u "$1" 2> /dev/null
}
uid=$(get_user_id $1)

# Se pone una variable para cada opción
SORT=0
USERS=""
FILENAME=""

while [[ $1 != "" ]] do

  case "$1" in:

    -h | --help)
      
      usage
      exit 0
    ;;

    -s | --sort)

      SORT=1
    ;;

    -f | --file)

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "Falta el argumento de $1"
      fi

      shift
      FILENAME=$1
    ;;

    -u | --users)

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "Falta el argumento de $1"
      fi

      while [[ $1 != "" || $1 != -* ]]; do

        shift
        USERS="$USERS $1"
      done

      shift
    ;;

    -*)

      error_exit "Opcion $1 desconocida"
    ;;

    *)

      error_exit "Argumento inválido"
    ;;

  esac

  shift

done

# comprobaciones





for user in $USERS; do

  if [[ user_exists $user == "1" ]]; then

    error_exit "El susuario $user no existe"
  fi
done

# - opciones compatibles

# logica del programa
SORT_CMD="sort -k1,1"

if [[ $SORT == 1 ]]; then

  SORT_CMD="sort -k4,4n -k1,1"
fi

FORMATO="%-12s %10s %6s %12s\n"

printf "$FORMATO" USUARIO UID PID_ANTIGUO N_ARCHIVOS

for user in $USERS; do

  printf "$FORMATO" $user $(get_user_id $user) $(get_oldest_process $user) $(getopen_files $user)
done | $SORT_CMD