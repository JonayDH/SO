#!/bin/bash

function escribir() {

  for parametro in $@; do

    echo $parametro
  done

}

echo "Parámetros posicionales"
echo '$0 = ' $0
echo '$1 = ' $1
echo '$2 = ' $2
echo '$3 = ' $3
echo '$@ = ' $@

shift

echo "Parámetros posicionales"
echo '$0 = ' $0
echo '$1 = ' $1
echo '$2 = ' $2
echo '$3 = ' $3
echo '$@ = ' $@

escribir $2 $1 $3 # Pasar parámetros a funciones

# Al usar shift el parámetro dos pasar a ser el 1, el 3 pasa a ser el 2 y así, pero el $0 no cambia.
# Esto nos permite poder usar más parámetros posicionales que los 10 que hay por defecto.