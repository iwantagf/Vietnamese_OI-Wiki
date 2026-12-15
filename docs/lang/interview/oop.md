Lập trình hướng đối tượng (OOP) trong C++ không chỉ xoay quanh cú pháp `class` và kế thừa (xem cơ bản tại [Lớp](../class.md)), mà trong phỏng vấn Software Engineer thường đi sâu vào cơ chế thực thi bên dưới (`vtable`/`vptr`), vòng đời hủy đối tượng đa hình, các cạm bẫy như object slicing, vấn đề hình thoi (diamond problem), hệ thống ép kiểu và RTTI.

## Kế thừa và Đa hình động (`virtual`) { #virtual-polymorphism }

C++ hỗ trợ hai dạng đa hình chính:

-   **Đa hình tĩnh (Static / Compile-time polymorphism)**: phân giải ngay lúc biên dịch thông qua nạp chồng hàm (function overloading), nạp chồng toán tử, và [template / CRTP](./templates.md). Không tốn chi phí điều phối lúc chạy.
-   **Đa hình động (Dynamic / Runtime polymorphism)**: phân giải lúc chạy thông qua hàm ảo (`virtual`) được gọi qua **con trỏ hoặc tham chiếu tới lớp cơ sở** (`Base*` hoặc `Base&`).

**Hàm thuần ảo (Pure Virtual Function) và Lớp trừu tượng (Abstract Class)**

Một hàm khai báo với `= 0` gọi là **hàm thuần ảo**. Lớp chứa ít nhất một hàm thuần ảo là **lớp trừu tượng** và không thể khởi tạo trực tiếp (chỉ dùng làm interface/base class). Lưu ý: C++ vẫn cho phép viết phần định nghĩa (body) cho hàm thuần ảo ở ngoài lớp — đặc biệt hữu ích cho **pure virtual destructor** (`virtual ~Base() = 0;` kèm `Base::~Base() = default;`).

**`override` và `final` (C++11)**

-   `override`: khai báo tường minh hàm thành viên này ghi đè một hàm `virtual` của lớp cơ sở. Nếu gõ sai tên, sai kiểu tham số, thiếu `const`, hoặc hàm cơ sở không `virtual`, trình biên dịch sẽ **báo lỗi ngay lập tức** thay vì âm thầm tạo ra hàm mới (name hiding).
-   `final`: đặt sau hàm `virtual` để cấm các lớp con ghi đè tiếp, hoặc đặt sau tên lớp (`class Foo final`) để cấm kế thừa lớp đó. Ngoài ý nghĩa thiết kế, `final` giúp trình biên dịch thực hiện tối ưu **devirtualization** (chuyển lời gọi gián tiếp thành lời gọi trực tiếp/inline).

**Ví dụ**

```cpp
#include <iostream>
#include <memory>
#include <vector>

class Shape {
 public:
  virtual ~Shape() = default;
  virtual double area() const = 0;  // Pure virtual -> abstract class
  virtual const char* name() const { return "Shape"; }
};

class Circle final : public Shape {
 public:
  explicit Circle(double r) : r_(r) {}
  double area() const override { return 3.14159 * r_ * r_; }
  const char* name() const override { return "Circle"; }

 private:
  double r_;
};

class Rect : public Shape {
 public:
  Rect(double w, double h) : w_(w), h_(h) {}
  double area() const override { return w_ * h_; }
  const char* name() const override final { return "Rect"; }

 private:
  double w_, h_;
};

int main() {
  std::vector<std::unique_ptr<Shape>> shapes;
  shapes.push_back(std::make_unique<Circle>(2.0));
  shapes.push_back(std::make_unique<Rect>(3.0, 4.0));

  for (const auto& s : shapes) {
    std::cout << s->name() << ": area = " << s->area() << '\n';
  }
}
```

**Output**

```text
Circle: area = 12.5664
Rect: area = 12
```

## Cơ chế `vtable` và `vptr` { #vtable-vptr }

Chuẩn C++ không bắt buộc cách cài đặt đa hình động, nhưng hầu hết trình biên dịch phổ biến (GCC/Clang theo Itanium C++ ABI, MSVC) đều dùng cơ chế **virtual table (`vtable`)** và **virtual pointer (`vptr`)**:

