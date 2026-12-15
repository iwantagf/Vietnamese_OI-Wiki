Trang này tổng hợp bộ câu hỏi phỏng vấn C++ trọng tâm cho vị trí Software Engineer (nhóm theo từng chủ đề, kèm đáp án thu gọn để bạn tự kiểm tra) và 6 bài tập tự cài đặt (live coding) kinh điển nhất. Mỗi nhóm câu hỏi đều liên kết về trang tài liệu chi tiết tương ứng trong chuyên mục.

## Quản lý bộ nhớ & Smart Pointer { #q-memory }

Xem chi tiết tại [Quản lý bộ nhớ & Smart Pointer](./memory.md).

??? question "1. Khác biệt cốt lõi giữa `new`/`delete` và `malloc`/`free` là gì?"
    -   `new`/`delete` là **toán tử của C++**, an toàn kiểu (trả về `T*`), tự gọi constructor khi cấp phát và destructor khi giải phóng, ném `std::bad_alloc` khi hết bộ nhớ, và có thể nạp chồng (`operator new`).
    -   `malloc`/`free` là **hàm thư viện C**, chỉ cấp phát/thu hồi vùng nhớ byte thô (`void*`), không gọi constructor/destructor, trả về `nullptr` khi thất bại.
    -   Tuyệt đối không trộn lẫn (`malloc` đi với `free`, `new` đi với `delete`, `new[]` đi với `delete[]`), nếu không sẽ gây **UB**.

??? question "2. Vì sao nên dùng `std::make_shared<T>(...)` thay cho `std::shared_ptr<T>(new T(...))`?"
    -   **Hiệu năng**: `std::make_shared` gộp đối tượng `T` và **control block** vào **một lần cấp phát heap duy nhất**, giảm chi phí cấp phát và cải thiện cache locality.
    -   **An toàn ngoại lệ (trước C++17)**: trong lời gọi `f(std::shared_ptr<T>(new T), g())`, nếu `g()` ném ngoại lệ giữa `new T` và constructor của `shared_ptr`, vùng nhớ bị rò rỉ.
    -   **Đánh đổi cần nêu**: vùng nhớ chứa cả `T` và control block chỉ được giải phóng hoàn toàn khi cả **strong count và weak count đều về 0** (nếu còn `std::weak_ptr` sống lâu, phần bộ nhớ của `T` dù đã gọi `~T()` vẫn chưa được trả lại hệ điều hành). Ngoài ra `make_shared` không hỗ trợ custom deleter.

??? question "3. `std::weak_ptr` giải quyết vấn đề gì và cách dùng an toàn như thế nào?"
    -   `std::weak_ptr` giữ tham chiếu **không sở hữu** tới đối tượng do `std::shared_ptr` quản lý (tăng *weak count*, không tăng *strong count*), giúp phá vỡ **vòng tham chiếu (circular reference)** gây rò rỉ bộ nhớ (ví dụ: nút cha-con hoặc Observer pattern).
    -   Không thể dereference trực tiếp; luôn phải gọi `lock()` để lấy `std::shared_ptr` tạm một cách nguyên tử (trả về rỗng nếu đối tượng đã bị hủy), tránh race condition giữa việc kiểm tra `expired()` rồi mới truy cập.

??? question "4. `std::unique_ptr` có tốn thêm bộ nhớ so với con trỏ thô không?"
    -   Với `std::default_delete<T>` (trạng thái rỗng, tận dụng Empty Base Optimization — EBO) hoặc stateless lambda, `sizeof(std::unique_ptr<T>) == sizeof(T*)` và gần như không có chi phí runtime (zero-overhead abstraction).
    -   Nếu dùng custom deleter có trạng thái (như con trỏ hàm `void(*)(T*)` hoặc functor chứa dữ liệu), kích thước `unique_ptr` sẽ tăng thêm bằng kích thước deleter.

---

## Hàm thành viên đặc biệt & Move Semantics { #q-special-members }

Xem chi tiết tại [Hàm thành viên đặc biệt & Move Semantics](./special-members.md) và [Value Category](../value-category.md).

??? question "1. Trình bày Rule of 0, Rule of 3 và Rule of 5."
    -   **Rule of 0**: Lý tưởng nhất — không tự khai báo bất kỳ hàm thành viên đặc biệt nào, giao việc quản lý tài nguyên cho các lớp RAII chuẩn (`std::unique_ptr`, `std::vector`, `std::string`).
    -   **Rule of 3 (C++98)**: Nếu lớp phải tự định nghĩa một trong 3 hàm (destructor, copy constructor, copy assignment), gần như chắc chắn phải định nghĩa cả 3.
    -   **Rule of 5 (C++11)**: Mở rộng Rule of 3 thêm move constructor và move assignment. Lưu ý: tự khai báo destructor hoặc bất kỳ thao tác copy nào sẽ **ngăn compiler tự sinh move constructor/assignment** (chương trình vẫn biên dịch được nhưng âm thầm rơi về copy).

