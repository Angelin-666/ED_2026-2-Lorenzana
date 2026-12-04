#ifndef EXPRESION_H
#define EXPRESION_H

#include <arbol.h>

int esOperador(char c);
int prioridad(char c);
char *infixToPostfix(char *infix);
Nodoa *postfixToTree(char *postfix);
void imprimirCaracter(void *dato);
double evaluarArbol(Nodoa *raiz);
double capturarVariable(char variable);
void limpiarVariables(void);
#endif