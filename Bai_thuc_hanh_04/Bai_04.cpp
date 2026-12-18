#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <limits>
using namespace std;

int nhap_so(const string& loi_nhac) {
    int x;
    while (true) {
        cout << loi_nhac;
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        cout << "Gia tri khong hop le! Vui long nhap so nguyen.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int nhap_so_trong_khoang(const string& loi_nhac, int min_val, int max_val) {
    while (true) {
        int x = nhap_so(loi_nhac);
        if (x >= min_val && x <= max_val) {
            return x;
        }
        cout << "Vui long nhap gia tri trong khoang [" << min_val << " - " << max_val << "].\n";
    }
}

char nhap_kich_thuoc() {
    char kt;
    while (true) {
        cout << "Kich thuoc (S/M/L): ";
        if (cin >> kt) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            kt = static_cast<char>(toupper(static_cast<unsigned char>(kt)));
            if (kt == 'S' || kt == 'M' || kt == 'L') {
                return kt;
            }
        } else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cout << "Kich thuoc khong hop le! Chi nhap S, M hoac L.\n";
    }
}

string chon_loai_xe() {
    cout << "Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ";
    int loai_chon = nhap_so_trong_khoang("", 1, 3);
    if (loai_chon == 1) return "Car";
    if (loai_chon == 2) return "Motorcycle";
    return "Bicycle";
}

// Lop co so truu tuong (Abstract Base Class)
class phuong_tien {
protected:
    int ma_xe;
    int gio_vao;
    int tg_do;

    double tinh_phi_theo_don_gia(double gia) const {
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) || (gio_vao >= 15 && gio_vao <= 18);
        double tong = 0.0;
        for (int h = 0; h < tg_do; ++h) {
            if (h < 2) tong += gia * (cao_diem ? 1.30 : 0.95);
            else       tong += gia * 0.90;
        }
        return tong;
    }

public:
    phuong_tien(int ma, int gio, int tg)
        : ma_xe(ma), gio_vao(gio), tg_do(tg) {}

    virtual ~phuong_tien() {}

    int lay_ma_xe() const { return ma_xe; }
    int lay_gio_vao() const { return gio_vao; }
    int lay_tg_do() const { return tg_do; }

    void dat_ma_xe(int ma) { ma_xe = ma; }
    void dat_gio_vao(int gio) { gio_vao = gio; }
    void dat_tg_do(int tg) { tg_do = tg; }

    virtual double tinh_phi() const = 0;
    virtual void hien_thi() const = 0;
    virtual string lay_loai_xe() const = 0;
    virtual phuong_tien* clone() const = 0;
};

class Car : public phuong_tien {
private:
    int so_cho_ngoi;

public:
    Car(int ma, int gio, int tg, int cho_ngoi)
        : phuong_tien(ma, gio, tg), so_cho_ngoi(cho_ngoi) {}

    double tinh_phi() const override {
        return tinh_phi_theo_don_gia(6.0);
    }

    void hien_thi() const override {
        cout << "  ID: " << ma_xe << " | Car (" << so_cho_ngoi << " cho)"
             << " | " << gio_vao << "h | " << tg_do << "h"
             << " | Phi: $" << fixed << setprecision(2) << tinh_phi() << "\n";
    }

    string lay_loai_xe() const override {
        return "Car";
    }

    phuong_tien* clone() const override {
        return new Car(*this);
    }
};

class Motorcycle : public phuong_tien {
private:
    int dung_tich_xi_lanh;

public:
    Motorcycle(int ma, int gio, int tg, int phan_khoi)
        : phuong_tien(ma, gio, tg), dung_tich_xi_lanh(phan_khoi) {}

    double tinh_phi() const override {
        return tinh_phi_theo_don_gia(4.0);
    }

    void hien_thi() const override {
        cout << "  ID: " << ma_xe << " | Motorcycle (" << dung_tich_xi_lanh << "cc)"
             << " | " << gio_vao << "h | " << tg_do << "h"
             << " | Phi: $" << fixed << setprecision(2) << tinh_phi() << "\n";
    }

    string lay_loai_xe() const override {
        return "Motorcycle";
    }

