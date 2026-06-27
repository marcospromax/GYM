#ifndef SOCIO_H
#define SOCIO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE SOCIO (Modelo) ====================
// Representa la entidad Socio. Solo guarda datos,
// sin lógica de base de datos.

class Socio {
private:
    int id;
    string nombre;
    int edad;
    float peso;
    bool cuotaPagada;
    string rutinaAsignada;

public:
    // Constructor vacío (necesario para cuando se recupera de la BD)
    Socio() {
        id = 0;
        edad = 0;
        peso = 0.0;
        cuotaPagada = false;
        rutinaAsignada = "Sin asignar";
    }

    // Constructor completo
    Socio(int id, string nombre, int edad, float peso) {
        this->id = id;
        this->nombre = nombre;
        this->edad = edad;
        this->peso = peso;
        this->cuotaPagada = false;
        this->rutinaAsignada = "Sin asignar";
    }

    // ---- Getters ----
    int getId()                { return id; }
    string getNombre()         { return nombre; }
    int getEdad()              { return edad; }
    float getPeso()            { return peso; }
    bool getCuotaPagada()      { return cuotaPagada; }
    string getRutinaAsignada() { return rutinaAsignada; }

    // ---- Setters ----
    void setId(int i)                { id = i; }
    void setNombre(string n)         { nombre = n; }
    void setEdad(int e)              { edad = e; }
    void setPeso(float p)            { peso = p; }
    void setCuotaPagada(bool c)      { cuotaPagada = c; }
    void setRutinaAsignada(string r) { rutinaAsignada = r; }

    // Muestra la información del socio en consola
    void mostrarInformacion() {
        cout << "\nID: "     << id;
        cout << "\nNombre: " << nombre;
        cout << "\nEdad: "   << edad;
        cout << "\nPeso: "   << peso << " kg";
        cout << "\nEstado: " << (cuotaPagada ? "Activo" : "Inactivo");
        cout << "\nRutina: " << rutinaAsignada << endl;
    }
};

#endif // SOCIO_H
