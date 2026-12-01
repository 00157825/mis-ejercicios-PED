#include <iostream>

int Potencia(int a, int b);
void InvertirCadena(const std::string cadena, int i);
int contarMultiplos(int* arr, int n, int k);
int contarMultiplos(int arr[], int n, int k);

int main()
{
    std::cout << Potencia(2, 5);

    std::cout << std::endl;

    InvertirCadena("ana", 0);


}

int contarMultiplos(int* arr, int n, int k)
{
    if (n == 0)
    {
        return 0;
    }

    if (*arr % k == 0)
    {
        return 1 + contarMultiplos(arr + 1, n -1 , k);
    }

    else
    {
        return 0 + contarMultiplos(arr + 1, n -1, k);
    }
    
    
}

int contarMultiplos(int arr[], int n, int k) {
    // Caso base: si quedan 0 elementos por revisar
    if (n == 0) {
        return 0;
    }

    if (arr[n - 1] % k == 0) {
        return 1 + contarMultiplos(arr, n - 1, k);
    } else {
        return 0 + contarMultiplos(arr, n - 1, k);
    }
}

// En main() la llamas igual que antes:
// contarMultiplos(nums, 5, 5);

int Potencia(int a, int b)
{
    if (b == 0)
    {
        return 1;
    }

    else if (b == 1)
    {
        return a;
    }

    else
    {
        return a * Potencia(a, (b - 1));
    }
}

void InvertirCadena(const std::string s, int i)
{
    if (i == s.size())
    {
        return;
    }                        
    InvertirCadena(s, i + 1); // primero avanza hasta el final
    std::cout << s[i];
}
