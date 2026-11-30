#include <iostream>
#include <algorithm> // para std::max
using namespace std;

struct Nodo
{
    int dato;
    Nodo *izq;
    Nodo *der;
};

// 1. Buscar un dato en el ABB: O(log n) balanceado / O(n) peor caso
bool buscar(Nodo *raiz, int objetivo)
{
    if (raiz == nullptr)
        return false; // Caso base: llegamos al vacío
    if (raiz->dato == objetivo)
        return true; // Caso base: lo encontramos

    if (objetivo < raiz->dato)
        return buscar(raiz->izq, objetivo);
    else
        return buscar(raiz->der, objetivo);
}

// 2. Contar cuántos nodos tiene el árbol
int contarNodos(Nodo *raiz)
{
    if (raiz == nullptr)
        return 0;
    return 1 + contarNodos(raiz->izq) + contarNodos(raiz->der);
}

// 3. Calcular la altura del árbol (por aristas: árbol vacío = -1, solo raíz = 0)
int altura(Nodo *raiz)
{
    if (raiz == nullptr)
        return -1;
    return 1 + max(altura(raiz->izq), altura(raiz->der));
}

// 4. Encontrar el valor mínimo (siempre está lo más a la izquierda posible)
Nodo *encontrarMinimo(Nodo *raiz)
{
    if (raiz == nullptr)
        return nullptr;
    while (raiz->izq != nullptr)
    {
        raiz = raiz->izq;
    }
    return raiz;
}