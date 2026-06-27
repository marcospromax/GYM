#include "../../include/dao/InscripcionActividadDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void InscripcionActividadDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS inscripcion_actividades ("
        "id_inscripcion    INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_socio          INTEGER DEFAULT NULL,"
        "id_actividad      INTEGER DEFAULT NULL,"
        "fecha_inscripcion TEXT    DEFAULT NULL,"
        "FOREIGN KEY (id_socio)     REFERENCES socios(id),"
        "FOREIGN KEY (id_actividad) REFERENCES actividades(id_actividad)"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla inscripcion_actividades: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla inscripcion_actividades lista." << endl; }
    con.cerrar();
}

void InscripcionActividadDAOImpl::insertar(InscripcionActividad i) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO inscripcion_actividades (id_socio,id_actividad,fecha_inscripcion) VALUES (?,?,?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,  1, i.getIdSocio());
    sqlite3_bind_int(stmt,  2, i.getIdActividad());
    sqlite3_bind_text(stmt, 3, i.getFechaInscripcion().c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Inscripcion registrada correctamente." << endl;
    else cout << "Error al insertar inscripcion: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void InscripcionActividadDAOImpl::actualizar(InscripcionActividad i) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE inscripcion_actividades SET id_socio=?,id_actividad=?,fecha_inscripcion=? WHERE id_inscripcion=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,  1, i.getIdSocio());
    sqlite3_bind_int(stmt,  2, i.getIdActividad());
    sqlite3_bind_text(stmt, 3, i.getFechaInscripcion().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  4, i.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Inscripcion actualizada correctamente." << endl;
    else cout << "Error al actualizar inscripcion." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void InscripcionActividadDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM inscripcion_actividades WHERE id_inscripcion=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Inscripcion eliminada correctamente." << endl;
    else cout << "Error al eliminar inscripcion." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

InscripcionActividad InscripcionActividadDAOImpl::buscarPorId(int id) {
    InscripcionActividad i; Conexion con("gimnasio.db"); if (!con.conectar()) return i;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM inscripcion_actividades WHERE id_inscripcion=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        i.setId(sqlite3_column_int(stmt, 0));
        i.setIdSocio(sqlite3_column_int(stmt, 1));
        i.setIdActividad(sqlite3_column_int(stmt, 2));
        i.setFechaInscripcion((char*)sqlite3_column_text(stmt, 3));
    } else { cout << "Inscripcion no encontrada." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return i;
}

vector<InscripcionActividad> InscripcionActividadDAOImpl::listar() {
    vector<InscripcionActividad> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM inscripcion_actividades;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        InscripcionActividad i;
        i.setId(sqlite3_column_int(stmt, 0));
        i.setIdSocio(sqlite3_column_int(stmt, 1));
        i.setIdActividad(sqlite3_column_int(stmt, 2));
        i.setFechaInscripcion((char*)sqlite3_column_text(stmt, 3));
        lista.push_back(i);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

vector<InscripcionActividad> InscripcionActividadDAOImpl::listarPorSocio(int idSocio) {
    vector<InscripcionActividad> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM inscripcion_actividades WHERE id_socio=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        InscripcionActividad i;
        i.setId(sqlite3_column_int(stmt, 0));
        i.setIdSocio(sqlite3_column_int(stmt, 1));
        i.setIdActividad(sqlite3_column_int(stmt, 2));
        i.setFechaInscripcion((char*)sqlite3_column_text(stmt, 3));
        lista.push_back(i);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

vector<InscripcionActividad> InscripcionActividadDAOImpl::listarPorActividad(int idActividad) {
    vector<InscripcionActividad> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM inscripcion_actividades WHERE id_actividad=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idActividad);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        InscripcionActividad i;
        i.setId(sqlite3_column_int(stmt, 0));
        i.setIdSocio(sqlite3_column_int(stmt, 1));
        i.setIdActividad(sqlite3_column_int(stmt, 2));
        i.setFechaInscripcion((char*)sqlite3_column_text(stmt, 3));
        lista.push_back(i);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}
