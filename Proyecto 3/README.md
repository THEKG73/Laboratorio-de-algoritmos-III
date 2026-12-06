# Proyecto 3: Navegador urbano y planificador de actividades

**Asignatura:** CI-2693 — Laboratorio de Algoritmos III (Sep-Dic 2026)  
**Integrantes:**
* David Garrido - 2310610
* Kevin Gomes - 2310170

---

## Detalles Técnicos
* **Lenguaje de Programación:** C++
* **Versión / Estándar:** C++17 o superior (requerido para desempaquetado estructurado `auto [d, u]`, contenedores estándar `std::vector`, `std::unordered_map`, `std::priority_queue`, y funciones matemáticas `std::sqrt`).
* **Restricciones:** Implementación propia de las estructuras de grafos (`GrafoLista` y `GrafoMatriz`) y de todos los algoritmos de caminos mínimos y ordenamiento topológico, sin bibliotecas externas de grafos.

---

## Instrucciones de Compilación
Desde una terminal ubicada en la carpeta raíz del proyecto, compile el código fuente con `g++` habilitando optimización `-O2`:

```bash
g++ -std=c++17 -O2 -o p3 p3.cpp
```

---

## Instrucciones de Ejecución

### Módulo A: Navegador Urbano (`mapa`)
Calcula rutas óptimas y matrices de distancia mínima (`DIJKSTRA`, `ASTAR`, `BELLMAN`, `TABLA`) a partir de un archivo de mapa y un archivo de consultas:

**En Linux / macOS:**
```bash
./p3 mapa <mapa.txt> <consultas.txt>
```

**En Windows (PowerShell o CMD):**
```powershell
.\p3.exe mapa <mapa.txt> <consultas.txt>
```

### Módulo B: Planificador de Actividades (`proyecto`)
Construye el grafo de precedencias, detecta ciclos y genera el orden topológico lexicográficamente menor junto con la partición por niveles:

**En Linux / macOS:**
```bash
./p3 proyecto <actividades.txt>
```

**En Windows (PowerShell o CMD):**
```powershell
.\p3.exe proyecto <actividades.txt>
```