    phuong_tien* clone() const override {
        return new Motorcycle(*this);
    }
};

class Bicycle : public phuong_tien {
private:
    bool la_xe_dien;

public:
    Bicycle(int ma, int gio, int tg, bool xe_dien)
        : phuong_tien(ma, gio, tg), la_xe_dien(xe_dien) {}

    double tinh_phi() const override {
        return tinh_phi_theo_don_gia(2.0);
    }

    void hien_thi() const override {
        cout << "  ID: " << ma_xe << " | Bicycle ("
             << (la_xe_dien ? "Xe dap dien" : "Xe dap thuong") << ")"
             << " | " << gio_vao << "h | " << tg_do << "h"
             << " | Phi: $" << fixed << setprecision(2) << tinh_phi() << "\n";
    }

    string lay_loai_xe() const override {
        return "Bicycle";
    }

    phuong_tien* clone() const override {
        return new Bicycle(*this);
    }
};

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int suc_chua;
    int tong_xe;
    phuong_tien** pt;

    void resize(int newCapacity);

public:
    bai_xe();
    bai_xe(int ma, char kt);
    bai_xe(const bai_xe& other);
    bai_xe& operator=(const bai_xe& other);
    ~bai_xe();

    int lay_ma() const;
    char lay_kich_thuoc() const;
    int lay_suc_chua() const;
    int lay_tong_xe() const;
    bool da_day() const;
    bool them(phuong_tien* v);
    bool xoa(int ma_xe);
    int tim_xe(int ma_xe) const;
    bool chua(int ma_xe) const;
    void hien_thi() const;
    bool co_loai(const string& loai, int& dem, double& tong) const;
    void hien_thi_theo_loai(const string& loai) const;
};

bai_xe::bai_xe() : ma_bai(0), kich_thuoc('S'), suc_chua(1), tong_xe(0), pt(nullptr) {
    pt = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        pt[i] = nullptr;
    }
}

bai_xe::bai_xe(int ma, char kt) : ma_bai(ma), kich_thuoc(kt), tong_xe(0), pt(nullptr) {
    suc_chua = (kich_thuoc == 'S') ? 1 : (kich_thuoc == 'M') ? 2 : 3;
    pt = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        pt[i] = nullptr;
    }
}

bai_xe::bai_xe(const bai_xe& other)
    : ma_bai(other.ma_bai), kich_thuoc(other.kich_thuoc),
      suc_chua(other.suc_chua), tong_xe(other.tong_xe), pt(nullptr) {
    pt = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        if (i < tong_xe && other.pt[i] != nullptr) {
            pt[i] = other.pt[i]->clone();
        } else {
            pt[i] = nullptr;
        }
    }
}

bai_xe& bai_xe::operator=(const bai_xe& other) {
    if (this == &other) {
        return *this;
    }
    for (int i = 0; i < suc_chua; ++i) {
        delete pt[i];
        pt[i] = nullptr;
    }
    delete[] pt;
    pt = nullptr;

    ma_bai = other.ma_bai;
    kich_thuoc = other.kich_thuoc;
    suc_chua = other.suc_chua;
    tong_xe = other.tong_xe;

    pt = new phuong_tien*[suc_chua];
    for (int i = 0; i < suc_chua; ++i) {
        if (i < tong_xe && other.pt[i] != nullptr) {
            pt[i] = other.pt[i]->clone();
        } else {
            pt[i] = nullptr;
        }
    }
    return *this;
}

bai_xe::~bai_xe() {
    if (pt != nullptr) {
        for (int i = 0; i < suc_chua; ++i) {
            delete pt[i];
            pt[i] = nullptr;
        }
        delete[] pt;
        pt = nullptr;
    }
}

void bai_xe::resize(int newCapacity) {
    phuong_tien** moi = new phuong_tien*[newCapacity];
    for (int i = 0; i < newCapacity; ++i) {
        moi[i] = (i < tong_xe) ? pt[i] : nullptr;
    }
    delete[] pt;
    pt = moi;
    suc_chua = newCapacity;
}

