Nạp chồng toán tử (operator overloading) là việc định nghĩa lại toán tử để hỗ trợ các phép toán trên những kiểu dữ liệu cụ thể. Nạp chồng toán tử là một trường hợp đặc biệt của nạp chồng hàm (function overloading).

> Khi một toán tử xuất hiện trong một biểu thức và ít nhất một toán hạng của toán tử đó có kiểu lớp (class) hoặc kiểu liệt kê (enum), phân giải nạp chồng (overload resolution) sẽ được sử dụng để xác định hàm do người dùng định nghĩa nào thỏa mãn khai báo tương ứng cần được gọi.[^ref1]

Nói một cách dễ hiểu, nếu coi việc sử dụng "toán tử" như việc gọi một hàm đặc biệt (chẳng hạn coi `1+2` như gọi `add(1, 2)`), và ít nhất một tham số (toán hạng) của hàm này có kiểu `class`, `struct` hoặc `enum`, trình biên dịch cần dựa vào kiểu của các toán hạng để quyết định nên gọi hàm tự định nghĩa nào.

Trong C++, chúng ta có thể nạp chồng hầu hết tất cả các toán tử hiện có.

???+ note "Liệt kê một số toán tử có thể nạp chồng"
    Phép toán một ngôi: `+` (dấu cộng); `-` (dấu trừ); `~` (phủ định bit); `++`; `--`; `!` (phủ định logic); `*` (lấy giá trị tại con trỏ); `&` (lấy địa chỉ); `->` (toán tử truy cập thành viên lớp), v.v.
    
    Phép toán hai ngôi: `+`; `-`; `&` (AND bit); `[]` (truy cập chỉ số); `==`; `=` (gán), v.v.
    
    Khác: `()` (gọi hàm); `""` (hậu tố định danh[^ref2], từ C++11); `new` (cấp phát bộ nhớ); `,` (toán tử dấu phẩy); `<=>` (so sánh ba chiều[^ref3], từ C++20), v.v.

## Giới hạn

Việc nạp chồng toán tử tồn tại các giới hạn sau:

-   Chỉ có thể nạp chồng các toán tử hiện có, không thể tự định nghĩa toán tử mới.
-   Các toán tử sau không thể nạp chồng: `::` (phân giải phạm vi), `.` (truy cập thành viên), `.*` (truy cập thành viên qua con trỏ thành viên), `?:` (toán tử ba ngôi).
-   Sau khi nạp chồng, độ ưu tiên, số lượng toán hạng và tính kết hợp của toán tử không được phép thay đổi.
-   Việc nạp chồng `&&` (AND logic) và `||` (OR logic) sẽ làm mất tính chất đánh giá ngắn mạch (short-circuit evaluation).

## Cài đặt

Nạp chồng toán tử được chia thành hai trường hợp: nạp chồng dưới dạng hàm thành viên hoặc hàm không phải thành viên.

Khi nạp chồng dưới dạng hàm thành viên, vì có ẩn một con trỏ `this` trỏ đến thành viên hiện tại làm tham số, nên số lượng tham số của hàm lúc này ít hơn một so với số lượng toán hạng.

Còn khi nạp chồng dưới dạng hàm không phải thành viên, số lượng tham số của hàm bằng với số lượng toán hạng.

Cú pháp cơ bản như sau (giả sử toán tử cần nạp chồng là `@`):

```cpp
class Example {
  // Ví dụ về hàm thành viên
  Kieu_tra_ve operator@(Cac_tham_so_ngoai_ban_than) { /* ... */ }
};

// Ví dụ về hàm không phải thành viên
Kieu_tra_ve operator@(Tat_ca_tham_so_tham_gia_phep_toan) { /* ... */ }
```

Dưới đây là một số ví dụ về nạp chồng toán tử.

### Toán tử số học cơ bản

Dưới đây định nghĩa một struct vectơ hai chiều `Vector2D` và cài đặt nạp chồng phép cộng cùng tích vô hướng tương ứng.

