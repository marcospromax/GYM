#ifndef CONEXION_H
#define CONEXION_H

#include <string>
#include <sqlite3.h>
using namespace std;

// ==================== CLASE CONEXION ====================
// Maneja la conexión con la base de datos SQLite.

class Conexion {
private:
    sqlite3* db;
    string nombreBD;

public:
    Conexion(string nombreBD);
    bool conectar();
    sqlite3* getDB();
    void cerrar();
};

#endif // CONEXION_H
