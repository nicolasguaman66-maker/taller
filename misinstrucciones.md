# Análisis de Relaciones Funcionales - Sistema de Gestión de Inventario y Clientes (SGIC)

[cite_start]Este documento detalla el análisis de requerimientos, entidades, flujos de datos y funciones modulares necesarias para implementar el sistema SGIC en lenguaje C, asegurando la persistencia de datos en archivos[cite: 13, 14, 20].

---

## 1. Identificación de Entidades y Atributos

Para resolver el caso propuesto, se identifican tres entidades principales que deben ser modeladas mediante estructuras (`struct`) en C:

### A. Vehículo
[cite_start]Representa las unidades del inventario de la concesionaria[cite: 13].
* **ID / Código:** Único por vehículo.
* [cite_start]**Tipo:** Automóvil, Camioneta, SUV, etc[cite: 17].
* [cite_start]**Marca:** (Ej. Chevrolet)[cite: 17].
* **Modelo:** Nombre comercial.
* **Año:** Año de fabricación.
* [cite_start]**Estado:** Nuevo o Usado.
* [cite_start]**Precio:** Valor de venta[cite: 17].
* [cite_start]**Disponibilidad:** Booleano o indicador (Disponible / Vendido)[cite: 12].

### B. Cliente / Comprador
[cite_start]Representa a la persona que busca adquirir un vehículo[cite: 13].
* [cite_start]**Nombre:** (Ej. Ruben)[cite: 17].
* [cite_start]**Edad:** (Ej. 56 años)[cite: 17].
* [cite_start]**Presupuesto Máximo:** (Ej. $14,000.00)[cite: 17].
* [cite_start]**Preferencia de Tipo:** (Ej. Camioneta)[cite: 17].
* [cite_start]**Preferencia de Marca:** (Ej. Chevrolet)[cite: 17].

### C. Venta / Transacción
[cite_start]Registra la operación comercial final[cite: 18].
* **ID de Transacción:** Único.
* **ID del Vehículo:** Vinculación con el auto vendido.
* [cite_start]**Nombre del Cliente:** Datos del comprador[cite: 17].
* [cite_start]**Vendedor Asignado:** (Ej. José)[cite: 17].
* **Monto Final:** Precio de cierre de la venta.
* **Fecha:** Registro temporal del evento.

---

## 2. Mapa de Relaciones Funcionales
