#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <unordered_map>
#include <fstream>
#include <queue>
#include <limits>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

using namespace std;

const double INF = numeric_limits<double>::infinity();

class GrafoMatriz {
private:
    vector<string> dict;
    vector<vector<double>> M;
    int n;

public:
    GrafoMatriz() : n(0) {}

    void setGrafo(int new_n, double new_empty) {
        n = new_n;
        M.assign(new_n, vector<double>(new_n, new_empty));
    }

    double obtenerPeso(int u, int v) const {
        if (existeArco(u, v)) {
            return M[u][v];
        }
        return INF;
    }

    vector<vector<double>>& obtenerMatrizReferencia() {
        return M;
    }

    const vector<vector<double>>& obtenerMatrizConstReferencia() const {
        return M;
    }

    void agregarVertice(string valor_nodo) {
        dict.push_back(valor_nodo);
        n++;
        for (int i = 0; i < n - 1; ++i) {
            M[i].push_back(INF);
        }
        M.push_back(vector<double>(n, INF));
    }

    void agregarArista(int u, int v, double w) {
        if (0 <= u && u < n && 0 <= v && v < n) {
            // Si hay multi-arcos, conservamos el de menor costo para la matriz
            if (w < M[u][v]) {
                M[u][v] = w;
            }
        } else {
            cout << "Error: Indices fuera de rango\n";
        }
    }

    bool existeArco(int u, int v) const {
        if (0 <= u && u < n && 0 <= v && v < n) {
            return M[u][v] != INF;
        }
        return false;
    }

    vector<int> vecinos(int v) const {
        vector<int> res;
        if (0 <= v && v < n) {
            for (int j = 0; j < n; ++j) {
                if (M[v][j] != INF) {
                    res.push_back(j);
                }
            }
        }
        return res;
    }

    int numVertices() const {
        return n;
    }
};

class GrafoLista {
private:
    vector<string> dict;
    vector<vector<pair<int, double>>> adj;
    int n;

public:
    GrafoLista() : n(0) {}

    const vector<vector<pair<int, double>>>& obtenerListaReferencia() const {
        return adj;
    }

    void agregarVertice(string v) {
        dict.push_back(v);
        adj.push_back({});
        n++;
    }

    void agregarArista(int u, int v, double w) {
        if (0 <= u && u < n && 0 <= v && v < n) {
            adj[u].push_back({v, w});
        } else {
            cout << "Error: Indices de vertice fuera de rango\n";
        }
    }

    bool existeArco(int u, int v) const {
        if (0 <= u && u < n && 0 <= v && v < n) {
            for (const auto& arista : adj[u]) {
                if (arista.first == v) return true;
            }
        }
        return false;
    }

    vector<int> vecinos(int v) const {
        vector<int> resultado;
        if (0 <= v && v < n) {
            for (const auto& arista : adj[v]) {
                resultado.push_back(arista.first);
            }
        }
        return resultado;
    }

    int numVertices() const {
        return n;
    }
};

struct Coordenada {
    double x;
    double y;
};

struct ArcoMapa {
    int u;
    int v;
    double costo;
};

class Navegador {
private:
    GrafoMatriz matriz;
    GrafoLista lista;

    unordered_map<string, int> nombre_a_id;
    vector<string> id_a_nombre;
    vector<Coordenada> coords;
    vector<ArcoMapa> arcos; // Útil para Bellman-Ford de David

    int n, m;
    bool tiene_costos_negativos;

    // Heurística admisible: distancia euclidiana en km entre u y v
    double heuristicaEuclidiana(int u, int v) const {
        double dx = coords[u].x - coords[v].x;
        double dy = coords[u].y - coords[v].y;
        return sqrt(dx * dx + dy * dy);
    }

