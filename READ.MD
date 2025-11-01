# Implementación de Caché LRU en C

Este proyecto es una implementación del algoritmo de reemplazo de caché **LRU (Least Recently Used)**, desarrollado como Tarea 2 para la asignatura de **Estructuras de Datos**.

* **Autor:** Matías EspinOSA
* **Asignatura:** Estructuras de Datos
* **Profesor:** Christian Vásquez

---

## 1. Descripción

Este programa simula un sistema de caché LRU en C. Utiliza una **Lista Doblemente Enlazada** para mantener el orden de prioridad (MRU a LRU) y una **Tabla Hash** (implementada como un arreglo de 26 punteros) para un acceso y actualización en tiempo constante $\mathcal{O}(1)$.

## 2. Requisitos para Compilar

Para compilar este proyecto, solo necesitas un entorno de desarrollo C estándar en un sistema tipo Unix (Linux, macOS, o WSL/MinGW en Windows).

* `gcc` (Compilador de C)
* `make` (Utilidad para automatizar la compilación)

## 3. Instrucciones de Compilación (Paso a Paso)

El proyecto incluye un `Makefile` que gestiona todo el proceso de compilación.

### Paso 1: Abrir la Terminal

Abre tu terminal.

### Paso 2: Navegar a la Carpeta del Proyecto

Usa el comando `cd` (change directory) para moverte a la carpeta donde guardaste los archivos `lru_cache.c` y `Makefile`.

```bash
# Ejemplo: si está en tu Escritorio
cd ~/Escritorio/CacheLRU_GrupoX
