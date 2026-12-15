C++ trao cho lập trình viên quyền kiểm soát sát phần cứng nhưng đánh đổi bằng nhiều cạm bẫy tinh tế về chuẩn ngôn ngữ, trình biên dịch và trình liên kết (linker). Trang này tổng hợp các chủ đề "bẫy ngôn ngữ" thường gặp nhất trong phỏng vấn Software Engineer: từ undefined behavior, strict aliasing, thứ tự khởi tạo biến tĩnh, ODR, linkage, `volatile` vs `std::atomic`, exception safety và `noexcept`, các từ khóa hay bị hỏi nhầm, cho tới toàn bộ quy trình biên dịch và `extern "C"`.

## Undefined Behavior, Unspecified & Implementation-Defined { #undefined-behavior }

Chuẩn C++ phân loại hành vi không xác định thành 3 mức khác nhau (cùng với chương trình **ill-formed** — bắt buộc báo lỗi biên dịch):

| Phân loại | Ý nghĩa theo chuẩn | Ví dụ điển hình |
| --- | --- | --- |
| **Undefined Behavior (UB)** | Chuẩn không đặt ra bất kỳ ràng buộc nào; chương trình có thể crash, cho kết quả sai, hoặc chạy "có vẻ đúng" rồi hỏng khi bật `-O2` | Tràn số nguyên có dấu (`INT_MAX + 1`), đọc ngoài biên mảng, dereference con trỏ `nullptr` / dangling, đọc biến chưa khởi tạo, [data race](./concurrency.md) |
| **Unspecified Behavior** | Có một tập kết quả hợp lệ; trình biên dịch tự chọn mà **không cần ghi tài liệu** và có thể khác nhau giữa các lần gọi | Thứ tự đánh giá tham số hàm `f(a(), b())`, thứ tự khởi tạo động giữa các translation unit |
| **Implementation-Defined Behavior** | Phụ thuộc nền tảng/trình biên dịch nhưng **phải được ghi tài liệu rõ ràng** | Kích thước `int` / `long`, `char` có dấu hay không dấu, hành vi dịch phải số âm (trước C++20; từ C++20 số nguyên có dấu bắt buộc biểu diễn bù 2 và dịch phải là arithmetic shift) |

**Tại sao trình biên dịch khai thác UB?**

Trình biên dịch tối ưu hóa dựa trên giả định *mọi đường thực thi hợp lệ đều không chứa UB*. Với `int` (có dấu), vì signed overflow là UB, biểu thức `x + 1 > x` có thể bị tối ưu hóa thành hằng `true`, hoặc vòng lặp `for (int i = 0; i >= 0; ++i)` có thể bị biến thành vòng lặp vô hạn. Ngược lại, tràn số nguyên **không dấu** (`unsigned`) được chuẩn định nghĩa rõ là phép toán modulo $2^N$.

**Ví dụ (kiểm tra tràn số an toàn)**

```cpp
#include <iostream>
#include <limits>
#include <optional>
#include <string>

// Kiem tra tran so truoc khi cong: tranh UB do signed overflow.
std::optional<int> safe_add(int a, int b) {
  if (b > 0 && a > std::numeric_limits<int>::max() - b) return std::nullopt;
  if (b < 0 && a < std::numeric_limits<int>::min() - b) return std::nullopt;
  return a + b;
}

int main() {
  int max_val = std::numeric_limits<int>::max();
  auto res = safe_add(max_val, 1);
  std::cout << "safe_add(INT_MAX, 1): "
            << (res ? std::to_string(*res) : "overflow") << '\n';

  // Unsigned overflow duoc dinh nghia ro: modulo 2^N.
  unsigned int umax = std::numeric_limits<unsigned int>::max();
  std::cout << "UINT_MAX + 1 = " << (umax + 1u) << '\n';
}
```

**Output**

```text
safe_add(INT_MAX, 1): overflow
UINT_MAX + 1 = 0
```

