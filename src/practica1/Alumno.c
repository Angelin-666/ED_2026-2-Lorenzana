#include "Alumno.h"
#include <iostring.h>

Alumno* crearAlumno(size_t matricula)
{
	Alumno *nuevo = calloc(1,sizeof(Alumno));
	nuevo->matricula = matricula;	
	inputCadena("Nombre de Alumno: ",nuevo->nombre,64);
	inputEntero("Semestre de Alumno: ",&nuevo->semestre);
	inputFloat("Promedio de Alumno: ",&nuevo->promedio);
	printf("\n Registro exitoso.");
	return nuevo;
}

void imprimirAlumno(void *dato)
{
	Alumno *alumno = (Alumno*)dato;
	printf("%-10zu",alumno->matricula);
	printf("%-25s",alumno->nombre);
	printf("%-10d",alumno->semestre);
	printf("%-8.2f",alumno->promedio);
	
	
	
	
}
int compararMatricula(void *pa, void *pb)
{
	//casteo a tipo alumno para el acceso al valor
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;

    if(a->matricula > b->matricula)
        return 1;
    else if(a->matricula < b->matricula)
        return -1;

    return 0;
}
int compararSemestre(void *pa, void *pb)
{
	//casteo a tipo alumno para el acceso al valor
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;

    if(a->semestre > b->semestre)
        return 1;
    else if(a->semestre < b->semestre)
        return -1;

    return 0;
}
int compararNombre(void *pa, void *pb)
{
	//casteo a tipo alumno para el acceso al valor
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;

    return strcmpIC(a->nombre,b->nombre);
}

int compararPromedio(void *pa, void *pb)
{
	//casteo a tipo alumno para el acceso al valor
    Alumno *a = (Alumno*)pa;
    Alumno *b = (Alumno*)pb;

    if(a->promedio > b->promedio)
        return 1;
    else if(a->promedio < b->promedio)
        return -1;

    return 0;
}