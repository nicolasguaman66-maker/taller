/*
 * funciones.c
 * Implementacion corregida sin desalineacion de columnas de texto.
 */

#include "funciones.h"
#include <time.h>
#include <ctype.h>

static int iequals(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *b) {
        char ca = *a; if (ca >= 'A' && ca <= 'Z') ca = ca - 'A' + 'a';
        char cb = *b; if (cb >= 'A' && cb <= 'Z') cb = cb - 'A' + 'a';
        if (ca != cb) return 0;
        a++; b++;
    }
    return (*a == '\0' && *b == '\0');
}

int validarTexto(const char *str) {
    if (!str || strlen(str) == 0) return 0;
    size_t i = 0;
    while (str[i]) {
        if (!isspace((unsigned char)str[i])) return 1; 
        i++;
    }
    return 0; 
}

int validarEnteroPositivo(int valor) { return (valor >= 0); }
int validarFlotantePositivo(float valor) { return (valor >= 0.0f); }

void fechaActual(char *buf, size_t len) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    strftime(buf, len, "%Y-%m-%d %H:%M:%S", &tm);
}

void listarInventario(Vehiculo *inventario, int n) {
    printf("\n--- Inventario Actual (%d vehiculos) ---\n", n);
    if (n == 0) { printf("[El inventario esta vacio]\n"); return; }
    for (int i = 0; i < n; ++i) {
        Vehiculo *v = &inventario[i];
        printf("ID:%d | %s %s %s | Condicion: %s | Ano:%d | Precio:$%.2f | KM:%d | %s\n",
               v->id, v->tipo, v->marca, v->modelo, v->condicion, v->ano, v->precio, v->km,
               v->vendido ? "VENDIDO" : "DISPONIBLE");
    }
}

int cargarInventario(const char *ruta, Vehiculo **inventario, int *n) {
    FILE *f = fopen(ruta, "rb");
    if (!f) { *n = 0; *inventario = NULL; return 0; }
    fseek(f, 0, SEEK_END); long sz = ftell(f);
    if (sz <= 0) { fclose(f); *n = 0; *inventario = NULL; return 0; }
    int count = (int)(sz / sizeof(Vehiculo)); rewind(f);
    *inventario = (Vehiculo*)malloc(sizeof(Vehiculo) * count);
    if (!*inventario) { fclose(f); return -1; }
    size_t r = fread(*inventario, sizeof(Vehiculo), count, f); (void)r; fclose(f);
    *n = count; return 0;
}

int guardarInventario(const char *ruta, Vehiculo *inventario, int n) {
    FILE *f = fopen(ruta, "wb"); if (!f) return -1;
    if (n > 0 && inventario != NULL) {
        size_t w = fwrite(inventario, sizeof(Vehiculo), n, f); (void)w;
    }
    fclose(f); return 0;
}

int insertarVehiculoEnInventario(Vehiculo **inventario, int *n, Vehiculo nuevo) {
    Vehiculo *tmp = (Vehiculo*)realloc(*inventario, sizeof(Vehiculo) * (*n + 1));
    if (!tmp) return -1; *inventario = tmp; (*inventario)[*n] = nuevo; (*n)++; return 0;
}

int modificarVehiculo(Vehiculo *inventario, int n, int id) {
    for (int i = 0; i < n; ++i) {
 
        if (inventario[i].id == id) {
            char buf[64];
            printf("\n--- Modificando Vehiculo ID: %d ---\n", id);
            printf("Nuevo precio (Actual: $%.2f): ", inventario[i].precio);
            if (fgets(buf, sizeof(buf), stdin)) {
                float np = (float)atof(buf);
                if (validarFlotantePositivo(np) && np > 0) inventario[i].precio = np;
            }
            printf("Nuevo Kilometraje (Actual: %d KM): ", inventario[i].km);
            if (fgets(buf, sizeof(buf), stdin)) {
                int nkm = atoi(buf);
                if (validarEnteroPositivo(nkm)) inventario[i].km = nkm;
            }
            return 1;
        }
    }
    return 0;
}

