#ifndef ARBOL_H
#define ARBOL_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>
#include <Pila.h>


#define PREORDEN 1
#define ORDEN 2
#define POSTORDEN 3
#define INVERSO 4
#define IZQUIERDA 0
#define DERECHA 1

typedef struct
{
	Nodoa *raiz;
	size_t cant;
	Orden orden;
}Arbol;

typedef struct
{
    Nodoa *nodo;
    int nivel;
    char lado;
} NodoImpresion;


size_t altura(Arbol);
size_t alturaI(Arbol);
void imprimirOrden(Arbol arbol,fn_imprimir,int opcion);
void imprimirArbol(Arbol arbol,fn_imprimir imprimir);
void imprimirArbol(Arbol arbol,fn_imprimir imprimir);

void insertarArbol(Arbol *arbol,void *dato,fn_comparar comparar);
Nodoa *buscarNodo(Arbol arbol,void *dato,fn_comparar comparar);
void eliminarArbol(Arbol *arbol,void *dato,fn_comparar comparar);

void guardarOrden(Nodoa *raiz,void **datos,int *indice);
void equilibrarArbol(Arbol *arbol,fn_comparar comparar);
//Nodoa *reconstruir(void **datos,int inicio,int fin);
void liberarNodos(Nodoa *raiz);
void equilibrarArbol(Arbol *arbol,fn_comparar comparar);
void liberarArbol(Nodoa *raiz);
#endif