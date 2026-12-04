cflags = -Wall -Werror -std=c99 -O2 -c

includes = -I ../nodo \
           -I ../lista \
           -I ../arbol

source = $(wildcard *.c)

source_o = $(wildcard *.o)

output = ../../../lib/libHeap.a


build :
	gcc $(cflags) $(source) $(includes)

	-rm -f "$(output)"

	ar rcs $(output) $(source_o)

	@echo "Compilo Exitosamente!!!"


rebuild :
	make clean
	make build


clean :
	rm -f *.o
	rm -f "$(output)"