Quản lý bộ nhớ là chủ đề cốt lõi nhất trong phỏng vấn C++ cho vị trí Software Engineer. Khác với các ngôn ngữ có Garbage Collector (Java, Go, Python), C++ trao quyền kiểm soát trực tiếp vòng đời đối tượng và vùng nhớ cho lập trình viên, đồng thời cung cấp các cơ chế zero-overhead như RAII và smart pointer để quản lý tài nguyên an toàn.

## Phân vùng bộ nhớ (Memory Layout) { #memory-layout }

Một tiến trình C++ khi thực thi thường được hệ điều hành tổ chức thành các phân vùng bộ nhớ logic sau (từ địa chỉ thấp lên cao trên kiến trúc phổ biến như x86-64 Linux):

-   **Text (Code) segment**: chứa mã máy đã biên dịch của chương trình, thường chỉ đọc (read-only) và có thể chia sẻ giữa các tiến trình.
-   **Read-only data (`.rodata`)**: chứa chuỗi hằng (string literal) và hằng số toàn cục (`const`). Ghi vào vùng này gây Segmentation Fault.
-   **Data segment (initialized data)**: chứa biến toàn cục và biến `static` đã được khởi tạo giá trị khác 0.
-   **BSS segment (uninitialized data)**: chứa biến toàn cục và biến `static` chưa khởi tạo hoặc khởi tạo bằng 0 (hệ điều hành cấp phát và điền 0 khi nạp chương trình).
-   **Heap (Free Store)**: vùng cấp phát động (`new`, `malloc`), tăng dần lên phía địa chỉ cao; kích thước lớn nhưng cấp phát/giải phóng chậm hơn stack và dễ bị phân mảnh.
-   **Stack**: chứa stack frame của các lời gọi hàm (biến cục bộ, tham số, địa chỉ trả về), thường giảm dần về phía địa chỉ thấp; hoạt động theo cơ chế LIFO.

**So sánh Stack và Heap**

| Tiêu chí | Stack | Heap (Free Store) |
| --- | --- | --- |
| Cách cấp phát | Tự động theo scope (chỉ dịch chuyển stack pointer) | Thủ công (`new`/`delete`) hoặc qua smart pointer/container |
| Tốc độ | Rất nhanh ($O(1)$, vài chu kỳ CPU) | Chậm hơn (tìm khối trống, cập nhật allocator, có thể lock/syscall) |
| Kích thước | Giới hạn nhỏ (thường 1–8 MB tùy OS) | Lớn (tới giới hạn RAM/virtual memory) |
| Vòng đời | Tự hủy khi ra khỏi scope (LIFO) | Tồn tại cho đến khi giải phóng tường minh |
| Phân mảnh bộ nhớ | Không | Có (fragmentation) |
| Tính cục bộ cache | Rất tốt (dữ liệu nằm liền kề) | Kém hơn (các khối cấp phát rải rác) |
| Đa luồng | Mỗi thread có stack riêng | Dùng chung toàn tiến trình |

**Thời gian lưu trữ (Storage Duration)** trong chuẩn C++:

-   **Automatic**: biến cục bộ thông thường; cấp phát khi vào block, hủy khi ra khỏi block.
-   **Static**: biến toàn cục, biến `static` trong hàm/lớp; tồn tại suốt vòng đời chương trình.
-   **Thread** (`thread_local`, từ C++11): mỗi thread có bản sao riêng; khởi tạo khi thread bắt đầu, hủy khi thread kết thúc.
-   **Dynamic**: tạo bằng `new`/`malloc`, hủy bằng `delete`/`free`.

