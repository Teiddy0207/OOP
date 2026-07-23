#include<iostream>
#include<cstring>


using namespace std;

    class CString {
        private:
            char* str;
            int length;
    
        public:
            CString(){
                this->length = 0;
                this->str = new char[1];
                this->str[0] = '\0';
                
            }
            CString(const char* s){
                this->length= strlen(s);
                this->str= new char[length + 1];
                strcpy(str,s);
            }
            CString(const CString& other){
                this->length = other.length;
                this->str = new char[this->length + 1];
                strcpy(this->str, other.str);
            }
            ~CString(){
                delete[] str;
            }

            const char* c_str() const {
                return this->str;
            }

            CString& operator=(const CString& other){

                if(this == &other){
                    return *this;
                }
                delete[] this->str;
                this->length=other.length;
                this->str = new char[this->length+1];
                strcpy(this->str, other.str);
                return *this;
            }

            CString operator+(const CString& other) const{
                CString result;
                delete[] result.str;
                result.length = this->length + other.length;
                result.str = new char[this->length + other.length+1];
                strcpy(result.str, this->str);
                strcat(result.str,other.str);
                
                return result;
            }
    
            CString& operator+=(const CString& other){
                char* newStr = new char[this->length+other.length + 1];
                strcpy(newStr, this->str);
                strcat(newStr,other.str);

                delete[] this->str;
                this->str= newStr;
                this->length += other.length;
                return *this;
            }

            char& operator[](int index){
                   return this->str[index] ;   // gợi ý: str tại vị trí index
}

bool operator==(const CString& other) const {
    return strcmp(this->str, other.str) == 0;
}

bool operator!=(const CString& other) const {
    return strcmp(this->str, other.str) != 0;
}

bool operator<(const CString& other) const {
    return strcmp(this->str, other.str) < 0;
}

bool operator>(const CString& other) const {
    return strcmp(this->str, other.str) > 0;
}

bool operator<=(const CString& other) const {
    return strcmp(this->str, other.str) <= 0;
}

bool operator>=(const CString& other) const {
    return strcmp(this->str, other.str) >= 0;
}
        };

int main(){
    CString a("hello");
    CString b("world");

    CString c = a + b;
    cout << "a + b = " << c.c_str() << endl;

    CString d("abc");
    d += b;
    cout << "d += b -> d = " << d.c_str() << endl;

    CString e;
    e = a;
    cout << "e = a -> e = " << e.c_str() << endl;

    cout << "a[0] = " << a[0] << endl;
    a[0] = 'H';
    cout << "sau khi a[0] = 'H' -> a = " << a.c_str() << endl;

    cout << "a == b ? " << (a == b) << endl;
    cout << "a != b ? " << (a != b) << endl;
    cout << "a < b ? " << (a < b) << endl;
    cout << "a > b ? " << (a > b) << endl;

    return 0;
}

