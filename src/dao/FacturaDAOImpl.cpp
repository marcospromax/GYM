#include "../../include/dao/FacturaDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void FacturaDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS facturas ("
        "id_factura     INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_pago        INTEGER DEFAULT NULL,"
        "fecha          TEXT    DEFAULT NULL,"
        "subtotal       REAL    DEFAULT NULL,"
        "iva            REAL    DEFAULT NULL,"
        "total          REAL    DEFAULT NULL,"
        "numero_factura TEXT    DEFAULT NULL,"
        "FOREIGN KEY (id_pago) REFERENCES pagos(id_pago)"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla facturas: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla facturas lista." << endl; }
    con.cerrar();
}

void FacturaDAOImpl::insertar(Factura f) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO facturas (id_pago,fecha,subtotal,iva,total,numero_factura) VALUES (?,?,?,?,?,?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, f.getIdPago());
    sqlite3_bind_text(stmt,   2, f.getFecha().c_str(),         -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, f.getSubtotal());
    sqlite3_bind_double(stmt, 4, f.getIva());
    sqlite3_bind_double(stmt, 5, f.getTotal());
    sqlite3_bind_text(stmt,   6, f.getNumeroFactura().c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Factura generada correctamente." << endl;
    else cout << "Error al insertar factura: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void FacturaDAOImpl::actualizar(Factura f) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE facturas SET id_pago=?,fecha=?,subtotal=?,iva=?,total=?,numero_factura=? WHERE id_factura=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, f.getIdPago());
    sqlite3_bind_text(stmt,   2, f.getFecha().c_str(),         -1, SQLITE_STATIC);
    sqlite3_bind_double(stmt, 3, f.getSubtotal());
    sqlite3_bind_double(stmt, 4, f.getIva());
    sqlite3_bind_double(stmt, 5, f.getTotal());
    sqlite3_bind_text(stmt,   6, f.getNumeroFactura().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    7, f.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Factura actualizada correctamente." << endl;
    else cout << "Error al actualizar factura." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void FacturaDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM facturas WHERE id_factura=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Factura eliminada correctamente." << endl;
    else cout << "Error al eliminar factura." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Factura FacturaDAOImpl::buscarPorId(int id) {
    Factura f; Conexion con("gimnasio.db"); if (!con.conectar()) return f;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM facturas WHERE id_factura=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        f.setId(sqlite3_column_int(stmt, 0));
        f.setIdPago(sqlite3_column_int(stmt, 1));
        f.setFecha((char*)sqlite3_column_text(stmt, 2));
        f.setSubtotal((float)sqlite3_column_double(stmt, 3));
        f.setIva((float)sqlite3_column_double(stmt, 4));
        f.setTotal((float)sqlite3_column_double(stmt, 5));
        f.setNumeroFactura((char*)sqlite3_column_text(stmt, 6));
    } else { cout << "Factura no encontrada." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return f;
}

vector<Factura> FacturaDAOImpl::listar() {
    vector<Factura> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM facturas;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Factura f;
        f.setId(sqlite3_column_int(stmt, 0));
        f.setIdPago(sqlite3_column_int(stmt, 1));
        f.setFecha((char*)sqlite3_column_text(stmt, 2));
        f.setSubtotal((float)sqlite3_column_double(stmt, 3));
        f.setIva((float)sqlite3_column_double(stmt, 4));
        f.setTotal((float)sqlite3_column_double(stmt, 5));
        f.setNumeroFactura((char*)sqlite3_column_text(stmt, 6));
        lista.push_back(f);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

Factura FacturaDAOImpl::buscarPorPago(int idPago) {
    Factura f; Conexion con("gimnasio.db"); if (!con.conectar()) return f;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM facturas WHERE id_pago=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idPago);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        f.setId(sqlite3_column_int(stmt, 0));
        f.setIdPago(sqlite3_column_int(stmt, 1));
        f.setFecha((char*)sqlite3_column_text(stmt, 2));
        f.setSubtotal((float)sqlite3_column_double(stmt, 3));
        f.setIva((float)sqlite3_column_double(stmt, 4));
        f.setTotal((float)sqlite3_column_double(stmt, 5));
        f.setNumeroFactura((char*)sqlite3_column_text(stmt, 6));
    } else { cout << "Factura no encontrada para ese pago." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return f;
}

Factura FacturaDAOImpl::buscarPorNumero(string numeroFactura) {
    Factura f; Conexion con("gimnasio.db"); if (!con.conectar()) return f;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM facturas WHERE numero_factura=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_text(stmt, 1, numeroFactura.c_str(), -1, SQLITE_STATIC);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        f.setId(sqlite3_column_int(stmt, 0));
        f.setIdPago(sqlite3_column_int(stmt, 1));
        f.setFecha((char*)sqlite3_column_text(stmt, 2));
        f.setSubtotal((float)sqlite3_column_double(stmt, 3));
        f.setIva((float)sqlite3_column_double(stmt, 4));
        f.setTotal((float)sqlite3_column_double(stmt, 5));
        f.setNumeroFactura((char*)sqlite3_column_text(stmt, 6));
    } else { cout << "Factura no encontrada." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return f;
}
