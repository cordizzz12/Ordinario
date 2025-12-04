#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include "json.hpp" 

using json = nlohmann::json;
using namespace std;

// --- ESTRUCTURAS DE DATOS ---

struct Empleado {
    string id;
    string nombre;
    string password;
    int rol; // 1: Gerente, 2: Cajero
};

struct Producto {
    int id;
    string nombre;
    float precio;
    int stock;
};

struct ItemCarrito {
    Producto prod;
    int cantidad;
};

struct Tarjeta {
    string numero;
    string nip;
    float saldo;
};

// --- VARIABLES GLOBALES ---
vector<Empleado> empleados;
vector<Producto> inventario;
vector<Tarjeta> banco;
vector<ItemCarrito> carrito;

// --- FUNCIONES DE PERSISTENCIA DE DATOS (JSON) ---

void cargarEmpleados() {
    empleados.clear();
    ifstream archivo("empleados.json");
    if (!archivo.is_open()) return;

    json j;
    archivo >> j;

    for (auto& elemento : j) {
        Empleado e;
        e.id = elemento["id"];
        e.nombre = elemento["nombre"];
        e.password = elemento["password"];
        e.rol = elemento["rol"];
        empleados.push_back(e);
    }
}

void guardarEmpleados() {
    json j = json::array();
    for (const auto& e : empleados) {
        j.push_back({
            {"id", e.id},
            {"nombre", e.nombre},
            {"password", e.password},
            {"rol", e.rol}
            });
    }
    ofstream archivo("empleados.json");
    archivo << j.dump(4);
}

void cargarProductos() {
    inventario.clear();
    ifstream archivo("productos.json");
    if (!archivo.is_open()) return;

    json j;
    archivo >> j;

    for (auto& elemento : j) {
        Producto p;
        p.id = elemento["id"];
        p.nombre = elemento["nombre"];
        p.precio = elemento["precio"];
        p.stock = elemento["stock"];
        inventario.push_back(p);
    }
}

void guardarProductos() {
    json j = json::array();
    for (const auto& p : inventario) {
        j.push_back({
            {"id", p.id},
            {"nombre", p.nombre},
            {"precio", p.precio},
            {"stock", p.stock}
            });
    }
    ofstream archivo("productos.json");
    archivo << j.dump(4);
}

void cargarBanco() {
    banco.clear();
    ifstream archivo("banco.json");
    if (!archivo.is_open()) return;

    json j;
    archivo >> j;

    for (auto& elemento : j) {
        Tarjeta t;
        t.numero = elemento["numero"];
        t.nip = elemento["nip"];
        t.saldo = elemento["saldo"];
        banco.push_back(t);
    }
}

void guardarBanco() {
    json j = json::array();
    for (const auto& t : banco) {
        j.push_back({
            {"numero", t.numero},
            {"nip", t.nip},
            {"saldo", t.saldo}
            });
    }
    ofstream archivo("banco.json");
    archivo << j.dump(4);
}

// --- FUNCIONES AUXILIARES Y REPORTES ---

void guardarVentaHistorial(string vendedor, float total) {
    // Se guarda en TXT para facilitar el reporte línea por línea
    ofstream archivo("historial_ventas.txt", ios::app);
    archivo << "Vendedor: " << vendedor << " | Total Venta: $" << total << endl;
}

void generarTicket(float total, float recibido, float cambio) {
    ofstream archivo("ticket_compra.txt");
    archivo << "=== TICKET DE VENTA ===" << endl;
    archivo << "UNIVERSIDAD MODELO SHOP" << endl;
    archivo << "-----------------------" << endl;
    for (auto& item : carrito) {
        archivo << item.prod.nombre << " x" << item.cantidad << " = $" << item.prod.precio * item.cantidad << endl;
    }
    archivo << "-----------------------" << endl;
    archivo << "TOTAL: $" << total << endl;
    archivo << "PAGO:  $" << recibido << endl;
    archivo << "CAMBIO:$" << cambio << endl;
    archivo << "Gracias por su compra!" << endl;
}

// --- LOGICA DE GERENTE ---

