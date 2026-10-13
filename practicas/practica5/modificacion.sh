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

# --Funciones--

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
  echo "USADO / DIRECTORIO"
  if [[ "$USER" == "root" ]]; then

    du -s /home/* | sort -nr
  else

    du -s /home/${USER}
  fi
}


function usage() {

  echo "usage: sysinfo [-f filename] [-i] [-h] [-c]"
}

function contar_procesos() {

  aux=$(cat /etc/passwd | cut -d ":" -f 1 | sort | uniq)

  for usuario in $aux; do

    aux2=$(ps -u $usuario | wc -l)
    
    echo $usuario $((aux2 - 1))

  done

  echo $num_process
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
      exit 1 
    ;;

    -c )

      contar_procesos
    ;;

    * )

      usage
      exit 1
    ;;

  esac

  shift
done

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

        exit 1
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