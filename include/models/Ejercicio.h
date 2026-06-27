#ifndef EJERCICIO_H
#define EJERCICIO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE EJERCICIO (Modelo) ====================
// Representa un ejercicio dentro de una rutina.
// Cada rutina puede tener muchos ejercicios (relación 1:N).

class Ejercicio {
private:
    int id;
    int idRutina;       // Rutina a la que pertenece
    string nombre;
    int series;
    int repeticiones;
    string descripcion;

public:
    // Constructor vacío
    Ejercicio() {
        id = 0;
        idRutina = 0;
        series = 0;
        repeticiones = 0;
        descripcion = "";
    }

    // Constructor completo
    Ejercicio(int idRutina, string nombre, int series,
              int repeticiones, string descripcion) {
        this->id = 0;
        this->idRutina = idRutina;
        this->nombre = nombre;
        this->series = series;
        this->repeticiones = repeticiones;
        this->descripcion = descripcion;
    }

    // ---- Getters ----
    int getId()              { return id; }
    int getIdRutina()        { return idRutina; }
    string getNombre()       { return nombre; }
    int getSeries()          { return series; }
    int getRepeticiones()    { return repeticiones; }
    string getDescripcion()  { return descripcion; }

    // ---- Setters ----
    void setId(int i)               { id = i; }
    void setIdRutina(int i)         { idRutina = i; }
    void setNombre(string n)        { nombre = n; }
    void setSeries(int s)           { series = s; }
    void setRepeticiones(int r)     { repeticiones = r; }
    void setDescripcion(string d)   { descripcion = d; }

    void mostrarInformacion() {
        cout << "\nEjercicio ID: " << id;
        cout << "\nNombre: "       << nombre;
        cout << "\nSeries: "       << series;
        cout << "\nRepeticiones: " << repeticiones;
        cout << "\nDescripción: "  << descripcion << endl;
    }
};

#endif // EJERCICIO_H
