# B+ Tree para 33 Millones de Registros (DNI)

Proyecto de implementación de un **árbol B+** en C++ para gestionar información de personas
(indexadas por DNI), con soporte para:

- Búsqueda por DNI en tiempo **O(log n)**.
- Manejo de hasta **decenas de millones de registros**.
- **Persistencia en disco** sin usar bases de datos (archivo binario propio).
- **Carga completa en memoria** al iniciar el programa.
- **Generación masiva de datos** y medición de tiempos (utilizado para benchmarks).

---

## Estructura del proyecto

- `bplustree.hpp`  
  Implementación del B+ Tree en memoria (nodos, inserción, búsqueda, borrado).

- `bplus_storage.hpp`  
  Funciones para **guardar** y **cargar** el contenido del árbol en un archivo binario (`personas.bin`).

- `datagenerator.hpp`  
  Utilidades para **generar N personas aleatorias** e insertarlas en el árbol,
  útil para probar millones de registros.

- `utils.hpp`  
  Utilidades de benchmarking (timers) para medir tiempos de inserción, búsqueda, carga, etc.

- `main.cpp`  
  Programa principal con menú de consola para interactuar con el árbol:
  insertar, buscar, eliminar, generar datos y medir tiempos.

---

## Requisitos

- Compilador C++ (recomendado: `g++` con soporte C++17 o superior).
- Sistema operativo:
  - Windows, Linux o macOS.
- Memoria suficiente si se desea probar con muchos millones de registros
  (para 33M+ registros el uso de RAM es de aproximadamente 3.5 GB).

---

## Compilación

Ejemplo con `g++`:

```bash
g++ main.cpp -std=c++17 -O2 -o bplustree
```