???+ question "Câu hỏi phỏng vấn: Tại sao tràn số nguyên có dấu là UB còn không dấu thì không?"
    Về lịch sử, phần cứng cổ không thống nhất biểu diễn số âm (bù 1, bù 2, sign-magnitude) và có kiến trúc sinh trap khi tràn số có dấu. Ngày nay, dù C++20 đã chuẩn hóa bù 2 cho số nguyên có dấu, signed overflow vẫn giữ là UB để trình biên dịch tiếp tục thực hiện các tối ưu vòng lặp và biến đổi đại số quan trọng (như vectorization).

!!! tip "Công cụ phát hiện UB khi phát triển"
    Biên dịch với `-fsanitize=undefined` (UBSan) và `-fsanitize=address` (ASan) trên GCC/Clang để bắt tràn số có dấu, truy cập ngoài biên, use-after-free và lỗi alignment ngay khi chạy test.

---

## Strict Aliasing & Type Punning { #strict-aliasing }

**Quy tắc Strict Aliasing**: Chỉ được phép truy cập giá trị đã lưu của một đối tượng kiểu `T` thông qua glvalue có kiểu:

-   Giống `T` (có thể thêm `const`/`volatile`, hoặc phiên bản signed/unsigned tương ứng của kiểu số nguyên);
-   Một lớp cơ sở của `T` (hoặc kiểu tổng hợp chứa `T`);
-   `char`, `unsigned char`, hoặc `std::byte` (C++17) — dùng để đọc biểu diễn byte thô của đối tượng.

Vi phạm quy tắc này (ví dụ ép `float*` sang `std::uint32_t*` bằng `reinterpret_cast` rồi dereference) là **UB**, vì trình biên dịch giả định hai con trỏ khác kiểu không trỏ cùng vùng nhớ và có thể giữ giá trị cũ trong thanh ghi. Tương tự, trong C++ (khác với C99), đọc thành viên không hoạt động (inactive member) của `union` để type punning nói chung cũng là UB (ngoại trừ trường hợp common initial sequence của các standard-layout struct).

**Cách type punning đúng chuẩn**

-   **Từ C++20**: dùng `std::bit_cast<To>(from)` trong `<bit>` (kiểm tra `sizeof(To) == sizeof(From)` và cả hai đều `trivially_copyable` lúc biên dịch, dùng được trong `constexpr`).
-   **Trước C++20**: dùng `std::memcpy` sang biến đích. Trình biên dịch hiện đại nhận diện mẫu này và tối ưu hoàn toàn thành một lệnh chuyển thanh ghi mà không gọi hàm thực sự.

**Ví dụ**

```cpp
#include <bit>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <iostream>

int main() {
  float f = 1.0f;

  // SAI (UB - vi pham strict aliasing):
  // std::uint32_t bad = *reinterpret_cast<std::uint32_t*>(&f);

  // C++20: std::bit_cast an toan, kiem tra kich thuoc va trivially copyable luc bien dich.
  auto bits_cpp20 = std::bit_cast<std::uint32_t>(f);

  // Truoc C++20: std::memcpy hop le theo strict aliasing va duoc toi uu thanh 1 lenh thanh ghi.
  std::uint32_t bits_memcpy = 0;
  std::memcpy(&bits_memcpy, &f, sizeof(f));

  std::cout << std::hex << std::showbase;
  std::cout << "bit_cast: " << bits_cpp20 << '\n';
  std::cout << "memcpy:   " << bits_memcpy << '\n';
}
```

**Output**

```text
bit_cast: 0x3f800000
memcpy:   0x3f800000
```

---

## Static Initialization Order Fiasco { #static-init-order-fiasco }

Các biến có thời gian sống tĩnh (static storage duration — biến toàn cục, biến `static` trong namespace hoặc `static` data member của lớp) nằm trong **cùng một translation unit (TU)** được khởi tạo theo đúng thứ tự định nghĩa từ trên xuống dưới. Tuy nhiên, nếu chúng nằm ở **các TU khác nhau** (ví dụ `a.cpp` và `b.cpp`), thứ tự khởi tạo động (dynamic initialization) là **unspecified**. Nếu biến toàn cục `b` trong `b.cpp` sử dụng biến toàn cục `a` trong `a.cpp` lúc khởi tạo, `a` có thể chưa được khởi tạo — dẫn đến UB.

**Cách phòng tránh chuẩn**

