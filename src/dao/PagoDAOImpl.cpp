#include "../../include/dao/PagoDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void PagoDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS pagos ("
        "id_pago     INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_socio    INTEGER DEFAULT NULL,"
        "fecha_pago  TEXT    DEFAULT NULL,"
        "monto       REAL    DEFAULT NULL,"
        "metodo_pago TEXT    DEFAULT NULL,"
        "FOREIGN KEY (id_socio) REFERENCES socios(id)"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla pagos: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla pagos lista." << endl; }
    con.cerrar();
}

void PagoDAOImpl::insertar(Pago p) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO pagos (id_socio,fecha_pago,monto,metodo_pago) VALUES (?,?,?,?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, p.getIdSocio());
    sqlite3_bind_text(stmt,   2, p.getFechaPago().c_str(),  -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, p.getMonto());
    sqlite3_bind_text(stmt,   4, p.getMetodoPago().c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Pago registrado correctamente." << endl;
    else cout << "Error al insertar pago: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void PagoDAOImpl::actualizar(Pago p) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE pagos SET id_socio=?,fecha_pago=?,monto=?,metodo_pago=? WHERE id_pago=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, p.getIdSocio());
    sqlite3_bind_text(stmt,   2, p.getFechaPago().c_str(),  -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, p.getMonto());
    sqlite3_bind_text(stmt,   4, p.getMetodoPago().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    5, p.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Pago actualizado correctamente." << endl;
    else cout << "Error al actualizar pago: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void PagoDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM pagos WHERE id_pago=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Pago eliminado correctamente." << endl;
    else cout << "Error al eliminar pago." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Pago PagoDAOImpl::buscarPorId(int id) {
    Pago p; Conexion con("gimnasio.db"); if (!con.conectar()) return p;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM pagos WHERE id_pago=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdSocio(sqlite3_column_int(stmt, 1));
        p.setFechaPago((char*)sqlite3_column_text(stmt, 2));
        p.setMonto((float)sqlite3_column_double(stmt, 3));
        p.setMetodoPago((char*)sqlite3_column_text(stmt, 4));
    } else { cout << "Pago no encontrado." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return p;
}

vector<Pago> PagoDAOImpl::listar() {
    vector<Pago> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM pagos;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Pago p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdSocio(sqlite3_column_int(stmt, 1));
        p.setFechaPago((char*)sqlite3_column_text(stmt, 2));
        p.setMonto((float)sqlite3_column_double(stmt, 3));
        p.setMetodoPago((char*)sqlite3_column_text(stmt, 4));
        lista.push_back(p);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

vector<Pago> PagoDAOImpl::listarPorSocio(int idSocio) {
    vector<Pago> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM pagos WHERE id_socio=? ORDER BY fecha_pago DESC;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idSocio);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Pago p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdSocio(sqlite3_column_int(stmt, 1));
        p.setFechaPago((char*)sqlite3_column_text(stmt, 2));
        p.setMonto((float)sqlite3_column_double(stmt, 3));
        p.setMetodoPago((char*)sqlite3_column_text(stmt, 4));
        lista.push_back(p);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}
