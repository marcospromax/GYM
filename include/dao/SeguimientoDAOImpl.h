#ifndef SEGUIMIENTODAOIMPL_H
#define SEGUIMIENTODAOIMPL_H

#include "dao/SeguimientoDAO.h"

// ==================== CLASE SEGUIMIENTODAOIMPL ====================
// Implementación concreta del DAO de Seguimiento.
// Acá van todas las queries SQL.

class SeguimientoDAOImpl : public SeguimientoDAO {
public:
    void crearTabla();

    // Métodos heredados de DAO<Seguimiento>
    void insertar(Seguimiento seguimiento) override;
    void actualizar(Seguimiento seguimiento) override;
    void eliminar(int id) override;
    Seguimiento buscarPorId(int id) override;
    vector<Seguimiento> listar() override;

    // Métodos específicos del dominio
    vector<Seguimiento> listarPorSocio(int idSocio);
    Seguimiento ultimoRegistro(int idSocio);
};

#endif // SEGUIMIENTODAOIMPL_H