void gestionEmpleados() {
    int opc;
    cout << "\n--- GESTION EMPLEADOS ---\n";
    cout << "1. Alta (Agregar)\n2. Baja (Eliminar)\n3. Volver\nOpcion: ";
    cin >> opc;

    if (opc == 1) {
        Empleado nuevo;
        cout << "ID: "; cin >> nuevo.id;
        // Validar duplicado
        for (auto& e : empleados) {
            if (e.id == nuevo.id) {
                cout << "Error: ID ya existe.\n";
                return;
            }
        }

        cout << "Nombre: "; cin >> nuevo.nombre;
        cout << "Password: "; cin >> nuevo.password;
        cout << "Rol (1-Gerente, 2-Cajero): "; cin >> nuevo.rol;
        empleados.push_back(nuevo);
        guardarEmpleados();
        cout << "Empleado agregado exitosamente.\n";

    }
    else if (opc == 2) {
        string idBorrar;
        cout << "ID a eliminar: "; cin >> idBorrar;
        for (size_t i = 0; i < empleados.size(); i++) {
            if (empleados[i].id == idBorrar) {
                empleados.erase(empleados.begin() + i);
                guardarEmpleados();
                cout << "Empleado eliminado exitosamente.\n";
                return;
            }
        }
        cout << "Empleado no encontrado.\n";
    }
}

void gestionInventario() {
    int idProd, nuevoStock;
    float nuevoPrecio;
    cout << "\n--- GESTION INVENTARIO ---\n";
    cout << "Ingrese ID del producto a modificar: ";
    cin >> idProd;

    for (auto& p : inventario) {
        if (p.id == idProd) {
            cout << "Producto: " << p.nombre << " | Stock actual: " << p.stock << " | Precio: $" << p.precio << endl;
            cout << "Nuevo Stock: "; cin >> nuevoStock;
            cout << "Nuevo Precio: "; cin >> nuevoPrecio;
            p.stock = nuevoStock;
            p.precio = nuevoPrecio;
            guardarProductos();
            cout << "Inventario actualizado correctamente.\n";
            return;
        }
    }
    cout << "Producto no encontrado.\n";
}

void reporteVentas() {
    ifstream archivo("historial_ventas.txt");
    string linea;
    cout << "\n--- REPORTE DE VENTAS ---\n";
    if (!archivo) { cout << "No hay ventas registradas.\n"; return; }
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
}

void moduloGerente() {
    int opc;
    do {
        cout << "\n=== MODULO GERENTE ===\n";
        cout << "1. Gestion Empleados\n2. Gestion Inventario\n3. Reporte Ventas\n4. Salir\nOpcion: ";
        cin >> opc;
        switch (opc) {
        case 1: gestionEmpleados(); break;
        case 2: gestionInventario(); break;
        case 3: reporteVentas(); break;
        }
    } while (opc != 4);
}

// --- LOGICA DE COBRO Y VENTAS ---

void procesoCobro(string nombreEmpleado) {
    if (carrito.empty()) return;

    float subtotal = 0;
    for (auto& item : carrito) subtotal += (item.prod.precio * item.cantidad);

    cout << "\n--- CAJA ---\n";
    cout << "Subtotal a pagar: $" << subtotal << endl;

    // Calculo de propinas
    int opcPropina;
    float propina = 0;
    cout << "¿Desea agregar propina?\n1. 10%\n2. 15%\n3. 20%\n4. Manual\n5. No\nOpcion: ";
    cin >> opcPropina;

    if (opcPropina == 1) propina = subtotal * 0.10;
    else if (opcPropina == 2) propina = subtotal * 0.15;
    else if (opcPropina == 3) propina = subtotal * 0.20;
    else if (opcPropina == 4) { cout << "Monto: $"; cin >> propina; }

    float granTotal = subtotal + propina;
    cout << "GRAN TOTAL: $" << granTotal << endl;

    int metodoPago;
    cout << "Metodo de Pago: 1. Efectivo  2. Tarjeta: ";
    cin >> metodoPago;

    if (metodoPago == 1) {
        float recibido;
        do {
            cout << "Ingrese monto recibido: $";
            cin >> recibido;
            if (recibido < granTotal) cout << "Monto insuficiente.\n";
        } while (recibido < granTotal);

        cout << "Cambio: $" << (recibido - granTotal) << endl;
        cout << "¡Venta Exitosa!\n";

        // Actualizar stock y registrar venta
        guardarProductos();
        guardarVentaHistorial(nombreEmpleado, granTotal);
        generarTicket(granTotal, recibido, recibido - granTotal);
        carrito.clear();

    }
    else if (metodoPago == 2) {
        string numTarjeta, nip;
        cout << "Ingrese Numero Tarjeta: "; cin >> numTarjeta;
        cout << "Ingrese NIP: "; cin >> nip;

        bool transaccionExitosa = false;

        for (auto& t : banco) {
            if (t.numero == numTarjeta && t.nip == nip) {
                if (t.saldo >= granTotal) {
                    t.saldo -= granTotal;
                    transaccionExitosa = true;
                    cout << "Transaccion Aprobada. Saldo restante: " << t.saldo << endl;

                    guardarBanco();
                    guardarProductos();
                    guardarVentaHistorial(nombreEmpleado, granTotal);
                    generarTicket(granTotal, granTotal, 0);
                    carrito.clear();
                }
                else {
                    cout << "Fondos insuficientes.\n";
                }
                break;
            }
        }
        if (!transaccionExitosa && !carrito.empty()) cout << "Error: Tarjeta no encontrada o datos incorrectos.\n";
    }
}

