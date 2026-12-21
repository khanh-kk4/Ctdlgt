#include <iostream>
#include <string>
#include <cctype>
using namespace std;

const int TOIDA = 1000;

char ngx[TOIDA];
int sl = 0;

void them(char c)
{
    ngx[sl] = c;
    sl++;
}

char lay()
{
    sl--;
    return ngx[sl];
}

char dinh()
{
    return ngx[sl - 1];
}

bool rong()
{
    return sl == 0;
}

int uuTien(char c)
{
    if (c == '^')
    {
        return 3;
    }
    if (c == '*' || c == '/')
    {
        return 2;
    }
    if (c == '+' || c == '-')
    {
        return 1;
    }
    return 0;
}

void ghi(string &kq, string tok)
{
    if (!kq.empty())
    {
        kq += " ";
    }
    kq += tok;
}

bool chuyen(const string &s, string &kq)
{
    sl = 0;
    kq = "";
    if (s.size() >= TOIDA)
    {
        return false;
    }
    bool canToanHang = true;
    int i = 0;
    int n = s.size();
    while (i < n)
    {
        char c = s[i];
        if (c == ' ')
        {
            i++;
        }
        else if (isalnum(c) || c == '.')
        {
            if (!canToanHang)
            {
                return false;
            }
            string tok = "";
            while (i < n && (isalnum(s[i]) || s[i] == '.'))
            {
                tok += s[i];
                i++;
            }
            ghi(kq, tok);
            canToanHang = false;
        }
        else if (c == '(')
        {
            if (!canToanHang)
            {
                return false;
            }
            them(c);
            i++;
        }
        else if (c == ')')
        {
            if (canToanHang)
            {
                return false;
            }
            while (!rong() && dinh() != '(')
            {
                ghi(kq, string(1, lay()));
            }
            if (rong())
            {
                return false;
            }
            lay();
            i++;
        }
        else if (uuTien(c) > 0)
        {
            if (canToanHang)
            {
                return false;
            }
            while (!rong() && dinh() != '(' &&
                   (uuTien(dinh()) > uuTien(c) ||
                    (uuTien(dinh()) == uuTien(c) && c != '^')))
            {
                ghi(kq, string(1, lay()));
            }
            them(c);
            canToanHang = true;
            i++;
        }
        else
        {
            return false;
        }
    }
    if (canToanHang)
    {
        return false;
    }
    while (!rong())
    {
        char c = lay();
        if (c == '(')
        {
            return false;
        }
        ghi(kq, string(1, c));
    }
    return true;
}

int main()
{
    string s, kq;
    getline(cin, s);
    if (chuyen(s, kq))
    {
        cout << kq << endl;
    }
    else
    {
        cout << "Bieu thuc khong hop le\n";
    }
    return 0;
}