# Ghi chú học Lập trình hướng đối tượng (C++) — buổi học CTime & CString

## 1. Class là gì, `this` là gì

### 1.1. Class cơ bản

Một `class` là khuôn mẫu gom biến (thuộc tính) + hàm (phương thức) lại với nhau. Mặc định mọi thứ trong `class` là `private` — bên ngoài không được đụng trực tiếp, phải qua các hàm khai báo ở phần `public:`.

```cpp
class CTime {
    int hour;      // private mặc định
    int minute;
    int second;

    public:
        int getHour() { return this->hour; }
};
```

### 1.2. `this` — con trỏ tới chính object đang gọi hàm

`this` là 1 con trỏ được C++ **tự động tạo sẵn** bên trong mọi hàm thành viên, luôn trỏ tới object đang gọi hàm đó.

Nó hoàn toàn tương tự việc bạn tự khai báo 1 con trỏ:
```cpp
int a = 5;
int* p = &a;      // bạn tự khai báo, tự trỏ tới a
```
```cpp
CTime t(10, 0, 0);
// bên trong 1 hàm thành viên của t, tưởng tượng C++ ngầm viết:
// CTime* this = &t;
```

Khác biệt: `this` không cần khai báo, luôn tồn tại sẵn trong hàm thành viên, và không gán lại được (còn `p` thì tự khai báo và có thể đổi).

| Ký hiệu | Ý nghĩa | Kiểu |
|---|---|---|
| `this` | địa chỉ của object hiện tại | `CTime*` (con trỏ) |
| `*this` | chính object hiện tại (giải tham chiếu `this`) | `CTime` |
| `this->hour` | biến `hour` bên trong object mà `this` trỏ tới | `int` |

**Vì sao cần `this->` khi tên trùng tham số:**
```cpp
void setHour(int hour){
    this->hour = hour;   // BẮT BUỘC có this->, nếu không "hour = hour" sẽ chỉ là tham số tự gán cho chính nó, không đụng gì tới biến thành viên
}
```

## 2. Tham chiếu (`&`) và con trỏ (`*`) khi trả về từ hàm

Ba kiểu trả về khác nhau, dùng cho 3 mục đích khác nhau:

| Kiểu trả về | Ý nghĩa | Khi nào dùng |
|---|---|---|
| `CTime` | trả về **bản sao mới** | Phép tính tạo ra 1 giá trị mới, ví dụ `a + 5` |
| `CTime&` | trả về **chính object gốc**, không copy | Toán tử sửa object rồi trả lại chính nó, ví dụ `++t` |
| `CTime*` | trả về **địa chỉ** | Ít dùng trong operator overloading thông thường |

### Ví dụ: `operator+` (trả `CTime`) vs `operator-` (trả `long`)

```cpp
CTime operator+(int second){        // trả về CTime -> vì "giờ + số giây = 1 mốc giờ mới"
    CTime result;
    result.second = this->second + second;
    result.normalize();
    return result;                  // bản sao MỚI
}

long operator-(const CTime& other) const {   // trả về long -> vì "giờ - giờ = khoảng cách (số)"
    return this->toSecond() - other.toSecond();
}
```
So sánh với ngày tháng đời thực: `ngày + 5 = 1 ngày cụ thể` (kiểu ngày), còn `ngày1 - ngày2 = số ngày cách nhau` (kiểu số).

### Ví dụ: `operator++` trả về `CTime&`

```cpp
CTime& operator++(){
    this->second++;
    this->normalize();
    return *this;     // trả về CHÍNH object này, không copy, không phải địa chỉ
}
```
Trả `CTime&` (không phải `CTime` hay `CTime*`) vì `++` tiền tố theo quy ước C++ phải: sửa trực tiếp object gốc, rồi trả về chính nó (không copy dư thừa) để có thể viết `(++t).getHour()`.

### Tiền tố (`++t`) vs hậu tố (`t++`)

