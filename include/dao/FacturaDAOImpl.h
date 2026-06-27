#ifndef FACTURADAOIMPL_H
#define FACTURADAOIMPL_H
#include "dao/FacturaDAO.h"

class FacturaDAOImpl : public FacturaDAO {
public:
    void crearTabla();
    void insertar(Factura obj) override;
    void actualizar(Factura obj) override;
    void eliminar(int id) override;
    Factura buscarPorId(int id) override;
    vector<Factura> listar() override;

    Factura buscarPorPago(int idPago);
    Factura buscarPorNumero(string numeroFactura);
};
#endif
