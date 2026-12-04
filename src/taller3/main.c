#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Pila.h>
#include <Nodo.h>

int *crearEntero(int valor);

void imprimirEntero(void *dato);

void ordenarPila(Pila *pila);

int main(void)
{
    Pila pila =
        inicializarPila(-1);

    int opc;
    int numero;

    do
    {
		system("clear");
        printf("\n----- TALLER 3 -----");
        printf("\n1. Agregar numero");
        printf("\n2. Mostrar pila");
        printf("\n3. Ordenar pila");
        printf("\n4. Salir");

        inputEntero(
            "\nOpcion: ",
            &opc
        );

        switch(opc)
        {
            case 1:
				system("clear");
                inputEntero(
                    "\nNumero: ",
                    &numero
                );

                push(
                    &pila,
                    crearEntero(numero)
                );
				
                break;

            case 2:
				system("clear");
                printf("\nPILA:\n");

                imprimirPila(
                    pila,
                    imprimirEntero
                );
				getchar();
                break;

            case 3:
				system("clear");
                ordenarPila(
                    &pila
                );

                printf(
                    "\nPila ordenada."
                );
				getchar();
                break;

            case 4:
                break;
        }

    }while(opc != 4);
    eliminarPila(&pila,free);
	
	system("clear");
    return 0;
}

int *crearEntero(int valor)
{
    int *nuevo =calloc(1,sizeof(int));
    *nuevo = valor;
    return nuevo;
}

void imprimirEntero(void *dato)
{
    printf("%d ",*(int*)dato);
}



void ordenarPila(Pila *pila)
{
    Pila aux = inicializarPila(-1);

    while(!pilaVacia(*pila))
    {
        int *temp = pop(pila);

        while(!pilaVacia(aux) && *(int*)peek(aux) > *temp)
        {
            push(pila,pop(&aux));
        }
		push(&aux,temp);
    }

    while(!pilaVacia(aux))
    {
        push(pila,pop(&aux));
    }
}