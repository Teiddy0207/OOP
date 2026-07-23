#include <iostream>
#include <cmath>
// #include <stdexcept>

using namespace std;

class CVector{
    private:
        int size;
        double* data; // ,mang chua so thuc

    public:
        //ham mac dinh
        CVector(){
            this->size = 0;
            this-> data= nullptr;
        }
// Constructor tạo vector với kích thước mong muốn
        CVector(int size){
            if(size <= 0){
                this->size= 0;
                this->data=nullptr;
            } else{
                this->size = size;
                this->data = new double[this->size];

                for(int i = 0; i< this->size;i++){
                    this->data[i]=0.0;
                }
            }
        }

        // Constructor sao chép 

        CVector(const CVector &other){
            this->size = other.size; // 

            if(this->size > 0){
                this ->data = new double[this->size];
                for (int i = 0; i < this->size; i++) {
                    this->data[i]= other.data[i];
                }
            }else{
                this ->data = nullptr;
            }
        }

        ~CVector(){
            if(this->data != nullptr){
                delete[] this->data;
                this->data=nullptr;
            }
        }

//xac dinh vi tri
    double getIndex(int index){
            if(index < 0 || index > this->size){
                cout << "ngoai vung phu song";
            }
            return this->data[index];
    }
//gán giá trị vào vị trí
        double setAt(int index, double value){
            if(index < 0 || index > this->size){
                cout << "ngoai vung phu song";
            }
            return this->data[index] = value;
    }

        double length() {
            double sum = 0.0;
            for(int i = 0; i < this->size; i++) {
                sum += this->data[i] * this->data[i];
            }
            return sqrt(sum);
        }
void nhap() {
        if (this->size <= 0) {
            cout << "Nhap kich thuoc vector: ";
            cin >> this->size;
            if (this->data != nullptr) delete[] this->data;
            this->data = new double[this->size];
        }
        
        cout << "Nhap " << this->size << " phan tu cua vector:\n";
        for (int i = 0; i < this->size; i++) {
            cout << "Vector[" << i << "] = ";
            cin >> this->data[i];
        }
    }


    void xuat() const {
        cout << "(";
        for (int i = 0; i < this->size; i++) {
            cout << this->data[i];
            if (i < this->size - 1) cout << ", ";
        }
        cout << ")\n";
    }
};

int main() {
    cout << "=== 1. KHỞI TẠO VÀ NHẬP VECTOR A ===" << endl;

    CVector vA(3);

    vA.nhap();
    cout << "Vector vA: ";
    vA.xuat();

    cout << "\n=== 2. THỬ LẤY VÀ GÁN GIÁ TRỊ (GET / SET) ===" << endl;

    cout << "Thuc hien setAt(1, 10.5)..." << endl;
    vA.setAt(1, 10.5);
    cout << "Vector vA sau khi gan lai: ";
    vA.xuat();

    cout << "\n=== 3. TÍNH CHIỀU DÀI VECTOR ===" << endl;

    CVector vB(2); 
    vB.setAt(0, 3.0);
    vB.setAt(1, 4.0);

    cout << "Vector vB: ";
    vB.xuat();
    cout << "Chieu dai: " << vB.length() << endl;

    return 0;
}