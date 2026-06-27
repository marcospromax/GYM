#ifndef EJERCICIODAOIMPL_H
#define EJERCICIODAOIMPL_H

#include "dao/EjercicioDAO.h"

// ==================== CLASE EJERCICIODAOIMPL ====================
// Implementación concreta del DAO de Ejercicio.
// Acá van todas las queries SQL.

class EjercicioDAOImpl : public EjercicioDAO {
public:
    void crearTabla();

    // Métodos heredados de DAO<Ejercicio>
    void insertar(Ejercicio ejercicio) override;
    void actualizar(Ejercicio ejercicio) override;
    void eliminar(int id) override;
    Ejercicio buscarPorId(int id) override;
    vector<Ejercicio> listar() override;

    // Métodos específicos del dominio
    vector<Ejercicio> listarPorRutina(int idRutina);
    void eliminarPorRutina(int idRutina);
};

#endif // EJERCICIODAOIMPL_H
