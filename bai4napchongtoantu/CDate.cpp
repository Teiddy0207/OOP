#include <iostream>
using namespace std;

class CDate {
    int day;
    int month;
    int year;

    bool isLeapYear(int y) const {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    int daysInMonth(int m, int y) const {
        int days[] = {31, isLeapYear(y) ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return days[m - 1];
    }

    void addOneDay(){
        this->day++;
        if(this->day > daysInMonth(this->month, this->year)){
            this->day = 1;
            this->month++;
            if(this->month > 12){
                this->month = 1;
                this->year++;
            }
        }
    }

    void subOneDay(){
        this->day--;
        if(this->day < 1){
            this->month--;
            if(this->month < 1){
                this->month = 12;
                this->year--;
            }
            this->day = daysInMonth(this->month, this->year);
        }
    }

    public:
        CDate(){
            this->day = 1;
            this->month = 1;
            this->year = 2000;
        }

        CDate(int day, int month, int year){
            this->day = day;
            this->month = month;
            this->year = year;
        }

        int getDay() const { return this->day; }
        int getMonth() const { return this->month; }
        int getYear() const { return this->year; }

        // Phép cộng: Date + số ngày -> Date mới
        CDate operator+(int days) const {
            CDate result = *this;
            for(int i = 0; i < days; i++){
                result.addOneDay();
            }
            return result;
        }

        // Phép trừ: Date - Date -> số ngày (int)
        int operator-(const CDate& other) const {
            CDate a = *this;
            CDate b = other;
            int sign = 1;

            if(a < b){
                sign = -1;
                CDate temp = a;
                a = b;
                b = temp;
            }

            int count = 0;
            while(b < a){
                b.addOneDay();
                count++;
            }
            return sign * count;
        }

        CDate& operator++(){
            this->addOneDay();
            return *this;
        }

        CDate& operator--(){
            this->subOneDay();
            return *this;
        }

        bool operator==(const CDate& other) const {
            return this->day == other.day && this->month == other.month && this->year == other.year;
        }

        bool operator!=(const CDate& other) const {
            return !(*this == other);
        }

        bool operator<(const CDate& other) const {
            if(this->year != other.year) return this->year < other.year;
            if(this->month != other.month) return this->month < other.month;
            return this->day < other.day;
        }

        bool operator>(const CDate& other) const {
            return other < *this;
        }

        bool operator<=(const CDate& other) const {
            return !(other < *this);
        }

        bool operator>=(const CDate& other) const {
            return !(*this < other);
        }
};

int main(){
    CDate d1(28, 2, 2024);
    cout << "d1 = " << d1.getDay() << "/" << d1.getMonth() << "/" << d1.getYear() << endl;

    CDate d2 = d1 + 3;
    cout << "d1 + 3 ngay = " << d2.getDay() << "/" << d2.getMonth() << "/" << d2.getYear() << endl;

    CDate d3(1, 3, 2024);
    int diff = d3 - d1;
    cout << "d3 - d1 = " << diff << " ngay" << endl;

    ++d1;
    cout << "++d1 = " << d1.getDay() << "/" << d1.getMonth() << "/" << d1.getYear() << endl;

    --d1;
    cout << "--d1 = " << d1.getDay() << "/" << d1.getMonth() << "/" << d1.getYear() << endl;

    cout << "d1 == d2 ? " << (d1 == d2) << endl;
    cout << "d1 < d3 ? " << (d1 < d3) << endl;
    cout << "d1 > d3 ? " << (d1 > d3) << endl;

    return 0;
}