1.  **Construct On First Use Idiom**: Đặt đối tượng vào biến `static` cục bộ bên trong một hàm truy cập. Đối tượng chỉ được khởi tạo ở lần gọi hàm đầu tiên; từ C++11, khởi tạo biến `static` cục bộ còn được đảm bảo an toàn đa luồng (xem thêm [Đa luồng](./concurrency.md)).
2.  **Constant initialization & `constinit` (C++20)**: Mọi khởi tạo hằng (constant initialization) đều hoàn tất *trước* mọi khởi tạo động. Từ khóa `constinit` ép trình biên dịch kiểm tra rằng biến tĩnh được khởi tạo lúc biên dịch (nếu không sẽ báo lỗi). Khác với `constexpr`, biến `constinit` vẫn có thể thay đổi giá trị sau khi khởi tạo.

**Ví dụ**

```cpp
#include <iostream>
#include <string>

// C++20: constinit dam bao bien duoc khoi tao tinh (constant initialization),
// tranh moi van de thu tu khoi tao dong giua cac translation unit.
constinit int g_port = 8080;

// Construct On First Use Idiom: khoi tao trong lan goi dau tien,
// an toan da luong tu C++11 (magic static).
const std::string& default_host() {
  static const std::string host = "127.0.0.1";
  return host;
}

int main() {
  std::cout << default_host() << ':' << g_port << '\n';
}
```

**Output**

```text
127.0.0.1:8080
```

!!! warning "Static Destruction Order Fiasco"
    Thứ tự hủy của các đối tượng tĩnh diễn ra ngược lại với thứ tự hoàn tất khởi tạo. Nếu destructor của một đối tượng tĩnh `A` gọi tới `default_host()` sau khi `host` đã bị hủy, chương trình gặp UB. Cách xử lý thường dùng trong hệ thống lớn là tránh phụ thuộc giữa các đối tượng tĩnh, hoặc trong trường hợp đặc biệt (như logger toàn cục) dùng `static const auto* host = new std::string("127.0.0.1");` (chủ động không hủy khi thoát tiến trình).

---

## ODR (One Definition Rule) & `inline` { #odr-and-inline }

**One Definition Rule (ODR)** quy định:

-   Trong **một translation unit**, mọi biến, hàm, lớp, enum hoặc template không được định nghĩa quá **1 lần**.
-   Trên **toàn chương trình**, mọi biến hoặc hàm không phải `inline` (mà được *ODR-used*, tức cần lấy địa chỉ hoặc gọi) phải có **đúng 1 định nghĩa**.
-   Các thực thể như định nghĩa lớp (`class`/`struct`), template, hàm `inline` và biến `inline` (C++17) được phép xuất hiện ở **nhiều TU** (thường do `#include` cùng một header), với điều kiện các định nghĩa phải **giống hệt nhau theo từng token** và cùng ngữ nghĩa; nếu khác nhau, chương trình là *ill-formed, no diagnostic required* (thực tế tương đương UB).

**Vai trò thật sự của `inline`**

Trong C++ hiện đại, từ khóa `inline` **không** ép trình biên dịch chèn thân hàm tại nơi gọi (trình biên dịch tự quyết định inlining dựa trên mô hình chi phí ở cả hàm có và không có `inline`). Vai trò pháp lý cốt lõi của `inline` là **nới lỏng ODR**: cho phép đặt định nghĩa hàm hoặc biến trong file header được `#include` bởi nhiều `.cpp` mà không gặp lỗi linker `multiple definition`.

```cpp
// config.hpp (header duoc #include o nhieu file .cpp)
#pragma once

// Ham inline: hop le khi dat trong header.
inline int add(int a, int b) { return a + b; }

// Bien inline (C++17): thay the cho mau dinh nghia static member ngoai lop trong .cpp.
inline constexpr int kMaxConnections = 1024;

class Counter {
 public:
  // Ham thanh vien dinh nghia ngay trong than lop ngam dinh la inline.
  int value() const { return count_; }

  // C++17: static data member co the dinh nghia ngay trong lop voi inline.
  static inline int total_instances = 0;

 private:
  int count_ = 0;
};
```

Lưu ý thêm: hàm `constexpr` và hàm thành viên định nghĩa trực tiếp trong thân lớp đều **ngầm định là `inline`**.

---

