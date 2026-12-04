#ifndef ALUMNO_H
#define ALUMNO_H
#include <stdio.h>
#include <stdlib.h>
#include <iostring.h>
#include <string.h>

typedef struct
{
	size_t matricula;
	char nombre[64];
	int semestre;
	float promedio;
} Alumno;

Alumno* crearAlumno(size_t);
void imprimirAlumno( void *dato);
int compararMatricula(void* pa,void* pb);
int compararSemestre(void* pa,void* pb);
int compararNombre(void* ca,void* cb);
int compararPromedio(void*pa,void*pb);


#endif