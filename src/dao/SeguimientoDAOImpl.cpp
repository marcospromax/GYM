#include "../../include/dao/SeguimientoDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void SeguimientoDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS seguimiento ("
        "id_seguimiento INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_socio       INTEGER DEFAULT NULL,"
        "fecha_registro TEXT    DEFAULT NULL,"
        "peso           REAL    DEFAULT NULL,"
        "observaciones  TEXT    DEFAULT NULL,"
        "FOREIGN KEY (id_socio) REFERENCES socios(id)"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla seguimiento: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla seguimiento lista." << endl; }
    con.cerrar();
}

void SeguimientoDAOImpl::insertar(Seguimiento s) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO seguimiento (id_socio,fecha_registro,peso,observaciones) VALUES (?,?,?,?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, s.getIdSocio());
    sqlite3_bind_text(stmt,   2, s.getFechaRegistro().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, s.getPeso());
    sqlite3_bind_text(stmt,   4, s.getObservaciones().c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Seguimiento registrado correctamente." << endl;
    else cout << "Error al insertar seguimiento: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void SeguimientoDAOImpl::actualizar(Seguimiento s) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE seguimiento SET id_socio=?,fecha_registro=?,peso=?,observaciones=? WHERE id_seguimiento=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, s.getIdSocio());
    sqlite3_bind_text(stmt,   2, s.getFechaRegistro().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, s.getPeso());
    sqlite3_bind_text(stmt,   4, s.getObservaciones().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    5, s.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Seguimiento actualizado correctamente." << endl;
    else cout << "Error al actualizar seguimiento." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void SeguimientoDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM seguimiento WHERE id_seguimiento=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Seguimiento eliminado correctamente." << endl;
    else cout << "Error al eliminar seguimiento." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Seguimiento SeguimientoDAOImpl::buscarPorId(int id) {
    Seguimiento s; Conexion con("gimnasio.db"); if (!con.conectar()) return s;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM seguimiento WHERE id_seguimiento=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        s.setId(sqlite3_column_int(stmt, 0));
        s.setIdSocio(sqlite3_column_int(stmt, 1));
        s.setFechaRegistro((char*)sqlite3_column_text(stmt, 2));
        s.setPeso((float)sqlite3_column_double(stmt, 3));
        s.setObservaciones((char*)sqlite3_column_text(stmt, 4));
    } else { cout << "Seguimiento no encontrado." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return s;
}

vector<Seguimiento> SeguimientoDAOImpl::listar() {
    vector<Seguimiento> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM seguimiento ORDER BY fecha_registro DESC;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Seguimiento s;
        s.setId(sqlite3_column_int(stmt, 0));
        s.setIdSocio(sqlite3_column_int(stmt, 1));
        s.setFechaRegistro((char*)sqlite3_column_text(stmt, 2));
        s.setPeso((float)sqlite3_column_double(stmt, 3));
        s.setObservaciones((char*)sqlite3_column_text(stmt, 4));
        lista.push_back(s);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

vector<Seguimiento> SeguimientoDAOImpl::listarPorSocio(int idSocio) {
    vector<Seguimiento> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM seguimiento WHERE id_socio=? ORDER BY fecha_registro DESC;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Seguimiento s;
        s.setId(sqlite3_column_int(stmt, 0));
        s.setIdSocio(sqlite3_column_int(stmt, 1));
        s.setFechaRegistro((char*)sqlite3_column_text(stmt, 2));
        s.setPeso((float)sqlite3_column_double(stmt, 3));
        s.setObservaciones((char*)sqlite3_column_text(stmt, 4));
        lista.push_back(s);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

Seguimiento SeguimientoDAOImpl::ultimoRegistro(int idSocio) {
    Seguimiento s; Conexion con("gimnasio.db"); if (!con.conectar()) return s;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM seguimiento WHERE id_socio=? ORDER BY fecha_registro DESC LIMIT 1;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        s.setId(sqlite3_column_int(stmt, 0));
        s.setIdSocio(sqlite3_column_int(stmt, 1));
        s.setFechaRegistro((char*)sqlite3_column_text(stmt, 2));
        s.setPeso((float)sqlite3_column_double(stmt, 3));
        s.setObservaciones((char*)sqlite3_column_text(stmt, 4));
    } else { cout << "No hay registros para este socio." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return s;
}
