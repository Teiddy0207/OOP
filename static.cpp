#include <iostream>
#include <string>
using namespace std;


class BankAccount {
    private:
        string owner;
        long balance;
    
    public:
        BankAccount(string owner, long balance) {
            this->owner = owner;
            this->balance = balance;
     }
    
     //void se phai goi qua object cu the, vi du so du A phai cua khach A, k phai
     //cua khach b

     void withdraw(long amount){
        if(amount <= this-> balance){
            this->balance -= amount;
                cout << "==> [" << this->owner << "] Da rut " << amount << " USD. So du con lai: " << this->balance << " USD" << endl;
        }else {
            cout << "==> [" << this->owner << "] Rut tien that bai! Tai khoan khong du." << endl;
        }
     }

     static void showEmergencyGuide() {
        cout << "=========================================" << endl;
        cout << "[HUONG DAN ATM KHAN CAP]" << endl;
        cout << "1. Neu bi nuot the, vui long khong roi khoi cay ATM." << endl;
        cout << "2. Bam nut CANCEL 3 lan de thu huy giao dich." << endl;
        cout << "3. Goi hotline ho tro 24/7: 1900-1234." << endl;
        cout << "=========================================" << endl;
    }
};

int main() {
    BankAccount::showEmergencyGuide();
    cout << "\n--- Khach hang den giao dich ---" << endl;

    BankAccount accAn("Nguyen Van An", 1000);
    BankAccount accBinh("Tran Thi Binh", 500);

    accAn.withdraw(200);   // Tài khoản của An bị trừ 200
    accBinh.withdraw(600); // Bình rút quá số dư -> Báo thất bại
    
    return 0;
}