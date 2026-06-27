#ifndef RUTINA_H
#define RUTINA_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE RUTINA (Modelo) ====================
// Campos del SQL: id_rutina, nombre_rutina, objetivo

class Rutina {
private:
    int id;
    string nombreRutina;
    string objetivo;

public:
    Rutina() { id = 0; nombreRutina = ""; objetivo = ""; }

    Rutina(string nombreRutina, string objetivo) {
        this->id = 0;
        this->nombreRutina = nombreRutina;
        this->objetivo = objetivo;
    }

    int getId()              { return id; }
    string getNombreRutina() { return nombreRutina; }
    string getObjetivo()     { return objetivo; }

    void setId(int i)               { id = i; }
    void setNombreRutina(string n)  { nombreRutina = n; }
    void setObjetivo(string o)      { objetivo = o; }

    void mostrarInformacion() {
        cout << "\nRutina ID: " << id;
        cout << "\nNombre: "    << nombreRutina;
        cout << "\nObjetivo: "  << objetivo << endl;
    }
};

#endif // RUTINA_H
