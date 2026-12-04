#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Archivo.h"

Archivo *crearArchivo(
    char *nombre,
    int paginas
)
{
    Archivo *nuevo =
        calloc(
            1,
            sizeof(Archivo)
        );

    strcpy(
        nuevo->nombre,
        nombre
    );

    nuevo->paginas =
        paginas;

    return nuevo;
}

void imprimirArchivo(
    void *dato
)
{
    Archivo *archivo =
        dato;

    printf(
        "[%s | %d pags]",
        archivo->nombre,
        archivo->paginas
    );
}

int compararArchivo(
    void *pa,
    void *pb
)
{
    Archivo *a = pa;
    Archivo *b = pb;

    if(a->paginas < b->paginas)
        return -1;

    if(a->paginas > b->paginas)
        return 1;

    return 0;
}