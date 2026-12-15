Từ C++11, C++ đưa mô hình bộ nhớ đa luồng (memory model) và thư viện đồng thời chuẩn (`<thread>`, `<mutex>`, `<condition_variable>`, `<atomic>`, `<future>`) trực tiếp vào chuẩn ngôn ngữ. Trong phỏng vấn Software Engineer, phần này kiểm tra khả năng tránh data race, deadlock, hiểu chi phí đồng bộ hóa và mô hình bộ nhớ.

## `std::thread` và `std::jthread` { #thread }

```cpp
// Header: <thread>   ·   Từ: C++11 (thread), C++20 (jthread)
class thread;
class jthread;  // tự động join khi hủy + hỗ trợ stop_token (C++20)
```

`std::thread` đại diện cho một luồng thực thi ở cấp hệ điều hành (1:1 với OS thread trên Linux/Windows). Nó chỉ hỗ trợ **move**, không copy được.

**Hàm thành viên chính**

| Thành viên | Mô tả |
| --- | --- |
| `join()` | Chặn luồng gọi cho đến khi luồng con kết thúc |
| `detach()` | Tách luồng con chạy nền độc lập; không thể `join()` nữa |
| `joinable()` | Trả về `true` nếu luồng vẫn đang gắn với một luồng thực thi chưa `join`/`detach` |
| `hardware_concurrency()` | Hàm tĩnh gợi ý số luồng phần cứng (có thể trả về `0` nếu không xác định được) |

**Ví dụ**

```cpp
#include <functional>
#include <iostream>
#include <thread>

void add_to(int& target, int delta) { target += delta; }

int main() {
  int sum = 10;
  // std::thread copy đối số theo giá trị -> phải bọc std::ref để truyền tham chiếu!
  std::thread t(add_to, std::ref(sum), 5);
  t.join();
  std::cout << "sum = " << sum << '\n';

  // C++20: std::jthread tự động join() khi ra khỏi scope (RAII)
  std::jthread jt([](std::stop_token st) {
    while (!st.stop_requested()) {
      break;
    }
    std::cout << "jthread done\n";
  });
}
```

**Output**

```text
sum = 15
jthread done
```

!!! warning "Lỗi nghiêm trọng: Hủy `std::thread` khi vẫn còn `joinable()`"
    Nếu destructor của `std::thread` chạy trong khi `joinable() == true` (quên gọi `join()` hoặc `detach()`, hoặc có ngoại lệ ném ra trước dòng `join()`), chương trình sẽ gọi **`std::terminate()`** và crash ngay lập tức. Giải pháp: dùng `std::jthread` (C++20) hoặc bọc `std::thread` trong một lớp RAII tự gọi `join()`.

## `std::mutex` và các lớp khóa RAII { #mutex-locks }

```cpp
// Header: <mutex>, <shared_mutex>   ·   Từ: C++11 (lock_guard/unique_lock), C++17 (scoped_lock/shared_mutex)
std::mutex mtx;
std::lock_guard<std::mutex> lg(mtx);
std::unique_lock<std::mutex> ul(mtx);
std::scoped_lock sl(mtx1, mtx2);  // khóa nhiều mutex không deadlock (C++17)
```

`std::mutex` cung cấp cơ chế loại trừ tương hỗ (mutual exclusion) để bảo vệ dữ liệu dùng chung. Trong C++ hiện đại, **không bao giờ** gọi `mtx.lock()` / `mtx.unlock()` thủ công vì nếu có ngoại lệ hoặc `return` sớm, mutex sẽ không bao giờ được mở khóa. Thay vào đó, luôn dùng các lớp khóa theo nguyên lý [RAII](./memory.md).

**So sánh các lớp khóa RAII**

| Lớp khóa | Chuẩn | Đặc điểm & Khi nào dùng |
| --- | --- | --- |
| `std::lock_guard` | C++11 | Nhẹ nhất, khóa khi tạo, mở khi hủy. Không thể `unlock()` sớm, không move được |
| `std::unique_lock` | C++11 | Linh hoạt hơn: hỗ trợ `defer_lock`, `try_to_lock`, `unlock()`/`lock()` lại, move được. **Bắt buộc** dùng với `std::condition_variable` |
| `std::scoped_lock` | C++17 | Nhận 1 hoặc nhiều mutex cùng lúc, dùng thuật toán tránh deadlock để khóa toàn bộ. Khuyến nghị dùng thay `lock_guard` từ C++17 |
| `std::shared_lock` | C++14 | Đi kèm `std::shared_mutex` (C++17): cho phép nhiều luồng **đọc đồng thời** (shared lock), còn luồng ghi dùng `unique_lock` (exclusive lock) |

