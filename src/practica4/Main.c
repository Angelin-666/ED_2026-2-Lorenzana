#include <stdio.h>
#include <stdlib.h>
#include <Pila.h>
#include <iostring.h>
#include "Laberinto.h"



Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino);

int main(void)
{
	int r=0;
	do
	{
		system("clear");
		Laberinto lab = crear_laberinto();
		//Movimientos mov;
		Coordenada origen = {1,1}; 
		Coordenada destino = {25,24};
		unsigned int nuevasCoor = 0;	
		inputEnteroSinSigno("\n Nuevas coordenadas? (1:SI 0:NO) : ",&nuevasCoor);
		if(nuevasCoor)
		{
			inputEntero("\n Captura Origen X: ",&origen.x);
			inputEntero(" Captura Origen Y: ",&origen.y);
			inputEntero("\n Captura Destino X: ",&destino.x);
			inputEntero(" Captura Destino Y: ",&destino.y);
		}
		setOrigen(lab,origen);
		setDestino(lab,destino);	
		
		Pila *pila = resolverLab(lab,origen,destino);
		
		printf("\n\nCAMINO ENCONTRADO:\n");
		getchar();
		imprimirPila(*pila,imprimirCoordenada);
		
		liberarLaberinto(lab);
		eliminarPila(pila,free);
		free(pila);
		printf("\n\n SIMULAR OTRO? (SI-1 / NO-0)\n\n");
		scanf("%d",&r);
	}while(r!=0);
	system("clear");
    printf("\n\n FIN DE PROGRAMA\n\n");
    return 0;
}


Pila* resolverLab(Laberinto lab, Coordenada origen,Coordenada destino)
{
		
	Pila *pila = crearPila();
	*pila = inicializarPila(-1);	
	Coordenada *punto;
	//PUSH INICIAL DEL ORIGEN
	punto = crearCoordenada(origen.x,origen.y);
	push(pila,punto);	
	//CICLO
	
	while(!pilaVacia(*pila))
	{
		printf("\nPresione ENTER para continuar...");
		getchar();
		system("clear");
		imprimirLab(lab);
	
		punto = (Coordenada*)peek(*pila);
	
		/* 1. ¿Llegué al destino? */
		if(
			punto->x == destino.x &&
			punto->y == destino.y
		)
		{
			printf("\nDESTINO ENCONTRADO\n");
			return pila;
		}
	
		/* 2. Marcar migaja */
		if(
			lab[punto->x][punto->y] != 'A' &&
			lab[punto->x][punto->y] != 'B'
		)
		{
			lab[punto->x][punto->y] = '.';
		}
	
		/* 3. Obtener movimientos */
		Movimientos mov = movimientosPosibles(lab,*punto);
		
		printf("\nActual: [%d,%d]",punto->x,punto->y);
		imprimirMovimientos(mov);
	
		/* 4. Elegir movimiento */
		if(mov.right)
		{
			push(pila,crearCoordenada(punto->x,punto->y + 1));
			continue;
		}
		
		if(mov.left)
		{
			push(pila,crearCoordenada(punto->x,punto->y - 1));
			continue;
		}
		
		if(mov.down)
		{
			push(pila,crearCoordenada(punto->x + 1,punto->y));
			continue;
		}
		
		if(mov.up)
		{
			push(pila,crearCoordenada(punto->x - 1,punto->y));
			continue;
		}
		
		Coordenada *retroceso = pop(pila);
		if(lab[retroceso->x][retroceso->y] != 'A')
		{
			lab[retroceso->x][retroceso->y] = 'o';
		}
		free(retroceso);
	}
	return pila;
}


