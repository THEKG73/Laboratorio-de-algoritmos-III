#include <iostream>
#include <vector>
#include <string>
#include <utility>
#include <unordered_map>
#include <fstream>
#include <queue>
#include <limits>
#include <set>
#include <algorithm>

using namespace std;

const int INF = numeric_limits<int>::max();

class GrafoLista {
private:
    //Diccionario para los vértices
    vector<string> dict;

    //Lista de adyacencias: para cada vértice i, almacena pares (destino_x, peso_y)
    vector<vector<pair<int, int>>> adj;

    int n; //Número de vértices (orden del grafo)

public:
    GrafoLista() : n(0) {}
    
    /*MODIFICACIÓN DE LA IMPLEMENTACIÓN ORIGINAL:
      Agregamos este método para obtener la referencia de la lista de adyacencia y operar en la clase RedCampus
      más rápido
    */
    const vector<vector<pair<int, int>>>& obtenerListaReferencia() const {
        return adj;
    }

    //Agrega un vértice al grafo registrándolo en el diccionario
    void agregarVertice(string v) {
        dict.push_back(v);
        adj.push_back({}); //Inicializa la lista de adyacentes vacía para este nuevo vértice
        n++;
    }

    //Agrega la arista (u, v) con peso w usando los índices dados
    void agregarArista(int u, int v, int w) {
        if (0 <= u && u < n && 0 <= v && v < n) {
            adj[u].push_back({v, w});
        } else {
            cout << "Error: Indices de vertice fuera de rango" << "\n";
            return;
        }
    }

    //Retorna verdadero si existe un arco dirigido u -> v
    bool existeArco(int u, int v) const {
        if (0 <= u && u < n && 0 <= v && v < n) {
            for (const auto& arista : adj[u]) {
                if (arista.first == v) {
                    return true;
                }
            }
        }
        return false;
    }

    //Elimina el vértice por índice y reajusta todas las aristas afectadas
    void eliminarVertice(int id) {
        if (id < 0 || id >= n) {
            cout << "Error: El vertice con id " << id << " no existe" << "\n";
            return;
        };

        //Eliminar el vértice del diccionario y de la lista de adyacencias
        dict.erase(dict.begin()+id);
        adj.erase(adj.begin()+id);
        n--;

        //Actualizar las conexiones de los vértices restantes
        for (int i = 0; i < n; ++i) {
            for (auto it = adj[i].begin(); it != adj[i].end();) {
                if (it->first == id) {
                    //Si el arco apuntaba al nodo eliminado, se remueve
                    it = adj[i].erase(it);
                } else {
                    //Si apuntaba a un índice posterior al eliminado, se decrementa
                    if (it->first > id) {
                        it->first--;
                    }
                    ++it;
                }
            }
        }
    }

    //Elimina la arista indicada entre u y v
    void eliminarArista(int u, int v) {
        if (0 <= u && u < n && 0 <= v && v < n) {
            bool encontrado = false;
            for (auto it = adj[u].begin(); it != adj[u].end(); ++it) {
                if (it->first == v) {
                    adj[u].erase(it);
                    encontrado = true;
                    break;
                }
            }
            if (!encontrado) {
                cout << "Error: La arista (" << u << ", " << v << ") no existe" << "\n";
                return;
            }
        }
        else {
            cout << "Error: La arista (" << u << ", " << v << ") no existe" << "\n";
            return;
        }
    }

    //Retorna los índices de los vértices adyacentes a v
    vector<int> vecinos(int v) const {
        vector<int> resultado;
        if (0 <= v && v < n) {
            for (const auto& arista : adj[v]) {
                resultado.push_back(arista.first);
            }
        }
        return resultado;
    }

    //Retorna el orden del grafo
    int numVertices() const {
        return n;
    }

    //Imprime la representación de la lista
    void mostrar() const {
        cout << "--- Lista de Adyacencia ---" << "\n";
        for (int i = 0; i < n; ++i) {
            cout << "[" << i << "] " << dict[i] << " -> ";
            for (const auto& arista : adj[i]) {
                cout << "(" << arista.first << " [" << dict[arista.first] 
                     << "], peso: " << arista.second << ") ";
            }
            cout << "\n";
        }
    }
};

struct Enlace {
    int u, v;
    int costo;
    char tipo;
    int orden;

    //Regla de orden para desempatar
    bool operator<(const Enlace& otro) const {
        if (costo != otro.costo) return costo < otro.costo;
        if (u != otro.u) return u < otro.u;
        if (v != otro.v) return v < otro.v;
        return orden < otro.orden;
    }
};

class RedCampus {
private:
    GrafoLista red;
    GrafoLista arbolAEM;

    unordered_map<string, int> nombre_a_id;
    vector<string> id_a_nombre;
    vector<int> puertos;

