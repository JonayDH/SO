#!/bin/bash

echo "ejemplo de if"

if [[ $USER == pepe ]]; then
  echo "se ejecuto correctamente"
else
  echo "se produjo un error"
fi