```cpp
CTime& operator++(){        // TIỀN TỐ: ++t -> trả về tham chiếu, không copy
    this->second++;
    this->normalize();
    return *this;
}

CTime operator++(int){       // HẬU TỐ: t++ -> có tham số int giả để phân biệt, trả về BẢN SAO của giá trị TRƯỚC KHI tăng
    CTime old = *this;
    this->second++;
    this->normalize();
    return old;
}
```

## 3. Bug thực tế gặp trong `CTime::normalize()`

```cpp
void normalize(){
    int totalSeconds = this->hour*3600 + this->minute*60 + this->second;
    if (totalSeconds < 0) totalSeconds = 0;

    this->hour = totalSeconds / 3600;
    this->minute = (totalSeconds / 3600) / 60;   // SAI — luôn gần bằng 0
    this->second = totalSeconds % 60;
}
```
Công thức đúng để lấy phút: phải lấy **phần dư sau khi trừ hết số giờ**, rồi mới chia cho 60:
```cpp
this->minute = (totalSeconds % 3600) / 60;   // ĐÚNG
```
Bài học: khi quy đổi tổng số giây ra giờ/phút/giây, luôn dùng `% 3600` trước để loại phần giờ, rồi mới `/ 60` để ra phút.

## 4. Bộ nhớ động: `new` / `delete` (dùng trong `CString`)

### 4.1. Vì sao cần cấp phát động

Chuỗi ký tự có độ dài thay đổi tùy lúc, nên không thể dùng mảng cố định (`char str[100]`). Phải xin đúng lượng bộ nhớ cần thiết lúc chạy chương trình bằng `new`.

```cpp
char* str;
str = new char[length + 1];   // xin cấp phát 1 mảng char, kích thước length+1
```
**Vì sao `+1`:** chuỗi kiểu C luôn cần thêm 1 ký tự `'\0'` ở cuối để đánh dấu kết thúc — nếu thiếu, các hàm như `strlen`, `strcpy`, `cout <<` sẽ không biết dừng ở đâu, đọc lố ra ngoài vùng nhớ.

### 4.2. `new`/`delete` phải đi cùng loại tương ứng

| Cấp phát | Giải phóng |
|---|---|
| `new Kieu(...)` (1 object đơn) | `delete p;` |
| `new Kieu[n]` (mảng nhiều phần tử) | `delete[] p;` |

Dùng sai loại (`delete` cho vùng cấp bằng `new[]`) là **hành vi không xác định (undefined behavior)** — chương trình có thể vẫn chạy "có vẻ" ổn, nhưng thực chất đã hỏng, lỗi có thể xuất hiện bất ngờ sau đó.

### 4.3. Destructor — nơi trả lại bộ nhớ đã mượn

```cpp
~CString(){
    delete[] str;   // mỗi new phải có 1 delete tương ứng, nếu không -> rò rỉ bộ nhớ (memory leak)
}
```

## 5. Rule of Three: Destructor + Copy constructor + `operator=`

Nếu class cần viết tay 1 trong 3 thứ sau (vì có quản lý tài nguyên như con trỏ động), thường phải viết tay cả 3:
1. **Destructor** — dọn dẹp khi object bị hủy.
2. **Copy constructor** — tạo bản sao đúng cách khi có object mới.
3. **`operator=` (copy assignment)** — gán đúng cách khi object đã có sẵn.

Thiếu 1 trong 3, C++ tự sinh bản mặc định chỉ copy **con trỏ** (copy địa chỉ), không copy nội dung — khiến 2 object trỏ chung 1 vùng nhớ, dẫn tới lỗi **double free / dangling pointer** (1 object bị hủy làm object kia trỏ vào vùng nhớ đã xóa).

### 5.1. Copy constructor vs `operator=` — khác nhau ở điểm nào

