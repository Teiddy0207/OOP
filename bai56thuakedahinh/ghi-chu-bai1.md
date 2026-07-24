# Ghi chú bài 1 — Kế thừa & Đa hình (`PhongTro` / `PhongKhepKin` / `PhongKhongKhepKin`)

## 1. Các lỗi đã gặp và cách sửa

### Lỗi 1: Hàm `const` gọi hàm KHÔNG `const`
Ban đầu `xuat() const` gọi `getSoNuoc()` và `tinhTienNha()` (2 hàm không có `const`) → lỗi biên dịch `discards qualifiers`.

**Nguyên lý:** khi hàm khai báo `const`, bên trong hàm `this` trở thành con trỏ chỉ-đọc (`const PhongTro*`) — không được phép gọi bất kỳ hàm nào "có khả năng sửa object" (tức là hàm không `const`), dù thân hàm đó thực chất có sửa gì hay không.

**2 cách sửa hợp lệ:**
- Thêm `const` vào cả `getSoNuoc()` và `tinhTienNha()` (nếu chúng thực sự không sửa gì), hoặc
- Bỏ `const` ở `xuat()` (cách bài đang dùng hiện tại) — chấp nhận `xuat()` không cam kết "chỉ đọc".

### Lỗi 2: Thiếu dấu `;` sau khi đóng `class`
```cpp
class PhongKhongKhepKin : public PhongTro{
    ...
}        // THIẾU ";"
```
Khai báo `class` (khác với hàm bình thường) luôn phải kết thúc bằng `};`. Thiếu dấu `;` khiến trình biên dịch báo "expected a ';' after class definition".

### Lỗi 3: Gõ nhầm dấu phẩy `,` thay vì dấu chấm `.` trong số thập phân
```cpp
return this->giaThue + (this->soDien * 1900,0) + 10000.0;   // SAI
```
`1900,0` không phải số thập phân `1900.0` — dấu phẩy ở đây bị hiểu là **toán tử phẩy (comma operator)**: tính `this->soDien * 1900` rồi **vứt bỏ**, chỉ giữ giá trị `0`. Cả cụm `(this->soDien * 1900,0)` luôn bằng `0` dù `soDien` là gì — sai kết quả tính tiền mà **không có lỗi biên dịch**, chỉ có 1 warning dễ bỏ qua (`left operand of comma operator has no effect`).

**Bài học:** luôn dùng dấu `.` cho số thập phân trong C++, không phải `,` (khác với cách viết số ở Việt Nam ngoài đời).

### Lỗi 4: Dùng nhầm `=` (gán) thay vì `==` (so sánh) trong `if`
```cpp
if(type = 1) { ... }   // SAI
```
`type = 1` là **gán** giá trị `1` vào `type`, biểu thức này trả về `1` (luôn đúng trong `if`) → nhánh `if` **luôn luôn chạy**, bất kể người dùng nhập gì, và còn âm thầm ghi đè giá trị `type` vừa nhập.

**Sửa:** `if(type == 1)`. Đây là lỗi rất kinh điển trong C++ — chỉ thiếu 1 dấu `=` mà hậu quả lớn.

## 2. Vì sao phải dùng con trỏ (`PhongTro*`) để lưu danh sách các loại phòng khác nhau

```cpp
vector<PhongTro*> ds;   // danh sách chứa CON TRỎ, không phải object trực tiếp
```

### Lý do 1 — cần chứa nhiều loại khác nhau trong 1 danh sách
`PhongKhepKin` và `PhongKhongKhepKin` là 2 class khác nhau (dù cùng kế thừa `PhongTro`). Không thể có 1 `vector` chứa lẫn lộn 2 kiểu khác nhau trực tiếp, nhưng **con trỏ tới lớp cha có thể trỏ tới object của bất kỳ lớp con nào** của nó.

