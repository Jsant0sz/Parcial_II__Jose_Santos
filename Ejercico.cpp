#include <iostream>
#include <fstream>
#include <string>
using namespace std;

double calcularSubtotal(int cantidad, double precio) {
    double resultado;
    resultado = cantidad * precio;
    return resultado;
}

double calcularDescuento(double subtotal, int tipoPago) {
    double descuento;
    descuento = 0;

    if (subtotal >= 500) {
        descuento = descuento + (subtotal * 0.05);
    }

    if (tipoPago == 1 && subtotal >= 300) {
        descuento = descuento + (subtotal * 0.02);
    }
    return descuento;
}

double calcularTotalFinal(double subtotal, double descuento) {
    double total;
    total = subtotal - descuento;
    return total;
}

void registrarVenta() {
    string nombreCliente;
    string nombreProducto;
    string textoPago;
    int cantidad;
    double precio;
    int tipoPago;
    double subtotal;
    double descuento;
    double total;


    ofstream archivo;
    archivo.open("ventas.txt", ios::app);

    cout << "--- REGISTRAR VENTA ---" << endl;
    cin.ignore();

    cout << "Nombre del cliente: ";
    getline(cin, nombreCliente);

    cout << "Nombre del producto: ";
    getline(cin, nombreProducto);

    do {
        cout << "Cantidad: ";
        cin >> cantidad;
        if (cantidad <= 0) {
            cout << "Error, La cantidad debe ser mayor a 0." << endl;
        }
    } while (cantidad <= 0);

    do {
        cout << "Precio Unitario: Q";
        cin >> precio;
        if (precio <= 0) {
            cout << "Error, el precio debe ser mayor a 0." << endl;
        }
    } while (precio <= 0);

    do {
        cout << "Tipo de pago (1=Efectivo, 2=Tarjeta, 3=Transferencia): ";
        cin >> tipoPago;
        if (tipoPago < 1 || tipoPago > 3) {
            cout << "Opcion invalida." << endl;
            continue;
        }
        break;
    } while (true);
    subtotal = calcularSubtotal(cantidad, precio);
    descuento = calcularDescuento(subtotal, tipoPago);
    total = calcularTotalFinal(subtotal, descuento);

    if (tipoPago == 1) textoPago = "Efectivo";
    if (tipoPago == 2) textoPago = "Tarjeta";
    if (tipoPago == 3) textoPago = "Transferencia";

    archivo << nombreCliente << "," << nombreProducto << "," << cantidad << ","
    << precio << "," << subtotal << "," << descuento << "," << total << ","
    << textoPago << endl;

    archivo.close();
    cout << "Venta registrada. Total: Q " << total << endl;
}

void mostrarReporteGeneral() {
    ifstream archivo;
    archivo.open("ventas.txt");

    string Cliente, Producto, totalPago;
    string Cantida, Precio, sumaSub, sumaDescuento, sumTotal;

    int contadorVentas;
    contadorVentas = 0;
    double sumaTotal;
    sumaTotal = 0;
    int cEfectivo;
    cEfectivo = 0;
    int cTarjeta;
    cTarjeta = 0;
    int cTransferencia;
    cTransferencia = 0;
    int cDescuentos;
    cDescuentos = 0;

    while (getline(archivo, Cliente, ',')) {
        getline(archivo, Producto, ',');
        getline(archivo, Cantida, ',');
        getline(archivo, Precio, ',');
        getline(archivo, sumaSub, ',');
        getline(archivo, sumaDescuento, ',');
        getline(archivo, sumTotal, ',');
        getline(archivo, totalPago);

        contadorVentas = contadorVentas + 1;
        sumaTotal = sumaTotal + stod(sumTotal);

        if (totalPago == "Efectivo") cEfectivo++;
        if (totalPago == "Tarjeta") cTarjeta++;
        if (totalPago == "Transferencia") cTransferencia++;
    }
    archivo.close();

    cout << "" << endl;
    cout << "" << endl;
    cout << "--- REPORTE GENERAL ---" << endl;
    cout << "Total de ventas: " << contadorVentas << endl;
    cout << "Suma total vendida: Q" << sumaTotal << endl;
    if (contadorVentas > 0) {
        cout << "Promedio de venta: Q" << (sumaTotal / contadorVentas) << endl;
    }
    cout << "Ventas en Efectivo: " << cEfectivo << endl;
    cout << "Ventas en Tarjeta: " << cTarjeta << endl;
    cout << "Ventas en Transferencia: " << cTransferencia << endl;
    cout << "Ventas con descuento: " << cDescuentos << endl;
}

void buscarPorMonto() {
    double montoBusqueda;
    ifstream archivo;
    archivo.open("ventas.txt");
    string linea;
    string Cliente, Producto, sCant, Precio, sSub, sDesc, sTot, tPago;

    cout << "Mostrar ventas mayores o iguales a Q: ";
    cin >> montoBusqueda;

    cout << "--- RESULTADOS ---" << endl;
    while (getline(archivo, Cliente, ',')) {
        getline(archivo, Producto, ',');
        getline(archivo, sCant, ',');
        getline(archivo, Precio, ',');
        getline(archivo, sSub, ',');
        getline(archivo, sDesc, ',');
        getline(archivo, sTot, ',');
        getline(archivo, tPago);

        if (stod(sTot) >= montoBusqueda) {
            cout << "Cliente: " << Cliente << " | Total: Q" << sTot << " (" << tPago << ")" << endl;
        }
    }
    archivo.close();
}

void mostrarTodasLasVentas() {
    string linea;
    ifstream archivo;
    archivo.open("ventas.txt");
    cout << "" << endl;
    cout << "" << endl;
    cout << "--- TODAS LAS VENTAS ---" << endl;
    while (getline(archivo, linea)) {
        cout << linea << endl;
    }
    archivo.close();
}

void mostrarMenu() {
    cout << "" << endl;
    cout << "" << endl;
    cout << "---------- MENU SISTEMA DE VENTAS ----------" << endl;
    cout << "1. Registrar una venta" << endl;
    cout << "2. Mostrar todas las ventas" << endl;
    cout << "3. Generar reporte general" << endl;
    cout << "4. Buscar ventas por monto" << endl;
    cout << "5. Salir" << endl;
    cout << "Elija una opcion: ";
}

int main() {
    int opcion;

    do {
        mostrarMenu();
        cin >> opcion;

        switch (opcion) {
            case 1:
                registrarVenta();
                break;
            case 2:
                mostrarTodasLasVentas();
                break;
            case 3:
                mostrarReporteGeneral();
                break;
            case 4:
                buscarPorMonto();
                break;
            case 5:
                cout << "Saliendo del sistema..." << endl;
                cout << "Desarrollado por: Jose Andres Santos Mota " << endl;
                break;
            default:
                cout << "Opcion no valida." << endl;
                break;
        }
    } while (opcion != 5);

    return 0;
}