**Ví dụ**

```cpp
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
  int counter = 0;
  std::mutex mtx;

  auto worker = [&]() {
    for (int i = 0; i < 10000; ++i) {
      std::scoped_lock lock(mtx);
      ++counter;
    }
  };

  std::vector<std::thread> threads;
  for (int i = 0; i < 4; ++i) threads.emplace_back(worker);
  for (auto& t : threads) t.join();

  std::cout << "counter = " << counter << '\n';
}
```

**Output**

```text
counter = 40000
```

???+ question "Câu hỏi phỏng vấn: Khi nào dùng `std::recursive_mutex`? Có nên dùng không?"
    `std::recursive_mutex` cho phép **cùng một luồng** khóa cùng một mutex nhiều lần (ví dụ hàm đệ quy hoặc hàm public gọi hàm public khác cùng khóa một mutex), và phải mở khóa đúng bấy nhiêu lần. Tuy nhiên trong thiết kế tốt, nên hạn chế dùng vì nó thường che giấu thiết kế khóa kém và có thể phá vỡ bất biến (invariant) của lớp; thay vào đó hãy tách phần logic thành hàm `private` giả định caller đã giữ khóa.

## `std::condition_variable` và Spurious Wakeup { #condition-variable }

```cpp
// Header: <condition_variable>   ·   Từ: C++11
std::condition_variable cv;
cv.wait(unique_lock, predicate);  // Luôn truyền predicate!
cv.notify_one();                  // Đánh thức 1 luồng đang chờ
cv.notify_all();                  // Đánh thức tất cả luồng đang chờ
```

`std::condition_variable` cho phép một hoặc nhiều luồng ngủ (block, không tốn CPU busy-wait) cho đến khi một luồng khác thay đổi trạng thái dùng chung và phát tín hiệu thông báo.

**Hai hiện tượng bắt buộc phải biết trong phỏng vấn**

1.  **Spurious wakeup (đánh thức giả)**: Hệ điều hành có thể đánh thức luồng đang gọi `cv.wait()` **ngay cả khi không có luồng nào gọi `notify_*`**. Do đó **luôn** dùng vòng lặp `while (!cond) cv.wait(lk);` hoặc dạng gọn hơn `cv.wait(lk, [&]{ return cond; });`.
2.  **Lost wakeup (mất tín hiệu)**: Nếu producer gọi `notify_one()` **trước** khi consumer kịp gọi `wait()`, tín hiệu bị trôi mất và consumer sẽ ngủ mãi mãi nếu không kiểm tra điều kiện dưới sự bảo vệ của mutex. Luôn cập nhật biến điều kiện **khi đang giữ mutex** trước khi gọi `notify`.

**Ví dụ: Producer-Consumer đơn giản**

```cpp
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <queue>
#include <thread>

int main() {
  std::mutex mtx;
  std::condition_variable cv;
  std::queue<int> q;
  bool done = false;

  std::thread producer([&]() {
    for (int i = 1; i <= 3; ++i) {
      {
        std::lock_guard lk(mtx);
        q.push(i);
      }
      cv.notify_one();  // mở khóa trước khi notify để tránh luồng dậy bị chặn lại ngay
    }
    {
      std::lock_guard lk(mtx);
      done = true;
    }
    cv.notify_all();
  });

  std::thread consumer([&]() {
    while (true) {
      std::unique_lock lk(mtx);
      cv.wait(lk, [&]() { return !q.empty() || done; });  // chống spurious wakeup
      while (!q.empty()) {
        std::cout << "consumed " << q.front() << '\n';
        q.pop();
      }
      if (done) break;
    }
  });

  producer.join();
  consumer.join();
}
```

**Output**

```text
consumed 1
consumed 2
consumed 3
```

???+ question "Câu hỏi phỏng vấn: Vì sao `cv.wait()` bắt buộc nhận `std::unique_lock` mà không phải `std::lock_guard`?"
    Bên trong `cv.wait(lk, pred)`: nếu `pred()` sai, `wait` phải **mở khóa mutex nguyên tử** cùng lúc với việc đưa luồng vào trạng thái ngủ; khi được đánh thức, `wait` tự động **khóa lại mutex** trước khi kiểm tra lại `pred()` và trả về. `std::lock_guard` không hỗ trợ `unlock()` / `lock()` thủ công nên không thể dùng được.

## `std::atomic` và Memory Order { #atomic-memory-order }

```cpp
// Header: <atomic>   ·   Từ: C++11
template <class T>
struct atomic;
```