??? question "2. `std::move` thực sự làm gì? Một đối tượng sau khi bị move ở trạng thái nào?"
    -   `std::move(x)` **không di chuyển dữ liệu nào lúc runtime**; nó chỉ là một phép `static_cast<std::remove_reference_t<T>&&>(x)` để biến biểu thức thành rvalue (xvalue), cho phép overload resolution chọn move constructor/assignment nếu có.
    -   Đối tượng bị move (moved-from) phải ở trạng thái **hợp lệ nhưng không xác định giá trị (valid but unspecified state)**: có thể hủy an toàn hoặc gán giá trị mới (hoặc gọi các hàm không có tiền điều kiện như `clear()`, `empty()`), nhưng không được giả định giá trị cũ còn hay đã rỗng.

??? question "3. Tại sao không nên viết `return std::move(local_var);` khi trả về biến cục bộ?"
    -   Viết `return local_var;` cho phép trình biên dịch áp dụng **NRVO (Named Return Value Optimization / copy elision)** — khởi tạo trực tiếp vào vùng nhớ của người gọi mà không tốn cả copy lẫn move.
    -   Thêm `std::move` làm kiểu biểu thức không còn trùng tên biến cục bộ nên **phá vỡ NRVO**, ép phải gọi move constructor. (Nếu NRVO không áp dụng được, chuẩn C++ đã tự động ưu tiên move cho biến cục bộ trong lệnh `return`.)

??? question "4. Phân biệt rvalue reference (`T&&`) và forwarding (universal) reference (`T&&` trong template)?"
    -   Khi `T` là tham số kiểu của chính hàm template đang được suy diễn (type deduction) và dạng chính xác là `T&&` (không có `const`/`volatile`, không phải `std::vector<T>&&`), đó là **forwarding reference** (có thể nhận cả lvalue và rvalue nhờ *reference collapsing*: `T& && -> T&`, `T&& && -> T&&`).
    -   Mọi trường hợp khác (như `Widget&&` hoặc `T&&` của hàm thành viên lớp template nơi `T` đã được cố định từ lớp) là **rvalue reference thuần túy**, chỉ gắn được với rvalue. Dùng `std::forward<T>` với forwarding reference để bảo toàn value category.

---

## OOP, Đa hình & Ép kiểu { #q-oop }

Xem chi tiết tại [OOP & Đa hình](./oop.md) và [Lớp](../class.md).

??? question "1. Vì sao lớp cơ sở đa hình bắt buộc phải có `virtual` destructor?"
    -   Nếu xóa đối tượng lớp dẫn xuất qua con trỏ lớp cơ sở (`Base* p = new Derived; delete p;`) mà `~Base()` không phải `virtual`, chuẩn C++ quy định đây là **UB** (thực tế thường chỉ gọi `~Base()`, bỏ qua `~Derived()`, gây rò rỉ tài nguyên của `Derived`).
    -   Quy tắc thiết kế: destructor của lớp cơ sở phải là **`public` và `virtual`**, hoặc **`protected` và non-virtual** (nếu không cho phép `delete` qua con trỏ `Base*`).

??? question "2. Vtable và vptr hoạt động ra sao? Có được phép gọi hàm `virtual` trong constructor/destructor không?"
    -   Trong hầu hết các trình biên dịch (chi tiết triển khai phổ biến, không bắt buộc bởi chuẩn), mỗi lớp có hàm `virtual` sinh ra một bảng con trỏ hàm (**vtable**), và mỗi đối tượng chứa một con trỏ ẩn (**vptr**) trỏ tới vtable của kiểu động hiện tại (thường tăng kích thước đối tượng thêm `sizeof(void*)`).
    -   Gọi hàm `virtual` trong constructor/destructor **không gọi xuống phiên bản của lớp dẫn xuất**, vì tại thời điểm đó phần `Derived` chưa được khởi tạo (trong ctor) hoặc đã bị hủy (trong dtor) nên vptr đang trỏ về vtable của lớp hiện tại. Gọi pure virtual trực tiếp trong ctor/dtor dẫn đến UB (thường lỗi link hoặc crash `pure virtual method called`).

??? question "3. Object Slicing là gì và cách phòng tránh?"
    -   Khi gán hoặc truyền đối tượng `Derived` **theo giá trị** vào biến/tham số kiểu `Base`, chỉ phần thuộc về `Base` được sao chép; toàn bộ thành viên và thông tin động của `Derived` bị "cắt bỏ" (sliced).
    -   Cách phòng tránh: truyền và lưu đối tượng đa hình qua **tham chiếu (`const Base&`)** hoặc **smart pointer (`std::unique_ptr<Base>`)**; có thể xóa copy constructor/assignment của lớp cơ sở đa hình (hoặc để `protected`).

