#ifndef SOCIODAOIMPL_H
#define SOCIODAOIMPL_H

#include "dao/SocioDAO.h"

// ==================== CLASE SOCIODAOIMPL ====================
// Implementación concreta del DAO.
// Acá van todas las queries SQL reales contra la BD.

class SocioDAOImpl : public SocioDAO {
public:
    // Crea la tabla si no existe (primera ejecución)
    void crearTabla();

    // Métodos heredados de DAO<Socio>
    void insertar(Socio socio) override;
    void actualizar(Socio socio) override;
    void eliminar(int id) override;
    Socio buscarPorId(int id) override;
    vector<Socio> listar() override;

    // Métodos específicos del dominio gimnasio
    void registrarPago(int id);
    void asignarRutina(int id, string rutina);
    void actualizarPeso(int id, float nuevoPeso);
};

#endif // SOCIODAOIMPL_H
