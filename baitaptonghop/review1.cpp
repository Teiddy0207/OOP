#include <iostream>
#include <string>
#include<vector> 


using namespace std;
class HopDongThue {
    private:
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

    virtual ~HopDongThue(){}

    string getMaHopDong(){
        return maHopDong;
    }   

     void setMaHopDong(string maHopDong) { this->maHopDong = maHopDong; }

    string getHoTenKhachHang() const { return hoTenKhachHang; }
    void setHoTenKhachHang(string hoTenKhachHang) { this->hoTenKhachHang = hoTenKhachHang; }

    int getSoNgayThue() const { return soNgayThue; }

    void setSoNgayThue(int soNgayThue){
        if(soNgayThue < 0){
            throw invalid_argument("don gia k duoc nho hon 0");
        }
        this->soNgayThue = soNgayThue;
    }



    double getDonGiaThueNgay() const  { return donGiaThueNgay; }
    void setDonGiaThueNgay(double donGiaThueNgay) {
        if (donGiaThueNgay < 0)
            throw invalid_argument("Don gia khong duoc am");
        this->donGiaThueNgay = donGiaThueNgay;
    }
    virtual void Nhap(){
        cout << "Nhap ma hop dong: "; cin >> maHopDong;
        cout << "Nhap ho ten khach hang: "; cin.ignore(); getline(cin, hoTenKhachHang);
        cout << "Nhap so ngay thue: "; cin >> soNgayThue;
        cout << "Nhap don gia thue theo ngay: "; cin >> donGiaThueNgay;
    }

    virtual  void HienThi(){
           cout << "Ma hop dong: " << maHopDong
             << " | Khach hang: " << hoTenKhachHang
             << " | So ngay thue: " << soNgayThue
             << " | Don gia: " << donGiaThueNgay
             << " | Tien thue: " << TinhTienThue();
    }

    virtual double TinhTienThue()
    {
        return this->getSoNgayThue() * this->getDonGiaThueNgay();
    }

    virtual void CapNhatDonGia(double donGiaMoi){
        this->donGiaThueNgay = donGiaMoi;
    }

        virtual void CapNhatDonGia(double phanTram, bool tang) {
            if(tang){
                this->donGiaThueNgay += this->donGiaThueNgay * phanTram;
            } else{
                this->donGiaThueNgay -= this->donGiaThueNgay * phanTram / 100;
            }
        }

    bool operator>( HopDongThue &other){
        return this->TinhTienThue() > other.TinhTienThue();
    }
    
    friend double TinhTienSauGiamGia(HopDongThue &hd, double PhanTramGiam);

    friend double TinhHopDongMa(HopDongThue &hd, double phanTram);


    double getTienThue() const { return donGiaThueNgay; }
void setTienThue(double t) { donGiaThueNgay = t; }


  double operator+(HopDongThue &other) {
    return this->TinhTienThue() + other.TinhTienThue();
}


};


class HopDongOto : public HopDongThue {
    private:
        int soChoNgoi;
    public:
        HopDongOto() : HopDongThue(){
            this->soChoNgoi = 0;
        }

        HopDongOto(const HopDongOto &other) : HopDongThue(other){
            this->soChoNgoi = other.soChoNgoi;
        }

        HopDongOto(string maHopDong, string hoTenKhachHang, int soNgayThue, double donGiaThueNgay, int soChoNgoi) : HopDongThue(maHopDong, hoTenKhachHang, soNgayThue, donGiaThueNgay){
            this->soChoNgoi = soChoNgoi;
        }


        int getSoChoNgoi(){
            return this->soChoNgoi;
        }

        void setSoChoNgoi(int soChoNgoi){
            this->soChoNgoi = soChoNgoi;
        }

        void Nhap(){
            HopDongThue::Nhap();
            cout<<"Nhap so cho ngoi: ";
            cin >> this->soChoNgoi;
        }

        void HienThi(){
            cout << "[O to] ";
            HopDongThue::HienThi();
            cout << " | So cho ngoi: " << soChoNgoi << endl;
        }

        double TinhTienThue() override {
            return getSoNgayThue() * getDonGiaThueNgay();
        }
};

class HopDongXeDuLich : public HopDongThue {
    private:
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

    double TinhTienThue()  override {
        return getSoNgayThue() * getDonGiaThueNgay() + soKmDiChuyen * donGiaTheoKm;
    }
};



class QuanLyDanhSach{
    private:
        vector<HopDongThue*> ds;
    public:

    void NhapDanhSach(){
        int n;
        cout<< "Nhap so luong";
        cin>>n;

        for(int i = 0; i < n; i++){
            cout<<"Danh sach: "<< endl;
            cout <<"Chon hop dong: ";
            int chon;
            cin >> chon;

            HopDongThue *hd = nullptr;
            if(chon == 1){
                hd = new HopDongOto;
            }else{
                hd = new HopDongXeDuLich;
            }

            hd->Nhap();
            ds.push_back(hd);
        }
    }

    void HienThiDanhSach(){
         cout<<"Danh sach:" << endl;

    for(size_t i = 0; i< ds.size(); i++){
        cout<<i + 1 <<", ";
        ds[i] -> HienThi();
    }
    }

    HopDongThue* timHopDong(string ma){
        for(size_t i = 0 ; i < ds.size(); i++){
            if (ds[i]->getMaHopDong() == ma){
                return ds[i];
            }
        }
        return nullptr;
    }

double TinhTongDoanhThu(){
    double tong = 0.0;
    for(int i = 0; i < ds.size() ; i++){
       tong += ds[i]->TinhTienThue(); 
    }
    return tong;
}

void HopDongDatNhat(){
    HopDongThue *max = ds[0];

    for(int i = 0; i < ds.size(); i++){
        if(*ds[i] > *max){
            max = ds[i];
        }
    }


    double maxHopDong = max->TinhTienThue();
        for(int i = 0; i < ds.size(); i++){
            if(ds[i]->TinhTienThue() == maxHopDong){
                ds[i]->HienThi();
            }
        }
}

void giaiPhongBoNho(){
    for(size_t i = 0; i < ds.size(); i++){
        delete ds[i];
    }
    ds.clear();

}
};

double TinhTienSauGiamGia(HopDongThue &hd, double PhanTramGiam) {
    // double kq = hd.TinhTienThue();
    // double tieusaugiam = kq - kq * PhanTramGiam /100;

    // return tieusaugiam;

    // HopDongThue hd;
    double kq = hd.TinhTienThue() - hd.TinhTienThue() * PhanTramGiam / 100;

    return kq;
}       


template <class T>
T max(T a ,T b){
  (a > b) ? a : b;
}



int main(){
    QuanLyDanhSach ql; 
    ql.NhapDanhSach();
    ql.HienThiDanhSach();

    string ma;
    cout << "Nhap ma: ";
    cin >> ma;

    HopDongThue *hd = ql.timHopDong(ma);
    if(hd){
        cout<<"Tim thay r" << endl;
    } else{
        cout<<"khong co" << endl;
    }
    cout << endl;
     cout <<"tong doanh thu la: " << ql.TinhTongDoanhThu();

     cout << endl;

     cout<<"hop dong dat nhat la: ";
     ql.HopDongDatNhat();


     ql.giaiPhongBoNho();
}