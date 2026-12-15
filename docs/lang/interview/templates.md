Template là nền tảng của lập trình tổng quát (generic programming) và metaprogramming trong C++. Trong phỏng vấn Software Engineer, câu hỏi về template thường xoay quanh cách trình biên dịch sinh mã (instantiation), chọn nạp chồng bằng SFINAE hoặc Concepts (C++20), tính toán lúc biên dịch (`constexpr`), và đa hình tĩnh với CRTP.

## Template hàm và template lớp { #template-basics }

```cpp
// Template hàm
template <typename T>
T max_val(const T& a, const T& b);

// Template lớp (tham số có thể là kiểu, giá trị hằng, hoặc template khác)
template <typename T, std::size_t N>
class FixedBuffer;
```

Template là một "bản thiết kế" để trình biên dịch sinh ra mã cụ thể cho từng bộ đối số template tại thời điểm biên dịch (compile-time instantiation). C++ không dùng cơ chế type erasure như Java generics: `std::vector<int>` và `std::vector<double>` là hai kiểu hoàn toàn khác nhau trong bộ nhớ và mã máy.

**Các khái niệm cốt lõi**

-   **Implicit instantiation (khởi tạo ngầm)**: Trình biên dịch chỉ sinh mã cho các hàm thành viên của template lớp khi chúng thực sự được gọi.
-   **CTAD (Class Template Argument Deduction, C++17)**: Cho phép suy luận đối số template của lớp từ constructor, ví dụ `std::pair p(1, 2.5);` thay vì `std::pair<int, double>(1, 2.5)`.
-   **Non-type template parameter (NTTP)**: Tham số template có thể là hằng số nguyên, con trỏ, tham chiếu, và từ C++20 hỗ trợ cả số thực dấu phẩy động và kiểu cấu trúc (literal structural type).
-   **Đặt định nghĩa trong header**: Vì trình biên dịch cần thấy toàn bộ thân hàm template tại điểm gọi để sinh mã, định nghĩa template thường nằm trong file `.h`/`.hpp` (trừ khi dùng **explicit instantiation** như `template class MyVec<int>;` trong file `.cpp`).

**Ví dụ**

```cpp
#include <cstddef>
#include <iostream>
#include <utility>

template <typename T>
T max_val(const T& a, const T& b) {
  return (a < b) ? b : a;
}

template <typename T, std::size_t N>
class FixedBuffer {
 public:
  constexpr std::size_t size() const { return N; }
  T& operator[](std::size_t i) { return data_[i]; }

 private:
  T data_[N]{};
};

int main() {
  std::cout << max_val(3, 7) << '\n';            // T suy luận là int
  std::cout << max_val<double>(3, 4.5) << '\n';  // chỉ định tường minh

  FixedBuffer<int, 4> buf;
  buf[0] = 42;
  std::cout << buf.size() << ' ' << buf[0] << '\n';

  std::pair p(10, "ok");  // CTAD (C++17): std::pair<int, const char*>
  std::cout << p.first << ' ' << p.second << '\n';
}
```

**Output**

```text
7
4.5
4 42
10 ok
```

**Chi phí**: Không tốn chi phí runtime (zero-overhead abstraction), nhưng lạm dụng nhiều tổ hợp kiểu khác nhau có thể gây phình mã máy (**code bloat**) và tăng thời gian biên dịch.

???+ question "Câu hỏi phỏng vấn: Vì sao định nghĩa template thường phải đặt trong file header?"
    Quá trình biên dịch C++ xử lý từng đơn vị biên dịch (translation unit, tức mỗi file `.cpp`) độc lập. Khi `main.cpp` gọi `foo<int>()`, trình biên dịch phải thấy thân hàm `foo` để sinh ra mã máy cho bản `int`. Nếu thân hàm nằm trong `foo.cpp` mà không có explicit instantiation (`template void foo<int>();`), `foo.cpp` sẽ không sinh ký hiệu `foo<int>` và linker sẽ báo lỗi `undefined reference`. Xem thêm quá trình biên dịch tại [Cạm bẫy C++](./pitfalls.md).

## Chuyên biệt hóa template (Specialization) { #specialization }

```cpp
// Primary template
template <typename T, typename U>
struct PairInfo { /* ... */ };

// Partial specialization (chuyên biệt hóa từng phần — chỉ cho class/variable template)
template <typename T>
struct PairInfo<T, T> { /* ... */ };

// Full specialization (chuyên biệt hóa toàn phần)
template <>
struct PairInfo<int, int> { /* ... */ };
```

