#include "Cancion.h"


Canciones cargarCanciones(void)
{
	static Cancion biblioteca[] =
{
    /* Pop */
    (Cancion){"Despacito","Luis Fonsi",2017},
    (Cancion){"Shape of You","Ed Sheeran",2017},
    (Cancion){"Blinding Lights","The Weeknd",2020},
    (Cancion){"Flowers","Miley Cyrus",2023},
    (Cancion){"Bad Guy","Billie Eilish",2019},
    (Cancion){"Levitating","Dua Lipa",2020},

    /* Regional Mexicano */
    (Cancion){"Ella Baila Sola","Peso Pluma",2023},
    (Cancion){"AMG","Natanael Cano",2022},
    (Cancion){"PRC","Peso Pluma",2023},
	(Cancion){"Mi Bello Angel","Natanael Cano",2023},
    (Cancion){"Ch Y La Pizza","Fuerza Regida",2023},
    (Cancion){"Que Onda","Calle 24",2023},

    /* Extras */
    (Cancion){"Gangnam Style","PSY",2012},
    (Cancion){"Fein","Travis Scott",2023},
    (Cancion){"HUMBLE","Kendrick Lamar",2017},
	(Cancion){"Sunflower","Post Malone",2018},
    (Cancion){"Circles","Post Malone",2019},
    (Cancion){"Believer","Imagine Dragons",2017},
	(Cancion){"Heat Waves","Glass Animals",2021},
    (Cancion){"Stay","The Kid Laroi",2024}
};
	static Canciones canciones;
	canciones.cancion = biblioteca;
	canciones.cant = sizeof(biblioteca)/sizeof(Cancion);
	return canciones;
}

void imprimirCanciones(Canciones canciones)
{
	printf("\n Canciones TOTAL:%lld",canciones.cant);
	for(int i = 0 ; i< canciones.cant; i++)
	{
		printf("\n[%d]",i);
		imprimirCancion(&canciones.cancion[i]);
	}
}

void imprimirCancion(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);
	printf("| %-20s ",cancion->autor);
	printf("| %hu ",cancion->release_date);
}
void imprimirNombre(void *dato)
{
	Cancion *cancion = dato;
	printf(" %-20s ",cancion->nombre);	
}

void imprimirBarraReproduccion(ListaD lista)
{
	printf("\n====================================================================");

	printf("\n MODO: %s",
		   lista.bucle ? "BUCLE" : "NORMAL");

	if(!lista.actual)
	{
		printf("\n");
		printf("\n [ANT] ---");
		printf(" | [ACTUAL] SIN CANCION");
		printf(" | [SIG] ---");

		printf("\n====================================================================\n");
		return;
	}

	Cancion *actual = (Cancion*)lista.actual->dato;

	printf("\n\n");

	/* ANTERIOR */
	printf("[ANT] ");

	if(lista.actual->ant)
	{
		Cancion *ant =
			(Cancion*)lista.actual->ant->dato;

		printf("%s",ant->nombre);
	}
	else if(lista.bucle && lista.fin)
	{
		Cancion *ant =
			(Cancion*)lista.fin->dato;

		printf("%s",ant->nombre);
	}
	else
		printf("---");

	/* ACTUAL */
	printf(" | [ACTUAL] %s",actual->nombre);

	/* SIGUIENTE */
	printf(" | [SIG] ");

	if(lista.actual->sig)
	{
		Cancion *sig =
			(Cancion*)lista.actual->sig->dato;

		printf("%s",sig->nombre);
	}
	else if(lista.bucle && lista.inicio)
	{
		Cancion *sig =
			(Cancion*)lista.inicio->dato;

		printf("%s",sig->nombre);
	}
	else
		printf("---");

	printf("\n====================================================================\n");
}