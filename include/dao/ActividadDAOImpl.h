#ifndef ACTIVIDADDAOIMPL_H
#define ACTIVIDADDAOIMPL_H
#include "dao/ActividadDAO.h"

class ActividadDAOImpl : public ActividadDAO {
public:
    void crearTabla();
    void insertar(Actividad obj) override;
    void actualizar(Actividad obj) override;
    void eliminar(int id) override;
    Actividad buscarPorId(int id) override;
    vector<Actividad> listar() override;
};
#endif
