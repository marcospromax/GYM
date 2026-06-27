#ifndef RUTINA_H
#define RUTINA_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE RUTINA (Modelo) ====================
// Plantilla reutilizable de entrenamiento.
// Los ejercicios se guardan en su propia tabla (ver Ejercicio.h).

class Rutina {
private:
    int id;
    string nombre;
    string descripcion;
    string nivel;       // "principiante" | "intermedio" | "avanzado"

public:
    Rutina() {
        id = 0;
        nombre = "";
        descripcion = "";
        nivel = "principiante";
    }

    Rutina(string nombre, string descripcion, string nivel) {
        this->id = 0;
        this->nombre = nombre;
        this->descripcion = descripcion;
        this->nivel = nivel;
    }

    // ---- Getters ----
    int getId()              { return id; }
    string getNombre()       { return nombre; }
    string getDescripcion()  { return descripcion; }
    string getNivel()        { return nivel; }

    // ---- Setters ----
    void setId(int i)              { id = i; }
    void setNombre(string n)       { nombre = n; }
    void setDescripcion(string d)  { descripcion = d; }
    void setNivel(string n)        { nivel = n; }

    void mostrarInformacion() {
        cout << "\nRutina ID: "    << id;
        cout << "\nNombre: "       << nombre;
        cout << "\nDescripción: "  << descripcion;
        cout << "\nNivel: "        << nivel << endl;
    }
};

#endif // RUTINA_H