    //Enlaces ordenados por regla de desempate
    vector<Enlace> enlaces;

    //Datos del AEM, reutilizado por AEM, RESPALDO y CENTRO para evitar recalcular innecesariamente
    bool aem_conexo;
    int componentes_red;
    int costo_aem;

    vector<int> enlaces_aem; //índices sobre el vector "enlaces" en orden de inserción
    vector<bool> en_aem;

    int n, m;

    //Encontrar con aplanamiento de caminos de Kruskal V2
    int encontrar(int i, vector<int>& p) const {
        if (p[i] == i) return i;
        return p[i] = encontrar(p[i], p);
    }

    //Union por rango recibiendo representantes distintos
    void unirRep(int repU, int repV, vector<int>& p, vector<int>& r) const {
        if (r[repU] < r[repV]) {
            p[repU] = repV;
        } else {
            p[repV] = repU;
            if (r[repU] == r[repV]) r[repU]++;
        }
    }

    void imprimirListaEnlaces(const vector<int>& indices) const {
        for (int i = 0; i < static_cast<int>(indices.size()); i++) {
            if (i > 0) cout << " ";
            cout << id_a_nombre[enlaces[indices[i]].u] << "-" << id_a_nombre[enlaces[indices[i]].v] << " (" << enlaces[indices[i]].costo << ")";
        }
        cout << "\n";
    }

    int encontrarSinAplanar(int i, const vector<int>& p) const {
        while (p[i] != i) i = p[i];
        return i;
    }

    void btPuertos(
        int idx,
        int costo_actual,
        const vector<int>& candidatos,
        vector<int>& p,
        vector<int>& r,
        vector<int>& grado,
        vector<int>& actual,
        int& mejor_costo,
        vector<int>& mejor_solucion
    ) const {
        //Si no es mejor que la mejor solución encontrada, dejamos de avanzar en la rama
        if (costo_actual >= mejor_costo) return;

        //Caso base, completamos n-1 enlaces sin ciclos y respetando puertos
        if (static_cast<int>(actual.size()) == n-1) {
            mejor_costo = costo_actual;
            mejor_solucion = actual;
            return;
        }

        //Si no quedan suficientes candidatos para completar el árbol, dejamos de avanzar en la rama
        int faltan = (n-1) - static_cast<int>(actual.size());
        int quedan = static_cast<int>(candidatos.size()) - idx;
        if (quedan < faltan) return;

        int id = candidatos[idx];
        int u = enlaces[id].u;
        int v = enlaces[id].v;
        int w = enlaces[id].costo;

        //Decisión 1, incluir este enlace si hay puertos libres y no forma ciclo
        if (grado[u] < puertos[u] && grado[v] < puertos[v]) {
            int repU = encontrarSinAplanar(u, p);
            int repV = encontrarSinAplanar(v, p);

            if (repU != repV) {
                int hijo = (r[repU] < r[repV]) ? repU : repV;
                int padre = (r[repU] < r[repV]) ? repV : repU;
                bool subio_rango = (r[repU] == r[repV]);

                //Aplicamos la decision
                p[hijo] = padre;
                if (subio_rango) r[padre]++;
                grado[u]++;
                grado[v]++;
                actual.push_back(id);

                //Bajamos en el arbol de busqueda
                btPuertos(idx+1, costo_actual+w, candidatos,
                        p, r, grado, actual, mejor_costo, mejor_solucion);

                //Deshacemos la decisión
                actual.pop_back();
                grado[u]--;
                grado[v]--;
                p[hijo] = hijo;
                if (subio_rango) r[padre]--;
            }
        }

        //Decisión 2, no incluir este enlace y pasar al siguiente
        btPuertos(idx+1, costo_actual, candidatos,
                p, r, grado, actual, mejor_costo, mejor_solucion);
    }

public:
    RedCampus(int num_edificios, int num_enlaces) {
        n = num_edificios;
        m = num_enlaces;
        aem_conexo = false;
        componentes_red = n;
        costo_aem = 0;
        enlaces.resize(m);
        en_aem.assign(m, false);

    }

    void registrarEdificio(const string& nombre, int max_puertos) {
        int id = static_cast<int>(id_a_nombre.size());
        nombre_a_id[nombre] = id;
        id_a_nombre.push_back(nombre);
        puertos.push_back(max_puertos);

        red.agregarVertice(nombre);
        arbolAEM.agregarVertice(nombre);
    }

    void registrarEnlace(const string& a, const string& b, int costo, char tipo, int orden) {
        int u = nombre_a_id[a];
        int v = nombre_a_id[b];
        if (u > v) swap(u, v); //u siempre es el de menor posicion

        red.agregarArista(u, v, costo);
        red.agregarArista(v, u, costo);
        enlaces[orden] = {u, v, costo, tipo, orden};
    }

