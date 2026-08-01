#include <iostream>
#include <string>
#include <vector>
#include <iomanip>

using namespace std;


class PhieuThuePhong {
    private:
        string hoTen;
        float soDienTieuThu;
        float giaThu;

    public:
    PhieuThuePhong(){
        this->hoTen = "";
        this->giaThu = 0.0;
        this->soDienTieuThu = 0.0;
    }

    virtual double TinhTienThue(){
        return this->giaThu + (this->soDienTieuThu * 1900);
    }

    virtual void NhapThongTin() {
        cin.ignore(); 
        cout << "  - Nhap ho ten nguoi thue: ";
        getline(cin,this-> hoTen);
        cout << "  - Nhap gia thue phòng: ";
        cin >> this->giaThu;
        cout << "  - Nhap so dien tieu thu (kWh): ";
        cin >> this->soDienTieuThu;
    }

    virtual double GetSoNuoc()  {
        return 0;
    }

    virtual void HienThiThongTin() {
        cout << "  Ho ten: " << this-> hoTen 
             << " | Gia thue: " << this->giaThu 
             << " | So dien: " << this->soDienTieuThu;
    }

};

class PhieuThuePhongKK : public PhieuThuePhong {
    private:
        float SoNuocTieuThu;
    public:

        PhieuThuePhongKK() : PhieuThuePhong(){
            this->SoNuocTieuThu = 0.0;
        }

               double GetSoNuoc() override {
        return SoNuocTieuThu;
    }

        double TinhTienThue() override {
            return PhieuThuePhong::TinhTienThue() + (this->SoNuocTieuThu * 2100);
        }

        void NhapThongTin() override {
            PhieuThuePhong::NhapThongTin();
            cout << "  - Nhap so nuoc tieu thu (m3): ";
            cin >> SoNuocTieuThu;
        }

 

        void HienThiThongTin() override {
            PhieuThuePhong::HienThiThongTin();
            cout << " | So nuoc: " << SoNuocTieuThu 
             << " | Tong tien: " << fixed << setprecision(0) << TinhTienThue() << " VND" << endl;
        }
};

class PhieuThuePhongKKK : public PhieuThuePhong{
    public:
    PhieuThuePhongKKK() : PhieuThuePhong() {}

double TinhTienThue()  override {
        return PhieuThuePhong::TinhTienThue();
    }

    void NhapThongTin() override {
        PhieuThuePhong::NhapThongTin();
    }

    void HienThiThongTin() override {
        PhieuThuePhong::HienThiThongTin();
        cout << " | Tong tien: " << fixed << setprecision(0) << TinhTienThue() << " VND" << endl;
    }
};

class DanhSach {
    private:
        vector<PhieuThuePhong*> ds;
    public:
        ~DanhSach(){
        }

        void NhapDanhSach(){
            int n;
            cout << "Nhap so luong phieu thue phong: ";
        cin >> n;
         for (int i = 0; i < n; i++) {
            cout << "\n--- Nhap phieu thue thu " << i + 1 << " ---" << endl;
            cout << "Chon loai phong (1: Khep kin, 2: Khong khep kin): ";
        int loai;
        cin>> loai;

        PhieuThuePhong* p = nullptr;

        if(loai == 1){
            p = new PhieuThuePhongKK();
        }else{
            p = new PhieuThuePhongKKK();
        }

        p->NhapThongTin();
        ds.push_back(p);
        }
        }


        void HienThiDanhSach() const {
        cout << "\nDANH SACH PHIEU THUE PHONG\n";
        cout << "Ho Ten\t\tSo Dien\tSo Nuoc\tThanh Tien\n";
        for (size_t i = 0; i < ds.size(); i++) {
            ds[i]->HienThiThongTin();
        }
    }

};
int main() {
    DanhSach ds;
    ds.NhapDanhSach();
    ds.HienThiDanhSach();

    return 0;
}