## Linkage & Storage Duration (`static`, `extern`, Anonymous Namespace) { #linkage }

Người phỏng vấn thường kiểm tra ứng viên có phân biệt rõ hai khái niệm độc lập:

-   **Storage Duration (Thời gian sống)**: quyết định khi nào vùng nhớ được cấp phát và thu hồi — gồm *automatic* (biến cục bộ trên stack), *static* (tồn tại suốt chương trình), *thread* (`thread_local`, C++11 — mỗi luồng một bản sao), và *dynamic* (`new`/`delete`, xem [Quản lý bộ nhớ](./memory.md)).
-   **Linkage (Liên kết)**: quyết định cùng một tên ở các phạm vi hoặc TU khác nhau có trỏ về cùng một thực thể hay không — gồm *no linkage* (biến cục bộ), *internal linkage* (chỉ thấy trong cùng TU), và *external linkage* (thấy được từ các TU khác qua linker).

**Tác dụng của `static` theo ngữ cảnh**

| Ngữ cảnh khai báo `static` | Ý nghĩa |
| --- | --- |
| Biến cục bộ trong hàm | Chuyển sang **static storage duration** (giữ giá trị qua các lần gọi, khởi tạo một lần, thread-safe từ C++11); vẫn là *no linkage* |
| Biến hoặc hàm ở phạm vi toàn cục / namespace | Cấp **internal linkage** (ẩn khỏi các TU khác, tránh đụng tên lúc link) |
| Biến thành viên của lớp | Thuộc về cả lớp thay vì từng đối tượng; có *static storage duration* |
| Hàm thành viên của lớp | Không có con trỏ `this`; chỉ truy cập được các thành viên `static` khác |

**`extern` và Anonymous Namespace**

-   `extern int g_count;` là **khai báo (declaration)** không phải định nghĩa: báo trình biên dịch rằng `g_count` được định nghĩa ở một TU khác.
-   Trong C++ (khác với C), biến `const` toàn cục mặc định có **internal linkage**. Để chia sẻ một biến `const` qua nhiều TU (trước C++17 `inline`), phải dùng `extern const int kLimit;` ở header và `extern const int kLimit = 100;` ở một file `.cpp`.
-   **Anonymous namespace** (`namespace { ... }`) cấp internal linkage (từ C++11) cho mọi khai báo bên trong, kể cả `struct`/`class` — ưu việt hơn `static` ở phạm vi file vì `static` không áp dụng được cho định nghĩa kiểu.

---

## `volatile` vs `std::atomic` { #volatile-vs-atomic }

Một hiểu lầm cực kỳ phổ biến của lập trình viên C++ là dùng `volatile` để đồng bộ dữ liệu giữa các luồng. Trong C++, `volatile` **hoàn toàn không dùng cho đa luồng**.

`volatile` chỉ thông báo cho trình biên dịch rằng giá trị vùng nhớ có thể bị thay đổi bởi tác nhân bên ngoài chương trình (như thanh ghi phần cứng **MMIO** — Memory-Mapped I/O, hoặc signal handler với `volatile sig_atomic_t`). Do đó trình biên dịch không được tối ưu hóa bằng cách cache giá trị vào thanh ghi CPU, gộp hoặc xóa bỏ các thao tác đọc/ghi.

| Tiêu chí | `volatile` | `std::atomic<T>` (C++11) |
| --- | --- | --- |
| Ngăn compiler cache/bỏ đọc ghi | Có | Có |
| Đảm bảo tính nguyên tử (atomicity) | **Không** (truy cập có thể bị xé đôi — torn read/write) | **Có** (không data race) |
| Ngăn CPU sắp xếp lại lệnh (memory barrier) | **Không** | **Có** (tùy `std::memory_order`, mặc định `seq_cst`) |
| Trường hợp sử dụng đúng | MMIO, thanh ghi phần cứng, `volatile sig_atomic_t`, biến cục bộ sống qua `setjmp`/`longjmp` | Giao tiếp và đồng bộ hóa giữa các luồng (xem [Đa luồng](./concurrency.md)) |

