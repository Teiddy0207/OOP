#include <iostream>
#include <vector>
using namespace std;

// ============================================================
// CAU 1: Lop HOAQUA (lop cha)
// ============================================================
class HOAQUA {
private:
    string MaHQ;
    string TenHQ;
    string XuatXu;
    double Gia;
    double ThanhTien; // mac dinh = 0, duoc lop con cap nhat

public:
    // --- Ham tao mac dinh ---
    HOAQUA() {
        // TODO: gan MaHQ, TenHQ, XuatXu = "", Gia = 0, ThanhTien = 0
        this->MaHQ = "";
        this->TenHQ= "";
        this->XuatXu= "";
        this->Gia= 0.0;
        this->ThanhTien = 0.0;
    }

    // --- Ham tao tuong minh (co tham so) ---
    HOAQUA(string ma, string ten, string xuatxu, double gia) {
        // TODO: gan cac thuoc tinh tuong ung, ThanhTien = 0
         this->MaHQ = ma;
        this->TenHQ= ten;
        this->XuatXu= xuatxu;
        this->Gia= gia;
        this->ThanhTien = 0.0;
    }

    // --- Ham huy ---
    ~HOAQUA() {
        // TODO: co the de trong hoac in thong bao huy (phuc vu debug)
            cout<<"Da thuc hien destructor";
    }

    // --- Getter/Setter ---
    string getMaHQ() const {
        // TODO
        return this->MaHQ;
    }
    void setMaHQ(string ma) {
        // TODO
        this->MaHQ = ma;
    }

    string getTenHQ() const {
        // TODO
        return this-> TenHQ;
    }
    void setTenHQ(string ten) {
        // TODO
        this->TenHQ = ten;
    }

    string getXuatXu() const {
        // TODO
        return this->XuatXu;
    }
    void setXuatXu(string xuatxu) {
        // TODO
        this->XuatXu = xuatxu;
    }

    double getGia() const {
        // TODO
        return this->Gia;
    }
    void setGia(double gia) {
        // TODO
        this -> Gia = gia;
    }

    double getThanhTien() const {
        // TODO
        return this-> ThanhTien;
    }
    void setThanhTien(double tt) {
        // TODO
        this-> ThanhTien = tt;
    }

    // --- Nhap / Xuat ---
    // Luu y: virtual vi lop con (DUAHAU, QUADUA) se override lai
    // de nhap/xuat them thuoc tinh rieng cua no.
    virtual void input() {
        // TODO: nhap MaHQ, TenHQ, XuatXu, Gia tu ban phim
        cout<< "Nhap ma hoa qua: " << endl;
        cin>> MaHQ;
        cin.ignore();
        cout<< "Nhap ten hoa qua:" << endl;
        getline(cin, TenHQ);
        cin.ignore();
        cout<< "Nhap xuat xu" << endl;
        getline(cin, XuatXu);
        cin.ignore();
        cout<< "Nhap gia ban:" << endl;
        cin>> Gia;
        cin.ignore();
    }

    virtual void output() const {
  cout << "Ma hoa qua: " << MaHQ 
             << " | ten hoa qua: " << TenHQ 
             << " | xuat xu: " << XuatXu 
             << " | Gia ban: " << Gia;
    }

    // --- Nap chong toan tu + (tong theo ThanhTien) ---
    // Ket qua tra ve la mot so double (tong thanh tien), khong phai HOAQUA moi,
    // vi de bai chi noi "tong theo thuoc tinh thanh tien".
    friend double operator+(const HOAQUA& a, const HOAQUA& b) {
        // TODO: return tong ThanhTien cua a va b
        // Goi y: vi day la ham friend, no duoc phep truy cap truc tiep
        // a.ThanhTien / b.ThanhTien (khong bat buoc phai qua getter).

        return a.ThanhTien + b.ThanhTien;
    }
};

// ============================================================
// CAU 2: Lop DUAHAU ke thua HOAQUA
// ============================================================
class DUAHAU : public HOAQUA {
private:
    double KhoiLuong;

public:
    // --- Ham tao mac dinh ---
    DUAHAU() : HOAQUA() {
        // TODO: KhoiLuong = 0
        this->KhoiLuong = 0.0;
    }

    // --- Ham tao tuong minh (co tham so) ---
    // Luu y: phai goi constructor cua HOAQUA qua danh sach khoi tao ": HOAQUA(ma, ten, xuatxu, gia)"
    DUAHAU(string ma, string ten, string xuatxu, double gia, double khoiluong) : HOAQUA(ma, ten, xuatxu, gia) {
        // TODO: gan KhoiLuong = khoiluong
        // TODO: cap nhat ThanhTien = gia * khoiluong bang cach goi setThanhTien(...) (ham ke thua tu HOAQUA)
        this->KhoiLuong = khoiluong;
        this->setThanhTien(getGia() * khoiluong);
    }