??? note "Ví dụ nạp chồng toán tử số học"
    ```cpp
    struct Vector2D {
      double x, y;
    
      Vector2D(double a = 0, double b = 0) : x(a), y(b) {}
    
      Vector2D operator+(Vector2D v) const { return Vector2D(x + v.x, y + v.y); }
    
      // Lưu ý kiểu giá trị trả về có thể không phải là lớp này
      double operator*(Vector2D v) const { return x * v.x + y * v.y; }
    };
    ```

### Toán tử tăng và giảm

Toán tử tăng và giảm được chia thành hai loại: tiền tố (`++a`) và hậu tố (`a++`). Để phân biệt toán tử tiền tố và hậu tố, khi nạp chồng phép toán hậu tố cần thêm một tham số hình thức trống có kiểu `int`.

Có thể hiểu tăng tiền tố là gọi `operator++(a)` hoặc `a.operator++()`, còn tăng hậu tố là gọi `operator++(a, 0)` hoặc `a.operator++(0)`.

??? note "Ví dụ nạp chồng riêng biệt toán tử tăng tiền tố và hậu tố"
    ```cpp
    struct MyInt {
      int x;
    
      // Tiền tố, tương ứng với ++a
      MyInt &operator++() {
        x++;
        return *this;
      }
    
      // Hậu tố, tương ứng với a++
      MyInt operator++(int) {
        MyInt tmp;
        tmp.x = x;
        x++;
        return tmp;
      }
    };
    ```

Ngoài ra, trong các toán tử tăng giảm dựng sẵn, toán tử tiền tố trả về tham chiếu, còn toán tử hậu tố trả về giá trị. Mặc dù toán tử sau khi nạp chồng không bắt buộc phải tuân theo quy tắc này, nhưng về mặt ngữ nghĩa, vẫn nên giữ kiểu giá trị trả về của chúng nhất quán với toán tử dựng sẵn.

Đối với kiểu T, định nghĩa nạp chồng toán tử tăng điển hình như sau:

| Định nghĩa nạp chồng (lấy `++` làm ví dụ) | Hàm thành viên          | Hàm không phải thành viên  |
| ----------------------------------------- | ----------------------- | -------------------------- |
| Tiền tố                                   | `T& T::operator++();`   | `T& operator++(T& a);`     |
| Hậu tố                                    | `T T::operator++(int);` | `T operator++(T& a, int);` |

### Toán tử gọi hàm

Toán tử gọi hàm `()` chỉ có thể nạp chồng dưới dạng hàm thành viên. Sau khi nạp chồng toán tử `()` cho một lớp, đối tượng của lớp đó có thể được gọi giống như một hàm.

Một ứng dụng phổ biến của việc nạp chồng toán tử `()` là truyền một struct đã nạp chồng toán tử `()` làm hàm so sánh tùy chỉnh vào các container STL như hàng đợi ưu tiên (`priority_queue`).

Dưới đây là một ví dụ: Cho tên và điểm số của $n$ học sinh, sắp xếp theo điểm số giảm dần, nếu điểm bằng nhau thì sắp xếp theo thứ tự từ điển của tên tăng dần, in ra tên và điểm số của người đứng đầu.

Dưới đây định nghĩa một struct so sánh để cài đặt cách sắp xếp tùy chỉnh cho hàng đợi ưu tiên.

??? note "Ví dụ nạp chồng toán tử gọi hàm"
    ```cpp
    struct student {
      string name;
      int score;
    };
    
    struct cmp {
      bool operator()(const student& a, const student& b) const {
        return a.score < b.score || (a.score == b.score && a.name > b.name);
      }
    };
    
    // Lưu ý tham số template truyền vào là tên struct chứ không phải thực thể
    priority_queue<student, vector<student>, cmp> pq;
    ```

### Toán tử so sánh

Trong `std::sort` và một số container STL, cần sử dụng đến toán tử `<`. Khi dùng kiểu dữ liệu tự định nghĩa, cần phải nạp chồng thủ công.

