#ifndef RUTINADAOIMPL_H
#define RUTINADAOIMPL_H

#include "dao/RutinaDAO.h"

// ==================== CLASE RUTINADAOIMPL ====================
// Implementación concreta del DAO de Rutina.
// Acá van todas las queries SQL.

class RutinaDAOImpl : public RutinaDAO {
public:
    void crearTabla();

    // Métodos heredados de DAO<Rutina>
    void insertar(Rutina rutina) override;
    void actualizar(Rutina rutina) override;
    void eliminar(int id) override;
    Rutina buscarPorId(int id) override;
    vector<Rutina> listar() override;

    // Métodos específicos del dominio
    vector<Rutina> listarPorNivel(string nivel);
    void asignarASocio(int idRutina, int idSocio);
};

#endif // RUTINADAOIMPL_H
