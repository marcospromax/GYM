#include "../../include/dao/ProductoDAOImpl.h"
#include "../../include/database/Conexion.h"
#include <iostream>
using namespace std;

void ProductoDAOImpl::crearTabla() {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    string sql =
        "CREATE TABLE IF NOT EXISTS productos ("
        "id_producto   INTEGER PRIMARY KEY AUTOINCREMENT,"
        "id_proveedor  INTEGER DEFAULT NULL,"
        "nombre        TEXT    DEFAULT NULL,"
        "stock         INTEGER DEFAULT NULL,"
        "precio        REAL    DEFAULT NULL,"
        "categoria     TEXT    DEFAULT NULL,"
        "stock_minimo  INTEGER DEFAULT NULL,"
        "FOREIGN KEY (id_proveedor) REFERENCES proveedores(id_proveedor)"
        ");";
    char* err;
    if (sqlite3_exec(con.getDB(), sql.c_str(), nullptr, nullptr, &err) != SQLITE_OK) {
        cout << "Error tabla productos: " << err << endl; sqlite3_free(err);
    } else { cout << "Tabla productos lista." << endl; }
    con.cerrar();
}

void ProductoDAOImpl::insertar(Producto p) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "INSERT INTO productos (id_proveedor,nombre,stock,precio,categoria,stock_minimo) VALUES (?,?,?,?,?,?);";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, p.getIdProveedor());
    sqlite3_bind_text(stmt,   2, p.getNombre().c_str(),    -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    3, p.getStock());
    sqlite3_bind_double(stmt, 4, p.getPrecio());
    sqlite3_bind_text(stmt,   5, p.getCategoria().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    6, p.getStockMinimo());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Producto agregado correctamente." << endl;
    else cout << "Error al insertar producto: " << sqlite3_errmsg(con.getDB()) << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void ProductoDAOImpl::actualizar(Producto p) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE productos SET id_proveedor=?,nombre=?,stock=?,precio=?,categoria=?,stock_minimo=? WHERE id_producto=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt,    1, p.getIdProveedor());
    sqlite3_bind_text(stmt,   2, p.getNombre().c_str(),    -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    3, p.getStock());
    sqlite3_bind_double(stmt, 4, p.getPrecio());
    sqlite3_bind_text(stmt,   5, p.getCategoria().c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int(stmt,    6, p.getStockMinimo());
    sqlite3_bind_int(stmt,    7, p.getId());
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Producto actualizado correctamente." << endl;
    else cout << "Error al actualizar producto." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

void ProductoDAOImpl::eliminar(int id) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "DELETE FROM productos WHERE id_producto=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Producto eliminado correctamente." << endl;
    else cout << "Error al eliminar producto." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}

Producto ProductoDAOImpl::buscarPorId(int id) {
    Producto p; Conexion con("gimnasio.db"); if (!con.conectar()) return p;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM productos WHERE id_producto=?;", -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, id);
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdProveedor(sqlite3_column_int(stmt, 1));
        p.setNombre((char*)sqlite3_column_text(stmt, 2));
        p.setStock(sqlite3_column_int(stmt, 3));
        p.setPrecio((float)sqlite3_column_double(stmt, 4));
        p.setCategoria((char*)sqlite3_column_text(stmt, 5));
        p.setStockMinimo(sqlite3_column_int(stmt, 6));
    } else { cout << "Producto no encontrado." << endl; }
    sqlite3_finalize(stmt); con.cerrar(); return p;
}

vector<Producto> ProductoDAOImpl::listar() {
    vector<Producto> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(con.getDB(), "SELECT * FROM productos;", -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Producto p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdProveedor(sqlite3_column_int(stmt, 1));
        p.setNombre((char*)sqlite3_column_text(stmt, 2));
        p.setStock(sqlite3_column_int(stmt, 3));
        p.setPrecio((float)sqlite3_column_double(stmt, 4));
        p.setCategoria((char*)sqlite3_column_text(stmt, 5));
        p.setStockMinimo(sqlite3_column_int(stmt, 6));
        lista.push_back(p);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

vector<Producto> ProductoDAOImpl::listarPorProveedor(int idProveedor) {
    vector<Producto> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM productos WHERE id_proveedor=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, idProveedor);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Producto p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdProveedor(sqlite3_column_int(stmt, 1));
        p.setNombre((char*)sqlite3_column_text(stmt, 2));
        p.setStock(sqlite3_column_int(stmt, 3));
        p.setPrecio((float)sqlite3_column_double(stmt, 4));
        p.setCategoria((char*)sqlite3_column_text(stmt, 5));
        p.setStockMinimo(sqlite3_column_int(stmt, 6));
        lista.push_back(p);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

// Devuelve productos donde el stock actual <= stock_minimo
vector<Producto> ProductoDAOImpl::listarBajoStock() {
    vector<Producto> lista; Conexion con("gimnasio.db"); if (!con.conectar()) return lista;
    sqlite3_stmt* stmt;
    string sql = "SELECT * FROM productos WHERE stock <= stock_minimo;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Producto p;
        p.setId(sqlite3_column_int(stmt, 0));
        p.setIdProveedor(sqlite3_column_int(stmt, 1));
        p.setNombre((char*)sqlite3_column_text(stmt, 2));
        p.setStock(sqlite3_column_int(stmt, 3));
        p.setPrecio((float)sqlite3_column_double(stmt, 4));
        p.setCategoria((char*)sqlite3_column_text(stmt, 5));
        p.setStockMinimo(sqlite3_column_int(stmt, 6));
        lista.push_back(p);
    }
    sqlite3_finalize(stmt); con.cerrar(); return lista;
}

void ProductoDAOImpl::actualizarStock(int id, int nuevoStock) {
    Conexion con("gimnasio.db"); if (!con.conectar()) return;
    sqlite3_stmt* stmt;
    string sql = "UPDATE productos SET stock=? WHERE id_producto=?;";
    sqlite3_prepare_v2(con.getDB(), sql.c_str(), -1, &stmt, NULL);
    sqlite3_bind_int(stmt, 1, nuevoStock);
    sqlite3_bind_int(stmt, 2, id);
    if (sqlite3_step(stmt) == SQLITE_DONE) cout << "Stock actualizado correctamente." << endl;
    else cout << "Error al actualizar stock." << endl;
    sqlite3_finalize(stmt); con.cerrar();
}
