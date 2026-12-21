#include <iostream>
using namespace std;

int main()
{
    int n;
    int a[10] = {0};
    bool dd[10] = {false};
    long long dem = 0;

    cin>>n;
    if(n<1 || n>8)
    {
        return 0;
    }

    int i = 1;
    a[1] = 0;
    while (i >= 1)
    {
        if (a[i] >= 1)
        {
            dd[a[i]] = false; // tra lai gia tri cu
        }

        int v = a[i] + 1;
        while (v <= n && dd[v])
        {
            v++;
        }

        if (v > n)
        {
            i--; // pop: quay lui
        }
        else
        {
            a[i] = v;
            dd[v] = true;
            if (i == n)
            {
                for (int j = 1; j <= n; j++)
                {
                    cout << a[j] << " ";
                }
                cout << '\n';
                dem++;
            }
            else
            {
                i++; // push: sang vi tri tiep theo
                a[i] = 0;
            }
        }
    }
    cout << dem;
}