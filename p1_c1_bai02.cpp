#include <iostream>
using namespace std;
long long ghi[67][67];

long long tohop(int n, int k)
{
    if(k==0 || k==n )
    {
        return 1;
    }
    //neu tinh roi thi lay ra dung 
    if(ghi[n][k] != -1)
    {
        return ghi[n][k];
    }

    ghi[n][k]= tohop(n-1,k-1) + tohop(n-1,k);
    return ghi[n][k];
}
int main()
{
    int n,k;
    cin>>n>>k;

    if(n<0 || n>66 || k<0 || k>n)
    {
        return 0;
    }

    for(int i=0;i<=66;i++)
    {
        for(int j=0;j<=66;j++)
        {
            ghi[i][j]=-1;
        }
    }

    cout<<tohop(n,k);

    return 0;
}