???+ question "Câu hỏi phỏng vấn: Nếu biến `volatile bool done = false;` được luồng A ghi `true` và luồng B đọc trong vòng `while (!done)`, chương trình có an toàn không?"
    **Không.** Theo chuẩn C++, hai luồng truy cập đồng thời cùng một vùng nhớ không phải `std::atomic` với ít nhất một thao tác ghi là **data race — tức UB**. Kể cả trên phần cứng nơi đọc/ghi `bool` tình cờ nguyên tử, `volatile` vẫn không thiết lập quan hệ *happens-before*, nên các dữ liệu khác mà luồng A ghi trước `done = true` có thể chưa hiển thị với luồng B do CPU hoặc compiler đảo thứ tự lệnh. Phải dùng `std::atomic<bool>` với `release`/`acquire` (hoặc `seq_cst`).

---

## Exception Safety & `noexcept` { #exception-safety }

### 4 mức đảm bảo ngoại lệ (Exception-Safety Guarantees)

Khi viết thư viện hoặc lớp quản lý tài nguyên trong C++, mỗi hàm nên hướng tới một trong 4 mức đảm bảo sau (theo phân loại của Dave Abrahams):

1.  **No-throw / No-fail guarantee**: Hàm cam kết không bao giờ ném ngoại lệ ra ngoài (ví dụ: destructor, `swap`, move constructor/assignment lý tưởng). Đánh dấu bằng `noexcept`.
2.  **Strong exception guarantee (Commit-or-Rollback)**: Nếu ngoại lệ xảy ra, trạng thái chương trình quay nguyên về như trước khi gọi hàm. Kỹ thuật kinh điển để đạt mức này là **Copy-and-Swap** (xem [Hàm thành viên đặc biệt](./special-members.md)).
3.  **Basic exception guarantee**: Nếu ngoại lệ xảy ra, không có rò rỉ tài nguyên (nhờ [RAII](./memory.md)) và mọi đối tượng vẫn ở trạng thái hợp lệ (bất biến lớp còn nguyên, dù giá trị cụ thể có thể đã đổi). Đây là mức tối thiểu chấp nhận được cho mọi code C++ hiện đại.
4.  **No guarantee**: Có thể rò rỉ bộ nhớ hoặc phá vỡ bất biến đối tượng.

### `noexcept` (C++11)

```cpp
// Specifier: khang dinh ham khong nem ngoai le
void swap(Widget& a, Widget& b) noexcept;

// Conditional noexcept: phu thuoc bieu thuc boolean luc bien dich
template <typename T>
void swap_if(T& a, T& b) noexcept(std::is_nothrow_move_constructible_v<T>);
```

-   Nếu ngoại lệ vẫn thoát ra khỏi một hàm khai báo `noexcept`, chuẩn quy định gọi ngay `std::terminate()` (và việc unwind stack lúc này là *implementation-defined*).
-   **Tại sao move constructor cần `noexcept`?** Khi `std::vector` tăng dung lượng (reallocate), nó phải giữ **strong exception guarantee**. Nếu `T` có move constructor là `noexcept`, `std::vector` (qua `std::move_if_noexcept`) sẽ **move** các phần tử sang vùng nhớ mới; nếu move constructor có thể ném ngoại lệ, `std::vector` buộc phải **copy** để đảm bảo mảng cũ vẫn nguyên vẹn nếu xảy ra lỗi giữa chừng.
-   Từ C++11, **destructor mặc định là `noexcept(true)`**. Tuyệt đối không ném ngoại lệ ra khỏi destructor: nếu destructor đang chạy trong quá trình stack unwinding do một ngoại lệ khác, chương trình sẽ gọi `std::terminate()` ngay lập tức.

**Ví dụ (`std::vector` chọn copy vs move dựa trên `noexcept`)**

```cpp
#include <iostream>
#include <vector>

struct MayThrowMove {
  MayThrowMove() = default;
  MayThrowMove(const MayThrowMove&) { std::cout << "MayThrowMove: copy\n"; }
  MayThrowMove(MayThrowMove&&) { std::cout << "MayThrowMove: move\n"; }
};

struct NoexceptMove {
  NoexceptMove() = default;
  NoexceptMove(const NoexceptMove&) { std::cout << "NoexceptMove: copy\n"; }
  NoexceptMove(NoexceptMove&&) noexcept { std::cout << "NoexceptMove: move\n"; }
};

int main() {
  std::vector<MayThrowMove> v1;
  v1.reserve(1);
  v1.emplace_back();
  std::cout << "-- Reallocate v1 --\n";
  v1.emplace_back();  // Move khong noexcept -> vector chon copy

  std::vector<NoexceptMove> v2;
  v2.reserve(1);
  v2.emplace_back();
  std::cout << "-- Reallocate v2 --\n";
  v2.emplace_back();  // Move noexcept -> vector chon move
}
```