| | Copy constructor | `operator=` |
|---|---|---|
| Khi nào gọi | Tạo **object hoàn toàn mới** | Object **đã tồn tại**, giờ gán lại nội dung |
| Cú pháp | `CString b = a;` hoặc `CString b(a);` | `b = a;` (b đã khai báo từ trước) |
| Có cần `delete[]` cũ không | Không — object mới, chưa có gì để xóa | Có — phải xóa nội dung cũ trước khi gán mới, tránh rò rỉ bộ nhớ |
| Kiểu trả về | Không có (constructor không trả về gì) | `CString&` (để viết được `a = b = c;`) |

Ví von dễ nhớ: **copy constructor = photocopy ra 1 tờ giấy MỚI**; **`operator=` = xóa nội dung tờ giấy CŨ đang có, chép nội dung mới vào**. Quan trọng: **cả 2 cách đều KHÔNG làm mất object nguồn (`a`)** — sau khi copy/gán, `a` vẫn còn nguyên, độc lập, không bị ảnh hưởng.

```cpp
CString(const CString& other){                 // copy constructor
    this->length = other.length;
    this->str = new char[this->length + 1];    // object MỚI, cấp phát thẳng, không cần delete gì trước
    strcpy(this->str, other.str);
}

CString& operator=(const CString& other){       // operator=
    if(this == &other){ return *this; }         // check tự-gán (a = a) trước
    delete[] this->str;                          // xóa nội dung CŨ trước
    this->length = other.length;
    this->str = new char[this->length + 1];
    strcpy(this->str, other.str);
    return *this;
}
```

### 5.2. Vấn đề tự gán (self-assignment): `a = a`

Nếu không kiểm tra `this == &other`, khi `a = a` chạy: `this` và `&other` là **cùng 1 địa chỉ**. Dòng `delete[] this->str;` sẽ xóa luôn dữ liệu của `other` (vì là cùng vùng nhớ), khiến dòng `strcpy(this->str, other.str)` ngay sau đó **đọc từ vùng nhớ đã bị xóa** — lỗi nghiêm trọng, kết quả không đoán trước được.

Cách phòng tránh: kiểm tra ngay đầu hàm, nếu đang tự gán thì thoát luôn, không làm gì cả.

## 6. `operator+` (tạo object mới) vs `operator+=` (sửa object hiện tại)

```cpp
// operator+ : KHÔNG sửa this/other, tạo ra object MỚI rồi trả về
CString operator+(const CString& other) const {
    CString result;
    result.length = this->length + other.length;
    result.str = new char[result.length + 1];
    strcpy(result.str, this->str);     // copy chuỗi mình vào trước
    strcat(result.str, other.str);     // strcat = NỐI thêm vào sau '\0' hiện có (khác strcpy = ghi đè từ đầu)
    return result;
}

// operator+= : SỬA TRỰC TIẾP this, không tạo object mới
CString& operator+=(const CString& other){
    char* newStr = new char[this->length + other.length + 1];
    strcpy(newStr, this->str);
    strcat(newStr, other.str);
    delete[] this->str;      // xóa vùng nhớ CŨ (sau khi đã copy xong sang newStr)
    this->str = newStr;
    this->length += other.length;
    return *this;
}
```

**Lưu ý thứ tự quan trọng** trong `operator+=`: phải copy dữ liệu cũ sang `newStr` xong xuôi rồi **mới** `delete[] this->str`. Nếu xóa trước, sẽ mất dữ liệu cần copy (đọc từ vùng nhớ đã xóa).

Cách khác gọn hơn (tận dụng `operator+` và `operator=` đã viết), đánh đổi lấy hiệu năng thấp hơn (tạo thêm 1 object tạm):
```cpp
CString& operator+=(const CString& other){
    *this = *this + other;
    return *this;
}
```

## 7. `strcpy`, `strcat`, `strcmp` (thư viện `<cstring>`)

