#include <iostream>
using namespace std;
int n;
int a[10];
bool dd[10];
long long dem = 0;
// Dien hoan vi tai vi tri i, thu moi gia tri v chua dung
void quaylui(int i)
{
    // Da dien du n vi tri thi in ra mot hoan vi
    if(i>n)
    {
        for(int j=1;j<=n;j++)
        {
            cout<<a[j]<<" ";
        }
        dem=dem+1;
        cout<<'\n';
    }
    
    for(int v=1;v<=n;v++)
    {
        if(dd[v]==false)
        {
            a[i]=v;
            dd[v]=true;
            quaylui(i+1);
            dd[v]=false; //bo danh dau de danh dau vi tri khac
        }
    }
}


int main()
{
    cin>>n;
    if(n<1 || n>8 )
    {
        return 0;
    }

    for(int v=0;v<10;v++)
    {
        dd[v]=false;
    }
    quaylui(1);
    cout<<dem;
}