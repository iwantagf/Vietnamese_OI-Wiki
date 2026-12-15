Hiểu cách STL (Standard Template Library) được cài đặt bên trong giúp bạn chọn đúng cấu trúc dữ liệu, tránh lỗi treo/hỏng bộ nhớ do iterator invalidation và trả lời chắc chắn các câu hỏi tối ưu hiệu năng trong phỏng vấn Software Engineer. Xem thêm tổng quan thư viện chuẩn tại [Thư viện chuẩn](../csl/index.md).

## Cấu trúc nội bộ các container STL { #container-internals }

Chuẩn C++ quy định **độ phức tạp** và **quy tắc vô hiệu hóa iterator** thay vì ép buộc đúng một cấu trúc dữ liệu duy nhất, nhưng cả ba cài đặt phổ biến (`libstdc++` của GCC, `libc++` của LLVM, MSVC STL) đều hội tụ về các cấu trúc kinh điển sau:

| Container | Cấu trúc nội bộ phổ biến | Đặc điểm bộ nhớ & Cache |
| --- | --- | --- |
| `std::vector` | Mảng động liên tiếp (3 con trỏ: `begin`, `end`, `end_cap`) | Cache-friendly tốt nhất; cấp phát lại theo cấp số nhân |
| `std::deque` | Mảng các con trỏ tới các khối nhớ cố định (map of fixed-size chunks) | Không liên tiếp hoàn toàn; mở rộng hai đầu không cần copy toàn bộ |
| `std::list` | Danh sách liên kết đôi (doubly-linked list) | Mỗi nút cấp phát rời trên heap (+2 con trỏ `prev`/`next`), cache kém |
| `std::forward_list` | Danh sách liên kết đơn (C++11) | Nhẹ hơn `list` (+1 con trỏ `next`), không có `size()` |
| `std::map` / `std::set` | Cây đỏ-đen (Red-Black Tree — cây tìm kiếm nhị phân tự cân bằng) | Mỗi nút riêng trên heap (parent, left, right, color + data) |
| `std::unordered_map` / `set` | Bảng băm dùng **separate chaining** (mảng bucket + danh sách liên kết nút) | Chuẩn yêu cầu pointer/reference stability khi rehash nên các STL đều dùng node-based chaining |
| `std::priority_queue` | Container adapter (mặc định bọc `std::vector`) chạy binary heap | Liên tiếp trên bộ nhớ nhờ `vector` |

!!! note "Tại sao `std::unordered_map` không dùng open addressing?"
    Chuẩn C++ quy định tham chiếu và con trỏ tới phần tử trong `std::unordered_map` **không bị vô hiệu hóa khi rehash**, đồng thời có giao diện bucket (`bucket_count()`, `begin(n)`). Vì phần tử phải giữ nguyên địa chỉ bộ nhớ dù bảng băm đổi kích thước, các cài đặt STL chuẩn buộc phải cấp phát từng nút riêng lẻ (node-based separate chaining). Đó là lý do các thư viện hiệu năng cao như `absl::flat_hash_map` (open addressing + SIMD) thường nhanh hơn đáng kể so với `std::unordered_map`.

## Bảng độ phức tạp các thao tác { #complexity-table }

| Container | Truy cập ngẫu nhiên | Chèn/Xóa đầu | Chèn/Xóa cuối | Chèn/Xóa giữa (đã có iterator) | Tìm kiếm theo giá trị/khóa |
| --- | --- | --- | --- | --- | --- |
| `std::vector` | $O(1)$ | $O(n)$ | $O(1)$ amortized | $O(n)$ | $O(n)$ (hoặc $O(\log n)$ nếu đã sort) |
| `std::deque` | $O(1)$ | $O(1)$ | $O(1)$ | $O(n)$ | $O(n)$ |
| `std::list` | $O(n)$ | $O(1)$ | $O(1)$ | $O(1)$ | $O(n)$ |
| `std::map` / `set` | Không hỗ trợ | $O(\log n)$ | $O(\log n)$ | $O(1)$ amortized (có hint đúng) / $O(\log n)$ | $O(\log n)$ |
| `std::unordered_map` / `set` | Không hỗ trợ | — | — | Trung bình $O(1)$, xấu nhất $O(n)$ | Trung bình $O(1)$, xấu nhất $O(n)$ |

## Iterator invalidation { #iterator-invalidation }