    // --- Ham huy ---
    ~DUAHAU() {
        // TODO
        cout<<"debug destructor";
    }

    // --- Getter/Setter ---
    double getKhoiLuong() const {
        // TODO;
        return this->KhoiLuong;
    }
    void setKhoiLuong(double kl) {
        // TODO: gan KhoiLuong = kl
        // TODO: cap nhat lai ThanhTien = getGia() * kl (goi setThanhTien ke thua)
        // Day chinh la yeu cau cua de: "thiet lap gia tri cho khoi luong can cap nhat thanh tien tai lop cha"
    this->KhoiLuong = kl;
    this->setThanhTien(getGia() * kl);
    }

    // --- Nhap / Xuat (override lai ham ao cua HOAQUA) ---
    void input() override {
        HOAQUA::input();
        double kl;
        cout << "Nhap khoi luong (kg): " << endl;
        cin >> kl;
        this->setKhoiLuong(kl);
    }

    void output() const override {
        HOAQUA::output();
        cout << " | Khoi luong: " << this->KhoiLuong
             << " | Thanh tien: " << this->getThanhTien() << endl;
    }
};

// ============================================================
// CAU 3: Lop QUADUA ke thua HOAQUA
// ============================================================
class QUADUA : public HOAQUA {
private:
    int SoLuong; // don vi: qua

public:
    // --- Ham tao mac dinh ---
    QUADUA() : HOAQUA() {
        // TODO
        this->SoLuong = 0;
    }

    // --- Ham tao tuong minh (co tham so) ---
    QUADUA(string ma, string ten, string xuatxu, double gia, int soluong) : HOAQUA(ma, ten, xuatxu, gia) {
        // TODO: gan SoLuong, cap nhat ThanhTien = gia * soluong
        this->SoLuong = soluong;
        this->setThanhTien(gia * soluong);
    }

    // --- Ham huy ---
    ~QUADUA() {
        // TODO
    }

    // --- Getter/Setter ---
    int getSoLuong() const {
        // TODO
        return this->SoLuong;
    }
    void setSoLuong(int sl) {
        // TODO: gan SoLuong = sl, cap nhat lai ThanhTien = getGia() * sl
    this->SoLuong =sl;
    this->setThanhTien(getGia() * sl);
    }

    // --- Nhap / Xuat ---
    void input() override {
        HOAQUA::input();
        int sl;
        cout << "Nhap so luong (qua): " << endl;
        cin >> sl;
        this->setSoLuong(sl);
    }

    void output() const override {
        HOAQUA::output();
        cout << " | So luong: " << this->SoLuong
             << " | Thanh tien: " << this->getThanhTien() << endl;
    }
};

int main() {
    int n;
    // TODO: in thong bao va nhap n (0 < n < 10)

    cout << "Nhap so luong vien chuc can them (N): ";
    cin >> n;

    vector<HOAQUA*> ds; // danh sach chung, chua con tro toi DUAHAU hoac QUADUA

    for (int i = 0; i < n; i++) {
        cout << "\n--- Don hang thu " << (i + 1) << " ---" << endl;
        cout << "Chon loai (1: Dua hau, 2: Qua dua): ";
        int loai;
        cin >> loai;

        HOAQUA* hq = nullptr;
        // TODO: neu loai == 1 thi hq = new DUAHAU(); nguoc lai hq = new QUADUA();
        // TODO: goi hq->input() de nhap du lieu (se tu dong goi dung ham cua DUAHAU/QUADUA nho virtual)
        // TODO: ds.push_back(hq);

        if (loai == 1){
            hq = new DUAHAU;
        } else {
            hq = new QUADUA;
        }

        hq -> input();
        ds.push_back(hq);
    }

    cout << "\n=== DANH SACH DON HANG DA NHAP ===" << endl;
    // TODO: duyet ds, goi ds[i]->output() cho tung phan tu

    for(int i = 0; i < ds.size(); i++){
        ds[i]->output();
    }
    // --- Tinh tong gia tri don hang bang operator+ da nap chong ---
    HOAQUA tongAcc; // doi tuong phu, ThanhTien mac dinh = 0
    for (int i = 0; i < ds.size(); i++) {
        // TODO: double s = tongAcc + (*ds[i]);   // goi operator+ (HOAQUA, HOAQUA) -> double
        //       tongAcc.setThanhTien(s);          // cap nhat lai bien tich luy
    double s = tongAcc + (*ds[i]);
    tongAcc.setThanhTien(s);

    }
    cout << "\nTong gia tri don hang: " << tongAcc.getThanhTien() << endl;

    // --- Giai phong bo nho da cap phat bang new ---
    for (int i = 0; i < ds.size(); i++) {
        // TODO: delete ds[i];
        delete ds[i];
    }

    return 0;
}
