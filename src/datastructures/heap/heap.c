#include "heap.h"

void insertarHeap(Heap *heap,void *dato)
{
	if( heap->cant!= 0)
	{
		//Agregar
		void **aux = NULL;
		while(!aux)
		{
			aux = realloc(heap->datos, (heap->cant+1)*sizeof(void*));
		}
		heap->datos = aux;
	}
	else
	{
		//Crear
		heap->datos = calloc(1,sizeof(void*));
	}
	heap->datos[ heap->cant++] = dato;
	//HEAPIFY
	heapify_up(heap);
}

void* removerHeap(Heap *heap)
{
    void *dato = NULL;

    if(heap->cant)
    {
        dato = heap->datos[0];

        heap->datos[0] =heap->datos[--heap->cant];

        heap->datos =realloc(heap->datos,heap->cant*sizeof(void*));

        if(heap->cant > 0)
        {
            heapify_down(heap);
        }
    }

    return dato;
}



void imprimirHeap(Heap *heap,fn_imprimir imprimir)
{
	printf("\n HEAP:");
	for(int i=0;i< heap->cant ; i++)
	{
		printf(" ");
		imprimir(heap->datos[i]);
	}
}


void intercambios(Heap *heap,Pila pila, int *arrNum)
{
	while(!pilaVacia(pila))
	{
		int padre = *(int*)pop(&pila);
		int cambio = padre;
		int izq = 2*padre+1;
		int dch = 2*padre+2;
		if( dch < heap->cant && heap->comparar(heap->datos[dch],heap->datos[cambio]) == heap->type )
			cambio = dch;
		if( heap->comparar(heap->datos[izq],heap->datos[cambio])  == heap->type)
			cambio = izq;
		if( cambio != padre)
		{
			void *aux = heap->datos[padre];
			heap->datos[padre] =  heap->datos[cambio];
			heap->datos[cambio] =  aux;
			if( cambio < heap->cant/2 )
				push(&pila,&arrNum[cambio]);
		}
	}
}


void heapify_up(Heap *heap)
{
	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(int i = 0; i < heap->cant/2 ; i++)
	{
		arrNum[i]=i;
		push(&pila,&arrNum[i]);
	}
	intercambios(heap,pila,arrNum);	
	free(arrNum);	
}


void heapify_down(Heap *heap)
{
	if(heap->cant <= 1)
    	return;

	int *arrNum = calloc((heap->cant/2),sizeof(int));
	Pila pila = inicializarPila(-1);
	for(int i = 0; i < heap->cant/2 ; i++)
		arrNum[i]=i;
	push(&pila,&arrNum[0]);
	intercambios(heap,pila,arrNum);	
	free(arrNum);	
}

void *eliminarHeap(Heap *heap,int indice)
{
    if(indice < 0 ||indice >= heap->cant)
        return NULL;

    void *dato =heap->datos[indice];
    heap->datos[indice] =heap->datos[heap->cant-1];
    heap->cant--;
    heap->datos =realloc(heap->datos,heap->cant*sizeof(void*));
    heapify_down(heap);
    return dato;
}

void vaciarHeap(Heap *heap,fn_free liberar)
{
    while(heap->cant)
    {
        liberar(removerHeap(heap));
    }
    free(heap->datos);
    heap->datos = NULL;
}

void heapify(Heap *heap)
{
    heapify_up(heap);
}
//Construccion del arbol temporal
Nodoa *crearArbolHeap(Heap *heap,int indice)
{
    if(indice >= heap->cant)
        return NULL;

    Nodoa *raiz =crearNodoa(heap->datos[indice]);
    raiz->izq =crearArbolHeap(heap,2*indice+1);
    raiz->dch =crearArbolHeap(heap,2*indice+2);
    return raiz;
}
//Liberar unicamente nodos
void liberarArbolHeap(Nodoa *raiz)
{
    if(!raiz)
        return;

    liberarArbolHeap(raiz->izq);
    liberarArbolHeap(raiz->dch);
    free(raiz);
}
//Mostrar arbol
void imprimirHeapArbol(Heap *heap,fn_imprimir imprimir)
{
    if(!heap->cant)
    {
        printf("\nHEAP VACIO");
        return;
    }

    Arbol arbol = {0};
    arbol.raiz =crearArbolHeap(heap,0);
    imprimirArbol(arbol,imprimir);
    liberarArbolHeap(arbol.raiz);
}