**Iterator invalidation** xảy ra khi một thao tác sửa đổi container làm cho iterator, con trỏ hoặc tham chiếu đang trỏ tới phần tử bên trong trở nên không hợp lệ. Dereference iterator đã vô hiệu là **undefined behavior (UB)**.

| Container | Chèn phần tử | Xóa phần tử |
| --- | --- | --- |
| `std::vector` | Nếu reallocate: **tất cả** iterator/ref/ptr bị vô hiệu. Nếu không: từ điểm chèn về cuối bị vô hiệu | Từ điểm xóa về cuối (kể cả `end()`) bị vô hiệu |
| `std::deque` | Chèn đầu/cuối: vô hiệu **tất cả iterator**, nhưng **giữ nguyên** ref/ptr. Chèn giữa: vô hiệu tất cả | Xóa đầu/cuối: vô hiệu iterator tới phần tử bị xóa (và `end()`). Xóa giữa: vô hiệu tất cả |
| `std::list` | Không vô hiệu hóa gì | Chỉ vô hiệu iterator/ref/ptr của phần tử bị xóa |
| `std::map` / `std::set` | Không vô hiệu hóa gì | Chỉ vô hiệu iterator/ref/ptr của phần tử bị xóa |
| `std::unordered_map` / `set` | Nếu **rehash**: vô hiệu **tất cả iterator**, nhưng **giữ nguyên** ref/ptr tới phần tử. Không rehash: không vô hiệu gì | Chỉ vô hiệu iterator/ref/ptr của phần tử bị xóa |

**Ví dụ: Xóa phần tử trong khi duyệt an toàn**

```cpp
#include <iostream>
#include <vector>

int main() {
  std::vector<int> v = {1, 2, 3, 4, 5, 6};

  // Cách an toàn chuẩn C++11+: nhận lại iterator kế tiếp từ erase()
  for (auto it = v.begin(); it != v.end();) {
    if (*it % 2 == 0) {
      it = v.erase(it);  // SAI nếu viết: v.erase(it); ++it; (UB!)
    } else {
      ++it;
    }
  }

  // Từ C++20: gọn và tối ưu O(n) (dùng erase-remove idiom bên dưới)
  std::erase_if(v, [](int x) { return x > 3; });

  for (int x : v) std::cout << x << ' ';
  std::cout << '\n';
}
```

**Output**

```text
1 3 
```

!!! warning "Lỗi thường gặp: Dùng tham chiếu vào phần tử `vector` rồi `push_back`"
    ```cpp
    std::vector<int> v = {1, 2};
    v.push_back(v[0]);  // Có thể gây UB nếu vector reallocate trong lúc đọc v[0]!
    ```
    (Lưu ý: nhiều cài đặt STL hiện đại xử lý riêng trường hợp `v.push_back(v[0])`, nhưng nói chung việc giữ `int& ref = v[0];` rồi gọi `v.push_back(...)` sẽ tạo ra **dangling reference** ngay khi `vector` tăng `capacity`.)

## `reserve` và `resize` trên `std::vector` { #reserve-vs-resize }

```cpp
// Header: <vector>
void reserve(size_type new_cap);            // Chỉ tăng capacity, KHÔNG đổi size
void resize(size_type count);               // Đổi size (khởi tạo hoặc hủy phần tử)
void shrink_to_fit();                       // Yêu cầu (không bắt buộc) giảm capacity về size (C++11)
```

`std::vector` duy trì hai đại lượng: `size()` (số phần tử thực sự đã được khởi tạo) và `capacity()` (số phần tử vùng nhớ hiện tại chứa được trước khi phải cấp phát lại).

-   `reserve(n)`: Nếu `n > capacity()`, cấp phát vùng nhớ mới đủ chứa ít nhất `n` phần tử, di chuyển/sao chép các phần tử cũ sang, giữ nguyên `size()`. Không làm gì nếu `n <= capacity()`.
-   `resize(n)`: Thay đổi `size()` thành `n`. Nếu `n > size()`, tạo thêm phần tử mới (default-initialized hoặc theo giá trị truyền vào). Nếu `n < size()`, gọi destructor cho các phần tử dư nhưng **không giảm `capacity()`**.
-   **Hệ số tăng trưởng (growth factor)**: Implementation-defined — `libstdc++` và `libc++` nhân **2x**, MSVC nhân **1.5x** (giúp có khả năng tái sử dụng vùng nhớ cũ đã giải phóng tốt hơn). Nhờ tăng theo cấp số nhân, tổng chi phí cho $N$ lần `push_back` là $O(N)$, tức **amortized $O(1)$**.

