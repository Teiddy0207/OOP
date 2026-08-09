#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;

class PhieuKham {
    private:
        string maPhieu;
        string hoTen;
        int tuoi;
        double phiKhamCoBan;
    public:
    PhieuKham() {
        this->maPhieu = "";
        this->hoTen = "";
        this->tuoi = 0;
        this->phiKhamCoBan = 0.0;
    }

    PhieuKham(string maPhieu, string hoTen, int tuoi, double phiKhamCoBan) {
        this->maPhieu = maPhieu;
        this->hoTen = hoTen;
        this->tuoi = tuoi;
        this->phiKhamCoBan = phiKhamCoBan;
    }

    PhieuKham(const PhieuKham &other){
        this->maPhieu = other.maPhieu;
        this->hoTen = other.hoTen;
        this->tuoi = other.tuoi;
        this->phiKhamCoBan = other.phiKhamCoBan;
    }

    virtual ~PhieuKham();

    string getMaPhieu()  { return this->maPhieu; }
    void setMaPhieu(string maPhieu) { this->maPhieu = maPhieu; }

    string getHoTen()  { return this->hoTen; }
    void setHoTen(string hoTen) { this->hoTen = hoTen; }

    int getTuoi()  { return this->tuoi; }
    void setTuoi(int tuoi) { this->tuoi = tuoi; }

    double getPhiKhamCoBan()  { return this->phiKhamCoBan; }
    void setPhiKhamCoBan(double phiKhamCoBan) { this->phiKhamCoBan = phiKhamCoBan; }

    void CapNhatPhiKhamCoBan(double phiMoi){
        this->phiKhamCoBan = phiMoi;
    } 

    double CapNhatPhiKhamCoBan (double soTien, bool tang){
        if(tang){
            this->phiKhamCoBan += soTien;
        }else{
            this->phiKhamCoBan -= soTien;
            if (this->phiKhamCoBan < 0) {
                this->phiKhamCoBan = 0;
            }
        }
    }



    virtual void Nhap() {
        cout << "Nhap ma phieu: ";
        getline(cin >> ws, this->maPhieu);
        cout << "Nhap ho ten benh nhan: ";
        getline(cin, this->hoTen);
        cout << "Nhap tuoi: ";
        cin >> this->tuoi;
        cout << "Nhap phi kham co ban: ";
        cin >> this->phiKhamCoBan;
    }

    virtual void HienThi()  {
        cout << "Ma phieu: " << this->maPhieu
             << " | Ho ten: " << this->hoTen
             << " | Tuoi: " << this->tuoi
             << " | Phi co ban: " << (long long)this->phiKhamCoBan;
    }

    virtual double TinhTienKham(){
        return this->phiKhamCoBan;
    }

    bool operator>( PhieuKham &other){
        return this->TinhTienKham() > other.TinhTienKham();
    }

    bool operator<( PhieuKham &other){
        return this->TinhTienKham() > other.TinhTienKham();
    }

};

class KhamTaiPhongKham : public PhieuKham {
    private:
        int soXetNghiem;
        double donGiaXetNghiem;
    public:
    KhamTaiPhongKham() : PhieuKham(){
        this->soXetNghiem = 0;
        this->donGiaXetNghiem = 0.0;
    }
    KhamTaiPhongKham(string maPhieu, string hoTen, int tuoi, double phiKhamCoBan, int soXetNghiem, double donGiaXetNghiem) : PhieuKham(maPhieu, hoTen, tuoi, phiKhamCoBan){ 
        this->soXetNghiem = soXetNghiem;
        this->donGiaXetNghiem = donGiaXetNghiem;
    }

    KhamTaiPhongKham(const KhamTaiPhongKham &other) : PhieuKham(other){
        this->soXetNghiem = other.soXetNghiem;
        this->donGiaXetNghiem = other.donGiaXetNghiem;
    }

    int getSoXetNghiem() const { return this->soXetNghiem; }
    void setSoXetNghiem(int soXetNghiem) { this->soXetNghiem = soXetNghiem; }

    double getDonGiaXetNghiem() const { return this->donGiaXetNghiem; }
    void setDonGiaXetNghiem(double donGiaXetNghiem) { this->donGiaXetNghiem = donGiaXetNghiem; }

    void Nhap() override {
        PhieuKham :: Nhap();
        cout << "Nhap so xet nghiem: ";
        cin >> this->soXetNghiem;
        cout << "Nhap don gia xet nghiem: ";
        cin >> this->donGiaXetNghiem;
    }

    double TinhTienKham() override {
        return this->getPhiKhamCoBan() + (this->soXetNghiem * this->donGiaXetNghiem);
    }

    void HienThi() override {
        PhieuKham:: HienThi();
        cout << " | Loai: Phong Kham"
             << " | So XN: " << this->soXetNghiem
             << " | Don gia XN: " << (long long)this->donGiaXetNghiem
             << " | Tong tien kham: " << (long long)this->TinhTienKham() << " VND" << endl;
    
    }

};


