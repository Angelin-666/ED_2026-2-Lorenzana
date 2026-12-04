#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <ListaD.h>
#include "Cancion.h"

int main(void)
{
    int option,corre_programa;
	//char c;
    corre_programa=1;
	Canciones canciones = cargarCanciones();
	ListaD reproduccion = inicializarListaD();


    while(corre_programa)
    {
		system("cls");
		imprimirBarraReproduccion(reproduccion);
        printf("\n\r");
        printf("\n\r");
        printf("\n\r [0] BUCLE");
        printf("\n\r [1] ANTERIOR");
        printf("\n\r [2] SIGUIENTE");
        printf("\n\r [3] AGREGAR CANCION");
        printf("\n\r [4] MOSTRAR LISTA DE REPRODUCCION");
        printf("\n\r [5] QUITAR CANCION");
        printf("\n\r [6] REINICIAR REPRODUCCION");
        printf("\n\r [7] TERMINAR PROGRAMA");

       
        inputEntero("\n\r Escoge opcion: ",&option);
		
		//while( (c=getchar())!='\n' && c!=EOF);
		switch(option)
        {
        case 0:
				reproduccion.bucle =!reproduccion.bucle;
				break;
        case 1:
				if(reproduccion.actual)
				{
					if(reproduccion.actual->ant)
					{
						reproduccion.actual =reproduccion.actual->ant;
					}
					else if(reproduccion.bucle)
					{
						reproduccion.actual =reproduccion.fin;
					}
				}
                break;
        case 2:
				if(reproduccion.actual)
				{
					if(reproduccion.actual->sig)
					{
						reproduccion.actual =reproduccion.actual->sig;
					}
					else if(reproduccion.bucle)
					{
						reproduccion.actual =reproduccion.inicio;
					}
				}
				break;
        case 3:
				system("cls");
				int seleccion, reem;
			
				imprimirCanciones(canciones);
			
				inputEntero("\n\nSelecciona cancion: ",&seleccion);//selecciona una cancion de un catalogo previamente mostrado
				
				//PENDIENTE INSERTAR FUNCION PARA MOSTRAR LISTA DE CANCIONES AGERGADAS
				
				inputEntero("\nPosicion donde insertar:",&reem);//guarda en donde insertara la nueva cancion
			
				if(seleccion >= 0 &&seleccion < canciones.cant)
				{
					insertarPosicionD(&reproduccion,&canciones.cancion[seleccion],reem);
					if(reproduccion.actual == NULL)
						reproduccion.actual = reproduccion.inicio;
				}
				
			
				break;
        case 4:
				system("cls");
				printf("\n=== LISTA DE REPRODUCCION ===\n");
				imprimirListaIFD(reproduccion,imprimirCancion);
				break;

        case 5:
				int pos;
			
				system("cls");
				printf("\n=== LISTA DE REPRODUCCION ===\n");
				imprimirListaIFD(reproduccion,imprimirCancion);
			
				inputEntero("\n\nCancion a eliminar: ",&pos);
			    Nodod *elim =obtenerNodo(reproduccion,pos);
				eliminarNodo(&reproduccion,elim);
			break;
        case 6:
                reproduccion.actual =reproduccion.inicio;
                break;
        case 7:
				eliminarListaD(&reproduccion,NULL);
                corre_programa=0;
                break;
        default:
                break;
        }
		printf("\n\nENTER PARA CONTINUAR...");
		clear_buffer();
    }
    printf("\n FIN DE PROGRAMA \n\r");
    return 0;
}