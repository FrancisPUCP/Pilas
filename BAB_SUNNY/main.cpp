#include <iostream>
#include <iomanip>
#include "Bibliotecas/funcionesPila.h"
#include "Bibliotecas/Pila.h"
using namespace std;
void corrergir_frecuencias (Pila& pila, int *frecuencias,int n) {
    int maxima_frecuencia=0;
    int maxima_duracion=0;
    int i=0;
    int frecuencia_Actual;
    int duracion;
    while (i<n) { // recorremos el arreglo de frecuencias
        frecuencia_Actual= frecuencias[i]; // obtenemos la frecuencia
        ElementoPila frec;
        frec.valor=frecuencia_Actual; // asignamos la frecuencia al elemento de pila
        frec.inicio=i; // asignamos la posicion en la que nos encontramos
        if (esPilaVacia(pila) or frecuencia_Actual>=cima(pila).valor) { // recordar que al inicio esta vacia
            // solo almacenamos si la frecuencia es creciente o igual comparado a la cima
            apilar(pila,frec); // apilamos
            i++; // aumentamos para seguir recorriendo
        }else { // esta seccion es si una frecuencia es una menor a la cima
            // aca son las condicionales
            ElementoPila tope=desapilar(pila); // desapilamos la cima
            duracion= i-tope.inicio;// mientras mas desapilas mas crece la duracion
            if (duracion>maxima_duracion or
                (duracion==maxima_duracion && tope.valor>maxima_frecuencia)) {
                maxima_duracion=duracion;
                maxima_frecuencia=tope.valor;
            }
        }
    }
    // que pasa si todo es creciente la pila tiene aun elementos

    while (!esPilaVacia(pila)) {
        ElementoPila tope=desapilar(pila);
        duracion= n-tope.inicio;
        if (duracion>=maxima_duracion && tope.valor>maxima_frecuencia) {
            maxima_frecuencia=tope.valor;
            maxima_duracion=duracion;
        }
    }
    cout<<"Frecuencia maxima = "<<maxima_frecuencia<<endl;
    cout<<"Duracion maxima = "<<maxima_duracion<<endl;
}

int main() {
    int frecuencias[11]={1,2,1,4,5,6,4,5,2,2,1};
    int n=11;
    Pila pila;
    construir (pila);
    corrergir_frecuencias (pila,frecuencias,n);
    return 0;
}
