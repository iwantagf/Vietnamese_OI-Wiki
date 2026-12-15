Loại giá trị (value category) là một khái niệm rất quan trọng trong C++. Mặc dù trong lập trình thi đấu có thể ít khi dùng đến, nhưng hiểu rõ nó có thể giúp chúng ta phát hiện và tránh những lần sao chép không cần thiết, từ đó nâng cao hiệu quả và hiệu năng của mã nguồn.

Khái niệm loại giá trị đã trải qua nhiều lần phát triển qua các chuẩn C, C++98, C++11 và C++17, dần trở thành một khái niệm tương đối phức tạp.

## Sao chép không cần thiết

Hãy xét quá trình đưa một string vào trong `vector`:

```cpp
int main() {
  std::vector<std::string> vec;
  vec.reserve(3);
  for (int i = 0; i < 3; ++i) {
    std::string str;
    std::cin >> str;
    vec.push_back(str);
  }
  return 0;
}
```

Có thể thấy, khi chuyển string vào `vec`, một bản sao được lưu ở cả `str` và `vec`, khiến lượng bộ nhớ sử dụng tăng gấp đôi.

Nếu nhất định muốn tiết kiệm phần bộ nhớ này, chúng ta có thể tự cài đặt một thao tác di chuyển đơn giản: định nghĩa cấu trúc `MyString` có một con trỏ trỏ tới string của chúng ta, tức là ta chỉ cần sao chép con trỏ sang, đồng thời cẩn thận xóa con trỏ ở đối tượng gốc để tránh bị hủy nhầm.

```cpp
struct MyString {
  char *beg, *end;
  // ...
};

void move_to(MyString &src, MyString &dst) {
  dst.beg = src.beg;
  dst.end = src.end;
  src.beg = src.end = nullptr;
}
```

Do nhu cầu chuyển giao đối tượng hiệu quả như vậy khá phổ biến, và việc tương tác với các thao tác khởi tạo, hủy đối tượng trong C++ khá phức tạp, nên C++11 đã đưa ngữ nghĩa di chuyển (move semantics) vào cốt lõi của ngôn ngữ.

## Loại giá trị trong ngôn ngữ C

Trong chuẩn ngôn ngữ C, đối tượng (object) là một khái niệm tổng quát hơn biến, dùng để chỉ một vùng nhớ có địa chỉ bộ nhớ. Các thuộc tính chính của đối tượng bao gồm: kích thước, kiểu hiệu lực (effective type), giá trị và định danh (identifier). Định danh chính là tên biến, còn giá trị là ý nghĩa của vùng nhớ đó khi được diễn giải theo kiểu của nó. Ví dụ, mặc dù hai kiểu `int` và `float` đều chiếm 4 byte, nhưng đối với cùng một vùng nhớ, chúng ta sẽ diễn giải ra những ý nghĩa khác nhau.

Mỗi biểu thức trong ngôn ngữ C đều có kiểu dữ liệu và loại giá trị. Loại giá trị chủ yếu được chia thành ba loại:

-   Giá trị trái (lvalue): biểu thức ngầm định chỉ đến một đối tượng. Tức là ta có thể lấy địa chỉ của biểu thức đó.
-   Giá trị phải (rvalue): biểu thức không chỉ đến đối tượng nào, tức là chỉ giá trị không có vị trí lưu trữ, ta không thể lấy địa chỉ của giá trị đó.
-   Định danh hàm (function designator): biểu thức có kiểu hàm.

Do đó, chỉ những giá trị trái có thể sửa đổi (giá trị trái không có từ khóa `const` và không phải là mảng) mới có thể nằm ở vế trái của phép gán.

Đối với một toán tử yêu cầu toán hạng của nó là giá trị phải, mỗi khi một giá trị trái được dùng làm toán hạng, biểu thức đó sẽ được áp dụng chuyển đổi chuẩn từ giá trị trái sang giá trị phải, từ mảng sang con trỏ, hoặc từ hàm sang con trỏ để chuyển nó thành giá trị phải.

Những nhầm lẫn thường gặp:

