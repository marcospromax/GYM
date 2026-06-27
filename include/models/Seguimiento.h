#ifndef SEGUIMIENTO_H
#define SEGUIMIENTO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE SEGUIMIENTO (Modelo) ====================
// Campos del SQL: id_seguimiento, id_socio, fecha_registro, peso, observaciones

class Seguimiento {
private:
    int id;
    int idSocio;
    string fechaRegistro;
    float peso;
    string observaciones;

public:
    Seguimiento() {
        id = 0; idSocio = 0; peso = 0.0;
        fechaRegistro = ""; observaciones = "";
    }

    Seguimiento(int idSocio, string fechaRegistro, float peso, string observaciones) {
        this->id = 0;
        this->idSocio = idSocio;
        this->fechaRegistro = fechaRegistro;
        this->peso = peso;
        this->observaciones = observaciones;
    }

    int getId()                { return id; }
    int getIdSocio()           { return idSocio; }
    string getFechaRegistro()  { return fechaRegistro; }
    float getPeso()            { return peso; }
    string getObservaciones()  { return observaciones; }

    void setId(int i)                  { id = i; }
    void setIdSocio(int i)             { idSocio = i; }
    void setFechaRegistro(string f)    { fechaRegistro = f; }
    void setPeso(float p)              { peso = p; }
    void setObservaciones(string o)    { observaciones = o; }

    void mostrarInformacion() {
        cout << "\nSeguimiento ID: "  << id;
        cout << "\nSocio ID: "        << idSocio;
        cout << "\nFecha: "           << fechaRegistro;
        cout << "\nPeso: "            << peso << " kg";
        cout << "\nObservaciones: "   << observaciones << endl;
    }
};

#endif // SEGUIMIENTO_H