### Lý do 2 — tránh "cắt xén object" (object slicing)
```cpp
PhongKhepKin pkk;
PhongTro p = pkk;   // p chỉ còn phần PhongTro, MẤT hết soNuoc và hành vi riêng của PhongKhepKin
```
Nếu lưu theo **giá trị** (không phải con trỏ/tham chiếu) vào 1 biến kiểu lớp cha, C++ chỉ copy đúng phần dữ liệu lớp cha, cắt bỏ phần mở rộng của lớp con.

### Lý do 3 — `virtual` + con trỏ mới cho phép gọi ĐÚNG hàm của lớp con (dynamic dispatch)
```cpp
PhongTro* p = new PhongKhepKin();
p->nhap();   // dù p khai báo kiểu PhongTro*, vẫn gọi ĐÚNG PhongKhepKin::nhap()
```
Nhờ các hàm khai báo `virtual` trong `PhongTro`, khi gọi qua con trỏ, chương trình tra cứu **lúc chạy (runtime)** xem object thực sự là kiểu gì rồi gọi đúng phiên bản hàm — cơ chế này **chỉ hoạt động qua con trỏ/tham chiếu**, không hoạt động nếu dùng biến giá trị trực tiếp (do bị object slicing).

## 3. `new` / `delete` trong bài này

```cpp
PhongKhepKin* p = new PhongKhepKin();   // tạo object THẬT trên heap, sống lâu hơn phạm vi vòng lặp for
ds.push_back(p);                         // lưu địa chỉ vào danh sách để dùng lại sau này
```
Nếu khai báo trực tiếp (`PhongKhepKin room;`) mà không dùng `new`, `room` sẽ **tự động bị hủy** khi hết vòng lặp `{}` — con trỏ lưu trong `ds` sẽ trỏ tới vùng nhớ đã mất (dangling pointer). Phải dùng `new` để object tồn tại tới khi chủ động `delete`.

File hiện tại **đã xử lý đúng** — có vòng lặp giải phóng bộ nhớ ở cuối `main()`:
```cpp
for (int i = 0; i < ds.size(); i++) {
    delete ds[i];
}
```

## 4. Cảnh báo còn sót lại (chưa gây lỗi sai kết quả, nhưng nên biết)

### `delete ds[i];` với lớp cha KHÔNG có destructor `virtual`
Trình biên dịch cảnh báo: *"deleting object of polymorphic class type 'PhongTro' which has non-virtual destructor might cause undefined behavior"*.

**Vấn đề:** `ds[i]` khai báo kiểu `PhongTro*`, nhưng thực tế có thể đang trỏ tới `PhongKhepKin` hoặc `PhongKhongKhepKin`. Khi gọi `delete` qua con trỏ lớp cha mà **destructor không phải `virtual`**, chương trình chỉ chạy destructor của `PhongTro`, **không** chạy destructor riêng của lớp con (nếu lớp con có tài nguyên riêng cần dọn — hiện tại các lớp con không có tài nguyên động nào nên chưa gây lỗi thực tế, nhưng đây là "quả bom hẹn giờ" nếu sau này thêm tài nguyên vào lớp con).

**Cách sửa chuẩn (nguyên tắc chung khi có lớp kế thừa dùng đa hình):**
```cpp
class PhongTro{
    ...
    virtual ~PhongTro() {}   // thêm destructor virtual, dù thân hàm rỗng
};
```
**Quy tắc cần nhớ:** bất kỳ class nào có hàm `virtual` (tức là được thiết kế để dùng đa hình qua con trỏ lớp cha) thì **luôn nên có destructor `virtual`**, để đảm bảo `delete` qua con trỏ lớp cha gọi đúng chuỗi destructor của lớp con → lớp cha.

### Cảnh báo `sign-compare`
```cpp
for(int i = 0; i < ds.size(); i++)
```
`ds.size()` trả về kiểu `size_t` (số nguyên không dấu), so sánh với `int i` (có dấu) gây cảnh báo. Không sai chức năng ở đây (vì `i` luôn không âm), nhưng cách viết chuẩn hơn là dùng `size_t i` hoặc `int i = 0; i < (int)ds.size(); i++`.