    // Reconstrucción e impresión estándar de rutas
    void imprimirRuta(int origen, int destino, double costo_total, const vector<int>& pred, int expandidos, bool mostrar_expandidos) const {
        vector<int> camino;
        for (int curr = destino; curr != -1; curr = pred[curr]) {
            camino.push_back(curr);
        }
        reverse(camino.begin(), camino.end());

        cout << fixed << setprecision(2);
        cout << "COSTO " << costo_total << ": ";
        for (size_t i = 0; i < camino.size(); ++i) {
            cout << id_a_nombre[camino[i]];
            if (i + 1 < camino.size()) cout << " -> ";
        }
        if (mostrar_expandidos) {
            cout << " (expandidos " << expandidos << ")";
        }
        cout << "\n";
    }

public:
    Navegador(int num_puntos, int num_arcos)
        : n(num_puntos), m(num_arcos), tiene_costos_negativos(false) {}

    void registrarPunto(const string& nombre, double x, double y) {
        int id = static_cast<int>(id_a_nombre.size());
        nombre_a_id[nombre] = id;
        id_a_nombre.push_back(nombre);
        coords.push_back({x, y});

        matriz.agregarVertice(nombre);
        lista.agregarVertice(nombre);
    }

    void registrarArco(const string& origen, const string& destino, double costo) {
        int u = nombre_a_id[origen];
        int v = nombre_a_id[destino];

        if (costo < 0.0) {
            tiene_costos_negativos = true;
        }

        matriz.agregarArista(u, v, costo);
        lista.agregarArista(u, v, costo);
        arcos.push_back({u, v, costo});
    }

    void prepararMatrizDiagonal() {
        vector<vector<double>>& M = matriz.obtenerMatrizReferencia();
        for (int i = 0; i < n; ++i) {
            if (0.0 < M[i][i]) M[i][i] = 0.0;
        }
    }

