#ifndef PAGODAOIMPL_H
#define PAGODAOIMPL_H

#include "dao/PagoDAO.h"

// ==================== CLASE PAGODAOIMPL ====================
// Implementación concreta del DAO de Pago.
// Acá van todas las queries SQL.

class PagoDAOImpl : public PagoDAO {
public:
    void crearTabla();

    // Métodos heredados de DAO<Pago>
    void insertar(Pago pago) override;
    void actualizar(Pago pago) override;
    void eliminar(int id) override;
    Pago buscarPorId(int id) override;
    vector<Pago> listar() override;

    // Métodos específicos del dominio
    vector<Pago> listarPorSocio(int idSocio);
    vector<Pago> listarPorEstado(string estado);
};

#endif // PAGODAOIMPL_H
