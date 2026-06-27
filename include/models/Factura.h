#ifndef FACTURA_H
#define FACTURA_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE FACTURA (Modelo) ====================
// Campos del SQL: id_factura, id_pago, fecha, subtotal, iva, total, numero_factura

class Factura {
private:
    int id;
    int idPago;
    string fecha;
    float subtotal;
    float iva;
    float total;
    string numeroFactura;

public:
    Factura() {
        id = 0; idPago = 0; subtotal = 0.0; iva = 0.0; total = 0.0;
        fecha = ""; numeroFactura = "";
    }

    Factura(int idPago, string fecha, float subtotal, float iva,
            float total, string numeroFactura) {
        this->id = 0;
        this->idPago = idPago;
        this->fecha = fecha;
        this->subtotal = subtotal;
        this->iva = iva;
        this->total = total;
        this->numeroFactura = numeroFactura;
    }

    int getId()               { return id; }
    int getIdPago()           { return idPago; }
    string getFecha()         { return fecha; }
    float getSubtotal()       { return subtotal; }
    float getIva()            { return iva; }
    float getTotal()          { return total; }
    string getNumeroFactura() { return numeroFactura; }

    void setId(int i)                  { id = i; }
    void setIdPago(int i)              { idPago = i; }
    void setFecha(string f)            { fecha = f; }
    void setSubtotal(float s)          { subtotal = s; }
    void setIva(float v)               { iva = v; }
    void setTotal(float t)             { total = t; }
    void setNumeroFactura(string n)    { numeroFactura = n; }

    void mostrarInformacion() {
        cout << "\nFactura N°: "  << numeroFactura;
        cout << "\nID: "          << id;
        cout << "\nPago ID: "     << idPago;
        cout << "\nFecha: "       << fecha;
        cout << "\nSubtotal: $"   << subtotal;
        cout << "\nIVA: $"        << iva;
        cout << "\nTotal: $"      << total << endl;
    }
};

#endif // FACTURA_H
