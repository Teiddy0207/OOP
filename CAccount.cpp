#include<iostream>
#include<cmath>


using namespace std;

class CAccount {
    private:
        string ten;
        string stk;
        double tien;
    public:
        CAccount(){
            this->ten = "";
            this->stk = "";
            this->tien = 0.0;
        }
    
        CAccount(string ten, string stk, double tien){
            this->ten = ten;
            this->stk = stk;
            this->tien = tien;
        }
        ~CAccount(){}

        // --- 2. HÀM LẤY DỮ LIỆU (GETTER) ---

    // Lấy tên chủ tài khoản
    string getTen() const {
        return this->ten;
    }

    // Lấy mã số tài khoản
    string getMaSo() const {
        return this->stk;
    }

    // Lấy số tiền trong tài khoản
    double getTien() const {
        return this->tien;
    }

    // --- 3. HÀM THIẾT LẬP TỪNG DỮ LIỆU THÀNH VIÊN (SETTER) ---

    // Thiết lập/cập nhật tên chủ tài khoản
    void setTen(string ten) {
        this->ten = ten;
    }

    // Thiết lập/cập nhật mã số tài khoản
    void setMaSo(string stk) {
        this->stk = stk;
    }

    // Thiết lập/cập nhật số tiền trong tài khoản
    void setTien(double tien) {
        if (tien >= 0) {
            this->tien = tien;
        } else {
            cout << "So tien khong hop le!" << endl;
        }
    }

    void xuat() const {
        cout << "Ten tk: " << this->ten 
             << " | Ma so: " << this->stk 
             << " | So tien: " << this->tien << " VND" << endl;
    }

    int main() {
    cout << "=== 1. KHỞI TẠO TÀI KHOẢN MẶC ĐỊNH & THIẾT LẬP DỮ LIỆU (SETTER) ===" << endl;
    CAccount acc1;
    acc1.setTen("Nguyen Van A");
    acc1.setMaSo("TK1001");
    acc1.setTien(5000000.0);
    acc1.xuat();

    cout << "\n=== 2. KHỞI TẠO TÀI KHOẢN CÓ THAM SỐ VÀ LẤY DỮ LIỆU (GETTER) ===" << endl;
    CAccount acc2("Tran Thi B", "TK1002", 12000000.0);
    
    // Thử dùng các hàm Getter
    cout << "Ten lay duoc: " << acc2.getTen() << endl;
    cout << "Ma so lay duoc: " << acc2.getMaSo() << endl;
    cout << "So tien lay duoc: " << acc2.getTien() << " VND" << endl;

    return 0;
}

};