void listarClientes(Cliente *clientes, int nc) {
    printf("\n--- Listado de Clientes Registrados (%d) ---\n", nc);
    if (nc == 0) { printf("[No hay clientes en el sistema]\n"); return; }
    for (int i = 0; i < nc; ++i) {
        printf("Cedula: %s | Nombre: %s | Edad: %d | Presupuesto Max Busqueda: $%.2f\n",
               clientes[i].cedula, clientes[i].nombre, clientes[i].edad, clientes[i].presupuesto);
    }
}

int cargarClientes(const char *ruta, Cliente **clientes, int *nc) {
    FILE *f = fopen(ruta, "rb");
    if (!f) { *nc = 0; *clientes = NULL; return 0; }
    fseek(f, 0, SEEK_END); long sz = ftell(f);
    if (sz <= 0) { fclose(f); *nc = 0; *clientes = NULL; return 0; }
    int count = (int)(sz / sizeof(Cliente)); rewind(f);
    *clientes = (Cliente*)malloc(sizeof(Cliente) * count);
    if (!*clientes) { fclose(f); return -1; }
    size_t r = fread(*clientes, sizeof(Cliente), count, f); (void)r; fclose(f);
    *nc = count; return 0;
}

int guardarClientes(const char *ruta, Cliente *clientes, int nc) {
    FILE *f = fopen(ruta, "wb"); if (!f) return -1;
    if (nc > 0 && clientes != NULL) {
        size_t w = fwrite(clientes, sizeof(Cliente), nc, f); (void)w;
    }
    fclose(f); return 0;
}

int insertarCliente(Cliente **clientes, int *nc, Cliente nuevo) {
    Cliente *tmp = (Cliente*)realloc(*clientes, sizeof(Cliente) * (*nc + 1));
    if (!tmp) return -1; *clientes = tmp; (*clientes)[*nc] = nuevo; (*nc)++; return 0;
}

Cliente* buscarClientePorCedula(Cliente *clientes, int nc, const char *cedula) {
    for (int i = 0; i < nc; ++i) {
        if (strcmp(clientes[i].cedula, cedula) == 0) return &clientes[i];
    }
    return NULL;
}

int modificarCliente(Cliente *clientes, int nc, const char *cedula) {
    Cliente *c = buscarClientePorCedula(clientes, nc, cedula);
    if (c != NULL) {
        char buf[64];
        printf("\n--- Modificando Cliente C.I.: %s ---\n", cedula);
        printf("Nuevo Nombre (Actual: %s) [Enter para mantener]: ", c->nombre);
        if (fgets(buf, sizeof(buf), stdin) && buf[0] != '\n') {
            buf[strcspn(buf, "\n")] = '\0';
            if (validarTexto(buf)) strcpy(c->nombre, buf);
        }
        printf("Nueva Edad (Actual: %d) [0 para mantener]: ", c->edad);
        if (fgets(buf, sizeof(buf), stdin)) {
            int ne = atoi(buf);
            if (ne >= 18) c->edad = ne;
        }
        return 1;
    }
    return 0;
}

int buscarVehiculosPref(Vehiculo *inventario, int n, const char *tipo, const char *marca, float maxPrecio, Vehiculo **resultados, int *r) {
    *r = 0; *resultados = NULL;
    for (int i = 0; i < n; ++i) {
        Vehiculo *v = &inventario[i];
        if (v->vendido) continue; 
        if (tipo && strlen(tipo) > 0 && !iequals(v->tipo, tipo)) continue;
        if (marca && strlen(marca) > 0 && !iequals(v->marca, marca)) continue;
        if (maxPrecio > 0.0f && v->precio > maxPrecio) continue;
        
        Vehiculo *tmp = (Vehiculo*)realloc(*resultados, sizeof(Vehiculo) * (*r + 1));
        if (!tmp) { free(*resultados); *resultados = NULL; *r = 0; return -1; }
        *resultados = tmp; (*resultados)[*r] = *v; (*r)++;
    }
    return 0;
}

