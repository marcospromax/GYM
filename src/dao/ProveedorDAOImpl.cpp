#include "../../include/dao/ProveedorDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void ProveedorDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS proveedores ("
        "id_proveedor INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre       TEXT DEFAULT NULL,"
        "telefono     TEXT DEFAULT NULL,"
        "email        TEXT DEFAULT NULL,"
        "direccion    TEXT DEFAULT NULL"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla proveedores: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla proveedores lista." << endl; }
    con.cerrar();
}

void ProveedorDAOImpl::insertar(Proveedor p) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO proveedores (nombre,telefono,email,direccion) VALUES (?,?,?,?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, p.getNombre().c_str(),    -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, p.getTelefono().c_str(),  -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, p.getEmail().c_str(),     -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, p.getDireccion().c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Proveedor agregado correctamente." << endl;
    else cout << "Error al insertar proveedor: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void ProveedorDAOImpl::actualizar(Proveedor p) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE proveedores SET nombre=?,telefono=?,email=?,direccion=? WHERE id_proveedor=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, p.getNombre().c_str(),    -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, p.getTelefono().c_str(),  -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, p.getEmail().c_str(),     -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, p.getDireccion().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  5, p.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Proveedor actualizado correctamente." << endl;
    else cout << "Error al actualizar proveedor." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void ProveedorDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM proveedores WHERE id_proveedor=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Proveedor eliminado correctamente." << endl;
    else cout << "Error al eliminar proveedor." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Proveedor ProveedorDAOImpl::buscarPorId(int id) {
    Proveedor p; Conexion con("gimnasio.db"); if (!con.conectar()) return p;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM proveedores WHERE id_proveedor=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        p.setId(sqlite3_column_int(stmt, 0));
        p.setNombre((char*)sqlite3_column_text(stmt, 1));
        p.setTelefono((char*)sqlite3_column_text(stmt, 2));
        p.setEmail((char*)sqlite3_column_text(stmt, 3));
        p.setDireccion((char*)sqlite3_column_text(stmt, 4));
    } else { cout << "Proveedor no encontrado." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return p;
}

vector<Proveedor> ProveedorDAOImpl::listar() {
    vector<Proveedor> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM proveedores;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Proveedor p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setNombre((char*)sqlite3_column_text(stmt, 1));
        p.setTelefono((char*)sqlite3_column_text(stmt, 2));
        p.setEmail((char*)sqlite3_column_text(stmt, 3));
        p.setDireccion((char*)sqlite3_column_text(stmt, 4));
        lista.push_back(p);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}
