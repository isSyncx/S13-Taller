#ifndef FUNCIONES_H
#define FUNCIONES_H

#define MAX 200

typedef struct {
    int id;
    char marca[20];
    char modelo[20];
    char tipo[20];
    int anio;
    float precio;
    int disponible; 
} Vehiculo;

typedef struct {
    int idVenta;
    int idVehiculo;
    char cliente[30];
    float total;
} Venta;

/* ===== MENU ===== */
int menu();
void limpiarBuffer();

/* ===== VEHICULOS (ARCHIVO) ===== */
void cargarVehiculos();
void guardarVehiculos();
int existeID(int id);

void registrarVehiculo();
void listarInventario();
void buscarVehiculo();
void buscarPreferenciasPresupuesto();
void eliminarVehiculo();

/* ===== VENTAS (FACTURA) ===== */
void registrarVenta();
void guardarVenta(Venta v);
void listarVentas();

#endif
