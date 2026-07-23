#include <iostream>
#include <string>
using namespace std;

class Person{
    protected:
        string name;
        int age;
    public:
        Person(string name, int age){
            cout << "=> 1. Constructor cua CHA (Person) dang chay..." << endl;
        this->name = name;
        this->age = age;
        }
};

class Student : public Person {
    private:
        float gpa;
    public:
        Student(string name, int age, float gpa) : Person(name, age) {
            cout << "=> 2. Constructor cua CON (Student) dang chay..." << endl;
            this->gpa = gpa;
        }
    void display() {
        cout << "--- Thong tin sinh vien ---" << endl;
        cout << "Ten: " << this->name << " | Tuoi: " << this->age << " | GPA: " << this->gpa << endl;
    }
};

int main() {
    cout << "--- Bat dau tao object s ---" << endl;
    Student s("Nguyen Van A", 20, 3.8);
    
    cout << "----------------------------" << endl;
    s.display();

    return 0;
}