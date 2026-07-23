#include <iostream>

using namespace std;

// Hình 1: Tam giác cân đặc
void inTamGiacCanDac(int h) {
    cout << "--- HINH 1: TAM GIAC CAN DAC ---\n";
    for (int i = 1; i <= h; i++) {
        // In khoảng trắng
        for (int j = 1; j <= h - i; j++) {
            cout << " ";
        }
        // In dấu sao
        for (int j = 1; j <= 2 * i - 1; j++) {
            cout << "*";
        }
        cout << endl;
    }
}

// Hình 2: Tam giác cân ngược đặc
void inTamGiacNguocDac(int h) {
    cout << "\n--- HINH 2: TAM GIAC NGUOC DAC ---\n";
    for (int i = 1; i <= h; i++) {
        // In khoảng trắng
        for (int j = 1; j <= i - 1; j++) {
            cout << " ";
        }
        // In dấu sao
        for (int j = 1; j <= 2 * (h - i) + 1; j++) {
            cout << "*";
        }
        cout << endl;
    }
}

// Hình 3: Tam giác cân rỗng
void inTamGiacCanRong(int h) {
    cout << "\n--- HINH 3: TAM GIAC CAN RONG ---\n";
    for (int i = 1; i <= h; i++) {
        // In khoảng trắng đầu dòng
        for (int j = 1; j <= h - i; j++) {
            cout << " ";
        }

        // In các dấu sao và khoảng trắng bên trong
        if (i == 1) {
            cout << "*";
        } else if (i == h) {
            for (int j = 1; j <= 2 * h - 1; j++) {
                cout << "*";
            }
        } else {
            cout << "*"; // Sao cạnh trái
            for (int j = 1; j <= 2 * i - 3; j++) {
                cout << " "; // Rỗng bên trong
            }
            cout << "*"; // Sao cạnh phải
        }
        cout << endl;
    }
}

// Hình 4: Tam giác cân ngược rỗng
void inTamGiacNguocRong(int h) {
    cout << "\n--- HINH 4: TAM GIAC NGUOC RONG ---\n";
    for (int i = 1; i <= h; i++) {
        // In khoảng trắng đầu dòng
        for (int j = 1; j <= i - 1; j++) {
            cout << " ";
        }

        // In các dấu sao và khoảng trắng bên trong
        if (i == 1) {
            for (int j = 1; j <= 2 * h - 1; j++) {
                cout << "*";
            }
        } else if (i == h) {
            cout << "*";
        } else {
            cout << "*"; // Sao cạnh trái
            for (int j = 1; j <= 2 * (h - i) - 1; j++) {
                cout << " "; // Rỗng bên trong
            }
            cout << "*"; // Sao cạnh phải
        }
        cout << endl;
    }
}

int main() {
    int h;
    
    // Kiểm tra điều kiện 2 < h < 23 theo đề bài
    do {
        cout << "Nhap chieu cao h (2 < h < 23): ";
        cin >> h;
        if (h <= 2 || h >= 23) {
            cout << "Gia tri h khong hop le! Vui long nhap lai.\n";
        }
    } while (h <= 2 || h >= 23);

    // In lần lượt 4 hình
    inTamGiacCanDac(h);
    inTamGiacNguocDac(h);
    inTamGiacCanRong(h);
    inTamGiacNguocRong(h);

    return 0;
}