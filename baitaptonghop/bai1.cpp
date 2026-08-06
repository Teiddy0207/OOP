#include <iostream>
#include <string>
using namespace std;

//cau 1
class HopDongThue {
protected:
    string maHopDong;
    string hoTenKhachHang;
    int soNgayThue;
    double donGiaThueNgay;

public:
    HopDongThue() {
        this->maHopDong = "";
        this->hoTenKhachHang = "";
        this->soNgayThue = 0;
        this->donGiaThueNgay = 0.0;
    }

    HopDongThue(string maHopDong, string hoTenKhachHang, int soNgayThue, double donGiaThueNgay) {
        this->maHopDong = maHopDong;
        this->hoTenKhachHang = hoTenKhachHang;
        this->soNgayThue = soNgayThue;
        this->donGiaThueNgay = donGiaThueNgay;
    }

    HopDongThue(const HopDongThue &hd) {
        this->maHopDong = hd.maHopDong;
        this->hoTenKhachHang = hd.hoTenKhachHang;
        this->soNgayThue = hd.soNgayThue;
        this->donGiaThueNgay = hd.donGiaThueNgay;
    }

    virtual ~HopDongThue() {}

    string getMaHopDong() const { return maHopDong; }
    void setMaHopDong(string maHopDong) { this->maHopDong = maHopDong; }

    string getHoTenKhachHang() const { return hoTenKhachHang; }
    void setHoTenKhachHang(string hoTenKhachHang) { this->hoTenKhachHang = hoTenKhachHang; }

    int getSoNgayThue() const { return soNgayThue; }
    void setSoNgayThue(int soNgayThue) {
        if (soNgayThue < 0)
            throw invalid_argument("So ngay thue khong duoc am");
        this->soNgayThue = soNgayThue;
    }

    double getDonGiaThueNgay() const { return donGiaThueNgay; }
    void setDonGiaThueNgay(double donGiaThueNgay) {
        if (donGiaThueNgay < 0)
            throw invalid_argument("Don gia khong duoc am");
        this->donGiaThueNgay = donGiaThueNgay;
    }

    virtual void Nhap() {
        cout << "Nhap ma hop dong: "; cin >> maHopDong;
        cout << "Nhap ho ten khach hang: "; cin.ignore(); getline(cin, hoTenKhachHang);
        cout << "Nhap so ngay thue: "; cin >> soNgayThue;
        cout << "Nhap don gia thue theo ngay: "; cin >> donGiaThueNgay;
    }

    virtual void HienThi() {
        cout << "Ma hop dong: " << maHopDong
             << " | Khach hang: " << hoTenKhachHang
             << " | So ngay thue: " << soNgayThue
             << " | Don gia: " << donGiaThueNgay
             << " | Tien thue: " << TinhTienThue();
    }

    virtual double TinhTienThue() const {
        return soNgayThue * donGiaThueNgay;
    }

    //cau 2
    virtual void CapNhatDonGia(double donGiaMoi) {
        this->donGiaThueNgay = donGiaMoi;
    }

    virtual void CapNhatDonGia(double phanTram, bool tang) {
        if (tang)
            this->donGiaThueNgay += this->donGiaThueNgay * phanTram / 100;
        else
            this->donGiaThueNgay -= this->donGiaThueNgay * phanTram / 100;
    }

    //cau 4
    bool operator>(const HopDongThue &hd) {
        return this->TinhTienThue() > hd.TinhTienThue();
    }

    friend ostream& operator<<(ostream &os, HopDongThue &hd) {
        hd.HienThi();
        return os;
    }

    //cau 5
    friend double TinhTienSauGiamGia(HopDongThue &hd, double phanTramGiam);
};

//cau 3
class HopDongXeMay : public HopDongThue {
    double dungTichXiLanh;

public:
    HopDongXeMay() : HopDongThue() {
        this->dungTichXiLanh = 0.0;
    }

    HopDongXeMay(string maHopDong, string hoTenKhachHang, int soNgayThue, double donGiaThueNgay, double dungTichXiLanh)
        : HopDongThue(maHopDong, hoTenKhachHang, soNgayThue, donGiaThueNgay) {
        this->dungTichXiLanh = dungTichXiLanh;
    }

    double getDungTichXiLanh() const { return dungTichXiLanh; }
    void setDungTichXiLanh(double dungTichXiLanh) { this->dungTichXiLanh = dungTichXiLanh; }

