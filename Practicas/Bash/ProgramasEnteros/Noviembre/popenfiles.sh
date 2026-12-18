#!/bin/bash
# Jonay Déniz Hernández

# --- Variables ---

opcionf=""
ordenado=""
procesos=$(ps --no-header | awk '{print $1}')
directorio=""

# --- Constantes ---

PROGNAME="$(basename "$0")"
SORT_FILE=$(mktemp -t tmp.XXXXXXXXXX.popenfiles.$$)
trap 'rm -f "$SORT_FILE"' EXIT

# --- Funciones ---

# Función de la pregunta 1, apartado a

function error_exit() {

  echo "${PROGNAME}: ${1:-Error desconocido}" >&2
  exit 1
}

# Función de la pregunta 1, apartado a

function usage() {

  echo "popenfiles [-h] [-d dir] [-f] [-sc]"
}

# Función de la pregunta 1, apartado b

function lsofexiste() {

  type lsof > /dev/null 2>&1 /dev/null

  if [[ $? != "0" ]]; then

    error_exit "lsof no está instalado"
  fi
}

# Función de la pregunta 1, apartado c

function FuncionamientoBasico() {

  aux=""

  for proceso in $procesos; do

    aux="$aux,$proceso"
  done

  # esto es una adición para la pregunta 2, apartado a

  if [[ ! -z $OPEN_FILES_COMM ]]; then

    procesos_files=$(ps ax -o pid,comm | grep -w "${OPEN_FILES_COMM}" | awk '{print $1}')

    for proceso in $procesos_files; do

      aux="$aux,$proceso"
    done

  fi

  # esto es una adición tanto para la pregunta 2, apartado b y para la pregunta 2, apartado c.

  if [[ ! -z $directorio ]]; then

    if [[ ! -z $ordenado ]]; then

      lsof -a +d $directorio -p $aux > $SORT_FILE

      cat $SORT_FILE | head -n 1
      cat $SORT_FILE | tail -n +2 | sort -k 1
    else

      lsof -a +d $directorio -p $aux
    fi

  else

    if [[ ! -z $ordenado ]]; then

      lsof -p $aux > $SORT_FILE

      cat $SORT_FILE | head -n 1
      cat $SORT_FILE | tail -n +2 | sort -k 1
    else

      lsof -p $aux
    fi
  fi
}

# Funcion de la pregunta 3, apartado b y pregunta 3, apartado c

function FuncionamientoF() {

  aux=""

  for proceso in $procesos; do

    aux="$aux,$proceso"
  done

  if [[ ! -z $OPEN_FILES_COMM ]]; then

    procesos_files=$(ps ax -o pid,comm | grep -w "${OPEN_FILES_COMM}" | awk '{print $1}')

    for proceso in $procesos_files; do

      aux="$aux,$proceso"
    done

  fi

  if [[ ! -z $directorio ]]; then

    resultado_lsof=$(lsof -a +d $directorio -p $aux -F n)

    for linea in $resultado_lsof; do

      check_n=$(echo $linea | cut -c1-2)
      check_ruta=$(echo $linea | cut -c2-)

      echo $linea

      if [[ $check_n = "n/" ]]; then

        get_mod_time $check_ruta > /dev/null 2>&1

        if [[ $? != "0" ]]; then

          echo "wNoModificationDate"
        else 

          echo "y$(get_mod_time ${check_ruta})"
        fi
      fi
    done

  else

    resultado_lsof=$(lsof -p $aux -F n)

    for linea in $resultado_lsof; do

      check_n=$(echo $linea | cut -c1-2)
      check_ruta=$(echo $linea | cut -c2-)

      echo $linea

      if [[ $check_n = "n/" ]]; then

        get_mod_time $check_ruta > /dev/null 2>&1

        if [[ $? != "0" ]]; then

          echo "wNoModificationDate"
        else 

          echo "y$(get_mod_time ${check_ruta})"
        fi
      fi
    done
  fi
}

# Función auxiliar para la pregunta 2, apartado b

function ExisteDirectorio() {

  if [[ ! -d $1 ]]; then

    error_exit "El directorio no existe"
  fi
}

# Función de la pregunta 3, apartado a

function get_mod_time() {

  stat -c "%y" $1 2> /dev/null

  if [[ $? != "0" ]]; then

    return 1
  fi

  return 0
}

# --- Programa principal ---

while [[ $1 != "" ]]; do

  case $1 in

    -h )

      usage
      exit 0
    ;;

    -d )

      shift

      if [[ $1 = "" || $1 = -* ]]; then

        error_exit "No se ha especificado directorio"
      fi

      ExisteDirectorio $1
      directorio=$(realpath $1)

      shift
    ;;

    -f )

      opcionf="1"

      shift
    ;;

    -sc )

      ordenado="1"

      shift
    ;;

    -* )

      error_exit "Opción desconocida"
    ;;

    * )

      error_exit "Argumento inválido"
    ;;

  esac
done

if [[ ! -z $opcionf && ! -z $ordenado ]]; then

  error_exit "la opción -f y -sc son incompatibles"
fi

if [[ $opcionf != "1" ]]; then

  FuncionamientoBasico
else
  
  FuncionamientoF
fi