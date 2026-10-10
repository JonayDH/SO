#!/bin/bash

number=0

while [[ $number -lt 10 ]]; do

  echo "Number = $number"
  number=$((number + 1))
done

# Si usamos until en vez de while la lógica es al revés, hasta que no se cumpla que $number sea menor que 10 ejecutamos el bucle