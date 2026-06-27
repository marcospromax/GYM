#ifndef PROVEEDORDAOIMPL_H
#define PROVEEDORDAOIMPL_H
#include "dao/ProveedorDAO.h"

class ProveedorDAOImpl : public ProveedorDAO {
public:
    void crearTabla();
    void insertar(Proveedor obj) override;
    void actualizar(Proveedor obj) override;
    void eliminar(int id) override;
    Proveedor buscarPorId(int id) override;
    vector<Proveedor> listar() override;
};
#endif
