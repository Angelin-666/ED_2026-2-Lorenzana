#include "Cola.h"

Cola *crearCola(void)
{
	return (Cola*)calloc(1,sizeof(Cola));
}

Cola inicializarCola(void)
{
	return (Cola)
	{
		.inicio=NULL,
		.fin=NULL,
		.actual=NULL,
		.cant=0,
		.bucle=FALSE
	};
}

void enqueue(Cola *cola,void *dato)
{
	Nodod *nuevo = crearNodod(dato);

	if(!cola->inicio)
	{
		cola->inicio = cola->fin = cola->actual = nuevo;
		cola->cant++;
		return;
	}

	nuevo->ant = cola->fin;

	cola->fin->sig = nuevo;

	cola->fin = nuevo;

	cola->cant++;
}

void enqueueN(Cola *cola,Nodo* nodo)
{
	
}

void* dequeue(Cola *cola)
{
	Nodo *aux = NULL;
	return aux;	
}

Nodo* dequeueN(Cola *cola)
{
	Nodo *aux = NULL;
	return aux;
}

void imprimirCola(Cola cola,fn_imprimir imprimir)
{
	if(!cola.inicio)
	{
		printf("\nCola vacia");
		return;
	}

	int pos = 0;

	for(Nodod *aux = cola.inicio ; aux ; aux = aux->sig)
	{
		printf("\n[%d] ",pos++);

		if(aux == cola.actual)
			printf("-> ");

		imprimir(aux->dato);
	}
}

void eliminarCola(Cola *cola,fn_free liberar)
{
	
}

int buscarDatoCola(Cola cola,void *dato,fn_comparar comparar)
{
	return 0;
}

/*Nodod *obtenerNodo(Cola cola,int pos)
{
    int i=0;

    for(Nodod *aux=cola.inicio;
        aux;
        aux=aux->sig,i++)
    {
        if(i==pos)
            return aux;
    }

    return NULL;
}

void eliminarNodo(Cola *cola,Nodod *elim)
{
    if(!elim)       
		return;

    if(elim == cola->actual)
    {
        if(elim->sig)
            cola->actual = elim->sig;
        else
            cola->actual = elim->ant;
    }

    if(elim->ant)
        elim->ant->sig = elim->sig;
    else
        cola->inicio = elim->sig;

    if(elim->sig)
        elim->sig->ant = elim->ant;
    else
        cola->fin = elim->ant;

    free(elim);

    cola->cant--;

    if(!cola->cant)
		cola->actual = NULL;
}*/