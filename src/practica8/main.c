
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <iostring.h>
#include <HashQ.h>
#include <arbol.h>
#include "Libro.h"

void mostrarAcervo(Acervo acervo);
int folding(void *);
void inicializarHash(HashQTable *hash,fn_folding folding,fn_comparar comparar);
void buscarFechaArbol(HashQTable *hash,int fecha);
void buscarAutorArbol(HashQTable *hash,char *autor);
void eliminarPorISBN(HashQTable *hashISBN,HashQTable *hashTitulo,HashQTable *hashAutor,HashQTable *hashFecha);

void buscarTituloRango(HashQTable *hash,char min,char max);
void buscarAutorRango(HashQTable *hash,char min,char max);

void buscarFechaRango(
    HashQTable *hash,
    int min,
    int max
);



int main(void)
{

	HashQTable hashISBN;
	HashQTable hashTitulo;
	HashQTable hashAutor;
	HashQTable hashFecha;

	inicializarHash(&hashISBN,foldingISBN,compararISBN);
	inicializarHash(&hashTitulo,foldingTitulo,compararTitulo);
	inicializarHash(&hashAutor,foldingAutor,compararAutor);
	inicializarHash(&hashFecha,foldingFecha,compararFecha);

	
	
	Acervo acervo =
    obtener_libros();

	for(int i=0;i<acervo.cantidad;i++)
	{
	    fn_insertKey(&hashISBN,acervo.libros+i);
	    fn_insertKey(&hashTitulo,acervo.libros+i);
	    fn_insertKey(&hashAutor,acervo.libros+i);
	    fn_insertKey(&hashFecha,acervo.libros+i);
	}
	remap(&hashISBN);
	remap(&hashTitulo);
	remap(&hashAutor);
	remap(&hashFecha);

	int opc;

	do
	{
		system("clear");
		mostrarAcervo(acervo);

	    printf("\n1. Buscar ISBN");
		printf("\n2. Buscar Titulo");
		printf("\n3. Buscar Autor");
		printf("\n4. Buscar Fecha");
		printf("\n5. Eliminar ISBN");
		printf("\n6. Salir");

	    inputEntero("\nOpcion: ",&opc);

	    switch(opc)
	    {
	        case 1:
	        {
	            Libro libro = {0};
	            inputCadena("\nISBN: ",libro.isbn,MAX_ISBN);
	            Libro *encontrado =fn_searchKey(&hashISBN,&libro);

	            if(encontrado)
	            {
	                printf("\n");
	                imprimirLibro(encontrado);
	            }
	            else
	            {
	                printf("\nNo encontrado.");
	            }

	            getchar();

	            break;
	        }

	        case 2:
			{
			    int sub;
			
			    printf(
			        "\n1. Titulo Exacto"
			        "\n2. Rango de Iniciales"
			    );
			
			    inputEntero(
			        "\nOpcion: ",
			        &sub
			    );
			
			    if(sub == 1)
			    {
			        Libro libro = {0};
				
			        inputCadena(
			            "\nTitulo: ",
			            libro.titulo,
			            MAX_TITULO
			        );
				
			        Libro *encontrado =
			            fn_searchKey(
			                &hashTitulo,
			                &libro
			            );
					
			        if(encontrado)
			            imprimirLibro(encontrado);
			        else
			            printf("\nNo encontrado.");
			    }
			    else if(sub == 2)
			    {
			        char min,max;
				
			        printf(
			            "\nInicial minima: "
			        );
			        scanf(" %c",&min);
				
			        printf(
			            "\nInicial maxima: "
			        );
			        scanf(" %c",&max);
				
			        buscarTituloRango(
			            &hashTitulo,
			            min,
			            max
			        );
			    }
			
			    getchar();
			    getchar();
			
			    break;
			}

	        case 3:
			{
			    int sub;
			
			    printf(
			        "\n1. Autor Exacto"
			        "\n2. Rango de Iniciales"
			    );
			
			    inputEntero(
			        "\nOpcion: ",
			        &sub
			    );
			
			    if(sub == 1)
			    {
			        char autor[MAX_AUTOR];
				
			        inputCadena(
			            "\nAutor: ",
			            autor,
			            MAX_AUTOR
			        );
				
			        buscarAutorArbol(
			            &hashAutor,
			            autor
			        );
			    }
			    else if(sub == 2)
			    {
			        char min,max;
				
			        printf(
			            "\nInicial minima: "
			        );
			        scanf(" %c",&min);
				
			        printf(
			            "\nInicial maxima: "
			        );
			        scanf(" %c",&max);
				
			        buscarAutorRango(
			            &hashAutor,
			            min,
			            max
			        );
			    }
			
			    getchar();
			    getchar();
			
			    break;
			}

	        case 4:
			{
			    int sub;
			
			    printf(
			        "\n1. Ano Exacto"
			        "\n2. Rango de Anos"
			    );
			
			    inputEntero(
			        "\nOpcion: ",
			        &sub
			    );
			
			    if(sub == 1)
			    {
			        int fecha;
				
			        inputEntero(
			            "\nFecha: ",
			            &fecha
			        );
				
			        buscarFechaArbol(
			            &hashFecha,
			            fecha
			        );
			    }
			    else if(sub == 2)
			    {
			        int min,max;
				
			        inputEntero(
			            "\nAno minimo: ",
			            &min
			        );
				
			        inputEntero(
			            "\nAno maximo: ",
			            &max
			        );
				
			        buscarFechaRango(
			            &hashFecha,
			            min,
			            max
			        );
			    }
			
			    getchar();
			
			    break;
			}

			case 5:
			{
			    eliminarPorISBN(&hashISBN,&hashTitulo,&hashAutor,&hashFecha);			
			    getchar();			
			    break;
			}
	    }

	}while(opc != 6);
	
	
	
	return 0;
}


