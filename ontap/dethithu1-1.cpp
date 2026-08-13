#include<iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

class TaiLieu{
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

    virtual float TinhPhiMuon() const{
        return 0.0;
    }

    bool operator>(const TaiLieu &other){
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

    float TinhPhiMuon() const override {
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

    float TinhPhiMuon() const  override {
        return 10000.0 + this->soPhatHanh * 500.0;
    }
};


template<class T>
T TimLonNhat(T a, T b){
    return (a>b) ? a : b;
}

template <class T>
void hoandoi(T &a, T &b){
    T temp = a;
    a = b;
    b = temp;
}