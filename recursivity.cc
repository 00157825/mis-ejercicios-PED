#include <iostream>
using namespace std;

struct Nodo
{
    int dato;
    Nodo *izq;
    Nodo *der;
};

int contarPares(int *arr, int n);
int sumarDigitos(int n);
bool estaOrdenado(int arr[], int n);
void enigma(int n);
int contarDigitosPares(int n);
int sumarPares(int* arr, int n);

// 3. Implementa busquedaBinaria aqui

int main()
{
    int datos[] = {2, 5, 8, 12, 16, 23, 38};
    int n = 7;

    enigma(5);
    cout << "1. Pares encontrados: " << contarPares(datos, n) << endl;               // Esperado: 5
    cout << "2. Esta ordenado?: " << (estaOrdenado(datos, n) ? "Si" : "No") << endl; // Esperado: Si

    return 0;
}

void enigma(int n)
{
    if (n <= 0)
        return;
    enigma(n - 2);
    cout << n << " ";
}

int contarNodos(Nodo *raiz)
{
    if (raiz == nullptr)
        return 0;
    return 1 + contarNodos(raiz->izq) + contarNodos(raiz->der);
}

bool estaOrdenado(int arr[], int n)
{
    if (n <= 1)
    {
        return true;
    }

    if (arr[n - 2] >= arr[n - 1])
    {
        return false;
    }

    return estaOrdenado(arr, n - 1);
}

int contarPares(int *arr, int n)
{
    if (n <= 0)
    {
        return 0;
    }

    // 2. Caso recursivo: revisamos el elemento actual (*arr)
    // y avanzamos el puntero (arr + 1) reduciendo la cantidad (n - 1)
    if (*arr % 2 == 0)
    {
        return 1 + contarPares(arr + 1, n - 1);
    }
    else
    {
        return 0 + contarPares(arr + 1, n - 1);
    }
}

int sumarPares(int* arr, int n)
{
    if (n <= 0) //Caso base
    {
        return 0;
    }

    if (*arr % 2 == 0)
    {
        return *arr + sumarPares(arr + 1, n - 1);
    }

    else
    {
        return 0 + sumarPares(arr + 1, n - 1);
    }
    
    
}

int sumarDigitos(int n)
{

    if (n < 10)
    {
        return n;
    }

    return (n % 10) + sumarDigitos(n / 10);
}

int contarDigitosPares(int n)
{
    if (n < 10)
    {
        if (n % 2 == 0)
        {
            return 1;
        }

        else
            return 0;
    }

    int ultimo = n % 10;
    if (ultimo % 2 == 0)
    {
        return 1 + contarDigitosPares(n / 10);
    }
    else
    {
        return 0 + contarDigitosPares(n / 10);
    }
}