#ifndef PROVEEDOR_H
#define PROVEEDOR_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE PROVEEDOR (Modelo) ====================
// Campos del SQL: id_proveedor, nombre, telefono, email, direccion

class Proveedor {
private:
    int id;
    string nombre;
    string telefono;
    string email;
    string direccion;

public:
    Proveedor() { id = 0; nombre = ""; telefono = ""; email = ""; direccion = ""; }

    Proveedor(string nombre, string telefono, string email, string direccion) {
        this->id = 0;
        this->nombre = nombre;
        this->telefono = telefono;
        this->email = email;
        this->direccion = direccion;
    }

    int getId()           { return id; }
    string getNombre()    { return nombre; }
    string getTelefono()  { return telefono; }
    string getEmail()     { return email; }
    string getDireccion() { return direccion; }

    void setId(int i)            { id = i; }
    void setNombre(string n)     { nombre = n; }
    void setTelefono(string t)   { telefono = t; }
    void setEmail(string e)      { email = e; }
    void setDireccion(string d)  { direccion = d; }

    void mostrarInformacion() {
        cout << "\nProveedor ID: " << id;
        cout << "\nNombre: "       << nombre;
        cout << "\nTelefono: "     << telefono;
        cout << "\nEmail: "        << email;
        cout << "\nDireccion: "    << direccion << endl;
    }
};

#endif // PROVEEDOR_H
