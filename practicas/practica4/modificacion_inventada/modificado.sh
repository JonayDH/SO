#!/bin/bash

# sysinfo - un script que informa del estado del sistema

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
  echo

  if [[ $(df | tr -s ' ' | cut -d ' ' -f 5 | tail -n+2 | tr -d '%' | grep -E '8[0-9]|9[0-9]|100' | wc -l) -lt 1 ]]; then


    echo "${TEXT_BOLD}Muy bien, no hay una partición ocupando mucho espacio${TEXT_RESET}"
  else

    echo "${TEXT_BOLD}Muy mal, hay una partición ocupando mucho espacio${TEXT_RESET}"
  fi
}


function home_space() {

  echo "${TEXT_ULINE}Información sobre el uso del disco duro de los directorios /home${TEXT_RESET}"
  echo
  echo "USADO / DIRECTORIO"
  if [[ $USER = root ]]; then

    du -s /home/* | sort -nr
  else

    du -s /home/${USER}
  fi
}


# --Programa principal--

cat << _EOF_
$TITLE

$(system_info)

$(show_uptime)

$(drive_space)

$(home_space)

$TIME_STAMP
_EOF_

exit 0