    void Nhap() override {
        HopDongThue::Nhap();
        cout << "Nhap dung tich xi lanh: "; cin >> dungTichXiLanh;
    }

    void HienThi() override {
        cout << "[Xe may] ";
        HopDongThue::HienThi();
        cout << " | Dung tich xi lanh: " << dungTichXiLanh << endl;
    }

    double TinhTienThue() const override {
        return soNgayThue * donGiaThueNgay;
    }
};

class HopDongOTo : public HopDongThue {
    int soChoNgoi;

public:
    HopDongOTo() : HopDongThue() {
        this->soChoNgoi = 0;
    }

    HopDongOTo(string maHopDong, string hoTenKhachHang, int soNgayThue, double donGiaThueNgay, int soChoNgoi)
        : HopDongThue(maHopDong, hoTenKhachHang, soNgayThue, donGiaThueNgay) {
        this->soChoNgoi = soChoNgoi;
    }

    int getSoChoNgoi() const { return soChoNgoi; }
    void setSoChoNgoi(int soChoNgoi) { this->soChoNgoi = soChoNgoi; }

    void Nhap() override {
        HopDongThue::Nhap();
        cout << "Nhap so cho ngoi: "; cin >> soChoNgoi;
    }

    void HienThi() override {
        cout << "[O to] ";
        HopDongThue::HienThi();
        cout << " | So cho ngoi: " << soChoNgoi << endl;
    }

    double TinhTienThue() const override {
        return soNgayThue * donGiaThueNgay;
    }
};

class HopDongXeDuLich : public HopDongThue {
    int soChoNgoi;
    double soKmDiChuyen;
    double donGiaTheoKm;

public:
    HopDongXeDuLich() : HopDongThue() {
        this->soChoNgoi = 0;
        this->soKmDiChuyen = 0.0;
        this->donGiaTheoKm = 0.0;
    }

    HopDongXeDuLich(string maHopDong, string hoTenKhachHang, int soNgayThue, double donGiaThueNgay,
                     int soChoNgoi, double soKmDiChuyen, double donGiaTheoKm)
        : HopDongThue(maHopDong, hoTenKhachHang, soNgayThue, donGiaThueNgay) {
        this->soChoNgoi = soChoNgoi;
        this->soKmDiChuyen = soKmDiChuyen;
        this->donGiaTheoKm = donGiaTheoKm;
    }

    int getSoChoNgoi() const { return soChoNgoi; }
    void setSoChoNgoi(int soChoNgoi) { this->soChoNgoi = soChoNgoi; }

    double getSoKmDiChuyen() const { return soKmDiChuyen; }
    void setSoKmDiChuyen(double soKmDiChuyen) { this->soKmDiChuyen = soKmDiChuyen; }

    double getDonGiaTheoKm() const { return donGiaTheoKm; }
    void setDonGiaTheoKm(double donGiaTheoKm) { this->donGiaTheoKm = donGiaTheoKm; }

    void Nhap() override {
        HopDongThue::Nhap();
        cout << "Nhap so cho ngoi: "; cin >> soChoNgoi;
        cout << "Nhap so km di chuyen: "; cin >> soKmDiChuyen;
        cout << "Nhap don gia theo km: "; cin >> donGiaTheoKm;
    }

    void HienThi() override {
        cout << "[Xe du lich] ";
        HopDongThue::HienThi();
        cout << " | So cho ngoi: " << soChoNgoi
             << " | So km: " << soKmDiChuyen
             << " | Don gia/km: " << donGiaTheoKm << endl;
    }

    double TinhTienThue() const override {
        return soNgayThue * donGiaThueNgay + soKmDiChuyen * donGiaTheoKm;
    }
};

double TinhTienSauGiamGia(HopDongThue &hd, double phanTramGiam) {
    if (phanTramGiam < 0 || phanTramGiam > 100)
        throw invalid_argument("Phan tram giam gia khong hop le");
    double tien = hd.TinhTienThue();
    double tienSauGiam = tien - tien * phanTramGiam / 100;
    cout << "Khach hang " << hd.hoTenKhachHang << " (HD: " << hd.maHopDong
         << ") thanh toan sau giam gia: " << tienSauGiam << endl;
    return tienSauGiam;
}

//cau 6
class DanhSachHopDong {
    HopDongThue *ds[100];
    int n;

public:
    DanhSachHopDong() {
        n = 0;
    }

