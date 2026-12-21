#include <iostream>
using namespace std;

const int N = 11;
const int M = 13;

const char* TEN[N + 1] = {
    "", "Hà Nội", "Bắc Ninh", "Bắc Giang", "Uông Bí", "Hải Phòng",
    "Hải Dương", "Hưng Yên", "Phủ Lý", "Hòa Bình", "Sơn Tây", "Thái Nguyên"
};

const int CANH[M][2] = {
    {1, 6}, {6, 7}, {7, 8}, {8, 1},
    {1, 9}, {1, 10}, {1, 11}, {1, 2},
    {2, 3}, {3, 4}, {2, 4},
    {4, 5}, {6, 5}
};

void inSo(int x) {
    if (x < 10) cout << "  " << x;
    else cout << " " << x;
}

// ==================== CÁCH 1: MA TRẬN KỀ ====================
void taoMaTran(int a[N + 1][N + 1]) {
    for (int i = 0; i <= N; i++)
        for (int j = 0; j <= N; j++)
            a[i][j] = 0;

    for (int k = 0; k < M; k++) {
        int u = CANH[k][0], v = CANH[k][1];
        a[u][v] = 1;
        a[v][u] = 1;
    }
}

void inMaTran(int a[N + 1][N + 1]) {
    cout << "    ";
    for (int j = 1; j <= N; j++) inSo(j);
    cout << "\n";

    for (int i = 1; i <= N; i++) {
        inSo(i);
        cout << " ";
        for (int j = 1; j <= N; j++) inSo(a[i][j]);
        cout << "   " << TEN[i] << "\n";
    }
}

void bfsMaTran(int a[N + 1][N + 1], int batDau) {
    bool daTham[N + 1] = {false};
    int hangDoi[N];
    int dau = 0, cuoi = 0;

    hangDoi[cuoi++] = batDau;
    daTham[batDau] = true;

    while (dau < cuoi) {
        if (dau > 0) cout << ", ";
        int u = hangDoi[dau++];
        cout << TEN[u] << "(" << u << ")";

        for (int v = 1; v <= N; v++) {
            if (a[u][v] == 1 && !daTham[v]) {
                daTham[v] = true;
                hangDoi[cuoi++] = v;
            }
        }
    }
    cout << "\n";
}

// ================ CÁCH 2: DANH SÁCH LIÊN KẾT ================
struct Node {
    int dinh;
    Node* tiep;
};

void chenDinhKe(Node*& dauDS, int v) {
    Node* moi = new Node;
    moi->dinh = v;

    if (dauDS == NULL || dauDS->dinh > v) {
        moi->tiep = dauDS;
        dauDS = moi;
        return;
    }

    Node* p = dauDS;
    while (p->tiep != NULL && p->tiep->dinh < v) p = p->tiep;
    moi->tiep = p->tiep;
    p->tiep = moi;
}

void taoDanhSach(Node* ds[N + 1]) {
    for (int i = 0; i <= N; i++) ds[i] = NULL;

    for (int k = 0; k < M; k++) {
        int u = CANH[k][0], v = CANH[k][1];
        chenDinhKe(ds[u], v);
        chenDinhKe(ds[v], u);
    }
}

void inDanhSach(Node* ds[N + 1]) {
    for (int i = 1; i <= N; i++) {
        inSo(i);
        cout << " (" << TEN[i] << ")";
        for (Node* p = ds[i]; p != NULL; p = p->tiep)
            cout << " -> " << p->dinh;
        cout << "\n";
    }
}

void bfsDanhSach(Node* ds[N + 1], int batDau) {
    bool daTham[N + 1] = {false};
    int hangDoi[N];
    int dau = 0, cuoi = 0;

    hangDoi[cuoi++] = batDau;
    daTham[batDau] = true;

    while (dau < cuoi) {
        if (dau > 0) cout << ", ";
        int u = hangDoi[dau++];
        cout << TEN[u] << "(" << u << ")";

        for (Node* p = ds[u]; p != NULL; p = p->tiep) {
            int v = p->dinh;
            if (!daTham[v]) {
                daTham[v] = true;
                hangDoi[cuoi++] = v;
            }
        }
    }
    cout << "\n";
}

void giaiPhong(Node* ds[N + 1]) {
    for (int i = 1; i <= N; i++) {
        while (ds[i] != NULL) {
            Node* xoa = ds[i];
            ds[i] = xoa->tiep;
            delete xoa;
        }
    }
}

int main() {
    const int HA_NOI = 1;

    int maTran[N + 1][N + 1];
    taoMaTran(maTran);

    Node* dsKe[N + 1];
    taoDanhSach(dsKe);

    cout << "===== CÁCH 1: MA TRẬN KỀ =====\n";
    inMaTran(maTran);
    cout << "\nBFS từ Hà Nội:\n";
    bfsMaTran(maTran, HA_NOI);

    cout << "\n===== CÁCH 2: DANH SÁCH LIÊN KẾT =====\n";
    inDanhSach(dsKe);
    cout << "\nBFS từ Hà Nội:\n";
    bfsDanhSach(dsKe, HA_NOI);

    giaiPhong(dsKe);
    return 0;
}
