/*
 * main.c
 * Punto de entrada limpio para SGIC.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "funciones.h"

static void readLine(char *buf, size_t len) {
    if (fgets(buf, (int)len, stdin)) {
        size_t l = strlen(buf);
        if (l > 0 && buf[l-1] == '\n') buf[l-1] = '\0';
    } else {
        if (len > 0) buf[0] = '\0';
    }
}

int main(void) {
    Vehiculo *inventario = NULL; int n = 0;
    Cliente *clientes = NULL; int nc = 0;
    char tmp[64];
    
    cargarInventario(INVENTARIO_FILE, &inventario, &n);
    cargarClientes(CLIENTES_FILE, &clientes, &nc);

    while (1) {
        printf("\n==================================================\n");
        printf("   SGIC - CONCESIONARIA RUEDAS DE ORO             \n");
        printf("==================================================\n");
        printf("1) Registrar Cliente Nuevo (Ingreso de Cedula)\n");
        printf("2) Ver Clientes Registrados\n");
        printf("3) Modificar Datos de un Cliente\n");
        printf("4) Agregar Vehiculo o Listar Inventario\n");
        printf("5) Modificar Datos de un Vehiculo\n");
        printf("6) Buscar por Preferencias (Herramienta de Jose)\n");
        printf("7) Registrar Venta (Buscar Cliente por Cedula)\n");
        printf("8) Ver Historial de Ventas (Leer ventas.csv)\n");
        printf("9) Ver Comisiones por Trabajador (Calculo del 3%%)\n");
        printf("10) Guardar Cambios en Archivos del Sistema\n");
        printf("11) Salir del Programa\n");
        printf("Seleccione una opcion: ");
        char opc[8]; readLine(opc, sizeof(opc));
        
        if (strcmp(opc, "1") == 0) {
            Cliente nuevoC;
            printf("\n--- Formulario de Registro de Cliente ---\n");
            while (1) {
                printf("Ingrese Numero de Cedula/ID: "); readLine(nuevoC.cedula, sizeof(nuevoC.cedula));
                if (validarTexto(nuevoC.cedula)) {
                    if (buscarClientePorCedula(clientes, nc, nuevoC.cedula) != NULL) {
                        printf("Error: Esta cedula ya existe.\n\n"); continue;
                    }
                    break;
                }
            }
            printf("Ingrese Nombre del cliente: "); readLine(nuevoC.nombre, sizeof(nuevoC.nombre));
            while (1) {
                printf("Ingrese Edad: "); readLine(tmp, sizeof(tmp)); nuevoC.edad = atoi(tmp);
                if (validarEnteroPositivo(nuevoC.edad) && nuevoC.edad >= 18) break;
                printf("Error: Edad invalida o menor de edad.\n");
            }
            nuevoC.presupuesto = 0.0f;
            strcpy(nuevoC.contacto, "No Especificado");
            insertarCliente(&clientes, &nc, nuevoC);
            printf(">>> Cliente registrado en memoria. <<<\n");

        } else if (strcmp(opc, "2") == 0) {
            listarClientes(clientes, nc);

        } else if (strcmp(opc, "3") == 0) {
            char ci[16];
            printf("Ingrese la cedula del cliente a modificar: "); readLine(ci, sizeof(ci));
            if (!modificarCliente(clientes, nc, ci)) printf("[!] Error: No encontrado.\n");

        } else if (strcmp(opc, "4") == 0) {
            listarInventario(inventario, n);
            printf("\nDesea registrar un vehiculo manualmente? (s/n): ");
            char ans[8]; readLine(ans, sizeof(ans));
            if (strcmp(ans, "s") == 0 || strcmp(ans, "S") == 0) {
                Vehiculo nuevoV;
                nuevoV.id = (n == 0) ? 1 : inventario[n - 1].id + 1;
                printf("Ingrese Tipo: "); readLine(nuevoV.tipo, sizeof(nuevoV.tipo));
                printf("Ingrese Marca: "); readLine(nuevoV.marca, sizeof(nuevoV.marca));
                printf("Ingrese Modelo: "); readLine(nuevoV.modelo, sizeof(nuevoV.modelo));
                printf("Condicion ('Nuevo' o 'Usado'): "); readLine(nuevoV.condicion, sizeof(nuevoV.condicion));
                printf("Ano: "); readLine(tmp, sizeof(tmp)); nuevoV.ano = atoi(tmp);
                printf("Precio ($): "); readLine(tmp, sizeof(tmp)); nuevoV.precio = (float)atof(tmp);
                printf("Kilometraje: "); readLine(tmp, sizeof(tmp)); nuevoV.km = atoi(tmp);
                nuevoV.vendido = 0;
                insertarVehiculoEnInventario(&inventario, &n, nuevoV);
            }

        } else if (strcmp(opc, "5") == 0) {
            printf("Ingrese el ID del vehiculo: "); readLine(tmp, sizeof(tmp));
            modificarVehiculo(inventario, n, atoi(tmp));

        } else if (strcmp(opc, "6") == 0) {
            char ci[16];
            printf("Ingrese la cedula del cliente en atencion: "); readLine(ci, sizeof(ci));
            Cliente *c = buscarClientePorCedula(clientes, nc, ci);
            if (!c) { printf("[!] Registre primero al cliente.\n"); continue; }

            char tipo[32], marca[32];
            printf("Filtrar Tipo: "); readLine(tipo, sizeof(tipo));
            printf("Filtrar Marca: "); readLine(marca, sizeof(marca));
            printf("Presupuesto maximo: "); readLine(tmp, sizeof(tmp));
            c->presupuesto = (float)atof(tmp);

            Vehiculo *res = NULL; int r = 0;
            if (buscarVehiculosPref(inventario, n, tipo, marca, c->presupuesto, &res, &r) == 0) {
                for (int i = 0; i < r; ++i) {
                    printf("ID:%d | %s %s | Precio:$%.2f\n", res[i].id, res[i].marca, res[i].modelo, res[i].precio);
                }
            }
            free(res);

        } else if (strcmp(opc, "7") == 0) {
            char ci[16];
            printf("Ingrese la cedula del cliente: "); readLine(ci, sizeof(ci));
            Cliente *c = buscarClientePorCedula(clientes, nc, ci);
            if (!c) { printf("[!] El cliente no existe.\n"); continue; }

            printf("Ingrese ID del Vehiculo: "); readLine(tmp, sizeof(tmp));
            int idV = atoi(tmp);
            char vend[64]; printf("Nombre del Asesor: "); readLine(vend, sizeof(vend));

            int rc = realizarVenta(inventario, n, idV, c, vend, VENTAS_FILE);
            if (rc == 0) printf(">>> ¡Venta procesada con exito! <<<\n");
            else printf("Error al transaccionar (%d).\n", rc);

        } else if (strcmp(opc, "8") == 0) {
            mostrarHistorialVentas(VENTAS_FILE);

        } else if (strcmp(opc, "9") == 0) {
            reporteComisionesVendedores(VENTAS_FILE);

        } else if (strcmp(opc, "10") == 0) {
            if (guardarInventario(INVENTARIO_FILE, inventario, n) == 0 && guardarClientes(CLIENTES_FILE, clientes, nc) == 0) {
                printf(">>> ¡Cambios guardados con exito! <<<\n");
            }
        } else if (strcmp(opc, "11") == 0) {
            break;
        }
    }

    free(inventario); free(clientes);
    return 0;
}