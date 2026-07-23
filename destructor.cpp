// Đặt vấn đề: Hiểm họa từ việc xóa con trỏ Cha
// Ở bài Đa hình, bạn đã biết ta có thể dùng một con trỏ kiểu Cha (Person*) để trỏ vào đối tượng Con (Student).

// Thằng con Student này có thể xin cấp phát động một mảng dữ liệu rất lớn trong bộ nhớ (ví dụ: danh sách điểm số). Khi dùng xong, ta gọi lệnh delete để giải phóng bộ nhớ.

// !!! Vấn đề nguy hiểm nằm ở đây:
// Giống như hàm xinChao() lúc chưa có chữ virtual, khi bạn delete p, C++ thấy p là kiểu Person*, nó sẽ chỉ chạy hàm hủy (Destructor) của lớp CHA, và bỏ qua hoàn toàn hàm hủy của lớp CON!

//Ký tự ~ (đọc là dấu ngã - tilde) trong C++ là ký hiệu dùng để khai báo một Hàm hủy (Destructor).

#include <iostream>
#include <string>
using namespace std;

// 1. CLASS CHA
class Person {
protected:
    string name;
public:
    Person(string name) { this->name = name; }

    virtual ~Person() {
        cout << "=> [Cha] Da giai phong xong bo nho cua Person." << endl;
    }
};

class Student : public Person {
private:
    int* bangDiem; // Cấp phát động một mảng trong bộ nhớ
public:
    Student(string name) : Person(name) {
        bangDiem = new int[100]; // Thằng con xin 100 ô nhớ vùng RAM
    }

    // Hàm hủy của Con
    ~Student() {
        delete[] bangDiem; // Giải phóng 100 ô nhớ
        cout << "=> [Con] Da giai phong mang bangDiem cua Student." << endl;
    }
};

int main() {
    cout << "--- Khoi tao doi tuong da hinh ---" << endl;
    Person* p = new Student("Hoang Nam");

    cout << "\n--- Tien hanh DELETE con tro kieu Cha ---" << endl;
    delete p; 

    return 0;
}

// Quy tắc "Vàng" nằm lòng trong OOP C++:
// Bất cứ khi nào bạn viết một Class có xu hướng sẽ làm Class Cha (tức là có các class khác kế thừa nó), hãy luôn luôn biến hàm hủy của nó thành hàm hủy ảo bằng từ khóa virtual.

// Thậm chí nếu hàm hủy đó không làm gì cả (rỗng), bạn vẫn nên viết:
//virtual ~Person() {}