int bai_xe::lay_ma() const { return ma_bai; }
char bai_xe::lay_kich_thuoc() const { return kich_thuoc; }
int bai_xe::lay_suc_chua() const { return suc_chua; }
int bai_xe::lay_tong_xe() const { return tong_xe; }

bool bai_xe::da_day() const {
    return tong_xe >= suc_chua;
}

bool bai_xe::them(phuong_tien* v) {
    if (v == nullptr) return false;
    if (tong_xe == suc_chua) {
        resize(suc_chua * 2);
    }
    pt[tong_xe] = v;
    tong_xe++;
    return true;
}

int bai_xe::tim_xe(int ma_xe) const {
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i] != nullptr && pt[i]->lay_ma_xe() == ma_xe) {
            return i;
        }
    }
    return -1;
}

bool bai_xe::xoa(int ma_xe) {
    int idx = tim_xe(ma_xe);
    if (idx == -1) return false;

    delete pt[idx];
    for (int i = idx; i < tong_xe - 1; ++i) {
        pt[i] = pt[i + 1];
    }
    pt[tong_xe - 1] = nullptr;
    tong_xe--;
    return true;
}

bool bai_xe::chua(int ma_xe) const {
    return tim_xe(ma_xe) != -1;
}

void bai_xe::hien_thi() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << tong_xe << "/" << suc_chua << " xe\n";
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i] != nullptr) {
            pt[i]->hien_thi();
        }
    }
}

void bai_xe::hien_thi_theo_loai(const string& loai) const {
    int dem_loai = 0;
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i] != nullptr && pt[i]->lay_loai_xe() == loai) {
            dem_loai++;
        }
    }
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << dem_loai << "/" << suc_chua << " xe (" << loai << ")\n";
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i] != nullptr && pt[i]->lay_loai_xe() == loai) {
            pt[i]->hien_thi();
        }
    }
}

bool bai_xe::co_loai(const string& loai, int& dem, double& tong) const {
    dem = 0;
    tong = 0.0;
    for (int i = 0; i < tong_xe; ++i) {
        if (pt[i] != nullptr && pt[i]->lay_loai_xe() == loai) {
            dem++;
            tong += pt[i]->tinh_phi();
        }
    }
    return dem > 0;
}

class SystemInterface {
private:
    int suc_chua_bai;
    int tong_bai;
    bai_xe** bai;

    void resizeSystem(int newCapacity);

public:
    SystemInterface();
    SystemInterface(const SystemInterface& other);
    SystemInterface& operator=(const SystemInterface& other);
    ~SystemInterface();

    void runMenu();
    bool co_trung_bai(int ID) const;
    bool co_trung_xe(int ID) const;
    int sinh_ma_bai() const;
    int sinh_ma_xe() const;
};

SystemInterface::SystemInterface() : suc_chua_bai(5), tong_bai(0), bai(nullptr) {
    bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        bai[i] = nullptr;
    }
}

SystemInterface::SystemInterface(const SystemInterface& other)
    : suc_chua_bai(other.suc_chua_bai), tong_bai(other.tong_bai), bai(nullptr) {
    bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        if (i < tong_bai && other.bai[i] != nullptr) {
            bai[i] = new bai_xe(*other.bai[i]);
        } else {
            bai[i] = nullptr;
        }
    }
}

SystemInterface& SystemInterface::operator=(const SystemInterface& other) {
    if (this == &other) {
        return *this;
    }
    for (int i = 0; i < suc_chua_bai; ++i) {
        delete bai[i];
        bai[i] = nullptr;
    }
    delete[] bai;
    bai = nullptr;

    suc_chua_bai = other.suc_chua_bai;
    tong_bai = other.tong_bai;
    bai = new bai_xe*[suc_chua_bai];
    for (int i = 0; i < suc_chua_bai; ++i) {
        if (i < tong_bai && other.bai[i] != nullptr) {
            bai[i] = new bai_xe(*other.bai[i]);
        } else {
            bai[i] = nullptr;
        }
    }
    return *this;
}

SystemInterface::~SystemInterface() {
    if (bai != nullptr) {
        for (int i = 0; i < suc_chua_bai; ++i) {
            delete bai[i];
            bai[i] = nullptr;
        }
        delete[] bai;
        bai = nullptr;
    }
}

