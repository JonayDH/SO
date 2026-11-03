#!/bin/bash

echo -n "Introduce un número del 1 al 3: "
read numero

case $numero in

  1 ) echo "Es un uno." ;;
  2 ) echo "Es un dos." ;;
  3 ) echo "Es un tres." ;;

  [[:lower:]] | [[:upper:]] ) echo "Introduciste una letra ($numero)" ;;

  * ) echo "No esta dentro del rango que te he pedido" ;;
esac