void moduloVentas(string nombreEmpleado) {
    int opc;
    do {
        // Mostrar inventario y carrito
        cout << "\n=== MODULO DE VENTAS (Cajero: " << nombreEmpleado << ") ===\n";
        cout << left << setw(5) << "ID" << setw(15) << "Producto" << setw(10) << "Precio" << "Stock" << endl;
        for (const auto& p : inventario) {
            cout << left << setw(5) << p.id << setw(15) << p.nombre << "$" << setw(9) << p.precio << p.stock << endl;
        }

        cout << "\n--- CARRITO ACTUAL ---\n";
        float subtotal = 0;
        if (carrito.empty()) cout << "(Vacio)\n";
        else {
            for (int i = 0; i < carrito.size(); i++) {
                float totalItem = carrito[i].prod.precio * carrito[i].cantidad;
                cout << i + 1 << ". " << carrito[i].prod.nombre << " x" << carrito[i].cantidad << " = $" << totalItem << endl;
                subtotal += totalItem;
            }
        }
        cout << "Subtotal Actual: $" << subtotal << endl;

        cout << "\n1. Agregar Producto\n2. Eliminar del Carrito\n3. Proceder al Pago\n4. Cancelar Orden\n5. Salir\nOpcion: ";
        cin >> opc;

        if (opc == 1) {
            int id, cant;
            cout << "ID Producto: "; cin >> id;

            bool encontrado = false;
            for (auto& p : inventario) {
                if (p.id == id) {
                    encontrado = true;
                    cout << "Cantidad: "; cin >> cant;
                    if (cant <= p.stock) {
                        p.stock -= cant; // Descontar temporalmente en memoria
                        carrito.push_back({ p, cant });
                        cout << "Producto agregado al carrito.\n";
                    }
                    else {
                        cout << "Stock insuficiente.\n";
                    }
                    break;
                }
            }
            if (!encontrado) cout << "Producto no existe.\n";

        }
        else if (opc == 2) {
            int index;
            cout << "Numero de item a eliminar (1, 2...): "; cin >> index;
            if (index > 0 && index <= carrito.size()) {
                // Regresar stock al inventario en memoria
                for (auto& p : inventario) {
                    if (p.id == carrito[index - 1].prod.id) {
                        p.stock += carrito[index - 1].cantidad;
                        break;
                    }
                }
                carrito.erase(carrito.begin() + (index - 1));
                cout << "Item eliminado.\n";
            }
        }
        else if (opc == 3) {
            procesoCobro(nombreEmpleado);
        }
        else if (opc == 4) {
            // Regresar todo el stock si se cancela
            for (auto& item : carrito) {
                for (auto& p : inventario) {
                    if (p.id == item.prod.id) {
                        p.stock += item.cantidad;
                    }
                }
            }
            carrito.clear();
            cout << "Orden cancelada.\n";
        }

    } while (opc != 5);
}

// --- PROGRAMA PRINCIPAL ---

int main() {
    // Carga inicial de datos desde JSON
    cargarEmpleados();
    cargarProductos();
    cargarBanco();

    string user, pass;
    bool loginExitoso = false;
    Empleado usuarioActual;

    cout << "=== SISTEMA DE PUNTO DE VENTA UNIVERSIDAD MODELO ===\n";
    cout << "ID Usuario: "; cin >> user;
    cout << "Contraseña: "; cin >> pass;

    for (const auto& e : empleados) {
        if (e.id == user && e.password == pass) {
            usuarioActual = e;
            loginExitoso = true;
            break;
        }
    }

    if (loginExitoso) {
        cout << "Bienvenido " << usuarioActual.nombre << endl;
        if (usuarioActual.rol == 1) {
            moduloGerente();
        }
        else {
            moduloVentas(usuarioActual.nombre);
        }
    }
    else {
        cout << "Credenciales incorrectas.\n";
    }

    return 0;
}