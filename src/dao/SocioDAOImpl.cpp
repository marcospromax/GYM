#include "../../include/dao/SocioDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

// ==================== CREAR TABLA ====================
void SocioDAOImpl::crearTabla() {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    string sql =
        "CREATE TABLE IF NOT EXISTS socios ("
        "id           INTEGER PRIMARY KEY,"
        "nombre       TEXT    NOT NULL,"
        "edad         INTEGER NOT NULL,"
        "peso         REAL    NOT NULL,"
        "cuota_pagada INTEGER NOT NULL DEFAULT 0,"   // 0 = false, 1 = true
        "rutina       TEXT    NOT NULL DEFAULT 'Sin asignar'"
        ");";

    char* errorMsg;
    int resultado = sqlite3_exec(con.getDB(), sql.c_str(),
                                 nullptr, nullptr, &errorMsg);

    if (resultado != SQLITE_OK) {
        cout << "Error al crear tabla: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Tabla socios lista." << endl;
    }

    con.cerrar();
}

// ==================== INSERTAR ====================
void SocioDAOImpl::insertar(Socio socio) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "INSERT INTO socios (id, nombre, edad, peso, cuota_pagada, rutina) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    // Parámetros (?) evitan inyección SQL
    sqlite3_bind_int(stmt,    1, socio.getId());
    sqlite3_bind_text(stmt,   2, socio.getNombre().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    3, socio.getEdad());
    sqlite3_bind_double(stmt, 4, socio.getPeso());
    sqlite3_bind_int(stmt,    5, socio.getCuotaPagada() ? 1 : 0);
    sqlite3_bind_text(stmt,   6, socio.getRutinaAsignada().c_str(), -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Socio agregado correctamente." << endl;
    } else {
        cout << "Error al insertar: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ACTUALIZAR ====================
void SocioDAOImpl::actualizar(Socio socio) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "UPDATE socios SET nombre=?, edad=?, peso=?, "
        "cuota_pagada=?, rutina=? WHERE id=?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_text(stmt,   1, socio.getNombre().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    2, socio.getEdad());
    sqlite3_bind_double(stmt, 3, socio.getPeso());
    sqlite3_bind_int(stmt,    4, socio.getCuotaPagada() ? 1 : 0);
    sqlite3_bind_text(stmt,   5, socio.getRutinaAsignada().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    6, socio.getId());

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Socio actualizado correctamente." << endl;
    } else {
        cout << "Error al actualizar: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ELIMINAR ====================
void SocioDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "DELETE FROM socios WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Socio eliminado correctamente." << endl;
    } else {
        cout << "Error al eliminar: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== BUSCAR POR ID ====================
Socio SocioDAOImpl::buscarPorId(int id) {
    Socio socio;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return socio;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM socios WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        socio.setId(sqlite3_column_int(stmt, 0));
        socio.setNombre((char*)sqlite3_column_text(stmt, 1));
        socio.setEdad(sqlite3_column_int(stmt, 2));
        socio.setPeso((float)sqlite3_column_double(stmt, 3));
        socio.setCuotaPagada(sqlite3_column_int(stmt, 4) == 1);
        socio.setRutinaAsignada((char*)sqlite3_column_text(stmt, 5));
    } else {
        cout << "Socio no encontrado." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return socio;
}

// ==================== LISTAR TODOS ====================
vector<Socio> SocioDAOImpl::listar() {
    vector<Socio> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM socios;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Socio s;
        s.setId(sqlite3_column_int(stmt, 0));
        s.setNombre((char*)sqlite3_column_text(stmt, 1));
        s.setEdad(sqlite3_column_int(stmt, 2));
        s.setPeso((float)sqlite3_column_double(stmt, 3));
        s.setCuotaPagada(sqlite3_column_int(stmt, 4) == 1);
        s.setRutinaAsignada((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(s);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== MÉTODOS ESPECÍFICOS ====================

void SocioDAOImpl::registrarPago(int id) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "UPDATE socios SET cuota_pagada = 1 WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Cuota registrada correctamente." << endl;
    } else {
        cout << "Error al registrar pago." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

void SocioDAOImpl::asignarRutina(int id, string rutina) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "UPDATE socios SET rutina = ? WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, rutina.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  2, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Rutina asignada correctamente." << endl;
    } else {
        cout << "Error al asignar rutina." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

void SocioDAOImpl::actualizarPeso(int id, float nuevoPeso) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "UPDATE socios SET peso = ? WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_double(stmt, 1, nuevoPeso);
    sqlite3_bind_int(stmt,    2, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Seguimiento actualizado." << endl;
    } else {
        cout << "Error al actualizar peso." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}
