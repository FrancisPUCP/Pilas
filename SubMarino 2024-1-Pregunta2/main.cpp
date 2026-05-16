#include <iostream>
#include "Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
#include <iomanip>
using namespace std;
void recorrido(Pila &pila,char ordenes[100],int numero_ordenes) {
    int nivel=1;
    int i=0;
    // apilar(pila,{nivel}); // apilamos el primer elemento
    while (i<numero_ordenes+1) {
        if (ordenes[i]=='S') {
            apilar(pila, {nivel});
            while (!esPilaVacia(pila)) {
                ElementoPila elemento = desapilar(pila);
                cout<<elemento.nivel<<" ";
            }
        }else { // si es B tiene que  bajar
            apilar(pila, {nivel}); // apila 2 y 3
        }
        nivel++;
        i++;
    }
    if (!esPilaVacia(pila)) {
        ElementoPila elemento = desapilar(pila);
        cout<<elemento.nivel<<" ";
    }
}
int main() {
    char ordenes[100];
    int numero_ordenes=0;
    while (true) {
        cin>>ordenes[numero_ordenes];
        numero_ordenes++;
        if (cin.get()=='\n') break;
    }
    // cout<<numero_ordenes;
    Pila pila;
    construir(pila);
    recorrido(pila,ordenes,numero_ordenes);
    return 0;
}