Dưới đây là một ví dụ thực hiện chức năng giống như phần trước:

??? note "Ví dụ nạp chồng toán tử so sánh"
    ```cpp
    struct student {
      string name;
      int score;
    
      // Nạp chồng toán tử <
      bool operator<(const student& a) const {
        return score < a.score || (score == a.score && name > a.name);
        // Phía trên đã lược bỏ con trỏ this, biểu thức đầy đủ như sau:
        // this->score<a.score||(this->score==a.score&&this->name>a.name);
      }
    };
    
    priority_queue<student> pq;
    ```

Đoạn mã trên nạp chồng dấu nhỏ hơn dưới dạng hàm thành viên, cũng có thể nạp chồng dưới dạng hàm không phải thành viên.

??? note "Nạp chồng dưới dạng hàm không phải thành viên"
    ```cpp
    struct student {
      string name;
      int score;
    };
    
    bool operator<(const student& a, const student& b) {
      return a.score < b.score || (a.score == b.score && a.name > b.name);
    }
    
    priority_queue<student> pq;
    ```

Trên thực tế, chỉ cần có toán tử `<`, việc nạp chồng năm toán tử so sánh còn lại cũng có thể thực hiện rất dễ dàng.

```cpp
/* clang-format off */

// Các cách cài đặt dưới đây đều nạp chồng dấu nhỏ hơn dưới dạng hàm không phải thành viên

bool operator<(const T& lhs, const T& rhs) { /* Nạp chồng toán tử nhỏ hơn tại đây */ }
bool operator>(const T& lhs, const T& rhs) { return rhs < lhs; }
bool operator<=(const T& lhs, const T& rhs) { return !(lhs > rhs); }
bool operator>=(const T& lhs, const T& rhs) { return !(lhs < rhs); }
bool operator==(const T& lhs, const T& rhs) { return !(lhs < rhs) && !(lhs > rhs); }
bool operator!=(const T& lhs, const T& rhs) { return !(lhs == rhs); }
```

??? note "Về toán tử so sánh ba chiều trong C++20"
    Nếu sử dụng C++20 trở lên, chúng ta có thể dùng trực tiếp toán tử so sánh ba chiều mặc định để đơn giản hóa mã nguồn.[^ref3]
    
    ```cpp
    auto operator<=>(const T &lhs, const T &rhs) = default;
    ```
    
    Phép so sánh mặc định sẽ so sánh lần lượt theo thứ tự khai báo của các biến thành viên.[^ref4]
    
    Cũng có thể sử dụng phép so sánh ba chiều tùy chỉnh. Lúc này cần chọn quan hệ thứ tự hàm chứa trong phép so sánh (`std::strong_ordering`, `std::weak_ordering` hoặc `std::partial_ordering`), hoặc trả về một đối tượng sao cho:
    
    -   Nếu `a < b`, thì `(a <=> b) < 0`;
    -   Nếu `a > b`, thì `(a <=> b) > 0`;
    -   Nếu `a` và `b` bằng nhau hoặc tương đương, thì `(a <=> b) == 0`.
    
    Để biết chi tiết cài đặt cụ thể, vui lòng tham khảo [Toán tử so sánh #So sánh ba chiều - cppreference](https://zh.cppreference.com/w/cpp/language/operator_comparison#Three-way_comparison).

Tài liệu tham khảo và chú thích:

[^ref1]: [Nạp chồng toán tử - cppreference](https://zh.cppreference.com/w/cpp/language/operators)

[^ref2]: [Hậu tố do người dùng định nghĩa - cppreference](https://zh.cppreference.com/w/cpp/language/user_literal)

[^ref3]: [Toán tử so sánh #So sánh ba chiều - cppreference](https://zh.cppreference.com/w/cpp/language/operator_comparison#.E4.B8.89.E8.B7.AF.E6.AF.94.E8.BE.83)

[^ref4]: [So sánh mặc định - cppreference](https://zh.cppreference.com/w/cpp/language/default_comparisons)
