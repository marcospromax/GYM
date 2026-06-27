#include "../../include/dao/RutinaDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

// ==================== CREAR TABLA ====================
void RutinaDAOImpl::crearTabla() {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    // Tabla de rutinas (plantilla)
    string sqlRutinas =
        "CREATE TABLE IF NOT EXISTS rutinas ("
        "id          INTEGER PRIMARY KEY AUTOINCREMENT,"
        "nombre      TEXT    NOT NULL,"
        "descripcion TEXT    NOT NULL DEFAULT '',"
        "nivel       TEXT    NOT NULL DEFAULT 'principiante'"
        ");";

    // Tabla de relación socio <-> rutina (un socio puede tener una rutina asignada)
    string sqlSocioRutina =
        "CREATE TABLE IF NOT EXISTS socio_rutina ("
        "id_socio  INTEGER NOT NULL,"
        "id_rutina INTEGER NOT NULL,"
        "PRIMARY KEY (id_socio, id_rutina),"
        "FOREIGN KEY (id_socio)  REFERENCES socios(id),"
        "FOREIGN KEY (id_rutina) REFERENCES rutinas(id)"
        ");";

    char* errorMsg;

    if (sqlite3_exec(con.getDB(), sqlRutinas.c_str(), nullptr, nullptr, &errorMsg) != SQLITE_OK) {
        cout << "Error al crear tabla rutinas: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Tabla rutinas lista." << endl;
    }

    if (sqlite3_exec(con.getDB(), sqlSocioRutina.c_str(), nullptr, nullptr, &errorMsg) != SQLITE_OK) {
        cout << "Error al crear tabla socio_rutina: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Tabla socio_rutina lista." << endl;
    }

    con.cerrar();
}

// ==================== INSERTAR ====================
void RutinaDAOImpl::insertar(Rutina rutina) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "INSERT INTO rutinas (nombre, descripcion, nivel) VALUES (?, ?, ?);";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_text(stmt, 1, rutina.getNombre().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, rutina.getDescripcion().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, rutina.getNivel().c_str(),       -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Rutina creada correctamente." << endl;
    } else {
        cout << "Error al insertar rutina: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ACTUALIZAR ====================
void RutinaDAOImpl::actualizar(Rutina rutina) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "UPDATE rutinas SET nombre=?, descripcion=?, nivel=? WHERE id=?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_text(stmt, 1, rutina.getNombre().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, rutina.getDescripcion().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, rutina.getNivel().c_str(),       -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,  4, rutina.getId());

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Rutina actualizada correctamente." << endl;
    } else {
        cout << "Error al actualizar rutina: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ELIMINAR ====================
void RutinaDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "DELETE FROM rutinas WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Rutina eliminada correctamente." << endl;
    } else {
        cout << "Error al eliminar rutina: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== BUSCAR POR ID ====================
Rutina RutinaDAOImpl::buscarPorId(int id) {
    Rutina rutina;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return rutina;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM rutinas WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        rutina.setId(sqlite3_column_int(stmt, 0));
        rutina.setNombre((char*)sqlite3_column_text(stmt, 1));
        rutina.setDescripcion((char*)sqlite3_column_text(stmt, 2));
        rutina.setNivel((char*)sqlite3_column_text(stmt, 3));
    } else {
        cout << "Rutina no encontrada." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return rutina;
}

// ==================== LISTAR TODOS ====================
vector<Rutina> RutinaDAOImpl::listar() {
    vector<Rutina> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM rutinas;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Rutina r;
        r.setId(sqlite3_column_int(stmt, 0));
        r.setNombre((char*)sqlite3_column_text(stmt, 1));
        r.setDescripcion((char*)sqlite3_column_text(stmt, 2));
        r.setNivel((char*)sqlite3_column_text(stmt, 3));
        lista.push_back(r);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== LISTAR POR NIVEL ====================
vector<Rutina> RutinaDAOImpl::listarPorNivel(string nivel) {
    vector<Rutina> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM rutinas WHERE nivel = ?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, nivel.c_str(), -1, SQLITE_STATIC);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Rutina r;
        r.setId(sqlite3_column_int(stmt, 0));
        r.setNombre((char*)sqlite3_column_text(stmt, 1));
        r.setDescripcion((char*)sqlite3_column_text(stmt, 2));
        r.setNivel((char*)sqlite3_column_text(stmt, 3));
        lista.push_back(r);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== ASIGNAR A SOCIO ====================
void RutinaDAOImpl::asignarASocio(int idRutina, int idSocio) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    // INSERT OR REPLACE evita duplicados si ya tiene esa rutina asignada
    string sql =
        "INSERT OR REPLACE INTO socio_rutina (id_socio, id_rutina) VALUES (?, ?);";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);
    sqlite3_bind_int(stmt, 2, idRutina);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Rutina asignada al socio correctamente." << endl;
    } else {
        cout << "Error al asignar rutina: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}
