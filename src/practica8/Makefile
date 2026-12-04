cflags = -std=c99 -O2

dflags = -std=c99 -g

includes = -I ../iostring \
           -I ../datastructures/tablashash/cuadratica \
           -I ../datastructures/heap \
           -I ../datastructures/arbol \
           -I ../datastructures/lista \
           -I ../datastructures/nodo

libs = ../../lib \
       -liostring \
       -lHashQ \
       -lHeap \
       -lArbol \
       -lLista

source = $(wildcard *.c)

output = ../../bin/practica8


build :
	gcc $(cflags) $(source) -o $(output) $(includes) -L $(libs)
	@echo "Compilo Exitosamente!!!"

run :
	$(output)