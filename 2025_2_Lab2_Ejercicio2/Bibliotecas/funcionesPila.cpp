//Fecha:  lunes 01 Setiembre 2025
//Autor: Ana Roncal

#include <iostream>
#include <fstream>
#include "Pila.h"
#include "funcionesPila.h"
using namespace std;
void pasarPila(struct Pila &origen, struct Pila &destino) {
    /*
    Caso base:
    Si la pila origen está vacía, ya no hay elementos que mover.
    */

    if (esPilaVacia(origen)) return;

    apilar(destino, desapilar(origen));

    pasarPila(origen, destino);
}

void fusionarRecursivo(struct Pila &pila1, struct Pila &pila2, struct Pila &auxiliar) {
    /*
    Estrategia:
    Se comparan las cimas de las pilas A y B.
    Se desapila el menor elemento y se apila en la pila auxiliar.
    Cuando una pila queda vacía, se pasan los elementos restantes de la otra.
    */

    if (esPilaVacia(pila1) and esPilaVacia(pila2)) return;

    if (esPilaVacia(pila1)) {
        apilar(auxiliar, desapilar(pila2));
        fusionarRecursivo(pila1, pila2, auxiliar);
        return;
    }

    if (esPilaVacia(pila2)) {
        apilar(auxiliar, desapilar(pila1));
        fusionarRecursivo(pila1, pila2, auxiliar);
        return;
    }

    if (cima(pila1).numero < cima(pila2).numero) {
        apilar(auxiliar, desapilar(pila1));
    } else {
        apilar(auxiliar, desapilar(pila2));
    }

    fusionarRecursivo(pila1, pila2, auxiliar);
}

void fusionar(struct Pila &pila1, struct Pila &pila2, struct Pila &pilaC) {
    /*
    Estrategia general:
    Primero se fusionan A y B en una pila auxiliar, tomando siempre el menor
    de las cimas. Luego se traslada la pila auxiliar hacia C para que C quede
    con los paquetes más pesados abajo y los más livianos arriba.
    */

    struct Pila auxiliar;
    construir(auxiliar);

    fusionarRecursivo(pila1, pila2, auxiliar);

    pasarPila(auxiliar, pilaC);
}
/*constructor de Pila*/
void construir(struct Pila & pilaTAD) {
    pilaTAD.inicio = nullptr;
    pilaTAD.longitud = 0;
}

/*Determina si la pila esta vacía*/
bool esPilaVacia(const struct Pila & pilaTAD) {
    return pilaTAD.inicio == nullptr;
}

int longitud(const struct Pila & pilaTAD) {
    return pilaTAD.longitud;
}

struct ElementoPila cima(const struct Pila & pilaTAD) {

    if (esPilaVacia(pilaTAD)) {
        cout << "La pila esta vacia por lo tanto no posee cima" << endl;
        exit(12); // valor de salida que indica que existe un error
    }
    return pilaTAD.inicio->elemento;
}

/* Push, añade un elemento a la parte superior de la pila */
void apilar(struct Pila & pilaTAD, const struct ElementoPila & elemento) {
    struct NodoPila *nuevo;
    nuevo = new NodoPila;
    nuevo->elemento = elemento;
    nuevo->siguiente = pilaTAD.inicio;
    pilaTAD.inicio = nuevo;
    pilaTAD.longitud++;
}

/* Pop, elimina un elemento de la parte superior de la pila*/
struct ElementoPila desapilar(struct Pila & pilaTAD) {
    struct NodoPila * nodoSale;
    struct ElementoPila elemento;
    elemento = pilaTAD.inicio->elemento;
    nodoSale = pilaTAD.inicio;
    pilaTAD.inicio = pilaTAD.inicio->siguiente;
    pilaTAD.longitud--;
    delete nodoSale;
    return elemento;
}

void imprimir(const struct Pila & pilaTAD) {
    if (esPilaVacia(pilaTAD)) {
        cout << "La pila esta vacia no se puede mostrar" << endl;
    } else {
        struct NodoPila * recorrido = pilaTAD.inicio;
        int estaImprimiendoLaCabeza = 1;
        cout << "[";

        while (recorrido != nullptr) {
            /*Este artificio coloca las comas después del inicio*/
            if ( not estaImprimiendoLaCabeza)
                cout << ", ";
            estaImprimiendoLaCabeza = 0;
            cout << recorrido->elemento.numero;
            recorrido = recorrido->siguiente;
        }
        cout << "]" << endl;
    }
}

void destruir(struct Pila & pilaTAD) {
    /*recorrido apunta al inicio del tad*/
    struct NodoPila * recorrido = pilaTAD.inicio;

    while (recorrido != nullptr) {
        /*NodoLista auxiliar que va servir para eliminar los NodoListas*/
        struct NodoPila * NodoListaAEliminar = recorrido;
        recorrido = recorrido->siguiente;
        delete NodoListaAEliminar;
    }
    /*la lista queda vacia*/
    pilaTAD.inicio = nullptr;
    pilaTAD.longitud = 0;
}