`std::atomic<T>` đảm bảo các phép đọc, ghi và đọc-sửa-ghi (RMW như `fetch_add`, `compare_exchange_weak/strong`) trên kiểu `T` (trivially copyable) là **nguyên tử** — không bị xé dữ liệu (torn read/write) và không gây data race. Kiểm tra xem cài đặt có thực sự dùng chỉ thị phần cứng (không dùng khóa ẩn) bằng `is_lock_free()` hoặc hằng `is_always_lock_free` (C++17).

**Các mức Memory Order**

CPU và trình biên dịch có thể **đảo thứ tự lệnh (reordering)** để tối ưu hiệu năng. `std::memory_order` quy định mức độ ràng buộc thứ tự truy cập bộ nhớ xung quanh phép toán atomic:

| Memory order | Ý nghĩa | Chi phí / Dùng khi nào |
| --- | --- | --- |
| `memory_order_relaxed` | Chỉ đảm bảo tính nguyên tử của chính biến đó; **không** ràng buộc thứ tự với các biến khác | Nhẹ nhất. Dùng cho bộ đếm thống kê, reference count khi tăng (`shared_ptr`) |
| `memory_order_acquire` | (Phép đọc) Mọi lệnh đọc/ghi **sau** nó không được đảo lên **trước** nó | Ghép cặp với `release` để thấy dữ liệu luồng kia đã ghi |
| `memory_order_release` | (Phép ghi) Mọi lệnh đọc/ghi **trước** nó không được đảo xuống **sau** nó | Ghép cặp với `acquire` (tạo quan hệ *happens-before*) |
| `memory_order_acq_rel` | Kết hợp cả `acquire` và `release` (cho phép RMW như `fetch_sub`, CAS) | Dùng khi giảm reference count hoặc lock-free queue |
| `memory_order_seq_cst` | **Mặc định**. Mạnh nhất: ngoài acquire/release còn đảm bảo một **thứ tự toàn phần duy nhất** (total global order) mà mọi luồng đều đồng thuận | An toàn nhất; chỉ hạ xuống mức yếu hơn khi profiling chứng minh là bottleneck |

**Ví dụ: Đồng bộ hóa bằng cặp Acquire-Release và CAS**

```cpp
#include <atomic>
#include <iostream>
#include <thread>

int main() {
  int payload = 0;  // biến thường (không atomic)
  std::atomic<bool> ready{false};

  std::thread writer([&]() {
    payload = 42;                                     // 1. ghi dữ liệu thường
    ready.store(true, std::memory_order_release);     // 2. release: đảm bảo (1) xong trước (2)
  });

  std::thread reader([&]() {
    while (!ready.load(std::memory_order_acquire)) {  // 3. acquire: thấy ready==true
    }
    std::cout << "payload = " << payload << '\n';     // 4. đảm bảo thấy 42, không data race!
  });

  writer.join();
  reader.join();

  // Minh họa Compare-And-Swap (CAS) lock-free
  std::atomic<int> val{10};
  int expected = 10;
  bool ok = val.compare_exchange_strong(expected, 20);
  std::cout << "CAS ok=" << ok << ", val=" << val.load() << '\n';
}
```

**Output**

```text
payload = 42
CAS ok=1, val=20
```

???+ question "Câu hỏi phỏng vấn: `compare_exchange_weak` và `compare_exchange_strong` khác nhau thế nào?"
    `compare_exchange_weak` có thể thất bại giả (**spurious failure**) ngay cả khi giá trị hiện tại bằng `expected` (phổ biến trên kiến trúc LL/SC như ARM). Vì vậy `weak` luôn được dùng **bên trong vòng lặp** (và thường nhanh hơn trên ARM), còn `strong` không có spurious failure nên phù hợp khi chỉ gọi một lần không lặp.

## Data race và Race condition { #data-race }

Hai khái niệm này rất hay bị nhầm lẫn trong phỏng vấn:

-   **Data race (cuộc đua dữ liệu)**: Định nghĩa chặt trong chuẩn C++: hai hoặc nhiều luồng truy cập **cùng một vị trí bộ nhớ** (memory location) đồng thời, ít nhất **một luồng là ghi**, và chúng **không** được đồng bộ hóa (không phải `std::atomic`, không có quan hệ *happens-before* qua mutex/atomic). Trong C++, **data race là Undefined Behavior (UB)** — không đơn thuần là "ra kết quả sai ngẫu nhiên", mà trình biên dịch có quyền tối ưu dựa trên giả định không có data race (có thể gây crash hoặc vòng lặp vô hạn).
-   **Race condition (điều kiện tranh đua)**: Lỗi logic ở mức ứng dụng khi tính đúng đắn phụ thuộc vào thứ tự thực thi (timing) của các luồng. Chương trình có thể **không có data race** (mọi truy cập đều có mutex) nhưng **vẫn có race condition** (ví dụ kiểm tra `if (!q.empty())` ở một lock rồi `q.pop()` ở một lock khác).

