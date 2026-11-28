# Proyecto 2: Diseño de la red de fibra óptica del campus
**Integrantes:**
* David Garrido - 2310610
* Kevin Gomes   - 2310170

## Detalles Técnicos
* **Lenguaje de Programación:** C++
* **Versión / Estándar:** C++11 o superior (necesario para el uso de contenedores de la STL como `std::unordered_map`, `std::vector` y `std::queue`, así como algoritmos de ordenamiento `std::sort`)

## Instrucciones de Compilación
Para compilar el código fuente, abra la terminal en el directorio del proyecto y ejecute el siguiente comando utilizando el compilador GCC:

```bash
g++ -std=c++11 -O2 -o p2 p2.cpp
```

## Instrucciones de Ejecución
El programa está diseñado para ejecutarse mediante línea de comandos recibiendo exactamente dos parámetros obligatorios: el archivo de texto con la definición de los edificios y enlaces del campus, y el archivo de texto con las consultas (`AEM`, `RESTRINGIDO`, `RESPALDO`, `PUERTOS`, `CENTRO`).

**En sistemas Linux o macOS:**
```bash
./p2 <campus.txt> <consultas.txt>
```

**En sistemas Windows (PowerShell o Símbolo del sistema):**
```powershell
.\p2.exe <campus.txt> <consultas.txt>
```