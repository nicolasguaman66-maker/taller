/*
 * funciones.h
 * Cabecera para SGIC - Sistema de Gestion de Inventario y Clientes
 * Sin tildes ni enes para maxima compatibilidad en consola.
 */

#ifndef FUNCIONES_H
#define FUNCIONES_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INVENTARIO_FILE "inventario.dat"
#define CLIENTES_FILE "clientes.dat"
#define VENTAS_FILE "ventas.csv"

typedef struct {
    int id;
    char tipo[32];       
    char marca[32];
    char modelo[32];
    int ano;
    float precio;
    int km;
    char condicion[12];  
    int vendido;         
} Vehiculo;

typedef struct {
    char cedula[16];     
    char nombre[64];
    int edad;
    float presupuesto;
    char contacto[64]; 
} Cliente;

typedef struct {
    int idVenta;
    int vehiculoId;
    Cliente cliente;
    char vendedor[64];
    char fecha[20];       
    float precioVenta;
    float comision;       
    char marca[32];
    char modelo[32];
} Venta;

typedef struct {
    char nombreVendedor[64];
    float totalComision;
    int ventasRealizadas;
} ResumenComision;

/* Prototipos actualizados */
int cargarInventario(const char *ruta, Vehiculo **inventario, int *n);
int guardarInventario(const char *ruta, Vehiculo *inventario, int n);
int insertarVehiculoEnInventario(Vehiculo **inventario, int *n, Vehiculo nuevo);
void listarInventario(Vehiculo *inventario, int n);
int modificarVehiculo(Vehiculo *inventario, int n, int id);

int cargarClientes(const char *ruta, Cliente **clientes, int *nc);
int guardarClientes(const char *ruta, Cliente *clientes, int nc);
int insertarCliente(Cliente **clientes, int *nc, Cliente nuevo);
void listarClientes(Cliente *clientes, int nc);
Cliente* buscarClientePorCedula(Cliente *clientes, int nc, const char *cedula);
int modificarCliente(Cliente *clientes, int nc, const char *cedula);

int buscarVehiculosPref(Vehiculo *inventario, int n, const char *tipo, const char *marca, float maxPrecio, Vehiculo **resultados, int *r);

int registrarTransaccion(const char *rutaVentas, const Venta *v);
int generarIDVenta(const char *rutaVentas);
int realizarVenta(Vehiculo *inventario, int n, int vehiculoId, const Cliente *cliente, const char *vendedor, const char *rutaVentas);
void mostrarHistorialVentas(const char *rutaVentas);
void reporteComisionesVendedores(const char *rutaVentas);

void fechaActual(char *buf, size_t len);
int validarTexto(const char *str);
int validarEnteroPositivo(int valor);
int validarFlotantePositivo(float valor);

#endif