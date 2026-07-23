#include <iostream>

using namespace std;

const int MAX = 100;

class Matrix {
    private:
        int x; // so dong
        int y; // so cot
        double elements[MAX][MAX]; // mang 2 chieu

    public:
        // Constructor khong tham so
        Matrix() {
            this->x = 0;
            this->y = 0;
        }

        // Constructor co tham so: khoi tao ma tran x dong, y cot
        Matrix(int x, int y) {
            this->x = (x > 0 && x <= MAX) ? x : 0;
            this->y = (y > 0 && y <= MAX) ? y : 0;
            for (int i = 0; i < this->x; i++) {
                for (int j = 0; j < this->y; j++) {
                    this->elements[i][j] = 0.0;
                }
            }
        }

        // Constructor sao chep
        Matrix(const Matrix &other) {
            this->x = other.x;
            this->y = other.y;
            for (int i = 0; i < this->x; i++) {
                for (int j = 0; j < this->y; j++) {
                    this->elements[i][j] = other.elements[i][j];
                }
            }
        }

        int getX() const {
            return this->x;
        }

        int getY() const {
            return this->y;
        }

        void nhap() {
            cout << "Nhap so dong: ";
            cin >> this->x;
            cout << "Nhap so cot: ";
            cin >> this->y;

            if (this->x <= 0 || this->x > MAX || this->y <= 0 || this->y > MAX) {
                this->x = 0;
                this->y = 0;
                return;
            }

            cout << "Nhap cac phan tu cua ma tran (" << this->x << "x" << this->y << "):\n";
            for (int i = 0; i < this->x; i++) {
                for (int j = 0; j < this->y; j++) {
                    cout << "  Matrix[" << i << "][" << j << "] = ";
                    cin >> this->elements[i][j];
                }
            }
        }

        void xuat() const {
            for (int i = 0; i < this->x; i++) {
                for (int j = 0; j < this->y; j++) {
                    cout << this->elements[i][j] << "\t";
                }
                cout << endl;
            }
        }

        // Phep cong 2 ma tran (cung kich thuoc)
        Matrix cong(const Matrix &other) const {
            if (this->x != other.x || this->y != other.y) {
                cout << "Khong the cong: hai ma tran khac kich thuoc!" << endl;
                return Matrix();
            }

            Matrix ketQua(this->x, this->y);
            for (int i = 0; i < this->x; i++) {
                for (int j = 0; j < this->y; j++) {
                    ketQua.elements[i][j] = this->elements[i][j] + other.elements[i][j];
                }
            }
            return ketQua;
        }

        // Phep nhan 2 ma tran (so cot cua A = so dong cua B)
        Matrix nhan(const Matrix &other) const {
            if (this->y != other.x) {
                cout << "Khong the nhan: kich thuoc khong phu hop!" << endl;
                return Matrix();
            }

            Matrix ketQua(this->x, other.y);
            for (int i = 0; i < this->x; i++) {
                for (int j = 0; j < other.y; j++) {
                    double tong = 0.0;
                    for (int k = 0; k < this->y; k++) {
                        tong += this->elements[i][k] * other.elements[k][j];
                    }
                    ketQua.elements[i][j] = tong;
                }
            }
            return ketQua;
        }
};

int main() {
    cout << "=== NHAP MA TRAN A ===" << endl;
    Matrix a;
    a.nhap();

    cout << "\n=== XUAT MA TRAN A ===" << endl;
    a.xuat();

    cout << "\n=== SAO CHEP SANG MA TRAN B ===" << endl;
    Matrix b(a);
    cout << "Ma tran B (sao chep tu A):" << endl;
    b.xuat();

    cout << "\n=== NHAP MA TRAN C ===" << endl;
    Matrix c;
    c.nhap();

    cout << "\n=== A + C ===" << endl;
    Matrix tong = a.cong(c);
    tong.xuat();

    cout << "\n=== A * C ===" << endl;
    Matrix tich = a.nhan(c);
    tich.xuat();

    return 0;
}
