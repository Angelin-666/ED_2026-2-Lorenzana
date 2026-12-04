#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostring.h>
#include <Pila.h>
#include <Nodo.h>

#include "Expresion.h"

/*=========================================================
    ESTRUCTURA PARA MANEJAR VARIABLES DE LA EXPRESIÓN

    Permite almacenar el valor capturado de una variable
    para evitar solicitarla múltiples veces durante la
    evaluación del árbol de expresión.
=========================================================*/
typedef struct
{
    char nombre;
    double valor;
    int existe;

}Variable;

/*=========================================================
    TABLA DE VARIABLES

    Índices:
        A-Z -> 0 a 25
        a-z -> 26 a 51
=========================================================*/
static Variable variables[52] = {0};

/*=========================================================
    VERIFICA SI UN CARÁCTER ES OPERADOR
=========================================================*/
int esOperador(char c)
{
    return
        c == '+' ||
        c == '-' ||
        c == '*' ||
        c == '/' ||
        c == '^';
}

/*=========================================================
    DEVUELVE LA PRIORIDAD DE UN OPERADOR

    ^  = 3
    * / = 2
    + - = 1
=========================================================*/
int prioridad(char c)
{
    switch(c)
    {
        case '^':
            return 3;

        case '*':
        case '/':
            return 2;

        case '+':
        case '-':
            return 1;
    }

    return 0;
}

/*=========================================================
    CONVERSIÓN DE EXPRESIÓN INFIX A POSTFIX

    Utiliza una pila para:
        - almacenar operadores
        - respetar precedencias
        - manejar paréntesis

    Entrada:
        A+B*C

    Salida:
        ABC*+
=========================================================*/
char *infixToPostfix(char *infix)
{
    Pila pila = inicializarPila(-1);

    int size =
        strlen(infix);

    char *postfix =
        calloc(size + 1,sizeof(char));

    int j = 0;

    /* Recorrido completo de la expresión */
    for(int i=0;infix[i]!='\0';i++)
    {
        char c = infix[i];

        /* Ignorar espacios */
        if(c == ' ')
            continue;

        /*-------------------------------------------------
            OPERANDO

            Pasa directamente a la salida postfix.
        -------------------------------------------------*/
        if((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))
        {
            postfix[j++] = c;
        }

        /*-------------------------------------------------
            PARÉNTESIS DE APERTURA

            Se almacena temporalmente en la pila.
        -------------------------------------------------*/
        else if(c == '(')
        {
            push(&pila,&infix[i]);
        }

        /*-------------------------------------------------
            PARÉNTESIS DE CIERRE

            Descarga operadores hasta encontrar
            el paréntesis correspondiente.
        -------------------------------------------------*/
        else if(c == ')')
        {
            while(!pilaVacia(pila) && *(char*)peek(pila) != '(')
            {
                postfix[j++] = *(char*)pop(&pila);
            }

            if(!pilaVacia(pila))
                pop(&pila);
        }

        /*-------------------------------------------------
            OPERADOR

            Se vacían operadores de mayor o igual
            prioridad antes de insertar el nuevo.
        -------------------------------------------------*/
        else if(esOperador(c))
        {
            while(!pilaVacia(pila) && *(char*)peek(pila) != '(' && prioridad(*(char*)peek(pila)) >= prioridad(c))
            {
                postfix[j++] = *(char*)pop(&pila);
            }

            push(&pila,&infix[i]);
        }
    }

    /* Vaciar operadores restantes */
    while(!pilaVacia(pila))
    {
        postfix[j++] = *(char*)pop(&pila);
    }

    postfix[j] = '\0';

    return postfix;
}

/*=========================================================
    IMPRESIÓN DE UN CARÁCTER ALMACENADO EN UN NODO
=========================================================*/
void imprimirCaracter(void *dato)
{
    printf("%c",*(char*)dato);
}

/*=========================================================
    OBTIENE EL VALOR DE UNA VARIABLE

    Si la variable ya fue capturada previamente,
    reutiliza dicho valor.

    Si no existe, solicita el valor al usuario y lo
    almacena para futuros usos.
=========================================================*/
double capturarVariable(char variable)
{
    int indice;

    /* Determinar posición dentro de la tabla */
    if(variable >= 'A' && variable <= 'Z')
        indice = variable - 'A';
    else
        indice = variable - 'a' + 26;

    /* Captura únicamente la primera vez */
    if(!variables[indice].existe)
    {
        printf("\nValor de %c: ",variable);

        scanf("%lf",&variables[indice].valor);

        clear_buffer();

        variables[indice].nombre = variable;

        variables[indice].existe = TRUE;
    }

    return variables[indice].valor;
}

/*=========================================================
    REINICIA LA TABLA DE VARIABLES

    Se utiliza antes de una nueva evaluación para
    volver a solicitar valores.
=========================================================*/
void limpiarVariables(void)
{
    memset(variables,0,sizeof(variables));
}

/*=========================================================
    EVALUACIÓN DEL ÁRBOL DE EXPRESIÓN

    Caso 1:
        Operando -> devuelve su valor.

    Caso 2:
        Operador -> evalúa ambos subárboles y
        ejecuta la operación correspondiente.
=========================================================*/
double evaluarArbol(Nodoa *raiz)
{
    char c;

    double izq;
    double der;

    /* Árbol vacío */
    if(!raiz)
        return 0;

    c = *(char*)raiz->dato;

    /* Nodo operando */
    if(!esOperador(c))
        return capturarVariable(c);

    /* Evaluación recursiva de hijos */
    izq = evaluarArbol(raiz->izq);
    der = evaluarArbol(raiz->dch);

    /* Ejecución de la operación */
    switch(c)
    {
        case '+':
            return izq + der;

        case '-':
            return izq - der;

        case '*':
            return izq * der;

        case '/':
            return izq / der;

        case '^':
        {
            double resultado = 1;

            for(int i=0;i<(int)der;i++)
                resultado *= izq;

            return resultado;
        }
    }

    return 0;
}

/*=========================================================
    CONSTRUCCIÓN DEL ÁRBOL DE EXPRESIÓN

    Algoritmo:

        Operando:
            push(nodo)

        Operador:
            der = pop()
            izq = pop()

            operador->izq = izq
            operador->dch = der

            push(operador)

    Al finalizar:
        la raíz queda en la cima de la pila.
=========================================================*/
Nodoa *postfixToTree(char *postfix)
{
    Pila pila = inicializarPila(-1);

    for(int i = 0; postfix[i] != '\0'; i++)
    {
        char c = postfix[i];

        /*-----------------------------------------
            OPERANDO
        -----------------------------------------*/
        if(!esOperador(c))
        {
            char *dato = calloc(1,sizeof(char));

            *dato = c;

            push(&pila,crearNodoa(dato));
        }

        /*-----------------------------------------
            OPERADOR
        -----------------------------------------*/
        else
        {
            /* Operando derecho */
            Nodoa *derecha = pop(&pila);

            /* Operando izquierdo */
            Nodoa *izquierda = pop(&pila);

            char *dato = calloc(1,sizeof(char));

            *dato = c;

            Nodoa *operador = crearNodoa(dato);

            /* Construcción del subárbol */
            operador->izq = izquierda;

            operador->dch = derecha;

            /* Regresar resultado a la pila */
            push(&pila,operador);
        }
    }

    /* La raíz queda al final en la cima */
    return pop(&pila);
}