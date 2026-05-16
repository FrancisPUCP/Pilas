#include <iostream>
#include "Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
#include <iomanip>
using namespace std;
bool esvalido(int laberinto[3][5],int i,int j,int n,int m) {
    return (i>=0 && i<n && j>=0 && j<m && laberinto[i][j]==1);
}
void recorrer_laberinto(int laberinto[3][5],int i,int j,int n,int m) {
    // creamos la pila
    struct Pila pila;
    construir(pila);
    // primero el actual
    struct ElementoPila inicio={i,j};
    apilar(pila,inicio);
    while (!esPilaVacia(pila)) {
        // primero desapilamos
        struct ElementoPila actual=desapilar(pila);
        int fila=actual.fila;
        int columna=actual.columna;

        // condicionales
        if (laberinto[fila][columna]!=1) continue; // no nos sirve
        laberinto[fila][columna]=3; // marcamos como visitado
        if (fila==n-1 && columna==m-1) return;

        // derecha
        if (esvalido(laberinto,fila,columna+1,n,m)) {
            struct ElementoPila posicion={fila,columna+1};
            apilar(pila,posicion);
        }
        // izquierda
        if (esvalido(laberinto,fila,columna-1,n,m)) {
            struct ElementoPila posicion={fila,columna-1};
            apilar(pila,posicion);
        }
        // arriba
        if (esvalido(laberinto,fila-1,columna,n,m)) {
            struct ElementoPila posicion={fila-1,columna};
            apilar(pila,posicion);
        }
        // abajo
        if (esvalido(laberinto,fila+1,columna,n,m)) {
            struct ElementoPila posicion={fila+1,columna};
            apilar(pila,posicion);
        }

        // ahora nos movemos

    }

}
int main() {
    int laberinto [3][5]={
            {1,0,1,1,1},
            {1,1,1,0,1},
            {0,0,1,0,1}
    };

    recorrer_laberinto(laberinto,0,0,3,5);
    for (int i=0;i<3;i++) {
        for (int j=0;j<5;j++) {
            cout << laberinto[i][j]<<" ";
        }
        cout << endl;
    }
}