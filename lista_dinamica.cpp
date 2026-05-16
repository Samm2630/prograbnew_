#include <iostream>
using namespace std;

struct nodo {
    int dato;
    nodo* siguiente;
};

int main() {
    nodo* cabeza = NULL;
    nodo* nuevo = NULL;
    nodo* auxiliar = NULL;
    char opcion;
    int valor;
    do{
        cout << "Desea ingresar un nuevo valor? (S/N): ";
        cin >> opcion;
        opcion = toupper(opcion);
        if (opcion == 'S'){
            nuevo = new nodo();
            cout << "Ingrese un valor entero: ";
            cin >> valor;
            nuevo -> dato = valor;
            nuevo -> siguiente = NULL;
            // vacia
            if (cabeza == NULL) {
                cabeza = nuevo;
            } else {
                auxiliar = cabeza;
                while (auxiliar->siguiente != NULL) {
                    auxiliar = auxiliar->siguiente;
                }
                auxiliar->siguiente = nuevo;
            }
        }
    } while (opcion != 'N');
    cout << "\nContenido de la lista:\n\n";
    auxiliar = cabeza;
    while (auxiliar != NULL) {
        cout << "[" << auxiliar->dato << " | ";
        if (auxiliar->siguiente == NULL) {
            cout << "NULL";
        } else {
            cout << "*";
        }
        cout << "]";
        if (auxiliar->siguiente != NULL) {
            cout << " -> ";
        }
        auxiliar = auxiliar->siguiente;
    }
    auxiliar = cabeza;
    while (auxiliar != NULL) {
        nodo* temp = auxiliar;
        auxiliar = auxiliar->siguiente;
        delete temp;
    }
    cout << "\n\nMemoria liberada correctamente.\n";
    return 0;
}