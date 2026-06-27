#ifndef SOCIO_H
#define SOCIO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE SOCIO (Modelo) ====================
// Campos del SQL: id, nombre, edad, peso, altura, cuota_pagada, telefono, email

class Socio {
private:
    int id;
    string nombre;
    int edad;
    float peso;
    float altura;
    bool cuotaPagada;
    string telefono;
    string email;

public:
    Socio() {
        id = 0; edad = 0; peso = 0.0; altura = 0.0; cuotaPagada = false;
        nombre = ""; telefono = ""; email = "";
    }

    Socio(string nombre, int edad, float peso, float altura,
          string telefono, string email) {
        this->id = 0;
        this->nombre = nombre;
        this->edad = edad;
        this->peso = peso;
        this->altura = altura;
        this->cuotaPagada = false;
        this->telefono = telefono;
        this->email = email;
    }

    // ---- Getters ----
    int getId()            { return id; }
    string getNombre()     { return nombre; }
    int getEdad()          { return edad; }
    float getPeso()        { return peso; }
    float getAltura()      { return altura; }
    bool getCuotaPagada()  { return cuotaPagada; }
    string getTelefono()   { return telefono; }
    string getEmail()      { return email; }

    // ---- Setters ----
    void setId(int i)            { id = i; }
    void setNombre(string n)     { nombre = n; }
    void setEdad(int e)          { edad = e; }
    void setPeso(float p)        { peso = p; }
    void setAltura(float a)      { altura = a; }
    void setCuotaPagada(bool c)  { cuotaPagada = c; }
    void setTelefono(string t)   { telefono = t; }
    void setEmail(string e)      { email = e; }

    void mostrarInformacion() {
        cout << "\nID: "      << id;
        cout << "\nNombre: "  << nombre;
        cout << "\nEdad: "    << edad;
        cout << "\nPeso: "    << peso    << " kg";
        cout << "\nAltura: "  << altura  << " m";
        cout << "\nTelefono: "<< telefono;
        cout << "\nEmail: "   << email;
        cout << "\nEstado: "  << (cuotaPagada ? "Activo" : "Inactivo") << endl;
    }
};

#endif // SOCIO_H
