#!/bin/bash

# sysinfo - un script que informa del estado del sistema

# --Opciones por defecto--

interactive=
filename=~/sysinfo.txt
mostrar_pantalla="N"

# --Estilos--

TEXT_BOLD=$(tput bold) # Negrita
TEXT_ULINE=$(tput sgr 0 1) # Texto subrayado
TEXT_GREEN=$(tput setaf 2) # Texto en verde
TEXT_RED=$(tput setaf 1) # Texto en rojo
TEXT_RESET=$(tput sgr0) # Usar cuando queramos que el texto ya se vea normal

# --Constantes--

TITLE="=== ${TEXT_BOLD}Información del sistema para $HOSTNAME${TEXT_RESET} ==="
RIGHT_NOW=$(date +"%x %r%Z")
TIME_STAMP="Actualizado el $TEXT_GREEN$RIGHT_NOW$TEXT_RESET por $TEXT_BOLD$TEXT_RED$USER$TEXT_RESET"
PROGNAME=$(basename $0)

# --Funciones--

function error_exit() {

  # --------------------------------------------------------
  # Función para salir en caso de error fatal
  # Acepta 1 argumento:
  #   cadena conteniendo un mensaje descriptivo del error
  # --------------------------------------------------------

  echo "${PROGNAME}: ${1:-"Error desconocido"}" 1>&2
  exit 1
}

function comprobar_dependencias() {

  type -P df > /dev/null 2>&1

  if [[ "$?" != "0" ]]; then

    error_exit "El comando df no está instalado"
  fi

  type -P du > /dev/null 2>&1

  if [[ "$?" != "0" ]]; then

    error_exit "El comando du no está instalado"
  fi

  type -P uptime > /dev/null 2>&1

  if [[ "$?" != "0" ]]; then

    error_exit "El comando uptime no está instalado"
  fi
}

function system_info() {

  echo "${TEXT_ULINE}Versión del sistema${TEXT_RESET}"
  uname -a
}


function show_uptime() {

  echo "${TEXT_ULINE}Tiempo de encendido del sistema${TEXT_RESET}"
  uptime
}


function drive_space() {

  echo "${TEXT_ULINE}Información sobre el disco duro del sistema${TEXT_RESET}"
  df
}


function home_space() {

  echo "${TEXT_ULINE}Información sobre el uso del disco duro de los directorios /home${TEXT_RESET}"
  echo
  printf "%15s|%15s|%15s|%15s|\n" "ARCHIVOS" "DIRECTORIOS" "USADO" "DIRECTORIO"

  if [[ "$USER" == "root" ]]; then

    hs_aux="$(du -s /home/* | sort -nr | cut -f 2)"

    for directorio in $hs_aux; do

      hs_usado=$(du -s ${directorio} | cut -f 1)
      hs_num_archivos=$(find ${directorio} -type f | wc -l)
      hs_num_directorios=$(find ${directorio} -type d | wc -l)

      printf "%15s|%15s|%15s|%15s|\n" $hs_num_archivos $hs_num_directorios $hs_usado $directorio
    done

  else

    hs_aux="$(du -s /home/${USER} | sort -nr | cut -f 2)"

    for directorio in $hs_aux; do

      hs_usado=$(du -s ${directorio} | cut -f 1)
      hs_num_archivos=$(find ${directorio} -type f | wc -l)
      hs_num_directorios=$(find ${directorio} -type d | wc -l)

      printf "%15s|%15s|%15s|%15s|\n" $hs_num_archivos $hs_num_directorios $hs_usado $directorio
    done
  fi
}


function usage() {

  echo "usage: sysinfo [-f filename] [-i] [-h]"
}


function write_page() {

cat <<_EOF_
$TITLE

$(system_info)

$(show_uptime)

$(drive_space)

$(home_space)

$TIME_STAMP
_EOF_
}


# --Programa principal--

while [[ "$1" != "" ]]; do

  case $1 in

    -f | --file )

      shift
      filename=$1 
    ;;
    
    -i | --interactive )

      interactive=1 
    ;;

    -h | --help ) 

      usage
      exit 0 
    ;;

    * )

      usage
      error_exit "Opción desconocida"
    ;;

  esac

  shift
done

comprobar_dependencias

if [[ "$interactive" == "1" ]]; then

  echo -n "Mostrar el informe del sistema en pantalla (S/N): "
  read respuesta

  mostrar_pantalla=$respuesta

  if [[ "$respuesta" == "N" ]]; then

    
    echo -n "Introduzca el nombre del archivo [$filename]: "
    read respuesta

    if [[ "$respuesta" != "" ]]; then

      filename=$respuesta
    fi

    if [[ -e $filename ]]; then

      echo "El archivo de destino existe. ¿Sobreescribir? (S/N): "
      read respuesta

      if [[ "$respuesta" == "N" ]]; then

        exit 0
      fi
    fi
  fi
fi

if [[ "$mostrar_pantalla" == "S" ]]; then

  write_page

else 

  write_page > $filename

fi

exit 0