| Hàm | Việc làm |
|---|---|
| `strcpy(đích, nguồn)` | Copy toàn bộ nội dung `nguồn` vào `đích`, **ghi đè từ đầu** |
| `strcat(đích, nguồn)` | **Nối thêm** `nguồn` vào ngay sau vị trí `'\0'` hiện có của `đích` |
| `strlen(s)` | Đếm số ký tự của `s` (không tính `'\0'`) |
| `strcmp(a, b)` | So sánh nội dung 2 chuỗi theo thứ tự từ điển |

### `strcmp` trả về gì

| Kết quả | Ý nghĩa |
|---|---|
| `0` | 2 chuỗi giống hệt nhau |
| số âm | `a` "nhỏ hơn" `b` (đứng trước theo từ điển) |
| số dương | `a` "lớn hơn" `b` (đứng sau theo từ điển) |

```cpp
strcmp("apple", "apple");    // = 0
strcmp("apple", "banana");   // < 0   (vì 'a' đứng trước 'b')
strcmp("banana", "apple");   // > 0
strcmp("apple", "app");      // > 0   ("app" là tiền tố của "apple" -> "app" nhỏ hơn)
```

### Dùng `strcmp` để viết các phép so sánh — luôn phải so kết quả với `0`

**Lỗi hay gặp:** quên so sánh với `0`, chỉ trả thẳng kết quả `strcmp` (ép kiểu ngầm sang `bool`: khác 0 → `true`, bằng 0 → `false`) — khiến `==`, `<`, `>`, `<=`, `>=` đều cho ra kết quả **giống hệt nhau** (chỉ phân biệt được "khác nhau hay không", không phân biệt được thứ tự trước/sau).

```cpp
// SAI — thiếu so sánh với 0
bool operator==(const CString& other) const {
    return strcmp(this->str, other.str);   // ép bool: khác 0 = true -> NGƯỢC nghĩa của "=="!
}

// ĐÚNG
bool operator==(const CString& other) const { return strcmp(this->str, other.str) == 0; }
bool operator!=(const CString& other) const { return strcmp(this->str, other.str) != 0; }
bool operator<(const CString& other)  const { return strcmp(this->str, other.str) < 0; }
bool operator>(const CString& other)  const { return strcmp(this->str, other.str) > 0; }
bool operator<=(const CString& other) const { return strcmp(this->str, other.str) <= 0; }
bool operator>=(const CString& other) const { return strcmp(this->str, other.str) >= 0; }
```

## 8. `operator[]` — truy cập ký tự theo vị trí

```cpp
char& operator[](int index){
    return this->str[index];
}
```
Trả về `char&` (tham chiếu tới đúng ký tự trong bộ nhớ), **không phải** `char` thường — để cho phép cả đọc (`char c = s[0];`) lẫn ghi (`s[0] = 'X';`) trực tiếp lên nội dung thật của chuỗi.

## 9. Checklist lỗi hay gặp khi tự viết class quản lý bộ nhớ động

- [ ] Quên `+1` khi cấp phát cho chuỗi (thiếu chỗ cho `'\0'`).
- [ ] Dùng `delete` thay vì `delete[]` cho vùng nhớ cấp bằng `new[]`.
- [ ] `operator=` thiếu kiểm tra tự-gán (`this == &other`).
- [ ] `operator=` quên `delete[]` vùng nhớ cũ trước khi cấp lại (rò rỉ bộ nhớ).
- [ ] Thiếu copy constructor khi đã có destructor + `operator=` (vi phạm Rule of Three).
- [ ] `operator+=`: xóa vùng nhớ cũ **trước** khi copy xong dữ liệu sang vùng nhớ mới (mất dữ liệu nguồn).
- [ ] Các phép so sánh dùng `strcmp` nhưng **quên so sánh kết quả với `0`**.
- [ ] Định nghĩa trùng tên hàm (2 `operator+=` cùng chữ ký) — lỗi biên dịch "redefinition".
