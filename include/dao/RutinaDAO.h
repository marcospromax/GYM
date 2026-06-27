#ifndef RUTINADAO_H
#define RUTINADAO_H

#include "database/DAO.h"
#include "models/Rutina.h"

// ==================== CLASE RUTINADAO ====================
// Intermedia entre el modelo Rutina y la implementación concreta.

class RutinaDAO : public DAO<Rutina> {
};

#endif // RUTINADAO_H
