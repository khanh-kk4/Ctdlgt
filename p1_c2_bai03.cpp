#include <iostream>
using namespace std;

void nhap(int *a, int n)
{
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
}

void xuat(int *a, int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }
    cout << endl;
}

void bubblesort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (a[j] > a[j + 1])
            {
                int tam = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tam;
            }
        }
    }
}

int main()
{
    int n;
    cin >> n;
    if (n < 1)
    {
        return 0;
    }
    int *a = new int[n];
    nhap(a, n);
    bubblesort(a, n);
    xuat(a, n);
    delete[] a;
    return 0;
}