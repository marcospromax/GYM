#include <iostream>
#include "include/dao/SocioDAOImpl.h"
#include "include/dao/PagoDAOImpl.h"
#include "include/dao/RutinaDAOImpl.h"
#include "include/dao/EjercicioDAOImpl.h"
#include "include/dao/SeguimientoDAOImpl.h"
using namespace std;

// ==================== PROGRAMA PRINCIPAL ====================
// Toda la lógica de base de datos pasa por los DAOs.
// El main solo se ocupa del menú e interacción con el usuario.

int main() {

    SocioDAOImpl       socioDao;
    PagoDAOImpl        pagoDao;
    RutinaDAOImpl      rutinaDao;
    EjercicioDAOImpl   ejercicioDao;
    SeguimientoDAOImpl seguimientoDao;

    // Crear todas las tablas al iniciar (si no existen)
    socioDao.crearTabla();
    pagoDao.crearTabla();
    rutinaDao.crearTabla();
    ejercicioDao.crearTabla();
    seguimientoDao.crearTabla();

    int opcion;

    do {
        cout << "\n===== SISTEMA DE GIMNASIO =====";
        cout << "\n--- SOCIOS ---";
        cout << "\n 1. Agregar socio";
        cout << "\n 2. Ver socios";
        cout << "\n 3. Buscar socio por ID";
        cout << "\n 4. Eliminar socio";
        cout << "\n--- PAGOS ---";
        cout << "\n 5. Registrar pago";
        cout << "\n 6. Ver pagos de un socio";
        cout << "\n 7. Ver pagos por estado";
        cout << "\n--- RUTINAS ---";
        cout << "\n 8. Crear rutina";
        cout << "\n 9. Ver todas las rutinas";
        cout << "\n10. Agregar ejercicio a rutina";
        cout << "\n11. Ver ejercicios de una rutina";
        cout << "\n12. Asignar rutina a socio";
        cout << "\n--- SEGUIMIENTO ---";
        cout << "\n13. Registrar medicion";
        cout << "\n14. Ver historial de un socio";
        cout << "\n15. Ver ultima medicion de un socio";
        cout << "\n---";
        cout << "\n 0. Salir";
        cout << "\nOpcion: ";
        cin >> opcion;

        switch (opcion) {

        // ===== SOCIOS =====
        case 1: {
            int id, edad;
            float peso;
            string nombre;
            cout << "ID: ";     cin >> id;
            cout << "Nombre: "; cin >> nombre;
            cout << "Edad: ";   cin >> edad;
            cout << "Peso: ";   cin >> peso;
            Socio nuevo(id, nombre, edad, peso);
            socioDao.insertar(nuevo);
            break;
        }
        case 2: {
            vector<Socio> lista = socioDao.listar();
            if (lista.empty()) {
                cout << "No hay socios registrados." << endl;
            } else {
                for (auto& s : lista) {
                    s.mostrarInformacion();
                    cout << "---------------------" << endl;
                }
            }
            break;
        }
        case 3: {
            int id;
            cout << "ID a buscar: "; cin >> id;
            Socio s = socioDao.buscarPorId(id);
            if (s.getId() != 0) s.mostrarInformacion();
            break;
        }
        case 4: {
            int id;
            cout << "ID del socio a eliminar: "; cin >> id;
            socioDao.eliminar(id);
            break;
        }

        // ===== PAGOS =====
        case 5: {
            int idSocio;
            float monto;
            string fecha, metodo, estado;
            cout << "ID del socio: "; cin >> idSocio;
            cout << "Monto: ";        cin >> monto;
            cin.ignore();
            cout << "Fecha (YYYY-MM-DD): ";    getline(cin, fecha);
            cout << "Metodo (efectivo/tarjeta): "; getline(cin, metodo);
            cout << "Estado (pagado/pendiente/vencido): "; getline(cin, estado);
            Pago p(idSocio, monto, fecha, metodo, estado);
            pagoDao.insertar(p);
            break;
        }
        case 6: {
            int idSocio;
            cout << "ID del socio: "; cin >> idSocio;
            vector<Pago> pagos = pagoDao.listarPorSocio(idSocio);
            if (pagos.empty()) {
                cout << "No hay pagos para este socio." << endl;
            } else {
                for (auto& p : pagos) {
                    p.mostrarInformacion();
                    cout << "---------------------" << endl;
                }
            }
            break;
        }
        case 7: {
            string estado;
            cin.ignore();
            cout << "Estado (pagado/pendiente/vencido): "; getline(cin, estado);
            vector<Pago> pagos = pagoDao.listarPorEstado(estado);
            if (pagos.empty()) {
                cout << "No hay pagos con ese estado." << endl;
            } else {
                for (auto& p : pagos) {
                    p.mostrarInformacion();
                    cout << "---------------------" << endl;
                }
            }
            break;
        }

        // ===== RUTINAS =====
        case 8: {
            string nombre, descripcion, nivel;
            cin.ignore();
            cout << "Nombre: ";      getline(cin, nombre);
            cout << "Descripcion: "; getline(cin, descripcion);
            cout << "Nivel (principiante/intermedio/avanzado): "; getline(cin, nivel);
            Rutina r(nombre, descripcion, nivel);
            rutinaDao.insertar(r);
            break;
        }
        case 9: {
            vector<Rutina> rutinas = rutinaDao.listar();
            if (rutinas.empty()) {
                cout << "No hay rutinas registradas." << endl;
            } else {
                for (auto& r : rutinas) {
                    r.mostrarInformacion();
                    cout << "---------------------" << endl;
                }
            }
            break;
        }
        case 10: {
            int idRutina, series, reps;
            string nombre, desc;
            cout << "ID de la rutina: "; cin >> idRutina;
            cin.ignore();
            cout << "Nombre del ejercicio: "; getline(cin, nombre);
            cout << "Series: ";              cin >> series;
            cout << "Repeticiones: ";        cin >> reps;
            cin.ignore();
            cout << "Descripcion: ";         getline(cin, desc);
            Ejercicio e(idRutina, nombre, series, reps, desc);
            ejercicioDao.insertar(e);
            break;
        }
        case 11: {
            int idRutina;
            cout << "ID de la rutina: "; cin >> idRutina;
            vector<Ejercicio> ejercicios = ejercicioDao.listarPorRutina(idRutina);
            if (ejercicios.empty()) {
                cout << "Esta rutina no tiene ejercicios." << endl;
            } else {
                for (auto& e : ejercicios) {
                    e.mostrarInformacion();
                    cout << "---------------------" << endl;
                }
            }
            break;
        }
        case 12: {
            int idRutina, idSocio;
            cout << "ID de la rutina: "; cin >> idRutina;
            cout << "ID del socio: ";    cin >> idSocio;
            rutinaDao.asignarASocio(idRutina, idSocio);
            break;
        }

        // ===== SEGUIMIENTO =====
        case 13: {
            int idSocio;
            float peso, altura, grasa;
            string fecha;
            cout << "ID del socio: ";       cin >> idSocio;
            cout << "Peso (kg): ";          cin >> peso;
            cout << "Altura (cm): ";        cin >> altura;
            cout << "% Grasa corporal: ";   cin >> grasa;
            cin.ignore();
            cout << "Fecha (YYYY-MM-DD): "; getline(cin, fecha);
            Seguimiento s(idSocio, peso, altura, grasa, fecha);
            seguimientoDao.insertar(s);
            break;
        }
        case 14: {
            int idSocio;
            cout << "ID del socio: "; cin >> idSocio;
            vector<Seguimiento> historial = seguimientoDao.listarPorSocio(idSocio);
            if (historial.empty()) {
                cout << "No hay registros para este socio." << endl;
            } else {
                for (auto& s : historial) {
                    s.mostrarInformacion();
                    cout << "---------------------" << endl;
                }
            }
            break;
        }
        case 15: {
            int idSocio;
            cout << "ID del socio: "; cin >> idSocio;
            Seguimiento ultimo = seguimientoDao.ultimoRegistro(idSocio);
            if (ultimo.getId() != 0) ultimo.mostrarInformacion();
            break;
        }

        case 0:
            cout << "\nSaliendo del sistema..." << endl;
            break;

        default:
            cout << "\nOpcion invalida." << endl;
        }

    } while (opcion != 0);

    return 0;
}
