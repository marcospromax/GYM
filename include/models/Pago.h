#ifndef PAGO_H
#define PAGO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE PAGO (Modelo) ====================
// Representa un pago realizado por un socio.
// Se guarda el historial completo, no solo un bool.

class Pago {
private:
    int id;
    int idSocio;
    float monto;
    string fecha;           // Formato: "YYYY-MM-DD"
    string metodoPago;      // "efectivo" | "tarjeta"
    string estado;          // "pagado" | "pendiente" | "vencido"

public:
    // Constructor vacío (para recuperar de la BD)
    Pago() {
        id = 0;
        idSocio = 0;
        monto = 0.0;
        fecha = "";
        metodoPago = "efectivo";
        estado = "pendiente";
    }

    // Constructor completo
    Pago(int idSocio, float monto, string fecha,
         string metodoPago, string estado) {
        this->id = 0;
        this->idSocio = idSocio;
        this->monto = monto;
        this->fecha = fecha;
        this->metodoPago = metodoPago;
        this->estado = estado;
    }

    // ---- Getters ----
    int getId()             { return id; }
    int getIdSocio()        { return idSocio; }
    float getMonto()        { return monto; }
    string getFecha()       { return fecha; }
    string getMetodoPago()  { return metodoPago; }
    string getEstado()      { return estado; }

    // ---- Setters ----
    void setId(int i)              { id = i; }
    void setIdSocio(int i)         { idSocio = i; }
    void setMonto(float m)         { monto = m; }
    void setFecha(string f)        { fecha = f; }
    void setMetodoPago(string m)   { metodoPago = m; }
    void setEstado(string e)       { estado = e; }

    void mostrarInformacion() {
        cout << "\nPago ID: "   << id;
        cout << "\nSocio ID: "  << idSocio;
        cout << "\nMonto: $"    << monto;
        cout << "\nFecha: "     << fecha;
        cout << "\nMétodo: "    << metodoPago;
        cout << "\nEstado: "    << estado << endl;
    }
};

#endif // PAGO_H