int registrarTransaccion(const char *rutaVentas, const Venta *v) {
    int needHeader = 0; 
    FILE *fcheck = fopen(rutaVentas, "r");
    if (!fcheck) needHeader = 1; else fclose(fcheck);
    
    FILE *f = fopen(rutaVentas, "a"); 
    if (!f) return -1;
    
    if (needHeader) {
        fprintf(f, "idVenta,vehiculoId,marca,modelo,precioVenta,comision,cedulaCliente,clienteNombre,vendedor,fecha\n");
    }
    fprintf(f, "%d,%d,%s,%s,%.2f,%.2f,%s,%s,%s,%s\n",
            v->idVenta, v->vehiculoId, v->marca, v->modelo, v->precioVenta, v->comision,
            v->cliente.cedula, v->cliente.nombre, v->vendedor, v->fecha);
            
    fflush(f); fclose(f); 
    return 0;
}

int generarIDVenta(const char *rutaVentas) {
    FILE *f = fopen(rutaVentas, "r"); if (!f) return 1; 
    char buf[512]; int lastId = 0;
    while (fgets(buf, sizeof(buf), f)) {
        char *p = strtok(buf, ","); if (!p) continue;
        int id = atoi(p); if (id > 0) lastId = id;
    }
    fclose(f); return lastId + 1;
}

int realizarVenta(Vehiculo *inventario, int n, int vehiculoId, const Cliente *cliente, const char *vendedor, const char *rutaVentas) {
    int idx = -1;
    for (int i = 0; i < n; ++i) if (inventario[i].id == vehiculoId) { idx = i; break; }
    if (idx == -1) return -1; 
    Vehiculo *v = &inventario[idx];
    if (v->vendido) return -2; 
    if (cliente->presupuesto > 0.0f && v->precio > cliente->presupuesto) return -3; 

    v->vendido = 1;
    guardarInventario(INVENTARIO_FILE, inventario, n); 

    Venta venta;
    venta.idVenta = generarIDVenta(rutaVentas);
    venta.vehiculoId = v->id;
    venta.cliente = *cliente;
    strcpy(venta.vendedor, vendedor);
    fechaActual(venta.fecha, sizeof(venta.fecha));
    venta.precioVenta = v->precio;
    venta.comision = v->precio * 0.03f; 
    strcpy(venta.marca, v->marca);
    strcpy(venta.modelo, v->modelo);

    if (registrarTransaccion(rutaVentas, &venta) != 0) return -5;
    return 0; 
}

void mostrarHistorialVentas(const char *rutaVentas) {
    FILE *f = fopen(rutaVentas, "r");
    if (!f) {
        printf("\n======================================================================================================\n");
        printf("                               HISTORIAL DE VENTAS REGISTRADAS                                \n");
        printf("======================================================================================================\n");
        printf("\n   [!] No hay transacciones guardadas. El historial se encuentra vacio.\n\n");
        printf("======================================================================================================\n");
        return;
    }

    char linea[512];
    if (!fgets(linea, sizeof(linea), f)) {
        printf("\n   [!] Historial vacio.\n");
        fclose(f); return;
    }

    printf("\n==================================================================================================================\n");
    printf("                                         HISTORIAL DE VENTAS REGISTRADAS                                \n");
    printf("==================================================================================================================\n");
    printf("%-8s | %-7s | %-18s | %-12s | %-12s | %-15s | %-12s | %-19s\n", 
           "ID Venta", "ID Auto", "Vehiculo", "Precio ($)", "Comis. (3%)", "Ced. Cliente", "Vendedor", "Fecha");
    printf("------------------------------------------------------------------------------------------------------------------\n");

    while (fgets(linea, sizeof(linea), f)) {
        linea[strcspn(linea, "\n")] = '\0';
        
        /* Contamos las comas de la linea para identificar si es un registro corrupto antiguo o nuevo */
        int comas = 0;
        for (int i = 0; linea[i] != '\0'; i++) if (linea[i] == ',') comas++;

        char tokens[12][64];
        int t_idx = 0;
        char *token = strtok(linea, ",");
        while (token && t_idx < 12) {
            strcpy(tokens[t_idx++], token);
            token = strtok(NULL, ",");
        }

        if (t_idx < 7) continue;

        int idVenta = atoi(tokens[0]);
        int vehiculoId = atoi(tokens[1]);
        char marca[32], modelo[32], vehiculoCompleto[64];
        strcpy(marca, tokens[2]);
        strcpy(modelo, tokens[3]);
        sprintf(vehiculoCompleto, "%s %s", marca, modelo);
        
        float precioVenta = (float)atof(tokens[4]);
        float comision = 0.0f;
        char cedulaCliente[16] = "N/A";
        char vendedor[64] = "Desconocido";
        char fecha[20] = "No definida";

        /* Si el registro tiene la estructura corregida completa (9 comas = 10 campos) */
        if (comas == 9) {
            comision = (float)atof(tokens[5]);
            strcpy(cedulaCliente, tokens[6]);
            strcpy(vendedor, tokens[8]);
            strcpy(fecha, tokens[9]);
        } else {
            /* Recuperacion automatica adaptativa para registros viejos desalineados */
            comision = precioVenta * 0.03f; 
            strcpy(cedulaCliente, tokens[5]);
            strcpy(vendedor, tokens[6]);
            if (t_idx > 7) strcpy(fecha, tokens[7]);
        }

        printf("%-8d | %-7d | %-18s | %-12.2f | %-12.2f | %-15s | %-12s | %-19s\n",
               idVenta, vehiculoId, vehiculoCompleto, precioVenta, comision, cedulaCliente, vendedor, fecha);
    }
    printf("==================================================================================================================\n");
    fclose(f);
}

