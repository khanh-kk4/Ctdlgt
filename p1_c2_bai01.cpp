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

void selectionsort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int vtmin = i;
        for (int j = i + 1; j < n; j++)
        {
            if (a[j] < a[vtmin])
            {
                vtmin = j;
            }
        }
        if (vtmin != i)
        {
            int tam = a[i];
            a[i] = a[vtmin];
            a[vtmin] = tam;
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
    selectionsort(a, n);
    xuat(a, n);
    delete[] a;
    return 0;
}