-   **`vtable`**: mỗi **lớp** có ít nhất một hàm `virtual` sẽ có một bảng tĩnh (tạo lúc biên dịch, lưu trong vùng nhớ chỉ đọc) chứa danh sách con trỏ hàm trỏ tới bản cài đặt `virtual` tương ứng của lớp đó, kèm metadata cho RTTI và offset phục vụ đa kế thừa.
-   **`vptr`**: mỗi **đối tượng** của lớp đa hình chứa thêm một con trỏ ẩn (thường nằm ở offset 0 của đối tượng) trỏ tới `vtable` của lớp thực sự tạo ra đối tượng đó. `vptr` được trình biên dịch tự động gán trong constructor.
-   **Chi phí runtime**: mỗi lời gọi hàm `virtual` qua `Base*`/`Base&` tương đương hai bước gián tiếp: đọc `vptr` từ đối tượng, tra chỉ số hàm trong `vtable`, rồi gọi con trỏ hàm (`obj->vptr[idx](obj, ...)`). Điều này có thể gây cache miss và cản trở inlining (trừ khi compiler devirtualize được).

**Ví dụ: Tác động của `vptr` lên `sizeof`**

```cpp
#include <iostream>

struct Plain {
  int x;
};

struct Poly {
  int x;
  virtual ~Poly() = default;
  virtual void f() {}
};

int main() {
  std::cout << "sizeof(Plain) = " << sizeof(Plain) << '\n';
  std::cout << "sizeof(Poly)  = " << sizeof(Poly) << '\n';
}
```

**Output** (trên hệ thống 64-bit, alignment 8 byte)

```text
sizeof(Plain) = 4
sizeof(Poly)  = 16
```

*(Với `Poly`: `vptr` chiếm 8 byte + `int x` chiếm 4 byte + 4 byte padding = 16 byte.)*

???+ question "Câu hỏi phỏng vấn: Những hàm nào KHÔNG thể là `virtual`? Chuyện gì xảy ra khi gọi hàm `virtual` trong constructor/destructor?"
    **Các hàm không thể là `virtual`:**

    -   **Constructor**: để điều phối qua `vtable`, đối tượng phải có `vptr` hợp lệ trước — nhưng chính constructor mới là nơi khởi tạo `vptr`. (Khi cần tạo đối tượng đa hình, dùng mẫu **Factory Method** hoặc hàm ảo `virtual std::unique_ptr<Base> clone() const;`.)
    -   **Hàm `static`**: không gắn với thực thể đối tượng nào (không có con trỏ `this` nên không có `vptr`).
    -   **Hàm thành viên `template`**: số lượng thực thể hóa template không cố định khi biên dịch một translation unit nên trình biên dịch không thể dựng `vtable` kích thước cố định.

    **Gọi hàm `virtual` bên trong constructor hoặc destructor:**

    Khi dựng `Derived`, constructor của `Base` chạy trước — lúc này phần của `Derived` **chưa được khởi tạo**, và `vptr` đang trỏ tới `vtable` của `Base`. Do đó lời gọi hàm `virtual` trong `Base::Base()` sẽ gọi phiên bản của `Base`, **không** dispatch xuống `Derived`. Tương tự trong `Base::~Base()`, phần `Derived` đã bị hủy nên `vptr` đã quay về `vtable` của `Base`. (Gọi hàm thuần ảo không có định nghĩa trong constructor/destructor là UB, thường crash với lỗi `pure virtual method called`.)

## Virtual Destructor { #virtual-destructor }

**Quy tắc cốt lõi**: Nếu một lớp được thiết kế để kế thừa đa hình và xóa đối tượng thông qua con trỏ lớp cơ sở (`delete base_ptr`), destructor của lớp cơ sở **bắt buộc phải là `virtual`**.

Theo chuẩn C++, nếu xóa một đối tượng dẫn xuất qua con trỏ `Base*` mà `~Base()` không phải `virtual`, hành vi là **Undefined Behavior (UB)** (thực tế thường chỉ chạy `~Base()`, bỏ qua `~Derived()`, gây rò rỉ bộ nhớ và tài nguyên).

Theo C++ Core Guidelines (`C.35`), destructor của lớp cơ sở nên là một trong hai dạng:

1.  **`public` và `virtual`**: cho phép xóa đa hình qua `Base*`.
2.  **`protected` và non-virtual**: cấm gọi `delete base_ptr` từ bên ngoài ngay lúc biên dịch (hữu ích khi lớp cơ sở không cần `vtable`).

**Ví dụ**

