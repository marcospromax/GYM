#include "../../include/dao/RutinaDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void RutinaDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sqlRutinas =
        "CREATE TABLE IF NOT EXISTS rutinas ("
        "id_rutina    INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre_rutina TEXT   NOT NULL,"
        "objetivo      TEXT   DEFAULT NULL"
        ");";
    string sqlAsignacion =
        "CREATE TABLE IF NOT EXISTS asignacion_rutinas ("
        "id_asignacion INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_socio      INTEGER DEFAULT NULL,"
        "id_rutina     INTEGER DEFAULT NULL,"
        "FOREIGN KEY (id_socio)  REFERENCES socios(id),"
        "FOREIGN KEY (id_rutina) REFERENCES rutinas(id_rutina)"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sqlRutinas.c_str(),    nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla rutinas: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla rutinas lista." << endl; }
    if (sqlite3_exec(con.getDB(), sqlAsignacion.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla asignacion_rutinas: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla asignacion_rutinas lista." << endl; }
    con.cerrar();
}

void RutinaDAOImpl::insertar(Rutina r) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO rutinas (nombre_rutina, objetivo) VALUES (?, ?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, r.getNombreRutina().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, r.getObjetivo().c_str(),     -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Rutina creada correctamente." << endl;
    else cout << "Error al insertar rutina: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void RutinaDAOImpl::actualizar(Rutina r) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE rutinas SET nombre_rutina=?, objetivo=? WHERE id_rutina=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, r.getNombreRutina().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, r.getObjetivo().c_str(),     -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  3, r.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Rutina actualizada correctamente." << endl;
    else cout << "Error al actualizar rutina." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void RutinaDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM rutinas WHERE id_rutina=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Rutina eliminada correctamente." << endl;
    else cout << "Error al eliminar rutina." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Rutina RutinaDAOImpl::buscarPorId(int id) {
    Rutina r; Conexion con("gimnasio.db"); if (!con.conectar()) return r;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM rutinas WHERE id_rutina=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        r.setId(sqlite3_column_int(stmt, 0));
        r.setNombreRutina((char*)sqlite3_column_text(stmt, 1));
        r.setObjetivo((char*)sqlite3_column_text(stmt, 2));
    } else { cout << "Rutina no encontrada." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return r;
}

vector<Rutina> RutinaDAOImpl::listar() {
    vector<Rutina> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM rutinas;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Rutina r;
        r.setId(sqlite3_column_int(stmt, 0));
        r.setNombreRutina((char*)sqlite3_column_text(stmt, 1));
        r.setObjetivo((char*)sqlite3_column_text(stmt, 2));
        lista.push_back(r);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

void RutinaDAOImpl::asignarASocio(int idRutina, int idSocio) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO asignacion_rutinas (id_socio, id_rutina) VALUES (?, ?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);
    sqlite3_bind_int(stmt, 2, idRutina);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Rutina asignada al socio correctamente." << endl;
    else cout << "Error al asignar rutina: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}
