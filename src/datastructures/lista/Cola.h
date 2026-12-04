#ifndef COLA_H
#define COLA_H

#include <stdio.h>
#include <stdlib.h>
#include <Nodo.h>

typedef struct
{
	Nodod *inicio;
	Nodod *fin;
	Nodod *actual;
	size_t cant;
	int bucle;
}Cola;

Cola *crearCola(void);
Cola inicializarCola(void);
void enqueueN(Cola *cola,Nodo* nodo);
void enqueue(Cola *cola,void *dato);
Nodo* dequeueN(Cola *cola);
void imprimirCola(Cola cola,fn_imprimir imprimir);
void eliminarCola(Cola *cola,fn_free liberar);
int buscarDatoCola(Cola cola,void *dato,fn_comparar comparar);
//Nodod *obtenerNodo(Cola,int);
//void eliminarNodo(Cola *,Nodod *);

#endif