int folding(void *data)
{
	char *cadena = ((Libro*)data)->titulo;
	int key = 0,sector = 1,sumatoria=0;
	for(int i = 0; cadena[i]!='\0'; i++)
	{
		//abc de
		sumatoria += cadena[i];
		if( i!=0 && (i+1)%3 == 0)
		{
			key+= sector*sumatoria;
			sumatoria = 0;
			sector++;
		}
	}	
	key+= sector*sumatoria;
	return key;
}

void inicializarHash(HashQTable *hash,fn_folding folding,fn_comparar comparar)
{
    hash->table =calloc(1000,sizeof(void*));

    hash->len = 1000;
    hash->cant = 0;

    hash->min = 30;
    hash->max = 60;

    hash->fixed =(hash->min + hash->max)/2;

    hash->folding = folding;
    hash->comparar = comparar;

    hash->verbose = 0;

    hash->imprimir =
        imprimirLibro;
}

void mostrarAcervo(Acervo acervo)
{
    printf(
        "\n\n===== ACERVO DISPONIBLE =====\n"
    );

    printf(
        "\n%-18s | %-41s | %-25s | %s",
        "ISBN",
        "TITULO",
        "AUTOR",
        "ANO"
    );

    printf(
        "\n----------------------------------------------------------------------------------------------"
    );

    for(
        int i=0;
        i<acervo.cantidad;
        i++
    )
    {
        printf("\n");

        imprimirLibro(
            acervo.libros+i
        );
    }

    printf("\n");
}

int compararFechaTitulo(void *a,void *b)
{
    Libro *la = a;
    Libro *lb = b;

    if(la->fecha != lb->fecha)
    {
        return la->fecha -lb->fecha;
    }

    return strcmp(la->titulo,lb->titulo);
}

void buscarFechaArbol(HashQTable *hash,int fecha)
{
    Arbol arbol = {0};

    for(int i=0;i<hash->len;i++)
    {
        if(hash->table[i]&&hash->table[i] != hash)
        {
            Libro *libro =hash->table[i];
            if(libro->fecha ==fecha)
            {
                insertarArbol(&arbol,libro,compararFechaTitulo);
            }
        }
    }
    if(!arbol.cant)
    {
        printf("\nNo se encontraron libros.");
        return;
    }
    printf("\nRESULTADOS:\n\n");
    imprimirOrden(arbol,imprimirLibro,ORDEN);
    printf("\n");
}