???+ question "Câu hỏi phỏng vấn: Vì sao cấp phát trên Stack nhanh hơn Heap nhiều lần?"
    Trên Stack, cấp phát và giải phóng chỉ đơn giản là cộng/trừ thanh ghi stack pointer (`rsp`), dữ liệu liên tiếp nên tận dụng tốt CPU cache và không cần đồng bộ giữa các thread. Trên Heap, allocator (`ptmalloc`, `jemalloc`, `tcmalloc`...) phải quản lý danh sách khối trống, xử lý phân mảnh, đồng bộ hóa đa luồng (mutex/thread-local cache) và đôi khi gọi system call (`brk`/`mmap`) để xin thêm trang nhớ từ OS.

## Cấp phát động: `new`/`delete` vs `malloc`/`free` { #new-vs-malloc }

Trong C++, `new` và `delete` là các toán tử ngôn ngữ có nhận thức về kiểu dữ liệu và vòng đời đối tượng, trong khi `malloc` và `free` là các hàm thư viện C (`<cstdlib>`) chỉ thao tác trên vùng nhớ thô.

**Bảng so sánh**

| Tiêu chí | `new` / `delete` | `malloc` / `free` |
| --- | --- | --- |
| Bản chất | Toán tử của C++ | Hàm thư viện C (`<cstdlib>`) |
| Constructor / Destructor | **Có gọi** constructor và destructor | **Không gọi** (chỉ cấp/trả byte thô) |
| Kiểu trả về | Trả về đúng kiểu `T*` (type-safe) | Trả về `void*` (phải ép kiểu trong C++) |
| Kích thước | Tự tính `sizeof(T)` | Phải truyền số byte thủ công |
| Khi hết bộ nhớ | Ném `std::bad_alloc` (trừ bản `std::nothrow`) | Trả về `nullptr` |
| Đổi kích thước vùng nhớ | Không có tương đương `realloc` | Có `realloc` (chỉ an toàn với kiểu trivially copyable) |
| Nạp chồng | Có thể overload `operator new` / `operator delete` | Không thể overload |

**`placement new` và `std::construct_at` (C++20)**

`placement new` (header `<new>`) dựng một đối tượng trên một vùng nhớ **đã được cấp phát sẵn** mà không cấp phát thêm từ heap. Kỹ thuật này được dùng trong cài đặt `std::vector`, memory pool, và custom allocator. Khi dùng `placement new`, bạn **không** được gọi `delete` mà phải gọi tường minh destructor `p->~T()`. Từ C++20, có thể dùng `std::construct_at` và `std::destroy_at` trong `<memory>`.

**Ví dụ**

```cpp
#include <cstddef>
#include <iostream>
#include <memory>
#include <new>
#include <string>

struct Item {
  std::string name;
  explicit Item(std::string n) : name(std::move(n)) {
    std::cout << "Construct " << name << '\n';
  }
  ~Item() { std::cout << "Destroy " << name << '\n'; }
};

int main() {
  // Vùng đệm trên stack đủ kích thước và đúng alignment cho Item
  alignas(Item) std::byte buffer[sizeof(Item)];

  // Dựng đối tượng trực tiếp trên buffer bằng placement new
  Item* p = new (buffer) Item("Widget");
  std::cout << "Name: " << p->name << '\n';
  p->~Item();  // Bắt buộc gọi destructor tường minh, KHÔNG gọi delete p

  // Cách tương đương từ C++20: std::construct_at / std::destroy_at
  Item* p2 = std::construct_at(reinterpret_cast<Item*>(buffer), "Gadget");
  std::cout << "Name: " << p2->name << '\n';
  std::destroy_at(p2);
}
```

**Output**

```text
Construct Widget
Name: Widget
Destroy Widget
Construct Gadget
Name: Gadget
Destroy Gadget
```

!!! warning "Lỗi thường gặp: Trộn lẫn cặp cấp phát/giải phóng"
    Mọi sự không khớp giữa `new` với `delete[]`, `new[]` với `delete`, hoặc `malloc` với `delete` đều là **Undefined Behavior (UB)**. Với mảng cấp phát bằng `new T[n]`, runtime thường lưu số phần tử `n` ở phần header ẩn trước con trỏ trả về để `delete[]` biết cần gọi bao nhiêu destructor; gọi `delete` đơn lẻ sẽ làm hỏng heap hoặc bỏ sót destructor.

