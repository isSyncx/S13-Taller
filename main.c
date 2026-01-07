#include <stdio.h>
#include "funciones.h"

int main() {
    int op;

    cargarVehiculos();

    do {
        op = menu();
        switch(op) {
            case 1: registrarVehiculo(); break;
            case 2: listarInventario(); break;
            case 3: buscarVehiculo(); break;
            case 4: buscarPreferenciasPresupuesto(); break;
            case 5: registrarVenta(); break;
            case 6: eliminarVehiculo(); break;
            case 7: listarVentas(); break;
            case 8: printf("Saliendo...\n"); break;
            default: printf("Opcion invalida.\n");
        }
    } while(op != 8);

    return 0;
}
