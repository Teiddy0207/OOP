#include <iostream>


using namespace std;

class CCIRCLE {
    private:
        double r;
    public:
    //constructor (mặc định R -1)
    CCIRCLE(double r = 1){
        this->r = r;
    }

    //destructor
    ~CCIRCLE(){}

    double getBanKinh(){
        return this->r;
    }

    void setBanKinh(double r){
        this->r =r;
    }

    double chuvi(){
        return 2 * 3.14 * r;
    }

    double tinhDienTich() {
    return 3.14159 * r * r;
}
};

int main(){
    int n = 10;

    CCIRCLE mang[n];

   for(int i = 0; i < n; i++) {
    double r;
    cout << "Nhap ban kinh hinh tron " << i+1 << ": ";
    cin >> r;
    mang[i].setBanKinh(r);
   }

    cout << "S max la:" << endl;

    double max = mang[0].tinhDienTich();
    int vitrimax = 0;

    for(int i = 0; i < n; i++) {
        if(mang[i].tinhDienTich() > max){
            max = mang[i].tinhDienTich();
            vitrimax = i;
        }
    }

    cout << "Ban kinh lon nhat: " << mang[vitrimax].getBanKinh()
     << ", dien tich: " << max << endl;

}

