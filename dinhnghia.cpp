#include<iostream>

using namespace std;


class DIEM {
    private:
        int x, y;
        int mamau;

    public:
        // DIEM();

        DIEM(){
            this->x = 0;
            this->y = 0;
            this->mamau = 0;
        }

        DIEM(int x, int y, int mamau){
              this->x = x;
            this->y = y;
            this->mamau = mamau;
        }

        void nhap(){
            cout << "Nhap toa do x, y va ma mau: ";
            cin >> x >> y >> mamau;
        }

        void hien(){
                cout << "Toa do: (" << x << ", " << y << "), ma mau: " << mamau << endl;

        }


};


int main(){
    DIEM a;

    a.nhap();
    a.hien();
}