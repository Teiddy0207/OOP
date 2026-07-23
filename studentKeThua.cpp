#include <iostream>
#include <string>

using namespace std;
class Person {
    protected:
        string name;
        int age;
    public:
        void personInfo(string name, int age){
            this->name = name;
            this->age = age;
        }
};


class Student : public Person{
    private:
      float gpa;

    public:
        void setGpa(float gpa){
            this->gpa = gpa;
        }

        void displayStudent() {
            cout << "Sinh vien: " << this->name << " | Tuoi: " << this->age << " | GPA: " << this->gpa << endl;
        }
};

class Teacher : public Person {
    private:
        long salary;

    public:
        void setSalary(long salary){
            this->salary = salary;
        }
    void displayTeacer(){
        cout << "Giao vien: " << this->name << " | Tuoi: " << this->age << " | Luong: " << this->salary << " USD" << endl;
    }
};

int main (){
Student s;
    s.personInfo("Hoang Nam", 19); // Hàm này lấy từ class Cha (Person)
    s.setGpa(3.6);                    // Hàm này lấy từ chính class Con (Student)
    s.displayStudent();

    // Tạo thử một đối tượng Teacher
    Teacher t;
    t.personInfo("Thay Son", 40);  // Dùng chung hàm của class Cha
    t.setSalary(2000);                // Dùng hàm riêng của class Con
    t.displayTeacer();

    return 0;
}