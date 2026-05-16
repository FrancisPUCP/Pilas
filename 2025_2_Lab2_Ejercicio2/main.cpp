#include <iostream>
#include <iomanip>
#include <iostream>
#include "Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
using namespace std;
int main() {
    struct Pila pila1;
    construir(pila1);

    apilar(pila1, {20});
    apilar(pila1, {15});
    apilar(pila1, {5});

    cout << "Pila A: ";
    imprimir(pila1);

    struct Pila pila2;
    construir(pila2);

    apilar(pila2, {18});
    apilar(pila2, {12});
    apilar(pila2, {10});
    apilar(pila2, {2});

    cout << "Pila B: ";
    imprimir(pila2);

    struct Pila pilaC;
    construir(pilaC);

    fusionar(pila1, pila2, pilaC);

    cout << "Pila C: ";
    imprimir(pilaC);

    return 0;
}
