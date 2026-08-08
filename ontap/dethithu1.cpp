#include<iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;


class TaiLieu {
    private:
        string maTL;
        string tenTL;
        int namXB;
        int soLuong;
    public:
    TaiLieu() {
        this->maTL = "";
        this->tenTL = "";
        this->namXB = 0;
        this->soLuong = 0;
    }

    TaiLieu(string maTL, string tenTL, int namXB, int soLuong) {
        this->maTL = maTL;
        this->tenTL = tenTL;
        this->namXB = namXB;
        this->soLuong = soLuong;
    }

    TaiLieu(const TaiLieu &other){
       this->maTL = other.maTL;
        this->tenTL = other.tenTL;
        this->namXB = other.namXB;
        this->soLuong = other.soLuong;
    }

    virtual ~TaiLieu(){}

    string getMaTL() const { return this->maTL; }
    void setMaTL(string maTL) { this->maTL = maTL; }

    string getTenTL() const { return this->tenTL; }
    void setTenTL(string tenTL) { this->tenTL = tenTL; }

    int getNamXB() const { return this->namXB; }
    void setNamXB(int namXB) { this->namXB = namXB; }

    int getSoLuong() const { return this->soLuong; }
    void setSoLuong(int soLuong) { this->soLuong = soLuong; }

    int CapNhatSoLuong(int soLuongMoi){
        return this->soLuong = soLuongMoi;
    }

    int CapNhatSoLuong(int soLuong, bool tang){
        if (tang = true){
            this->soLuong += soLuong;
        } else{
            this->soLuong -= soLuong;
            if(this->soLuong < 0){
                this->soLuong = 0;
            }
        }
    }


    virtual void Nhap() {
        cout << "Nhap ma tai lieu: ";
        getline(cin >> ws, this->maTL);
        cout << "Nhap ten tai lieu: ";
        getline(cin, this->tenTL);
        cout << "Nhap nam xuat ban: ";
        cin >> this->namXB;
        cout << "Nhap so luong ban hien co: ";
        cin >> this->soLuong;
    }

    virtual void HienThi() {
        cout << "Ma TL: " << this->maTL
             << " | Ten TL: " << this->tenTL
             << " | Nam XB: " << this->namXB
             << " | So luong: " << this->soLuong;
    }

    virtual float TinhPhiMuon(){
        return 0.0;
    }

    bool operator>(TaiLieu &other){
        return this->TinhPhiMuon() > other.TinhPhiMuon();
    }

    bool operator<( TaiLieu &other) {
        return this->TinhPhiMuon() < other.TinhPhiMuon();
    }

    bool operator==(TaiLieu &other){
        return this->maTL == other.maTL;
    }

    TaiLieu& operator++(){
        this->soLuong += 1;
        return *this;
    }
};


class Sach : public TaiLieu{
    private:
        string tacGia;
        int soTrang;
    public:
        Sach() : TaiLieu(){
            this->tacGia = "";
        this->soTrang = 0;
        }

       Sach(string maTL, string tenTL, int namXB, int soLuong, string tacGia, int soTrang)
        : TaiLieu(maTL, tenTL, namXB, soLuong) {
        this->tacGia = tacGia;
        this->soTrang = soTrang;
    } 

    Sach(const Sach &other) : TaiLieu(other){
        this->tacGia = other.tacGia;
        this->soTrang = other.soTrang;
    }


    string getTacGia() const { return this->tacGia; }
    void setTacGia(string tacGia) { this->tacGia = tacGia; }

    int getSoTrang() const { return this->soTrang; }
    void setSoTrang(int soTrang) { this->soTrang = soTrang; }

    void Nhap() override {
        TaiLieu::Nhap();
        cout << "Nhap ten tac gia: ";
        getline(cin >> ws, this->tacGia);
        cout << "Nhap so trang: ";
        cin >> this->soTrang;

    }

    void HienThi() override {
        TaiLieu::HienThi();
        cout << " | Tac gia: " << this->tacGia
             << " | So trang: " << this->soTrang
             << " | Phi muon: " << (long long)this->TinhPhiMuon() << " VND" << endl;
    }

    float TinhPhiMuon() override {
        return this->soTrang * 200.0;
    }


};

class TapChi : public TaiLieu {
private:
    int soPhatHanh;
    int thangPhatHanh;

public:
    TapChi() : TaiLieu() {
        this->soPhatHanh = 0;
        this->thangPhatHanh = 0;
    }

    TapChi(string maTL, string tenTL, int namXB, int soLuong, int soPhatHanh, int thangPhatHanh)
        : TaiLieu(maTL, tenTL, namXB, soLuong) {
        this->soPhatHanh = soPhatHanh;
        this->thangPhatHanh = thangPhatHanh;
    }

    TapChi(const TapChi &other) : TaiLieu(other) {
        this->soPhatHanh = other.soPhatHanh;
        this->thangPhatHanh = other.thangPhatHanh;
    }