Chuyên biệt hóa cho phép cung cấp cài đặt riêng cho một kiểu cụ thể hoặc một nhóm kiểu thỏa mẫu nhất định (ví dụ `std::vector<bool>`, hoặc xử lý riêng cho kiểu con trỏ `T*`).

**Quy tắc quan trọng**

-   **Class template** và **variable template (C++14)** hỗ trợ cả **full specialization** lẫn **partial specialization**.
-   **Function template** chỉ hỗ trợ **full specialization**, **không** hỗ trợ partial specialization. Trong thực tế, để tùy biến hành vi theo kiểu cho hàm, người ta dùng **function overloading**, `if constexpr` (C++17), hoặc ủy quyền sang một class template.

**Ví dụ**

```cpp
#include <iostream>

template <typename T>
struct TypeName {
  static const char* get() { return "generic"; }
};

template <typename T>
struct TypeName<T*> {  // Partial specialization cho mọi con trỏ
  static const char* get() { return "pointer"; }
};

template <>
struct TypeName<int> {  // Full specialization cho int
  static const char* get() { return "int"; }
};

int main() {
  std::cout << TypeName<double>::get() << '\n';
  std::cout << TypeName<int*>::get() << '\n';
  std::cout << TypeName<int>::get() << '\n';
}
```

**Output**

```text
generic
pointer
int
```

!!! warning "Cạm bẫy khi chuyên biệt hóa toàn phần function template"
    Full specialization của function template **không tham gia** vào bước overload resolution như một overload độc lập; trình biên dịch chọn base template trước rồi mới tìm specialization của base template đó. Do đó, thứ tự khai báo giữa overload và specialization có thể gây kết quả bất ngờ (bài toán nổi tiếng của Herb Sutter). Quy tắc thực tế: **ưu tiên overload hoặc `if constexpr` thay vì specialize function template**.

## Variadic template và Fold expression { #variadic-templates }

```cpp
// Từ: C++11 (variadic template), C++17 (fold expression)
template <typename... Args>
auto sum(Args... args) {
  return (args + ...);  // Unary right fold (C++17)
}
```

Variadic template cho phép nhận số lượng đối số tùy ý với các kiểu khác nhau thông qua **parameter pack** (`typename... Args` và `Args... args`). Toán tử `sizeof...(Args)` trả về số phần tử trong pack tại compile-time.

Từ C++17, **fold expression** thay thế cách viết đệ quy template dài dòng của C++11 cho các phép toán nhị phân (`+`, `*`, `&&`, `||`, `,`, `<<`, ...).

| Dạng fold expression | Biểu thức | Khai triển |
| --- | --- | --- |
| Unary right fold | `(pack op ...)` | `(e1 op (e2 op ... eN))` |
| Unary left fold | `(... op pack)` | `(((e1 op e2) op ...) op eN)` |
| Binary right fold | `(pack op ... op init)` | `(e1 op (e2 op ... (eN op init)))` |
| Binary left fold | `(init op ... op pack)` | `(((init op e1) op e2) op ... eN)` |

**Ví dụ**

```cpp
#include <iostream>

template <typename... Args>
auto sum_all(Args... args) {
  return (0 + ... + args);  // Binary left fold: an toàn cả khi pack rỗng
}

template <typename... Args>
void print_line(const Args&... args) {
  ((std::cout << args << ' '), ...);  // Fold với toán tử dấu phẩy
  std::cout << "(count=" << sizeof...(Args) << ")\n";
}

int main() {
  std::cout << sum_all(1, 2, 3.5, 4) << '\n';
  std::cout << sum_all() << '\n';
  print_line("C++", 20, true);
}
```

**Output**

```text
10.5
0
C++ 20 1 (count=3)
```

???+ question "Câu hỏi phỏng vấn: `std::make_unique` và `emplace_back` chuyển tiếp tham số như thế nào?"
    Chúng kết hợp variadic template với **perfect forwarding** (`template <typename... Args> void emplace_back(Args&&... args)` rồi gọi `std::forward<Args>(args)...`), giúp giữ nguyên value category (lvalue/rvalue) và `const`-qualification của từng đối số. Xem thêm [Hàm thành viên đặc biệt](./special-members.md).

## SFINAE và `std::enable_if` { #sfinae }

```cpp
// Header: <type_traits>   ·   Từ: C++11 (enable_if), C++17 (void_t)
template <bool B, typename T = void>
struct enable_if {};

template <typename T>
struct enable_if<true, T> {
  using type = T;
};
```