void reporteComisionesVendedores(const char *rutaVentas) {
    FILE *f = fopen(rutaVentas, "r");
    printf("\n====================================================================\n");
    printf("                  REPORTE GLOBAL DE COMISIONES (3%%)                 \n");
    printf("====================================================================\n");
    
    if (!f) {
        printf("\n   [!] El archivo de ventas no existe. No hay transacciones.\n\n");
        return;
    }

    char linea[512];
    if (!fgets(linea, sizeof(linea), f)) {
        fclose(f); return;
    }

    ResumenComision *lista = NULL;
    int numVendedores = 0;

    while (fgets(linea, sizeof(linea), f)) {
        linea[strcspn(linea, "\n")] = '\0';
        int comas = 0;
        for (int i = 0; linea[i] != '\0'; i++) if (linea[i] == ',') comas++;

        char tokens[12][64];
        int t_idx = 0;
        char *token = strtok(linea, ",");
        while (token && t_idx < 12) {
            strcpy(tokens[t_idx++], token);
            token = strtok(NULL, ",");
        }

        if (t_idx < 7) continue;

        float precioVenta = (float)atof(tokens[4]);
        float comisionVenta = 0.0f;
        char nombreVend[64];

        if (comas == 9) {
            comisionVenta = (float)atof(tokens[5]);
            strcpy(nombreVend, tokens[8]);
        } else {
            comisionVenta = precioVenta * 0.03f;
            strcpy(nombreVend, tokens[6]);
        }

        int encontrado = -1;
        for (int i = 0; i < numVendedores; ++i) {
            if (strcmp(lista[i].nombreVendedor, nombreVend) == 0) {
                encontrado = i;
                break;
            }
        }

        if (encontrado != -1) {
            lista[encontrado].totalComision += comisionVenta;
            lista[encontrado].ventasRealizadas++;
        } else {
            ResumenComision *tmp = (ResumenComision*)realloc(lista, sizeof(ResumenComision) * (numVendedores + 1));
            if (tmp) {
                lista = tmp;
                strcpy(lista[numVendedores].nombreVendedor, nombreVend);
                lista[numVendedores].totalComision = comisionVenta;
                lista[numVendedores].ventasRealizadas = 1;
                numVendedores++;
            }
        }
    }
    fclose(f);

    if (numVendedores == 0) {
        printf("\n   [!] No hay datos para procesar.\n\n");
    } else {
        printf("%-25s | %-18s | %-15s\n", "Nombre del Trabajador", "Ventas Concluidas", "Total Comisiones ($)");
        printf("--------------------------------------------------------------------\n");
        for (int i = 0; i < numVendedores; ++i) {
            printf("%-25s | %-18d | $%-15.2f\n", lista[i].nombreVendedor, lista[i].ventasRealizadas, lista[i].totalComision);
        }
    }
    printf("====================================================================\n");
    free(lista);
}