#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <Lista.h>
#include <iostring.h>
#include "alumno.h"
int compararInt(void*,void*);
int compararChar(void*,void*);
int compararCadena(void*,void*);
void imprimirInt(void*);
void imprimirCadena(void*);


int main(void)
{	
	Lista lista  = inicializarLista();	
	fn_comparar aux=compararMatricula;
	//a peticion de la practica debe iniciar con esta conf de orden
	lista.comparar = compararMatricula;
	int res,opc;
	size_t matricula;
	do
	{	//menu principal
		system("cls");
		printf("\n--MENU--\n");
		printf("\n1- Registrar Alumno.");
		printf("\n2- Desplegar Alumnos.");
		printf("\n3- Reordenar.");
		printf("\n4- Buscar Alumno.");
		printf("\n5- Borrar Alumno.");
		printf("\n6- Finalizar programa.");
		
		printf("\n\nSelecciona una opcion: ");
		scanf("%d",&opc);
		clear_buffer();
		
		switch(opc)
		{
			
			case 1:
				system("cls");
				printf("\nMatricula de alumno: ");
				scanf("%zu",&matricula);
				clear_buffer();
				//creacion de tipo alumno auxiliar para mandarlo como parametro
				Alumno temp = {0};
				temp.matricula=matricula;
				
				if(buscarDato(lista, &temp,compararMatricula)==1)//verifica que no exista ya la matricula ingresada
					printf("\n Ya existe un alumno con esa matricula");
				else
				{
					Alumno *nuevo = crearAlumno(matricula);//se crea un alumno
					Insertar(&lista , nuevo);//funcion para asignar el alumno creado a un nodo, el cual ya sera insertadp de forma ordenada
					
					printf("\n\nPresiona ENTER para continuar...");
					getchar();//pausa para recibir una tecla
				}
				break;
			case 2:
				system("cls");
				imprimirLista(lista,imprimirAlumno);//muestra en formato tabla
				printf("\n\nPresiona ENTER para continuar...");
				getchar();//pausa para recibir una tecla
				break;
			case 3:
				
				//submenu1
				//asigan el tipo de orden -valor guardado en la lista de nodos-
				system("cls");
				printf("\nOrdenar de forma: ");
				printf("\n 1.Ascendente. ");
				printf("\n 2.Descendente");
				printf("\n\nSelecciona una opcion: ");
				scanf("%d",&res);
				clear_buffer();
				switch (res)
				{
					case 1:
						lista.orden=ASCENDENTE;
						break;		
					case 2:
						lista.orden=DESCENDENTE;
						break;
				}
				//submenu2
				//asigna el ordenar en base a.. guardando la funcion a utilizar en la lista de nodos
				system("cls");
				printf("\nOrdenar en base a: ");
				printf("\n 1.Matricula. ");
				printf("\n 2.Nombre");
				printf("\n 3.Semestre. ");
				printf("\n 4.Promedio");
				printf("\n\nSelecciona una opcion: ");
				scanf("%d",&res);
				clear_buffer();
				switch (res)
				{
					case 1:
						lista.comparar=compararMatricula;
						break;		
					case 2:
						lista.comparar=compararNombre;
						break;
					case 3:
						lista.comparar=compararSemestre;
						break;		
					case 4:
						lista.comparar=compararPromedio;
						break;
				}
				ordenarLista(&lista,lista.comparar,lista.orden);
				printf("\n\nPresiona ENTER para continuar...");
				getchar();//pausa para recibir una tecla
				break;
			case 4:
				system("cls");
				
				Alumno temporal={0};
				
				//submenu busqueda
				printf("\nBuscar por: ");
				printf("\n 1.Matricula. ");
				printf("\n 2.Nombre");
				printf("\n 3.Semestre. ");
				printf("\n 4.Promedio");
				printf("\n\nSelecciona una opcion: ");
				scanf("%d",&res);
				clear_buffer();
				switch (res)
				{
					case 1:
						aux=compararMatricula;
						printf("\nMatricula de alumno: ");
						scanf("%zu",&matricula);
						clear_buffer();
						temporal.matricula=matricula;
						break;		
					case 2:
						aux=compararNombre;
						inputCadena("Nombre de Alumno: ",temporal.nombre,64);
						break;
					case 3:
						aux=compararSemestre;
						inputEntero("Semestre de Alumno: ",&temporal.semestre);
						break;		
					case 4:
						aux=compararPromedio;
						inputFloat("Promedio de Alumno: ",&temporal.promedio);
						break;
				}
				
				//se crea auxiliar que guarde la direccion de lo que encuentre la funcion de buscarAlumno
				void*mostrar=buscarAlumno(lista,&temporal, aux);
				
					if(mostrar==NULL)//verifica si encontro NULL=ningun alumno
						printf("\n\nAlumno no encontrado...");
				//en caso de encontrar un alumno se guardaria su direccion y se manda para su casteo e impresion
				printf("\n\n%-10s%-25s%-10s%-8s\n","MATRICULA","NOMBRE","SEM","PROM");
				printf("--------------------------------------------------------\n");
				imprimirAlumno(mostrar);
					
				printf("\n\nPresiona ENTER para continuar...");
				getchar();//pausa para recibir una tecla
				
				break;
			case 5:
				system("cls");
				printf("\n Matricula de alumno a eliminar: ");
				scanf("%zu",&matricula);
				clear_buffer();
				//creacion de tipo alumno auxiliar para mandarlo como parametro
				temp.matricula=matricula;
				if(buscarDato(lista, &temp,compararMatricula)==0)//verifica que no exista ya la matricula ingresada
					printf("\n No existe un alumno con esa matricula");
				else
				{
					//se crea auxiliar que guarde la direccion de lo que encuentre la funcion de buscarAlumno
					void*mostrar=buscarAlumno(lista,&temp, compararMatricula);
					
					printf("\n\n%-10s%-25s%-10s%-8s\n","MATRICULA","NOMBRE","SEM","PROM");
					printf("--------------------------------------------------------\n");
					imprimirAlumno(mostrar);
					eliminarDato(&lista,&matricula,compararMatricula);
					printf("\n\n ---- Alumno eliminado ----");					
					printf("\n\nPresiona ENTER para continuar...");
					getchar();//pausa para recibir una tecla
				}
				break;
			case 6:
			
				system("cls");
				printf("\n\n\n FIN DE PROGRAMA :)\n\n");
			
				break;
			default:
				system("cls");
				printf("\n Opcion no valida: Debe ingresar alguna opcion de 1 - 6.");
				printf("\n\nPresiona ENTER para continuar...");
				getchar();//pausa para recibir una tecla
				break;
		}
	}while(opc != 6);
	return 0;
	
	
	
	
	
	
	
	
	
	
	return 0;
}
/*
int compararInt(void* pa,void* pb)
{
	int a = *(int*)pa;
	int b = *(int*)pb;
	if( a>b) return 1;
	else if(a<b) return -1;
	else return 0;
}


int compararChar(void* a,void* b)
{
	return strcmp((char*)a,(char*)b);
}

void imprimirInt(void *dato)
{
	printf("%d", *(int*)dato);
}
//se agrega nueva funcion para imprimir float
void imprimirFloat(void *dato)
{
	printf("%f.2", *(float*)dato);
}

void imprimirCadena(void *dato)
{	
	printf("%s", (char*)dato);
}


int compararCadena(void *a,void *b)
{
	return strcmp(a,b);
}
*/
