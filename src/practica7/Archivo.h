#ifndef ARCHIVO_H
#define ARCHIVO_H

typedef struct
{
    char nombre[50];
    int paginas;

}Archivo;

Archivo *crearArchivo(
    char *nombre,
    int paginas
);

void imprimirArchivo(
    void *dato
);

int compararArchivo(
    void *pa,
    void *pb
);

#endif