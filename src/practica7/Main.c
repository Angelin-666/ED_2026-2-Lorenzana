#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <iostring.h>
#include <heap.h>

#include "Archivo.h"

Archivo *archivoAleatorio(void);

int main(void)
{
    srand(time(NULL));

    Heap heap =
    {
        NULL,
        0,
        HEAPMIN,
        compararArchivo
    };

    int opc;
    int indice;

    do
    {
        system("clear");

        printf("\n===== PRACTICA 7 =====\n");

        printf(
            "\nPrioridad actual: %s\n",
            heap.type == HEAPMIN ?
            "MENOR PAGINAS PRIMERO"
            :
            "MAYOR PAGINAS PRIMERO"
        );

        printf("\n[0] CAMBIAR PRIORIDAD");
        printf("\n[1] MOSTRAR COLA");
        printf("\n[2] AGREGAR ARCHIVO");
        printf("\n[3] PROCESAR ARCHIVO");
        printf("\n[4] ELIMINAR ARCHIVO");
        printf("\n[5] ELIMINAR TODOS");
        printf("\n[6] SALIR");

        inputEntero(
            "\n\nOpcion: ",
            &opc
        );

        switch(opc)
        {
            case 0:
            {
                heap.type =
                (
                    heap.type == HEAPMIN
                )
                ?
                    HEAPMAX
                :
                    HEAPMIN;

                for(
                    int i=0;
                    i<heap.cant;
                    i++
                )
                {
                    heapify_up(&heap);
                }

                printf(
                    "\nPrioridad modificada."
                );

                getchar();

                break;
            }

            case 1:
			{
			    printf("\n===== VERSION ARREGLO =====\n");			
			    imprimirHeap(&heap,imprimirArchivo);			
			    printf("\n\n===== VERSION ARBOL =====\n");			
			    imprimirHeapArbol(&heap,imprimirArchivo);			
			    getchar();			
			    break;
			}

            case 2:
            {
                Archivo *nuevo =
                    archivoAleatorio();

                printf(
                    "\nArchivo generado:\n"
                );

                imprimirArchivo(
                    nuevo
                );

                insertarHeap(
                    &heap,
                    nuevo
                );

                getchar();

                break;
            }

            case 3:
			{
			    Archivo *archivo =removerHeap(&heap);
			
			    if(archivo)
			    {
			        printf("\nImprimiendo:\n");
				
			        imprimirArchivo(archivo);
				
			        free(archivo);
			    }
			    else
			    {
			        printf("\nNo hay archivos para imprimir.");
			    }
			
			    getchar();
			
			    break;
			}

            case 4:
            {
                if(!heap.cant)
                {
                    printf(
                        "\nNo hay archivos."
                    );

                    getchar();

                    break;
                }

                printf(
                    "\nArchivos disponibles:\n"
                );

                for(
                    int i=0;
                    i<heap.cant;
                    i++
                )
                {
                    printf(
                        "\n[%d] ",
                        i
                    );

                    imprimirArchivo(
                        heap.datos[i]
                    );
                }

                inputEntero(
                    "\n\nIndice: ",
                    &indice
                );

                Archivo *elim =
                    eliminarHeap(
                        &heap,
                        indice
                    );

                if(elim)
                {
                    printf(
                        "\nArchivo eliminado:\n"
                    );

                    imprimirArchivo(
                        elim
                    );

                    free(elim);
                }

                getchar();

                break;
            }

            case 5:
            {
                vaciarHeap(
                    &heap,
                    free
                );

                printf(
                    "\nCola vaciada."
                );

                getchar();

                break;
            }

            case 6:
            {
                vaciarHeap(
                    &heap,
                    free
                );

                printf(
                    "\nPrograma terminado.\n"
                );

                break;
            }

            default:
            {
                printf(
                    "\nOpcion invalida."
                );

                getchar();
            }
        }

    }while(opc != 6);

    return 0;
}

Archivo *archivoAleatorio(void)
{
    static int consecutivo = 1;

    char nombre[50];

    sprintf(
        nombre,
        "DOC_%03d",
        consecutivo++
    );

    return crearArchivo(
        nombre,
        rand()%100 + 1
    );
}