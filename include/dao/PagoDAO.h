#ifndef PAGODAO_H
#define PAGODAO_H

#include "database/DAO.h"
#include "models/Pago.h"

// ==================== CLASE PAGODAO ====================
// Intermedia entre el modelo Pago y la implementación concreta.

class PagoDAO : public DAO<Pago> {
};

#endif // PAGODAO_H
