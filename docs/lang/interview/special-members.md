Hàm thành viên đặc biệt (special member functions) và ngữ nghĩa di chuyển (move semantics) quyết định cách đối tượng C++ được tạo, sao chép, di chuyển và hủy. Đây là nhóm kiến thức giúp phân biệt lập trình viên hiểu sâu C++ hiện đại (C++11 trở lên) với người chỉ viết "C with Classes".

## 6 hàm thành viên đặc biệt (Special Member Functions) { #special-member-functions }

Trình biên dịch C++ có thể tự động sinh (implicitly declare/define) tối đa **6 hàm thành viên đặc biệt** cho một lớp `T`:

| Hàm thành viên đặc biệt | Chữ ký điển hình | Phiên bản |
| --- | --- | --- |
| Default constructor | `T();` | C++98 |
| Destructor | `~T();` | C++98 |
| Copy constructor | `T(const T&);` | C++98 |
| Copy assignment operator | `T& operator=(const T&);` | C++98 |
| Move constructor | `T(T&&) noexcept;` | C++11 |
| Move assignment operator | `T& operator=(T&&) noexcept;` | C++11 |

**Bảng quy tắc tự động sinh (khi người dùng khai báo một hàm)**

Mỗi hàng biểu diễn việc người dùng **tự khai báo** (kể cả `= default` hay `= delete`) hàm tương ứng; các cột cho biết trình biên dịch sẽ làm gì với 6 hàm còn lại:

| Người dùng khai báo | Default ctor | Destructor | Copy ctor | Copy assign | Move ctor | Move assign |
| --- | --- | --- | --- | --- | --- | --- |
| *(Không khai báo gì)* | Defaulted | Defaulted | Defaulted | Defaulted | Defaulted | Defaulted |
| Bất kỳ constructor nào | **Không sinh** | Defaulted | Defaulted | Defaulted | Defaulted | Defaulted |
| Destructor | Defaulted | User | Defaulted* | Defaulted* | **Không sinh** | **Không sinh** |
| Copy constructor | **Không sinh** | Defaulted | User | Defaulted* | **Không sinh** | **Không sinh** |
| Copy assignment | Defaulted | Defaulted | Defaulted* | User | **Không sinh** | **Không sinh** |
| Move constructor | **Không sinh** | Defaulted | **Deleted** | **Deleted** | User | **Không sinh** |
| Move assignment | Defaulted | Defaulted | **Deleted** | **Deleted** | **Không sinh** | User |

*(Dấu `*` chỉ các trường hợp đã bị đánh dấu deprecated từ C++11: khi đã tự khai báo destructor hoặc một trong hai copy operation, không nên dựa vào việc compiler tự sinh copy operation còn lại.)*

!!! warning "Cạm bẫy phổ biến: Khai báo `~T() {}` làm mất move semantics"
    Chỉ cần bạn viết thêm một destructor (thậm chí chỉ để ghi log hoặc `virtual ~Base() = default;`), trình biên dịch sẽ **không sinh move constructor và move assignment** nữa. Mọi lời gọi `std::move(obj)` sau đó sẽ **âm thầm rơi về copy** (vì rvalue có thể bind vào `const T&`). Nếu cần giữ move semantics, hãy khai báo tường minh `= default` cho move operations.

**`= default` và `= delete` (C++11)**

-   `= default`: yêu cầu trình biên dịch sinh cài đặt mặc định (có thể khôi phục default constructor hoặc move operations bị ẩn).
-   `= delete`: cấm hoàn toàn hàm đó (dùng để tạo lớp không thể copy, hoặc chặn chuyển đổi kiểu ngầm định cho một overload cụ thể).

## Rule of Zero, Rule of Three, Rule of Five { #rule-of-zero-three-five }

