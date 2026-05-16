#include <iostream>
#include "Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
using namespace std;
#include <iomanip>
void     hanoi(int n,Pila &inicio,Pila &fin);
int main() {d
    struct Pila A;
    construir(A);
    apilar(A,{8});
    apilar(A,{3});
    apilar(A,{2});
    apilar(A,{1});
    // imprimir(A);
    struct Pila C;
    construir(C);
    hanoi(4,A,C);
    imprimir(C);
    return 0;
}
void     hanoi(int n,Pila &inicio,Pila &fin) {
    struct Pila B;
    construir(B);
    if (n==1) {
        struct ElementoPila disco=desapilar(inicio);
        apilar(fin,disco);
        return;
    }
    hanoi(n-1,inicio,B);
    struct ElementoPila disco=desapilar(inicio);
    apilar(fin,disco);
    hanoi(n-1,B,fin);

}
void pm(Pila &incio,Pila &fin) {
    cout<<incio.inicio->elemento.numero<<"->"<<fin.inicio->elemento.numero<<endl;
}
