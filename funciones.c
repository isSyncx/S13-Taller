#include <stdio.h>
#include <string.h>
#include "funciones.h"

/* ===== INVENTARIO EN MEMORIA ===== */
Vehiculo vehiculos[MAX];
int totalVeh = 0;

/* ===== MENU ===== */
int menu() {
    int op;
    printf("\n===== CONCESIONARIA RUEDAS DE ORO =====\n");
    printf("1 Registrar vehiculo\n");
    printf("2 Listar inventario\n");
    printf("3 Buscar vehiculo (ID / Marca / Modelo)\n");
    printf("4 Buscar por preferencias y presupuesto\n");
    printf("5 Registrar venta (factura)\n");
    printf("6 Eliminar vehiculo\n");
    printf("7 Listar ventas\n");
    printf("8 Salir\n");
    printf("Seleccione: ");
    scanf("%d", &op);
    limpiarBuffer();
    return op;
}

/* ===== LIMPIAR BUFFER ===== */
void limpiarBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* ===== ARCHIVOS VEHICULOS ===== */
void cargarVehiculos() {
    FILE *f = fopen("vehiculos.dat", "rb");
    if (f == NULL) {
        totalVeh = 0;
        return;
    }
    totalVeh = fread(vehiculos, sizeof(Vehiculo), MAX, f);
    fclose(f);
}

void guardarVehiculos() {
    FILE *f = fopen("vehiculos.dat", "wb");
    if (f == NULL) {
        printf("Error al guardar vehiculos\n");
        return;
    }
    fwrite(vehiculos, sizeof(Vehiculo), totalVeh, f);
    fclose(f);
}

int existeID(int id) {
    int i;
    for (i = 0; i < totalVeh; i++) {
        if (vehiculos[i].id == id)
            return 1;
    }
    return 0;
}

/* ===== REGISTRAR VEHICULO ===== */
void registrarVehiculo() {
    Vehiculo v;

    if (totalVeh >= MAX) {
        printf("Inventario lleno\n");
        return;
    }

    printf("ID: ");
    scanf("%d", &v.id);
    limpiarBuffer();

    if (existeID(v.id)) {
        printf("Ese ID ya existe\n");
        return;
    }

    printf("Marca (sin espacios): ");
    scanf("%19s", v.marca);
    limpiarBuffer();

    printf("Modelo (sin espacios): ");
    scanf("%19s", v.modelo);
    limpiarBuffer();

    printf("Tipo (suv/sedan/coupe/etc): ");
    scanf("%19s", v.tipo);
    limpiarBuffer();

    printf("A%co: ", 164);
    scanf("%d", &v.anio);
    limpiarBuffer();

    printf("Precio: ");
    scanf("%f", &v.precio);
    limpiarBuffer();

    v.disponible = 1;
    vehiculos[totalVeh] = v;
    totalVeh++;

    guardarVehiculos();
    printf("Vehiculo registrado correctamente\n");
}

/* ===== LISTAR INVENTARIO ===== */
void listarInventario() {
    int i;

    if (totalVeh == 0) {
        printf("Inventario vacio\n");
        return;
    }

    printf("\nID   Marca       Modelo      Tipo        A%co   Precio       Estado\n", 164);

    for (i = 0; i < totalVeh; i++) {
        printf("%-4d %-11s %-11s %-11s %-6d %-11.2f %s\n",
            vehiculos[i].id,
            vehiculos[i].marca,
            vehiculos[i].modelo,
            vehiculos[i].tipo,
            vehiculos[i].anio,
            vehiculos[i].precio,
            vehiculos[i].disponible ? "Disponible" : "Vendido"
        );
    }
}

/* ===== BUSCAR VEHICULO ===== */
void buscarVehiculo() {
    int op, id, i, encontrado = 0;
    char texto[20];

    printf("\nBuscar por:\n");
    printf("1 ID\n");
    printf("2 Marca\n");
    printf("3 Modelo\n");
    printf("Seleccione: ");
    scanf("%d", &op);
    limpiarBuffer();

    if (op == 1) {
        printf("Ingrese ID: ");
        scanf("%d", &id);
        limpiarBuffer();

        for (i = 0; i < totalVeh; i++) {
            if (vehiculos[i].id == id) {
                printf("\nID: %d\n", vehiculos[i].id);
                printf("Marca: %s\n", vehiculos[i].marca);
                printf("Modelo: %s\n", vehiculos[i].modelo);
                printf("Tipo: %s\n", vehiculos[i].tipo);
                printf("A%co: %d\n", 164, vehiculos[i].anio);
                printf("Precio: %.2f\n", vehiculos[i].precio);
                printf("Estado: %s\n",
                       vehiculos[i].disponible ? "Disponible" : "Vendido");
                encontrado = 1;
                break;
            }
        }
    } 
    else if (op == 2) {
        printf("Ingrese marca: ");
        scanf("%19s", texto);
        limpiarBuffer();

        printf("\nResultados:\n");
        printf("ID   Marca       Modelo      Tipo        A%co   Precio       Estado\n", 164);

        for (i = 0; i < totalVeh; i++) {
            if (strcmp(vehiculos[i].marca, texto) == 0) {
                printf("%-4d %-11s %-11s %-11s %-6d %-11.2f %s\n",
                    vehiculos[i].id,
                    vehiculos[i].marca,
                    vehiculos[i].modelo,
                    vehiculos[i].tipo,
                    vehiculos[i].anio,
                    vehiculos[i].precio,
                    vehiculos[i].disponible ? "Disponible" : "Vendido"
                );
                encontrado = 1;
            }
        }
    } 
    else if (op == 3) {
        printf("Ingrese modelo: ");
        scanf("%19s", texto);
        limpiarBuffer();

        printf("\nResultados:\n");
        printf("ID   Marca       Modelo      Tipo        A%co   Precio       Estado\n", 164);

        for (i = 0; i < totalVeh; i++) {
            if (strcmp(vehiculos[i].modelo, texto) == 0) {
                printf("%-4d %-11s %-11s %-11s %-6d %-11.2f %s\n",
                    vehiculos[i].id,
                    vehiculos[i].marca,
                    vehiculos[i].modelo,
                    vehiculos[i].tipo,
                    vehiculos[i].anio,
                    vehiculos[i].precio,
                    vehiculos[i].disponible ? "Disponible" : "Vendido"
                );
                encontrado = 1;
            }
        }
    } 
    else {
        printf("Opcion invalida\n");
        return;
    }

    if (!encontrado)
        printf("No se encontraron resultados\n");
}

