#ifndef PAGO_H
#define PAGO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE PAGO (Modelo) ====================
// Campos del SQL: id_pago, id_socio, fecha_pago, monto, metodo_pago

class Pago {
private:
    int id;
    int idSocio;
    string fechaPago;
    float monto;
    string metodoPago;

public:
    Pago() {
        id = 0; idSocio = 0; monto = 0.0;
        fechaPago = ""; metodoPago = "";
    }

    Pago(int idSocio, string fechaPago, float monto, string metodoPago) {
        this->id = 0;
        this->idSocio = idSocio;
        this->fechaPago = fechaPago;
        this->monto = monto;
        this->metodoPago = metodoPago;
    }

    // ---- Getters ----
    int getId()            { return id; }
    int getIdSocio()       { return idSocio; }
    string getFechaPago()  { return fechaPago; }
    float getMonto()       { return monto; }
    string getMetodoPago() { return metodoPago; }

    // ---- Setters ----
    void setId(int i)             { id = i; }
    void setIdSocio(int i)        { idSocio = i; }
    void setFechaPago(string f)   { fechaPago = f; }
    void setMonto(float m)        { monto = m; }
    void setMetodoPago(string m)  { metodoPago = m; }

    void mostrarInformacion() {
        cout << "\nPago ID: "    << id;
        cout << "\nSocio ID: "   << idSocio;
        cout << "\nFecha: "      << fechaPago;
        cout << "\nMonto: $"     << monto;
        cout << "\nMetodo: "     << metodoPago << endl;
    }
};

#endif // PAGO_H
