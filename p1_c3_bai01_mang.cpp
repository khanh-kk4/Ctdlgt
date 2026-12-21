#include <iostream>
#include <string>
using namespace std;

struct NganXep
{
    int *mang;
    int viTriDinh;   // -1 nghĩa là ngăn xếp rỗng
    int sucChua;
};

void khoiTao(NganXep &st, int sucChua)
{
    st.mang = new int[sucChua];
    st.sucChua = sucChua;
    st.viTriDinh = -1;
}

bool laRong(const NganXep &st)
{
    return st.viTriDinh == -1;
}

bool laDay(const NganXep &st)
{
    return st.viTriDinh == st.sucChua - 1;
}

int kichThuoc(const NganXep &st)
{
    return st.viTriDinh + 1;
}

bool them(NganXep &st, int giaTri)
{
    if (laDay(st))
    {
        return false;
    }
    st.viTriDinh++;
    st.mang[st.viTriDinh] = giaTri;
    return true;
}

bool lay(NganXep &st, int &giaTri)
{
    if (laRong(st))
    {
        return false;
    }
    giaTri = st.mang[st.viTriDinh];
    st.viTriDinh--;
    return true;
}

bool xemDinh(const NganXep &st, int &giaTri)
{
    if (laRong(st))
    {
        return false;
    }
    giaTri = st.mang[st.viTriDinh];
    return true;
}

void giaiPhong(NganXep &st)
{
    delete[] st.mang;
    st.mang = nullptr;
    st.viTriDinh = -1;
}

int main()
{
    int sucChua;
    if (!(cin >> sucChua) || sucChua < 1)
    {
        return 0;
    }
    NganXep st;
    khoiTao(st, sucChua);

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
            if (them(st, x))
            {
                cout << "push " << x << ": OK" << endl;
            }
            else
            {
                cout << "push " << x << ": LOI - ngan xep day" << endl;
            }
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
