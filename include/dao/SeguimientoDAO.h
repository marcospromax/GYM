#ifndef SEGUIMIENTODAO_H
#define SEGUIMIENTODAO_H

#include "database/DAO.h"
#include "models/Seguimiento.h"

// ==================== CLASE SEGUIMIENTODAO ====================
// Intermedia entre el modelo Seguimiento y la implementación concreta.

class SeguimientoDAO : public DAO<Seguimiento> {
};

#endif // SEGUIMIENTODAO_H
