#include <iostream>
#include <string>
using namespace std;

//"Đa hình" hiểu đơn giản là một từ gọi hàm nhưng cho ra nhiều hình thái kết quả khác nhau tùy thuộc vào đối tượng thực tế đang chạy.

// vi du 

//Hãy xem đoạn code ngắn dưới đây. Tôi tạo một con trỏ kiểu Cha (Person*) nhưng lại cho nó trỏ vào một đối tượng Con (Student). 
//Điều này hoàn toàn hợp pháp trong C++ vì "Sinh viên thì cũng là Con người".

// Person* p = new Student("An", 3.9);
// p->xinChao();


// => cai nay se chay lop cha, k chay lop con, boi vi p duoc khai bao tro vao person

class Person {
protected:
    string name;
public:
    Person(string name) { this->name = name; }

    // THÊM CHỮ VIRTUAL VÀO ĐÂY:
    virtual void xinChao() {
        cout << "Toi la con nguoi ten " << name << endl;
    }
};

class Student : public Person {
public:
    Student(string name) : Person(name) {}

    void xinChao() override {
        cout << "Toi la Sinh Vien ten " << name << endl;
    }
};

class Teacher : public Person {
public:
    Teacher(string name) : Person(name) {}

    void xinChao() override {
        cout << "Toi la Giao Vien ten " << name << endl;
    }
};

int main() {
    Person* danhsach[2];

    danhsach[0] = new Student("Nam");
    danhsach[1] = new Teacher("Son");

    for(int i = 0; i < 2; i++) {
        danhsach[i]->xinChao();
        //chỉ viết đúng một dòng code duy nhất, nhưng máy tính tự động biến hóa: lúc thì in ra kiểu của Sinh viên, lúc thì in ra kiểu của Giáo viên.
    }

    delete danhsach[0];
    delete danhsach[1];

    return 0;

}