```cpp
#include <iostream>
#include <memory>

class Base {
 public:
  Base() { std::cout << "Base()\n"; }
  virtual ~Base() { std::cout << "~Base()\n"; }
};

class Derived : public Base {
 public:
  Derived() { std::cout << "Derived()\n"; }
  ~Derived() override { std::cout << "~Derived()\n"; }
};

int main() {
  std::unique_ptr<Base> p = std::make_unique<Derived>();
  // Khi p ra khỏi scope: gọi ~Derived() trước, rồi mới gọi ~Base()
}
```

**Output**

```text
Base()
Derived()
~Derived()
~Base()
```

!!! note "Lưu ý về `std::shared_ptr` và non-virtual destructor"
    Khác với `std::unique_ptr<Base>` (gọi `delete Base*`), nếu bạn tạo `std::shared_ptr<Base> p = std::make_shared<Derived>();`, `shared_ptr` lưu deleter gắn với kiểu `Derived` thực sự trong control block nên `~Derived()` **vẫn được gọi** kể cả khi `~Base()` không `virtual`. Tuy nhiên, đừng dựa vào ngoại lệ này khi thiết kế lớp đa hình — luôn khai báo `virtual ~Base() = default;`.

## Object Slicing { #object-slicing }

**Object slicing** xảy ra khi bạn sao chép hoặc truyền **theo giá trị (pass-by-value)** một đối tượng lớp dẫn xuất `Derived` vào một biến hoặc tham số kiểu `Base`. Lúc này chỉ có copy constructor của `Base` được gọi: mọi thành viên riêng của `Derived` bị **cắt bỏ**, và `vptr` của đối tượng mới trỏ tới `vtable` của `Base`, làm mất hoàn toàn tính đa hình.

**Ví dụ**

```cpp
#include <iostream>

struct Base {
  int a = 1;
  virtual ~Base() = default;
  virtual void show() const { std::cout << "Base: a=" << a << '\n'; }
};

struct Derived : Base {
  int b = 2;
  void show() const override {
    std::cout << "Derived: a=" << a << ", b=" << b << '\n';
  }
};

void print_by_value(Base obj) { obj.show(); }       // Bị object slicing!
void print_by_ref(const Base& obj) { obj.show(); }  // Giữ nguyên đa hình

int main() {
  Derived d;
  print_by_value(d);
  print_by_ref(d);
}
```

**Output**

```text
Base: a=1
Derived: a=1, b=2
```

**Cách phòng tránh**:

-   Luôn truyền đối tượng đa hình qua tham chiếu (`const Base&`) hoặc con trỏ thông minh (`std::unique_ptr<Base>`).
-   Theo C++ Core Guidelines (`C.67`), lớp cơ sở đa hình nên `= delete` copy constructor và copy assignment (hoặc đặt `protected`) để ngăn hoàn toàn việc copy gây slicing.

## Đa kế thừa và Vấn đề Hình thoi (Diamond Problem) { #diamond-problem }

C++ cho phép một lớp kế thừa đồng thời từ nhiều lớp cơ sở (multiple inheritance). Thứ tự gọi constructor tuân theo **thứ tự khai báo các lớp cơ sở** trong định nghĩa lớp (không phụ thuộc thứ tự trong member initializer list).

**Vấn đề Hình thoi (Diamond Problem)**

Khi `B` và `C` cùng kế thừa từ `A`, rồi `D` kế thừa từ cả `B` và `C`:

-   Với kế thừa thường, `D` chứa **hai bản sao độc lập của `A`** (một qua `B`, một qua `C`). Truy cập `d.id` gây lỗi biên dịch vì mơ hồ (ambiguous).
-   **Giải pháp**: dùng **kế thừa ảo (`virtual` inheritance)**: `class B : virtual public A` và `class C : virtual public A`. Khi đó `D` chỉ chứa **duy nhất một bản sao dùng chung của `A`**.

!!! warning "Quy tắc khởi tạo với Virtual Inheritance"
    Trong kế thừa ảo, **lớp dẫn xuất cuối cùng (most-derived class, ở đây là `D`) chịu trách nhiệm trực tiếp gọi constructor của lớp cơ sở ảo `A`**. Các lời gọi khởi tạo `A(...)` nằm trong constructor của `B` và `C` sẽ bị **bỏ qua** khi dựng `D`! Nếu `D` không gọi tường minh `A(...)`, trình biên dịch sẽ gọi default constructor của `A`.

