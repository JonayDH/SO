#!/bin/bash

PROGNAME="$(basename "$0")"

function error_exit() {

#	--------------------------------------------------------------
#	Función para salir en caso de error fatal
#		Acepta 1 argumento:
#			cadena conteniendo un mensaje descriptivo del error
#	--------------------------------------------------------------

  echo "${PROGNAME}: ${1:-Error desconocido}" >&2
  exit 1
}

function GetOcupacion(){

  du -c $HOME | tail -n 1 | awk '{print $1}' 
}

#tail -n 1
#tail -n +2
#head -n 1
#head -n -1  

function rutadu() {

  which du 2> /dev/null

  if [[ $? != 0 ]]; then

    error_exit "No se encontró ruta de du"
  fi
}

echo "Bienvenido ${USER}"

rutadu

GetOcupacion

