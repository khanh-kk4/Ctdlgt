#include <iostream>
#include <string>
using namespace std;

// 4 nhân vật: 0 = Nguoi, 1 = Soi, 2 = De, 3 = BapCai
// 3 vị trí: 0 = bờ Trái (T), 1 = Cồn giữa sông (C), 2 = bờ Phải (P)
const int SO_NV = 4;
const int SO_TT = 81; // 3^4 trạng thái
const string TEN_NV[SO_NV] = {"Nguoi", "Soi", "De", "BapCai"};
const char KY_HIEU[3] = {'T', 'C', 'P'};

// Hàng đợi cài bằng mảng: mỗi trạng thái chỉ vào hàng đợi tối đa một lần
struct HangDoi
{
    int a[SO_TT];
    int dau;
    int cuoi;
};

void khoiTao(HangDoi &q)
{
    q.dau = 0;
    q.cuoi = 0;
}

bool rong(const HangDoi &q)
{
    return q.dau == q.cuoi;
}

void themVao(HangDoi &q, int x)
{
    q.a[q.cuoi] = x;
    q.cuoi++;
}

int layRa(HangDoi &q)
{
    int x = q.a[q.dau];
    q.dau++;
    return x;
}

// Mã hóa vị trí 4 nhân vật thành một số hệ cơ số 3
int maHoa(const int viTri[])
{
    int tt = 0;
    for (int i = SO_NV - 1; i >= 0; i--)
    {
        tt = tt * 3 + viTri[i];
    }
    return tt;
}

// Giải mã số hệ cơ số 3 thành vị trí 4 nhân vật
void giaiMa(int tt, int viTri[])
{
    for (int i = 0; i < SO_NV; i++)
    {
        viTri[i] = tt % 3;
        tt /= 3;
    }
}

// Đổi chuỗi kiểu "TCPT" thành mã trạng thái
int docTrangThai(const string &s)
{
    int viTri[SO_NV];
    for (int i = 0; i < SO_NV; i++)
    {
        if (s[i] == 'T')
        {
            viTri[i] = 0;
        }
        else if (s[i] == 'C')
        {
            viTri[i] = 1;
        }
        else
        {
            viTri[i] = 2;
        }
    }
    return maHoa(viTri);
}

// An toàn khi mọi nơi vắng người không có (sói, dê) hay (dê, bắp cải) đứng chung
bool anToan(int tt)
{
    int viTri[SO_NV];
    giaiMa(tt, viTri);
    if (viTri[1] == viTri[2] && viTri[1] != viTri[0])
    {
        return false;
    }
    if (viTri[2] == viTri[3] && viTri[2] != viTri[0])
    {
        return false;
    }
    return true;
}

// BFS từ trạng thái đầu; trả về số chuyến ít nhất tới đích, -1 nếu không thể
int bfs(int dau, int dich, int truoc[])
{
    int kc[SO_TT];
    for (int i = 0; i < SO_TT; i++)
    {
        kc[i] = -1;
    }
    if (!anToan(dau) || !anToan(dich))
    {
        return -1;
    }

    HangDoi q;
    khoiTao(q);
    kc[dau] = 0;
    themVao(q, dau);
    while (!rong(q))
    {
        int u = layRa(q);
        if (u == dich)
        {
            return kc[u];
        }
        int viTri[SO_NV];
        giaiMa(u, viTri);
        int p = viTri[0];
        // Thuyền chỉ đi giữa hai nơi kề nhau: T <-> C <-> P
        for (int moi = 0; moi < 3; moi++)
        {
            if (moi - p != 1 && p - moi != 1)
            {
                continue;
            }
            // mang = 0: người đi một mình; mang = i: chở thêm nhân vật i
            for (int mang = 0; mang < SO_NV; mang++)
            {
                if (viTri[mang] != p)
                {
                    continue;
                }
                int viTriMoi[SO_NV];
                for (int i = 0; i < SO_NV; i++)
                {
                    viTriMoi[i] = viTri[i];
                }
                viTriMoi[0] = moi;
                viTriMoi[mang] = moi;
                int v = maHoa(viTriMoi);
                if (kc[v] == -1 && anToan(v))
                {
                    kc[v] = kc[u] + 1;
                    truoc[v] = u;
                    themVao(q, v);
                }
            }
        }
    }
    return -1;
}

// Truy vết ngược từ đích về đầu, rồi in xuôi từng chuyến
void inKetQua(int dich, int soChuyen, const int truoc[])
{
    cout << soChuyen << endl;
    if (soChuyen <= 0)
    {
        return;
    }
    int duong[SO_TT];
    int tt = dich;
    for (int i = soChuyen; i >= 0; i--)
    {
        duong[i] = tt;
        tt = truoc[tt];
    }
    for (int i = 1; i <= soChuyen; i++)
    {
        int cu[SO_NV];
        int moi[SO_NV];
        giaiMa(duong[i - 1], cu);
        giaiMa(duong[i], moi);
        cout << "Chuyen " << i << ": " << KY_HIEU[cu[0]] << " -> " << KY_HIEU[moi[0]];
        bool coMang = false;
        for (int j = 1; j < SO_NV; j++)
        {
            if (cu[j] != moi[j])
            {
                cout << " mang " << TEN_NV[j];
                coMang = true;
            }
        }
        if (!coMang)
        {
            cout << " (mot minh)";
        }
        cout << endl;
    }
}

int main()
{
    string sDau;
    string sDich;
    cin >> sDau >> sDich;
    int dau = docTrangThai(sDau);
    int dich = docTrangThai(sDich);
    int truoc[SO_TT];
    int soChuyen = bfs(dau, dich, truoc);
    inKetQua(dich, soChuyen, truoc);
    return 0;
}
