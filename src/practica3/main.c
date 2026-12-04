#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Pila.h>

void imprimir(void *dato);
int coincide(char abre,char cierra);
int esPalindromo(char *cadena);
int validarParentesis(char *cadena);

int main(void)
{
    int opc;
    char cadena[100];

    do
    {
        system("clear");

        printf("\n--- PRACTICA 3 ---");
        printf("\n1. Palindromo");
        printf("\n2. Verificacion de parentesis");
        printf("\n3. Salir");

        inputEntero("\nOpcion: ",&opc);

        switch(opc)
        {
            case 1:

                inputCadena("\nCadena: ",cadena,100);

                if(esPalindromo(cadena))
                    printf("\nES PALINDROMO");
                else
                    printf("\nNO ES PALINDROMO");

                printf("\n\nENTER PARA CONTINUAR...");
                getchar();

                break;

            case 2:

                inputCadena("\nCadena: ",cadena,100);

                if(validarParentesis(cadena))
                    printf("\nCADENA VALIDA");
                else
                    printf("\nCADENA INVALIDA");

                printf("\n\nENTER PARA CONTINUAR...");
                getchar();

                break;

            case 3:
                break;

            default:
                printf("\nOpcion invalida");
                getchar();
        }

    }while(opc != 3);

    return 0;
}

void imprimir(void *dato)
{
    printf("%c",*(char*)dato);
}

int coincide(char abre,char cierra)
{
    return (abre == '(' && cierra == ')') || (abre == '[' && cierra == ']') || (abre == '{' && cierra == '}');
}

int esPalindromo(char *cadena)
{
    Pila pila = inicializarPila(-1);

    char limpia[100];

    int j = 0;

    /* elimina espacios y convierte a mayúsculas */
    for(int i = 0 ; cadena[i] != '\0' ; i++)
    {
        if(cadena[i] != ' ')
        {
            limpia[j] = mayuscula(cadena[i]);
            push(&pila,&limpia[j]);
            j++;
        }
    }

    limpia[j] = '\0';

    /* compara con la cadena invertida */
    for(int i = 0 ; limpia[i] != '\0' ; i++)
    {
        char comparacion = *(char*)pop(&pila);

        if(limpia[i] != comparacion)
        {
            eliminarPila(&pila,NULL);
            return FALSE;
        }
    }

    eliminarPila(&pila,NULL);

    return TRUE;
}

int validarParentesis(char *cadena)
{
    Pila pila = inicializarPila(-1);

    for(int i = 0 ; cadena[i] != '\0' ; i++)
    {
        char actual = cadena[i];

        /* símbolos de apertura */
        if(actual == '(' || actual == '[' || actual == '{')
        {
            push(&pila,&cadena[i]);
        }

        /* símbolos de cierre */
        else if(actual == ')' || actual == ']' || actual == '}')
        {
            if(pilaVacia(pila))
            {
                eliminarPila(&pila,NULL);
                return FALSE;
            }

            char abre =
                *(char*)peek(pila);

            if(!coincide(abre,actual))
            {
                eliminarPila(&pila,NULL);
                return FALSE;
            }

            pop(&pila);
        }
    }

    if(!pilaVacia(pila))
    {
        eliminarPila(&pila,NULL);
        return FALSE;
    }

    eliminarPila(&pila,NULL);

    return TRUE;
}