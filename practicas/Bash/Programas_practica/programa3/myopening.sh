#!/bin/bash

# --- Variables ---

pid=""
lista_usuarios=""

# --- Constantes ---

FORMATOPRINT="|%10s|%10s|\n"
FORMATOPRINTP="|%12s|%12s|\n"
FORMATOPRINTU="|%11s|%11s|\n"
CASOESTANDAR=$(lsof -u $USER | awk '{print $1 "." $2}' | sort | uniq | tail -n +2)
PROGNAME="$(basename "$0")"

# --- Funciones ----

function error_exit() {

  echo "${PROGNAME}: ${1:-Error desconocido}" >&2
  exit 1
}

function usage() {

  echo "./myopening.sh [-h | --help] [-p PID] [-u '(Lista)']"
}

function IsValidUser() { 

  id $1 > /dev/null 2>&1

  if [[ $? != 0 ]]; then

    error_exit "Hay algún usuario en la lista que no se reconoce"
  fi
}

function PrintCasoEstandar() {

  printf $FORMATOPRINT "COMMAND" "PID"

  for linea in $CASOESTANDAR; do

    command=$(echo $linea | cut -d "." -f 1)
    pid=$(echo $linea | cut -d "." -f 2)

    printf $FORMATOPRINT "$command" "$pid"
  done

  exit 0
}

function GetNumAperturas() {

  lsof -p $1 | tail -n +2 | wc -l
}

function GetTiempoAbierto() {

  ps -p $1 -oetime --no-header
}

function GetNumAperturasUser() {

  lsof -u $1 | tail -n +2 | wc -l
}

function PrintCasoP() {

  printf $FORMATOPRINTP "Nº open" "T elapsed"

  printf $FORMATOPRINTP "$(GetNumAperturas $1)" "$(GetTiempoAbierto $1)"

  exit 0
}

function PrintCasoU() {

  printf $FORMATOPRINTU "Usuario" "Nº open"

  for usuario in $1; do

    printf $FORMATOPRINTU "$usuario" "$(GetNumAperturasUser $usuario)"
  done

  exit 0
}

while [[ $1 != "" ]]; do

  case $1 in

    -h | --help)

      usage
      exit 0
    ;;

    -p )

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha especificado PID"
      fi

      pid=$1

      shift
    ;;

    -u )

      shift

      if [[ $1 == "" || $1 == -* ]]; then

        error_exit "No se ha especificado ninguna lista de usuarios"
      fi

      while [[ $1 != -* && $1 != "" ]]; do

        IsValidUser $1
        lista_usuarios="$lista_usuarios $1"
        shift

      done
    ;;

    -* )

      usage
      error_exit "Opción desconocida"
    ;;

    * )

      usage
      error_exit "Argumento desconocido"
    ;;

  esac
done

if [[ ! -z $pid && ! -z $lista_usuarios ]]; then

  error_exit "Las opciones -u y -p no son compatibles"
fi

if [[ -z $pid && -z $lista_usuarios ]]; then

  PrintCasoEstandar
fi

if [[ ! -z $pid ]]; then

  PrintCasoP $pid
else

  PrintCasoU "$lista_usuarios"
fi