class KhamTaiNha : public PhieuKham {
private:
    double khoangCach;
    double donGiaKm;

public:
    KhamTaiNha() : PhieuKham() {
        this->khoangCach = 0.0;
        this->donGiaKm = 0.0;
    }

    KhamTaiNha(string maPhieu, string hoTen, int tuoi, double phiKhamCoBan, double khoangCach, double donGiaKm)
        : PhieuKham(maPhieu, hoTen, tuoi, phiKhamCoBan) {
        this->khoangCach = khoangCach;
        this->donGiaKm = donGiaKm;
    }

    KhamTaiNha(const KhamTaiNha &other) : PhieuKham(other) {
        this->khoangCach = other.khoangCach;
        this->donGiaKm = other.donGiaKm;
    }

    double getKhoangCach() const { return this->khoangCach; }
    void setKhoangCach(double khoangCach) { this->khoangCach = khoangCach; }

    double getDonGiaKm() const { return this->donGiaKm; }
    void setDonGiaKm(double donGiaKm) { this->donGiaKm = donGiaKm; }

    void Nhap() override {
        PhieuKham::Nhap();
        cout << "Nhap khoang cach di chuyen (km): ";
        cin >> this->khoangCach;
        cout << "Nhap don gia/km: ";
        cin >> this->donGiaKm;
    }

    double TinhTienKham()  override {
        return this->getPhiKhamCoBan() + (this->khoangCach * this->donGiaKm);
    }

    void HienThi()  override {
        PhieuKham::HienThi();
        cout << " | Loai: Tai Nha"
             << " | Khoang cach: " << this->khoangCach << " km"
             << " | Don gia/km: " << (long long)this->donGiaKm
             << " | Tong tien kham: " << (long long)this->TinhTienKham() << " VND" << endl;
    }
};


void NhapDanhSach(vector<PhieuKham*> &ds){
    int n;
    cout << "Nhap so luong phieu kham: ";
    cin >> n;

    for(int i = 0; i < n; i++){
     cout << "\n--- Nhap phieu kham thu " << ds.size() + 1 << " ---\n";   
    cout << "Chon hinh thuc kham (1 - Tai phong kham, 2 - Tai nha): ";
    int chon;
    cin >> chon;
    PhieuKham * p = nullptr;

    if(chon == 1){
        p = new KhamTaiPhongKham();
    }else{
        p = new KhamTaiNha();
    }

    p -> Nhap();
    ds.push_back(p);
    }
}

void HienThiDanhSach(const vector<PhieuKham*> &ds) {
    if (ds.empty()) {
        cout << "Danh sach phieu kham rong!\n";
        return;
    }
    cout << "\n=== DANH SÁCH PHIẾU KHÁM BỆNH ===\n";
    for (size_t i = 0; i < ds.size(); ++i) {
        cout << i + 1 << ". ";
        ds[i]->HienThi();
    }
}

double TinhTongTienKham(const vector<PhieuKham*> &ds){

    double tong = 0;

    for(int i = 0;i < ds.size(); i++){
        tong += ds[i]->TinhTienKham();
    }
    return tong;
}

void TimPhieuTienKhamLonNhat(const vector<PhieuKham*> &ds) {
    PhieuKham *max = ds[0];
    for(int i = 0; i< ds.size(); i++){
        if(*ds[i] > *max){
            max = ds[i];
        }

    }

    cout << "\nPhieu co tien kham lon nhat:\n";
    (*max).HienThi();
}


void GiaiPhongBoNho(vector<PhieuKham*> &ds) {
    for (size_t i = 0; i < ds.size(); ++i) {
        delete ds[i];
    }
    ds.clear();
}


int main(){
    vector<PhieuKham*> ds;
    int luaChon;

  do {
        cout << "\n============== QUẢN LÝ DỊCH VỤ KHÁM BỆNH ==============\n";
        cout << "1. Nhap danh sach phieu kham\n";
        cout << "2. Hien thi danh sach phieu kham\n";
        cout << "3. Tinh tong tien kham\n";
        cout << "4. Tim phieu kham co tien kham lon nhat\n";
        cout << "0. Thoat\n";
        cout << "========================================================\n";
        cout << "Nhap lua chon: ";
        cin >> luaChon;

        switch (luaChon) {
            case 1:
                NhapDanhSach(ds);
                break;
            case 2:
                HienThiDanhSach(ds);
                break;
            case 3:
                cout << "\nTong tien kham tat ca phieu: " 
                     << (long long)TinhTongTienKham(ds) << " VND\n";
                break;
            case 4:
                TimPhieuTienKhamLonNhat(ds);
                break;
            case 0:
                cout << "Thoat chuong trinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (luaChon != 0);

    GiaiPhongBoNho(ds);
    return 0;
}