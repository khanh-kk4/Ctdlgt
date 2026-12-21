#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cmath>
using namespace std;

const int TOIDA = 1000;

double ngx[TOIDA];
int sl = 0;

void them(double x)
{
    ngx[sl] = x;
    sl++;
}

double lay()
{
    sl--;
    return ngx[sl];
}

bool laToanTu(const string &tok)
{
    if (tok.size() != 1)
    {
        return false;
    }
    char c = tok[0];
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

bool laSo(const string &tok)
{
    int i = 0;
    int n = tok.size();
    if (tok[0] == '-')
    {
        i = 1;
    }
    int soChuSo = 0;
    int soDauCham = 0;
    for (; i < n; i++)
    {
        if (tok[i] >= '0' && tok[i] <= '9')
        {
            soChuSo++;
        }
        else if (tok[i] == '.')
        {
            soDauCham++;
        }
        else
        {
            return false;
        }
    }
    return soChuSo > 0 && soDauCham <= 1;
}

bool dinhGia(const string &s, double &kq, string &loi)
{
    sl = 0;
    int i = 0;
    int n = s.size();
    while (i < n)
    {
        if (s[i] == ' ' || s[i] == '\t' || s[i] == '\r')
        {
            i++;
            continue;
        }
        int j = i;
        while (j < n && s[j] != ' ' && s[j] != '\t' && s[j] != '\r')
        {
            j++;
        }
        string tok = s.substr(i, j - i);
        i = j;

        if (laToanTu(tok))
        {
            if (sl < 2)
            {
                loi = "Thieu toan hang";
                return false;
            }
            double b = lay();
            double a = lay();
            double r = 0;
            if (tok[0] == '+')
            {
                r = a + b;
            }
            else if (tok[0] == '-')
            {
                r = a - b;
            }
            else if (tok[0] == '*')
            {
                r = a * b;
            }
            else if (tok[0] == '/')
            {
                if (b == 0)
                {
                    loi = "Chia cho 0";
                    return false;
                }
                r = a / b;
            }
            else
            {
                r = pow(a, b);
                if (isnan(r) || isinf(r))
                {
                    loi = "Ket qua khong xac dinh";
                    return false;
                }
            }
            them(r);
        }
        else if (laSo(tok))
        {
            if (sl == TOIDA)
            {
                loi = "Ngan xep day";
                return false;
            }
            them(strtod(tok.c_str(), NULL));
        }
        else
        {
            loi = "Ky tu khong hop le";
            return false;
        }
    }
    if (sl == 0)
    {
        loi = "Bieu thuc rong";
        return false;
    }
    if (sl > 1)
    {
        loi = "Thua toan hang";
        return false;
    }
    kq = ngx[0];
    return true;
}

int main()
{
    string s, loi;
    double kq;

    getline(cin, s);
    if (dinhGia(s, kq, loi))
    {
        cout << setprecision(10) << kq << "\n";
    }
    else
    {
        cout << "Loi: " << loi << "\n";
    }
    return 0;
}