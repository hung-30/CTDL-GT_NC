#include <cstdio>
#include <iostream>
#include <string>

using namespace std;

#define TRUE 1
#define FALSE 0
#define VOCUNG 10000000

struct Graph
{
    int N;      
    int **A;    
};

struct Prim
{
    Graph graph;
    int start;  
    int *truoc; 
    int *dist;  
    int *T;     
};

/// Cau 2
void Nhap(Prim &p)
{
    FILE* f = freopen("Grapprim.txt", "r", stdin);
    // nhap so dinh cua do thi
    cin >> p.graph.N;
    p.start = 0; // bat dau tu dinh V1 (chi so 0)

    // nhap ma tran trong so cua do thi
    p.graph.A = new int*[p.graph.N];
    for (int i = 0; i < p.graph.N; i++)
    {
        p.graph.A[i] = new int[p.graph.N];
        for (int j = 0; j < p.graph.N; j++)
        {
            cin >> p.graph.A[i][j];
            if (p.graph.A[i][j] == 0) p.graph.A[i][j] = VOCUNG;
        }
    }

    fclose(f);
}


/// Cau 3
void HienThi(Prim p)
{
    cout << "Do thi vua nhap la:" << endl;
    cout << "- So dinh cua do thi: " << p.graph.N << endl;
    cout << "- Ma tran trong so cua do thi:" << endl;
    for (int i = 0; i < p.graph.N; i++)
    {
        for (int j = 0; j < p.graph.N; j++)
        {
            if (p.graph.A[i][j] == VOCUNG)
                cout << 0 << "\t";
            else
                cout << p.graph.A[i][j] << "\t";
        }
        cout << endl;
    }
}


// Ham dat ten cac dinh cua do thi
string GetName(int v)
{
    switch (v)
    {
        case 0:
            return "V1";
        case 1:
            return "V2";
        case 2:
            return "V3";
        case 3:
            return "V4";
        case 4:
            return "V5";
        case 5:
            return "V6";
        case 6:
            return "V7";
        default:
            return "Unknown";
    }
}

// Kiem tra xem tap T da chua het cac dinh cua do thi hay chua
bool CheckFullT(Prim p)
{
    for (int i = 0; i < p.graph.N; i++)
    {
        if (!p.T[i]) return 0;
    }
    return 1;
}

/// Cau 4: Thuat toan Prim tim cay khung nho nhat
void RunPrim(Prim &p)
{
    p.truoc = new int[p.graph.N];
    p.dist = new int[p.graph.N];
    p.T = new int[p.graph.N];

    int s = p.start;
    // khoi tao nhan tam thoi cho cac dinh
    for (int v = 0; v < p.graph.N; v++)
    {
        p.dist[v] = VOCUNG;
        p.truoc[v] = -1;
        p.T[v] = FALSE;
    }
    p.dist[s] = 0;

    // Buoc lap
    while (!CheckFullT(p))
    {
        int u = -1, minp = VOCUNG;
        // Tim dinh u co nhan p.dist[u] nho nhat trong so cac dinh chua nam trong T
        for (int v = 0; v < p.graph.N; v++)
        {
            if (!p.T[v] && p.dist[v] < minp)
            {
                u = v;
                minp = p.dist[v];
            }
        }

        if (u == -1) break; // Do thi khong lien thong

        // Cho dinh tim duoc vao cay khung
        p.T[u] = TRUE;

        // Cap nhat nhan cho cac dinh ke voi u ma chua nam trong T
        for (int v = 0; v < p.graph.N; v++)
        {
            if (!p.T[v] && p.graph.A[u][v] != VOCUNG && p.graph.A[u][v] < p.dist[v])
            {
                p.dist[v] = p.graph.A[u][v];
                p.truoc[v] = u;
            }
        }
    }
}

void HienThiCayKhungNhoNhat(Prim p)
{
    int tongTrongSo = 0;
    cout << "Cay khung nho nhat cua do thi la:" << endl;
    for (int i = 0; i < p.graph.N; i++)
    {
        if (i != p.start)
        {
            if (p.truoc[i] == -1)
            {
                cout << "Do thi khong lien thong, khong co cay khung nho nhat!" << endl;
                return;
            }
            cout << "(" << GetName(p.truoc[i]) << ", " << GetName(i)
                 << ") = " << p.dist[i] << endl;
            tongTrongSo += p.dist[i];
        }
    }
    cout << "Tong trong so cay khung nho nhat la: " << tongTrongSo << endl;
}


/// Cau 5
int main()
{
    Prim p;
    Nhap(p);
    HienThi(p);
    RunPrim(p);
    HienThiCayKhungNhoNhat(p);

    for (int i = 0; i < p.graph.N; ++i)
    {
        delete[] p.graph.A[i];
    }
    delete[] p.graph.A;
    delete[] p.truoc;
    delete[] p.dist;
    delete[] p.T;

    return 0;
}