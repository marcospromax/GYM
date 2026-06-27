#ifndef INSCRIPCIONACTIVIDADDAOIMPL_H
#define INSCRIPCIONACTIVIDADDAOIMPL_H
#include "dao/InscripcionActividadDAO.h"

class InscripcionActividadDAOImpl : public InscripcionActividadDAO {
public:
    void crearTabla();
    void insertar(InscripcionActividad obj) override;
    void actualizar(InscripcionActividad obj) override;
    void eliminar(int id) override;
    InscripcionActividad buscarPorId(int id) override;
    vector<InscripcionActividad> listar() override;

    vector<InscripcionActividad> listarPorSocio(int idSocio);
    vector<InscripcionActividad> listarPorActividad(int idActividad);
};
#endif