**SFINAE** (*Substitution Failure Is Not An Error* — "thất bại khi thay thế không phải là lỗi") là quy tắc của C++: khi trình biên dịch thay thế đối số template vào **chữ ký hàm** (declaration/signature) mà tạo ra kiểu hoặc biểu thức không hợp lệ, overload đó chỉ bị **loại khỏi tập ứng viên** (overload set) chứ không gây lỗi biên dịch ngay lập tức.

**Lưu ý quan trọng**

-   SFINAE chỉ áp dụng trong **immediate context** của quá trình thay thế chữ ký template (kiểu trả về, danh sách tham số, tham số template mặc định). Lỗi nằm **bên trong thân hàm** là lỗi biên dịch cứng (**hard error**), không kích hoạt SFINAE.
-   Từ C++17 có thêm `std::void_t<...>` giúp viết detection idiom gọn hơn; từ C++20 hầu hết trường hợp dùng SFINAE được thay thế sạch sẽ hơn bằng **Concepts**.

**Ví dụ**

```cpp
#include <iostream>
#include <type_traits>

// Chỉ bật khi T là kiểu số nguyên
template <typename T, std::enable_if_t<std::is_integral_v<T>, int> = 0>
void classify(T x) {
  std::cout << x << " -> integral\n";
}

// Chỉ bật khi T là kiểu dấu phẩy động
template <typename T, std::enable_if_t<std::is_floating_point_v<T>, int> = 0>
void classify(T x) {
  std::cout << x << " -> floating\n";
}

int main() {
  classify(42);
  classify(3.14);
}
```

**Output**

```text
42 -> integral
3.14 -> floating
```

!!! tip "Mẹo viết `enable_if` trong phỏng vấn"
    Nên đặt `std::enable_if_t<Cond, int> = 0` làm **non-type template parameter** thay vì tham số kiểu mặc định (`typename = std::enable_if_t<Cond>`). Nếu dùng tham số kiểu mặc định cho hai overload cùng tên và cùng danh sách tham số hàm, trình biên dịch sẽ báo lỗi **redefinition of template** vì tham số mặc định không thuộc chữ ký phân biệt hai template.

## `constexpr`, `if constexpr` và `consteval` { #constexpr }

```cpp
// Từ: C++11 (constexpr), C++17 (if constexpr), C++20 (consteval, constinit)
constexpr int square(int x) { return x * x; }
consteval int must_compile_time(int x) { return x * x; }
```

Các từ khóa này điều khiển việc đánh giá biểu thức tại **compile-time** thay vì runtime, giúp giảm chi phí thực thi và loại bỏ nhánh code thừa ngay lúc biên dịch.

| Từ khóa | Chuẩn | Ý nghĩa |
| --- | --- | --- |
| `constexpr` (biến) | C++11 | Giá trị phải biết tại compile-time; ngầm định `const` |
| `constexpr` (hàm) | C++11 | **Có thể** chạy tại compile-time nếu đầu vào là hằng; vẫn gọi được tại runtime |
| `if constexpr` | C++17 | Nhánh sai bị **loại bỏ (discarded)** khi instantiate template — không gây lỗi kiểu trong nhánh bị bỏ |
| `consteval` | C++20 | **Bắt buộc** đánh giá tại compile-time (immediate function); gọi với biến runtime là lỗi biên dịch |
| `constinit` | C++20 | Đảm bảo biến static/thread_local được khởi tạo hằng (tránh static initialization order fiasco), nhưng biến vẫn có thể sửa đổi sau đó (khác `constexpr`) |

**Ví dụ**

```cpp
#include <iostream>
#include <string>
#include <type_traits>

constexpr int factorial(int n) {
  int res = 1;
  for (int i = 2; i <= n; ++i) res *= i;
  return res;
}

template <typename T>
std::string to_label(const T& v) {
  if constexpr (std::is_arithmetic_v<T>) {
    return "num:" + std::to_string(v);
  } else {
    return "str:" + std::string(v);
  }
}

int main() {
  constexpr int f5 = factorial(5);  // Tính tại compile-time
  static_assert(f5 == 120);

  int n = 4;
  std::cout << f5 << ' ' << factorial(n) << '\n';  // factorial(n) chạy runtime
  std::cout << to_label(10) << '\n';
  std::cout << to_label("hello") << '\n';
}
```

**Output**

```text
120 24
num:10
str:hello
```

???+ question "Câu hỏi phỏng vấn: `const` và `constexpr` khác nhau thế nào?"
    `const` chỉ mang nghĩa "không được sửa đổi qua tên biến này" — giá trị của biến `const` hoàn toàn có thể chỉ biết tại runtime (ví dụ `const int x = read_input();`). Ngược lại, biến `constexpr` **bắt buộc** phải có giá trị xác định tại compile-time (có thể dùng làm kích thước mảng `std::array<int, N>` hoặc tham số template). Xem thêm [`const`](../const.md).

