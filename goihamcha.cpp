#include <iostream>
#include <string>
using namespace std;

class Person {
protected:
    string name;
public:
    Person(string name) { this->name = name; }

    void xinChao() {
        cout << "Toi la một con nguoi ten la " << name << "." << endl;
    }
};


class Student : public Person {
private:
    float gpa;
public:
    Student(string name, float gpa) : Person(name) { this->gpa = gpa; }

    // GHI ĐÈ hàm xinChao()
    void xinChao() {

        Person ::xinChao();
        cout << "Dong thoi, toi cung la Sinh Vien voi GPA: " << gpa << endl;
    }

};

int main() {
    Student s("Hoang An", 3.8);
    s.xinChao(); // Gọi hàm của Con
    
    return 0;
}