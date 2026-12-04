#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <arbol.h>
#include <Nodo.h>

int *crearEntero(int num);
void imprimir(void *dato);
int compararEntero(void *a,void *b);

int main(void)
{
    Arbol arbol = {0};

    int opcion;
    int numero;

    do
    {
		system("clear");
        printf("\n\n===== ARBOL BINARIO =====");
        printf("\n1. Insertar en Arbol");
        printf("\n2. Eliminar dato");
        printf("\n3. Equilibrar Arbol");
        printf("\n4. Mostrar Arbol");
        printf("\n5. Terminar");
        
        inputEntero("\nOpcion: ",&opcion);

        switch(opcion)
        {
            case 1:
				system("clear");
                inputEntero("\nNumero: ",&numero);
                insertarArbol(&arbol,crearEntero(numero),compararEntero);
                break;

            case 2:
				system("clear");
                inputEntero("\nNumero a eliminar: ",&numero);
                eliminarArbol(&arbol,&numero,compararEntero);
                break;

            case 3:
				system("clear");
                equilibrarArbol(&arbol,compararEntero);
                printf("\nArbol equilibrado");
                break;

            case 4:
				system("clear");
                printf("\n\nALTURA: %ld",alturaI(arbol));
                printf("\n\nPREORDEN");

                imprimirOrden(arbol,imprimir,PREORDEN);

                printf("\n\nORDEN");imprimirOrden(arbol,imprimir,ORDEN);

                printf("\n\nPOSTORDEN");
				imprimirOrden(arbol,imprimir,POSTORDEN);

                printf("\n\nARBOL\n");

                imprimirArbol(arbol,imprimir);
				getchar();
                break;

            case 5:
				system("clear");
                printf("\nTerminando...");
				liberarArbol(arbol.raiz);
                break;

            default:
				
                printf("\nOpcion invalida");
        }

    }while(opcion != 5);
	system("clear");
    printf("\n\nFIN DE PROGRAMA\n\n");
    return 0;
}

int *crearEntero(int num)
{
    int *dato = calloc(1,sizeof(int));
    *dato = num;
    return dato;
}

void imprimir(void *dato)
{
    printf("%d",*(int*)dato);
}

int compararEntero(void *a,void *b)
{
    return *(int*)a - *(int*)b;
}





