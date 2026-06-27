#ifndef SEGUIMIENTO_H
#define SEGUIMIENTO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE SEGUIMIENTO (Modelo) ====================
// Historial de métricas físicas de un socio a lo largo del tiempo.
// Cada registro es una medición en una fecha determinada.

class Seguimiento {
private:
    int id;
    int idSocio;
    float peso;         // kg
    float altura;       // cm
    float porcentajeGrasa;
    string fecha;       // "YYYY-MM-DD"

public:
    Seguimiento() {
        id = 0;
        idSocio = 0;
        peso = 0.0;
        altura = 0.0;
        porcentajeGrasa = 0.0;
        fecha = "";
    }

    Seguimiento(int idSocio, float peso, float altura,
                float porcentajeGrasa, string fecha) {
        this->id = 0;
        this->idSocio = idSocio;
        this->peso = peso;
        this->altura = altura;
        this->porcentajeGrasa = porcentajeGrasa;
        this->fecha = fecha;
    }

    // ---- Getters ----
    int getId()                  { return id; }
    int getIdSocio()             { return idSocio; }
    float getPeso()              { return peso; }
    float getAltura()            { return altura; }
    float getPorcentajeGrasa()   { return porcentajeGrasa; }
    string getFecha()            { return fecha; }

    // ---- Setters ----
    void setId(int i)                   { id = i; }
    void setIdSocio(int i)              { idSocio = i; }
    void setPeso(float p)               { peso = p; }
    void setAltura(float a)             { altura = a; }
    void setPorcentajeGrasa(float g)    { porcentajeGrasa = g; }
    void setFecha(string f)             { fecha = f; }

    void mostrarInformacion() {
        cout << "\nSeguimiento ID: "   << id;
        cout << "\nSocio ID: "         << idSocio;
        cout << "\nFecha: "            << fecha;
        cout << "\nPeso: "             << peso << " kg";
        cout << "\nAltura: "           << altura << " cm";
        cout << "\n% Grasa: "          << porcentajeGrasa << "%" << endl;
    }
};

#endif // SEGUIMIENTO_H
