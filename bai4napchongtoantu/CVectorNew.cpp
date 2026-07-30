#include<iostream>
#include<cstring>


using namespace std;

class CVector {
    private:
        int* data;
        int size;
    public:
        CVector(){
            this->size =0;
            this->data = nullptr;
        }

        CVector(int size){
            if(size < 0){
                this->size = 0;
                this->data = nullptr;
                return;
            }
            
            this->size=size;
            this->data = new int[size];
            for(int i = 0; i< size;i++){
                this->data[i] = 0;
            }
        }

        CVector(const CVector& other){
            this->size = other.size;
            this->data = new int[other.size];
            for(int i = 0;i< this->size; i++){
                this->data[i] = other.data[i];
            }
        }

        ~CVector(){
            delete[] this->data;
        }

        int getSize() const {
            return this->size;
        }

        void print() const {
            cout << "[";
            for(int i = 0; i < this->size; i++){
                cout << this->data[i];
                if(i != this->size - 1) cout << ", ";
            }
            cout << "]";
        }

        CVector& operator=(const CVector& other){
            if(this == &other){
                return *this;
            }

            delete[] this->data;

            this->size= other.size;
            this->data= new int[other.size];

            for(int i = 0; i < this->size;i++){
                this->data[i] = other.data[i];
            }

            return *this;
        }

        CVector operator+(const CVector& other) const {
            CVector result(this->size);         
        for(int i = 0; i < this->size; i++){
            result.data[i] = this->data[i] +  other.data[i];           
        }
        return result;
}


CVector& operator+=(const CVector& other){
    for(int i = 0; i < this->size; i++){
        this->data[i] += other.data[i];  
    }
    return *this;
}


int& operator[](int index){
    return this->data[index] ;
}

bool operator==(const CVector& other) const {
    if(this->size != other.size){
        return false;
    }
    for(int i = 0; i < this->size; i++){
        if(this->data[i] != other.data[i]){
            return false;
        }
    }
    return true;
}

bool operator!=(const CVector& other) const {
    return !(*this == other);
}
};

int main(){
    CVector a(3);
    a[0] = 1; a[1] = 2; a[2] = 3;

    CVector b(3);
    b[0] = 4; b[1] = 5; b[2] = 6;

    cout << "a = "; a.print(); cout << endl;
    cout << "b = "; b.print(); cout << endl;

    CVector c = a + b;
    cout << "a + b = "; c.print(); cout << endl;

    a += b;
    cout << "a += b -> a = "; a.print(); cout << endl;

    CVector d;
    d = b;
    cout << "d = b -> d = "; d.print(); cout << endl;

    cout << "d == b ? " << (d == b) << endl;
    cout << "d != b ? " << (d != b) << endl;


    int n;

    CVector* ds = new CVector[n];
    ds[0] = CVector(2); // Vector 0 có 2 phần tử
    ds[0][0] = 10;
    ds[0][1] = 20;

    return 0;
}