## Concepts (C++20) { #concepts }

```cpp
// Header: <concepts>   ·   Từ: C++20
template <typename T>
concept Addable = requires(T a, T b) {
  { a + b } -> std::convertible_to<T>;
};
```

**Concept** là tập các ràng buộc (constraint) có tên lên tham số template, được kiểm tra tại compile-time. Concepts ra đời để thay thế SFINAE với ba lợi ích lớn: cú pháp dễ đọc, **thông báo lỗi ngắn gọn chỉ rõ ràng buộc nào bị vi phạm**, và hỗ trợ **subsumption** (chọn overload có ràng buộc chặt hơn mà không cần tự loại trừ thủ công như `enable_if`).

**4 cách áp dụng concept cho hàm**

1.  Dùng trực tiếp thay cho `typename`: `template <Addable T> T add(T a, T b);`
2.  Trailing `requires` clause: `template <typename T> T add(T a, T b) requires Addable<T>;`
3.  `requires` clause ngay sau `template<...>`: `template <typename T> requires Addable<T> T add(T a, T b);`
4.  Abbreviated function template với `auto`: `auto add(Addable auto a, Addable auto b);` (lưu ý: `a` và `b` có thể khác kiểu nếu không cùng một tên `T`).

**Ví dụ**

```cpp
#include <concepts>
#include <iostream>
#include <string>

template <typename T>
concept PrintableNumber =
    (std::integral<T> || std::floating_point<T>) && requires(std::ostream& os, T x) {
      { os << x } -> std::same_as<std::ostream&>;
    };

void show(PrintableNumber auto x) {
  std::cout << "number: " << x << '\n';
}

void show(const std::string& s) {
  std::cout << "string: " << s << '\n';
}

int main() {
  show(123);
  show(2.5);
  show(std::string("cpp20"));
}
```

**Output**

```text
number: 123
number: 2.5
string: cpp20
```

???+ question "Câu hỏi phỏng vấn: So sánh Concepts (C++20) với SFINAE"
    SFINAE là một "kỹ thuật lợi dụng quy tắc ngôn ngữ" để ẩn overload, dễ viết sai và sinh ra hàng trăm dòng thông báo lỗi template sâu bên trong thư viện. Concepts là tính năng hạng nhất của ngôn ngữ: kiểm tra ràng buộc rõ ràng, báo lỗi đúng dòng gọi, hỗ trợ tổ hợp logic (`&&`, `||`) và **partial ordering by constraints** (nếu concept B chặt hơn concept A, overload dùng B tự động thắng mà không gây ambiguity).

## CRTP (Curiously Recurring Template Pattern) { #crtp }

```cpp
template <typename Derived>
class Base {
 public:
  void interface() {
    static_cast<Derived*>(this)->impl();
  }
};

class Concrete : public Base<Concrete> {
 public:
  void impl() { /* cài đặt cụ thể */ }
};
```

**CRTP** là kỹ thuật một lớp `Derived` kế thừa từ một template lớp `Base<Derived>` nhận chính nó làm đối số template. Nhờ đó, `Base` biết kiểu cụ thể `Derived` ngay tại compile-time và có thể gọi hàm của `Derived` bằng `static_cast` — tạo ra **đa hình tĩnh (static polymorphism)**.

**So sánh CRTP và đa hình động (`virtual`)**

| Tiêu chí | Đa hình động (`virtual`) | Đa hình tĩnh (CRTP) |
| --- | --- | --- |
| Thời điểm phân giải hàm | Runtime (qua vtable/vptr) | Compile-time |
| Chi phí bộ nhớ | Thêm con trỏ `vptr` (thường 8 byte/object) | Không tốn `vptr` |
| Khả năng inline | Khó (trừ khi devirtualize được) | Trình biên dịch dễ dàng inline |
| Container hỗn hợp (`vector<Base*>`) | Có (chung một lớp cơ sở `Base`) | **Không** (`Base<A>` và `Base<B>` là 2 kiểu khác nhau) |
| Thời gian biên dịch / kích thước binary | Nhỏ hơn | Có thể tăng code bloat |

**Ví dụ**

