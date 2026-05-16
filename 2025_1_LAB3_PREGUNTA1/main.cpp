#include <iostream>
#include <iomanip>
#include "Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
using namespace std;
bool posicion_valida(char matriz[5][6],int i,int j) {
    return (i>=0 && i<5 && j>=0 && j<6 && matriz[i][j]==' ');
}
void encontrar_ruta(char matriz[5][6],int i,int j,int n,int m) {
    Pila auxiliar;
    construir(auxiliar);
    // colocar la posicion inicial
    apilar(auxiliar,{i,j});
    // marcamos
    matriz[i][j]='x';
    while (!esPilaVacia(auxiliar)) {
        ElementoPila posicion=cima(auxiliar);
        int fila=posicion.i;
        int columna=posicion.j;
        // caso base
        if (posicion.i==n-1 && posicion.j==m-1) {
            cout<<"Ruta encontrada"<<endl;
            return;
        }
        // nos movemos a la derecha

        if (posicion_valida(matriz,fila+1,columna)) { // si hacia abajo es valido
            // nos movemos
            apilar(auxiliar,{fila+1,columna});
            matriz[fila+1][columna]='x';
        } else if (posicion_valida(matriz,fila,columna+1)){ // si a la derecha es valido
            // nos movemos
            apilar(auxiliar,{fila,columna+1});
            matriz[fila][columna+1]='x';
        }else{
            // si no puedo moverme ni a la derecha ni a abajo, significa que esa celda no sirve
            desapilar(auxiliar);
             // marcamos esa celda como no valida
            matriz[posicion.i][posicion.j]='.';
        }
    }
    cout <<"No existe ruta"<<endl;
}

int main() {

    char matriz[5][6]{
        {' ',' ','*',' ',' ','*'},
        {' ',' ',' ',' ',' ',' '},
        {' ','*',' ','*',' ',' '},
        {' ','*',' ',' ','*',' '},
        {'*',' ',' ',' ',' ',' '}
    };
    encontrar_ruta(matriz,0,0,5,6);
    for (int i=0;i<5;i++) {
        for (int j=0;j<6;j++) {
            cout<<matriz[i][j]<<" ";
        }
        cout<<endl;
    }
    return 0;
}

