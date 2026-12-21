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

void insertionsort(int *a, int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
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
    insertionsort(a, n);
    xuat(a, n);
    delete[] a;
    return 0;
}