**Ví dụ**

```cpp
#include <iostream>

struct Device {
  int id;
  explicit Device(int i = 0) : id(i) {
    std::cout << "Device(" << id << ")\n";
  }
};

struct Scanner : virtual public Device {
  explicit Scanner(int i) : Device(i) { std::cout << "Scanner\n"; }
};

struct Printer : virtual public Device {
  explicit Printer(int i) : Device(i) { std::cout << "Printer\n"; }
};

struct Copier : public Scanner, public Printer {
  // Copier (most-derived) trực tiếp khởi tạo virtual base Device(42).
  // Device(1) trong Scanner và Device(2) trong Printer bị bỏ qua!
  Copier() : Device(42), Scanner(1), Printer(2) { std::cout << "Copier\n"; }
};

int main() {
  Copier c;
  std::cout << "c.id = " << c.id << '\n';  // Không mơ hồ, chỉ có 1 Device
}
```

**Output**

```text
Device(42)
Scanner
Printer
Copier
c.id = 42
```

**Đánh đổi của virtual inheritance**: trình biên dịch phải thêm con trỏ/offset gián tiếp (`vbase` offset trong `vtable`) để `B` và `C` tìm ra vị trí của `A` lúc runtime, làm tăng kích thước đối tượng và chi phí truy cập thành viên của `A`. Trong thiết kế thực tế, chỉ nên dùng đa kế thừa cho các **pure interface** (lớp thuần ảo không có biến thành viên), và ưu tiên composition (chứa đối tượng) hơn kế thừa cài đặt.

## 4 toán tử ép kiểu trong C++ (C++ Casts) { #cpp-casts }

Trong C++, không nên dùng C-style cast `(T)expr` vì nó thử lần lượt các tổ hợp `const_cast`, `static_cast`, `reinterpret_cast` mà không biểu đạt rõ ý định và rất khó tìm kiếm khi review code. Hãy dùng đúng một trong 4 toán tử ép kiểu tường minh sau:

| Toán tử | Thời điểm kiểm tra | Công dụng chính | Rủi ro / Lưu ý |
| --- | --- | --- | --- |
| `static_cast<T>(x)` | Compile-time | Ép kiểu số học (`double` → `int`), upcast (`Derived*` → `Base*`), downcast không kiểm tra, chuyển `void*` → `T*`, gọi conversion constructor | Downcast sai kiểu thực tế là **UB** (không kiểm tra runtime) |
| `dynamic_cast<T>(x)` | Runtime (cần RTTI) | Downcast / crosscast an toàn trên **lớp đa hình** (có ít nhất 1 hàm `virtual`) | Thất bại trả về `nullptr` (với con trỏ) hoặc ném `std::bad_cast` (với tham chiếu); có chi phí runtime |
| `const_cast<T>(x)` | Compile-time | Thêm hoặc bỏ thuộc tính `const` / `volatile` (thường dùng khi giao tiếp với API C cũ nhận `char*` không sửa dữ liệu) | Ghi vào đối tượng vốn được khai báo `const` ban đầu là **UB** |
| `reinterpret_cast<T>(x)` | Compile-time | Diễn giải lại mẫu bit ở mức thấp: con trỏ ↔ `std::uintptr_t`, ép giữa các kiểu con trỏ không liên quan | Phụ thuộc nền tảng, dễ vi phạm quy tắc [strict aliasing](./pitfalls.md) (UB) |

**Ví dụ**

```cpp
#include <iostream>
#include <typeinfo>

struct Base {
  virtual ~Base() = default;
};

struct Cat : Base {
  void meow() const { std::cout << "Meow\n"; }
};

struct Dog : Base {
  void bark() const { std::cout << "Woof\n"; }
};

void legacy_api(int* p) { std::cout << "legacy read: " << *p << '\n'; }

int main() {
  // 1. static_cast
  double pi = 3.14;
  int n = static_cast<int>(pi);
  std::cout << "static_cast: " << n << '\n';

  // 2. dynamic_cast với con trỏ và tham chiếu
  Cat c;
  Base* bp = &c;
  if (auto* cat = dynamic_cast<Cat*>(bp)) {
    cat->meow();
  }
  if (auto* dog = dynamic_cast<Dog*>(bp); dog == nullptr) {
    std::cout << "dynamic_cast<Dog*> failed -> nullptr\n";
  }
  try {
    [[maybe_unused]] Dog& dref = dynamic_cast<Dog&>(*bp);
  } catch (const std::bad_cast&) {
    std::cout << "dynamic_cast<Dog&> threw std::bad_cast\n";
  }

  // 3. const_cast hợp lệ: đối tượng gốc `val` không phải const
  int val = 10;
  const int* cp = &val;
  legacy_api(const_cast<int*>(cp));
}
```

