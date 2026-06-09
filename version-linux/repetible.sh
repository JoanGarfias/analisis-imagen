#!/bin/bash

# Archivo de salida
OUT="resultados.txt"

# Vaciar archivo antes de comenzar
> "$OUT"

# Ejecutar 100 veces
for i in $(seq 1 100)
do
    tiempo=$(./bmp muy_grande.bmp 50)

    echo "$tiempo" >> "$OUT"
done

echo "Resultados guardados en $OUT"
