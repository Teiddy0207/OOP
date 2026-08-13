#include <iostream>
#include <string>
#include <vector>
#include <iomanip>


using namespace std;

class HoSo {
    private:
        string maHoSo;
        string hoTen;
        int namSinh;
        double diemUuTien;
    public:
        HoSo(){
            this->maHoSo = "";
            this->hoTen = "";
            this->namSinh = 0;
            this->diemUuTien = 0.0;
        }

        HoSo(string maHoSo, string hoTen, int namSinh, double diemUuTien){
            this->maHoSo=maHoSo;
            this->hoTen=hoTen;
            this->namSinh=namSinh;
            this->diemUuTien=diemUuTien;
        }

        HoSo(const HoSo &other){
            this->maHoSo = other.maHoSo;
            this->hoTen=other.hoTen;
            this->namSinh = other.namSinh;
            this->diemUuTien = other.diemUuTien;
        }

        virtual ~HoSo(){}

        string getMaHoSo(){
            return this->maHoSo;
        }

        void setMaHoSo(string maHoSo){
            this->maHoSo = maHoSo;
        }

        string getHoTen() const { return this->hoTen; }
        void setHoTen(string hoTen) { this->hoTen = hoTen; }

        int getNamSinh() const { return this->namSinh; }
        void setNamSinh(int namSinh) { this->namSinh = namSinh; }

        double getDiemUuTien() const { return this->diemUuTien; }
        void setDiemUuTien(double diemUuTien) { this->diemUuTien = diemUuTien; }

        void CapNhatDiemUuTien(double diemMoi){
            this->diemUuTien = diemMoi;
        }

        void CapNhatDiemUuTien(double diem, bool tang){
            if(tang){
                this->diemUuTien += diem;
            }else{
                this->diemUuTien -= diem;
            }
        }

        virtual void Nhap() {
        cout << "Nhap ma ho so: ";
        getline(cin >> ws, this->maHoSo);
        cout << "Nhap ho ten thi sinh: ";
        getline(cin, this->hoTen);
        cout << "Nhap nam sinh: ";
        cin >> this->namSinh;
        cout << "Nhap diem uu tien: ";
        cin >> this->diemUuTien;
    }

    virtual void HienThi() {
        cout << "Ma HS: " << this->maHoSo
             << " | Ho ten: " << this->hoTen
             << " | Nam sinh: " << this->namSinh
             << " | Diem UT: " << this->diemUuTien;
    }

    virtual double tinhDiemXetTuyen() const {
        return 0.0;
    }

    bool operator>(const HoSo &other) {
        return this->tinhDiemXetTuyen() > other.tinhDiemXetTuyen();
    }



    bool operator<(const HoSo &other) {
        return this->tinhDiemXetTuyen() < other.tinhDiemXetTuyen();
    }
};


class XetTuyenTHPT : public HoSo {
private:
    double diemToan;
    double diemVan;
    double diemAnh;

public:
    XetTuyenTHPT() : HoSo() {
        this->diemToan = 0.0;
        this->diemVan = 0.0;
        this->diemAnh = 0.0;
    }

    XetTuyenTHPT(string maHoSo, string hoTen, int namSinh, double diemUuTien, double diemToan, double diemVan, double diemAnh)
        : HoSo(maHoSo, hoTen, namSinh, diemUuTien) {
        this->diemToan = diemToan;
        this->diemVan = diemVan;
        this->diemAnh = diemAnh;
    }

    XetTuyenTHPT(const XetTuyenTHPT &other) : HoSo(other) {
        this->diemToan = other.diemToan;
        this->diemVan = other.diemVan;
        this->diemAnh = other.diemAnh;
    }

    double getDiemToan() const { return this->diemToan; }
    void setDiemToan(double diemToan) { this->diemToan = diemToan; }

    double getDiemVan() const { return this->diemVan; }
    void setDiemVan(double diemVan) { this->diemVan = diemVan; }

    double getDiemAnh() const { return this->diemAnh; }
    void setDiemAnh(double diemAnh) { this->diemAnh = diemAnh; }

    void Nhap() override {
        HoSo::Nhap();
        cout << "Nhap diem Toan: ";
        cin >> this->diemToan;
        cout << "Nhap diem Ngu Van: ";
        cin >> this->diemVan;
        cout << "Nhap diem Tieng Anh: ";
        cin >> this->diemAnh;
    }