    void consultaDijkstra(const string& origen, const string& destino) const {
        if (tiene_costos_negativos) {
            cout << "ERROR: hay costos negativos; use BELLMAN\n";
            return;
        }

        int s = nombre_a_id.at(origen);
        int t = nombre_a_id.at(destino);

        const auto& adj = lista.obtenerListaReferencia();
        vector<double> dist(n, INF);
        vector<int> pred(n, -1);
        vector<bool> expandido(n, false);

        // Min-heap de pares (distancia_acumulada, nodo)
        using Estado = pair<double, int>;
        priority_queue<Estado, vector<Estado>, greater<Estado>> pq;

        dist[s] = 0.0;
        pq.push({0.0, s});

        int conteo_expandidos = 0;

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            // Si ya fue extraído antes de la cola de prioridad, ignorar entrada vieja
            if (expandido[u]) continue;

            // Primera vez que se extrae de la cola de prioridad -> cuenta como expandido
            expandido[u] = true;
            conteo_expandidos++;

            // Si extraemos el destino, la búsqueda se detiene (ya incluido en el conteo)
            if (u == t) break;

            for (const auto& arista : adj[u]) {
                int v = arista.first;
                double w = arista.second;
                if (!expandido[v] && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pred[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[t] == INF) {
            cout << "SIN CAMINO (expandidos " << conteo_expandidos << ")\n";
        } else {
            imprimirRuta(s, t, dist[t], pred, conteo_expandidos, true);
        }
    }
    
    void consultaAStar(const string& origen, const string& destino) const {
        if (tiene_costos_negativos) {
            cout << "ERROR: hay costos negativos; use BELLMAN\n";
            return;
        }

        int s = nombre_a_id.at(origen);
        int t = nombre_a_id.at(destino);

        const auto& adj = lista.obtenerListaReferencia();
        vector<double> g(n, INF);
        vector<int> pred(n, -1);
        vector<bool> expandido(n, false);

        // Min-heap de pares (f(n) = g(n) + h(n), nodo)
        using Estado = pair<double, int>;
        priority_queue<Estado, vector<Estado>, greater<Estado>> pq;

        g[s] = 0.0;
        pq.push({heuristicaEuclidiana(s, t), s});

        int conteo_expandidos = 0;

        while (!pq.empty()) {
            auto [f_actual, u] = pq.top();
            pq.pop();

            // Si ya fue extraído por primera vez antes, ignorar
            if (expandido[u]) continue;

            expandido[u] = true;
            conteo_expandidos++;

            // Se detiene al extraer el destino
            if (u == t) break;

            for (const auto& arista : adj[u]) {
                int v = arista.first;
                double w = arista.second;
                double nuevo_g = g[u] + w;

                if (!expandido[v] && nuevo_g < g[v]) {
                    g[v] = nuevo_g;
                    pred[v] = u;
                    double f_v = nuevo_g + heuristicaEuclidiana(v, t);
                    pq.push({f_v, v});
                }
            }
        }

        if (g[t] == INF) {
            cout << "SIN CAMINO (expandidos " << conteo_expandidos << ")\n";
        } else {
            imprimirRuta(s, t, g[t], pred, conteo_expandidos, true);
        }
    }

    // PARTE DAVID

    void consultaBellman(const string& origen, const string& destino) const {
        // TODO (David): Implementar Bellman-Ford usando `arcos`, `n`, `nombre_a_id`, `id_a_nombre`
        // Formato: "COSTO C: A -> ... -> B", "SIN CAMINO", o "CICLO NEGATIVO"
    }

    void consultaTabla(const vector<string>& puntos) {
        // TODO (David): Ejecutar Floyd-Warshall sobre `matriz.obtenerMatrizReferencia()` una sola vez
        // e imprimir la submatriz para `puntos` con 2 decimales o INF, o "CICLO NEGATIVO"
    }
};

// MÓDULO B: PLANIFICADOR DE ACTIVIDADES (PARTE DAVID)

class Planificador {
private:
    GrafoLista grafo_precedencia;
    // TODO (David): Estructuras para grados de entrada, niveles y mapeo de IDs

public:
    void resolver(const string& archivo_actividades) {
        // TODO (David): Leer <actividades.txt>, detectar ciclos ("CICLO: ..."),
        // calcular orden topológico lexicográficamente menor ("ORDEN: ...")
        // y partición por niveles ("NIVEL i: ...")
    }
};

int main(int argc, char* argv[]) {
    if (argc < 3) {
        cout << "Uso:\n"
             << "  ./p3 mapa <mapa.txt> <consultas.txt>\n"
             << "  ./p3 proyecto <actividades.txt>\n";
        return 1;
    }

    string modo = argv[1];

    if (modo == "mapa") {
        if (argc != 4) {
            cout << "Uso: ./p3 mapa <mapa.txt> <consultas.txt>\n";
            return 1;
        }

        ifstream archivoMapa(argv[2]);
        if (!archivoMapa.is_open()) {
            cout << "Error al abrir el archivo de mapa: " << argv[2] << "\n";
            return 1;
        }

        int n, m;
        archivoMapa >> n >> m;
        Navegador nav(n, m);

        string nombre;
        double x, y;
        for (int i = 0; i < n; ++i) {
            archivoMapa >> nombre >> x >> y;
            nav.registrarPunto(nombre, x, y);
        }

        string u, v;
        double costo;
        for (int i = 0; i < m; ++i) {
            archivoMapa >> u >> v >> costo;
            nav.registrarArco(u, v, costo);
        }
        archivoMapa.close();
        nav.prepararMatrizDiagonal();

        ifstream archivoConsultas(argv[3]);
        if (!archivoConsultas.is_open()) {
            cout << "Error al abrir el archivo de consultas: " << argv[3] << "\n";
            return 1;
        }

        string linea;
        while (getline(archivoConsultas, linea)) {
            if (linea.empty()) continue;
            stringstream ss(linea);
            string comando;
            if (!(ss >> comando)) continue;

            if (comando == "DIJKSTRA") {
                string a, b;
                ss >> a >> b;
                nav.consultaDijkstra(a, b);
            } else if (comando == "ASTAR") {
                string a, b;
                ss >> a >> b;
                nav.consultaAStar(a, b);
            } else if (comando == "BELLMAN") {
                string a, b;
                ss >> a >> b;
                nav.consultaBellman(a, b);
            } else if (comando == "TABLA") {
                vector<string> puntos;
                string p;
                while (ss >> p) {
                    puntos.push_back(p);
                }
                nav.consultaTabla(puntos);
            }
        }
        archivoConsultas.close();

    } else if (modo == "proyecto") {
        Planificador plan;
        plan.resolver(argv[2]);
    } else {
        cout << "Modo desconocido: " << modo << "\n";
        return 1;
    }

    return 0;
}