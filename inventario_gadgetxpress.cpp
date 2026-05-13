// ============================================================
//  GadgetXpress - Sistema de Inventario (Version Refactorizada)
//  Principio de Responsabilidad Unica: cada funcion hace
//  una sola cosa. main() solo contiene el bucle principal.
// ============================================================
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// ── Constantes y estructuras ─────────────────────────────────
const int MAX_PRODUCTOS    = 100;
const int UMBRAL_DEFAULT   = 5;

struct Producto {
    string codigo;
    string nombre;
    double cantidad;
    double precio;
};

// ── Variables globales del inventario ────────────────────────
Producto inventario[MAX_PRODUCTOS];
int totalProductos = 0;

// ============================================================
//  FUNCION DE AYUDA: buscarProducto
//  Recorre el inventario y devuelve el indice del producto
//  cuyo codigo coincide, o -1 si no se encuentra.
//  Se reutiliza en: agregarProducto, actualizarCantidad, buscar.
// ============================================================
int buscarProducto(const string& codigo) {
    for (int i = 0; i < totalProductos; i++)
        if (inventario[i].codigo == codigo)
            return i;
    return -1;
}

// ============================================================
//  FUNCION 1: mostrarMenu
//  Unica responsabilidad: imprimir las opciones disponibles.
// ============================================================
void mostrarMenu() {
    cout << "\n******************************************\n"
         << "*        GADGETXPRESS - INVENTARIO       *\n"
         << "******************************************\n"
         << "*  1. Agregar producto                   *\n"
         << "*  2. Listar productos                   *\n"
         << "*  3. Actualizar cantidad                *\n"
         << "*  4. Reporte de bajo inventario         *\n"
         << "*  5. Buscar producto                    *\n"
         << "*  0. Salir                              *\n"
         << "******************************************\n"
         << "  Productos registrados: " << totalProductos << "\n"
         << "  Opcion: ";
}

// ============================================================
//  FUNCION 2: agregarProducto
//  Unica responsabilidad: solicitar datos, validar duplicado
//  y registrar un nuevo producto en el inventario.
// ============================================================
void agregarProducto() {
    if (totalProductos >= MAX_PRODUCTOS) {
        cout << "  Inventario lleno. No se pueden agregar mas productos.\n";
        return;
    }

    string cod;
    cout << "\n  -- Agregar Producto --\n";
    cout << "  Codigo: ";
    getline(cin, cod);

    if (buscarProducto(cod) != -1) {
        cout << "  ERROR: El codigo \"" << cod << "\" ya existe en el inventario.\n";
        return;
    }

    Producto& p = inventario[totalProductos];
    p.codigo = cod;
    cout << "  Nombre: ";    getline(cin, p.nombre);
    cout << "  Cantidad: ";  cin >> p.cantidad;
    cout << "  Precio $:  "; cin >> p.precio;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    totalProductos++;
    cout << "  Producto \"" << p.nombre << "\" registrado correctamente.\n";
}

// ============================================================
//  FUNCION 3: listarProductos
//  Unica responsabilidad: mostrar todos los productos
//  del inventario en formato de tabla tabulada.
// ============================================================
void listarProductos() {
    if (totalProductos == 0) {
        cout << "  No hay productos registrados.\n";
        return;
    }

    cout << "\n  -- Inventario Completo --\n";
    cout << "  " << left
         << setw(12) << "Codigo"
         << setw(22) << "Nombre"
         << setw(11) << "Cantidad"
         << "Precio\n";
    cout << "  " << string(54, '-') << "\n";

    for (int i = 0; i < totalProductos; i++) {
        const Producto& p = inventario[i];
        cout << "  " << left
             << setw(12) << p.codigo
             << setw(22) << p.nombre
             << setw(11) << p.cantidad
             << "$" << fixed << setprecision(2) << p.precio << "\n";
    }
    cout << "  Total: " << totalProductos << " producto(s).\n";
}