## RAII (Resource Acquisition Is Initialization) { #raii }

RAII là kỹ thuật thiết kế nền tảng của C++: **gắn vòng đời của một tài nguyên (bộ nhớ heap, file descriptor, mutex lock, socket, kết nối DB) vào vòng đời của một đối tượng cục bộ**.

-   **Constructor**: chiếm giữ (acquire) tài nguyên hoặc ném ngoại lệ nếu thất bại.
-   **Destructor**: giải phóng (release) tài nguyên.

Khi thực thi rời khỏi scope — dù là thoát bình thường (`return`) hay do **stack unwinding** khi có ngoại lệ được ném ra — C++ đảm bảo destructor của mọi đối tượng đã được khởi tạo hoàn chỉnh trên stack sẽ được gọi theo thứ tự ngược lại.

**Ví dụ**

```cpp
#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <utility>

class ScopedFile {
 public:
  ScopedFile(const char* path, const char* mode)
      : fp_(std::fopen(path, mode)) {
    if (!fp_) {
      throw std::runtime_error("Khong mo duoc file");
    }
  }

  ~ScopedFile() {
    if (fp_) {
      std::fclose(fp_);
      std::cout << "Da dong file an toan\n";
    }
  }

  // Không cho sao chép để tránh đóng cùng một FILE* hai lần
  ScopedFile(const ScopedFile&) = delete;
  ScopedFile& operator=(const ScopedFile&) = delete;

  // Cho phép di chuyển quyền sở hữu
  ScopedFile(ScopedFile&& other) noexcept
      : fp_(std::exchange(other.fp_, nullptr)) {}

  ScopedFile& operator=(ScopedFile&& other) noexcept {
    if (this != &other) {
      if (fp_) std::fclose(fp_);
      fp_ = std::exchange(other.fp_, nullptr);
    }
    return *this;
  }

  std::FILE* get() const noexcept { return fp_; }

 private:
  std::FILE* fp_;
};

int main() {
  try {
    ScopedFile f("/dev/null", "w");
    std::fputs("hello", f.get());
    throw std::runtime_error("Loi gia lap giua chung");
  } catch (const std::exception& e) {
    std::cout << "Bat ngoai le: " << e.what() << '\n';
  }
}
```

**Output**

```text
Da dong file an toan
Bat ngoai le: Loi gia lap giua chung
```

???+ question "Câu hỏi phỏng vấn: Vì sao C++ không có từ khóa `finally` như Java hay Python?"
    C++ dùng RAII thay cho `try ... finally`. Thay vì buộc người gọi ở mọi nơi phải nhớ viết khối `finally` để dọn tài nguyên, trách nhiệm giải phóng được đóng gói một lần duy nhất vào destructor của lớp quản lý tài nguyên (như `std::unique_ptr`, `std::lock_guard`, `std::fstream`). Cách này ít lặp code, không thể quên dọn và mở rộng tự nhiên cho các đối tượng chứa nhiều tài nguyên.

## `std::unique_ptr` { #unique-ptr }

```cpp
// Header: <memory>   ·   Từ: C++11
template <class T, class Deleter = std::default_delete<T>>
class unique_ptr;

template <class T, class Deleter>
class unique_ptr<T[], Deleter>;
```

