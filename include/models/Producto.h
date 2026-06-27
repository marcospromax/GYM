#ifndef PRODUCTO_H
#define PRODUCTO_H

#include <string>
#include <iostream>
using namespace std;

// ==================== CLASE PRODUCTO (Modelo) ====================
// Campos del SQL: id_producto, id_proveedor, nombre, stock, precio, categoria, stock_minimo

class Producto {
private:
    int id;
    int idProveedor;
    string nombre;
    int stock;
    float precio;
    string categoria;
    int stockMinimo;

public:
    Producto() {
        id = 0; idProveedor = 0; stock = 0; precio = 0.0; stockMinimo = 0;
        nombre = ""; categoria = "";
    }

    Producto(int idProveedor, string nombre, int stock, float precio,
             string categoria, int stockMinimo) {
        this->id = 0;
        this->idProveedor = idProveedor;
        this->nombre = nombre;
        this->stock = stock;
        this->precio = precio;
        this->categoria = categoria;
        this->stockMinimo = stockMinimo;
    }

    int getId()           { return id; }
    int getIdProveedor()  { return idProveedor; }
    string getNombre()    { return nombre; }
    int getStock()        { return stock; }
    float getPrecio()     { return precio; }
    string getCategoria() { return categoria; }
    int getStockMinimo()  { return stockMinimo; }

    void setId(int i)              { id = i; }
    void setIdProveedor(int i)     { idProveedor = i; }
    void setNombre(string n)       { nombre = n; }
    void setStock(int s)           { stock = s; }
    void setPrecio(float p)        { precio = p; }
    void setCategoria(string c)    { categoria = c; }
    void setStockMinimo(int s)     { stockMinimo = s; }

    void mostrarInformacion() {
        cout << "\nProducto ID: "   << id;
        cout << "\nProveedor ID: "  << idProveedor;
        cout << "\nNombre: "        << nombre;
        cout << "\nCategoria: "     << categoria;
        cout << "\nStock: "         << stock;
        cout << "\nStock minimo: "  << stockMinimo;
        cout << "\nPrecio: $"       << precio << endl;
    }
};

#endif // PRODUCTO_H
