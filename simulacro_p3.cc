#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <vector>
using namespace std;

// --- ESTRUCTURA PARA EJERCICIO 2 ---
struct Nodo
{
    int dato;
    Nodo *izq;
    Nodo *der;
};

void insertar(Nodo *&raiz, int valor)
{
    if (raiz == nullptr)
    {
        raiz = new Nodo{valor, nullptr, nullptr};
        return;
    }
    if (valor < raiz->dato)
        insertar(raiz->izq, valor);
    else if (valor > raiz->dato)
        insertar(raiz->der, valor);
}

bool buscar(Nodo *raiz, int valor)
{
    if (raiz == nullptr)
        return false;
    if (raiz->dato == valor)
        return true;
    if (valor < raiz->dato)
        return buscar(raiz->izq, valor);
    return buscar(raiz->der, valor);
}

int encontrarMinimo(Nodo *raiz)
{

    if (raiz == nullptr)
    {
        return -1;
    }

    if (raiz->izq != nullptr)
    {
        encontrarMinimo(raiz->izq);
    }

    return raiz->dato;
}

int encontrarMaximo(Nodo *raiz)
{

    if (raiz == nullptr)
    {
        return -1;
    }

    if (raiz->der != nullptr)
    {
        encontrarMaximo(raiz->der);
    }

    return raiz->dato;
}

Nodo *eliminar(Nodo *raiz, int valor)
{
    if (raiz == nullptr)
        return nullptr;

    if (valor < raiz->dato)
    {
        raiz->izq = eliminar(raiz->izq, valor);
    }
    else if (valor > raiz->dato)
    {
        raiz->der = eliminar(raiz->der, valor);
    }
    else
    {
        // Caso A y B: 0 o 1 hijo
        if (raiz->izq == nullptr)
        {
            Nodo *temp = raiz->der;
            delete raiz;
            return temp;
        }
        else if (raiz->der == nullptr)
        {
            Nodo *temp = raiz->izq;
            delete raiz;
            return temp;
        }

        // Caso C: 2 hijos -> buscamos el menor de la derecha aquí mismo
        Nodo *sucesor = raiz->der;
        while (sucesor->izq != nullptr)
        {
            sucesor = sucesor->izq;
        }

        raiz->dato = sucesor->dato;
        raiz->der = eliminar(raiz->der, sucesor->dato);
    }
    return raiz;
}

// 1. Implementa contarMultiplos aqui
int contarMultiplos(int *arr, int n, int k)
{
    if (n == 0)
    {
        return 0;
    }

    if (*arr % k == 0)
    {
        return 1 + contarMultiplos(arr + 1, n - 1, k);
    }

    else
    {
        return 0 + contarMultiplos(arr + 1, n - 1, k);
    }
}

// 2. Implementa sumarMayoresQue aqui
int sumarMayoresQue(Nodo *raiz, int limite)
{

    if (raiz == nullptr) // Caso base
    {
        return 0;
    }

    if (raiz->dato > limite) // Si cumple la condición
    {
        return raiz->dato + sumarMayoresQue(raiz->izq, limite) + sumarMayoresQue(raiz->der, limite);
    }

    if (raiz->dato <= limite) // No la cumple
    {
        return sumarMayoresQue(raiz->der, limite);
    }
}

// 3. Implementa listarAisladas y estanConectados aqui
void listarAisladas(const map<int, vector<int>> &red)
{
    for (const auto &par : red)
    {
        if (par.second.empty())
        {
            cout << par.first;
        }
    }
}

int obtenerGrado(const map<int, vector<int>> &grafo, int nodo)
{
    if (grafo.find(nodo) == grafo.end())
    {
        return -1; // Significa que la clave no esta en el mapa
    }

    return grafo.at(nodo).size(); // Devuelve cuantos vecinos tiene nodo
}