```cpp
#include <iostream>

template <typename Derived>
class Logger {
 public:
  void log(const char* msg) const {
    std::cout << '[' << static_cast<const Derived*>(this)->tag() << "] " << msg << '\n';
  }
};

class NetworkLogger : public Logger<NetworkLogger> {
 public:
  const char* tag() const { return "NET"; }
};

class DiskLogger : public Logger<DiskLogger> {
 public:
  const char* tag() const { return "DISK"; }
};

template <typename T>
void emit(const Logger<T>& logger) {
  logger.log("ready");
}

int main() {
  NetworkLogger net;
  DiskLogger disk;
  emit(net);
  emit(disk);
}
```

**Output**

```text
[NET] ready
[DISK] ready
```

!!! warning "Cạm bẫy của CRTP"
    Nếu viết nhầm `class B : public Base<A>` (truyền sai lớp dẫn xuất), `static_cast<A*>(this)` sẽ ép kiểu sai và gây **undefined behavior (UB)**. Để chặn lỗi này ngay lúc biên dịch, có thể đặt constructor của `Base` là `private` và khai báo `friend Derived;`. Từ C++23, **Deducing `this`** (explicit object parameter) còn cho phép viết mixin/CRTP gọn hơn mà không cần tham số template `Derived`.

## Type traits (`<type_traits>`) { #type-traits }

```cpp
// Header: <type_traits>   ·   Từ: C++11 (_t từ C++14, _v từ C++17)
std::is_same_v<T, U>;          // Kiểm tra hai kiểu giống hệt nhau
std::remove_reference_t<T>;    // Bỏ & hoặc && khỏi kiểu T
std::decay_t<T>;               // Bỏ cv-ref, mảng -> con trỏ, hàm -> con trỏ hàm
std::conditional_t<Cond, T, F>;
```

Thư viện `<type_traits>` cung cấp các công cụ truy vấn và biến đổi kiểu dữ liệu tại compile-time. Hầu hết trait là một `struct` chứa hằng tĩnh `value` (viết tắt bằng hậu tố `_v` từ C++17) hoặc bí danh kiểu `type` (viết tắt bằng hậu tố `_t` từ C++14).

**Các nhóm type trait hay gặp trong phỏng vấn**

| Nhóm | Ví dụ tiêu biểu |
| --- | --- |
| Phân loại kiểu | `is_integral_v`, `is_floating_point_v`, `is_pointer_v`, `is_reference_v`, `is_class_v` |
| Thuộc tính kiểu | `is_const_v`, `is_trivially_copyable_v`, `is_nothrow_move_constructible_v` |
| Quan hệ kiểu | `is_same_v`, `is_base_of_v`, `is_convertible_v` |
| Biến đổi kiểu | `remove_cv_t`, `remove_reference_t`, `remove_cvref_t` (C++20), `decay_t`, `add_const_t`, `conditional_t` |

**Ví dụ: Tự viết một type trait kiểm tra kiểu con trỏ**

```cpp
#include <iostream>
#include <type_traits>

template <typename T>
struct is_raw_pointer : std::false_type {};

template <typename T>
struct is_raw_pointer<T*> : std::true_type {};

template <typename T>
inline constexpr bool is_raw_pointer_v = is_raw_pointer<std::remove_cv_t<T>>::value;

int main() {
  std::cout << std::boolalpha;
  std::cout << is_raw_pointer_v<int> << '\n';
  std::cout << is_raw_pointer_v<int*> << '\n';
  std::cout << is_raw_pointer_v<int* const> << '\n';
  std::cout << std::is_same_v<std::decay_t<const int&>, int> << '\n';
}
```

**Output**

```text
false
true
true
true
```

???+ question "Câu hỏi phỏng vấn: `std::vector` dùng type trait nào để quyết định move hay copy khi cấp phát lại?"
    `std::vector` kiểm tra `std::is_nothrow_move_constructible_v<T>` (thông qua `std::move_if_noexcept`). Nếu move constructor của `T` không được đánh dấu `noexcept` và `T` có copy constructor, `vector` sẽ **copy** thay vì move khi reallocate để đảm bảo **strong exception safety**. Xem chi tiết tại [Nội bộ STL](./stl-internals.md#reserve-vs-resize) và [Cạm bẫy C++](./pitfalls.md).

## Tài liệu tham khảo { #references }

-   [Templates — cppreference.com](https://en.cppreference.com/w/cpp/language/templates)
-   [SFINAE — cppreference.com](https://en.cppreference.com/w/cpp/language/sfinae)
-   [Constraints and concepts (C++20) — cppreference.com](https://en.cppreference.com/w/cpp/language/constraints)
-   [Type support library (`<type_traits>`) — cppreference.com](https://en.cppreference.com/w/cpp/header/type_traits)
-   [C++ Core Guidelines: Templates and Generic Programming](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-templates)
