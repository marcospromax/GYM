#include "../../include/dao/ActividadDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void ActividadDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS actividades ("
        "id_actividad INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre       TEXT NOT NULL,"
        "descripcion  TEXT DEFAULT NULL"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla actividades: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla actividades lista." << endl; }
    con.cerrar();
}

void ActividadDAOImpl::insertar(Actividad a) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO actividades (nombre, descripcion) VALUES (?, ?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, a.getNombre().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, a.getDescripcion().c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Actividad agregada correctamente." << endl;
    else cout << "Error al insertar actividad: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void ActividadDAOImpl::actualizar(Actividad a) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE actividades SET nombre=?, descripcion=? WHERE id_actividad=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, a.getNombre().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, a.getDescripcion().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  3, a.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Actividad actualizada correctamente." << endl;
    else cout << "Error al actualizar actividad." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void ActividadDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM actividades WHERE id_actividad=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Actividad eliminada correctamente." << endl;
    else cout << "Error al eliminar actividad." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Actividad ActividadDAOImpl::buscarPorId(int id) {
    Actividad a; Conexion con("gimnasio.db"); if (!con.conectar()) return a;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM actividades WHERE id_actividad=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        a.setId(sqlite3_column_int(stmt, 0));
        a.setNombre((char*)sqlite3_column_text(stmt, 1));
        a.setDescripcion((char*)sqlite3_column_text(stmt, 2));
    } else { cout << "Actividad no encontrada." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return a;
}

vector<Actividad> ActividadDAOImpl::listar() {
    vector<Actividad> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM actividades;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Actividad a;
        a.setId(sqlite3_column_int(stmt, 0));
        a.setNombre((char*)sqlite3_column_text(stmt, 1));
        a.setDescripcion((char*)sqlite3_column_text(stmt, 2));
        lista.push_back(a);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}
