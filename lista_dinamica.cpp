#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct nodo {
    string nombre;
    string apellido;
    string carnet;
    string email;
    string telefono;
    float notas[5];
    nodo* siguiente;
};

bool validarNota(float nota) {
    return nota >= 0.0f && nota <= 10.0f;
}

int main(){
    nodo* cabeza = nullptr;
    nodo* nuevo = nullptr;
    nodo* auxiliar = nullptr;
    char opcion;
    do {
        cout << "Desea ingresar la informacion de un alumno? (S/N): ";
        cin >> opcion;
        opcion = toupper(opcion);
        while (opcion != 'S' && opcion != 'N') {
            cout << "Opcion invalida. Ingrese S o N: ";
            cin >> opcion;
            opcion = toupper(opcion);
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if (opcion == 'S') {
            nuevo = new nodo();
            cout << "Nombre: ";
            getline(cin, nuevo->nombre);
            cout << "Apellido: ";
            getline(cin, nuevo->apellido);
            cout << "Carnet: ";
            getline(cin, nuevo->carnet);
            cout << "Email: ";
            getline(cin, nuevo->email);
            cout << "Telefono: ";
            getline(cin, nuevo->telefono);
            for (int i = 0; i < 5; i++) {
                float nota;
                bool notaValida = false;
                do {
                    cout << "Ingrese la nota de la tarea " << (i + 1) << " [0-10]: ";
                    cin >> nota;
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Entrada invalida. Por favor ingrese un numero entre 0 y 10." << endl;
                        continue;
                    }
                    notaValida = validarNota(nota);
                    if (!notaValida) {
                        cout << "Nota invalida. La nota debe ser entre 0 y 10." << endl;
                    }
                } while (!notaValida);
                nuevo->notas[i] = nota;
            }
            nuevo->siguiente = nullptr;
            if (cabeza == nullptr) {
                cabeza = nuevo;
            } else {
                auxiliar = cabeza;
                while (auxiliar->siguiente != nullptr) {
                    auxiliar = auxiliar->siguiente;
                }
                auxiliar->siguiente = nuevo;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    } while (opcion != 'N');
    cout << "\nLista de alumnos:\n";
    cout << "------------------\n";
    auxiliar = cabeza;
    int contador = 1;
    while (auxiliar != nullptr) {
        cout << "Alumno #" << contador << endl;
        cout << "Carnet: " << auxiliar->carnet << " | Nombre: " << auxiliar->nombre << " " << auxiliar->apellido << "\n";
        cout << "Notas: ";
        for (int i = 0; i < 5; i++) {
            cout << auxiliar->notas[i];
            if (i < 4) cout << ", ";
        }
        cout << "\n\n";
        auxiliar = auxiliar->siguiente;
        contador++;
    } 
    auxiliar = cabeza;
    if (auxiliar == nullptr) {
        cout << "La lista ya se encuentra vacia. No hay memoria que liberar." << endl;
    } else {
        while (auxiliar != nullptr) {
            nodo* temp = auxiliar;
            auxiliar = auxiliar->siguiente;
            delete temp;
        }
        cout << "Memoria liberada correctamente." << endl;
    }
    return 0;
}