**Ví dụ: Ảnh hưởng của `noexcept` khi `vector` reallocate**

```cpp
#include <iostream>
#include <vector>

struct CopyOnlyMove {
  CopyOnlyMove() = default;
  CopyOnlyMove(const CopyOnlyMove&) { std::cout << "copy\n"; }
  CopyOnlyMove(CopyOnlyMove&&) { std::cout << "move (no noexcept)\n"; }  // thiếu noexcept
};

struct NoexceptMove {
  NoexceptMove() = default;
  NoexceptMove(const NoexceptMove&) { std::cout << "copy\n"; }
  NoexceptMove(NoexceptMove&&) noexcept { std::cout << "move (noexcept)\n"; }
};

int main() {
  std::cout << "-- Without noexcept --\n";
  std::vector<CopyOnlyMove> a;
  a.reserve(1);
  a.emplace_back();
  a.emplace_back();  // reallocate -> gọi copy để đảm bảo strong exception safety!

  std::cout << "-- With noexcept --\n";
  std::vector<NoexceptMove> b;
  b.reserve(1);
  b.emplace_back();
  b.emplace_back();  // reallocate -> gọi move!
}
```

**Output**

```text
-- Without noexcept --
copy
-- With noexcept --
move (noexcept)
```

???+ question "Câu hỏi phỏng vấn: Làm thế nào giải phóng hoàn toàn bộ nhớ của `std::vector`?"
    Gọi `v.clear()` chỉ đặt `size()` về 0 chứ **không** giải phóng bộ nhớ (`capacity()` giữ nguyên). Để thu hồi bộ nhớ, gọi `v.shrink_to_fit()` (từ C++11, là non-binding request nhưng các STL lớn đều thực hiện), hoặc dùng idiom kinh điển `std::vector<T>().swap(v);`.

## `emplace` và `push` / `insert` { #emplace-vs-push }

```cpp
// Từ: C++11 (emplace_back / emplace), C++17 (try_emplace)
template <class... Args>
reference emplace_back(Args&&... args);  // trả về reference từ C++17 (void ở C++11/14)
```

-   `push_back(val)` nhận một đối tượng kiểu `T` đã được tạo sẵn rồi **copy** hoặc **move** nó vào vùng nhớ của container.
-   `emplace_back(args...)` chuyển tiếp trực tiếp các đối số bằng perfect forwarding để gọi **placement `new`** xây dựng `T` ngay tại chỗ (in-place) bên trong container, tránh tạo đối tượng tạm.

**Ví dụ**

```cpp
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct User {
  int id;
  std::string name;
  User(int i, std::string n) : id(i), name(std::move(n)) {
    std::cout << "ctor " << id << '\n';
  }
  User(const User& o) : id(o.id), name(o.name) { std::cout << "copy " << id << '\n'; }
  User(User&& o) noexcept : id(o.id), name(std::move(o.name)) {
    std::cout << "move " << id << '\n';
  }
};

int main() {
  std::vector<User> v;
  v.reserve(4);
  std::cout << "push_back:\n";
  v.push_back(User(1, "An"));  // tạo tạm + move
  std::cout << "emplace_back:\n";
  v.emplace_back(2, "Binh");   // tạo trực tiếp tại chỗ

  std::map<int, std::string> m;
  std::string s = "hello";
  m.try_emplace(1, s);          // chèn thành công
  m.try_emplace(1, std::move(s));  // khóa 1 đã tồn tại -> KHÔNG move từ s!
  std::cout << "s after duplicate try_emplace: " << s << '\n';
}
```

**Output**

```text
push_back:
ctor 1
move 1
emplace_back:
ctor 2
s after duplicate try_emplace: hello
```