-   Biểu thức giá trị phải sau khi tiếp tục thực hiện phép toán có thể trở thành giá trị trái. Ví dụ với `int *a`, biểu thức `a + 1` là giá trị phải, nhưng `*(a + 1)` lại là giá trị trái.
-   Chỉ biểu thức mới có loại giá trị, biến thì không. Ví dụ với `int *a`, không thể nói biến `a` là giá trị trái, mà chỉ có thể nói nó đóng vai trò là giá trị trái trong biểu thức `a`.

## Loại giá trị trong C++98

C++98 gần như giống hệt ngôn ngữ C về mặt loại giá trị, nhưng bổ sung thêm một số quy tắc mới:

-   Hàm là giá trị trái, vì có thể lấy địa chỉ.
-   Tham chiếu giá trị trái (`T&`) là giá trị trái, vì có thể lấy địa chỉ.
-   Chỉ có `const T&` mới có thể gắn kết (bind) với giá trị phải.

### Lược bỏ sao chép

C++ cho phép trình biên dịch thực hiện lược bỏ sao chép (Copy Elision), giúp giảm bớt việc tạo và hủy các đối tượng tạm thời.

Ví dụ đoạn mã dưới đây đã kích hoạt tối ưu hóa giá trị trả về (Return Value Optimization, RVO) trong lược bỏ sao chép; bạn sẽ chỉ thấy một lần khởi tạo và một lần khởi tạo sao chép, ngay cả khi hàm khởi tạo và hàm hủy có tác dụng phụ.

```cpp
struct X {
  X() { std::puts("X::X()"); }

  X(const X &) { std::puts("X::X(const X &)"); }

  ~X() { std::puts("X::~X()"); }
};

X get() {
  X x;
  return x;
}

int main() {
  X x = get();
  X y = X(X(X(X(x))));
  return 0;
}
```

## Loại giá trị trong C++11

C++11 giới thiệu ngữ nghĩa di chuyển và tham chiếu giá trị phải (`T&&`), bao gồm hàm khởi tạo di chuyển và hàm gán di chuyển. Điều này mang lại cho chúng ta cách tận dụng các đối tượng tạm thời.

Hàm `move_to` ở trên của chúng ta có thể viết lại như sau:

```cpp
struct MyString {
  // ...
  MyString(MyString&& other) {
    beg = other.beg;
    end = other.end;
    other.beg = other.end = nullptr;
  }
};
```

Các đặc tính của biểu thức mà chúng ta quan tâm lúc này được bổ sung thêm:

-   Có danh tính hay không: có chỉ đến một đối tượng hay không, tức là có địa chỉ hay không.
-   Có thể di chuyển hay không: có các hàm như khởi tạo di chuyển, gán di chuyển hay không, cho phép ta có cách tận dụng những đối tượng tạm thời này.

Vì vậy chúng ta có ba loại giá trị:

-   Có danh tính, không thể di chuyển: giá trị trái (lvalue).
-   Có danh tính, có thể di chuyển: giá trị sắp hết hạn (xvalue).
-   Không có danh tính, có thể di chuyển: giá trị phải thuần (prvalue).
-   Không có danh tính, không thể di chuyển: loại biểu thức này không thể sử dụng được.

Ngoài ra C++11 còn giới thiệu hai loại giá trị ghép:

-   Có danh tính: giá trị trái tổng quát (glvalue), tức là gồm lvalue và xvalue.
-   Có thể di chuyển: giá trị phải (rvalue), tức là gồm prvalue và xvalue.

### std::move

Để phối hợp với ngữ nghĩa di chuyển, C++11 còn giới thiệu một hàm tiện ích là `std::move`, tác dụng của nó là ép kiểu một lvalue thành rvalue nhằm kích hoạt ngữ nghĩa di chuyển.

```cpp
int main() {
  std::vector<int> a = {1, 2, 3};
  std::cout << "a: " << a.data() << std::endl;
  std::vector<int> b = a;
  std::cout << "b: " << b.data() << std::endl;
  std::vector<int> c = std::move(b);
  std::cout << "c: " << c.data() << std::endl;
}
```

