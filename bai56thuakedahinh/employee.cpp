#include<iostream>
#include <string>
using namespace std;

class Employee{
    private:
        string name;
        int paymentPerHour;
    public:
        Employee(){
            this-> name = "";
            this->paymentPerHour = 0;
        }

        Employee(string name, int paymentPerHour) {
            this -> name = name;
            this -> paymentPerHour = paymentPerHour;
        }

        virtual ~Employee(){}

        void setName(string name){
            this->name = name;
        }

        string getName() {
            return this ->name = name;
        }

        void setPaymentPerHour(int paymentPerHour){
            this ->paymentPerHour = paymentPerHour;
        }

        int getPaymentPerHour(){
            return this->paymentPerHour=paymentPerHour;
        }

        virtual int calulateSalary(){

            return 0;
        }
};


class PartTimeEmployee : public Employee {
    private:
        int workingHours;

    public:
        PartTimeEmployee() : Employee(){
            this->workingHours = 0;
        }

        PartTimeEmployee(string name, int paymentPerHour, int workingHours) :  Employee(name,paymentPerHour) {
                this->workingHours=workingHours;
        }   

        int calulateSalary(){
            return this->workingHours * Employee::getPaymentPerHour();
        }


};

class FullTimeEmployee : public Employee{
    public :
        FullTimeEmployee() : Employee(){
        }


        FullTimeEmployee(string name, int paymentPerHour) :  Employee(name,paymentPerHour) {
        }   


        int calulateSalary(){
        return    Employee::getPaymentPerHour() * 8;
        }
};

int main() {

}