#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Pila.h>
#include <arbol.h>
#include "Expresion.h"


int main(void)
{
    int opc;
    char infix[100];
    char *postfix = NULL;
    infix[0] = '\0';
	
	Nodoa *raiz = NULL;
	Arbol arbol = {0};
	
    do
    {
		system("clear");
        printf("\n\n===== PRACTICA 6 =====");
        printf("\n1. Capturar Expresion");
        printf("\n2. Mostrar Postfix");
        printf("\n3. Mostrar Arbol");
        printf("\n4. Evaluar");
        printf("\n5. Salir");
		
        inputEntero("\nOpcion: ",&opc);

        switch(opc)
        {
            case 1:
				system("clear");
				inputCadena("\nExpresion Infix: ",infix,100);
				if(postfix)
					free(postfix);
				postfix = infixToPostfix(infix);
				
				raiz = postfixToTree(postfix);

				arbol.raiz = raiz;
                break;

            case 2:
				system("clear");
				if(postfix)
					printf("\nPostfix: %s",postfix);
				
				else
                    printf("\nNo hay expresion capturada.");
                getchar();

                break;

            case 3:
				system("clear");
                if(raiz)
				{
					printf("\nARBOL DE EXPRESION\n\n");
				
					imprimirArbol(
						arbol,
						imprimirCaracter
					);
				}
				else
				{
					printf("\nNo hay expresion.");
				}
				
				getchar();

                break;

            case 4:
				system("clear");
                if(raiz)
				{
					printf("\nResultado: %.2lf",evaluarArbol(raiz));
				}
				else
				{
					printf("\nNo hay expresion.");
				}
				
				getchar();

                break;
			case 5:
				system("clear");
				printf("\n\nPROGRAMA FINALIZADO...");
				break;
			default:
			printf("\nOpcion no valida!");
			break;
        }

    }while(opc != 5);
	//Evalua antes de finalizar programa
	if(postfix)
		free(postfix);
	if(arbol.raiz)
		liberarArbol(arbol.raiz);
    return 0;
}