    int getSoPhatHanh() const { return this->soPhatHanh; }
    void setSoPhatHanh(int soPhatHanh) { this->soPhatHanh = soPhatHanh; }

    int getThangPhatHanh() const { return this->thangPhatHanh; }
    void setThangPhatHanh(int thangPhatHanh) { this->thangPhatHanh = thangPhatHanh; }

    void Nhap() override {
        TaiLieu::Nhap();
        cout << "Nhap so phat hanh: ";
        cin >> this->soPhatHanh;
        cout << "Nhap thang phat hanh: ";
        cin >> this->thangPhatHanh;
    }

    void HienThi()  override {
        TaiLieu::HienThi();
        cout << " | So PH: " << this->soPhatHanh
             << " | Thang PH: " << this->thangPhatHanh
             << " | Phi muon: " << (long long)this->TinhPhiMuon() << " VND" << endl;
    }

    float TinhPhiMuon()  override {
        return 10000.0 + this->soPhatHanh * 500.0;
    }
};


template <class T>

T TimLonHon(T a, T b){
    return (a > b) ? a : b;
}

template <class T>
void HoanDoi(T &a, T &b){
T temp = a;
a = b;
b = temp;
}


void NhapDanhSach(vector<TaiLieu*> &ds){
    int n;
    cout << "Nhap so luong tai lieu can thêm: ";
    cin >> n;

    for(int i = 0; i< n;i++){
        cout << "\n--- Nhap tai lieu thu " << ds.size() + 1 << " ---\n";
        cout<<"Chon loai tai lieu";
        int chon;
        cin >> chon;
        TaiLieu *t = nullptr;
        if(chon ==1){
            t = new Sach();
        }else{
            t = new TaiLieu();
        }

        t->Nhap();
        ds.push_back(t);
    }

}


void HienThiDanhSach( vector<TaiLieu*> &ds){
    cout<<"Hien thi";

    for(int i = 0; i < ds.size(); i++){
        cout << i + 1 << ". ";
        ds[i]->HienThi();
    }
}


int TinhTongSoLuongBan(vector<TaiLieu*> &ds) {
    int tong = 0;
    for(int i = 0; i< ds.size(); i++){
        tong += ds[i]->getSoLuong();
    }

    return tong;
}

int TinhTongPhiMuon(vector<TaiLieu*> &ds) {
double tong = 0;
    for (int i = 0; i < ds.size(); ++i) {
        tong += ds[i]->TinhPhiMuon() * ds[i]->getSoLuong();
    }
    return tong;    
}

void TimPhiMuonLonNhat( vector<TaiLieu*> &ds) {
    float max = ds[0]->TinhPhiMuon();
    for (int i = 0; i < ds.size(); ++i) {
        if(ds[i]->TinhPhiMuon() > max){
            max = ds[i]->TinhPhiMuon();
        }
    }

    cout << "\n=== TÀI LIỆU CÓ PHÍ MƯỢN LỚN NHẤT (" << (long long)max << " VND) ===\n";
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i]->TinhPhiMuon() == max) {
            ds[i]->HienThi();
        }
    }
}

void TimKiemTheoMa(vector<TaiLieu*> &ds){
    string ma;
    cout << "Nhap ma tai lieu can tim: ";
    getline(cin >> ws, ma);

    bool foud = false;

    for(int i = 0;i < ds.size(); i++){
        if(ds[i]->getMaTL() == ma){
            cout << "Tim thay tai lieu:\n";
            ds[i]->HienThi();
            foud = true;
            break;
        }
    }

    if (!foud) {
        cout << "Khong tim thay tai lieu co ma: " << ma << endl;
    }


}

void HienThiTuNamY( vector<TaiLieu*> &ds) {
    int y;
    cout << "Nhap nam Y: ";
    cin >> y;
    cout << "\n=== TÀI LIỆU XUẤT BẢN TỪ NĂM " << y << " TRỞ VỀ SAU ===\n";
    bool foul = false;
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i]->getNamXB() >= y) {
            ds[i]->HienThi();
            foul = true;
        }
    
}
}

void TimTaiLieuHetHang( vector<TaiLieu*> &ds) {
    cout << "\n=== TÀI LIỆU CÓ SỐ LƯỢNG BẰNG 0 ===\n";
    bool timThay = false;
    for (int i = 0; i < ds.size(); i++) {
        if (ds[i]->getSoLuong() == 0) {
            ds[i]->HienThi();
            timThay = true;
        }
    }
    if (!timThay) {
        cout << "Khong co tai lieu nao het hang.\n";
    }
}

