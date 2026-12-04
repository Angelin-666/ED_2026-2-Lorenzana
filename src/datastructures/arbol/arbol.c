#include "arbol.h"

//FUNCIONES RECURSIVAS SOLO PARA TOMAR EL CONCEPTO DE BASE (MAS ADELANTE SE DESACTIVARAN PARA SU IMPLEMENTACION DINAMICA)


/*
size_t altura(Arbol arbol)
{
	Arbol arbol_izq,arbol_dch;
	size_t hd,hi;
	if(!arbol.raiz) 
		return 0;
	if(!arbol.raiz->izq && !arbol.raiz->dch)
		return 1;
	arbol_izq.raiz = arbol.raiz->izq;
	arbol_dch.raiz = arbol.raiz->dch;
	hi = altura(arbol_izq);
	hd = altura(arbol_dch);
	if( hi>hd )
		return hi + 1;
	else
		return hd + 1;
}
*/

/*
void imprimir_arbol(Nodoa* nodo, int nivel,fn_imprimir imprimir)
{
    int i;
    if (nodo != NULL)
        {
        printf(" ");
		imprimir(nodo->dato);
        if(nodo->dch)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____R ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->dch, nivel + 1,imprimir);
        }
        if(nodo->izq)
        {
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                printf(" |      ");
                //printf(" |      ");
            }
            printf("\n");
            for (i = 0; i < nivel+1; i++)
            {
                if(i==nivel)
                    printf(" |____L ");
                else
                    printf(" |      ");
            }
            imprimir_arbol(nodo->izq, nivel + 1,imprimir);
        }
    }
}*/

/*
void preorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	printf(" ");
	imprimir(raiz->dato);
	preorden(raiz->izq,imprimir);
	preorden(raiz->dch,imprimir);
}

void orden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	orden(raiz->izq,imprimir);
	printf(" ");
	imprimir(raiz->dato);
	orden(raiz->dch,imprimir);	
}


void inverso(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	inverso(raiz->dch,imprimir);	
	printf(" ");
	imprimir(raiz->dato);
	inverso(raiz->izq,imprimir);
}

void postorden(Nodoa *raiz,void (*imprimir)(void*))
{
	if(!raiz)
		return;
	postorden(raiz->izq,imprimir);
	postorden(raiz->dch,imprimir);
	printf(" ");
	imprimir(raiz->dato);	
}

Nodoa *reconstruir(void **datos,int inicio,int fin)
{
    if(inicio > fin)
        return NULL;
    int medio =(inicio + fin) / 2;
    Nodoa *raiz = crearNodoa(datos[medio]);
    raiz->izq = reconstruir(datos,inicio,medio - 1);
    raiz->dch = reconstruir(datos,medio + 1,fin);
    return raiz;
}
*/







//FUNCIONES DINAMICAS (VERSIONES FINALES)


//Funcion para extraer altura de arbol
size_t alturaI(Arbol arbol)
{
	size_t max_altura = 0;
	
	if (!arbol.raiz)
		return max_altura;

	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			//SE RECORREN LOS HIJOS IZQUIERDOS
			// Apilar nodo padre antes del bajar
			push(&pila, actual);
			
			// Actualizar la altura máxima según la profundidad de la pila
			if (pila.cant > max_altura)
				max_altura = pila.cant;
			
			actual = actual->izq;
		}
		else
		{
			//Se consulta el padre
			Nodoa *padre = peek(pila);
			
			// Si existe hijo derecho y aún no lo hemos visitado, recorrer
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
			{
				actual = padre->dch;
			}
			else
			{
				// Remover si ya se recorrieron los hijos
				ultimo_visitado = pop(&pila);
			}
		}
	}

	return max_altura;
}

/*
Funciones para los diferentes tipos de mostrar un arbol
*/

void preordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			printf(" ");
			imprimir(actual->dato);
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = pop(&pila);
		}
	}
}


void ordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = pop(&pila);			
			printf(" ");
			imprimir(padre->dato);
            printf("\n");
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
				ultimo_visitado = padre;
		}
	}
}

