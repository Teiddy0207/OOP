#include <iostream>
#include <string>
#include <vector>
using namespace std;

class PhongTro{
    protected:
        string hoTen;
        double soDien;
        double giaThue;

    public:
        PhongTro(){
            this->hoTen = "";
            this->soDien = 0.0;
            this->giaThue = 0.0;
        }

        PhongTro(string hoTen, double soDien, double giaThue) {
        this->hoTen = hoTen;
        this->soDien = soDien; 
    this->giaThue = giaThue;
        }

    string getHoTen()  {
        return this->hoTen;
    }
    void setHoTen(string hoTen) {
        this->hoTen = hoTen;
    }

    double getSoDien() const {
        return this->soDien;
    }
    void setSoDien(double soDien) {
        this->soDien = soDien;
    }

    double getGiaThue() const {
        return this->giaThue;
    }
    void setGiaThue(double giaThue) {
        this->giaThue = giaThue;
    }

    virtual double tinhTienNha(){
        return 0.0;
    }

     virtual double getSoNuoc(){
        return 0.0;
    }

    virtual void nhap(){
        cin.ignore();
        cout << "   Nhap ho ten nguoi thue: ";
        getline(cin, this->hoTen);
        cout << "   Nhap gia thue phong: ";
        cin >> this->giaThue;
        cout << "   Nhap so dien tieu thu (kWh): ";
        cin >> this->soDien;
    }

   virtual void xuat() {
        cout << this->hoTen << "\t"
             << this->soDien << "\t"
             << this->getSoNuoc() << "\t"
             << this->tinhTienNha() << endl;
    }


};

 class PhongKhepKin : public PhongTro{
        private:
            double soNuoc;
        public:
            PhongKhepKin() : PhongTro() {
                this->soNuoc = 0.0;
            }

            PhongKhepKin(string hoTen, double soDien, double giaThue, double soNuoc) : PhongTro(hoTen, soDien, soNuoc){
                this->soNuoc=soNuoc;
            }

            double getSoNuoc()  override {
        return this->soNuoc;
    }
    void setSoNuoc(double soNuoc) {
        this->soNuoc = soNuoc;
    }

    double tinhTienNha() override
    {
        return this->giaThue + (this->soDien * 1900.0) + (this->soNuoc * 2100.0);
    }


    void nhap() override {
        PhongTro::nhap(); // Nhập thông tin chung
        cout << "   Nhap so nuoc tieu thu (m3): ";
        cin >> this->soNuoc;
    }
    };

class PhongKhongKhepKin : public PhongTro{
        public:
        PhongKhongKhepKin() : PhongTro() {}
        PhongKhongKhepKin(string hoTen, double soDien, double giaThue) 
        : PhongTro(hoTen, soDien, giaThue) {}

        double tinhTienNha() override {
            return this->giaThue + (this->soDien * 1900.0) + 10000.0;
        }

        void nhap() override{
            PhongTro::nhap();
        }
};


int main(){
    int n;
    cout <<"Nhap n: ";
    cin >> n;

    vector<PhongTro*> ds; // danh sách chứa CON TRỎ

    for(int i = 0; i < n;i++){
        int type;
        cout << "\n-----------------------------------" << endl;
        cout << "Nhap thông tin cho phong thu " << i + 1 << ":" << endl;
        cout << "Chon loai phong (1: Khep kin, 2: Khong khep kin): ";
        cin >> type;

        if(type == 1) {
            PhongKhepKin* p = new PhongKhepKin(); // khai báo kiểu con trỏ phòng khép kín dưới tên là b, tạo ra 1 đối tượng, và được cấp phát động
            p->nhap();
            ds.push_back(p);
        } else {
            PhongKhongKhepKin* p = new PhongKhongKhepKin();
              p->nhap();
            ds.push_back(p);
        }
    }

cout << "\n========================================================" << endl;
    cout << "DANH SÁCH THÔNG TIN THUÊ PHÒNG HÀNG THÁNG" << endl;
    cout << "========================================================" << endl;
    cout << "Ho Ten\t\tSo Dien\tSo Nuoc\tThanh Tien (VND)" << endl;
    cout << "--------------------------------------------------------" << endl;

    for(int i = 0; i < ds.size(); i++) {
        ds[i]->xuat();
    }

    for (int i = 0; i < ds.size(); i++) {
        delete ds[i];
    }

    return 0;
}