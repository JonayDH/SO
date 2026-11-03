#!/bin/bash

function GetFirstTen() {
  
  find -type f | sort | head -n 10 # Muestra los 10 primeros ficheros del directorio actual en orden alfabético sin contar los directorios que hay dentro de él
}

GetFirstTen > log.txt