??? question "4. Phân biệt 4 phép ép kiểu trong C++: `static_cast`, `dynamic_cast`, `const_cast`, `reinterpret_cast`."
    -   `static_cast`: ép kiểu kiểm tra lúc biên dịch (chuyển đổi số, upcast/downcast khi chắc chắn kiểu, chuyển từ `void*`). Không có chi phí runtime.
    -   `dynamic_cast`: ép kiểu an toàn trong cây kế thừa **đa hình** (cần ít nhất một hàm `virtual` và RTTI) lúc runtime; trả về `nullptr` với con trỏ hoặc ném `std::bad_cast` với tham chiếu nếu thất bại.
    -   `const_cast`: chỉ thêm/bỏ `const`/`volatile`. Sửa đối tượng vốn ban đầu được khai báo `const` sau khi dùng `const_cast` là **UB**.
    -   `reinterpret_cast`: diễn giải lại bit ở mức thấp (con trỏ <-> số nguyên `uintptr_t`, giữa các kiểu con trỏ không liên quan). Dễ vi phạm [strict aliasing](./pitfalls.md#strict-aliasing) nếu dereference sai kiểu.

---

## Template & Lập trình thời điểm biên dịch { #q-templates }

Xem chi tiết tại [Template & `constexpr`](./templates.md).

??? question "1. Vì sao định nghĩa hàm/lớp template thường phải đặt trong file header?"
    -   Template không phải là mã máy hoàn chỉnh mà là bản thiết kế; trình biên dịch phải thấy **đầy đủ định nghĩa** tại điểm khởi tạo (instantiation) với kiểu cụ thể `T` để sinh mã.
    -   Nếu đặt định nghĩa trong `.cpp` riêng, các TU khác chỉ thấy khai báo ở header nên sinh symbol chưa định nghĩa, dẫn tới lỗi linker `undefined reference` (trừ khi bạn dùng *explicit template instantiation* trong `.cpp` cho một tập kiểu cố định biết trước).

??? question "2. SFINAE là gì và C++20 `concepts` cải thiện điều này như thế nào?"
    -   **SFINAE** (*Substitution Failure Is Not An Error*): khi thay thế tham số template dẫn đến kiểu không hợp lệ trong chữ ký hàm (như với `std::enable_if`), compiler không báo lỗi mà chỉ loại hàm đó khỏi tập overload.
    -   **C++20 `concepts` / `requires`**: cho phép viết ràng buộc kiểu trực quan, dễ đọc, thông báo lỗi biên dịch ngắn gọn và hỗ trợ nạp chồng theo mức độ ràng buộc chặt hơn (*subsumption*) mà không cần các mẹo `enable_if` rườm rà.

??? question "3. CRTP (Curiously Recurring Template Pattern) là gì và khác đa hình động ở điểm nào?"
    -   CRTP là mẫu lớp `template <typename Derived> class Base` được kế thừa bởi `class Foo : public Base<Foo>`.
    -   Nó tạo **đa hình tĩnh (static polymorphism)**: gọi `static_cast<Derived*>(this)->impl()` được giải quyết hoàn toàn lúc biên dịch, **không tốn vptr/vtable**, cho phép trình biên dịch inline hoàn toàn. Nhược điểm: không thể lưu các `Derived` khác nhau vào cùng một `std::vector<Base*>` thuần nhất nếu không có một lớp cơ sở chung không template.

??? question "4. Phân biệt `constexpr`, `consteval` (C++20) và `constinit` (C++20)."
    -   `constexpr`: **có thể** đánh giá ở compile-time (nhưng hàm `constexpr` vẫn gọi được ở runtime); biến `constexpr` ngầm định là `const`.
    -   `consteval`: **bắt buộc** đánh giá ở compile-time (immediate function); gọi bằng giá trị runtime là lỗi biên dịch.
    -   `constinit`: **bắt buộc** biến tĩnh khởi tạo hằng ở compile-time (tránh [Static Initialization Order Fiasco](./pitfalls.md#static-init-order-fiasco)), nhưng biến vẫn **sửa được** ở runtime.

---

## STL & Cấu trúc dữ liệu chuẩn { #q-stl }

Xem chi tiết tại [Cài đặt bên trong STL](./stl-internals.md) và [Thư viện chuẩn](../csl/index.md).

??? question "1. `std::vector` tăng dung lượng ra sao? Vì sao `push_back` có độ phức tạp trung bình $O(1)$?"
    -   Khi `size() == capacity()`, `vector` cấp phát vùng nhớ mới theo hệ số nhân (thường là $2\times$ trên libstdc++/libc++ hoặc $1.5\times$ trên MSVC), di chuyển/sao chép phần tử cũ sang và hủy vùng nhớ cũ.
    -   Nhờ tăng theo cấp số nhân, tổng số lần sao chép qua $N$ lần `push_back` là $O(N)$, suy ra chi phí khấu hao (amortized) mỗi lần là $O(1)$. Nếu biết trước kích thước, gọi `reserve(n)` để tránh cấp phát lại và tránh làm hỏng iterator.

??? question "2. Khi nào nên chọn `std::unordered_map` thay cho `std::map`, và ngược lại?"
    -   `std::map` (thường cài bằng Red-Black Tree): tra cứu/chèn/xóa $O(\log N)$ ổn định, phần tử **có thứ tự** (hỗ trợ `lower_bound`, duyệt theo khoảng), không bao giờ bị rehash đột ngột, không cần hàm hash.
    -   `std::unordered_map` (hash table, thường dùng separate chaining theo yêu cầu chuẩn về pointer/reference stability): trung bình $O(1)$, xấu nhất $O(N)$ khi va chạm hash. Nhanh hơn với khóa lớn khi chỉ cần tra cứu chính xác, nhưng tốn nhiều bộ nhớ hơn cho bucket và dễ gặp độ trễ đột biến khi rehash.

??? question "3. Khác biệt giữa `push_back` và `emplace_back`? `emplace_back` có luôn nhanh hơn không?"
    -   `push_back` nhận một đối tượng đã tồn tại kiểu `T` (copy hoặc move vào container). `emplace_back` nhận tham số constructor của `T` và khởi tạo trực tiếp tại chỗ bằng placement new (tránh tạo đối tượng tạm).
    -   **Không phải lúc nào cũng nhanh hơn**: nếu bạn đã có sẵn đối tượng `T` (hoặc truyền cùng kiểu `T`), cả hai tương đương nhau; thậm chí với `std::vector` đầy bộ nhớ, `emplace_back` vẫn phải reallocate. Ngoài ra `emplace_back` có thể gọi cả `explicit` constructor, đôi khi dễ che giấu lỗi thiết kế nếu không cẩn thận.

??? question "4. Quy tắc Iterator Invalidation của `std::vector`, `std::deque`, `std::list` và `std::unordered_map`?"
    -   `std::vector`: chèn gây reallocate làm hỏng **mọi** iterator/reference/pointer; nếu không reallocate, chỉ hỏng từ vị trí chèn trở về sau; `erase` làm hỏng từ vị trí xóa trở về sau.
    -   `std::list`: chèn không làm hỏng iterator nào; xóa chỉ làm hỏng iterator trỏ đúng phần tử bị xóa.
    -   `std::unordered_map`: rehash làm hỏng **mọi iterator**, nhưng **tham chiếu và con trỏ tới phần tử vẫn hợp lệ** (đây là lý do các cài đặt chuẩn thường dùng node-based chaining thay vì open addressing).

??? question "5. SSO trong `std::string` là gì? Cẩn thận gì khi dùng `std::string_view` (C++17)?"
    -   **SSO (Small String Optimization)**: với chuỗi ngắn (thường $\le 15$ byte trên libstdc++ hoặc $\le 22$ byte trên libc++ 64-bit), `std::string` lưu trực tiếp ký tự ngay bên trong thân đối tượng trên stack thay vì cấp phát heap.
    -   `std::string_view` là góc nhìn **không sở hữu** (chỉ gồm con trỏ `const char*` và độ dài `size_t`), **không đảm bảo kết thúc bằng `'\0'`**. Rủi ro lớn nhất là **dangling view** (trỏ vào `std::string` tạm đã bị hủy) và truyền `.data()` trực tiếp cho hàm C yêu cầu null-terminated string.

---

## Đa luồng & Đồng bộ hóa { #q-concurrency }

Xem chi tiết tại [Đa luồng & Đồng bộ hóa](./concurrency.md).

??? question "1. Phân biệt `std::lock_guard`, `std::unique_lock` và `std::scoped_lock`."
    -   `std::lock_guard` (C++11): nhẹ nhất, khóa 1 mutex khi tạo và mở khi hủy (RAII); không thể `unlock()` sớm, không thể move.
    -   `std::unique_lock` (C++11): linh hoạt hơn — hỗ trợ deferred locking, `unlock()`/`lock()` thủ công, move, và **bắt buộc phải dùng với `std::condition_variable::wait`**.
    -   `std::scoped_lock` (C++17): khóa đồng thời **nhiều mutex** bằng thuật toán tránh deadlock (thay thế cho bộ đôi `std::lock` + `std::adopt_lock`).

??? question "2. Spurious wakeup trong `std::condition_variable` là gì và cách xử lý?"
    -   Hệ điều hành có thể đánh thức một luồng đang ngủ trên `condition_variable::wait` dù không có luồng nào gọi `notify_one`/`notify_all` (hoặc điều kiện đã bị luồng khác tiêu thụ mất trước khi luồng này giành lại mutex).
    -   Cách xử lý bắt buộc: luôn kiểm tra điều kiện trong **vòng lặp `while`**, tốt nhất là dùng overload nhận predicate: `cv.wait(lock, [&]{ return ready; });`.

??? question "3. Deadlock xảy ra khi nào và 3 cách phòng tránh phổ biến trong C++?"
    -   Deadlock xảy ra khi thỏa đồng thời 4 điều kiện Coffman (mutual exclusion, hold and wait, no preemption, circular wait) — điển hình là luồng A giữ `m1` chờ `m2`, còn luồng B giữ `m2` chờ `m1`.
    -   Cách phòng tránh: (1) khóa nhiều mutex cùng lúc bằng `std::scoped_lock(m1, m2)` (C++17); (2) quy ước **thứ tự khóa cố định** (lock ordering) trên toàn hệ thống; (3) giữ vùng critical section ngắn nhất có thể và tránh gọi callback của người dùng khi đang giữ lock.

??? question "4. `std::memory_order` gồm những mức chính nào? Khác biệt giữa `relaxed`, `acquire`/`release` và `seq_cst`?"
    -   `memory_order_relaxed`: chỉ đảm bảo tính nguyên tử (atomicity) của bản thân biến, **không** đảm bảo thứ tự giữa các thao tác bộ nhớ khác (phù hợp cho bộ đếm thống kê thuần túy).
    -   `memory_order_release` (ghi) + `memory_order_acquire` (đọc): tạo quan hệ *synchronizes-with* — mọi thao tác ghi trước `release` ở luồng A đều nhìn thấy được sau `acquire` ở luồng B (dùng cho cờ báo dữ liệu sẵn sàng, lock-free queue, reference counting).
    -   `memory_order_seq_cst` (mặc định): mạnh nhất — ngoài acquire/release còn có một **thứ tự toàn phần duy nhất** mà mọi luồng đều đồng thuận.

---

## Bẫy ngôn ngữ, UB & Hệ thống xây dựng { #q-pitfalls }

Xem chi tiết tại [Bẫy ngôn ngữ, UB & Quá trình biên dịch](./pitfalls.md).

??? question "1. Vì sao không được dùng `volatile` thay cho `std::atomic` trong đa luồng?"
    -   `volatile` chỉ ngăn trình biên dịch tối ưu hóa việc đọc/ghi (dùng cho thanh ghi phần cứng MMIO, `sig_atomic_t`). Nó **không** đảm bảo tính nguyên tử, **không** tạo memory barrier và **không** loại bỏ data race (vẫn là UB theo chuẩn C++). Xem [so sánh `volatile` vs `std::atomic`](./pitfalls.md#volatile-vs-atomic).

??? question "2. Tại sao move constructor nên được đánh dấu `noexcept`?"
    -   Khi `std::vector` reallocate, nó dùng `std::move_if_noexcept` để bảo toàn **strong exception guarantee**: chỉ chọn **move** nếu move constructor là `noexcept`, ngược lại sẽ âm thầm **copy** toàn bộ phần tử. Xem ví dụ chứng minh tại [Exception Safety & `noexcept`](./pitfalls.md#exception-safety).

??? question "3. Vai trò thực sự của `inline` và `extern \"C\"` là gì?"
    -   `inline`: nới lỏng [ODR](./pitfalls.md#odr-and-inline) để định nghĩa hàm (hoặc biến từ C++17) có thể đặt trong file header được `#include` ở nhiều TU mà không gây lỗi linker `multiple definition` (không phải lệnh ép compiler inline mã).
    -   `extern "C"`: tắt **name mangling** của C++ và dùng quy ước gọi hàm của C để liên kết được với mã C hoặc tra cứu ký hiệu bằng `dlsym`. Xem [Quá trình biên dịch & `extern "C"`](./pitfalls.md#compilation-and-linking).

??? question "4. Static Initialization Order Fiasco là gì và cách khắc phục?"
    -   Thứ tự khởi tạo động của các biến toàn cục / `static` ở **các translation unit khác nhau** là *unspecified*. Khắc phục bằng **Construct On First Use Idiom** (biến `static` cục bộ trong hàm truy cập — an toàn đa luồng từ C++11) hoặc `constinit` (C++20). Xem [Static Initialization Order Fiasco](./pitfalls.md#static-init-order-fiasco).

---

## Bài tập tự cài đặt (Live Coding) { #coding-implementations }

Tất cả các bài cài đặt dưới đây đều là mã nguồn đầy đủ, đã biên dịch và kiểm thử sạch với `g++ -std=c++20 -Wall -Wextra -pthread -fsanitize=address,undefined`.

### 1. `UniquePtr` tối giản { #impl-unique-ptr }

Yêu cầu: sở hữu độc quyền (RAII), cấm copy, cho phép move, hỗ trợ `get()`, `release()`, `reset()`, `operator*`, `operator->`, `explicit operator bool()`. Chú ý xử lý self-move và thứ tự `std::exchange` trước khi `delete` trong `reset()` để tránh lỗi re-entrancy khi destructor của `T` truy cập ngược lại chính `UniquePtr`.

```cpp
#include <cstddef>
#include <iostream>
#include <utility>

template <typename T>
class UniquePtr {
 public:
  constexpr UniquePtr() noexcept = default;
  constexpr UniquePtr(std::nullptr_t) noexcept : ptr_(nullptr) {}
  explicit UniquePtr(T* ptr) noexcept : ptr_(ptr) {}

  ~UniquePtr() { delete ptr_; }

  // Cam copy
  UniquePtr(const UniquePtr&) = delete;
  UniquePtr& operator=(const UniquePtr&) = delete;

  // Cho phep move
  UniquePtr(UniquePtr&& other) noexcept : ptr_(other.release()) {}

  UniquePtr& operator=(UniquePtr&& other) noexcept {
    if (this != &other) {
      reset(other.release());
    }
    return *this;
  }

  T* get() const noexcept { return ptr_; }
  T& operator*() const noexcept { return *ptr_; }
  T* operator->() const noexcept { return ptr_; }
  explicit operator bool() const noexcept { return ptr_ != nullptr; }

  T* release() noexcept { return std::exchange(ptr_, nullptr); }

  void reset(T* new_ptr = nullptr) noexcept {
    T* old = std::exchange(ptr_, new_ptr);
    delete old;  // Xoa sau khi cap nhat ptr_ de tranh re-entrancy bug
  }

 private:
  T* ptr_ = nullptr;
};

struct Resource {
  int id;
  explicit Resource(int id) : id(id) { std::cout << "Acquire " << id << '\n'; }
  ~Resource() { std::cout << "Release " << id << '\n'; }
};

int main() {
  UniquePtr<Resource> p1(new Resource(1));
  UniquePtr<Resource> p2 = std::move(p1);
  std::cout << "p1 valid: " << static_cast<bool>(p1)
            << ", p2->id: " << p2->id << '\n';
  p2.reset(new Resource(2));
}
```

**Output**

```text
Acquire 1
p1 valid: 0, p2->id: 1
Acquire 2
Release 1
Release 2
```

---

### 2. `SharedPtr` tối giản với Control Block { #impl-shared-ptr }

Yêu cầu: chia sẻ quyền sở hữu bằng bộ đếm tham chiếu nguyên tử (`std::atomic<std::size_t>`) nằm trong `ControlBlock` trên heap. Điểm ghi điểm trong phỏng vấn: xử lý rò rỉ nếu `new ControlBlock` ném `std::bad_alloc`, dùng `memory_order_relaxed` khi tăng đếm và `memory_order_acq_rel` khi giảm đếm (đảm bảo mọi truy cập `*ptr_` ở luồng khác xảy ra trước `delete ptr_`), và dùng copy-and-swap cho `operator=`.

```cpp
#include <atomic>
#include <cstddef>
#include <iostream>
#include <utility>

template <typename T>
class SharedPtr {
 public:
  constexpr SharedPtr() noexcept = default;
  constexpr SharedPtr(std::nullptr_t) noexcept {}

  explicit SharedPtr(T* ptr) : ptr_(ptr) {
    if (ptr_) {
      try {
        ctrl_ = new ControlBlock{1};
      } catch (...) {
        delete ptr_;
        throw;
      }
    }
  }

  SharedPtr(const SharedPtr& other) noexcept
      : ptr_(other.ptr_), ctrl_(other.ctrl_) {
    if (ctrl_) {
      ctrl_->strong_count.fetch_add(1, std::memory_order_relaxed);
    }
  }

  SharedPtr(SharedPtr&& other) noexcept
      : ptr_(std::exchange(other.ptr_, nullptr)),
        ctrl_(std::exchange(other.ctrl_, nullptr)) {}

  // Copy-and-swap xu ly gon ca copy assignment, move assignment va self-assignment.
  SharedPtr& operator=(SharedPtr other) noexcept {
    swap(other);
    return *this;
  }

  ~SharedPtr() { release(); }

  T* get() const noexcept { return ptr_; }
  T& operator*() const noexcept { return *ptr_; }
  T* operator->() const noexcept { return ptr_; }
  explicit operator bool() const noexcept { return ptr_ != nullptr; }

  std::size_t use_count() const noexcept {
    return ctrl_ ? ctrl_->strong_count.load(std::memory_order_relaxed) : 0;
  }

  void reset(T* new_ptr = nullptr) {
    SharedPtr tmp(new_ptr);
    swap(tmp);
  }

  void swap(SharedPtr& other) noexcept {
    std::swap(ptr_, other.ptr_);
    std::swap(ctrl_, other.ctrl_);
  }

 private:
  struct ControlBlock {
    std::atomic<std::size_t> strong_count;
  };

  void release() noexcept {
    if (!ctrl_) return;
    // acq_rel dam bao moi thao tac tren *ptr_ o luong khac xay ra truoc delete.
    if (ctrl_->strong_count.fetch_sub(1, std::memory_order_acq_rel) == 1) {
      delete ptr_;
      delete ctrl_;
    }
    ptr_ = nullptr;
    ctrl_ = nullptr;
  }

  T* ptr_ = nullptr;
  ControlBlock* ctrl_ = nullptr;
};

int main() {
  SharedPtr<int> a(new int(42));
  {
    SharedPtr<int> b = a;
    std::cout << "value=" << *b << " count=" << a.use_count() << '\n';
  }
  std::cout << "after scope count=" << a.use_count() << '\n';
  SharedPtr<int> c = std::move(a);
  std::cout << "a count=" << a.use_count()
            << " c count=" << c.use_count() << '\n';
}
```

**Output**

```text
value=42 count=2
after scope count=1
a count=0 c count=1
```

---

### 3. Lớp `String` với Rule of 5 và Copy-and-Swap { #impl-string }

Yêu cầu: quản lý bộ đệm `char*` kết thúc bằng `'\0'`, cài đủ Rule of 5 (sử dụng unifying `operator=(String other)` theo mẫu Copy-and-Swap để đạt **strong exception guarantee** và tự xử lý self-assignment), move constructor `noexcept`, và giữ bất biến `c_str()` luôn trả về chuỗi C hợp lệ ngay cả sau khi bị move.

```cpp
#include <cstddef>
#include <cstring>
#include <iostream>
#include <utility>

class String {
 public:
  String() : size_(0), data_(new char[1]{'\0'}) {}

  String(const char* s) {
    if (!s) {
      size_ = 0;
      data_ = new char[1]{'\0'};
    } else {
      size_ = std::strlen(s);
      data_ = new char[size_ + 1];
      std::memcpy(data_, s, size_ + 1);
    }
  }

  // Copy constructor
  String(const String& other) : size_(other.size_), data_(new char[size_ + 1]) {
    std::memcpy(data_, other.data_, size_ + 1);
  }

  // Move constructor (noexcept de STL container uu tien move)
  String(String&& other) noexcept
      : size_(std::exchange(other.size_, 0)),
        data_(std::exchange(other.data_, nullptr)) {}

  // Unifying assignment operator (Copy-and-Swap):
  // Strong exception guarantee & tu xu ly self-assignment.
  String& operator=(String other) noexcept {
    swap(other);
    return *this;
  }

  ~String() { delete[] data_; }

  void swap(String& other) noexcept {
    std::swap(size_, other.size_);
    std::swap(data_, other.data_);
  }

  std::size_t size() const noexcept { return size_; }
  const char* c_str() const noexcept { return data_ ? data_ : ""; }

 private:
  std::size_t size_;
  char* data_;
};

int main() {
  String s1("hello");
  String s2 = s1;             // Copy
  String s3 = std::move(s1);  // Move
  s2 = String("world");       // Move-assign qua copy-and-swap
  std::cout << "s1=\"" << s1.c_str() << "\" s2=\"" << s2.c_str()
            << "\" s3=\"" << s3.c_str() << "\"\n";
}
```

**Output**

```text
s1="" s2="world" s3="hello"
```

---

### 4. LRU Cache với `std::list` và `std::unordered_map` { #impl-lru-cache }

Yêu cầu: cả `get(key)` và `put(key, value)` đều đạt $O(1)$ trung bình. Dùng `std::list` lưu cặp `(key, value)` theo thứ tự từ mới dùng nhất (đầu danh sách) đến ít dùng nhất (cuối danh sách), và `std::unordered_map` ánh xạ `key` sang `std::list::iterator`. Điểm quan trọng: dùng `std::list::splice` để đưa node lên đầu trong $O(1)$ mà **không cấp phát lại bộ nhớ** và **không làm hỏng iterator** đã lưu trong map.

```cpp
#include <cstddef>
#include <iostream>
#include <list>
#include <optional>
#include <unordered_map>
#include <utility>

template <typename K, typename V>
class LRUCache {
 public:
  explicit LRUCache(std::size_t capacity) : capacity_(capacity) {}

  std::optional<V> get(const K& key) {
    auto it = index_.find(key);
    if (it == index_.end()) return std::nullopt;
    // Chuyen node len dau list trong O(1), khong cap phat lai va khong lam hong iterator.
    items_.splice(items_.begin(), items_, it->second);
    return it->second->second;
  }

  void put(const K& key, V value) {
    if (capacity_ == 0) return;

    auto it = index_.find(key);
    if (it != index_.end()) {
      it->second->second = std::move(value);
      items_.splice(items_.begin(), items_, it->second);
      return;
    }

    if (items_.size() == capacity_) {
      index_.erase(items_.back().first);
      items_.pop_back();
    }
    items_.emplace_front(key, std::move(value));
    index_[items_.front().first] = items_.begin();
  }

 private:
  using Node = std::pair<K, V>;
  std::size_t capacity_;
  std::list<Node> items_;  // Dau: moi dung nhat (MRU), cuoi: it dung nhat (LRU)
  std::unordered_map<K, typename std::list<Node>::iterator> index_;
};

int main() {
  LRUCache<int, int> cache(2);
  cache.put(1, 10);
  cache.put(2, 20);
  std::cout << "get(1)=" << cache.get(1).value_or(-1) << '\n';
  cache.put(3, 30);  // Day key 2 (LRU) ra khoi cache
  std::cout << "get(2)=" << cache.get(2).value_or(-1) << '\n';
  std::cout << "get(3)=" << cache.get(3).value_or(-1) << '\n';
}
```

**Output**

```text
get(1)=10
get(2)=-1
get(3)=30
```

---

### 5. Thread-Safe Bounded Queue với `std::condition_variable` { #impl-bounded-queue }

Yêu cầu: hàng đợi đa luồng có dung lượng giới hạn (mô hình Producer-Consumer), chặn khi đầy/rỗng, chống spurious wakeup bằng predicate, mở khóa trước khi `notify_one()` để tránh luồng vừa thức dậy lại bị chặn ngay trên mutex, và hỗ trợ `close()` để kết thúc luồng consumer gọn gàng (graceful shutdown).

```cpp
#include <condition_variable>
#include <cstddef>
#include <deque>
#include <iostream>
#include <mutex>
#include <optional>
#include <thread>
#include <utility>

template <typename T>
class BoundedQueue {
 public:
  explicit BoundedQueue(std::size_t capacity) : capacity_(capacity) {}

  bool push(T item) {
    std::unique_lock<std::mutex> lock(mu_);
    not_full_.wait(lock, [this] { return closed_ || q_.size() < capacity_; });
    if (closed_) return false;
    q_.push_back(std::move(item));
    lock.unlock();
    not_empty_.notify_one();
    return true;
  }

  std::optional<T> pop() {
    std::unique_lock<std::mutex> lock(mu_);
    not_empty_.wait(lock, [this] { return closed_ || !q_.empty(); });
    if (q_.empty()) return std::nullopt;  // Da dong va het phan tu
    T item = std::move(q_.front());
    q_.pop_front();
    lock.unlock();
    not_full_.notify_one();
    return item;
  }

  void close() {
    {
      std::lock_guard<std::mutex> lock(mu_);
      closed_ = true;
    }
    not_empty_.notify_all();
    not_full_.notify_all();
  }

 private:
  std::size_t capacity_;
  std::deque<T> q_;
  bool closed_ = false;
  std::mutex mu_;
  std::condition_variable not_empty_;
  std::condition_variable not_full_;
};

int main() {
  BoundedQueue<int> q(2);

  std::thread producer([&] {
    for (int i = 1; i <= 5; ++i) {
      q.push(i);
    }
    q.close();
  });

  int sum = 0;
  std::thread consumer([&] {
    while (auto val = q.pop()) {
      sum += *val;
    }
  });

  producer.join();
  consumer.join();
  std::cout << "sum=" << sum << '\n';
}
```

**Output**

```text
sum=15
```

---

### 6. `Vector` tối giản với Placement New { #impl-vector }

Yêu cầu: tách biệt **cấp phát bộ nhớ thô** (`::operator new` có tính tới `alignof(T)`, C++17) khỏi **khởi tạo đối tượng** (**placement new** `::new (addr) T(...)`) để không đòi hỏi `T` phải default-constructible. Khi `reserve()`, dùng `std::move_if_noexcept` và dọn dẹp các phần tử đã khởi tạo nếu có ngoại lệ để đạt **strong exception guarantee**.

```cpp
#include <cstddef>
#include <iostream>
#include <new>
#include <string>
#include <utility>

template <typename T>
class Vector {
 public:
  Vector() noexcept = default;

  Vector(const Vector& other) {
    reserve(other.size_);
    for (std::size_t i = 0; i < other.size_; ++i) {
      emplace_back(other.data_[i]);
    }
  }

  Vector(Vector&& other) noexcept
      : data_(std::exchange(other.data_, nullptr)),
        size_(std::exchange(other.size_, 0)),
        cap_(std::exchange(other.cap_, 0)) {}

  Vector& operator=(Vector other) noexcept {
    swap(other);
    return *this;
  }

  ~Vector() {
    clear();
    deallocate(data_);
  }

  void swap(Vector& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(cap_, other.cap_);
  }

  void reserve(std::size_t new_cap) {
    if (new_cap <= cap_) return;
    T* new_data = allocate(new_cap);
    std::size_t built = 0;
    try {
      for (; built < size_; ++built) {
        // Placement new: khoi tao doi tuong tren vung nho tho.
        ::new (static_cast<void*>(new_data + built))
            T(std::move_if_noexcept(data_[built]));
      }
    } catch (...) {
      for (std::size_t i = 0; i < built; ++i) {
        new_data[i].~T();
      }
      deallocate(new_data);
      throw;
    }
    destroy_range(data_, size_);
    deallocate(data_);
    data_ = new_data;
    cap_ = new_cap;
  }

  template <typename... Args>
  T& emplace_back(Args&&... args) {
    if (size_ == cap_) {
      reserve(cap_ == 0 ? 1 : cap_ * 2);
    }
    T* elem = ::new (static_cast<void*>(data_ + size_))
        T(std::forward<Args>(args)...);
    ++size_;
    return *elem;
  }

  void push_back(const T& value) { emplace_back(value); }
  void push_back(T&& value) { emplace_back(std::move(value)); }

  void pop_back() noexcept {
    --size_;
    data_[size_].~T();
  }

  void clear() noexcept {
    destroy_range(data_, size_);
    size_ = 0;
  }

  std::size_t size() const noexcept { return size_; }
  std::size_t capacity() const noexcept { return cap_; }
  T& operator[](std::size_t i) noexcept { return data_[i]; }
  const T& operator[](std::size_t i) const noexcept { return data_[i]; }

 private:
  static T* allocate(std::size_t n) {
    return static_cast<T*>(
        ::operator new(n * sizeof(T), std::align_val_t{alignof(T)}));
  }

  static void deallocate(T* ptr) noexcept {
    if (ptr) {
      ::operator delete(ptr, std::align_val_t{alignof(T)});
    }
  }

  static void destroy_range(T* ptr, std::size_t n) noexcept {
    for (std::size_t i = n; i > 0; --i) {
      ptr[i - 1].~T();
    }
  }

  T* data_ = nullptr;
  std::size_t size_ = 0;
  std::size_t cap_ = 0;
};

int main() {
  Vector<std::string> v;
  v.push_back("alpha");
  v.emplace_back(3, 'b');
  v.push_back("gamma");
  Vector<std::string> copy = v;
  copy.pop_back();
  std::cout << "v.size=" << v.size() << " cap=" << v.capacity() << " -> ";
  for (std::size_t i = 0; i < v.size(); ++i) std::cout << v[i] << ' ';
  std::cout << "\ncopy.size=" << copy.size() << '\n';
}
```

**Output**

```text
v.size=3 cap=4 -> alpha bbb gamma 
copy.size=2
```

!!! note "Mở rộng trong phỏng vấn"
    Nếu người phỏng vấn hỏi trường hợp biên `v.push_back(v[0])` khi `size_ == cap_`: việc gọi `reserve()` trước sẽ giải phóng mảng cũ khiến tham chiếu `v[0]` trở thành dangling trước khi khởi tạo phần tử mới. Bản `std::vector` chuẩn giải quyết bằng cách khởi tạo phần tử mới vào vùng nhớ mới *trước* khi hủy mảng cũ.

---

## Tài liệu tham khảo { #references }

-   [C++ Core Guidelines — isocpp.github.io](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
-   [Smart pointers (`<memory>`) — cppreference.com](https://en.cppreference.com/w/cpp/memory)
-   [`std::condition_variable` — cppreference.com](https://en.cppreference.com/w/cpp/thread/condition_variable)
-   [Placement `new` — cppreference.com](https://en.cppreference.com/w/cpp/language/new#Placement_new)
-   [`std::move_if_noexcept` — cppreference.com](https://en.cppreference.com/w/cpp/utility/move_if_noexcept)
