#ifndef INSCRIPCIONACTIVIDAD_H
#define INSCRIPCIONACTIVIDAD_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE INSCRIPCIONACTIVIDAD (Modelo) ====================
// Campos del SQL: id_inscripcion, id_socio, id_actividad, fecha_inscripcion

class InscripcionActividad {
private:
    int id;
    int idSocio;
    int idActividad;
    string fechaInscripcion;

public:
    InscripcionActividad() {
        id = 0; idSocio = 0; idActividad = 0; fechaInscripcion = "";
    }

    InscripcionActividad(int idSocio, int idActividad, string fechaInscripcion) {
        this->id = 0;
        this->idSocio = idSocio;
        this->idActividad = idActividad;
        this->fechaInscripcion = fechaInscripcion;
    }

    int getId()                  { return id; }
    int getIdSocio()             { return idSocio; }
    int getIdActividad()         { return idActividad; }
    string getFechaInscripcion() { return fechaInscripcion; }

    void setId(int i)                   { id = i; }
    void setIdSocio(int i)              { idSocio = i; }
    void setIdActividad(int i)          { idActividad = i; }
    void setFechaInscripcion(string f)  { fechaInscripcion = f; }

    void mostrarInformacion() {
        cout << "\nInscripcion ID: " << id;
        cout << "\nSocio ID: "       << idSocio;
        cout << "\nActividad ID: "   << idActividad;
        cout << "\nFecha: "          << fechaInscripcion << endl;
    }
};

#endif // INSCRIPCIONACTIVIDAD_H
