#include "ListaD.h"

ListaD inicializarListaD(void)
{
	return (ListaD){.inicio=NULL,.fin=NULL,.actual= NULL,.cant=0,.orden=NINGUNO,.comparar=NULL,.bucle = FALSE};
}
void insertarOrdenadoD(ListaD *lista,void *dato)
{
	if(!lista->inicio || lista->comparar(dato,lista->inicio->dato) < 0)
		insertarInicioD(lista,dato);
	else if( lista->comparar(dato,lista->fin->dato) > 0)
		insertarFinalD(lista,dato);
	else
	{
		Nodod *nuevo = crearNodod(dato);
		Nodod *q = lista->inicio;
		Nodod *p = q->sig;
		while( lista->comparar(dato,p->dato) > 0) 
		{
			q = p;
			p = p->sig;
		}
		q->sig = nuevo;
		nuevo->ant = q;
		nuevo->sig = p;
		p->ant = nuevo;
		lista->cant++;
	}	
}


void imprimirListaIFD(ListaD lista,fn_imprimir imprimir)
{
	int pos=0;
	if(!lista.inicio) return;
	Nodod *aux = lista.inicio;
	do
	{
		printf("\n");
		printf("\n[%d] ",pos++);
		printf("-> ");
		imprimir(aux->dato);
		aux = aux->sig;
	}while( aux && aux!= lista.inicio);
}
void imprimirListaFID(ListaD lista,fn_imprimir imprimir)
{
	if(!lista.inicio) return;
	Nodod *aux = lista.fin;
	do
	{
		printf("\n");
		imprimir(aux->dato);
		aux = aux->ant;
	}while( aux && aux!= lista.fin);
}


//retorna el nodo de la posicion indicada
Nodod *obtenerNodo(ListaD lista,size_t pos)
{
    Nodod *aux = lista.inicio;

    size_t i = 0;

    while(aux && i < pos)    
	{
        aux = aux->sig;
		i++;
    }

    return aux;
}

//elimina registro de memoria de dato indicado de la lista indicada
void eliminarNodo(ListaD *lista,Nodod *elim)
{
    if(!elim)
        return;
    if(elim == lista->actual)
    {
        if(elim->sig)
			lista->actual = elim->sig;
		else
            lista->actual = elim->ant;
	}

    if(elim->ant)
        elim->ant->sig = elim->sig;
    else
		lista->inicio = elim->sig;
	if(elim->sig)
        elim->sig->ant = elim->ant;
    else
		lista->fin = elim->ant;

    free(elim);

    lista->cant--;

    if(lista->cant == 0)
        lista->actual = NULL;
}

	void eliminarListaD(ListaD *lista,fn_free liberar)
{
    Nodod *aux;

    while(lista->inicio)
    {
        aux = lista->inicio;

        lista->inicio = lista->inicio->sig;

        if(liberar)
            liberar(aux->dato);

        free(aux);
    }

    lista->inicio = NULL;
    lista->fin = NULL;
    lista->actual = NULL;

    lista->cant = 0;
}

void insertarInicioD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->sig = lista->inicio;
		lista->inicio->ant = nuevo;
		lista->inicio = nuevo;
	}
	lista->cant++;
}

void insertarFinalD(ListaD *lista,void *dato)
{
	Nodod *nuevo = crearNodod(dato);
	if(!lista->inicio)
		lista->inicio = lista->fin = nuevo;
	else
	{
		nuevo->ant = lista->fin;
		lista->fin->sig = nuevo;
		lista->fin = nuevo;
	}
	lista->cant++;
	
}

//insertar dependiedo la pos indicada
void insertarPosicionD(ListaD *lista,void *dato,size_t pos)
{
    if(pos == 0)
    {
        insertarInicioD(lista,dato);
        return;
    }

    if(pos >= lista->cant)
    {
        insertarFinalD(lista,dato);
        return;
    }

    Nodod *nuevo = crearNodod(dato);

    Nodod *aux = lista->inicio;

    for(size_t i=0 ; i<pos ; i++)
        aux = aux->sig;

    nuevo->ant = aux->ant;
    nuevo->sig = aux;

    aux->ant->sig = nuevo;
    aux->ant = nuevo;

    lista->cant++;
}


void eliminarDatoD(ListaD *lista,void *dato,fn_comparar comparar)
{
	
}

int buscarDatoD(ListaD lista,void *dato,fn_comparar comparar)
{
	Nodod *aux = lista.inicio;

	while(aux)
	{
		if(comparar(dato,aux->dato) == 0)
			return 1;

		aux = aux->sig;
	}

	return 0;
}
void ordenarListaD(ListaD *lista,fn_comparar comparar,Orden orden)
{
	
}