void buscarAutorArbol(
    HashQTable *hash,
    char *autor
)
{
    Arbol arbol = {0};

    for(
        int i=0;
        i<hash->len;
        i++
    )
    {
        if(
            hash->table[i]
            &&
            hash->table[i] != hash
        )
        {
            Libro *libro =
                hash->table[i];

            if(
    strcmp(libro->autor,autor) == 0)
	{
	    insertarArbol(
	        &arbol,
	        libro,
	        compararLibroFecha
	    );
	}
        }
    }

    if(!arbol.cant)
    {
        printf(
            "\nNo se encontraron libros."
        );

        return;
    }

    printf(
        "\nRESULTADOS:\n\n"
    );

    imprimirOrden(
        arbol,
        imprimirLibro,
        ORDEN
    );

    printf("\n");
}

void eliminarPorISBN(HashQTable *hashISBN,HashQTable *hashTitulo,HashQTable *hashAutor,HashQTable *hashFecha)
{
    Libro criterio = {0};

    inputCadena("\nISBN a eliminar: ",criterio.isbn,MAX_ISBN);

    Libro *libro =fn_searchKey(hashISBN,&criterio);

    if(!libro)
    {
        printf("\nLibro no encontrado.\n");
        return;
    }

    for(int i=0;i<hashISBN->len;i++)
{
    if(hashISBN->table[i] == libro)
    {
        hashISBN->table[i] = hashISBN;
        hashISBN->cant--;
        break;
    }
}

for(int i=0;i<hashTitulo->len;i++)
{
    if(hashTitulo->table[i] == libro)
    {
        hashTitulo->table[i] = hashTitulo;
        hashTitulo->cant--;
        break;
    }
}

for(int i=0;i<hashAutor->len;i++)
{
    if(hashAutor->table[i] == libro)
    {
        hashAutor->table[i] = hashAutor;
        hashAutor->cant--;
        break;
    }
}

for(int i=0;i<hashFecha->len;i++)
{
    if(hashFecha->table[i] == libro)
    {
        hashFecha->table[i] = hashFecha;
        hashFecha->cant--;
        break;
    }
}

    printf("\nLibro eliminado:\n\n");
    imprimirLibro(libro);

    printf("\n");
}

void buscarTituloRango(
    HashQTable *hash,
    char min,
    char max
)
{
    Arbol arbol = {0};

    for(int i=0;i<hash->len;i++)
    {
        if(
            hash->table[i]
            &&
            hash->table[i] != hash
        )
        {
            Libro *libro =
                hash->table[i];

            char inicial =
                libro->titulo[0];

            if(
                inicial >= min
                &&
                inicial <= max
            )
            {
                insertarArbol(
                    &arbol,
                    libro,
                    compararTitulo
                );
            }
        }
    }

    imprimirOrden(
        arbol,
        imprimirLibro,
        ORDEN
    );
}

void buscarAutorRango(
    HashQTable *hash,
    char min,
    char max
)
{
    Arbol arbol = {0};

    for(int i=0;i<hash->len;i++)
    {
        if(
            hash->table[i]
            &&
            hash->table[i] != hash
        )
        {
            Libro *libro =
                hash->table[i];

            char inicial =
                libro->autor[0];

            if(
                inicial >= min
                &&
                inicial <= max
            )
            {
                insertarArbol(
                    &arbol,
                    libro,
                    compararAutor
                );
            }
        }
    }

    imprimirOrden(
        arbol,
        imprimirLibro,
        ORDEN
    );
}

void buscarFechaRango(HashQTable *hash,int min,int max)
{
    Arbol arbol = {0};

    for(int i=0;i<hash->len;i++)
    {
        if(hash->table[i]&&hash->table[i] != hash)
        {
            Libro *libro =hash->table[i];

            if(libro->fecha >= min&&libro->fecha <= max)
            {
                insertarArbol(&arbol,libro,compararFechaTitulo);
            }
        }
    }

    imprimirOrden(arbol,imprimirLibro,ORDEN);
}