#include <iostream>
#include "include/dao/SocioDAOImpl.h"
#include "include/dao/PagoDAOImpl.h"
#include "include/dao/FacturaDAOImpl.h"
#include "include/dao/RutinaDAOImpl.h"
#include "include/dao/SeguimientoDAOImpl.h"
#include "include/dao/ActividadDAOImpl.h"
#include "include/dao/InscripcionActividadDAOImpl.h"
#include "include/dao/ProveedorDAOImpl.h"
#include "include/dao/ProductoDAOImpl.h"
using namespace std;

int main() {

    SocioDAOImpl               socioDao;
    PagoDAOImpl                pagoDao;
    FacturaDAOImpl             facturaDao;
    RutinaDAOImpl              rutinaDao;
    SeguimientoDAOImpl         seguimientoDao;
    ActividadDAOImpl           actividadDao;
    InscripcionActividadDAOImpl inscripcionDao;
    ProveedorDAOImpl           proveedorDao;
    ProductoDAOImpl            productoDao;

    // Crear todas las tablas al iniciar
    socioDao.crearTabla();
    pagoDao.crearTabla();
    facturaDao.crearTabla();
    rutinaDao.crearTabla();
    seguimientoDao.crearTabla();
    actividadDao.crearTabla();
    inscripcionDao.crearTabla();
    proveedorDao.crearTabla();
    productoDao.crearTabla();

    int opcion;
    do {
        cout << "\n===== SISTEMA DE GIMNASIO =====";
        cout << "\n--- SOCIOS ---";
        cout << "\n 1. Agregar socio";
        cout << "\n 2. Ver todos los socios";
        cout << "\n 3. Buscar socio por ID";
        cout << "\n 4. Eliminar socio";
        cout << "\n--- PAGOS Y FACTURAS ---";
        cout << "\n 5. Registrar pago";
        cout << "\n 6. Ver pagos de un socio";
        cout << "\n 7. Generar factura para un pago";
        cout << "\n 8. Buscar factura por numero";
        cout << "\n--- RUTINAS ---";
        cout << "\n 9. Crear rutina";
        cout << "\n10. Ver todas las rutinas";
        cout << "\n11. Asignar rutina a socio";
        cout << "\n--- SEGUIMIENTO ---";
        cout << "\n12. Registrar medicion";
        cout << "\n13. Ver historial de un socio";
        cout << "\n--- ACTIVIDADES ---";
        cout << "\n14. Ver actividades disponibles";
        cout << "\n15. Inscribir socio en actividad";
        cout << "\n16. Ver actividades de un socio";
        cout << "\n--- PRODUCTOS Y PROVEEDORES ---";
        cout << "\n17. Agregar proveedor";
        cout << "\n18. Agregar producto";
        cout << "\n19. Ver todos los productos";
        cout << "\n20. Ver productos con bajo stock";
        cout << "\n21. Actualizar stock de producto";
        cout << "\n---";
        cout << "\n 0. Salir";
        cout << "\nOpcion: ";
        cin >> opcion;

        switch (opcion) {

        // ===== SOCIOS =====
        case 1: {
            string nombre, tel, email;
            int edad; float peso, altura;
            cin.ignore();
            cout << "Nombre: ";   getline(cin, nombre);
            cout << "Edad: ";     cin >> edad;
            cout << "Peso (kg): ";cin >> peso;
            cout << "Altura (m): ";cin >> altura;
            cin.ignore();
            cout << "Telefono: "; getline(cin, tel);
            cout << "Email: ";    getline(cin, email);
            Socio s(nombre, edad, peso, altura, tel, email);
            socioDao.insertar(s);
            break;
        }
        case 2: {
            vector<Socio> lista = socioDao.listar();
            if (lista.empty()) cout << "No hay socios registrados." << endl;
            else for (auto& s : lista) { s.mostrarInformacion(); cout << "---" << endl; }
            break;
        }
        case 3: {
            int id; cout << "ID: "; cin >> id;
            Socio s = socioDao.buscarPorId(id);
            if (s.getId() != 0) s.mostrarInformacion();
            break;
        }
        case 4: {
            int id; cout << "ID a eliminar: "; cin >> id;
            socioDao.eliminar(id);
            break;
        }

        // ===== PAGOS Y FACTURAS =====
        case 5: {
            int idSocio; float monto; string fecha, metodo;
            cout << "ID socio: ";    cin >> idSocio;
            cin.ignore();
            cout << "Fecha (YYYY-MM-DD): "; getline(cin, fecha);
            cout << "Monto: ";       cin >> monto;
            cin.ignore();
            cout << "Metodo (efectivo/tarjeta/transferencia): "; getline(cin, metodo);
            Pago p(idSocio, fecha, monto, metodo);
            pagoDao.insertar(p);
            break;
        }
        case 6: {
            int id; cout << "ID socio: "; cin >> id;
            vector<Pago> pagos = pagoDao.listarPorSocio(id);
            if (pagos.empty()) cout << "No hay pagos para este socio." << endl;
            else for (auto& p : pagos) { p.mostrarInformacion(); cout << "---" << endl; }
            break;
        }
        case 7: {
            int idPago; float subtotal, iva; string fecha, nro;
            cout << "ID del pago: ";    cin >> idPago;
            cout << "Subtotal: ";       cin >> subtotal;
            cout << "IVA (ej: 21.0): "; cin >> iva;
            cin.ignore();
            cout << "Fecha (YYYY-MM-DD): "; getline(cin, fecha);
            cout << "Numero de factura: ";  getline(cin, nro);
            float total = subtotal + (subtotal * iva / 100);
            Factura f(idPago, fecha, subtotal, iva, total, nro);
            facturaDao.insertar(f);
            break;
        }
        case 8: {
            string nro; cin.ignore();
            cout << "Numero de factura: "; getline(cin, nro);
            Factura f = facturaDao.buscarPorNumero(nro);
            if (f.getId() != 0) f.mostrarInformacion();
            break;
        }

        // ===== RUTINAS =====
        case 9: {
            string nombre, objetivo; cin.ignore();
            cout << "Nombre de la rutina: "; getline(cin, nombre);
            cout << "Objetivo: ";             getline(cin, objetivo);
            Rutina r(nombre, objetivo);
            rutinaDao.insertar(r);
            break;
        }
        case 10: {
            vector<Rutina> rutinas = rutinaDao.listar();
            if (rutinas.empty()) cout << "No hay rutinas registradas." << endl;
            else for (auto& r : rutinas) { r.mostrarInformacion(); cout << "---" << endl; }
            break;
        }
        case 11: {
            int idRutina, idSocio;
            cout << "ID rutina: "; cin >> idRutina;
            cout << "ID socio: ";  cin >> idSocio;
            rutinaDao.asignarASocio(idRutina, idSocio);
            break;
        }

        // ===== SEGUIMIENTO =====
        case 12: {
            int idSocio; float peso; string fecha, obs;
            cout << "ID socio: ";  cin >> idSocio;
            cout << "Peso (kg): "; cin >> peso;
            cin.ignore();
            cout << "Fecha (YYYY-MM-DD): ";  getline(cin, fecha);
            cout << "Observaciones: "; getline(cin, obs);
            Seguimiento s(idSocio, fecha, peso, obs);
            seguimientoDao.insertar(s);
            break;
        }
        case 13: {
            int id; cout << "ID socio: "; cin >> id;
            vector<Seguimiento> hist = seguimientoDao.listarPorSocio(id);
            if (hist.empty()) cout << "No hay registros para este socio." << endl;
            else for (auto& s : hist) { s.mostrarInformacion(); cout << "---" << endl; }
            break;
        }

        // ===== ACTIVIDADES =====
        case 14: {
            vector<Actividad> acts = actividadDao.listar();
            if (acts.empty()) cout << "No hay actividades registradas." << endl;
            else for (auto& a : acts) { a.mostrarInformacion(); cout << "---" << endl; }
            break;
        }
        case 15: {
            int idSocio, idAct; string fecha;
            cout << "ID socio: ";     cin >> idSocio;
            cout << "ID actividad: "; cin >> idAct;
            cin.ignore();
            cout << "Fecha (YYYY-MM-DD): "; getline(cin, fecha);
            InscripcionActividad ins(idSocio, idAct, fecha);
            inscripcionDao.insertar(ins);
            break;
        }
        case 16: {
            int id; cout << "ID socio: "; cin >> id;
            vector<InscripcionActividad> ins = inscripcionDao.listarPorSocio(id);
            if (ins.empty()) cout << "Este socio no esta inscripto en ninguna actividad." << endl;
            else for (auto& i : ins) { i.mostrarInformacion(); cout << "---" << endl; }
            break;
        }

        // ===== PRODUCTOS Y PROVEEDORES =====
        case 17: {
            string nombre, tel, email, dir; cin.ignore();
            cout << "Nombre: ";    getline(cin, nombre);
            cout << "Telefono: ";  getline(cin, tel);
            cout << "Email: ";     getline(cin, email);
            cout << "Direccion: "; getline(cin, dir);
            Proveedor p(nombre, tel, email, dir);
            proveedorDao.insertar(p);
            break;
        }
        case 18: {
            int idProv, stock, stockMin; float precio; string nombre, cat;
            cout << "ID proveedor: ";  cin >> idProv;
            cin.ignore();
            cout << "Nombre: ";        getline(cin, nombre);
            cout << "Categoria: ";     getline(cin, cat);
            cout << "Stock actual: ";  cin >> stock;
            cout << "Stock minimo: ";  cin >> stockMin;
            cout << "Precio: ";        cin >> precio;
            Producto p(idProv, nombre, stock, precio, cat, stockMin);
            productoDao.insertar(p);
            break;
        }
        case 19: {
            vector<Producto> prods = productoDao.listar();
            if (prods.empty()) cout << "No hay productos registrados." << endl;
            else for (auto& p : prods) { p.mostrarInformacion(); cout << "---" << endl; }
            break;
        }
        case 20: {
            vector<Producto> prods = productoDao.listarBajoStock();
            if (prods.empty()) cout << "Todos los productos tienen stock suficiente." << endl;
            else for (auto& p : prods) { p.mostrarInformacion(); cout << "---" << endl; }
            break;
        }
        case 21: {
            int id, nuevoStock;
            cout << "ID producto: ";   cin >> id;
            cout << "Nuevo stock: ";   cin >> nuevoStock;
            productoDao.actualizarStock(id, nuevoStock);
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
