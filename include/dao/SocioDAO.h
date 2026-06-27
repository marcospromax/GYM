#ifndef SOCIODAO_H
#define SOCIODAO_H

#include "database/DAO.h"
#include "models/Socio.h"

// ==================== CLASE SOCIODAO ====================
// Desciende de DAO<Socio>. Intermedia entre el modelo
// y la implementación concreta.

class SocioDAO : public DAO<Socio> {
};

#endif // SOCIODAO_H
