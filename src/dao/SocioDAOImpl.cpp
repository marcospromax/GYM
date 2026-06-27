#include "../../include/dao/SocioDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void SocioDAOImpl::crearTabla() {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS socios ("
        "id           INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre       TEXT    NOT NULL,"
        "edad         INTEGER NOT NULL,"
        "peso         REAL    DEFAULT NULL,"
        "altura       REAL    DEFAULT NULL,"
        "cuota_pagada INTEGER DEFAULT 0,"
        "telefono     TEXT    DEFAULT NULL,"
        "email        TEXT    DEFAULT NULL"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla socios: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla socios lista." << endl; }
    con.cerrar();
}

void SocioDAOImpl::insertar(Socio s) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO socios (nombre,edad,peso,altura,cuota_pagada,telefono,email) VALUES (?,?,?,?,?,?,?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt,   1, s.getNombre().c_str(),   -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    2, s.getEdad());
    sqlite3_bind_double(stmt, 3, s.getPeso());
    sqlite3_bind_double(stmt, 4, s.getAltura());
    sqlite3_bind_int(stmt,    5, s.getCuotaPagada() ? 1 : 0);
    sqlite3_bind_text(stmt,   6, s.getTelefono().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt,   7, s.getEmail().c_str(),    -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Socio agregado correctamente." << endl;
    else cout << "Error al insertar socio: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void SocioDAOImpl::actualizar(Socio s) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE socios SET nombre=?,edad=?,peso=?,altura=?,cuota_pagada=?,telefono=?,email=? WHERE id=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt,   1, s.getNombre().c_str(),   -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    2, s.getEdad());
    sqlite3_bind_double(stmt, 3, s.getPeso());
    sqlite3_bind_double(stmt, 4, s.getAltura());
    sqlite3_bind_int(stmt,    5, s.getCuotaPagada() ? 1 : 0);
    sqlite3_bind_text(stmt,   6, s.getTelefono().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt,   7, s.getEmail().c_str(),    -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    8, s.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Socio actualizado correctamente." << endl;
    else cout << "Error al actualizar socio: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void SocioDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM socios WHERE id=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Socio eliminado correctamente." << endl;
    else cout << "Error al eliminar socio: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Socio SocioDAOImpl::buscarPorId(int id) {
    Socio s; Conexion con("gimnasio.db"); if (!con.conectar()) return s;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM socios WHERE id=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        s.setId(sqlite3_column_int(stmt, 0));
        s.setNombre((char*)sqlite3_column_text(stmt, 1));
        s.setEdad(sqlite3_column_int(stmt, 2));
        s.setPeso((float)sqlite3_column_double(stmt, 3));
        s.setAltura((float)sqlite3_column_double(stmt, 4));
        s.setCuotaPagada(sqlite3_column_int(stmt, 5) == 1);
        s.setTelefono((char*)sqlite3_column_text(stmt, 6));
        s.setEmail((char*)sqlite3_column_text(stmt, 7));
    } else { cout << "Socio no encontrado." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return s;
}

vector<Socio> SocioDAOImpl::listar() {
    vector<Socio> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM socios;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Socio s;
        s.setId(sqlite3_column_int(stmt, 0));
        s.setNombre((char*)sqlite3_column_text(stmt, 1));
        s.setEdad(sqlite3_column_int(stmt, 2));
        s.setPeso((float)sqlite3_column_double(stmt, 3));
        s.setAltura((float)sqlite3_column_double(stmt, 4));
        s.setCuotaPagada(sqlite3_column_int(stmt, 5) == 1);
        s.setTelefono((char*)sqlite3_column_text(stmt, 6));
        s.setEmail((char*)sqlite3_column_text(stmt, 7));
        lista.push_back(s);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

void SocioDAOImpl::registrarPago(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "UPDATE socios SET cuota_pagada=1 WHERE id=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Cuota registrada correctamente." << endl;
    else cout << "Error al registrar pago." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}
