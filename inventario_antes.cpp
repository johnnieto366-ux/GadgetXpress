// ============================================================
//  GadgetXpress - Version ANTES de la refactorizacion
//  Todo el programa dentro de main(), sin funciones separadas.
// ============================================================
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX = 100;

int main() {
    string codigos[MAX], nombres[MAX];
    double cantidades[MAX], precios[MAX];
    int contador = 0;
    int opcion;

    do {
        cout << "\n--- MENU GADGETXPRESS ---\n";
        cout << "1. Agregar Producto\n";
        cout << "2. Listar Productos\n";
        cout << "3. Actualizar Cantidad\n";
        cout << "4. Reporte Bajo Inventario\n";
        cout << "5. Buscar Producto\n";
        cout << "0. Salir\n";
        cout << "Opcion: ";
        cin >> opcion;
        cin.ignore();

        if (opcion == 1) {
            if (contador >= MAX) { cout << "Inventario lleno.\n"; }
            else {
                string cod;
                cout << "Codigo: "; getline(cin, cod);
                bool existe = false;
                for (int i = 0; i < contador; i++)
                    if (codigos[i] == cod) { existe = true; break; }
                if (existe) {
                    cout << "Error: El codigo " << cod << " ya existe.\n";
                } else {
                    codigos[contador] = cod;
                    cout << "Nombre: ";    getline(cin, nombres[contador]);
                    cout << "Cantidad: ";  cin >> cantidades[contador]; cin.ignore();
                    cout << "Precio: $";   cin >> precios[contador];    cin.ignore();
                    contador++;
                    cout << "Producto agregado.\n";
                }
            }
        } else if (opcion == 2) {
            if (contador == 0) { cout << "No hay productos registrados.\n"; }
            else {
                cout << "\n" << left
                     << setw(12) << "Codigo"
                     << setw(22) << "Nombre"
                     << setw(12) << "Cantidad"
                     << setw(10) << "Precio" << "\n";
                cout << string(56, '-') << "\n";
                for (int i = 0; i < contador; i++)
                    cout << left
                         << setw(12) << codigos[i]
                         << setw(22) << nombres[i]
                         << setw(12) << cantidades[i]
                         << "$" << fixed << setprecision(2) << precios[i] << "\n";
                cout << "Total: " << contador << " producto(s).\n";
            }
        } else if (opcion == 3) {
            string cod;
            cout << "Codigo del producto: "; getline(cin, cod);
            int idx = -1;
            for (int i = 0; i < contador; i++)
                if (codigos[i] == cod) { idx = i; break; }
            if (idx == -1) { cout << "Producto no encontrado.\n"; }
            else {
                cout << "Cantidad actual: " << cantidades[idx] << "\n";
                cout << "Nueva cantidad: "; cin >> cantidades[idx]; cin.ignore();
                cout << "Cantidad actualizada.\n";
            }
        } else if (opcion == 4) {
            int umbral;
            cout << "Umbral minimo de stock: "; cin >> umbral; cin.ignore();
            bool hay = false;
            cout << "\n--- PRODUCTOS CON BAJO INVENTARIO (stock <= " << umbral << ") ---\n";
            for (int i = 0; i < contador; i++) {
                if (cantidades[i] <= umbral) {
                    cout << "[!] " << nombres[i]
                         << " (Cod: " << codigos[i]
                         << ") - Stock: " << cantidades[i] << "\n";
                    hay = true;
                }
            }
            if (!hay) cout << "No hay productos con bajo inventario.\n";
        } else if (opcion == 5) {
            int criterio;
            cout << "Buscar por (1. Codigo / 2. Nombre): "; cin >> criterio; cin.ignore();
            string dato;
            cout << "Ingrese dato: "; getline(cin, dato);
            bool encontrado = false;
            for (int i = 0; i < contador; i++) {
                bool match = (criterio == 1)
                    ? (codigos[i] == dato)
                    : (nombres[i].find(dato) != string::npos);
                if (match) {
                    cout << ">> " << codigos[i] << " | " << nombres[i]
                         << " | Cant: " << cantidades[i]
                         << " | $" << fixed << setprecision(2) << precios[i] << "\n";
                    encontrado = true;
                }
            }
            if (!encontrado) cout << "Producto no encontrado.\n";
        } else if (opcion != 0) {
            cout << "Opcion invalida.\n";
        }
    } while (opcion != 0);

    cout << "Hasta luego.\n";
    return 0;
}