???+ question "Câu hỏi phỏng vấn: `emplace` có luôn nhanh hơn `push` / `insert` không?"
    Không hẳn:
    1.  Nếu bạn đã có sẵn một biến `T x;` cần chèn vào `vector`, `v.emplace_back(x)` vẫn phải gọi copy constructor giống hệt `v.push_back(x)`.
    2.  Với `std::map` / `std::unordered_map`, `m.emplace(key, val)` vẫn có thể phải cấp phát nút (và move `val`) **trước** khi phát hiện khóa đã tồn tại rồi mới hủy nút đó. Từ C++17, hãy dùng `m.try_emplace(key, args...)` — đảm bảo không tạo value và không move khỏi đối số nếu khóa đã tồn tại.
    3.  `emplace_back` có thể gọi cả `explicit` constructor, đôi khi che giấu lỗi logic (ví dụ `std::vector<std::vector<int>> v; v.emplace_back(100);` tạo vector 100 phần tử trong khi `push_back(100)` báo lỗi biên dịch).

## `std::map` và `std::unordered_map` { #map-vs-unordered-map }

| Tiêu chí | `std::map` | `std::unordered_map` |
| --- | --- | --- |
| Cấu trúc bên dưới | Red-Black Tree | Hash table (separate chaining) |
| Thứ tự duyệt | Tăng dần theo khóa (`Compare`) | Không có thứ tự |
| Tra cứu / Chèn / Xóa | Luôn $O(\log n)$ worst-case | Trung bình $O(1)$, xấu nhất $O(n)$ (hash collision) |
| Truy vấn theo khoảng (`lower_bound`, range query) | Có ($O(\log n)$) | Không |
| Yêu cầu lên kiểu khóa `K` | Toán tử so sánh `<` (strict weak ordering) | Hàm băm `std::hash<K>` và `operator==` |
| Bộ nhớ phụ | ~3 con trỏ + màu mỗi nút | Mảng bucket + 1 con trỏ `next` (+ cached hash) mỗi nút |
| Rủi ro hiệu năng | Tốc độ ổn định, nhưng mỗi bước nhảy con trỏ gây cache miss | Rehash đột ngột gây latency spike; dễ bị HashDoS nếu khóa do user nhập |

**Khi nào chọn cái nào trong phỏng vấn thiết kế hệ thống?**

-   Chọn `std::unordered_map` khi chỉ cần tra cứu điểm (`find`/`[]`), tập khóa lớn và phân bố hàm băm tốt; gọi `reserve(expected_size)` trước để tránh rehash giữa chừng.
-   Chọn `std::map` khi cần dữ liệu có thứ tự, cần tìm phần tử gần nhất (`lower_bound`/`upper_bound`), cần đảm bảo worst-case latency $O(\log n)$ (tránh hash collision tấn công), hoặc khi khóa là kiểu phức tạp khó viết hàm băm tốt.

## Custom comparator và custom hash { #custom-hash-comparator }

Khi dùng kiểu tự định nghĩa (như `struct Point`) làm khóa:

-   Với `std::map` / `std::set`: comparator phải thỏa **Strict Weak Ordering** (tính phản xạ ngược: `comp(a, a) == false`; bất đối xứng: nếu `comp(a, b)` thì `!comp(b, a)`; bắc cầu). Viết `<=` thay vì `<` sẽ gây **undefined behavior** (thường vòng lặp vô hạn hoặc crash trong cây đỏ-đen).
-   Với `std::unordered_map` / `std::unordered_set`: cần cung cấp hàm băm `Hash` và phép so sánh bằng `operator==` (hoặc `KeyEqual`). Hai khóa bằng nhau (`a == b`) **bắt buộc** phải có cùng giá trị băm (`hash(a) == hash(b)`).

**Ví dụ: Dùng `struct Point` làm khóa cho `std::unordered_map` và heterogeneous lookup (C++14)**

```cpp
#include <cstddef>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <string_view>
#include <unordered_map>

struct Point {
  int x;
  int y;
  bool operator==(const Point& o) const = default;  // C++20
};

struct PointHash {
  std::size_t operator()(const Point& p) const noexcept {
    std::size_t h1 = std::hash<int>{}(p.x);
    std::size_t h2 = std::hash<int>{}(p.y);
    return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));  // kiểu boost::hash_combine
  }
};

int main() {
  std::unordered_map<Point, std::string, PointHash> grid;
  grid[{1, 2}] = "treasure";
  std::cout << grid[{1, 2}] << '\n';

  // Heterogeneous lookup với std::less<> (transparent comparator, C++14):
  // tìm kiếm bằng string_view mà KHÔNG cấp phát std::string tạm!
  std::map<std::string, int, std::less<>> scores = {{"alice", 95}, {"bob", 88}};
  std::string_view key = "alice";
  if (auto it = scores.find(key); it != scores.end()) {
    std::cout << it->first << ": " << it->second << '\n';
  }
}
```

