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

        friend class PhanSoBan; 
};

class PhanSoBan {
    public:
        PhanSo cong(const PhanSo &p1, const PhanSo &p2) {
            PhanSo ketQua;
            ketQua.tuSo = p1.tuSo * p2.mauSo + p2.tuSo * p1.mauSo;
            ketQua.mauSo = p1.mauSo * p2.mauSo;
            return ketQua;
        }

        PhanSo tru(const PhanSo &p1, const PhanSo &p2) {
            PhanSo ketQua;
            ketQua.tuSo = p1.tuSo * p2.mauSo - p2.tuSo * p1.mauSo;
            ketQua.mauSo = p1.mauSo * p2.mauSo;
            return ketQua;
        }

        PhanSo nhan(const PhanSo &p1, const PhanSo &p2) {
            PhanSo ketQua;
            ketQua.tuSo = p1.tuSo * p2.tuSo;
            ketQua.mauSo = p1.mauSo * p2.mauSo;
            return ketQua;
        }
};

int main() {
    PhanSo p1, p2;

    cout << "Nhap phan so thu 1:" << endl;
    p1.nhap();
    cout << "Nhap phan so thu 2:" << endl;
    p2.nhap();

    PhanSoBan tinhToan;
    PhanSo tong = tinhToan.cong(p1, p2);
    PhanSo hieu = tinhToan.tru(p1, p2);
    PhanSo tich = tinhToan.nhan(p1, p2);

    cout << "Phan so 1: "; p1.hien(); cout << endl;
    cout << "Phan so 2: "; p2.hien(); cout << endl;
    cout << "Tong (tinhToan.cong(p1, p2)): "; tong.hien(); cout << endl;
    cout << "Hieu (tinhToan.tru(p1, p2)): "; hieu.hien(); cout << endl;
    cout << "Tich (tinhToan.nhan(p1, p2)): "; tich.hien(); cout << endl;

    return 0;
}
