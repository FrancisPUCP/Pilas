#include <iostream>
#include <iomanip>
using namespace std;
#include"Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
void fusionarAux(Pila &A,Pila &B,Pila &aux){

    while(!esPilaVacia(A) && !esPilaVacia(B)){
        if(cima(A).numero < cima(B).numero){
            apilar(aux,desapilar(A));
        }
        else{
            apilar(aux,desapilar(B));
        }
    }

    /*
        restantes de A
    */
    while(!esPilaVacia(A)){
        apilar(aux,desapilar(A));
    }

    /*
        restantes de B
    */
    while(!esPilaVacia(B)){
        apilar(aux,desapilar(B));
    }
}

void hanoi(int n,Pila &inicio,Pila &auxiliar, Pila &fin) {
    if (n==1) {
        apilar(fin,desapilar(inicio));
        return;
    }
    hanoi(n-1,inicio,fin,auxiliar);
    apilar(fin,desapilar(inicio));
    hanoi(n-1,auxiliar,inicio ,fin);
    // apilar(fin,desapilar(auxiliar));
    // apilar(fin,desapilar(inicio));
}
int main() {
    Pila A;
    construir(A);
    apilar(A, {5});
    apilar(A,{4});
    apilar(A,{2});
    // apilar(A,{3});
    Pila B;
    construir(B);
    // apilar(B, {6});
    apilar(B,{18});

    Pila C;
    construir(C);
    // hanoi(A.longitud,A,B,C);
    // imprimir(C);
    Pila aux;
    construir(aux);
    fusionarAux(A,B,aux);
    hanoi(longitud(aux),aux,A,C);
    imprimir(C);
    // mover_paquetes(A,B,C);
    return 0;
}

