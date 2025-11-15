#include <iostream>
#include <fstream>
using namespace std;

int* leerArchivo(const char* nombre, int &n) {
    ifstream in(nombre);
    if (!in) { n = 0; return nullptr; }
    n = 0; int x;
    while (in >> x) n++;
    in.clear(); in.seekg(0);
    if (n == 0) { in.close(); return nullptr; }
    int* arr = new int[n];
    int i = 0;
    while (in >> x) arr[i++] = x;
    in.close();
    return arr;
}

void mostrarArray(const int* a, int n) {
    if (n <= 0 || a == nullptr) { cout << "(vacío)\n"; return; }
    for (int i = 0; i < n; ++i) {
        if (i) cout << " ";
        cout << a[i];
    }
    cout << "\n";
}

void clasificarNumeros(const int* a, int n, int* &pares, int &np, int* &impares, int &ni) {
    np = ni = 0;
    for (int i = 0; i < n; ++i) if (a[i] % 2 == 0) np++; else ni++;
    pares = (np > 0) ? new int[np] : nullptr;
    impares = (ni > 0) ? new int[ni] : nullptr;
    int ip = 0, ii = 0;
    for (int i = 0; i < n; ++i) {
        if (a[i] % 2 == 0) pares[ip++] = a[i];
        else impares[ii++] = a[i];
    }
}

void burbuja(int* a, int n) {
    if (a == nullptr || n <= 1) return;
    for (int i = 0; i < n - 1; ++i) {
        bool interc = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (a[j] > a[j+1]) {
                int t = a[j]; a[j] = a[j+1]; a[j+1] = t;
                interc = true;
            }
        }
        if (!interc) break;
    }
}

bool guardarArchivo(const char* nombre, const int* a, int n) {
    ofstream out(nombre);
    if (!out) return false;
    for (int i = 0; i < n; ++i) out << a[i] << "\n";
    out.close();
    return true;
}

void mostrarArchivoEnPantalla(const char* nombre) {
    ifstream in(nombre);
    if (!in) { cout << "(no existe " << nombre << ")\n"; return; }
    int x; bool primero = true;
    bool any = false;
    while (in >> x) {
        if (!primero) cout << " ";
        cout << x;
        primero = false;
        any = true;
    }
    if (!any) cout << "(vacío)";
    cout << "\n";
    in.close();
}

int main() {
    const char* inFile = "datos.txt";
    const char* fileP = "pares.txt";
    const char* fileI = "impares.txt";

    int total = 0;
    int* datos = leerArchivo(inFile, total);
    if (total == 0) {
        cout << "No se encontraron numeros en '" << inFile << "'.\n";
        delete[] datos;
        return 0;
    }

    int *pares = nullptr, *impares = nullptr;
    int np = 0, ni = 0;
    bool yaClasificado = false;
    bool yaOrdenado = false;

    while (true) {
        cout << "\n--- Menu ---\n";
        cout << "1) Clasificar numeros (pares/impares)\n";
        cout << "2) Ordenar arrays (burbuja)\n";
        cout << "3) Ver resultados (memoria y archivos)\n";
        cout << "4) Ejecutar todo (clasificar, ordenar, guardar)\n";
        cout << "5) Salir\n";
        cout << "Elija una opcion: ";
        int opcion;
        if (!(cin >> opcion)) {
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Opcion invalida.\n";
            continue;
        }
        cin.ignore();

        if (opcion == 1) {
            if (yaClasificado) { delete[] pares; delete[] impares; pares = nullptr; impares = nullptr; np = ni = 0; yaClasificado = false; yaOrdenado = false; }
            clasificarNumeros(datos, total, pares, np, impares, ni);
            yaClasificado = true;
            cout << "Pares (antes): "; mostrarArray(pares, np);
            cout << "Impares (antes): "; mostrarArray(impares, ni);

        } else if (opcion == 2) {
            if (!yaClasificado) {
                cout << "Primero debe clasificar los numeros (opcion 1).\n";
            } else {
                burbuja(pares, np);
                burbuja(impares, ni);
                yaOrdenado = true;
                cout << "Ordenamiento completado.\n";
            }

        } else if (opcion == 3) {
            cout << "\nEn memoria:\n";
            if (!yaClasificado) {
                cout << "No hay clasificacion en memoria.\n";
            } else {
                cout << "Pares: "; mostrarArray(pares, np);
                cout << "Impares: "; mostrarArray(impares, ni);
            }
            cout << "\nEn archivos:\n";
            cout << fileP << ": "; mostrarArchivoEnPantalla(fileP);
            cout << fileI << ": "; mostrarArchivoEnPantalla(fileI);

        } else if (opcion == 4) {
            if (yaClasificado) { delete[] pares; delete[] impares; pares = nullptr; impares = nullptr; np = ni = 0; yaClasificado = false; yaOrdenado = false; }
            clasificarNumeros(datos, total, pares, np, impares, ni);
            yaClasificado = true;
            burbuja(pares, np);
            burbuja(impares, ni);
            yaOrdenado = true;
            bool ok1 = guardarArchivo(fileP, pares, np);
            bool ok2 = guardarArchivo(fileI, impares, ni);
            cout << "Pares (después): "; mostrarArray(pares, np);
            cout << "Impares (después): "; mostrarArray(impares, ni);
            cout << (ok1 ? string(fileP) + " guardado.\n" : string(fileP) + " error al guardar.\n");
            cout << (ok2 ? string(fileI) + " guardado.\n" : string(fileI) + " error al guardar.\n");

        } else if (opcion == 5) {
            break;

        } else {
            cout << "Opcion no valida.\n";
        }
    }

    delete[] datos;
    delete[] pares;
    delete[] impares;
    return 0;
}
