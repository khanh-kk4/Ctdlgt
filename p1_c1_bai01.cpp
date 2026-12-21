#include <iostream>
using namespace std;
long long dem;

void thaphanoi(int n, char dau, char dich, char trunggian)
{
    if(n==0)
    {
        return;
    }

    //buoc 1: chuyen n-1 dia tu coc dau sang trung gian
    thaphanoi(n-1,dau,trunggian,dich);
    //buoc 2: chuyen dia lon nhat tu coc dau sang coc dich -> dem them 1 buoc
    dem=dem+1;
    //buoc 3; chuyen n-1 dia tu coc trung gian sang dich
    thaphanoi(n-1,trunggian,dich,dau);
}

int main()
{
    int n;
    cin>>n;
    if(n<1)
    {
        return 0;
    }
    thaphanoi(n,'A','C','B');
    cout<<dem; 

    return 0;
}