bool tieneAutoBucle(const map<int, vector<int>> &grafo, int nodo)
{
    if (grafo.find(nodo) == grafo.end())
    {
        return false;
    }

    for (int vecino : grafo.at(nodo))
    {
        if (vecino == nodo)
        {
            return true;
        }
    }

    return false;
}

bool estanConectados(const map<int, vector<int>> &red, int origen, int destino)
{
    if (origen == destino) // Caso base
    {
        return true;
    }

    set<int> visitados;
    queue<int> cola;

    visitados.insert(origen);
    cola.push(origen);

    while (!cola.empty())
    {
        int actual = cola.front();
        cola.pop();

        for (int vecino : red.at(actual))
        {
            if (vecino == destino)
            {
                return true; // ¡Llegamos al destino (directo o por saltos)!
            }
            if (visitados.find(vecino) == visitados.end())
            {
                visitados.insert(vecino);
                cola.push(vecino);
            }
        }
    }

    return false; // Se acabó la cola y nunca pudimos llegar a destino
}

bool esConexo(const map<int, vector<int>>& grafo) {
    if (grafo.empty()) return true; // Un grafo vacío es conexo por definición

    set<int> visitados;
    queue<int> cola;

    // Arrancamos desde el primer nodo que exista en el mapa
    int inicio = grafo.begin()->first;
    visitados.insert(inicio);
    cola.push(inicio);

    while (!cola.empty()) {
        int actual = cola.front();
        cola.pop();

        for (int vecino : grafo.at(actual)) {
            if (visitados.find(vecino) == visitados.end()) {
                visitados.insert(vecino);
                cola.push(vecino);
            }
        }
    }

    // Si la cantidad de visitados es igual al total de nodos en el mapa, es conexo
    return visitados.size() == grafo.size();
}

int contarComponentes(const map<int, vector<int>>& grafo) {
    set<int> visitados;
    int componentes = 0;

    // Recorremos cada nodo registrado en el grafo
    for (const auto& par : grafo) {
        int nodoInicio = par.first;

        // Si este nodo aún no ha sido visitado, encontramos una nueva isla/componente
        if (visitados.find(nodoInicio) == visitados.end()) {
            componentes++;

            // Hacemos BFS desde nodoInicio para marcar toda su componente
            queue<int> cola;
            visitados.insert(nodoInicio);
            cola.push(nodoInicio);

            while (!cola.empty()) {
                int actual = cola.front();
                cola.pop();

                for (int vecino : grafo.at(actual)) {
                    if (visitados.find(vecino) == visitados.end()) {
                        visitados.insert(vecino);
                        cola.push(vecino);
                    }
                }
            }
        }
    }

    return componentes;
}

int main()
{
    // Prueba 1: Recursividad
    int nums[] = {10, 15, 22, 30, 7};
    cout << "1. Multiplos de 5: " << contarMultiplos(nums, 5, 5) << " (Esperado: 3)\n";

    // Prueba 2: ABB
    Nodo *raiz = nullptr;
    int vals[] = {50, 30, 70, 20, 40, 60, 80};
    for (int v : vals)
        insertar(raiz, v);
    cout << "2. Suma > 45: " << sumarMayoresQue(raiz, 45) << " (Esperado: 260)\n";

    // Prueba 3: Grafos
    map<int, vector<int>> red;
    for (int i = 0; i < 6; i++)
        red[i] = {};
    red[0].push_back(1);
    red[1].push_back(0);
    red[1].push_back(2);
    red[2].push_back(1);
    red[3].push_back(4);
    red[4].push_back(3);
    // Nota: la estacion 5 queda aislada, y {0,1,2} esta separada de {3,4}

    cout << "3a. Estaciones aisladas: ";
    listarAisladas(red); // Esperado: 5
    cout << "\n3b. 0 conectado con 2?: " << (estanConectados(red, 0, 2) ? "Si" : "No") << " (Esperado: Si)\n";
    cout << "3c. 0 conectado con 4?: " << (estanConectados(red, 0, 4) ? "Si" : "No") << " (Esperado: No)\n";

    return 0;
}