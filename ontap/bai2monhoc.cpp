#include<iostream>
#include <vector>
#include <iomanip>

using namespace std;


class MonHoc {
    private:
        string MaMH;
        string TenMH;
        int SoTinChi;
    public:
    //ham tao mac dinh (constructor)
        MonHoc(){
            this->MaMH = "";
            this->TenMH = "";
            this->SoTinChi = 0;
        }

    //ham tao 3 tham so
    MonHoc(string ma, string ten, int stc) {
        this->MaMH = ma;
        this->TenMH = ten;
        this->SoTinChi = stc;
    }

    // --- Các hàm truy cập (Getter) ---
    string getMaMH() const {
        return this->MaMH;
    }
    string getTenMH() const {
        return this->TenMH;
    }
    int getSoTinChi() const {
        return this->SoTinChi;
    }

    // --- Các hàm biến đổi (Setter) ---
    void setMaMH(string ma) {
        this->MaMH = ma;
    }
    void setTenMH(string ten) {
        this->TenMH = ten;
    }
    void setSoTinChi(int stc) {
        this->SoTinChi = stc;
    }

    void input(){
        cout << "  Nhap ma mon hoc: ";
        cin >> this->MaMH;
        cin.ignore(); // Xóa bộ nhớ đệm
        cout << "  Nhap ten mon hoc: ";
        getline(cin, this->TenMH);
        cout << "  Nhap so tin chi: ";
        cin >> this->SoTinChi;
    }

    void output() const {
        cout << "Ma MH: " << this->MaMH 
             << " | Ten MH: " << this->TenMH 
             << " | So TC: " << this->SoTinChi;
    }
};


class ToanHoc :public  MonHoc {
    private:
        string KieuHoc;
    
    public:
        ToanHoc() : MonHoc(){
            this->KieuHoc = "ly thuyet";
        }

        ToanHoc(string ma, string ten, int stc, string kieu) : MonHoc(ma, ten, stc){
            this->KieuHoc = kieu;
        }

        // --- Hàm truy cập và biến đổi riêng ---
    string getKieuHoc() const {
        return this->KieuHoc;
    }
    void setKieuHoc(string kieu) {
        this->KieuHoc = kieu;
    }

    void input() {

        MonHoc::input();
        cin.ignore();
        cout << "  Nhap kieu hoc (Ly thuyet/Thuc hanh): ";
        getline(cin, this->KieuHoc);
    }

    void output() const {
        MonHoc::output(); // Gọi hàm xuất thuộc tính cha
        cout << " | Kieu hoc: " << this->KieuHoc << endl;
    }

    friend bool operator!=(const ToanHoc& th1, ToanHoc& th2){

            return th1.getMaMH() != th2.getMaMH();
    }
        
};

int main(){
    int n = 0;
    cout<<"Nhap so luong:";
    cin >> n;

    vector<ToanHoc> ds;
    ToanHoc th;
    for(int i = 0; i< n; i++){
        th.input();
        ds.push_back(th);
    }
cout << "DANH SACH CAC MON TOAN HOC DA NHAP:\n";

for(int i = 0; i < ds.size(); i++){
    ds[i].output();
}

cout << "NHAP MOI THEM MOT MON TOAN HOC DE KIEM TRA:\n";
ToanHoc monMoi;
monMoi.input();

bool tonTai = false;

for(int i = 0; i < ds.size(); i = i + 1){
if((monMoi != ds[i])== false){
    tonTai = true;
    break;
}
}
if (tonTai == true) {
        cout << "\n=> THONG BAO: Doi tuong nay DA CO trong danh sach ban dau!" << endl;
    } else {
        cout << "\n=> THONG BAO: Doi tuong nay CHUA CO trong danh sach ban dau." << endl;
    }

    return 0;

}