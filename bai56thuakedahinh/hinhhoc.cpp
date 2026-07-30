#include <iostream>
#include <string>
#include <vector>
#include <cmath>
using namespace std;

class Hinh{
    protected:
        string tenHinh;

    public:
        Hinh(){
            this->tenHinh = "";
        }

        Hinh(string tenHinh){
            this->tenHinh = tenHinh;
        }

        string getTenHinh() const {
            return this->tenHinh;
        }
        void setTenHinh(string tenHinh){
            this->tenHinh = tenHinh;
        }

        virtual double tinhDienTich(){
            return 0.0;
        }

        virtual double tinhChuVi(){
            return 0.0;
        }

        virtual void nhapTT(){
            cout << "   Nhap ten hinh: ";
            cin.ignore();
            getline(cin, this->tenHinh);
        }

        virtual void hienThi(){
            cout << this->tenHinh << "\t"
                 << this->tinhChuVi() << "\t"
                 << this->tinhDienTich() << endl;
        }

        virtual ~Hinh() {}
};

class HinhTron : public Hinh{
    private:
        double banKinh;

    public:
        HinhTron() : Hinh("Hinh Tron"){
            this->banKinh = 0.0;
        }

        double getBanKinh() const {
            return this->banKinh;
        }
        void setBanKinh(double banKinh){
            this->banKinh = banKinh;
        }

        double tinhDienTich() override {
            return 3.14159 * this->banKinh * this->banKinh;
        }

        double tinhChuVi() override {
            return 2 * 3.14159 * this->banKinh;
        }

        void nhapTT() override {
            Hinh::nhapTT();
            cout << "   Nhap ban kinh: ";
            cin >> this->banKinh;
        }
};

class HinhChuNhat : public Hinh{
    private:
        double chieuDai;
        double chieuRong;

    public:
        HinhChuNhat() : Hinh("Hinh Chu Nhat"){
            this->chieuDai = 0.0;
            this->chieuRong = 0.0;
        }

        double getChieuDai() const {
            return this->chieuDai;
        }
        void setChieuDai(double chieuDai){
            this->chieuDai = chieuDai;
        }

        double getChieuRong() const {
            return this->chieuRong;
        }
        void setChieuRong(double chieuRong){
            this->chieuRong = chieuRong;
        }

        double tinhDienTich() override {
            return this->chieuDai * this->chieuRong;
        }

        double tinhChuVi() override {
            return 2 * (this->chieuDai + this->chieuRong);
        }

        bool kiemTraVuong(){
            return this->chieuDai == this->chieuRong;
        }

        void nhapTT() override {
            Hinh::nhapTT();
            cout << "   Nhap chieu dai: ";
            cin >> this->chieuDai;
            cout << "   Nhap chieu rong: ";
            cin >> this->chieuRong;
        }

        void hienThi() override {
            Hinh::hienThi();
            cout << "   " << (this->kiemTraVuong() ? "La hinh vuong" : "Khong phai hinh vuong") << endl;
        }
};

class HinhVuong : public Hinh{
    private:
        double canh;

    public:
        HinhVuong() : Hinh("Hinh Vuong"){
            this->canh = 0.0;
        }

        double getCanh() const {
            return this->canh;
        }
        void setCanh(double canh){
            this->canh = canh;
        }

        double tinhDienTich() override {
            return this->canh * this->canh;
        }

        double tinhChuVi() override {
            return 4 * this->canh;
        }

        void nhapTT() override {
            Hinh::nhapTT();
            cout << "   Nhap canh: ";
            cin >> this->canh;
        }
};

class HinhTamGiac : public Hinh{
    private:
        double canhA;
        double canhB;
        double canhC;

    public:
        HinhTamGiac() : Hinh("Hinh Tam Giac"){
            this->canhA = 0.0;
            this->canhB = 0.0;
            this->canhC = 0.0;
        }

        double getCanhA() const { return this->canhA; }
        void setCanhA(double canhA){ this->canhA = canhA; }

        double getCanhB() const { return this->canhB; }
        void setCanhB(double canhB){ this->canhB = canhB; }

        double getCanhC() const { return this->canhC; }
        void setCanhC(double canhC){ this->canhC = canhC; }

        bool kiemTraTamGiac(){
            return (this->canhA + this->canhB > this->canhC) &&
                   (this->canhA + this->canhC > this->canhB) &&
                   (this->canhB + this->canhC > this->canhA);
        }

        double tinhChuVi() override {
            return this->canhA + this->canhB + this->canhC;
        }

        double tinhDienTich() override {
            if(!this->kiemTraTamGiac()){
                return 0.0;
            }
            double p = this->tinhChuVi() / 2;
            return sqrt(p * (p - this->canhA) * (p - this->canhB) * (p - this->canhC));
        }

        void nhapTT() override {
            do {
                Hinh::nhapTT();
                cout << "   Nhap canh A: ";
                cin >> this->canhA;
                cout << "   Nhap canh B: ";
                cin >> this->canhB;
                cout << "   Nhap canh C: ";
                cin >> this->canhC;
                if(!this->kiemTraTamGiac()){
                    cout << "   Ba canh khong tao thanh tam giac, nhap lai!" << endl;
                }
            } while(!this->kiemTraTamGiac());
        }
};

int main(){
    int n;
    cout << "Nhap so luong hinh: ";
    cin >> n;

    vector<Hinh*> ds;

    for(int i = 0; i < n; i++){
        int type;
        cout << "\n-----------------------------------" << endl;
        cout << "Nhap thong tin cho hinh thu " << i + 1 << ":" << endl;
        cout << "Chon loai hinh (1: Tron, 2: Chu nhat, 3: Vuong, 4: Tam giac): ";
        cin >> type;

        Hinh* h = nullptr;
        switch(type){
            case 1: h = new HinhTron(); break;
            case 2: h = new HinhChuNhat(); break;
            case 3: h = new HinhVuong(); break;
            case 4: h = new HinhTamGiac(); break;
            default: h = new HinhTron(); break;
        }
        h->nhapTT();
        ds.push_back(h);
    }

    cout << "DANH SACH THONG TIN CAC HINH" << endl;
    cout << "Ten Hinh\tChu Vi\tDien Tich" << endl;

    for(size_t i = 0; i < ds.size(); i++){
        ds[i]->hienThi();
    }

    for(size_t i = 0; i < ds.size(); i++){
        delete ds[i];
    }

    return 0;
}
