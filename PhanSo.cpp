#include <iostream>
using namespace std;

class PhanSo {
    private:
        int tuSo;
        int mauSo;

    public:
        // Constructor mac dinh: 0/1
        PhanSo() {
            this->tuSo = 0;
            this->mauSo = 1;
        }

        // Constructor 2 tham so
        PhanSo(int ts, int ms) {
            this->tuSo = ts;
            this->mauSo = (ms != 0) ? ms : 1;
        }

        int getTuSo() const {
            return this->tuSo;
        }
        int getMauSo() const {
            return this->mauSo;
        }

        void setTuSo(int ts) {
            this->tuSo = ts;
        }
        void setMauSo(int ms) {
            this->mauSo = (ms != 0) ? ms : 1;
        }

        void nhap() {
            cout << "  Nhap tu so: ";
            cin >> this->tuSo;
            cout << "  Nhap mau so: ";
            cin >> this->mauSo;
            if (this->mauSo == 0) this->mauSo = 1;
        }

        void hien() const {
            cout << this->tuSo << "/" << this->mauSo;
        }

        PhanSo cong(const PhanSo &p2) const {
            PhanSo ketQua;
            ketQua.tuSo = this->tuSo * p2.mauSo + p2.tuSo * this->mauSo;
            ketQua.mauSo = this->mauSo * p2.mauSo;
            return ketQua;
        }

        PhanSo nhan(const PhanSo &p2) const{
            PhanSo kq;

            kq.tuSo = this->tuSo * p2.tuSo;
            kq.mauSo = this->mauSo * p2.mauSo;

            return kq;
        }

        
        PhanSo chia(const PhanSo &p2) const {
            PhanSo kq;
            if (p2.tuSo == 0) {
                cout << "Loi: khong the chia cho phan so 0!" << endl;
                return kq;
            }
            kq.tuSo = this->tuSo * p2.mauSo;
            kq.mauSo = this->mauSo * p2.tuSo;
            return kq;
        }

        PhanSo operator+(const PhanSo &p2) const {
            return this->cong(p2);
        }

        PhanSo operator*(const PhanSo &p2) {
            return this->nhan(p2);
        }

        PhanSo operator-(const PhanSo &p2) {
            return this->Tru(p2);
        }

        PhanSo operator/(const PhanSo &p2) const {
            return this->chia(p2);
        }



     
        static PhanSo congTinh(const PhanSo &p1, const PhanSo &p2) {
            // PhanSo ketQua;
            // ketQua.tuSo = p1.tuSo * p2.mauSo + p2.tuSo * p1.mauSo;
            // ketQua.mauSo = p1.mauSo * p2.mauSo;
            // return ketQua;

            PhanSo k = PhanSo();
            return p1.cong(p2);
        }


        PhanSo Tru(PhanSo p2){
               PhanSo ketQua;
            ketQua.tuSo = this->tuSo * p2.mauSo - p2.tuSo * this->mauSo;
            ketQua.mauSo = this->mauSo * p2.mauSo;
            return ketQua;
        }
        friend PhanSo Tru(PhanSo p1, PhanSo p2)
        {
            // PhanSo ketQua;
            // ketQua.tuSo = p1.tuSo * p2.mauSo - p1.tuSo * p2.mauSo;
            // ketQua.mauSo = p1.mauSo * p2.mauSo;
            // return ketQua;
            PhanSo k = PhanSo();
            return p1.Tru(p2);
        }
};

int main() {
    PhanSo p1, p2;

    cout << "Nhap phan so thu 1:" << endl;
    p1.nhap();
    cout << "Nhap phan so thu 2:" << endl;
    p2.nhap();

    PhanSo tong1 = p1.cong(p2);              // goi phuong thuc cong(), khong nap chong toan tu
    PhanSo tong2 = p1 + p2;                  // goi qua nap chong toan tu +
    PhanSo tong3 = PhanSo::congTinh(p1, p2); // goi phuong thuc tinh, qua ten class

    PhanSo tich4 = p1.nhan(p2);
    PhanSo tich5 = p1 * p2;


    PhanSo p5 = Tru(p1,p2);
    // PhanSo p5 = PhanSo::Tru(p1,p2);

    PhanSo hieu6 = p1.Tru(p2);
    PhanSo hieu7 = p1 - p2;

    PhanSo thuong8 = p1.chia(p2);
    PhanSo thuong9 = p1 / p2;

    cout << "Phan so 1: "; p1.hien(); cout << endl;
    cout << "Phan so 2: "; p2.hien(); cout << endl;
    cout << "Tong (goi cong()): "; tong1.hien(); cout << endl;
    cout << "Tong (goi p1 + p2): "; tong2.hien(); cout << endl;
    cout << "Tong (goi congTinh() tinh): "; tong3.hien(); cout << endl;
    cout << "Hieu (goi Tru()): "; hieu6.hien(); cout << endl;
    cout << "Hieu (goi p1 - p2): "; hieu7.hien(); cout << endl;
    cout << "Thuong (goi chia()): "; thuong8.hien(); cout << endl;
    cout << "Thuong (goi p1 / p2): "; thuong9.hien(); cout << endl;

    return 0;
}