**Công cụ phát hiện**: Biên dịch với `-fsanitize=thread` (**ThreadSanitizer / TSan**) để phát hiện data race tại runtime trong quá trình test.

## Deadlock và cách phòng tránh { #deadlock }

**Deadlock (khóa chết)** xảy ra khi hai hay nhiều luồng cùng chờ nhau giải phóng tài nguyên theo một vòng tròn (luồng A giữ M1 chờ M2, luồng B giữ M2 chờ M1), khiến tất cả bị treo vĩnh viễn.

**4 điều kiện Coffman** (deadlock chỉ xảy ra khi cả 4 cùng thỏa):

1.  **Mutual exclusion**: Tài nguyên không thể dùng chung cùng lúc.
2.  **Hold and wait**: Một luồng đang giữ ít nhất một khóa và chờ thêm khóa khác.
3.  **No preemption**: Không thể cưỡng chế tước khóa từ luồng đang giữ.
4.  **Circular wait**: Tồn tại chu trình chờ khóa giữa các luồng.

**Cách phòng tránh trong C++ thực tế**

-   **Khóa nhiều mutex cùng lúc bằng `std::scoped_lock(m1, m2)` (C++17)** (hoặc `std::lock(m1, m2)` kèm `std::adopt_lock` ở C++11): thư viện chuẩn tự chạy thuật toán tránh deadlock (như try-and-back-off).
-   **Quy ước thứ tự khóa cố định (Lock ordering)**: Mọi luồng luôn khóa theo cùng một thứ tự toàn phần (ví dụ theo địa chỉ `&m1 < &m2` hoặc theo ID tài khoản).
-   **Giữ vùng critical section thật ngắn**, và **không bao giờ gọi callback / hàm của user** trong khi đang giữ mutex.

**Ví dụ: Chuyển tiền an toàn không deadlock với `std::scoped_lock`**

```cpp
#include <iostream>
#include <mutex>
#include <thread>

struct Account {
  int balance;
  std::mutex mtx;
};

void transfer(Account& from, Account& to, int amount) {
  if (&from == &to) return;
  std::scoped_lock lock(from.mtx, to.mtx);  // An toàn ngay cả khi 2 luồng truyền ngược thứ tự
  if (from.balance >= amount) {
    from.balance -= amount;
    to.balance += amount;
  }
}

int main() {
  Account a{100, {}}, b{100, {}};
  std::thread t1(transfer, std::ref(a), std::ref(b), 30);
  std::thread t2(transfer, std::ref(b), std::ref(a), 10);
  t1.join();
  t2.join();
  std::cout << "a=" << a.balance << ", b=" << b.balance << '\n';
}
```

**Output**

```text
a=80, b=120
```

## `std::future`, `std::promise` và `std::async` { #future-async-promise }

```cpp
// Header: <future>   ·   Từ: C++11
std::future<T> fut = std::async(std::launch::async, func, args...);
std::promise<T> prom;
std::future<T> f = prom.get_future();
```

Bộ ba này tạo kênh truyền **kết quả một lần** (hoặc **ngoại lệ**) từ luồng sản xuất sang luồng tiêu thụ mà không cần tự quản lý mutex + condition_variable thủ công:

-   `std::promise<T>`: Đầu ghi — gọi `set_value(v)` hoặc `set_exception(eptr)`.
-   `std::future<T>`: Đầu đọc — gọi `get()` (chặn cho tới khi có kết quả; nếu đầu ghi đặt ngoại lệ, `get()` sẽ **ném lại đúng ngoại lệ đó** trên luồng gọi). Chỉ gọi `get()` được một lần (muốn nhiều luồng cùng đọc thì dùng `std::shared_future`).
-   `std::async(policy, fn, args...)`: Khởi chạy tác vụ bất đồng bộ và trả về `std::future`. Có 2 chính sách: `std::launch::async` (bắt buộc chạy luồng riêng) và `std::launch::deferred` (chạy lười khi gọi `get()`/`wait()`). Nếu không chỉ định policy, mặc định là `async | deferred` (implementation tự chọn).

**Ví dụ**

