#include <iostream>
#include <string>
using namespace std;




struct SinhVien
{
    int diemLy;
    int diemToan;
    int diemHoa;
    string hoten;
    int tuoi;
}hs[50];


void sum(int x){
    x = x + 10;
}

int cong (int a, int b) {
    int c = a + b;
    a = 0;
    return c;
}


float cong (float a, float b){
    return a + b;
}

float cong (float a, int b){
    return a + b;
}


void baiTapMang (int n,int a[]){

}



int nhapHocSinh()
{
    int n;

    cout << "Nhap so luong hoc sinh: ";
    cin >> n;
    cin.ignore();

    cout << "Nhap thong tin hoc sinh: " << endl;
    for (int i = 0; i < n; i++) {
        cout << "Ten hoc sinh " << i + 1 << ": ";
        getline(cin, hs[i].hoten);

        cout << "Tuoi: ";
        cin >> hs[i].tuoi;

        cout << "Diem ly: ";
        cin >> hs[i].diemLy;
        cin.ignore();

        cout << "Diem hoa: ";
        cin >> hs[i].diemHoa;
        cin.ignore();

        cout << "Diem toan: ";
        cin >> hs[i].diemToan;
        cin.ignore();
    }

    return n;
}

void inHocSinh(int n)
{
    cout << "Danh sach vua nhap:" << endl;
    for (int i = 0; i < n; i++) {
        float dtb = (hs[i].diemLy + hs[i].diemHoa + hs[i].diemToan) / 3.0f;
        cout << hs[i].hoten << " - " << hs[i].tuoi << " tuoi - diem trung binh: " << dtb << endl;
    }
}
int main (){

    SinhVien sv;
//    hs[0].hoten = "Nguyen Van A";
// hs[0].diem = 8;
// hs[0].tuoi = 20;

// hs[1].hoten = "Tran Thi B";
// hs[1].diem = 9;
// hs[1].tuoi = 21;

//   for (int i = 0; i < 2; i++) {
//     cout << hs[i].hoten << " - " << hs[i].diem << endl;
// }


int soHocSinh = nhapHocSinh();
inHocSinh(soHocSinh);

    int n;
    cout << "Nhap so phan tu: ";
    cin >> n;

    int a[50];   // kích thước cố định, đủ lớn, tránh VLA
    for (int i = 0; i < n; i++) {
        cout << "Nhap a[" << i << "]: ";
        cin >> a[i];
    }
    
    int k = 5;
    int *p = &k;

cout << "Bien: " << p << endl;
    cout << "gia tri dia chi k: " << &k << endl;
        cout << "gia tri  k: " << *p << endl;


    int tinhTong = cong(2,5);

    cout << tinhTong;

    float tong2 = cong(2.5f, 5);
    cout << tong2 << endl;


    float tong3 = cong(3.3f, 3.2f);

    cout << tong2 << endl;


    // int a, b;

    // cout << "nhap a" << endl; cin >> a;
    // cout << "Nhap b:" << endl ; cin >> b;

    // cout <<"a + b = " << cong(a,b) << " a = " << a <<  endl; 

}