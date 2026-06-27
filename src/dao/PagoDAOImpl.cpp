#include "../../include/dao/PagoDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

// ==================== CREAR TABLA ====================
void PagoDAOImpl::crearTabla() {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    string sql =
        "CREATE TABLE IF NOT EXISTS pagos ("
        "id           INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_socio     INTEGER NOT NULL,"
        "monto        REAL    NOT NULL,"
        "fecha        TEXT    NOT NULL,"
        "metodo_pago  TEXT    NOT NULL DEFAULT 'efectivo',"
        "estado       TEXT    NOT NULL DEFAULT 'pendiente',"
        "FOREIGN KEY (id_socio) REFERENCES socios(id)"
        ");";

    char* errorMsg;
    int resultado = sqlite3_exec(con.getDB(), sql.c_str(),
                                 nullptr, nullptr, &errorMsg);

    if (resultado != SQLITE_OK) {
        cout << "Error al crear tabla pagos: " << errorMsg << endl;
        sqlite3_free(errorMsg);
    } else {
        cout << "Tabla pagos lista." << endl;
    }

    con.cerrar();
}

// ==================== INSERTAR ====================
void PagoDAOImpl::insertar(Pago pago) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "INSERT INTO pagos (id_socio, monto, fecha, metodo_pago, estado) "
        "VALUES (?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_int(stmt,    1, pago.getIdSocio());
    sqlite3_bind_double(stmt, 2, pago.getMonto());
    sqlite3_bind_text(stmt,   3, pago.getFecha().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt,   4, pago.getMetodoPago().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt,   5, pago.getEstado().c_str(),     -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Pago registrado correctamente." << endl;
    } else {
        cout << "Error al insertar pago: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ACTUALIZAR ====================
void PagoDAOImpl::actualizar(Pago pago) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql =
        "UPDATE pagos SET id_socio=?, monto=?, fecha=?, "
        "metodo_pago=?, estado=? WHERE id=?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    sqlite3_bind_int(stmt,    1, pago.getIdSocio());
    sqlite3_bind_double(stmt, 2, pago.getMonto());
    sqlite3_bind_text(stmt,   3, pago.getFecha().c_str(),      -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt,   4, pago.getMetodoPago().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt,   5, pago.getEstado().c_str(),     -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    6, pago.getId());

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Pago actualizado correctamente." << endl;
    } else {
        cout << "Error al actualizar pago: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== ELIMINAR ====================
void PagoDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db");
    if (!con.conectar()) return;

    sqlite3_stmt* stmt;
    string sql = "DELETE FROM pagos WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_DONE) {
        cout << "Pago eliminado correctamente." << endl;
    } else {
        cout << "Error al eliminar pago: " << sqlite3_errmsg(con.getDB()) << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
}

// ==================== BUSCAR POR ID ====================
Pago PagoDAOImpl::buscarPorId(int id) {
    Pago pago;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return pago;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM pagos WHERE id = ?;";

    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        pago.setId(sqlite3_column_int(stmt, 0));
        pago.setIdSocio(sqlite3_column_int(stmt, 1));
        pago.setMonto((float)sqlite3_column_double(stmt, 2));
        pago.setFecha((char*)sqlite3_column_text(stmt, 3));
        pago.setMetodoPago((char*)sqlite3_column_text(stmt, 4));
        pago.setEstado((char*)sqlite3_column_text(stmt, 5));
    } else {
        cout << "Pago no encontrado." << endl;
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return pago;
}

// ==================== LISTAR TODOS ====================
vector<Pago> PagoDAOImpl::listar() {
    vector<Pago> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM pagos;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Pago p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdSocio(sqlite3_column_int(stmt, 1));
        p.setMonto((float)sqlite3_column_double(stmt, 2));
        p.setFecha((char*)sqlite3_column_text(stmt, 3));
        p.setMetodoPago((char*)sqlite3_column_text(stmt, 4));
        p.setEstado((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(p);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== LISTAR POR SOCIO ====================
vector<Pago> PagoDAOImpl::listarPorSocio(int idSocio) {
    vector<Pago> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM pagos WHERE id_socio = ? ORDER BY fecha DESC;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Pago p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdSocio(sqlite3_column_int(stmt, 1));
        p.setMonto((float)sqlite3_column_double(stmt, 2));
        p.setFecha((char*)sqlite3_column_text(stmt, 3));
        p.setMetodoPago((char*)sqlite3_column_text(stmt, 4));
        p.setEstado((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(p);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}

// ==================== LISTAR POR ESTADO ====================
vector<Pago> PagoDAOImpl::listarPorEstado(string estado) {
    vector<Pago> lista;
    Conexion con("gimnasio.db");
    if (!con.conectar()) return lista;

    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM pagos WHERE estado = ?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, estado.c_str(), -1, SQLITE_STATIC);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Pago p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdSocio(sqlite3_column_int(stmt, 1));
        p.setMonto((float)sqlite3_column_double(stmt, 2));
        p.setFecha((char*)sqlite3_column_text(stmt, 3));
        p.setMetodoPago((char*)sqlite3_column_text(stmt, 4));
        p.setEstado((char*)sqlite3_column_text(stmt, 5));
        lista.push_back(p);
    }

    sqlite3_finalize(stmt);
    con.cerrar();
    return lista;
}