// ============================================================
//  FUNCION 4: actualizarCantidad
//  Unica responsabilidad: localizar un producto por codigo
//  y modificar unicamente su cantidad en stock.
// ============================================================
void actualizarCantidad() {
    cout << "\n  -- Actualizar Cantidad --\n";
    cout << "  Codigo del producto: ";
    string cod;
    getline(cin, cod);

    int idx = buscarProducto(cod);
    if (idx == -1) {
        cout << "  ERROR: Producto con codigo \"" << cod << "\" no encontrado.\n";
        return;
    }

    cout << "  Producto: " << inventario[idx].nombre
         << "  |  Stock actual: " << inventario[idx].cantidad << "\n";
    cout << "  Nueva cantidad: ";
    cin >> inventario[idx].cantidad;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "  Cantidad actualizada correctamente.\n";
}

// ============================================================
//  FUNCION 5: reporteBajoInventario
//  Unica responsabilidad: filtrar y mostrar los productos
//  cuyo stock esta por debajo del umbral indicado.
// ============================================================
void reporteBajoInventario() {
    int umbral;
    cout << "\n  -- Reporte de Bajo Inventario --\n";
    cout << "  Umbral minimo de stock [default " << UMBRAL_DEFAULT << "]: ";
    cin >> umbral;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n  Productos con stock <= " << umbral << ":\n";
    cout << "  " << string(54, '-') << "\n";

    bool hayBajo = false;
    for (int i = 0; i < totalProductos; i++) {
        if (inventario[i].cantidad <= umbral) {
            cout << "  [!] " << left << setw(22) << inventario[i].nombre
                 << " (Cod: " << inventario[i].codigo << ")"
                 << "  Stock: " << inventario[i].cantidad << "\n";
            hayBajo = true;
        }
    }
    if (!hayBajo)
        cout << "  Todos los productos tienen stock suficiente.\n";
}

// ============================================================
//  FUNCION 6: buscarProductoMenu
//  Unica responsabilidad: buscar y mostrar un producto
//  por nombre (parcial) o por codigo exacto.
// ============================================================
void buscarProductoMenu() {
    cout << "\n  -- Buscar Producto --\n";
    cout << "  Buscar por (1. Codigo / 2. Nombre): ";
    int criterio;
    cin >> criterio;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "  Ingrese dato: ";
    string dato;
    getline(cin, dato);

    bool encontrado = false;
    for (int i = 0; i < totalProductos; i++) {
        bool coincide = (criterio == 1)
            ? (inventario[i].codigo == dato)
            : (inventario[i].nombre.find(dato) != string::npos);

        if (coincide) {
            if (!encontrado) {
                cout << "  " << left
                     << setw(12) << "Codigo"
                     << setw(22) << "Nombre"
                     << setw(11) << "Cantidad"
                     << "Precio\n";
                cout << "  " << string(54, '-') << "\n";
                encontrado = true;
            }
            cout << "  " << left
                 << setw(12) << inventario[i].codigo
                 << setw(22) << inventario[i].nombre
                 << setw(11) << inventario[i].cantidad
                 << "$" << fixed << setprecision(2) << inventario[i].precio << "\n";
        }
    }
    if (!encontrado)
        cout << "  No se encontro ningun producto con ese criterio.\n";
}

// ============================================================
//  MAIN - Unica responsabilidad: bucle principal del programa.
//  Solo llama funciones; no contiene logica de negocio.
// ============================================================
int main() {
    int opcion;
    do {
        mostrarMenu();

        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "  Entrada invalida.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (opcion) {
            case 1: agregarProducto();       break;
            case 2: listarProductos();       break;
            case 3: actualizarCantidad();    break;
            case 4: reporteBajoInventario(); break;
            case 5: buscarProductoMenu();    break;
            case 0: cout << "\n  Hasta luego, GadgetXpress!\n\n"; break;
            default: cout << "  Opcion invalida.\n";
        }
    } while (opcion != 0);

    return 0;
}