void postordenI(Arbol arbol,fn_imprimir imprimir)
{
	if (!arbol.raiz)
		return ;
	Pila pila = inicializarPila(-1);
	Nodoa *actual = arbol.raiz;
	Nodoa *ultimo_visitado = NULL;

	while (actual != NULL || !pilaVacia(pila))
	{
		if (actual != NULL)
		{
			push(&pila, actual);
			actual = actual->izq;
		}
		else
		{
			Nodoa *padre = peek(pila);			
			if (padre->dch != NULL && ultimo_visitado != padre->dch)
				actual = padre->dch;
			else
			{
				printf(" ");
				imprimir(padre->dato);
				ultimo_visitado = pop(&pila);
			}
		}
	}
}

void inversoI(Arbol arbol,fn_imprimir imprimir)
{
    if(!arbol.raiz)
        return;

    Pila pila = inicializarPila(-1);

    Nodoa *actual = arbol.raiz;

    while(actual || !pilaVacia(pila))
    {
        if(actual)
        {
            push(&pila,actual);

            actual = actual->dch;
        }
        else
        {
            Nodoa *padre = pop(&pila);

            printf(" ");
            imprimir(padre->dato);

            actual = padre->izq;
        }
    }
}
 
//Funcion inicial llamada desde Main.c para mostrar el arbol en sus diferentes tipos de orden
void imprimirOrden(Arbol arbol,fn_imprimir imprimir,int opcion)
{
	switch(opcion)
	{
		case PREORDEN: 
			//preorden(arbol.raiz,imprimir);
			preordenI(arbol,imprimir);
			break;
		case ORDEN: 
			//orden(arbol.raiz,imprimir);
			ordenI(arbol,imprimir);
			break;
		case INVERSO: 
			inversoI(arbol,imprimir);
			break;
		case POSTORDEN: 
			//postorden(arbol.raiz,imprimir);			
			postordenI(arbol,imprimir);
			break;
	}
}

//Funcion auxiliar para imprimirArbol()
NodoImpresion *crearNodoImpresion(Nodoa *nodo,int nivel,char lado)
{
    NodoImpresion *nuevo = calloc(1,sizeof(NodoImpresion));

    nuevo->nodo = nodo;
    nuevo->nivel = nivel;
    nuevo->lado = lado;

    return nuevo;
}

//Funcion para imprimir visualmente un arbol
void imprimirArbol(Arbol arbol,fn_imprimir imprimir)
{
    if(!arbol.raiz)
        return;

    Pila pila = inicializarPila(-1);

    push(&pila,crearNodoImpresion(arbol.raiz,0,' ')
    );

    while(!pilaVacia(pila))
    {
        NodoImpresion *actual =pop(&pila);

        for(int i=0;i<actual->nivel;i++)
            printf(" |      ");

        if(actual->lado == 'R')
            printf(" |____R ");
        else if(actual->lado == 'L')
            printf(" |____L ");

        imprimir(actual->nodo->dato);
        printf("\n");

        /* apilar izquierdo primero */
        if(actual->nodo->izq)
        {
            push(&pila,crearNodoImpresion(actual->nodo->izq,actual->nivel+1,'L'));
        }

        /* luego derecho */
        if(actual->nodo->dch)
        {
            push(&pila,crearNodoImpresion(actual->nodo->dch,actual->nivel+1,'R'));
        }

        free(actual);
    }
}

//Funcion para insertar nuevo valor siguiendo un criterio (raiz->izq->der)
void insertarArbol(Arbol *arbol,void *dato,fn_comparar comparar)
{
    Nodoa *nuevo = crearNodoa(dato);

    if(!arbol->raiz)
    {
        arbol->raiz = nuevo;
        arbol->cant++;
        return;
    }

    Nodoa *actual = arbol->raiz;

    while(TRUE)
    {
        if(comparar(dato,actual->dato) < 0)
        {
            if(!actual->izq)
            {
                actual->izq = nuevo;
                break;
            }

            actual = actual->izq;
        }
        else
        {
            if(!actual->dch)
            {
                actual->dch = nuevo;
                break;
            }

            actual = actual->dch;
        }
    }

    arbol->cant++;
}


Nodoa *buscarNodo(Arbol arbol,void *dato,fn_comparar comparar)
{
    Nodoa *actual = arbol.raiz;

    while(actual)
    {
        int cmp = comparar(dato,actual->dato);

        if(cmp == 0)
            return actual;

        if(cmp < 0)
            actual = actual->izq;
        else
            actual = actual->dch;
    }

    return NULL;
}