void SystemInterface::resizeSystem(int newCapacity) {
    bai_xe** moi = new bai_xe*[newCapacity];
    for (int i = 0; i < newCapacity; ++i) {
        moi[i] = (i < tong_bai) ? bai[i] : nullptr;
    }
    delete[] bai;
    bai = moi;
    suc_chua_bai = newCapacity;
}

bool SystemInterface::co_trung_bai(int ID) const {
    for (int i = 0; i < tong_bai; ++i) {
        if (bai[i] != nullptr && bai[i]->lay_ma() == ID) return true;
    }
    return false;
}

bool SystemInterface::co_trung_xe(int ID) const {
    for (int i = 0; i < tong_bai; ++i) {
        if (bai[i] != nullptr && bai[i]->chua(ID)) return true;
    }
    return false;
}

int SystemInterface::sinh_ma_bai() const {
    int ID;
    do {
        ID = rand() % 9000 + 1000;
    } while (co_trung_bai(ID));
    return ID;
}

int SystemInterface::sinh_ma_xe() const {
    int ID;
    do {
        ID = rand() % 9000 + 1000;
    } while (co_trung_xe(ID));
    return ID;
}

void SystemInterface::runMenu() {
    int chon = 0;
    int ma_bai, ma_xe, gio, tg, pos, dem, d;
    char kt;
    string loai;
    string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};
    bool ok;
    double tong, s;

    while (chon != 9) {
        cout << "\n===== QUAN LY BAI DO XE (GIAI DOAN 4) =====\n";
        cout << "1. Tao bai do\n";
        cout << "2. Them xe\n";
        cout << "3. Xoa bai do\n";
        cout << "4. Lay xe ra\n";
        cout << "5. Hien thi tat ca bai do\n";
        cout << "6. Hien thi xe theo bai\n";
        cout << "7. Liet ke xe theo loai\n";
        cout << "8. Bao cao phi trung binh\n";
        cout << "9. Thoat\n";
        chon = nhap_so("Chon: ");

        switch (chon) {
        case 1:
            if (tong_bai == suc_chua_bai) {
                resizeSystem(suc_chua_bai * 2);
                cout << "He thong da tu dong mo rong suc chua len " << suc_chua_bai << " bai.\n";
            }
            ma_bai = nhap_so("Ma bai: ");
            kt = nhap_kich_thuoc();
            if (co_trung_bai(ma_bai)) {
                ma_bai = sinh_ma_bai();
                cout << "Canh bao: Ma bai da ton tai! Tu dong gan ma ngau nhien: " << ma_bai << "\n";
            }
            bai[tong_bai] = new bai_xe(ma_bai, kt);
            tong_bai++;
            cout << "Da tao bai " << ma_bai << "\n";
            break;

        case 2: {
            if (tong_bai == 0) {
                cout << "Chua co bai do nao trong he thong!\n";
                break;
            }
            int loai_chon = nhap_so_trong_khoang("Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ", 1, 3);
            ma_xe = nhap_so("Ma xe: ");
            gio = nhap_so_trong_khoang("Gio vao (0-23): ", 0, 23);
            tg = nhap_so_trong_khoang("Thoi luong (1-23): ", 1, 23);
            if (co_trung_xe(ma_xe)) {
                ma_xe = sinh_ma_xe();
                cout << "Canh bao: Ma xe da ton tai! Tu dong gan ma ngau nhien: " << ma_xe << "\n";
            }

            phuong_tien* xe_moi = nullptr;
            if (loai_chon == 1) {
                int cho_ngoi = nhap_so_trong_khoang("So cho ngoi (2-50): ", 2, 50);
                xe_moi = new Car(ma_xe, gio, tg, cho_ngoi);
            } else if (loai_chon == 2) {
                int phan_khoi = nhap_so_trong_khoang("Dung tich xi-lanh (cc, 50-2000): ", 50, 2000);
                xe_moi = new Motorcycle(ma_xe, gio, tg, phan_khoi);
            } else {
                int dien = nhap_so_trong_khoang("Xe dap dien? (1. Co, 0. Khong): ", 0, 1);
                xe_moi = new Bicycle(ma_xe, gio, tg, dien == 1);
            }

            int idx_dich = -1;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i] != nullptr && !bai[i]->da_day()) {
                    idx_dich = i;
                    break;
                }
            }
            if (idx_dich == -1) {
                idx_dich = 0;
                cout << "Tat ca bai dang day -> Tu dong mo rong suc chua bai "
                     << bai[idx_dich]->lay_ma() << ".\n";
            }

            bai[idx_dich]->them(xe_moi);
            cout << "Da them xe " << ma_xe << " vao bai " << bai[idx_dich]->lay_ma()
                 << " | Phi: $" << fixed << setprecision(2) << xe_moi->tinh_phi() << "\n";
            break;
        }

        case 3:
            ma_bai = nhap_so("Ma bai can xoa: ");
            pos = -1;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i] != nullptr && bai[i]->lay_ma() == ma_bai) {
                    pos = i;
                    break;
                }
            }
            if (pos != -1) {
                delete bai[pos];
                for (int i = pos; i < tong_bai - 1; ++i) {
                    bai[i] = bai[i + 1];
                }
                bai[tong_bai - 1] = nullptr;
                tong_bai--;
                cout << "Da xoa bai " << ma_bai << "\n";
            } else {
                cout << "Khong tim thay bai do " << ma_bai << "\n";
            }
            break;

        case 4:
            ma_xe = nhap_so("Ma xe can lay ra: ");
            ok = false;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i] != nullptr && bai[i]->xoa(ma_xe)) {
                    ok = true;
                    cout << "Da lay xe " << ma_xe << " ra khoi bai " << bai[i]->lay_ma() << "\n";
                    break;
                }
            }
            if (!ok) {
                cout << "Khong tim thay xe " << ma_xe << "\n";
            }
            break;

        case 5:
            if (tong_bai == 0) {
                cout << "Chua co bai do nao!\n";
                break;
            }
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i] != nullptr) {
                    bai[i]->hien_thi();
                }
            }
            break;

        case 6:
            ma_bai = nhap_so("Ma bai: ");
            ok = false;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i] != nullptr && bai[i]->lay_ma() == ma_bai) {
                    bai[i]->hien_thi();
                    ok = true;
                    break;
                }
            }
            if (!ok) {
                cout << "Khong tim thay bai do " << ma_bai << "\n";
            }
            break;

        case 7:
            loai = chon_loai_xe();
            ok = false;
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i] != nullptr && bai[i]->co_loai(loai, dem, tong)) {
                    bai[i]->hien_thi_theo_loai(loai);
                    ok = true;
                }
            }
            if (!ok) {
                cout << "Khong co xe loai " << loai << " nao trong he thong.\n";
            }
            break;

        case 8:
            if (tong_bai == 0) {
                cout << "Chua co bai do nao!\n";
                break;
            }
            cout << "--- Toan he thong ---\n";
            for (int t = 0; t < 3; ++t) {
                dem = 0;
                tong = 0.0;
                for (int i = 0; i < tong_bai; ++i) {
                    if (bai[i] != nullptr) {
                        bai[i]->co_loai(loai_arr[t], d, s);
                        dem += d;
                        tong += s;
                    }
                }
                cout << loai_arr[t] << ": ";
                if (dem == 0) cout << "khong co xe\n";
                else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
            }
            cout << "--- Chi tiet theo tung bai ---\n";
            for (int i = 0; i < tong_bai; ++i) {
                if (bai[i] == nullptr) continue;
                cout << "Bai " << bai[i]->lay_ma() << " [" << bai[i]->lay_kich_thuoc() << "]:\n";
                for (int t = 0; t < 3; ++t) {
                    bai[i]->co_loai(loai_arr[t], d, s);
                    cout << "  " << loai_arr[t] << ": ";
                    if (d == 0) cout << "khong co xe\n";
                    else cout << d << " xe | TB: $" << fixed << setprecision(2) << s / d << "\n";
                }
            }
            break;

        case 9:
            cout << "Dang giai phong bo nho va thoat...\n";
            break;

        default:
            cout << "Lua chon khong hop le! Vui long chon tu 1 den 9.\n";
            break;
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
