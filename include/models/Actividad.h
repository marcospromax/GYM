#ifndef ACTIVIDAD_H
#define ACTIVIDAD_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE ACTIVIDAD (Modelo) ====================
// Campos del SQL: id_actividad, nombre, descripcion

class Actividad {
private:
    int id;
    string nombre;
    string descripcion;

public:
    Actividad() { id = 0; nombre = ""; descripcion = ""; }

    Actividad(string nombre, string descripcion) {
        this->id = 0;
        this->nombre = nombre;
        this->descripcion = descripcion;
    }

    int getId()             { return id; }
    string getNombre()      { return nombre; }
    string getDescripcion() { return descripcion; }

    void setId(int i)             { id = i; }
    void setNombre(string n)      { nombre = n; }
    void setDescripcion(string d) { descripcion = d; }

    void mostrarInformacion() {
        cout << "\nActividad ID: " << id;
        cout << "\nNombre: "       << nombre;
        cout << "\nDescripcion: "  << descripcion << endl;
    }
};

#endif // ACTIVIDAD_H
