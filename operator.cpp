#include <iostream>
#include <string>
#include <vector>
#include <algorithm>


using namespace std;

class Student {
   private:
        string id;
        string name;
        float gpa;
    public:
        Student(string id, string name, float gpa){
            this->id = id;
            this->name = name;
            this->gpa = gpa;
        }

        string getId() {return this->id;}
        void setId(string id) { this->id = id; }

    string getName() { return this->name; }
    void setName(string name) { this->name = name; }

    float getGpa() { return this->gpa; }
    void setGpa(float gpa) { this->gpa = gpa; }


friend ostream& operator<<(ostream& os, const Student& s) {
        os << "[MSSV: " << s.id << " | Ten: " << s.name << " | GPA: " << s.gpa << "]";
        return os;
    }

    bool operator<(const Student& other){
        return this->gpa < other.gpa;
    }

    bool operator==(const Student& other){
        return this->id == other.id;
    }

};

int main(){
    vector<Student> danhSach;
    danhSach.push_back(Student("B2601", "Nguyen Van An", 3.2));
    danhSach.push_back(Student("B2603", "Tran Thi Binh", 3.9));
    danhSach.push_back(Student("B2602", "Le Hoang Cuong", 2.5));

    cout << "--- CAP NHAT THONG TIN BANG SETTER ---" << endl;
    danhSach[0].setName("Nguyen An An");
    danhSach[0].setGpa(3.5);
    cout << "Thong tin moi cua SV1: " << danhSach[0] << endl; 
    cout << "--------------------------------------------------\n" << endl;

    sort(danhSach.begin(), danhSach.end());

    cout << "--- IN DANH SACH (DUNG CA GETTER LAN TOAN TU <<) ---" << endl;

    for (int i = 0; i < danhSach.size(); i++) {
        cout << "In ca cum: " << danhSach[i] << endl;

        cout << "In bang Getter: Tên -> " << danhSach[i].getName() << " | Diem -> " << danhSach[i].getGpa() << endl;
        cout << endl;
    }

    return 0;
}