-   **Rule of Three (C++98)**: Nếu một lớp cần tự định nghĩa (hoặc `= delete`) **một** trong ba hàm: Destructor, Copy constructor, Copy assignment — gần như chắc chắn nó đang quản lý tài nguyên thô và cần tự định nghĩa **cả ba**.
-   **Rule of Five (C++11)**: Mở rộng Rule of Three thêm Move constructor và Move assignment. Nếu lớp quản lý tài nguyên thô và bạn muốn hỗ trợ di chuyển hiệu quả thay vì sao chép sâu, hãy định nghĩa (hoặc `= default`/`= delete`) **cả năm** hàm.
-   **Rule of Zero (ưu tiên hàng đầu trong C++ hiện đại)**: Lớp nghiệp vụ **không nên tự quản lý tài nguyên thô** và **không khai báo bất kỳ hàm đặc biệt nào trong 5 hàm trên**. Thay vào đó, hãy đóng gói tài nguyên trong các lớp RAII sẵn có (`std::unique_ptr`, `std::vector`, `std::string`, `std::fstream` — xem [RAII](./memory.md#raii)). Trình biên dịch sẽ tự sinh đầy đủ copy/move/destructor đúng và tối ưu.

**Ví dụ: Cài đặt Rule of Five với Copy-and-Swap idiom**

```cpp
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>

class Buffer {
 public:
  explicit Buffer(std::size_t n = 0)
      : size_(n), data_(n ? new int[n]() : nullptr) {}

  ~Buffer() { delete[] data_; }

  // 1. Copy constructor (deep copy)
  Buffer(const Buffer& other)
      : size_(other.size_),
        data_(other.size_ ? new int[other.size_] : nullptr) {
    std::copy_n(other.data_, size_, data_);
    std::cout << "Copy ctor (" << size_ << ")\n";
  }

  // 2. Move constructor (noexcept!)
  Buffer(Buffer&& other) noexcept
      : size_(std::exchange(other.size_, 0)),
        data_(std::exchange(other.data_, nullptr)) {
    std::cout << "Move ctor (" << size_ << ")\n";
  }

  // 3 & 4. Copy-and-Swap unifying assignment (xử lý cả copy lẫn move assignment)
  // Tham số `other` được dựng bằng copy ctor (nếu truyền lvalue) hoặc move ctor (nếu truyền rvalue).
  Buffer& operator=(Buffer other) noexcept {
    swap(*this, other);
    return *this;
  }

  friend void swap(Buffer& a, Buffer& b) noexcept {
    using std::swap;
    swap(a.size_, b.size_);
    swap(a.data_, b.data_);
  }

  std::size_t size() const noexcept { return size_; }

 private:
  std::size_t size_;
  int* data_;
};

int main() {
  Buffer a(5);
  Buffer b = a;             // Copy ctor
  Buffer c = std::move(a);  // Move ctor
  b = c;                    // Copy ctor (cho tham số) + swap
  b = std::move(c);         // Move ctor (cho tham số) + swap
  std::cout << "a.size=" << a.size() << ", b.size=" << b.size()
            << ", c.size=" << c.size() << '\n';
}
```

**Output**

```text
Copy ctor (5)
Move ctor (5)
Copy ctor (5)
Move ctor (5)
a.size=0, b.size=5, c.size=0
```

**Ưu điểm của Copy-and-Swap**: đảm bảo **strong exception safety** (nếu cấp phát bộ nhớ trong copy ctor ném `std::bad_alloc`, đối tượng `*this` chưa hề bị thay đổi) và tự động an toàn với phép tự gán (`x = x`).

???+ question "Câu hỏi phỏng vấn: Vì sao move constructor nên luôn đánh dấu `noexcept`?"
    `std::vector` khi mở rộng dung lượng (reallocation) cần đảm bảo **strong exception guarantee**: nếu quá trình chuyển phần tử sang vùng nhớ mới ném ngoại lệ, vector cũ phải còn nguyên vẹn. Nếu move constructor **không** có `noexcept`, `std::vector` không dám di chuyển (vì nếu lỗi giữa chừng thì không thể khôi phục các phần tử đã bị move), nên nó dùng `std::move_if_noexcept` và **buộc phải sao chép (copy)** toàn bộ phần tử thay vì di chuyển!

## Value Categories và Tham chiếu Rvalue { #value-categories-rvalue }

Từ C++11, mọi biểu thức đều thuộc một trong ba loại giá trị cơ bản (xem chi tiết tại [Value Category](../value-category.md) và [Tham chiếu](../reference.md)):

-   **lvalue** (left value): có danh tính (địa chỉ bộ nhớ cố định), không thể tự động di chuyển — ví dụ: tên biến `x`, phần tử mảng `a[i]`, kết quả hàm trả về `T&`.
-   **prvalue** (pure rvalue): giá trị tạm thời không có danh tính — ví dụ: literal `42`, `a + b`, kết quả hàm trả về theo giá trị `Widget()`.
-   **xvalue** (expiring value): có danh tính nhưng sắp hết vòng đời, có thể di chuyển tài nguyên ra ngoài — ví dụ: `std::move(x)`, kết quả hàm trả về `T&&`.

Hai nhóm gộp: **glvalue** = lvalue $\cup$ xvalue; **rvalue** = prvalue $\cup$ xvalue.

**Quy tắc gắn kết tham chiếu (Reference Binding)**

| Kiểu tham chiếu | Gắn được với lvalue (`T`) | Gắn được với `const` lvalue | Gắn được với rvalue (`T`) |
| --- | --- | --- | --- |
| `T&` | Có | Không | Không |
| `const T&` | Có | Có | Có (kéo dài vòng đời temporary) |
| `T&&` | Không | Không | Có |
| `const T&&` | Không | Không | Có (hiếm dùng) |

!!! warning "Quy tắc vàng hay bẫy trong phỏng vấn"
    **Một biến có tên kiểu `T&&` bản thân nó là một lvalue!**
    ```cpp
    void sink(std::string&& s) {
      // Bên trong hàm này, `s` có tên nên biểu thức `s` là LVALUE!
      // std::string t = s;          // Gọi COPY constructor!
      std::string t = std::move(s);  // Cần std::move để gọi MOVE constructor
    }
    ```
    Lý do: vì `s` có tên, lập trình viên vẫn có thể dùng `s` ở các dòng sau; C++ không tự động "rút ruột" một biến có tên trừ khi bạn cho phép tường minh.

## Move Semantics và `std::move` { #std-move }

```cpp
// Header: <utility>   ·   Từ: C++11
template <class T>
constexpr std::remove_reference_t<T>&& move(T&& t) noexcept;
```

`std::move` **không thực hiện bất kỳ thao tác di chuyển bộ nhớ nào lúc runtime**. Nó đơn thuần là một phép ép kiểu compile-time tương đương `static_cast<std::remove_reference_t<T>&&>(t)` để biến một lvalue thành **xvalue**, cho phép bộ phân giải nạp chồng (overload resolution) chọn move constructor hoặc move assignment operator nếu lớp có hỗ trợ.

**Trạng thái của đối tượng sau khi bị move (Moved-from State)**

Chuẩn C++ quy định các đối tượng thuộc thư viện chuẩn sau khi bị move ở trong trạng thái **"valid but unspecified"** (hợp lệ nhưng không xác định giá trị):

-   Hợp lệ để gọi destructor, gán giá trị mới (`=`), hoặc gọi các hàm không có điều kiện tiên quyết như `clear()`, `empty()`, `size()`.
-   Không được giả định giá trị cụ thể (ví dụ đừng mặc định `vec` chắc chắn rỗng sau `std::move`, dù đa phần cài đặt làm vậy).

**Ví dụ: `std::move` với `const` và tác động của `noexcept` lên `std::vector`**

```cpp
#include <iostream>
#include <utility>
#include <vector>

struct Tracked {
  Tracked() = default;
  Tracked(const Tracked&) { std::cout << "  Copy\n"; }
  Tracked(Tracked&&) noexcept { std::cout << "  Move (noexcept)\n"; }
};

struct ThrowingMove {
  ThrowingMove() = default;
  ThrowingMove(const ThrowingMove&) { std::cout << "  Copy (fallback)\n"; }
  ThrowingMove(ThrowingMove&&) { std::cout << "  Move (not noexcept)\n"; }
};

int main() {
  const Tracked ct;
  std::cout << "std::move on const:\n";
  [[maybe_unused]] Tracked t2 =
      std::move(ct);  // const Tracked&& không bind vào Tracked&& -> gọi Copy!

  std::cout << "vector<Tracked> reallocate:\n";
  std::vector<Tracked> v1;
  v1.reserve(1);
  v1.emplace_back();
  v1.emplace_back();  // Kích hoạt reallocate -> dùng Move (noexcept)

  std::cout << "vector<ThrowingMove> reallocate:\n";
  std::vector<ThrowingMove> v2;
  v2.reserve(1);
  v2.emplace_back();
  v2.emplace_back();  // Kích hoạt reallocate -> fallback sang Copy!
}
```

**Output**

```text
std::move on const:
  Copy
vector<Tracked> reallocate:
  Move (noexcept)
vector<ThrowingMove> reallocate:
  Copy (fallback)
```

## Forwarding Reference, Reference Collapsing và `std::forward` { #perfect-forwarding }

```cpp
// Header: <utility>   ·   Từ: C++11
template <class T>
constexpr T&& forward(std::remove_reference_t<T>& t) noexcept;

template <class T>
constexpr T&& forward(std::remove_reference_t<T>&& t) noexcept;
```

**Forwarding Reference (Universal Reference)**

Cú pháp `T&&` chỉ là **forwarding reference** (có thể nhận cả lvalue lẫn rvalue và giữ nguyên value category) khi thỏa mãn **đồng thời**:

1.  Đúng dạng `T&&` (hoặc `auto&&`), không thêm `const`/`volatile` hay bọc trong kiểu khác.
2.  `T` đang được **suy luận kiểu (type deduction)** ngay tại lời gọi hàm đó.

```cpp
template <class T>
void f(T&& x);               // Forwarding reference (T được suy luận)

template <class T>
void g(const T&& x);         // Rvalue reference (có const)

template <class T>
void h(std::vector<T>&& v);  // Rvalue reference (không phải dạng T&&)

template <class T>
struct Box {
  void push(T&& x);          // Rvalue reference! (T đã chốt khi khởi tạo Box<T>)
  template <class U>
  void emplace(U&& x);       // Forwarding reference (U được suy luận)
};
```

**Quy tắc gộp tham chiếu (Reference Collapsing Rules, C++11)**

C++ không cho phép viết trực tiếp tham chiếu tới tham chiếu trong mã nguồn, nhưng chúng phát sinh khi khởi tạo template hoặc dùng type alias. Trình biên dịch gộp theo quy tắc **"lvalue thắng"** (chỉ `&&` kết hợp `&&` mới ra `&&`):

| Tổ hợp | Kết quả |
| --- | --- |
| `T& &` | `T&` |
| `T& &&` | `T&` |
| `T&& &` | `T&` |
| `T&& &&` | `T&&` |

Khi gọi `f(arg)` với `template <class T> void f(T&& x)`:

-   Nếu `arg` là lvalue kiểu `int`: `T` được suy luận thành `int&` → `T&&` gộp thành `int& &&` → `int&`.
-   Nếu `arg` là rvalue kiểu `int`: `T` được suy luận thành `int` → `T&&` là `int&&`.

Khi đó bên trong `f`, `std::forward<T>(x)` thực hiện `static_cast<T&&>(x)`: nếu `T` là `int&` thì trả về lvalue `int&`; nếu `T` là `int` thì trả về xvalue `int&&`. Đây chính là **Perfect Forwarding** (dùng rộng rãi trong `std::make_unique`, `std::vector::emplace_back`, `std::thread`).

**Ví dụ**

```cpp
#include <iostream>
#include <memory>
#include <string>
#include <utility>

void handle(const std::string&) { std::cout << "handle(lvalue)\n"; }
void handle(std::string&&) { std::cout << "handle(rvalue)\n"; }

template <class T>
void relay(T&& arg) {
  // Chuyển tiếp hoàn hảo: giữ nguyên lvalue/rvalue của đối số gốc
  handle(std::forward<T>(arg));
}

template <class T, class... Args>
std::unique_ptr<T> my_make_unique(Args&&... args) {
  return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

int main() {
  std::string s = "hello";
  relay(s);                 // T = std::string& -> handle(lvalue)
  relay(std::string("hi")); // T = std::string  -> handle(rvalue)
  relay(std::move(s));      // T = std::string  -> handle(rvalue)

  auto p = my_make_unique<std::string>(5, 'x');
  std::cout << *p << '\n';
}
```

**Output**

```text
handle(lvalue)
handle(rvalue)
handle(rvalue)
xxxxx
```

???+ question "Câu hỏi phỏng vấn: Phân biệt `std::move` và `std::forward`?"
    -   `std::move` là phép ép kiểu **vô điều kiện** sang rvalue (luôn dùng với rvalue reference hoặc khi muốn chuyển quyền sở hữu một lvalue).
    -   `std::forward<T>` là phép ép kiểu **có điều kiện**: chỉ ép sang rvalue khi đối số gốc truyền vào forwarding reference là rvalue (tức `T` không phải kiểu lvalue reference).

## Copy Elision, RVO và NRVO { #copy-elision }

**Copy elision** là cơ chế cho phép (hoặc bắt buộc) trình biên dịch dựng trực tiếp đối tượng tại vị trí bộ nhớ của đối tượng đích, **bỏ qua hoàn toàn cả copy constructor lẫn move constructor** (kể cả khi chúng có side effect như in log).

1.  **Guaranteed Copy Elision / URVO (từ C++17)**: khi khởi tạo đối tượng từ một **prvalue** cùng kiểu (ví dụ `return NonMovable(1);` hoặc `NonMovable x = NonMovable(1);`), chuẩn C++17 **bắt buộc** không tạo đối tượng tạm. Copy/move constructor thậm chí không cần tồn tại (có thể `= delete`).
2.  **NRVO (Named Return Value Optimization)**: khi trả về một **biến cục bộ có tên** (`Widget w; ... return w;`). Đây là tối ưu **tùy chọn** của trình biên dịch (hầu hết compiler áp dụng ngay cả ở `-O0`, nhưng có thể bị hủy nếu hàm có nhiều nhánh `return` trả về các biến khác nhau). Vì không bắt buộc, copy hoặc move constructor **phải tồn tại và truy cập được**. Nếu NRVO không áp dụng, chuẩn tự động thực hiện **implicit move** trên biến cục bộ được trả về.

**Ví dụ: C++17 Guaranteed Copy Elision**

```cpp
#include <iostream>

struct NonMovable {
  int value;
  explicit NonMovable(int v) : value(v) {
    std::cout << "Construct " << value << '\n';
  }
  NonMovable(const NonMovable&) = delete;
  NonMovable(NonMovable&&) = delete;
};

NonMovable make_item(int v) {
  return NonMovable(v);  // Hợp lệ từ C++17: prvalue dựng thẳng vào vùng nhớ của caller
}

int main() {
  NonMovable x = make_item(99);
  std::cout << "x.value = " << x.value << '\n';
}
```

**Output**

```text
Construct 99
x.value = 99
```

!!! warning "Lỗi thường gặp: Viết `return std::move(local_var);`"
    ```cpp
    std::string build() {
      std::string s = "hello";
      return std::move(s);  // XẤU: phá hỏng NRVO!
    }
    ```
    Viết `return std::move(s);` làm kiểu trả về trở thành xvalue thay vì tên biến cục bộ, khiến trình biên dịch **không thể áp dụng NRVO** và buộc phải gọi move constructor (hoặc copy nếu lớp không có move). Hãy viết đơn giản `return s;` — nếu NRVO không kích hoạt, C++ đã tự động ưu tiên move sẵn cho bạn. (Chỉ dùng `std::move` trong `return` ở vài trường hợp đặc biệt như trả về biến thành viên của một rvalue hoặc trả về biến cục bộ kiểu `Derived` cho hàm trả về `Base`.)

## Tài liệu tham khảo { #references }

-   [cppreference: Copy elision](https://en.cppreference.com/w/cpp/language/copy_elision)
-   [cppreference: The rule of three/five/zero](https://en.cppreference.com/w/cpp/language/rule_of_three)
-   [cppreference: `std::move`](https://en.cppreference.com/w/cpp/utility/move)
-   [cppreference: `std::forward`](https://en.cppreference.com/w/cpp/utility/forward)
-   [cppreference: Value categories](https://en.cppreference.com/w/cpp/language/value_category)
-   [C++ Core Guidelines: Constructors, Assignments, and Destructors (C.20–C.67)](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-ctor)
