#include <iostream>
using namespace std;

class CTime {
    int hour;
    int minute;
    int second;

    void normalize(){
        int totalSeconds = this->hour*3600 + this->minute*60 + this->second;

        if(totalSeconds < 0){
            totalSeconds = 0;
        }

        this->hour=totalSeconds / 3600;
        this->minute=(totalSeconds / 3600) / 60;
        this->second = totalSeconds % 60;
    }

    public:
        CTime(){
        this->hour=0;
        this->minute = 0;
        this->second = 0;
        }

        CTime(int hour , int minute, int second){
        this->hour = hour;
        this->minute = minute;
        this->second = second;
        this->normalize();
        }


    int getHour()  {
        return this->hour;
    }

    int getMinute()  {
        return this->minute;
    }

    int getSecond()  {
        return this->second;
    }

    void setHour(int hour){
        this->hour=hour;
        this->normalize();
    }

    void setMinute(int minute) {
        this->minute = minute;
        this->normalize();
    }

    void setSecond(int second) {
        this->second = second;
        this->normalize();
    }

    long toSecond() const {
return (long)this->hour * 3600 + (long)this->minute * 60 + (long)this->second;
    }

    CTime operator+(int second){
        CTime result;
        result.hour = this->hour;
        result.minute = this->minute;
        result.second = this->second + second;
        result.normalize();
        return result;
    }

   long operator-(const CTime& other) const {
    return this->toSecond() - other.toSecond();
}
CTime& operator++(){
    this->second++;
    this->normalize();
    return *this;
}

CTime& operator--() {
        this->second--;
        this->normalize();
        return *this;
    }

    bool operator==(const CTime& other) const {
        return this->toSecond() == other.toSecond();
    }

    bool operator!=(const CTime& other) const {
        return this->toSecond() != other.toSecond();
    }

    bool operator<(const CTime& other) const {
        return this->toSecond() < other.toSecond();
    }

    bool operator>(const CTime& other) const {
        return this->toSecond() > other.toSecond();
    }

    bool operator<=(const CTime& other) const {
        return this->toSecond() <= other.toSecond();
    }

    bool operator>=(const CTime& other) const {
        return this->toSecond() >= other.toSecond();
    }

};

int main(){
    CTime a(10, 30, 45);
    CTime b(1, 15, 20);

    cout << "a = " << a.getHour() << ":" << a.getMinute() << ":" << a.getSecond() << endl;

    CTime c = a + 30;
    cout << "a + 30s = " << c.getHour() << ":" << c.getMinute() << ":" << c.getSecond() << endl;

    long diff = a - b;
    cout << "a - b = " << diff << " giay" << endl;

    ++a;
    cout << "++a = " << a.getHour() << ":" << a.getMinute() << ":" << a.getSecond() << endl;

    --a;
    cout << "--a = " << a.getHour() << ":" << a.getMinute() << ":" << a.getSecond() << endl;

    cout << "a == b ? " << (a == b) << endl;
    cout << "a > b ? " << (a > b) << endl;

    return 0;
}
