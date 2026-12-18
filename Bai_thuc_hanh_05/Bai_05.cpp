#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <limits>
using namespace std;

int nhap_so(const string& loi_nhac) {
    int x;
    cout << loi_nhac;
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Du lieu nhap vao phai la so nguyen!");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

int nhap_so_trong_khoang(const string& loi_nhac, int min_val, int max_val, const string& err_msg) {
    int x = nhap_so(loi_nhac);
    if (x < min_val || x > max_val) {
        throw invalid_argument(err_msg);
    }
    return x;
}

char nhap_kich_thuoc() {
    char kt;
    cout << "Kich thuoc (S/M/L): ";
    if (!(cin >> kt)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw invalid_argument("Kich thuoc bai khong hop le!");
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    kt = static_cast<char>(toupper(static_cast<unsigned char>(kt)));
    if (kt != 'S' && kt != 'M' && kt != 'L') {
        throw invalid_argument("Kich thuoc chi duoc phep la S, M hoac L!");
    }
    return kt;
}

string chon_loai_xe() {
    int loai_chon = nhap_so_trong_khoang(
        "Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ", 1, 3,
        "Lua chon loai xe khong hop le!");
    if (loai_chon == 1) return "Car";
    if (loai_chon == 2) return "Motorcycle";
    return "Bicycle";
}

// Lop co so truu tuong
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

    virtual ~phuong_tien() = default;

    int lay_ma_xe() const { return ma_xe; }
    int lay_gio_vao() const { return gio_vao; }
    int lay_tg_do() const { return tg_do; }

    void dat_ma_xe(int ma) { ma_xe = ma; }
    void dat_gio_vao(int gio) { gio_vao = gio; }
    void dat_tg_do(int tg) { tg_do = tg; }

    virtual double tinh_phi() const = 0;
    virtual void hien_thi() const = 0;
    virtual string lay_loai_xe() const = 0;
    virtual string toFileFormat() const = 0;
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

    string toFileFormat() const override {
        return "CAR " + to_string(ma_xe) + " " + to_string(gio_vao) + " "
               + to_string(tg_do) + " " + to_string(so_cho_ngoi);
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

    string toFileFormat() const override {
        return "MOTORCYCLE " + to_string(ma_xe) + " " + to_string(gio_vao) + " "
               + to_string(tg_do) + " " + to_string(dung_tich_xi_lanh);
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

    string toFileFormat() const override {
        return "BICYCLE " + to_string(ma_xe) + " " + to_string(gio_vao) + " "
               + to_string(tg_do) + " " + to_string(la_xe_dien ? 1 : 0);
    }
};

class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int suc_chua;
    vector<unique_ptr<phuong_tien>> pt;

public:
    bai_xe(int ma = 0, char kt = 'S')
        : ma_bai(ma), kich_thuoc(kt) {
        suc_chua = (kich_thuoc == 'S') ? 1 : (kich_thuoc == 'M') ? 2 : 3;
    }

    int lay_ma() const { return ma_bai; }
    char lay_kich_thuoc() const { return kich_thuoc; }
    int lay_suc_chua() const { return suc_chua; }
    int lay_tong_xe() const { return static_cast<int>(pt.size()); }
    bool da_day() const { return static_cast<int>(pt.size()) >= suc_chua; }
    const vector<unique_ptr<phuong_tien>>& lay_ds_xe() const { return pt; }

    bool them(unique_ptr<phuong_tien> v) {
        if (!v) return false;
        if (static_cast<int>(pt.size()) >= suc_chua) {
            suc_chua *= 2;
        }
        pt.push_back(std::move(v));
        return true;
    }

    bool xoa(int ma_xe) {
        for (size_t i = 0; i < pt.size(); ++i) {
            if (pt[i]->lay_ma_xe() == ma_xe) {
                pt.erase(pt.begin() + static_cast<ptrdiff_t>(i));
                return true;
            }
        }
        return false;
    }

    bool chua(int ma_xe) const {
        for (const auto& xe : pt) {
            if (xe->lay_ma_xe() == ma_xe) return true;
        }
        return false;
    }

    void hien_thi() const {
        cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
             << pt.size() << "/" << suc_chua << " xe\n";
        for (const auto& xe : pt) {
            xe->hien_thi();
        }
    }

    bool co_loai(const string& loai, int& dem, double& tong) const {
        dem = 0;
        tong = 0.0;
        for (const auto& xe : pt) {
            if (xe->lay_loai_xe() == loai) {
                dem++;
                tong += xe->tinh_phi();
            }
        }
        return dem > 0;
    }

    void hien_thi_theo_loai(const string& loai) const {
        int dem_loai = 0;
        for (const auto& xe : pt) {
            if (xe->lay_loai_xe() == loai) dem_loai++;
        }
        cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
             << dem_loai << "/" << suc_chua << " xe (" << loai << ")\n";
        for (const auto& xe : pt) {
            if (xe->lay_loai_xe() == loai) xe->hien_thi();
        }
    }
};

class SystemInterface {
private:
    vector<bai_xe> bai;
    const string ten_tep = "ParkingLotInfo.txt";

public:
    bool co_trung_bai(int ID) const {
        for (const auto& b : bai) {
            if (b.lay_ma() == ID) return true;
        }
        return false;
    }

    bool co_trung_xe(int ID) const {
        for (const auto& b : bai) {
            if (b.chua(ID)) return true;
        }
        return false;
    }

    int sinh_ma_bai() const {
        int ID;
        do {
            ID = rand() % 9000 + 1000;
        } while (co_trung_bai(ID));
        return ID;
    }

    int sinh_ma_xe() const {
        int ID;
        do {
            ID = rand() % 9000 + 1000;
        } while (co_trung_xe(ID));
        return ID;
    }

    void loadFromFile(const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) {
            throw runtime_error("Khong the mo tep " + filename + "!");
        }

        vector<bai_xe> ds_moi;
        string line;
        int line_num = 0;

        while (getline(fin, line)) {
            line_num++;
            if (line.empty()) continue;

            istringstream iss(line);
            string tag;
            iss >> tag;

            if (tag == "PARKING_LOT") {
                int id;
                char kt;
                if (!(iss >> id >> kt)) {
                    throw runtime_error("Loi dinh dang PARKING_LOT o dong " + to_string(line_num) + "!");
                }
                kt = static_cast<char>(toupper(static_cast<unsigned char>(kt)));
                if (kt != 'S' && kt != 'M' && kt != 'L') {
                    throw runtime_error("Kich thuoc bai khong hop le o dong " + to_string(line_num) + "!");
                }
                ds_moi.emplace_back(id, kt);
            } else if (tag == "CAR" || tag == "MOTORCYCLE" || tag == "BICYCLE") {
                if (ds_moi.empty()) {
                    throw runtime_error("Co phuong tien truoc khi khai bao PARKING_LOT o dong " + to_string(line_num) + "!");
                }
                int id, gio, tg;
                if (!(iss >> id >> gio >> tg) || gio < 0 || gio > 23 || tg < 1 || tg > 23) {
                    throw runtime_error("Thong tin xe khong hop le o dong " + to_string(line_num) + "!");
                }
                if (tag == "CAR") {
                    int cho;
                    if (!(iss >> cho) || cho < 1) {
                        throw runtime_error("So cho ngoi khong hop le o dong " + to_string(line_num) + "!");
                    }
                    ds_moi.back().them(make_unique<Car>(id, gio, tg, cho));
                } else if (tag == "MOTORCYCLE") {
                    int cc;
                    if (!(iss >> cc) || cc < 1) {
                        throw runtime_error("Dung tich xi-lanh khong hop le o dong " + to_string(line_num) + "!");
                    }
                    ds_moi.back().them(make_unique<Motorcycle>(id, gio, tg, cc));
                } else {
                    int dien;
                    if (!(iss >> dien) || (dien != 0 && dien != 1)) {
                        throw runtime_error("Trang thai xe dap dien khong hop le o dong " + to_string(line_num) + "!");
                    }
                    ds_moi.back().them(make_unique<Bicycle>(id, gio, tg, dien == 1));
                }
            } else {
                throw runtime_error("Tu khoa khong xac dinh o dong " + to_string(line_num) + "!");
            }
        }

        bai = std::move(ds_moi);
    }

    void saveToFile(const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) {
            throw runtime_error("Khong the mo tep " + filename + " de ghi!");
        }
        for (auto& b : bai) {
            fout << "PARKING_LOT " << b.lay_ma() << " " << b.lay_kich_thuoc() << "\n";
            for (auto& xe : b.lay_ds_xe()) {
                fout << xe->toFileFormat() << "\n";
            }
        }
    }

    void runMenu() {
        try {
            loadFromFile(ten_tep);
            cout << "Da tu dong nap du lieu tu " << ten_tep << ".\n";
        } catch (exception& e) {
            cout << "[THONG BAO]: " << e.what() << " Khoi tao he thong trong.\n";
        }

        int chon = 0;
        string loai_arr[3] = {"Car", "Motorcycle", "Bicycle"};

        while (chon != 10) {
            cout << "\n===== QUAN LY BAI DO XE (GIAI DOAN 5 - MODERN C++) =====\n";
            cout << "1. Tao bai do\n";
            cout << "2. Them xe\n";
            cout << "3. Xoa bai do\n";
            cout << "4. Lay xe ra\n";
            cout << "5. Hien thi tat ca bai do\n";
            cout << "6. Hien thi xe theo bai\n";
            cout << "7. Liet ke xe theo loai\n";
            cout << "8. Bao cao phi trung binh\n";
            cout << "9. Doc du lieu tu tep (" << ten_tep << ")\n";
            cout << "10. Luu du lieu ra tep & Thoat\n";

            try {
                chon = nhap_so("Chon: ");

                switch (chon) {
                case 1: {
                    int ma_bai = nhap_so("Ma bai: ");
                    char kt = nhap_kich_thuoc();
                    if (co_trung_bai(ma_bai)) {
                        ma_bai = sinh_ma_bai();
                        cout << "Canh bao: Ma bai da ton tai! Tu dong gan ma ngau nhien: " << ma_bai << "\n";
                    }
                    bai.emplace_back(ma_bai, kt);
                    cout << "Da tao bai " << ma_bai << "\n";
                    break;
                }

                case 2: {
                    if (bai.empty()) {
                        cout << "Chua co bai do nao trong he thong!\n";
                        break;
                    }
                    int loai_chon = nhap_so_trong_khoang(
                        "Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ", 1, 3,
                        "Lua chon loai xe khong hop le!");
                    int ma_xe = nhap_so("Ma xe: ");
                    int gio = nhap_so_trong_khoang(
                        "Gio vao (0-23): ", 0, 23, "Gio vao bai khong hop le!");
                    int tg = nhap_so_trong_khoang(
                        "Thoi luong (1-23): ", 1, 23, "Thoi luong do khong hop le!");

                    if (co_trung_xe(ma_xe)) {
                        ma_xe = sinh_ma_xe();
                        cout << "Canh bao: Ma xe da ton tai! Tu dong gan ma ngau nhien: " << ma_xe << "\n";
                    }

                    unique_ptr<phuong_tien> xe_moi;
                    if (loai_chon == 1) {
                        int cho_ngoi = nhap_so_trong_khoang(
                            "So cho ngoi (2-50): ", 2, 50, "So cho ngoi khong hop le!");
                        xe_moi = make_unique<Car>(ma_xe, gio, tg, cho_ngoi);
                    } else if (loai_chon == 2) {
                        int phan_khoi = nhap_so_trong_khoang(
                            "Dung tich xi-lanh (cc, 50-2000): ", 50, 2000, "Dung tich xi-lanh khong hop le!");
                        xe_moi = make_unique<Motorcycle>(ma_xe, gio, tg, phan_khoi);
                    } else {
                        int dien = nhap_so_trong_khoang(
                            "Xe dap dien? (1. Co, 0. Khong): ", 0, 1, "Lua chon xe dap dien chi nhan 0 hoac 1!");
                        xe_moi = make_unique<Bicycle>(ma_xe, gio, tg, dien == 1);
                    }

                    size_t idx_dich = 0;
                    bool tim_thay_cho = false;
                    for (size_t i = 0; i < bai.size(); ++i) {
                        if (!bai[i].da_day()) {
                            idx_dich = i;
                            tim_thay_cho = true;
                            break;
                        }
                    }
                    if (!tim_thay_cho) {
                        cout << "Tat ca bai dang day -> Tu dong mo rong suc chua bai "
                             << bai[0].lay_ma() << ".\n";
                    }

                    double phi = xe_moi->tinh_phi();
                    bai[idx_dich].them(std::move(xe_moi));
                    cout << "Da them xe " << ma_xe << " vao bai " << bai[idx_dich].lay_ma()
                         << " | Phi: $" << fixed << setprecision(2) << phi << "\n";
                    break;
                }

                case 3: {
                    int ma_bai = nhap_so("Ma bai can xoa: ");
                    bool found = false;
                    for (size_t i = 0; i < bai.size(); ++i) {
                        if (bai[i].lay_ma() == ma_bai) {
                            bai.erase(bai.begin() + static_cast<ptrdiff_t>(i));
                            found = true;
                            cout << "Da xoa bai " << ma_bai << "\n";
                            break;
                        }
                    }
                    if (!found) {
                        cout << "Khong tim thay bai do " << ma_bai << "\n";
                    }
                    break;
                }

                case 4: {
                    int ma_xe = nhap_so("Ma xe can lay ra: ");
                    bool ok = false;
                    for (auto& b : bai) {
                        if (b.xoa(ma_xe)) {
                            ok = true;
                            cout << "Da lay xe " << ma_xe << " ra khoi bai " << b.lay_ma() << "\n";
                            break;
                        }
                    }
                    if (!ok) {
                        cout << "Khong tim thay xe " << ma_xe << "\n";
                    }
                    break;
                }

                case 5:
                    if (bai.empty()) {
                        cout << "Chua co bai do nao!\n";
                        break;
                    }
                    for (auto& b : bai) {
                        b.hien_thi();
                    }
                    break;

                case 6: {
                    int ma_bai = nhap_so("Ma bai: ");
                    bool ok = false;
                    for (auto& b : bai) {
                        if (b.lay_ma() == ma_bai) {
                            b.hien_thi();
                            ok = true;
                            break;
                        }
                    }
                    if (!ok) {
                        cout << "Khong tim thay bai do " << ma_bai << "\n";
                    }
                    break;
                }

                case 7: {
                    string loai = chon_loai_xe();
                    bool ok = false;
                    int dem = 0;
                    double tong = 0.0;
                    for (auto& b : bai) {
                        if (b.co_loai(loai, dem, tong)) {
                            b.hien_thi_theo_loai(loai);
                            ok = true;
                        }
                    }
                    if (!ok) {
                        cout << "Khong co xe loai " << loai << " nao trong he thong.\n";
                    }
                    break;
                }

                case 8: {
                    if (bai.empty()) {
                        cout << "Chua co bai do nao!\n";
                        break;
                    }
                    cout << "--- Toan he thong ---\n";
                    for (int t = 0; t < 3; ++t) {
                        int dem = 0, d = 0;
                        double tong = 0.0, s = 0.0;
                        for (auto& b : bai) {
                            b.co_loai(loai_arr[t], d, s);
                            dem += d;
                            tong += s;
                        }
                        cout << loai_arr[t] << ": ";
                        if (dem == 0) cout << "khong co xe\n";
                        else cout << dem << " xe | TB: $" << fixed << setprecision(2) << tong / dem << "\n";
                    }
                    cout << "--- Chi tiet theo tung bai ---\n";
                    for (auto& b : bai) {
                        cout << "Bai " << b.lay_ma() << " [" << b.lay_kich_thuoc() << "]:\n";
                        for (int t = 0; t < 3; ++t) {
                            int d = 0;
                            double s = 0.0;
                            b.co_loai(loai_arr[t], d, s);
                            cout << "  " << loai_arr[t] << ": ";
                            if (d == 0) cout << "khong co xe\n";
                            else cout << d << " xe | TB: $" << fixed << setprecision(2) << s / d << "\n";
                        }
                    }
                    break;
                }

                case 9:
                    loadFromFile(ten_tep);
                    cout << "Da nap du lieu thanh cong tu " << ten_tep << "\n";
                    break;

                case 10:
                    saveToFile(ten_tep);
                    cout << "Da luu du lieu vao " << ten_tep << ". Tam biet!\n";
                    break;

                default:
                    cout << "Lua chon khong hop le! Vui long chon tu 1 den 10.\n";
                    break;
                }
            } catch (exception& e) {
                cout << "[LOI HE THONG]: " << e.what() << "\n";
                chon = 0;
            }
        }
    }
};

int main() {
    srand(static_cast<unsigned int>(time(0)));
    SystemInterface sys;
    sys.runMenu();
    return 0;
}