**Output**

```text
treasure
alice: 95
```

!!! tip "Heterogeneous lookup cho `std::unordered_map` (C++20)"
    Từ C++20, `std::unordered_map` cũng hỗ trợ heterogeneous lookup nếu cả `Hash` và `KeyEqual` đều định nghĩa `using is_transparent = void;`. Đây là kỹ thuật hay được hỏi trong vòng tối ưu hiệu năng để loại bỏ cấp phát `std::string` tạm khi tra cứu bằng `const char*` hoặc `std::string_view`.

## `std::string` và Small String Optimization (SSO) { #string-sso }

```cpp
// Header: <string>
// Lưu chuỗi ngắn trực tiếp trên stack (bên trong chính đối tượng std::string)
```

**SSO (Small String Optimization)** là kỹ thuật tối ưu của các thư viện chuẩn: với các chuỗi ngắn (độ dài nhỏ hơn một ngưỡng nhất định), `std::string` lưu ký tự trực tiếp vào một buffer nội bộ đặt trên chính đối tượng (thường dùng `union` chung vùng nhớ với con trỏ heap và `capacity`), nhờ đó **không gọi `new`/heap allocation** và tăng tối đa cache locality.

**Ngưỡng SSO (implementation-defined, trên kiến trúc 64-bit)**

| Thư viện chuẩn | `sizeof(std::string)` | Độ dài tối đa dùng SSO (không tính `'\0'`) |
| --- | --- | --- |
| `libstdc++` (GCC ≥ 5, C++11 ABI) | 32 byte | 15 ký tự |
| `libc++` (Clang/LLVM) | 24 byte | 22 ký tự |
| MSVC STL | 32 byte | 15 ký tự |

???+ question "Câu hỏi phỏng vấn: Vì sao C++11 loại bỏ Copy-on-Write (COW) cho `std::string`?"
    Trước C++11, `libstdc++` dùng kỹ thuật Copy-on-Write (nhiều `std::string` chia sẻ chung buffer trên heap và chỉ copy khi ghi). Tuy nhiên, chuẩn C++11 **cấm thực tế COW** vì hai lý do:
    1.  **Đa luồng**: Reference count dùng chung đòi hỏi thao tác atomic tốn kém ngay cả khi chỉ đọc/copy chuỗi.
    2.  **Quy tắc iterator/reference invalidation**: Chuẩn C++11 quy định `s[0]` không được vô hiệu hóa iterator/reference đang tồn tại; COW buộc phải copy vùng nhớ khi gọi `operator[]` non-const nên vi phạm quy tắc này.
    
    SSO + move semantics giải quyết bài toán hiệu năng sạch sẽ và an toàn luồng hơn hẳn COW.

## `std::string_view` { #string-view }

```cpp
// Header: <string_view>   ·   Từ: C++17
class basic_string_view {
  const CharT* data_;
  std::size_t size_;
};
```

`std::string_view` là một **khung nhìn không sở hữu** (non-owning view) gồm đúng 2 trường: con trỏ `const char*` và độ dài `size_t` (16 byte trên 64-bit). Nó cho phép đọc chuỗi từ `std::string`, chuỗi literal `const char*`, hoặc mảng ký tự mà **không copy hay cấp phát heap**, đồng thời thao tác `substr()` chạy trong **$O(1)$** (chỉ dịch con trỏ và giảm độ dài).

**Ví dụ**

```cpp
#include <iostream>
#include <string>
#include <string_view>

// Truyền string_view theo giá trị (pass-by-value), không cần const&
void print_prefix(std::string_view sv, std::size_t n) {
  std::cout << sv.substr(0, n) << '\n';  // O(1), không cấp phát bộ nhớ
}

int main() {
  std::string s = "SoftwareEngineer";
  print_prefix(s, 8);          // từ std::string
  print_prefix("Interview", 5); // từ string literal, không tạo std::string tạm
}
```

**Output**

```text
Software
Inter
```

!!! warning "Hai cạm bẫy kinh điển của `std::string_view`"
    1.  **Dangling view (UB)**: `std::string_view` không kéo dài vòng đời dữ liệu nó trỏ tới. Viết `std::string_view sv = std::string("temp");` là **UB ngay lập tức** vì chuỗi tạm bị hủy cuối dòng!
    2.  **Không đảm bảo kết thúc bằng `'\0'`**: Sau khi gọi `sv.substr(0, 4)` hoặc `sv.remove_suffix(2)`, `sv.data()` **không** có ký tự null ở vị trí `sv.size()`. Do đó **không bao giờ** truyền trực tiếp `sv.data()` cho các hàm C như `printf("%s", ...)` hay `fopen(...)`.

