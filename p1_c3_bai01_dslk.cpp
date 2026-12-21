#include <iostream>
#include <string>
using namespace std;

struct Nut
{
    int giaTri;
    Nut *tiep;
};

struct NganXep
{
    Nut *dinh;
    int soPhanTu;
};

void khoiTao(NganXep &st)
{
    st.dinh = nullptr;
    st.soPhanTu = 0;
}

bool laRong(const NganXep &st)
{
    return st.dinh == nullptr;
}

int kichThuoc(const NganXep &st)
{
    return st.soPhanTu;
}

void them(NganXep &st, int giaTri)
{
    Nut *nutMoi = new Nut;
    nutMoi->giaTri = giaTri;
    nutMoi->tiep = st.dinh;
    st.dinh = nutMoi;
    st.soPhanTu++;
}

bool lay(NganXep &st, int &giaTri)
{
    if (laRong(st))
    {
        return false;
    }
    Nut *nutCu = st.dinh;
    giaTri = nutCu->giaTri;
    st.dinh = nutCu->tiep;
    delete nutCu;
    st.soPhanTu--;
    return true;
}

bool xemDinh(const NganXep &st, int &giaTri)
{
    if (laRong(st))
    {
        return false;
    }
    giaTri = st.dinh->giaTri;
    return true;
}

void giaiPhong(NganXep &st)
{
    int tam;
    while (lay(st, tam))
    {
    }
}

int main()
{
    NganXep st;
    khoiTao(st);

    string lenh;
    while (cin >> lenh)
    {
        if (lenh == "exit")
        {
            break;
        }
        else if (lenh == "push")
        {
            int x;
            if (!(cin >> x))
            {
                cout << "push: LOI - thieu gia tri" << endl;
                break;
            }
            them(st, x);
            cout << "push " << x << ": OK" << endl;
        }
        else if (lenh == "pop")
        {
            int x;
            if (lay(st, x))
            {
                cout << "pop: " << x << endl;
            }
            else
            {
                cout << "pop: LOI - ngan xep rong" << endl;
            }
        }
        else if (lenh == "top")
        {
            int x;
            if (xemDinh(st, x))
            {
                cout << "top: " << x << endl;
            }
            else
            {
                cout << "top: LOI - ngan xep rong" << endl;
            }
        }
        else if (lenh == "size")
        {
            cout << "size: " << kichThuoc(st) << endl;
        }
        else if (lenh == "empty")
        {
            cout << "empty: " << (laRong(st) ? "co" : "khong") << endl;
        }
    }
    giaiPhong(st);
    return 0;
}