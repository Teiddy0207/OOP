#include<iostream>
#include <vector>
#include <iomanip>

using namespace std;

class VIENCHUC {
    protected:
        string maVienChuc;
        string hoTen;
        int namSinh;
        float hsl;
    public:
      VIENCHUC(){
        this->maVienChuc = "";
        this->hoTen = "";
        this->namSinh = 2000;
        this->hsl = 1.0f;
      }

      virtual ~VIENCHUC() {}

      virtual void nhap() {
        cout << "  Nhap ma vien chuc: ";
        cin >> maVienChuc;
        cin.ignore();
        cout << "  Nhap ho ten: ";
        getline(cin, hoTen);
        cout << "  Nhap nam sinh: ";
        cin >> namSinh;
        cout << "  Nhap he so luong (HSL): ";
        cin >> hsl;
    }

    virtual void xuat() const {
        cout << "Ma VC: " << maVienChuc 
             << " | Ho ten: " << hoTen 
             << " | Nam sinh: " << namSinh 
             << " | HSL: " << hsl;
    }

    virtual double tinhLuong() const = 0;

    bool operator>(const VIENCHUC& khac) const {
        return this->tinhLuong() > khac.tinhLuong();
    }

    bool operator==(const VIENCHUC& khac) const {
        return this->tinhLuong() == khac.tinhLuong();
    }


};


class CBHANHCHINH : public VIENCHUC{
private:
    string chucDanh;
    double phuCapAnTrua;

public:
    CBHANHCHINH(){
        this->chucDanh = "";
        this->phuCapAnTrua = 0.0;
    }


    void nhap() override{
        VIENCHUC::nhap();
        cin.ignore();
        cout << "  Nhap chuc danh (ke toan, thu quy...): ";
        getline(cin, chucDanh);
        cout << "  Nhap phu cap an trua: ";
        cin >> phuCapAnTrua;
    }

    void xuat() const override {
        VIENCHUC::xuat(); 
        cout << " | Chuc danh: " << chucDanh 
             << " | Phu cap: " << fixed << setprecision(0) << phuCapAnTrua << " VND"
             << " | Luong: " << tinhLuong() << " VND" << endl;
    }

    double tinhLuong() const override{
        return this->hsl * 2000000 + this->phuCapAnTrua;
    }
};


class GIAOVIEN : public VIENCHUC {
private:
    string monDay;
    string trinhDo;
    int thamNien; // Số năm đã làm giáo viên

public:
    // Viết rõ ràng tường minh, gán trực tiếp trong thân hàm
    GIAOVIEN() {
        this->monDay = "";
        this->trinhDo = "";
        this->thamNien = 0;
    }

    void nhap() override {
        VIENCHUC::nhap(); 
        cin.ignore();
        cout << "  Nhap mon day (toan, van...): ";
        getline(cin, monDay);
        cout << "  Nhap trinh do chuyen mon (dai hoc, thac si...): ";
        getline(cin, trinhDo);
        cout << "  Nhap tham nien (so nam cong tac): ";
        cin >> thamNien;
    }

    void xuat() const override {
        VIENCHUC::xuat(); 
        cout << " | Mon day: " << monDay 
             << " | Trinh do: " << trinhDo 
             << " | Tham nien: " << thamNien << " nam"
             << " | Luong: " << fixed << setprecision(0) << tinhLuong() << " VND" << endl;
    }

    double tinhLuong() const override {
        return (this->hsl * 2000000 * (130 + this->thamNien)) / 100.0;
    }
};

int main() {
int n = 0;
    cout << "Nhap so luong vien chuc can them (N): ";
    cin >> n;

    vector<VIENCHUC*> danhSachVienChuc;

    for (int i = 0; i < n; i = i + 1) {
        cout << "Nhap vien chuc thu " << (i + 1) << ":" << endl;
        cout << "Chon loai vien chuc (1 - Can bo hanh chinh, 2 - Giao vien): ";
        int luaChon = 0;
        cin >> luaChon;

        VIENCHUC *vc = nullptr;

        if(luaChon == 1)
        {
            vc = new CBHANHCHINH();
        }
        else{ 
            vc = new GIAOVIEN;
        } 

        vc->nhap();

        danhSachVienChuc.push_back(vc);

    }

    cout <<"\n hien thi danh sach";

    for(int i = 0; i < danhSachVienChuc.size(); i++){
        danhSachVienChuc[i]->xuat();
    }

    if(danhSachVienChuc.empty() == false) {
        VIENCHUC* max = danhSachVienChuc[0];
for (int i = 1; i < danhSachVienChuc.size(); i = i + 1) {
    if(*danhSachVienChuc[i] > *max){
        max = danhSachVienChuc[i];
    }
}


cout <<"nguoi luong cao nha: " <<endl;

for (int i = 0; i < danhSachVienChuc.size(); i = i + 1) {
            // Sử dụng OPERATOR == để lọc những người bằng lương nhau
            if (*(danhSachVienChuc[i]) == *max) {
                danhSachVienChuc[i]->xuat();
            }
        }
    
    }
}