## `std::optional` và `std::variant` { #optional-variant }

```cpp
// Header: <optional>, <variant>   ·   Từ: C++17
std::optional<T> opt;            // Có giá trị T hoặc rỗng (std::nullopt)
std::variant<T1, T2, ...> var;   // Type-safe union (tagged union)
```

Cả hai đều là kiểu giá trị cấp phát **trực tiếp trên stack** (không cấp phát heap), giúp biểu diễn trạng thái rõ ràng ngay trong hệ thống kiểu thay vì dùng con trỏ `nullptr`, mã lỗi magic (`-1`), hay `union` kiểu C không an toàn.

-   **`std::optional<T>`**: Gồm vùng nhớ căn chỉnh đủ chứa `T` + 1 cờ `bool`. Dùng làm kiểu trả về cho hàm có thể thất bại (như `find_user()`). Truy cập an toàn bằng `has_value()`, `value_or(default_val)`, hoặc `value()` (ném `std::bad_optional_access` nếu rỗng); chú ý `*opt` không kiểm tra rỗng (UB nếu rỗng).
-   **`std::variant<Types...>`**: Lưu đúng **một** giá trị thuộc một trong các kiểu liệt kê (kích thước bằng `max(sizeof(Types)...)` + trường index đánh dấu kiểu hiện tại). Truy cập bằng `std::get<T>(v)` (ném `std::bad_variant_access` nếu sai kiểu), `std::get_if<T>(&v)` (trả về con trỏ hoặc `nullptr`), hoặc `std::visit` để duyệt đủ mọi nhánh tại compile-time.

**Ví dụ**

```cpp
#include <iostream>
#include <optional>
#include <string>
#include <variant>

std::optional<int> parse_positive(std::string_view s) {
  if (s.empty()) return std::nullopt;
  int val = 0;
  for (char c : s) {
    if (c < '0' || c > '9') return std::nullopt;
    val = val * 10 + (c - '0');
  }
  return val;
}

template <class... Ts>
struct Overloaded : Ts... {
  using Ts::operator()...;
};

int main() {
  std::cout << parse_positive("42").value_or(-1) << '\n';
  std::cout << parse_positive("abc").value_or(-1) << '\n';

  std::variant<int, double, std::string> v = "hello";
  std::visit(Overloaded{
                 [](int i) { std::cout << "int: " << i << '\n'; },
                 [](double d) { std::cout << "double: " << d << '\n'; },
                 [](const std::string& s) { std::cout << "string: " << s << '\n'; },
             },
             v);
}
```

**Output**

```text
42
-1
string: hello
```

!!! note "Các chi tiết phỏng vấn hay hỏi về `std::variant`"
    -   `std::variant` luôn mặc định khởi tạo theo **kiểu đầu tiên** trong danh sách. Nếu kiểu đầu tiên không có default constructor, đặt `std::monostate` làm kiểu đầu tiên (`std::variant<std::monostate, NonDefault>`).
    -   `std::variant` có thể rơi vào trạng thái hiếm gặp **`valueless_by_exception()`** nếu phép gán đổi kiểu ném ngoại lệ sau khi giá trị cũ đã bị hủy.
    -   Khác với `std::any` (dùng type erasure và có thể cấp phát heap cho đối tượng lớn), `std::variant` biết trước tập kiểu tại compile-time nên không bao giờ cấp phát heap.

## Tài liệu tham khảo { #references }

-   [Containers library — cppreference.com](https://en.cppreference.com/w/cpp/container)
-   [`std::vector` — cppreference.com](https://en.cppreference.com/w/cpp/container/vector)
-   [`std::unordered_map` — cppreference.com](https://en.cppreference.com/w/cpp/container/unordered_map)
-   [`std::basic_string_view` — cppreference.com](https://en.cppreference.com/w/cpp/string/basic_string_view)
-   [`std::optional` — cppreference.com](https://en.cppreference.com/w/cpp/utility/optional)
-   [`std::variant` — cppreference.com](https://en.cppreference.com/w/cpp/utility/variant)