**Output**

```text
static_cast: 3
Meow
dynamic_cast<Dog*> failed -> nullptr
dynamic_cast<Dog&> threw std::bad_cast
legacy read: 10
```

!!! warning "Lỗi thường gặp: Sửa đối tượng thực sự là `const` qua `const_cast`"
    ```cpp
    const int x = 10;
    int* p = const_cast<int*>(&x);
    *p = 20;  // Undefined Behavior! Compiler có thể thay mọi chỗ đọc `x` bằng hằng 10.
    ```
    `const_cast` chỉ hợp lệ để ghi khi bản thân đối tượng gốc ban đầu **không** được khai báo là `const` (chỉ có con trỏ/tham chiếu trỏ tới nó là `const`).

## RTTI (`typeid` và `dynamic_cast`) { #rtti }

**RTTI (Run-Time Type Information)** (header `<typeinfo>`) cho phép xác định kiểu động của đối tượng lúc thực thi thông qua `dynamic_cast` và toán tử `typeid`.

-   `typeid(expr)` trả về `const std::type_info&` (không thể copy, so sánh bằng `==` / `!=`).
-   Nếu `expr` là glvalue thuộc **lớp đa hình** (có ít nhất một hàm `virtual`), `typeid` đánh giá biểu thức lúc **runtime** và trả về kiểu động thực sự của đối tượng; nếu giải tham chiếu con trỏ null (`typeid(*null_ptr)`), nó ném ngoại lệ `std::bad_typeid`.
-   Nếu `expr` **không** thuộc lớp đa hình, `typeid` xác định kiểu tĩnh ngay lúc **compile-time** và **không đánh giá biểu thức bên trong** (ví dụ `typeid(side_effect())` không gọi hàm `side_effect()`).
-   Chuỗi trả về từ `std::type_info::name()` là **implementation-defined** (GCC/Clang trả về tên đã mangle như `3Cat`, MSVC trả về `struct Cat`).

**Ví dụ**

```cpp
#include <iostream>
#include <typeinfo>

struct Base {
  virtual ~Base() = default;
};
struct Derived : Base {};

int main() {
  Derived d;
  Base& ref = d;
  std::cout << "same as Derived: " << (typeid(ref) == typeid(Derived)) << '\n';
  std::cout << "same as Base:    " << (typeid(ref) == typeid(Base)) << '\n';
}
```

**Output**

```text
same as Derived: 1
same as Base:    0
```

???+ question "Câu hỏi phỏng vấn: Vì sao nhiều dự án C++ lớn (game engine, embedded, LLVM) tắt RTTI bằng `-fno-rtti`?"
    Bật RTTI làm trình biên dịch phải sinh bảng metadata `type_info` cho mọi lớp đa hình (tăng kích thước binary và tiêu thụ bộ nhớ chỉ đọc), đồng thời khuyến khích lạm dụng `dynamic_cast` thay vì thiết kế hàm ảo sạch sẽ. Khi tắt RTTI (`-fno-rtti`), `dynamic_cast` xuống lớp con và `typeid` không dùng được; các hệ thống như LLVM tự cài cơ chế nhẹ hơn (ví dụ enum tag + `static_cast` trong `llvm::isa`/`llvm::dyn_cast`).

## Tài liệu tham khảo { #references }

-   [cppreference: `virtual` function specifier](https://en.cppreference.com/w/cpp/language/virtual)
-   [cppreference: `override` and `final`](https://en.cppreference.com/w/cpp/language/override)
-   [cppreference: Derived classes & virtual inheritance](https://en.cppreference.com/w/cpp/language/derived_class)
-   [cppreference: Explicit type conversion (`static_cast`, `dynamic_cast`, `const_cast`, `reinterpret_cast`)](https://en.cppreference.com/w/cpp/language/explicit_cast)
-   [cppreference: `typeid` operator](https://en.cppreference.com/w/cpp/language/typeid)
-   [C++ Core Guidelines: Class Hierarchies (C.120–C.153)](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-class)