`std::unique_ptr` là smart pointer biểu diễn **quyền sở hữu độc quyền (exclusive ownership)** đối với một đối tượng cấp phát động. Tại mọi thời điểm, chỉ có duy nhất một `unique_ptr` sở hữu tài nguyên; nó **không thể sao chép** nhưng **có thể di chuyển** (`std::move`), xem thêm [Move Semantics](./special-members.md#std-move).

**Hàm thành viên chính**

| Thành viên | Mô tả |
| --- | --- |
| `get()` | Trả về con trỏ thô đang quản lý (không chuyển quyền sở hữu) |
| `release()` | Từ bỏ quyền sở hữu và trả về con trỏ thô (đặt nội bộ về `nullptr`, không gọi deleter) |
| `reset(ptr = nullptr)` | Hủy đối tượng hiện tại (nếu có) và tiếp nhận `ptr` mới |
| `swap(other)` | Hoán đổi con trỏ và deleter với `unique_ptr` khác |
| `operator*` / `operator->` | Truy cập đối tượng được quản lý |
| `operator bool` | Kiểm tra xem con trỏ có khác `nullptr` hay không |
| `get_deleter()` | Trả về tham chiếu tới deleter |

**`std::make_unique` (C++14)**

Luôn ưu tiên `std::make_unique<T>(args...)` thay vì `std::unique_ptr<T>(new T(args...))` vì hai lý do:

1.  Tránh viết lặp tên kiểu `T`.
2.  **An toàn ngoại lệ (exception safety)**: trước C++17, trong lời gọi `f(std::unique_ptr<A>(new A), std::unique_ptr<B>(new B))`, trình biên dịch được phép đánh giá `new A`, rồi `new B` trước khi dựng `unique_ptr<A>`; nếu `new B` ném ngoại lệ, vùng nhớ của `A` bị rò rỉ. `std::make_unique` loại bỏ hoàn toàn nguy cơ này.

**Ví dụ**

```cpp
#include <cstdio>
#include <iostream>
#include <memory>

struct FileCloser {
  void operator()(std::FILE* fp) const noexcept {
    if (fp) std::fclose(fp);
  }
};

void close_file(std::FILE* fp) {
  if (fp) std::fclose(fp);
}

int main() {
  auto p1 = std::make_unique<int>(42);
  // auto p2 = p1;  // Lỗi biên dịch: copy constructor bị delete
  auto p2 = std::move(p1);  // Chuyển quyền sở hữu

  std::cout << "p1 is null: " << (p1 == nullptr) << '\n';
  std::cout << "*p2 = " << *p2 << '\n';

  // Custom deleter dạng functor rỗng vs con trỏ hàm
  std::unique_ptr<std::FILE, FileCloser> f1(std::fopen("/dev/null", "w"));
  std::unique_ptr<std::FILE, decltype(&close_file)> f2(
      std::fopen("/dev/null", "w"), &close_file);

  std::cout << "sizeof(raw ptr) = " << sizeof(std::FILE*) << '\n';
  std::cout << "sizeof(unique_ptr + empty functor) = " << sizeof(f1) << '\n';
  std::cout << "sizeof(unique_ptr + func ptr) = " << sizeof(f2) << '\n';
}
```

**Output** (trên hệ thống 64-bit)

```text
p1 is null: 1
*p2 = 42
sizeof(raw ptr) = 8
sizeof(unique_ptr + empty functor) = 8
sizeof(unique_ptr + func ptr) = 16
```

**Độ phức tạp / Chi phí**: Với deleter mặc định (`std::default_delete`) hoặc functor rỗng (stateless), kích thước `sizeof(std::unique_ptr<T>) == sizeof(T*)` nhờ tối ưu Empty Base Optimization (EBO) hoặc `[[no_unique_address]]` — **zero overhead** cả về bộ nhớ lẫn thời gian so với con trỏ thô. Ngược lại, dùng con trỏ hàm làm deleter sẽ làm tăng kích thước lên 2 con trỏ.

???+ question "Câu hỏi phỏng vấn: Khi nào truyền `unique_ptr<T>`, `unique_ptr<T>&`, hay `T*`/`T&` vào hàm?"
    Theo C++ Core Guidelines:

    -   Truyền **`T*` hoặc `T&`** nếu hàm chỉ **sử dụng** đối tượng mà không can thiệp quyền sở hữu (phổ biến nhất).
    -   Truyền **`std::unique_ptr<T>` theo giá trị** nếu hàm **nhận luôn quyền sở hữu** (sink).
    -   Truyền **`std::unique_ptr<T>&`** chỉ khi hàm có ý định **thay đổi (reseat)** con trỏ đó (ví dụ gọi `reset()`).
    -   Tránh truyền `const std::unique_ptr<T>&` vì nó ép người gọi phải sở hữu đối tượng bằng `unique_ptr` mà không mang lại lợi ích gì so với `T*`/`const T&`.

## `std::shared_ptr` { #shared-ptr }

```cpp
// Header: <memory>   ·   Từ: C++11
template <class T>
class shared_ptr;
```

`std::shared_ptr` biểu diễn **quyền sở hữu chia sẻ (shared ownership)** thông qua đếm tham chiếu (reference counting). Đối tượng được hủy khi `shared_ptr` cuối cùng sở hữu nó bị hủy hoặc `reset()`.

**Cấu trúc nội bộ**

Một `std::shared_ptr<T>` thường có kích thước bằng **2 con trỏ** (`2 * sizeof(void*)`):

1.  Con trỏ tới đối tượng quản lý (`T*`, gọi là stored pointer).
2.  Con trỏ tới **control block** (cấp phát trên heap), chứa:
    -   `strong_count` (số `shared_ptr` đang sở hữu đối tượng).
    -   `weak_count` (số `weak_ptr` đang quan sát, cộng thêm 1 nếu `strong_count > 0` tùy cài đặt).
    -   Deleter (được lưu kiểu type-erased trong control block, nên deleter không nằm trong kiểu của `shared_ptr<T>`).
    -   Allocator (nếu có).

**`std::make_shared` vs `std::shared_ptr<T>(new T)`**

-   `std::shared_ptr<T>(new T(args...))` thực hiện **2 lần cấp phát heap**: một cho `T`, một cho control block.
-   `std::make_shared<T>(args...)` gộp cả `T` và control block vào **1 lần cấp phát heap duy nhất**, nhanh hơn và tăng tính cục bộ cache.
-   **Đánh đổi (trade-off)**: với `std::make_shared`, khi `strong_count` về 0, destructor của `T` chạy ngay, nhưng **vùng nhớ chứa `T` chưa được trả về OS cho tới khi `weak_count` cũng về 0** (vì `T` và control block nằm chung một khối nhớ). Nếu `T` rất lớn và có `weak_ptr` sống lâu hơn nhiều so với `shared_ptr`, nên cân nhắc dùng `new`. Ngoài ra `make_shared` không hỗ trợ custom deleter.

**Hàm thành viên chính**

| Thành viên | Mô tả |
| --- | --- |
| `get()` | Trả về stored pointer `T*` |
| `use_count()` | Trả về `strong_count` (chỉ mang tính xấp xỉ trong môi trường đa luồng; không dùng để đồng bộ) |
| `reset(...)` | Giảm `strong_count` của đối tượng cũ và tùy chọn nhận đối tượng mới |
| `operator*` / `operator->` | Truy cập đối tượng |
| `owner_before(other)` | So sánh thứ tự theo control block (dùng làm comparator cho `std::map`/`std::set`) |

**Tính an toàn đa luồng (Thread Safety)**

-   **An toàn**: tăng/giảm bộ đếm trong control block dùng phép toán nguyên tử (atomic). Nhiều thread có thể đồng thời sao chép, hủy các **bản sao `shared_ptr` khác nhau** cùng trỏ tới một đối tượng.
-   **Không an toàn**:
    1.  Đọc/ghi đồng thời vào **cùng một biến `shared_ptr`** (ví dụ một thread gọi `p.reset()`, thread khác đọc `p`) là data race. Từ C++20 có `std::atomic<std::shared_ptr<T>>`.
    2.  Truy cập dữ liệu của đối tượng `*p` không tự động thread-safe; vẫn cần mutex hoặc atomic cho dữ liệu bên trong `T`.

**`std::enable_shared_from_this` và Aliasing Constructor**

Nếu một đối tượng đang được quản lý bởi `shared_ptr` cần tạo thêm một `shared_ptr` trỏ tới chính nó (`this`), tuyệt đối không viết `std::shared_ptr<T>(this)` (sẽ tạo control block thứ hai và gây **double free**). Thay vào đó, cho lớp kế thừa `public std::enable_shared_from_this<T>` và gọi `shared_from_this()`.

**Ví dụ**

```cpp
#include <iostream>
#include <memory>
#include <string>

struct Session : std::enable_shared_from_this<Session> {
  std::string user;
  explicit Session(std::string u) : user(std::move(u)) {}

  std::shared_ptr<Session> share_self() { return shared_from_this(); }
};

int main() {
  auto s1 = std::make_shared<Session>("alice");
  std::cout << "count = " << s1.use_count() << '\n';

  auto s2 = s1->share_self();
  std::cout << "count after share_self = " << s1.use_count() << '\n';

  // Aliasing constructor: chia sẻ control block của s1, nhưng trỏ tới thành viên s1->user
  std::shared_ptr<std::string> username(s1, &s1->user);
  s1.reset();
  s2.reset();

  // Đối tượng Session vẫn sống vì username giữ strong_count == 1
  std::cout << "user = " << *username << ", count = " << username.use_count()
            << '\n';
}
```

**Output**

```text
count = 1
count after share_self = 2
user = alice, count = 1
```

!!! warning "Lỗi thường gặp: Tạo hai `shared_ptr` độc lập từ cùng một con trỏ thô"
    ```cpp
    int* raw = new int(10);
    std::shared_ptr<int> p1(raw);
    std::shared_ptr<int> p2(raw);  // UB: tạo 2 control block riêng -> double free!
    ```
    Luôn tạo đối tượng trực tiếp bằng `std::make_shared` hoặc sao chép từ `shared_ptr` đã tồn tại (`auto p2 = p1;`).

## `std::weak_ptr` { #weak-ptr }

```cpp
// Header: <memory>   ·   Từ: C++11
template <class T>
class weak_ptr;
```

`std::weak_ptr` là con trỏ thông minh **không sở hữu (non-owning observer)** dùng kèm với `std::shared_ptr`. Nó chỉ tăng `weak_count` chứ không tăng `strong_count`, do đó không ngăn đối tượng bị hủy.

Hai công dụng phổ biến nhất:

1.  **Phá vòng tham chiếu (cyclic reference)** giữa các `shared_ptr` (ví dụ cấu trúc cây `parent <-> child`, đồ thị, observer pattern).
2.  **Cache**: giữ tham chiếu yếu tới đối tượng; nếu đối tượng còn sống thì tái sử dụng, nếu đã bị hủy thì tải lại.

**Hàm thành viên chính**

| Thành viên | Mô tả |
| --- | --- |
| `lock()` | Tạo và trả về `std::shared_ptr<T>` sở hữu đối tượng (nguyên tử); trả về `shared_ptr` rỗng nếu đối tượng đã bị hủy |
| `expired()` | Trả về `true` nếu `use_count() == 0` |
| `use_count()` | Trả về `strong_count` hiện tại |
| `reset()` | Hủy liên kết với đối tượng đang quan sát |

**Ví dụ: Phá vòng tham chiếu**

```cpp
#include <iostream>
#include <memory>
#include <string>

struct Node {
  std::string name;
  std::shared_ptr<Node> next;
  std::weak_ptr<Node> prev;  // Dùng weak_ptr để tránh vòng tham chiếu

  explicit Node(std::string n) : name(std::move(n)) {
    std::cout << "Create " << name << '\n';
  }
  ~Node() { std::cout << "Destroy " << name << '\n'; }
};

int main() {
  std::weak_ptr<Node> observer;
  {
    auto a = std::make_shared<Node>("A");
    auto b = std::make_shared<Node>("B");
    a->next = b;
    b->prev = a;  // Không tăng strong_count của A
    observer = a;

    if (auto locked = b->prev.lock()) {
      std::cout << "B.prev -> " << locked->name << '\n';
    }
  }  // Cả A và B đều được hủy sạch sẽ tại đây

  std::cout << "observer expired: " << observer.expired() << '\n';
}
```

**Output**

```text
Create A
Create B
B.prev -> A
Destroy A
Destroy B
observer expired: 1
```

???+ question "Câu hỏi phỏng vấn: Vì sao phải gọi `wp.lock()` thay vì kiểm tra `if (!wp.expired())` rồi mới lấy `shared_ptr`?"
    Vì lỗi **TOCTOU (Time-Of-Check to Time-Of-Use)** trong môi trường đa luồng: giữa thời điểm `wp.expired()` trả về `false` và thời điểm bạn tạo `shared_ptr` từ `wp`, một thread khác có thể hủy `shared_ptr` cuối cùng khiến đối tượng bị giải phóng (khi đó constructor `std::shared_ptr<T>(wp)` sẽ ném `std::bad_weak_ptr`). `wp.lock()` thực hiện kiểm tra và tăng `strong_count` trong một thao tác nguyên tử duy nhất.

## Lỗi quản lý bộ nhớ thường gặp và công cụ phát hiện { #memory-bugs }

| Lỗi | Mô tả | Cách phòng tránh |
| --- | --- | --- |
| **Memory leak** | Cấp phát heap nhưng mất mọi tham chiếu mà chưa giải phóng | RAII, `unique_ptr`/`shared_ptr`, dùng `weak_ptr` phá vòng tham chiếu |
| **Dangling pointer / reference** | Trỏ tới vùng nhớ đã bị giải phóng hoặc biến cục bộ đã ra khỏi scope | Không trả về con trỏ/tham chiếu tới biến cục bộ; chú ý [iterator invalidation](./stl-internals.md) |
| **Use-after-free** | Đọc/ghi qua con trỏ sau khi đã `delete`/`free` (UB, lỗ hổng bảo mật nghiêm trọng) | Dùng smart pointer, tránh giữ raw pointer dài hạn |
| **Double free** | Gọi `delete`/`free` hai lần trên cùng một địa chỉ (UB) | Tuân thủ [Rule of Zero / Five](./special-members.md#rule-of-zero-three-five) |
| **Buffer overflow** | Đọc/ghi vượt quá biên mảng hoặc bộ đệm (UB) | Dùng `std::vector`, `std::array`, `std::span` (C++20), `.at()` khi cần kiểm tra biên |
| **Wild / Uninitialized pointer** | Con trỏ chưa khởi tạo chứa địa chỉ rác | Luôn khởi tạo `T* p = nullptr;` |

**Công cụ phát hiện trong thực tế**

-   **AddressSanitizer (ASan) & LeakSanitizer (LSan)**: biên dịch với `-fsanitize=address,undefined -g -O1`. Phát hiện use-after-free, heap/stack buffer overflow, double free và memory leak với chi phí chạy rất thấp (khoảng 2x).
-   **Valgrind (`memcheck`)**: chạy trực tiếp trên binary đã biên dịch mà không cần biên dịch lại, phát hiện đọc bộ nhớ chưa khởi tạo và leak, nhưng chậm hơn ASan đáng kể (10–30x).

## Tài liệu tham khảo { #references }

-   [cppreference: Dynamic memory management (`<memory>`)](https://en.cppreference.com/w/cpp/memory)
-   [cppreference: `std::unique_ptr`](https://en.cppreference.com/w/cpp/memory/unique_ptr)
-   [cppreference: `std::shared_ptr`](https://en.cppreference.com/w/cpp/memory/shared_ptr)
-   [cppreference: `std::weak_ptr`](https://en.cppreference.com/w/cpp/memory/weak_ptr)
-   [cppreference: RAII](https://en.cppreference.com/w/cpp/language/raii)
-   [C++ Core Guidelines: Resource Management (R.*)](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-resource)
