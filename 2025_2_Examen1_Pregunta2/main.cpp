#include <iostream>
#include <iostream>
#include <iomanip>
#include "Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
using namespace std;
void hanoi(int n,Pila &INICIO,Pila &AUXILIAR,Pila &FIN) {
    if (n==1) {
        apilar(FIN,desapilar(INICIO));
        return;
    }
    hanoi(n-1,INICIO,FIN,AUXILIAR);
    apilar(FIN,desapilar(INICIO));
    hanoi(n-1,AUXILIAR,INICIO ,FIN);
}
void fusionar_pilas(Pila &A,Pila &B,Pila &C){
    ElementoPila elementoA=desapilar(A);
    ElementoPila elementoB=desapilar(B);

    if (elementoA.numero < elementoB.numero) {
        apilar(C,elementoB);
        apilar(C,elementoA);
    }else {
        apilar(C,elementoA);
        apilar(C,elementoB);
    }
    while (!esPilaVacia(A) && !esPilaVacia(B)) {
        // obenemos los elementos de las cimas de las pilas A y B
        elementoA=cima(A);
        elementoB=cima(B);
        int cant_elementos_C=C.longitud;
        // ahora elegimos el menor
        if (elementoA.numero < elementoB.numero) { // elegir el A por ser menor
            hanoi(cant_elementos_C,C,A,B);
            apilar(C,desapilar(A));
            hanoi(cant_elementos_C,B,A,C);
        }else { // si es que B es menor
            hanoi(cant_elementos_C,C,B,A);
            apilar(C,desapilar(B));
            hanoi(cant_elementos_C,A,B,C);
        }
    }
    int n=C.longitud;
    if (not esPilaVacia(A)){ // significa que A tiene datos
        hanoi(n,C,B,A);
        n=A.longitud;
        hanoi(n,A,B,C);
    }
    if (not esPilaVacia(B)) { // significa que B tiene datos
        hanoi(n,C,A,B);
        n=B.longitud;
        hanoi(n,B,A,C);
    }
}
int main() {
    Pila A;
    construir(A);
    apilar(A, {20});
    apilar(A, {15});
    apilar(A,{6});
    apilar(A, {5});

    imprimir(A);
    Pila C;
    construir(C);
    Pila B;
    construir(B);
    apilar(B,{18});
    apilar(B,{12});
    apilar(B,{10});
    apilar(B,{2});
    // int n=5;
    // hanoi(n,A,B,C);
    fusionar_pilas(A,B,C);
    imprimir(C);
    return 0;
}
