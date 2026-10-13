#!/bin/bash

# Formato de un for:

# for variable in ; do

#   comandos
# done

# Ejemplo:

# IFS=:  Esto dice que el separador de las palabras del for va a ser : en vez del espacio como por defecto, pero deberiamos guardar
# el contenido que queremos analizar en una variable
for palabra in a b c d feo hola; do

  echo $palabra
done