Do đó chúng ta chỉ cần đổi `push_back(str)` thành `push_back(std::move(str))` là có thể tránh việc sao chép.

```cpp
int main() {
  std::vector<std::string> vec;
  vec.reserve(3);
  for (int i = 0; i < 3; ++i) {
    std::string str;
    std::cin >> str;
    vec.push_back(std::move(str));
    // Một cách viết khéo léo khác, yêu cầu C++17
    // std::cin >> vec.emplace_back();
  }
  return 0;
}
```

> Do `std::string` có tối ưu hóa đối tượng nhỏ (Small String Optimization, SSO), các string ngắn được lưu trực tiếp bên trong cấu trúc, nên có thể bạn phải nhập string đủ dài mới quan sát thấy con trỏ `data` không thay đổi.

## Loại giá trị trong C++17

C++17 tiếp tục đơn giản hóa các loại giá trị:

-   Giá trị trái (lvalue): có danh tính, không thể di chuyển.
-   Giá trị sắp hết hạn (xvalue): có danh tính, có thể di chuyển.
-   Giá trị phải thuần (prvalue): sự khởi tạo của đối tượng.

C++11 đã mở rộng việc lược bỏ sao chép sang cả thao tác di chuyển; hàm `urvo` trong đoạn mã dưới đây sẽ không di chuyển đối tượng khi trình biên dịch bật RVO.

C++17 yêu cầu prvalue không được vật chất hóa nếu không cần thiết, mà khởi tạo trực tiếp vào vùng nhớ đích cuối cùng của nó; trước khi khởi tạo thì đối tượng chưa tồn tại. Do đó trong C++17 chúng ta không còn bước trả về nữa, và cũng không cần phụ thuộc vào RVO. Có thể hiểu là URVO (Unnamed RVO) đã trở thành bắt buộc, nhưng đối với NRVO (Named RVO) thì vẫn không bắt buộc.

```cpp
std::string urvo() { return std::string("123"); }

std::string nrvo() {
  std::string s;
  s = "123";
  std::cout << s;
  return s;
}

int main() {
  std::string str = urvo();  // Khởi tạo trực tiếp
  std::string str2 =
      nrvo();  // Không nhất thiết khởi tạo trực tiếp, phụ thuộc vào tối ưu hóa
}
```

Đồng thời C++17 đưa vào cơ chế vật chất hóa đối tượng tạm thời (temporary materialization): khi cần truy cập biến thành viên, gọi hàm thành viên hoặc các tình huống yêu cầu glvalue khác, prvalue có thể được chuyển đổi ngầm định thành xvalue.

### Những nhầm lẫn thường gặp

Trong ví dụ dưới đây:

-   Trong `f1`, việc trả về `std::move(s)` là dư thừa, không những không cải thiện hiệu năng mà ngược lại còn cản trở tối ưu hóa NRVO của trình biên dịch.
-   Trong `f2`, việc trả về `std::move(s)` là nguy hiểm, vì tham chiếu rvalue mà hàm trả về trỏ tới biến cục bộ `s` đã bị hủy, dẫn đến vấn đề tham chiếu treo (dangling reference).

```cpp
std::string f1() {
  std::string s = "123";
  // Tương đương với return std::string(std::move(s))
  return std::move(s);
}

std::string&& f2() {
  std::string s = "123";
  return std::move(s);
}
```

## Tài liệu tham khảo và đọc thêm

1.  [Value categories](https://en.cppreference.com/w/cpp/language/value_category)
2.  [Wording for guaranteed copy elision through simplified value categories](http://www.open-std.org/jtc1/sc22/wg21/docs/papers/2016/p0135r1.html)
3.  [Loại giá trị trong C++](https://paul.pub/cpp-value-category/)
4.  [Tham chiếu rvalue, di chuyển và hệ thống loại giá trị trong C++, tất cả những gì bạn cần](https://zclll.com/index.php/cpp/value_category.html)
5.  [Copy elision](https://en.cppreference.com/w/cpp/language/copy_elision)
