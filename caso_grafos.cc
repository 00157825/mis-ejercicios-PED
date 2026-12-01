#include <algorithm>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <vector>

using namespace std;

// Prototipos
void inicializarEstaciones(map<int, vector<int>>& red, int totalEstaciones);
void agregarEnlace(map<int, vector<int>>& red, int u, int v);
void mostrarAuditoriaGrados(const map<int, vector<int>>& red);
void propagarAlertaBFS(const map<int, vector<int>>& red, int origen);
void explorarDFS(const map<int, vector<int>>& red, int actual, set<int>& visitados);
bool verificarRedConexa(const map<int, vector<int>>& red, int origen);

int main() {
    map<int, vector<int>> redEmergencia;

    // 1. Inicializar las 6 estaciones (identificadas del 0 al 5)
    inicializarEstaciones(redEmergencia, 6);

    // 2. Crear enlaces bidireccionales entre estaciones
    agregarEnlace(redEmergencia, 0, 1);
    agregarEnlace(redEmergencia, 0, 2);
    agregarEnlace(redEmergencia, 1, 2);
    agregarEnlace(redEmergencia, 2, 3);
    agregarEnlace(redEmergencia, 2, 4);
    agregarEnlace(redEmergencia, 4, 5);

    // 3. Ejecutar auditoría de conexiones y estación crítica
    mostrarAuditoriaGrados(redEmergencia);

    // 4. Simular propagación de emergencia desde la estación 0 (BFS)
    propagarAlertaBFS(redEmergencia, 0);

    // 5. Verificar conectividad total de la infraestructura (DFS)
    if (verificarRedConexa(redEmergencia, 0)) {
        cout << "\n[OK] La red es CONEXA: todas las estaciones pueden comunicarse.\n";
    } else {
        cout << "\n[ALERTA] La red es DISCONEXA: existen estaciones incomunicadas.\n";
    }

    return 0;
}

// Crea las claves del 0 al 5 con listas vacías (garantiza que estaciones sin enlaces existan)
void inicializarEstaciones(map<int, vector<int>>& red, int totalEstaciones) {
    for (int i = 0; i < totalEstaciones; i++) {
        red[i] = {};
    }
}

// Enlace bidireccional (grafo no dirigido)
void agregarEnlace(map<int, vector<int>>& red, int u, int v) {
    red[u].push_back(v);
    red[v].push_back(u);
}

// Calcula el grado de cada estación y detecta la más importante (mayor grado)
void mostrarAuditoriaGrados(const map<int, vector<int>>& red) {
    cout << "=== AUDITORIA DE ENLACES POR ESTACION ===\n";
    int estacionCritica = -1;
    int maxConexiones = -1;

    for (const auto& par : red) {
        int estacion = par.first;
        int grado = par.second.size();

        cout << "Estacion " << estacion << " (Grado " << grado << ") -> Conectada con: ";
        for (int vecina : par.second) {
            cout << vecina << " ";
        }
        cout << "\n";

        if (grado > maxConexiones) {
            maxConexiones = grado;
            estacionCritica = estacion;
        }
    }

    cout << "\nEstacion mas critica (mayor conectividad): Estacion "
         << estacionCritica << " con " << maxConexiones << " enlaces directos.\n";
}

// Recorrido en Anchura (BFS) usando queue y set de visitados
void propagarAlertaBFS(const map<int, vector<int>>& red, int origen) {
    set<int> visitados;
    queue<int> cola;

    visitados.insert(origen);
    cola.push(origen);

    cout << "\n=== PROPAGACION DE ALERTA (BFS desde Estacion " << origen << ") ===\n";
    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();
        cout << "Estacion " << actual << " recibio alerta\n";

        // Recorremos los vecinos de la estación actual
        for (int vecina : red.at(actual)) {
            if (visitados.find(vecina) == visitados.end()) {
                visitados.insert(vecina);
                cola.push(vecina);
            }
        }
    }
}

// Recorrido en Profundidad (DFS recursivo)
void explorarDFS(const map<int, vector<int>>& red, int actual, set<int>& visitados) {
    visitados.insert(actual);

    for (int vecina : red.at(actual)) {
        if (visitados.find(vecina) == visitados.end()) {
            explorarDFS(red, vecina, visitados);
        }
    }
}

// Usa DFS para comprobar si desde 'origen' se alcanzan todas las estaciones del mapa
bool verificarRedConexa(const map<int, vector<int>>& red, int origen) {
    set<int> visitados;
    explorarDFS(red, origen, visitados);
    return visitados.size() == red.size();
}