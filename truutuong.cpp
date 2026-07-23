// Chúng ta có class cha Person (Con người). Nhưng bạn hãy ngẫm nghĩ xem: Trong đời thực, có ai chỉ chung chung là "Con người" không?

// Đi ra đường, bạn gặp một Sinh viên, một Giáo viên, một Bác sĩ... chứ không bao giờ gặp một sinh vật "chung chung" chỉ có tên là "Con người".

// Tương tự, trong game, bạn gặp con Quái vật, Chiến binh, Pháp sư... chứ không có con nào tên là "Nhân vật chung chung".

// Do đó, việc ở hàm main ai đó vô tình viết lệnh tạo ra một đối tượng Person chung chung là rất vô lý:


//Hơn nữa, ở class cha Person, hàm xinChao() ta cũng không biết viết nội dung gì cho đúng, vì mỗi nghề nghiệp chào một kiểu khác nhau.

// -> biến Person thành một Lớp trừu tượng (Abstract Class) — tức là lớp này chỉ sinh ra để làm cái "khung" cho các con kế thừa, cấm không cho ai tạo đối tượng từ nó. Đồng thời, hàm xinChao() sẽ biến thành Hàm thuần ảo (không có nội dung, ép các con bắt buộc phải tự viết).

//syntax: virtual void xinChao() = 0;

#include <iostream>
#include <string>
using namespace std;

class Person {
protected:
    string name;
public:
    Person(string name) { this->name = name; }

    virtual void xinChao() = 0; 
};

class Student : public Person {
public:
    Student(string name) : Person(name) {}

    // Bắt buộc phải viết lại hàm xinChao(), nếu quên sẽ bị LỖI COMPILER ngay
    void xinChao() override {
        cout << "Em la Sinh vien, ten la " << name << endl;
    }

    
};

class Teacher : public Person {
public:
    Teacher(string name) : Person(name) {}

    void xinChao() override {
        cout << "Toi la Giao vien, ten la " << name << endl;
    }
};

int main() {
    // THỬ NGHIỆM 1: Tạo thử đối tượng Person chung chung
    // Person p("Ai do"); 
    // ==> LỖI NGAY: "Cannot declare variable 'p' to be of abstract type 'Person'"
    // C++ đã bảo vệ code của bạn thành công!

    // THỬ NGHIỆM 2: Dùng con trỏ kiểu cha để quản lý các con (Đa hình) vẫn chạy cực tốt
    Person* s = new Student("Hoang");
    Person* t = new Teacher("Thay Minh");

    s->xinChao(); 
    t->xinChao(); 

    delete s;
    delete t;
    return 0;
}