/* ===== PREFERENCIAS Y PRESUPUESTO ===== */
void buscarPreferenciasPresupuesto() {
    char tipo[20];
    float maxPrecio;
    int i, encontrado = 0;

    printf("Tipo: ");
    scanf("%19s", tipo);
    limpiarBuffer();

    printf("Presupuesto maximo: ");
    scanf("%f", &maxPrecio);
    limpiarBuffer();

    printf("\nResultados disponibles:\n");
    printf("ID   Marca       Modelo      Tipo        A%co   Precio       Estado\n", 164);

    for (i = 0; i < totalVeh; i++) {
        if (vehiculos[i].disponible == 1 &&
            strcmp(vehiculos[i].tipo, tipo) == 0 &&
            vehiculos[i].precio <= maxPrecio) {

            printf("%-4d %-11s %-11s %-11s %-6d %-11.2f Disponible\n",
                vehiculos[i].id,
                vehiculos[i].marca,
                vehiculos[i].modelo,
                vehiculos[i].tipo,
                vehiculos[i].anio,
                vehiculos[i].precio
            );
            encontrado = 1;
        }
    }

    if (!encontrado)
        printf("No hay vehiculos que cumplan el criterio\n");
}

/* ===== GUARDAR VENTA ===== */
void guardarVenta(Venta v) {
    FILE *f = fopen("ventas.dat", "ab");
    if (f == NULL) {
        printf("Error al guardar venta\n");
        return;
    }
    fwrite(&v, sizeof(Venta), 1, f);
    fclose(f);
}

/* ===== REGISTRAR VENTA ===== */
void registrarVenta() {
    int id, i;
    Venta v;

    printf("ID del vehiculo: ");
    scanf("%d", &id);
    limpiarBuffer();

    for (i = 0; i < totalVeh; i++) {
        if (vehiculos[i].id == id) {

            if (vehiculos[i].disponible == 0) {
                printf("Vehiculo ya vendido\n");
                return;
            }

            printf("Cliente: ");
            scanf("%29s", v.cliente);
            limpiarBuffer();

            printf("ID de venta: ");
            scanf("%d", &v.idVenta);
            limpiarBuffer();

            v.idVehiculo = vehiculos[i].id;
            v.total = vehiculos[i].precio;

            vehiculos[i].disponible = 0;

            guardarVenta(v);
            guardarVehiculos();

            printf("Factura guardada correctamente\n");
            return;
        }
    }

    printf("Vehiculo no encontrado\n");
}

/* ===== LISTAR VENTAS ===== */
void listarVentas() {
    FILE *f = fopen("ventas.dat", "rb");
    Venta v;

    if (f == NULL) {
        printf("No hay ventas registradas\n");
        return;
    }

    printf("\nIDVenta  Cliente                       IDVehiculo  Total\n");

    while (fread(&v, sizeof(Venta), 1, f) == 1) {
        printf("%-7d %-30s %-10d %.2f\n",
            v.idVenta,
            v.cliente,
            v.idVehiculo,
            v.total
        );
    }

    fclose(f);
}

/* ===== ELIMINAR VEHICULO ===== */
void eliminarVehiculo() {
    int id, i, j;

    printf("Ingrese ID a eliminar: ");
    scanf("%d", &id);
    limpiarBuffer();

    for (i = 0; i < totalVeh; i++) {
        if (vehiculos[i].id == id) {
            for (j = i; j < totalVeh - 1; j++) {
                vehiculos[j] = vehiculos[j + 1];
            }
            totalVeh--;
            guardarVehiculos();
            printf("Vehiculo eliminado\n");
            return;
        }
    }

    printf("Vehiculo no encontrado\n");
}
