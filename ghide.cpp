#include <iostream>
#include <string>
using namespace std;


class Person {
    protected:
        string name;
    public: 
        Person(string name){
            this-> name = name;
        }
        void xinChao(){
            cout << "Xin chao! Toi la con nguoi, ten toi la " << name << endl;
        }

};

class Student : public Person {
private:
    float gpa;
public:
    Student(string name, float gpa) : Person(name) {
        this->gpa = gpa;
    }

    void xinChao(){
        cout << "Chao ban! Toi la Sinh Vien: " << name << " | GPA: " << gpa << endl;
    }

};

int main() {
    Person p("Ong Nam");
    p.xinChao();

    cout << "--------------------------------------" << endl;

    Student s("An", 3.9);
    s.xinChao(); 

    return 0;
}

// trùng tên với class cha
// trùng kiểu trả về (không thêm bớt tham số)