```cpp
#include <future>
#include <iostream>
#include <stdexcept>
#include <thread>

int main() {
  // 1. Dùng std::async (luôn chỉ định std::launch::async nếu muốn chắc chắn chạy luồng mới)
  auto fut = std::async(std::launch::async, [](int x) { return x * x; }, 12);
  std::cout << "async result = " << fut.get() << '\n';

  // 2. Dùng std::promise để truyền ngoại lệ xuyên luồng
  std::promise<int> prom;
  std::future<int> f2 = prom.get_future();
  std::thread t([p = std::move(prom)]() mutable {
    try {
      throw std::runtime_error("worker failed");
    } catch (...) {
      p.set_exception(std::current_exception());
    }
  });

  try {
    f2.get();
  } catch (const std::exception& e) {
    std::cout << "caught across threads: " << e.what() << '\n';
  }
  t.join();
}
```

**Output**

```text
async result = 144
caught across threads: worker failed
```

!!! warning "Cạm bẫy destructor của `std::future` từ `std::async`"
    `std::future` được tạo bởi `std::async` (chạy chế độ `async`) có một hành vi đặc biệt trong chuẩn C++: **destructor của `future` cuối cùng giữ shared state sẽ block cho đến khi tác vụ hoàn thành**. Vì vậy nếu bạn gọi `std::async(std::launch::async, work);` mà **không lưu giá trị trả về**, đối tượng `future` tạm bị hủy ngay cuối câu lệnh và chạy **tuần tự** (blocking) thay vì song song!

## Thread-safe Singleton (Magic Statics) { #thread-safe-singleton }

```cpp
// Từ: C++11 (bảo đảm bởi chuẩn [stmt.dcl])
class Config {
 public:
  static Config& instance() {
    static Config inst;  // Khởi tạo an toàn đa luồng (Magic Static)
    return inst;
  }
  Config(const Config&) = delete;
  Config& operator=(const Config&) = delete;

 private:
  Config() = default;
};
```

Từ C++11, chuẩn ngôn ngữ đảm bảo việc khởi tạo **biến `static` cục bộ (function-local static)** là **hoàn toàn thread-safe**: nếu nhiều luồng cùng đi vào hàm `instance()` lần đầu tiên, chỉ một luồng thực hiện khởi tạo `inst`, các luồng khác sẽ chờ cho đến khi khởi tạo hoàn tất (trình biên dịch thường sinh cơ chế kiểm tra nhanh kiểu `__cxa_guard_acquire` trên Itanium ABI). Cách viết này gọi là **Meyers' Singleton** hay **Magic Statics**.

**Ví dụ**

```cpp
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

class Registry {
 public:
  static Registry& instance() {
    static Registry inst;  // Thread-safe từ C++11
    return inst;
  }

  Registry(const Registry&) = delete;
  Registry& operator=(const Registry&) = delete;

 private:
  Registry() { std::cout << "Registry initialized once\n"; }
};

int main() {
  std::vector<std::thread> threads;
  for (int i = 0; i < 4; ++i) {
    threads.emplace_back([]() {
      auto& r = Registry::instance();
      (void)r;
    });
  }
  for (auto& t : threads) t.join();
}
```

**Output**

```text
Registry initialized once
```

???+ question "Câu hỏi phỏng vấn: Tại sao Double-Checked Locking (DCLP) kinh điển không dùng `std::atomic` lại bị lỗi?"
    ```cpp
    // SAI (C++98 / không có atomic): có data race & instruction reordering!
    if (ptr == nullptr) {
      std::lock_guard lk(mtx);
      if (ptr == nullptr) ptr = new Singleton();
    }
    ```
    Biểu thức `ptr = new Singleton()` gồm 3 bước: (1) cấp phát bộ nhớ, (2) chạy constructor `Singleton()`, (3) gán địa chỉ vào `ptr`. Trình biên dịch hoặc CPU có thể **đảo bước (3) lên trước bước (2)**! Khi đó luồng khác đọc `ptr != nullptr` ở câu `if` ngoài và sử dụng một đối tượng **chưa khởi tạo xong** (UB). Trong C++ hiện đại, hãy dùng **Magic Static** hoặc `std::call_once` + `std::once_flag` thay vì tự viết DCLP.

## Tài liệu tham khảo { #references }

-   [Concurrency support library — cppreference.com](https://en.cppreference.com/w/cpp/thread)
-   [Memory model — cppreference.com](https://en.cppreference.com/w/cpp/language/memory_model)
-   [`std::memory_order` — cppreference.com](https://en.cppreference.com/w/cpp/atomic/memory_order)
-   [`std::condition_variable` — cppreference.com](https://en.cppreference.com/w/cpp/thread/condition_variable)
-   [C++ Core Guidelines: Concurrency and Parallelism](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#S-concurrency)
