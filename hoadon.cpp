
#include <iostream>
#include <string>
#include <iomanip>
#include <utility>

using namespace std;

class Hoadon;

class NguoiBan {
    string HoTen;
    int ID;
    string DiaChi;
    string MaSoThue;
    string SDT;

public:
    NguoiBan();
    void nhap();
    void in() const;
};

NguoiBan::NguoiBan() {
    HoTen = "";
    ID = 0;
    DiaChi = "";
    MaSoThue = "";
    SDT = "";
}

void NguoiBan::nhap() {
    cout << "Nhap Ten Nguoi Ban: ";
    getline(cin >> ws, HoTen);
    cout << "Nhap ID: ";
    cin >> ID;
    cout << "Nhap Dia Chi: ";
    getline(cin >> ws, DiaChi);
    cout << "Nhap Ma So Thue: ";
    getline(cin >> ws, MaSoThue);
    cout << "Nhap So Dien Thoai: ";
    getline(cin >> ws, SDT);
}

void NguoiBan::in() const {
    cout << "Ten Nguoi Ban: " << HoTen << "\n";
    cout << "ID Nguoi Ban: " << ID << "\n";
    cout << "Dia Chi: " << DiaChi << "\n";
    cout << "Ma So Thue: " << MaSoThue << "\n";
    cout << "So Dien Thoai: " << SDT << "\n";
}

class NguoiMua {
    string HoTen;
    int ID;
    string DiaChi;
    string SDT;

public:
    NguoiMua();
    void nhap();
    void in() const;
};

NguoiMua::NguoiMua() {
    HoTen = "";
    ID = 0;
    DiaChi = "";
    SDT = "";
}

void NguoiMua::nhap() {
    cout << "Nhap Ten Nguoi Mua: ";
    getline(cin >> ws, HoTen);
    cout << "Nhap ID: ";
    cin >> ID;
    cout << "Nhap Dia Chi: ";
    getline(cin >> ws, DiaChi);
    cout << "Nhap So Dien Thoai: ";
    getline(cin >> ws, SDT);
}

void NguoiMua::in() const {
    cout << "Ten Nguoi Mua: " << HoTen << "\n";
    cout << "ID Nguoi Mua: " << ID << "\n";
    cout << "Dia Chi: " << DiaChi << "\n";
    cout << "So Dien Thoai: " << SDT << "\n";
}

class MatHang {
    string TenHang;
    int SoLuong;
    double DonGia;
    string DonViTinh;

public:
    MatHang();
    string getTenHang() const {
        return TenHang;
    }
    double ThanhTien() const {
        return SoLuong * DonGia;
    }
    void nhap();
    void in() const;
};

MatHang::MatHang() {
    TenHang = "";
    SoLuong = 0;
    DonGia = 0.0;
    DonViTinh = "";
}

void MatHang::nhap() {
    cout << "Nhap Ten Hang: ";
    getline(cin >> ws, TenHang);
    cout << "Nhap So Luong: ";
    cin >> SoLuong;
    cout << "Nhap Don Gia: ";
    cin >> DonGia;
    cout << "Nhap Don Vi Tinh: ";
    getline(cin >> ws, DonViTinh);
}

void MatHang::in() const {
    cout << left << setw(25) << TenHang
         << setw(12) << DonViTinh
         << right << setw(10) << SoLuong
         << setw(15) << fixed << setprecision(2) << DonGia
         << setw(18) << fixed << setprecision(2) << ThanhTien() << "\n";
}

class HoaDon {
    NguoiBan X;
    NguoiMua Y;
    int SoLoaiMatHang;
    MatHang* a;

public:
    HoaDon();
    ~HoaDon();
    void nhap();
    void in() const;
    void sapXep();
    int timkiem(const string& tenHang) const;
    double TongTien() const;
};

HoaDon::HoaDon() {
    SoLoaiMatHang = 0;
    a = nullptr;
}

HoaDon::~HoaDon() {
    delete[] a;
}

void HoaDon::nhap() {
    cout << "=== NHAP THONG TIN NGUOI BAN ===\n";
    X.nhap();
    cout << "\n=== NHAP THONG TIN NGUOI MUA ===\n";
    Y.nhap();

    do {
        cout << "\nNhap so loai mat hang: ";
        cin >> SoLoaiMatHang;
        if (SoLoaiMatHang <= 0) {
            cout << "So loai mat hang phai lon hon 0. Vui long nhap lai!\n";
        }
    } while (SoLoaiMatHang <= 0);

    delete[] a;
    a = new MatHang[SoLoaiMatHang];

    for (int i = 0; i < SoLoaiMatHang; i++) {
        cout << "\n--- Nhap mat hang thu " << i + 1 << " ---\n";
        a[i].nhap();
    }
}

void HoaDon::sapXep() {
    for (int i = 0; i < SoLoaiMatHang - 1; i++) {
        for (int j = i + 1; j < SoLoaiMatHang; j++) {
            if (a[i].ThanhTien() < a[j].ThanhTien()) {
                swap(a[i], a[j]);
            }
        }
    }
}

int HoaDon::timkiem(const string& tenHang) const {
    for (int i = 0; i < SoLoaiMatHang; i++) {
        if (a[i].getTenHang() == tenHang) {
            return i;
        }
    }
    return -1;
}

double HoaDon::TongTien() const {
    double tong = 0.0;
    for (int i = 0; i < SoLoaiMatHang; i++) {
        tong += a[i].ThanhTien();
    }
    return tong;
}

void HoaDon::in() const {
    cout << "\n================================================================================\n";
    cout << "                                 HOA DON BAN HANG                               \n";
    cout << "================================================================================\n";
    cout << "[THONG TIN NGUOI BAN]\n";
    X.in();

    cout << "\n[THONG TIN NGUOI MUA]\n";
    Y.in();

    cout << "\n[DANH SACH MAT HANG]\n";
    cout << left << setw(25) << "Ten Hang"
         << setw(12) << "Don Vi"
         << right << setw(10) << "So Luong"
         << setw(15) << "Don Gia"
         << setw(18) << "Thanh Tien" << "\n";
    cout << string(80, '-') << "\n";

    for (int i = 0; i < SoLoaiMatHang; i++) {
        a[i].in();
    }

    cout << string(80, '-') << "\n";
    cout << right << setw(62) << "TONG TIEN: "
         << setw(18) << fixed << setprecision(2) << TongTien() << "\n";
    cout << "================================================================================\n";
}

int main() {
    HoaDon a;
    a.nhap();
    a.sapXep();
    a.in();

    string tenCanTim;
    cout << "\nNhap ten mat hang can tim: ";
    getline(cin >> ws, tenCanTim);

    int viTri = a.timkiem(tenCanTim);
    if (viTri != -1) {
        cout << "Tim thay mat hang \"" << tenCanTim << "\" tai vi tri thu " << viTri + 1 << ".\n";
    } else {
        cout << "Khong tim thay mat hang \"" << tenCanTim << "\".\n";
    }
    return 0;
}
