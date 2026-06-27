#ifndef EJERCICIODAO_H
#define EJERCICIODAO_H

#include "database/DAO.h"
#include "models/Ejercicio.h"

// ==================== CLASE EJERCICIODAO ====================
// Intermedia entre el modelo Ejercicio y la implementación concreta.

class EjercicioDAO : public DAO<Ejercicio> {
};

#endif // EJERCICIODAO_H
