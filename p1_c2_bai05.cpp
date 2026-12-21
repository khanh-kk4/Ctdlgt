#include <iostream>
#include <chrono>
#include <string>
using namespace std;

long long ss = 0, hd = 0;

void selectionsort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int vt = i;
        for (int j = i + 1; j < n; j++)
        {
            ss++;
            if (a[j] < a[vt])
            {
                vt = j;
            }
        }
        if (vt != i)
        {
            int tam = a[i];
            a[i] = a[vt];
            a[vt] = tam;
            hd++;
        }
    }
}

void insertionsort(int *a, int n)
{
    for (int i = 1; i < n; i++)
    {
        int key = a[i];
        int j = i - 1;
        while (j >= 0)
        {
            ss++;
            if (a[j] > key)
            {
                a[j + 1] = a[j];
                hd++;
                j--;
            }
            else
            {
                break;
            }
        }
        a[j + 1] = key;
    }
}

void bubblesort(int *a, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            ss++;
            if (a[j] > a[j + 1])
            {
                int tam = a[j];
                a[j] = a[j + 1];
                a[j + 1] = tam;
                hd++;
            }
        }
    }
}

void quicksort(int *a, int l, int r)
{
    int i = l, j = r;
    int key = a[l + (r - l) / 2];
    while (i <= j)
    {
        ss++;
        while (a[i] < key)
        {
            i++;
            ss++;
        }
        ss++;
        while (a[j] > key)
        {
            j--;
            ss++;
        }
        if (i <= j)
        {
            int tam = a[i];
            a[i] = a[j];
            a[j] = tam;
            hd++;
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

bool kiemTra(int *a, int n)
{
    for (int i = 0; i + 1 < n; i++)
    {
        if (a[i] > a[i + 1])
        {
            return false;
        }
    }
    return true;
}

int main()
{
    const char *tenGT[] = {"chon", "chen", "noibot", "nhanh"};
    int T;
    cin >> T;
    for (int tc = 0; tc < T; tc++)
    {
        string ten;
        int n;
        cin >> ten >> n;
        if (n < 1)
        {
            continue;
        }
        int *goc = new int[n];
        int *a = new int[n];
        for (int i = 0; i < n; i++)
        {
            cin >> goc[i];
        }
        for (int g = 0; g < 4; g++)
        {
            double tong = 0;
            int lan = 3;
            for (int t = 0; t < lan; t++)
            {
                for (int i = 0; i < n; i++)
                {
                    a[i] = goc[i];
                }
                ss = 0;
                hd = 0;
                auto b = chrono::high_resolution_clock::now();
                if (g == 0)
                {
                    selectionsort(a, n);
                }
                else if (g == 1)
                {
                    insertionsort(a, n);
                }
                else if (g == 2)
                {
                    bubblesort(a, n);
                }
                else
                {
                    quicksort(a, 0, n - 1);
                }
                auto e = chrono::high_resolution_clock::now();
                tong += chrono::duration<double, milli>(e - b).count();
            }
            cout << ten << " " << n << " " << tenGT[g] << " " << tong / lan << " ";
            cout << ss << " " << hd << " " << (kiemTra(a, n) ? 1 : 0) << endl;
        }
        delete[] goc;
        delete[] a;
    }
    return 0;
}
