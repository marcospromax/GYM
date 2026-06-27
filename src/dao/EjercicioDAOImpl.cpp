#include "../../include/dao/EjercicioDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

// ==================== CREAR TABLA ====================
void EjercicioDAOImpl::crearTabla() {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    string sql =
        "CREATE TABLE IF NOT EXISTS ejercicios ("
        "id           INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_rutina    INTEGER NOT NULL,"
        "nombre       TEXT    NOT NULL,"
        "series       INTEGER NOT NULL DEFAULT 3,"
        "repeticiones INTEGER NOT NULL DEFAULT 10,"
        "descripcion  TEXT    NOT NULL DEFAULT '',"
        "FOREIGN KEY (id_rutina) REFERENCES rutinas(id)"
        ");";

    char* errorMsg;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &errorMsg) != SQLITE_OK) {
        cout << "Error al crear tabla ejercicios: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Tabla ejercicios lista." << endl;
    }

    con.cerrar();
}

// ==================== INSERTAR ====================
void EjercicioDAOImpl::insertar(Ejercicio ejercicio) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "INSERT INTO ejercicios (id_rutina, nombre, series, repeticiones, descripcion) "
        "VALUES (?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_int(stmt,  1, ejercicio.getIdRutina());
    sqlite3_bind_text(stmt, 2, ejercicio.getNombre().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  3, ejercicio.getSeries());
    sqlite3_bind_int(stmt,  4, ejercicio.getRepeticiones());
    sqlite3_bind_text(stmt, 5, ejercicio.getDescripcion().c_str(), -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Ejercicio agregado correctamente." << endl;
    } else {
        cout << "Error al insertar ejercicio: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ACTUALIZAR ====================
void EjercicioDAOImpl::actualizar(Ejercicio ejercicio) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "UPDATE ejercicios SET id_rutina=?, nombre=?, series=?, "
        "repeticiones=?, descripcion=? WHERE id=?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_int(stmt,  1, ejercicio.getIdRutina());
    sqlite3_bind_text(stmt, 2, ejercicio.getNombre().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  3, ejercicio.getSeries());
    sqlite3_bind_int(stmt,  4, ejercicio.getRepeticiones());
    sqlite3_bind_text(stmt, 5, ejercicio.getDescripcion().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  6, ejercicio.getId());

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Ejercicio actualizado correctamente." << endl;
    } else {
        cout << "Error al actualizar ejercicio: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ELIMINAR ====================
void EjercicioDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "DELETE FROM ejercicios WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Ejercicio eliminado correctamente." << endl;
    } else {
        cout << "Error al eliminar ejercicio: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== BUSCAR POR ID ====================
Ejercicio EjercicioDAOImpl::buscarPorId(int id) {
    Ejercicio ejercicio;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return ejercicio;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM ejercicios WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        ejercicio.setId(sqlite3_column_int(stmt, 0));
        ejercicio.setIdRutina(sqlite3_column_int(stmt, 1));
        ejercicio.setNombre((char*)sqlite3_column_text(stmt, 2));
        ejercicio.setSeries(sqlite3_column_int(stmt, 3));
        ejercicio.setRepeticiones(sqlite3_column_int(stmt, 4));
        ejercicio.setDescripcion((char*)sqlite3_column_text(stmt, 5));
    } else {
        cout << "Ejercicio no encontrado." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return ejercicio;
}

// ==================== LISTAR TODOS ====================
vector<Ejercicio> EjercicioDAOImpl::listar() {
    vector<Ejercicio> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM ejercicios;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Ejercicio e;
        e.setId(sqlite3_column_int(stmt, 0));
        e.setIdRutina(sqlite3_column_int(stmt, 1));
        e.setNombre((char*)sqlite3_column_text(stmt, 2));
        e.setSeries(sqlite3_column_int(stmt, 3));
        e.setRepeticiones(sqlite3_column_int(stmt, 4));
        e.setDescripcion((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(e);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== LISTAR POR RUTINA ====================
vector<Ejercicio> EjercicioDAOImpl::listarPorRutina(int idRutina) {
    vector<Ejercicio> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM ejercicios WHERE id_rutina = ?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idRutina);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Ejercicio e;
        e.setId(sqlite3_column_int(stmt, 0));
        e.setIdRutina(sqlite3_column_int(stmt, 1));
        e.setNombre((char*)sqlite3_column_text(stmt, 2));
        e.setSeries(sqlite3_column_int(stmt, 3));
        e.setRepeticiones(sqlite3_column_int(stmt, 4));
        e.setDescripcion((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(e);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== ELIMINAR POR RUTINA ====================
// Útil para borrar todos los ejercicios antes de eliminar una rutina
void EjercicioDAOImpl::eliminarPorRutina(int idRutina) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "DELETE FROM ejercicios WHERE id_rutina = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idRutina);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Ejercicios de la rutina eliminados." << endl;
    } else {
        cout << "Error al eliminar ejercicios: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}
