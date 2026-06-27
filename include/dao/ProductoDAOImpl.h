#ifndef PRODUCTODAOIMPL_H
#define PRODUCTODAOIMPL_H
#include "dao/ProductoDAO.h"

class ProductoDAOImpl : public ProductoDAO {
public:
    void crearTabla();
    void insertar(Producto obj) override;
    void actualizar(Producto obj) override;
    void eliminar(int id) override;
    Producto buscarPorId(int id) override;
    vector<Producto> listar() override;

    vector<Producto> listarPorProveedor(int idProveedor);
    vector<Producto> listarBajoStock();        // stock <= stock_minimo
    void actualizarStock(int id, int nuevoStock);
};
#endif