//Funcion para eliminar un dato en el arbol (sin importar donde se encunetre)
void eliminarArbol(Arbol *arbol,void *dato,fn_comparar comparar)
{
    Nodoa *actual = arbol->raiz;
    Nodoa *padre = NULL;

    /* localizar nodo */

    while(actual)
    {
        int cmp = comparar(dato,actual->dato);

        if(cmp == 0)
            break;

        padre = actual;

        if(cmp < 0)
            actual = actual->izq;
        else
            actual = actual->dch;
    }

    if(!actual)
        return;
    /* CASO 3: dos hijos */
    if(actual->izq && actual->dch)
    {
        Nodoa *padreSuc = actual;
        Nodoa *suc = actual->dch;

        while(suc->izq)
        {
            padreSuc = suc;
            suc = suc->izq;
        }

        void *aux = actual->dato;
        actual->dato = suc->dato;
        suc->dato = aux;

        actual = suc;
        padre = padreSuc;
    }
    /* CASO 1 y 2 */
    Nodoa *hijo = NULL;

    if(actual->izq)
        hijo = actual->izq;
    else
        hijo = actual->dch;

    if(!padre)
    {
        arbol->raiz = hijo;
    }
    else if(padre->izq == actual)
    {
        padre->izq = hijo;
    }
    else
    {
        padre->dch = hijo;
    }
    free(actual->dato);
    free(actual);
    arbol->cant--;
}

//Guarda los datos ordenados
void guardarOrden(Nodoa *raiz,void **datos,int *indice)
{
    Pila pila = inicializarPila(-1);
    Nodoa *actual = raiz;
    while(actual || !pilaVacia(pila))
    {
        if(actual)
        {
            push(&pila,actual);
            actual = actual->izq;
        }
        else
        {
            actual = pop(&pila);
            datos[*indice] = actual->dato;
            (*indice)++;
            actual = actual->dch;
        }
    }
}

//Construye arbol balanceado
Nodoa *reconstruir(void **datos,int inicio,int fin)
{
    if(inicio > fin)
        return NULL;
    int medio =(inicio + fin) / 2;
    Nodoa *raiz = crearNodoa(datos[medio]);
    raiz->izq = reconstruir(datos,inicio,medio - 1);
    raiz->dch = reconstruir(datos,medio + 1,fin);
    return raiz;
}

//Libera los nodos viejos


//Equilibra arbol
void equilibrarArbol(Arbol *arbol,fn_comparar comparar)
{
    if(!arbol->raiz)
        return;
    int cantidad = arbol->cant;
    void **datos = calloc(cantidad,sizeof(void*));
    int indice = 0;
    guardarOrden(arbol->raiz,datos,&indice);
    liberarNodos(arbol->raiz);
    arbol->raiz = NULL;
    arbol->cant = 0;
    int inicio[100];
    int fin[100];
    int tope = -1;
    inicio[++tope] = 0;
    fin[tope] = cantidad - 1;
    while(tope >= 0)
    {
        int ini = inicio[tope];
        int f = fin[tope];
        tope--;
        if(ini > f)
            continue;
        int medio = (ini + f +1) / 2;
        insertarArbol(arbol,datos[medio],comparar);
        /*
        Derecha primero
        para que Izquierda salga primero
        al ser una pila
        */
        inicio[++tope] = medio + 1;
        fin[tope] = f;
        inicio[++tope] = ini;
        fin[tope] = medio - 1;
    }
    free(datos);
}

void liberarNodos(Nodoa *raiz)
{
    if(!raiz)
        return;

    Pila pila = inicializarPila(-1);

    push(&pila,raiz);

    while(!pilaVacia(pila))
    {
        Nodoa *actual = pop(&pila);

        if(actual->izq)
            push(&pila,actual->izq);

        if(actual->dch)
            push(&pila,actual->dch);

        free(actual);
    }
}

//Al terminar programa
void liberarArbol(Nodoa *raiz)
{
    if(!raiz)
        return;
    Pila pila = inicializarPila(-1);
    push(&pila,raiz);
    while(!pilaVacia(pila))
    {
        Nodoa *actual = pop(&pila);
        if(actual->izq)
            push(&pila,actual->izq);
        if(actual->dch)
            push(&pila,actual->dch);
        free(actual->dato);
        free(actual);
    }
}