**Output**

```text
-- Reallocate v1 --
MayThrowMove: copy
-- Reallocate v2 --
NoexceptMove: move
```

---

## Các từ khóa hay hỏi trong phỏng vấn { #interview-keywords }

| Từ khóa | Chuẩn | Vai trò chính & điểm hay bị hỏi bẫy |
| --- | --- | --- |
| `const` | C++98 | Phân biệt **top-level `const`** (`int* const p` — bản thân `p` không đổi) và **low-level `const`** (`const int* p` — đối tượng bị trỏ không đổi qua `p`). Hàm thành viên `const` làm con trỏ `this` có kiểu `const T*`. Xem thêm [`const`](../const.md) |
| `mutable` | C++98 | Cho phép sửa đổi một biến thành viên ngay cả bên trong hàm thành viên `const` (hoặc lambda đánh dấu `mutable` để sửa bản sao bắt theo giá trị). Dùng cho trạng thái logic không đổi như cache, bộ đếm thống kê, hoặc `mutable std::mutex` |
| `explicit` | C++98 / C++11 / C++20 | Chặn chuyển đổi ngầm định (implicit conversion) cho constructor (đặc biệt constructor 1 tham số, hoặc nhiều tham số có giá trị mặc định) và cho toán tử ép kiểu (`explicit operator bool()`, C++11). C++20 bổ sung `explicit(bool_expr)` |
| `constexpr` | C++11 | Cho phép tính toán **tại thời điểm biên dịch** nếu đối số là hằng, nhưng hàm `constexpr` vẫn có thể gọi ở runtime. Biến `constexpr` ngầm định là `const`. Xem thêm [Template & `constexpr`](./templates.md) |
| `consteval` | C++20 | *Immediate function*: **bắt buộc** mọi lời gọi đều phải đánh giá tại thời điểm biên dịch; gọi với đối số runtime sẽ báo lỗi biên dịch |
| `constinit` | C++20 | **Bắt buộc** biến tĩnh được khởi tạo hằng (tránh Static Initialization Order Fiasco), nhưng biến **không** bị `const` |
| `static` / `inline` | C++98 / C++17 | Xem hai mục [ODR & `inline`](#odr-and-inline) và [Linkage](#linkage) ở trên |

**Ví dụ (`explicit` và `mutable`)**

```cpp
#include <cmath>
#include <iostream>

class Point {
 public:
  explicit Point(double x, double y = 0.0) : x_(x), y_(y) {}

  double norm() const {
    if (!cached_) {
      cached_norm_ = std::hypot(x_, y_);
      cached_ = true;
    }
    return cached_norm_;
  }

 private:
  double x_;
  double y_;
  mutable bool cached_ = false;
  mutable double cached_norm_ = 0.0;
};

void print_norm(const Point& p) { std::cout << p.norm() << '\n'; }

int main() {
  // print_norm(3.0);  // Loi bien dich vi constructor la explicit
  Point p(3.0, 4.0);
  print_norm(p);
}
```

**Output**

```text
5
```

---

## Quá trình biên dịch, Name Mangling & `extern "C"` { #compilation-and-linking }

### 4 giai đoạn từ mã nguồn đến file thực thi

1.  **Preprocessing (Tiền xử lý)**: Xử lý chỉ thị `#include` (dán nội dung header), `#define` (thay macro), `#ifdef`/`#endif` (biên dịch có điều kiện). Đầu ra là một **Translation Unit (TU)** duy nhất (xem bằng `g++ -E`).
2.  **Compilation (Biên dịch)**: Phân tích cú pháp (AST), kiểm tra kiểu, khởi tạo template, tối ưu hóa (IR) và sinh mã hợp ngữ (assembly `.s`, xem bằng `g++ -S`).
3.  **Assembly (Hợp dịch)**: Chuyển mã hợp ngữ thành mã máy dạng **Object File** (`.o` trên Linux/macOS, `.obj` trên Windows, tạo bằng `g++ -c`), chứa bảng symbol (symbol table) gồm các symbol đã định nghĩa và chưa định nghĩa (undefined).
4.  **Linking (Liên kết)**: Linker gom các object file và thư viện, ghép nối (resolve) mọi symbol tham chiếu với đúng định nghĩa, gán địa chỉ và tạo file thực thi hoặc thư viện.

| Loại liên kết | Đặc điểm chính |
| --- | --- |
| **Static Linking** (`.a` / `.lib`) | Sao chép mã thư viện trực tiếp vào file thực thi. File lớn hơn, không phụ thuộc thư viện ngoài lúc chạy, có thể tối ưu xuyên ranh giới (LTO) |
| **Dynamic Linking** (`.so` / `.dll` / `.dylib`) | Nạp thư viện vào bộ nhớ khi chạy (hoặc qua `dlopen`). Chia sẻ bộ nhớ giữa nhiều tiến trình, cập nhật thư viện không cần biên dịch lại ứng dụng, nhưng phụ thuộc phiên bản ABI |

### Name Mangling & `extern "C"`

C++ hỗ trợ function overloading, namespace và hàm thành viên của lớp — tức nhiều hàm khác nhau có thể mang cùng tên `add`. Vì trình liên kết hoạt động dựa trên tên symbol phẳng (flat symbol names), trình biên dịch C++ phải thực hiện **Name Mangling** (mã hóa tên hàm kèm namespace, lớp và kiểu tham số thành một chuỗi duy nhất; ví dụ theo Itanium C++ ABI, `int add(int, int)` thành `_Z3addii`, còn `double add(double, double)` thành `_Z3adddd`).

Khi gọi hàm viết bằng C từ C++ (hoặc xuất hàm C++ cho mã C / `dlsym` gọi), tên symbol bị mangle sẽ khiến linker báo `undefined reference`. Từ khóa **`extern "C"`** tắt name mangling và áp dụng quy ước gọi hàm (calling convention) của C.

```cpp
// Mẫu chuẩn cho header dùng chung được ở cả trình biên dịch C và C++:
#ifdef __cplusplus
extern "C" {
#endif

int c_library_add(int a, int b);

#ifdef __cplusplus
}
#endif
```

???+ question "Câu hỏi phỏng vấn: Phân biệt lỗi `undefined reference` và `multiple definition` ở giai đoạn link?"
    -   `undefined reference to 'foo'`: Trình biên dịch đã thấy **khai báo** của `foo` (nên qua được bước compile), nhưng linker không tìm thấy **định nghĩa** của `foo` trong bất kỳ `.o` hoặc thư viện nào được link (thường do quên thêm file `.cpp`/thư viện `-l...`, thiếu `extern "C"` khi link với mã C, hoặc định nghĩa template đặt trong `.cpp` thay vì header).
    -   `multiple definition of 'foo'`: Vi phạm ODR — có từ 2 TU trở lên cùng định nghĩa một hàm/biến không phải `inline` (thường do đặt định nghĩa hàm/biến non-inline trực tiếp trong file header mà quên từ khóa `inline` hoặc `static`).

---

## Tài liệu tham khảo { #references }

-   [Undefined behavior — cppreference.com](https://en.cppreference.com/w/cpp/language/ub)
-   [`std::bit_cast` — cppreference.com](https://en.cppreference.com/w/cpp/numeric/bit_cast)
-   [Definitions and ODR — cppreference.com](https://en.cppreference.com/w/cpp/language/definition)
-   [Storage class specifiers & Linkage — cppreference.com](https://en.cppreference.com/w/cpp/language/storage_duration)
-   [Exceptions & `noexcept` specifier — cppreference.com](https://en.cppreference.com/w/cpp/language/noexcept_spec)
-   [Language linkage (`extern "C"`) — cppreference.com](https://en.cppreference.com/w/cpp/language/language_linkage)
-   [C++ Core Guidelines — isocpp.github.io](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