    double tinhDiemXetTuyen() const override {
        return this->diemToan + this->diemVan + this->diemAnh + this->getDiemUuTien();
    }

    void HienThi() override {
        HoSo::HienThi();
        cout << " | PThuc: Thi THPT"
             << " | Toan: " << this->diemToan
             << " | Van: " << this->diemVan
             << " | Anh: " << this->diemAnh
             << " | Diem XT: " << this->tinhDiemXetTuyen() << endl;
    }
};



class XetTuyenHocBa : public HoSo {
private:
    double diemTB12;
    double diemTBToHop;

public:
    XetTuyenHocBa() : HoSo() {
        this->diemTB12 = 0.0;
        this->diemTBToHop = 0.0;
    }

    XetTuyenHocBa(string maHoSo, string hoTen, int namSinh, double diemUuTien, double diemTB12, double diemTBToHop)
        : HoSo(maHoSo, hoTen, namSinh, diemUuTien) {
        this->diemTB12 = diemTB12;
        this->diemTBToHop = diemTBToHop;
    }

    XetTuyenHocBa(const XetTuyenHocBa &other) : HoSo(other) {
        this->diemTB12 = other.diemTB12;
        this->diemTBToHop = other.diemTBToHop;
    }

    double getDiemTB12() const { return this->diemTB12; }
    void setDiemTB12(double diemTB12) { this->diemTB12 = diemTB12; }

    double getDiemTBToHop() const { return this->diemTBToHop; }
    void setDiemTBToHop(double diemTBToHop) { this->diemTBToHop = diemTBToHop; }

    void Nhap() override {
        HoSo::Nhap();
        cout << "Nhap diem trung binh lop 12: ";
        cin >> this->diemTB12;
        cout << "Nhap diem trung binh 3 mon to hop: ";
        cin >> this->diemTBToHop;
    }

    double tinhDiemXetTuyen() const override {
        return this->diemTB12 + (this->diemTBToHop * 2) + this->getDiemUuTien();
    }

    void HienThi()  override {
        HoSo::HienThi();
        cout << " | PThuc: Hoc Ba"
             << " | DTB L12: " << this->diemTB12
             << " | DTB To Hop: " << this->diemTBToHop
             << " | Diem XT: " << this->tinhDiemXetTuyen() << endl;
    }
};


void NhapDanhSach(vector<HoSo*> &ds){
    int n;
    cout << "Nhap so luong ho so can them: ";
    cin >> n;

    for (int i = 0; i < n; ++i) {
        cout << "\n--- Nhap ho so thi sinh thu " << ds.size() + 1 << " ---\n";
        cout << "Chon phuong thuc (1 - Diem thi THPT, 2 - Hoc ba): ";
        int chon;

        cin >> chon;

        HoSo *hs = nullptr;
        if(chon == 1){
            hs = new XetTuyenTHPT();
        }else{
            hs = new XetTuyenHocBa();
        }
        hs->Nhap();
        ds.push_back(hs);
}
}

void HienThiDanhSach(const vector<HoSo*> &ds){
    if(ds.empty()){
        cout << "Danh sach ho so rong!\n";
        return;
    }

    cout<<"Danh sach: \n";
    for(size_t i = 0; i < ds.size(); i++){
            cout<< i + 1 <<", ";
            ds[i]->HienThi();
    }
}

double TinhDiemTrungBinh(const vector<HoSo*> &ds){
    double tong = 0.0;
    for(size_t i = 0; i < ds.size(); i++){
        tong += ds[i] -> tinhDiemXetTuyen();
    }
    return tong / ds.size();
}

void TimThiSinhDiemCaoNhat(const vector<HoSo*> &ds) {

    HoSo *max = ds[0];
    for(size_t i = 0; i < ds.size(); i++){
        if(*ds[i] > *max){
            max = ds[i];
        }
    }

    double maxDiem = max->tinhDiemXetTuyen();

    for(size_t i = 0; i < ds.size(); i++){
        if(ds[i]->tinhDiemXetTuyen() == maxDiem){
            ds[i]->HienThi();
        }
    }
}


int main(){
    vector<HoSo*> ds;
    int n;

    do{
        cout << "\n1. Nhap danh sach\n2. Hien thi danh sach\n0. Thoat\nChon: ";
        cin >> n;

        switch(n){
            case 1:
                NhapDanhSach(ds);
                break;
            case 2:
                HienThiDanhSach(ds);
                break;
        }
    }while(n != 0);
}