    //Se llama una sola vez tras leer campus.txt, ordena enlaces y calcula el AEM
    void prepararRed() {
        sort(enlaces.begin(), enlaces.end());

        vector<int> p(n), r(n, 0);
        for (int i = 0; i < n; i++) p[i] = i;

        for (int i = 0; i < m; i++) {
            int repU = encontrar(enlaces[i].u, p);
            int repV = encontrar(enlaces[i].v, p);
            if (repU != repV) {
                unirRep(repU, repV, p, r);
                en_aem[i] = true;
                enlaces_aem.push_back(i);
                costo_aem += enlaces[i].costo;
                arbolAEM.agregarArista(enlaces[i].u, enlaces[i].v, enlaces[i].costo);
                arbolAEM.agregarArista(enlaces[i].v, enlaces[i].u, enlaces[i].costo);
                componentes_red--;
            }
        }

        aem_conexo = (componentes_red == 1);
    }

    //Consultas David

    void consultaAEM() const {
        if (!aem_conexo) {
            cout << "RED NO CONEXA (" << componentes_red << " componentes)\n";
            return;
        }
        cout << "COSTO " << costo_aem << "\n";
        imprimirListaEnlaces(enlaces_aem);
    }

    void consultaPuertos() const {
        vector<int> p(n), r(n, 0), grado(n, 0);
        for (int i = 0; i < n; i++) p[i] = i;

        vector<int> actual;
        vector<int> candidatos;
        int costo_base = 0;

        //Meter todos los O validando que no sea imposible y guardar los N como candidatos
        for (int i = 0; i < m; i++) {
            if (enlaces[i].tipo == 'P') continue;

            if (enlaces[i].tipo == 'O') {
                int u = enlaces[i].u;
                int v = enlaces[i].v;

                grado[u]++;
                grado[v]++;
                if (grado[u] > puertos[u] || grado[v] > puertos[v]) {
                    cout << "IMPOSIBLE\n";
                    return;
                }

                int repU = encontrarSinAplanar(u, p);
                int repV = encontrarSinAplanar(v, p);
                if (repU == repV) {
                    cout << "IMPOSIBLE\n";
                    return;
                }

                unirRep(repU, repV, p, r);
                costo_base += enlaces[i].costo;
                actual.push_back(i);
            } else {
                //Tipo N, candidato para probar en el backtracking
                candidatos.push_back(i);
            }
        }

        //Correr backtracking sobre los candidatos N
        int mejor_costo = INF;
        vector<int> mejor_solucion;

        btPuertos(0, costo_base, candidatos, p, r, grado, actual, mejor_costo, mejor_solucion);

        if (mejor_costo == INF) {
            cout << "IMPOSIBLE\n";
            return;
        }

        //Ordenar indices para imprimir O y N juntos segun la regla de orden
        sort(mejor_solucion.begin(), mejor_solucion.end());
        cout << "COSTO " << mejor_costo << "\n";
        imprimirListaEnlaces(mejor_solucion);
    }

    //Consultas Kevin

    void consultaRestringido() const {
        
    }

    void consultaRespaldo() const {
        
    }

    void consultaCentro() const {
        
    }
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Uso: ./p2 <campus.txt> <consultas.txt>\n";
        return 1;
    }

    ifstream archivoCampus(argv[1]);
    if (!archivoCampus.is_open()) {
        cout << "Error al abrir el archivo de campus: " << argv[1] << "\n";
        return 1;
    }

    int n, m;
    archivoCampus >> n >> m;
    RedCampus campus(n, m);

    string nombre;
    int max_puertos;
    for (int i = 0; i < n; i++) {
        archivoCampus >> nombre >> max_puertos;
        campus.registrarEdificio(nombre, max_puertos);
    }

    string a, b;
    int costo;
    char tipo;
    for (int i = 0; i < m; i++) {
        archivoCampus >> a >> b >> costo >> tipo;
        campus.registrarEnlace(a, b, costo, tipo, i);
    }
    archivoCampus.close();

    campus.prepararRed();

    ifstream archivoConsultas(argv[2]);
    if (!archivoConsultas.is_open()) {
        cout << "Error al abrir el archivo de consultas: " << argv[2] << "\n";
        return 1;
    }

    string comando;
    while (archivoConsultas >> comando) {
        cout << "> " << comando << "\n";
        if (comando == "AEM") {
            campus.consultaAEM();
        } else if (comando == "RESTRINGIDO") {
            campus.consultaRestringido();
        } else if (comando == "RESPALDO") {
            campus.consultaRespaldo();
        } else if (comando == "PUERTOS") {
            campus.consultaPuertos();
        } else if (comando == "CENTRO") {
            campus.consultaCentro();
        }
    }
    archivoConsultas.close();

    return 0;
}