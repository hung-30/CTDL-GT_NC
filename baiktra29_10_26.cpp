#include <cmath>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <utility>

using namespace std;

const double EPS = 1e-6;

// Cau 1: Dinh nghia cau truc ngay thang nam va cau truc hang hoa
struct Ngay {
    int ngay;
    int thang;
    int nam;
};

struct HangHoa {
    string maHang;
    string tenHang;
    Ngay ngayXuat;
    double giaXuat; // Don vi: trieu dong
};

// Ham ho tro nhap ngay theo dinh dang dd/mm/yyyy 
Ngay nhapNgay() {
    Ngay d = {1, 1, 2000};
    string s;
    while (true) {
        getline(cin, s);
        if (sscanf(s.c_str(), "%d/%d/%d", &d.ngay, &d.thang, &d.nam) == 3 ||
            sscanf(s.c_str(), "%d %d %d", &d.ngay, &d.thang, &d.nam) == 3) {
            if (d.ngay >= 1 && d.ngay <= 31 && d.thang >= 1 && d.thang <= 12 && d.nam > 0) {
                return d;
            }
        }
        cout << "Ngay khong hop le. Vui long nhap lai (dd/mm/yyyy): ";
    }
}

// Cau 2: Ham nhap vao mot mang gom n hang hoa
void nhapMang(HangHoa a[], int &n) {
    do {
        cout << "Nhap so luong hang hoa (n > 0): ";
        cin >> n;
        if (cin.fail() || n <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "So luong khong hop le! Vui long nhap lai.\n";
            n = 0;
        }
    } while (n <= 0);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < n; i++) {
        cout << "\n--- Nhap thong tin hang hoa thu " << i + 1 << " ---\n";
        cout << "Ma hang hoa: ";
        getline(cin, a[i].maHang);

        cout << "Ten hang hoa: ";
        getline(cin, a[i].tenHang);

        cout << "Ngay xuat hang (dd/mm/yyyy): ";
        a[i].ngayXuat = nhapNgay();

        cout << "Gia xuat hang (trieu dong): ";
        while (!(cin >> a[i].giaXuat) || a[i].giaXuat < 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Gia xuat khong hop le. Nhap lai: ";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Ham ho tro in 1 hang hoa
void xuatMotHangHoa(const HangHoa &hh) {
    cout << left << setw(12) << hh.maHang
         << setw(25) << hh.tenHang
         << right << setfill('0') << setw(2) << hh.ngayXuat.ngay << "/"
         << setw(2) << hh.ngayXuat.thang << "/"
         << setw(4) << hh.ngayXuat.nam << setfill(' ')
         << "      "
         << right << setw(12) << fixed << setprecision(2) << hh.giaXuat << "\n";
}

// Cau 3: Ham xuat ra mang n hang hoa
void xuatMang(const HangHoa a[], int n) {
    if (n <= 0) {
        cout << "Danh sach hang hoa rong!\n";
        return;
    }
    cout << left << setw(12) << "Ma hang"
         << setw(25) << "Ten hang"
         << setw(16) << "Ngay xuat"
         << right << setw(12) << "Gia (trieu)" << "\n";
    cout << string(65, '-') << "\n";
    for (int i = 0; i < n; i++) {
        xuatMotHangHoa(a[i]);
    }
}

// Cau 4: Sap xep nhanh (Quick Sort) tang dan theo gia xuat hang di
void quickSort(HangHoa a[], int left, int right) {
    if (left >= right) return;
    double pivot = a[(left + right) / 2].giaXuat;
    int i = left, j = right;
    while (i <= j) {
        while (a[i].giaXuat < pivot) i++;
        while (a[j].giaXuat > pivot) j--;
        if (i <= j) {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }
    if (left < j) quickSort(a, left, j);
    if (i < right) quickSort(a, i, right);
}

// Cau 5: Tim kiem nhi phan (Chia de tri) tim vi tri hang hoa co gia xuat bang X
int binarySearch(const HangHoa a[], int left, int right, double x) {
    if (left > right) return -1;
    int mid = left + (right - left) / 2;
    if (fabs(a[mid].giaXuat - x) < EPS) {
        return mid;
    }
    if (a[mid].giaXuat > x) {
        return binarySearch(a, left, mid - 1, x);
    }
    return binarySearch(a, mid + 1, right, x);
}

// Hien thi tat ca hang hoa co gia xuat bang X (mang da duoc sap xep tang dan)
void timKiemTheoGia(const HangHoa a[], int n, double x) {
    int pos = binarySearch(a, 0, n - 1, x);
    if (pos == -1) {
        cout << "Khong tim thay hang hoa nao co gia xuat bang "
             << fixed << setprecision(2) << x << " trieu dong.\n";
        return;
    }

    // Mo rong sang trai va phai de tim tat ca cac phan tu co gia bang X
    int l = pos;
    while (l > 0 && fabs(a[l - 1].giaXuat - x) < EPS) {
        l--;
    }
    int r = pos;
    while (r < n - 1 && fabs(a[r + 1].giaXuat - x) < EPS) {
        r++;
    }

    cout << "\nCac hang hoa co gia xuat bang "
         << fixed << setprecision(2) << x << " trieu dong:\n";
    cout << left << setw(12) << "Ma hang"
         << setw(25) << "Ten hang"
         << setw(16) << "Ngay xuat"
         << right << setw(12) << "Gia (trieu)" << "\n";
    cout << string(65, '-') << "\n";
    for (int i = l; i <= r; i++) {
        xuatMotHangHoa(a[i]);
    }
}

// Cau 6: Ham chinh
int main() {
    const int MAX_N = 1000;
    HangHoa ds[MAX_N];
    int n = 0;

    // 1. Nhap vao n hang hoa va hien thi cac hang hoa vua nhap
    nhapMang(ds, n);
    cout << "\n=== DANH SACH HANG HOA VUA NHAP ===\n";
    xuatMang(ds, n);

    // 2. Sap xep n hang hoa theo chieu tang dan cua gia xuat hang di
    quickSort(ds, 0, n - 1);
    cout << "\n=== DANH SACH SAU KHI SAP XEP TANG DAN THEO GIA XUAT ===\n";
    xuatMang(ds, n);

    // 3. Tim kiem va hien thi cac hang hoa co gia xuat bang X
    double x;
    cout << "\nNhap gia xuat X can tim (trieu dong): ";
    cin >> x;
    timKiemTheoGia(ds, n, x);

    return 0;
}