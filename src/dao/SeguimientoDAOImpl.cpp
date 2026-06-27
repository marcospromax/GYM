#include "../../include/dao/SeguimientoDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

// ==================== CREAR TABLA ====================
void SeguimientoDAOImpl::crearTabla() {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    string sql =
        "CREATE TABLE IF NOT EXISTS seguimientos ("
        "id                INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_socio          INTEGER NOT NULL,"
        "peso              REAL    NOT NULL,"
        "altura            REAL    NOT NULL,"
        "porcentaje_grasa  REAL    NOT NULL DEFAULT 0.0,"
        "fecha             TEXT    NOT NULL,"
        "FOREIGN KEY (id_socio) REFERENCES socios(id)"
        ");";

    char* errorMsg;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &errorMsg) != SQLITE_OK) {
        cout << "Error al crear tabla seguimientos: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Tabla seguimientos lista." << endl;
    }

    con.cerrar();
}

// ==================== INSERTAR ====================
void SeguimientoDAOImpl::insertar(Seguimiento seguimiento) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "INSERT INTO seguimientos (id_socio, peso, altura, porcentaje_grasa, fecha) "
        "VALUES (?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_int(stmt,    1, seguimiento.getIdSocio());
    sqlite3_bind_double(stmt, 2, seguimiento.getPeso());
    sqlite3_bind_double(stmt, 3, seguimiento.getAltura());
    sqlite3_bind_double(stmt, 4, seguimiento.getPorcentajeGrasa());
    sqlite3_bind_text(stmt,   5, seguimiento.getFecha().c_str(), -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Seguimiento registrado correctamente." << endl;
    } else {
        cout << "Error al insertar seguimiento: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ACTUALIZAR ====================
void SeguimientoDAOImpl::actualizar(Seguimiento seguimiento) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "UPDATE seguimientos SET id_socio=?, peso=?, altura=?, "
        "porcentaje_grasa=?, fecha=? WHERE id=?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_int(stmt,    1, seguimiento.getIdSocio());
    sqlite3_bind_double(stmt, 2, seguimiento.getPeso());
    sqlite3_bind_double(stmt, 3, seguimiento.getAltura());
    sqlite3_bind_double(stmt, 4, seguimiento.getPorcentajeGrasa());
    sqlite3_bind_text(stmt,   5, seguimiento.getFecha().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    6, seguimiento.getId());

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Seguimiento actualizado correctamente." << endl;
    } else {
        cout << "Error al actualizar seguimiento: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ELIMINAR ====================
void SeguimientoDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "DELETE FROM seguimientos WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Seguimiento eliminado correctamente." << endl;
    } else {
        cout << "Error al eliminar seguimiento: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== BUSCAR POR ID ====================
Seguimiento SeguimientoDAOImpl::buscarPorId(int id) {
    Seguimiento seguimiento;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return seguimiento;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM seguimientos WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        seguimiento.setId(sqlite3_column_int(stmt, 0));
        seguimiento.setIdSocio(sqlite3_column_int(stmt, 1));
        seguimiento.setPeso((float)sqlite3_column_double(stmt, 2));
        seguimiento.setAltura((float)sqlite3_column_double(stmt, 3));
        seguimiento.setPorcentajeGrasa((float)sqlite3_column_double(stmt, 4));
        seguimiento.setFecha((char*)sqlite3_column_text(stmt, 5));
    } else {
        cout << "Seguimiento no encontrado." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return seguimiento;
}

// ==================== LISTAR TODOS ====================
vector<Seguimiento> SeguimientoDAOImpl::listar() {
    vector<Seguimiento> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM seguimientos ORDER BY fecha DESC;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Seguimiento s;
        s.setId(sqlite3_column_int(stmt, 0));
        s.setIdSocio(sqlite3_column_int(stmt, 1));
        s.setPeso((float)sqlite3_column_double(stmt, 2));
        s.setAltura((float)sqlite3_column_double(stmt, 3));
        s.setPorcentajeGrasa((float)sqlite3_column_double(stmt, 4));
        s.setFecha((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(s);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== LISTAR POR SOCIO ====================
vector<Seguimiento> SeguimientoDAOImpl::listarPorSocio(int idSocio) {
    vector<Seguimiento> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql =
        "SELECT * FROM seguimientos WHERE id_socio = ? ORDER BY fecha DESC;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Seguimiento s;
        s.setId(sqlite3_column_int(stmt, 0));
        s.setIdSocio(sqlite3_column_int(stmt, 1));
        s.setPeso((float)sqlite3_column_double(stmt, 2));
        s.setAltura((float)sqlite3_column_double(stmt, 3));
        s.setPorcentajeGrasa((float)sqlite3_column_double(stmt, 4));
        s.setFecha((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(s);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== ÚLTIMO REGISTRO ====================
// Devuelve la medición más reciente de un socio
Seguimiento SeguimientoDAOImpl::ultimoRegistro(int idSocio) {
    Seguimiento seguimiento;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return seguimiento;

    sqlite3_stmt* stmt;
    string sql =
        "SELECT * FROM seguimientos WHERE id_socio = ? "
        "ORDER BY fecha DESC LIMIT 1;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        seguimiento.setId(sqlite3_column_int(stmt, 0));
        seguimiento.setIdSocio(sqlite3_column_int(stmt, 1));
        seguimiento.setPeso((float)sqlite3_column_double(stmt, 2));
        seguimiento.setAltura((float)sqlite3_column_double(stmt, 3));
        seguimiento.setPorcentajeGrasa((float)sqlite3_column_double(stmt, 4));
        seguimiento.setFecha((char*)sqlite3_column_text(stmt, 5));
    } else {
        cout << "No hay registros de seguimiento para este socio." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return seguimiento;
}