    ~DanhSachHopDong() {
        for (int i = 0; i < n; i++)
            delete ds[i];
    }

    void ThemHopDong(HopDongThue *hd) {
        if (n < 100) {
            ds[n] = hd;
            n++;
        }
    }

    void NhapDanhSach() {
        while (true) {
            int chon;
            cout << "\nChon loai hop dong (1: Xe may, 2: O to, 3: Xe du lich, 0: Thoat): ";
            cin >> chon;
            HopDongThue *hd = nullptr;
            switch (chon) {
            case 1:
                hd = new HopDongXeMay();
                break;
            case 2:
                hd = new HopDongOTo();
                break;
            case 3:
                hd = new HopDongXeDuLich();
                break;
            default:
                return;
            }
            try {
                hd->Nhap();
                ThemHopDong(hd);
            } catch (invalid_argument &e) {
                cout << "Loi: " << e.what() << endl;
                delete hd;
            }
        }
    }

    void HienThiDanhSach() {
        cout << "\nDanh sach hop dong thue:\n";
        for (int i = 0; i < n; i++)
            ds[i]->HienThi();
    }

    HopDongThue* TimHopDong(string ma) {
        for (int i = 0; i < n; i++) {
            if (ds[i]->getMaHopDong() == ma)
                return ds[i];
        }
        return nullptr;
    }

    void XoaHopDong(string ma) {
        for (int i = 0; i < n; i++) {
            if (ds[i]->getMaHopDong() == ma) {
                delete ds[i];
                for (int j = i; j < n - 1; j++)
                    ds[j] = ds[j + 1];
                n--;
                return;
            }
        }
        cout << "Khong tim thay hop dong co ma: " << ma << endl;
    }

    void SapXepGiamDan() {
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (*ds[j + 1] > *ds[j]) {
                    HopDongThue *tmp = ds[j];
                    ds[j] = ds[j + 1];
                    ds[j + 1] = tmp;
                }
            }
        }
    }

    double TinhTongDoanhThu() {
        double tong = 0;
        for (int i = 0; i < n; i++)
            tong += ds[i]->TinhTienThue();
        return tong;
    }

    HopDongThue* TimHopDongCaoNhat() {
        if (n == 0) return nullptr;
        HopDongThue *max = ds[0];
        for (int i = 1; i < n; i++) {
            if (*ds[i] > *max)
                max = ds[i];
        }
        return max;
    }
};

//cau 7
int main() {
    DanhSachHopDong ds;
    int chon;
    do {
        cout << "\n===== MENU QUAN LY HOP DONG THUE =====\n";
        cout << "1. Nhap danh sach hop dong\n";
        cout << "2. Hien thi danh sach\n";
        cout << "3. Tim hop dong theo ma\n";
        cout << "4. Xoa hop dong theo ma\n";
        cout << "5. Sap xep theo tong tien thue giam dan\n";
        cout << "6. Tinh tong doanh thu\n";
        cout << "7. Tim hop dong co tien thue cao nhat\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";

        try {
            cin >> chon;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                throw invalid_argument("Du lieu nhap khong hop le");
            }

            switch (chon) {
            case 1:
                ds.NhapDanhSach();
                break;
            case 2:
                ds.HienThiDanhSach();
                break;
            case 3: {
                string ma;
                cout << "Nhap ma hop dong can tim: "; cin >> ma;
                HopDongThue *hd = ds.TimHopDong(ma);
                if (hd)
                    hd->HienThi();
                else
                    cout << "Khong tim thay hop dong\n";
                break;
            }
            case 4: {
                string ma;
                cout << "Nhap ma hop dong can xoa: "; cin >> ma;
                ds.XoaHopDong(ma);
                break;
            }
            case 5:
                ds.SapXepGiamDan();
                cout << "Da sap xep xong\n";
                break;
            case 6:
                cout << "Tong doanh thu: " << ds.TinhTongDoanhThu() << endl;
                break;
            case 7: {
                HopDongThue *hd = ds.TimHopDongCaoNhat();
                if (hd)
                    hd->HienThi();
                else
                    cout << "Danh sach rong\n";
                break;
            }
            case 0:
                cout << "Ket thuc chuong trinh\n";
                break;
            default:
                cout << "Lua chon khong hop le\n";
            }
        } catch (invalid_argument &e) {
            cout << "Loi: " << e.what() << endl;
        }
    } while (chon != 0);

    return 0;
}
