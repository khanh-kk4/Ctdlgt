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

void quicksort(int *a, int l, int r)
{
    int i = l, j = r;
    int key = a[l + (r - l) / 2];
    while (i <= j)
    {
        while (a[i] < key)
        {
            i++;
        }
        while (a[j] > key)
        {
            j--;
        }
        if (i <= j)
        {
            int tam = a[i];
            a[i] = a[j];
            a[j] = tam;
            i++;
            j--;
        }
    }
    if (l < j)
    {
        quicksort(a, l, j);
    }
    if (i < r)
    {
        quicksort(a, i, r);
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
    quicksort(a, 0, n - 1);
    xuat(a, n);
    delete[] a;
    return 0;
}