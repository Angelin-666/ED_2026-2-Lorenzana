#include "Lista.h"

Lista inicializarLista(void)
{
	return (Lista){.inicio=NULL,.fin=NULL,.cant=0,.orden=ASCENDENTE};//a peticion de la practica debe iniciar con esta conf de orden
}

void imprimirLista(Lista lista,fn_imprimir imprimir)
{
	Nodo *aux;
	if(!lista.inicio)
	{
		printf("\n Lista vacia");
		return;
	}	
	//formatos para cuadrar tabla
	printf("\n[CANT %zu] Lista:\n\n", lista.cant);
	printf("%-10s%-25s%-10s%-8s\n","MATRICULA","NOMBRE","SEM","PROM");
	printf("--------------------------------------------------------\n");
	aux = lista.inicio;
	while( aux )
	{
		imprimir(aux->dato);
		printf("\n");
		aux = aux->sig;
	}
}

void eliminarLista(Lista *lista,fn_free liberar)
{
	if( !lista->inicio) return;
	Nodo *aux;
	while( lista->inicio)
	{
		aux = lista->inicio;
		lista->inicio = lista->inicio->sig;
		if(liberar)
			liberar(aux->dato);
		free(aux);
	}
	lista->fin = lista->inicio;
	lista->cant = 0;
}

void Insertar(Lista *lista,void *dato)
{
	//se crea apuntador de tipo nodo en el cual se guarda direccion de la creacion de un nuevo nodo
	Nodo *nuevo = crearNodo(dato);
	//caso la lista este vacia
	if(!lista->inicio)
	{
		lista->inicio = lista->fin = nuevo;
		lista->cant++;
		return;
	}
	Nodo *actual = lista->inicio;
	Nodo *anterior = NULL;
	//recorrido con los preajustes de orden para detectar el comportamiento de orden de la lista
    while(actual)
    {
		//Compara el dato actual de la lista contra el nuevo dato a insertar
        int r = lista->comparar(actual->dato, dato);
		
		// Ajusta el resultado según el orden configurado:
		// ASCENDENTE = 1
		// DESCENDENTE = -1
        r *= lista->orden;
		
		// Si ya encontramos una posición donde debe insertarse el nuevo elemento, terminamos el recorrido
        if(r > 0)
            break;
		// Avanza al siguiente nodo guardando la referencia del nodo anterior para poder enlazar posteriormente
        anterior = actual;
        actual = actual->sig;
    }
	
	/* Caso 1:
	No existe un nodo anterior, por lo que el nuevo elemento
	debe insertarse al inicio de la lista. */
	if(anterior == NULL)
	{
		nuevo->sig = lista->inicio;
		lista->inicio = nuevo;
	}
	
	/* Caso 2:
	Se llegó al final del recorrido sin encontrar una posición
	anterior válida, por lo que el nuevo elemento se agrega al final. */
	else if(actual == NULL)
	{
		lista->fin->sig = nuevo;
		lista->fin = nuevo;
	}
	
	/* Caso 3:
	El nuevo elemento debe insertarse entre dos nodos existentes. */
	else
	{
		nuevo->sig = actual;
		anterior->sig = nuevo;
	}
	
	// Incrementa la cantidad de elementos almacenados en la lista
	lista->cant++;


}

void eliminarDato(Lista *lista,void *dato,fn_comparar comparar)
{	
	if(!lista->inicio)
		return;
	
	for(Nodo *ant=NULL,*elim=lista->inicio ; elim ; ant = elim , elim = elim->sig)
	{
		if( comparar( dato , elim->dato ) == 0)
		{
			if( lista->inicio == elim)
				lista->inicio = elim->sig;
			else
				ant->sig = elim->sig;
			if( lista->fin == elim)
				lista->fin = ant;
			free(elim->dato); //libera la estructura alumno
			free(elim); //libera nodo que apuntaba al alumno
			lista->cant--;
			return;
		}
	}	
}

int buscarDato(Lista lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio)
		return 0;
	while(lista.inicio)
	{
		if(comparar( dato, lista.inicio->dato ) == 0)
			return 1;
		lista.inicio = lista.inicio->sig;
	}
	
	return 0;
}

void ordenarLista(Lista *lista,fn_comparar comparar,Orden orden)
{
	lista->comparar = comparar;
	lista->orden = orden;
	if(orden == NINGUNO)
		return;
	for( Nodo *i = lista->inicio ; i ; i = i->sig)
	{
		Nodo *cmp = i;
		for( Nodo *j = i->sig ; j ; j = j->sig)
		{
			if(orden == ASCENDENTE && comparar(cmp->dato,j->dato)>0)
				cmp = j;
			else if(orden == DESCENDENTE && comparar(cmp->dato,j->dato)<0)
				cmp = j;			
		}
		if(cmp!=i)
			swapNodo(i,cmp);
	}
}

void* buscarAlumno(Lista lista,void *dato,fn_comparar comparar)
{
	if(!lista.inicio)
		return NULL;
	while(lista.inicio)
	{
		if(comparar( dato, lista.inicio->dato ) == 0)
			return lista.inicio->dato;
		lista.inicio = lista.inicio->sig;
	}
	
	return NULL;
}