void SapXepGiamDanTheoPhiMuon(vector<TaiLieu*> &ds) {

    for(int i = 0; i < ds.size(); i++){
        for(int j = i + 1; j < ds.size(); j++){
            if(*ds[i] > *ds[j]){
                // swap(ds[i], ds[j]);
                TaiLieu* temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
}

void ThongKeSachVaTapChi(const vector<TaiLieu*> &ds) {
    int demSach = 0, demTapChi = 0;
    int tongBanSach = 0, tongBanTapChi = 0;

for (size_t i = 0; i < ds.size(); ++i) {
    long long phi  = ds[i]->TinhPhiMuon();
    if (phi >= 10000 && (phi - 10000) % 500 == 0 && phi % 200 != 0) {
            demTapChi++;
            tongBanTapChi += ds[i]->getSoLuong();
        } else {
            demSach++;
            tongBanSach += ds[i]->getSoLuong();
        }
}
}

void KiemThuKhuonMau() {
    cout << "\n=== KIỂM THỬ HÀM KHUÔN MẪU TimLonHon VÀ HoanDoi ===\n";
    int a = 15, b = 27;
    cout << "So nguyen lon hon (" << a << ", " << b << "): " << TimLonHon(a, b) << endl;

    double x = 45.5, y = 32.8;
    cout << "So thuc lon hon (" << x << ", " << y << "): " << TimLonHon(x, y) << endl;

    Sach s1("S01", "Lap trinh C++", 2022, 10, "Nguyen Van A", 300); // Phi = 60000
    Sach s2("S02", "Cau truc du lieu", 2021, 5, "Tran Van B", 200);  // Phi = 40000

    Sach sMax = TimLonHon(s1, s2);
    cout << "Sach co phi muon lon hon giua S01 va S02: " << sMax.getTenTL() 
         << " (Phi: " << (long long)sMax.TinhPhiMuon() << " VND)\n";

    cout << "\nThử nghiem HoanDoi nguyen: Truoc (a=" << a << ", b=" << b << ")";
    HoanDoi(a, b);
    cout << " -> Sau (a=" << a << ", b=" << b << ")\n";
}

void GiaiPhongBoNho(vector<TaiLieu*> &ds) {
    for (size_t i = 0; i < ds.size(); ++i) {
        delete ds[i];
    }
    ds.clear();
}

int main() {
    vector<TaiLieu*> ds;
    int luaChon;

    do {
        cout << "\n============== MENU QUẢN LÝ TÀI LIỆU ==============\n";
        cout << "1. Nhap danh sach n tai lieu (Sach / Tap chi)\n";
        cout << "2. Hien thi toan bo danh sach tai lieu\n";
        cout << "3. Tinh tong so luong ban tai lieu hien co\n";
        cout << "4. Tinh tong phi muon tat ca tai lieu\n";
        cout << "5. Tim tai lieu co phi muon lon nhat\n";
        cout << "6. Tim tai lieu theo ma\n";
        cout << "7. Hien thi tai lieu xuat ban tu nam Y tro ve sau\n";
        cout << "8. [Cau IV] Kiem thu ham khuon mau (TimLonHon & HoanDoi)\n";
        cout << "9. [NC1] Sap xep danh sach giam dan theo phi muon\n";
        cout << "10. [NC2 & NC4] Thong ke so loai va tong so ban Sach/Tap chi\n";
        cout << "11. [NC3] Tim tai lieu co so luong bang 0\n";
        cout << "12. [NC5 & NC6] Thiet lap & Kiem thu operator== va operator++\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "====================================================\n";
        cout << "Nhap lua chon cua ban: ";
        cin >> luaChon;

        switch (luaChon) {
            case 1:
                NhapDanhSach(ds);
                break;
            case 2:
                HienThiDanhSach(ds);
                break;
            case 3:
                cout << "Tong so luong ban tai lieu hien co: " << TinhTongSoLuongBan(ds) << endl;
                break;
            case 4:
                cout << "Tong phi muon tat ca tai lieu trong kho: " 
                     << (long long)TinhTongPhiMuon(ds) << " VND" << endl;
                break;
            case 5:
                TimPhiMuonLonNhat(ds);
                break;
            case 6:
                TimKiemTheoMa(ds);
                break;
            case 7:
                HienThiTuNamY(ds);
                break;
            case 8:
                KiemThuKhuonMau();
                break;
            case 9:
                SapXepGiamDanTheoPhiMuon(ds);
                HienThiDanhSach(ds);
                break;
            case 10:
                ThongKeSachVaTapChi(ds);
                break;
            case 11:
                TimTaiLieuHetHang(ds);
                break;
            case 12: {
                if (ds.size() >= 2) {
                    cout << "Kiem tra operator== giua tai lieu 1 va 2: " 
                         << ((*ds[0] == *ds[1]) ? "Trung ma" : "Khac ma") << endl;
                }
                if (!ds.empty()) {
                    cout << "So luong ban dau cua TL1: " << ds[0]->getSoLuong() << endl;
                    ++(*ds[0]);
                    cout << "Sau khi ++(*ds[0]), so luong: " << ds[0]->getSoLuong() << endl;
                } else {
                    cout << "Danh sach hien dang rong!\n";
                }
                break;
            }
            case 0:
                cout << "Thoat chuong trinh. Cam on!\n";
                break;
            default:
                cout << "Lua chon khong hop le. Vui long chon lai!\n";
        }
    } while (luaChon != 0);

    GiaiPhongBoNho(ds);
    return 0;
} 
