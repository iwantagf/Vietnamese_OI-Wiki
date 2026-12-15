Chuyên mục này tổng hợp kiến thức **C++ hiện đại (C++11–C++20)** theo góc nhìn **Software Engineer** khi phỏng vấn kỹ thuật, khác với phần [C++ cho lập trình thi đấu](../index.md) tập trung vào tốc độ cài đặt thuật toán.

Nội dung được trình bày theo phong cách tài liệu tham khảo (tương tự [cplusplus.com](https://cplusplus.com/) và [cppreference.com](https://en.cppreference.com/)): mỗi mục nêu rõ khai báo/header/phiên bản chuẩn, cơ chế hoạt động bên dưới, ví dụ tự biên dịch được, độ phức tạp/chi phí, lỗi thường gặp và các câu hỏi phỏng vấn xoay quanh chủ đề đó.

## Bố cục chuyên mục

| Chủ đề | Nội dung chính |
| --- | --- |
| [Quản lý bộ nhớ & Smart Pointer](./memory.md) | Stack vs Heap, vòng đời đối tượng, RAII, `unique_ptr`, `shared_ptr`, `weak_ptr`, `make_unique`/`make_shared`, custom deleter, memory leak & dangling pointer, alignment & padding |
| [Hàm đặc biệt & Move Semantics](./special-members.md) | 6 special member functions, Rule of 0 / 3 / 5, copy-and-swap, lvalue/rvalue, `std::move`, `std::forward`, perfect forwarding, copy elision (RVO/NRVO) |
| [OOP & Đa hình](./oop.md) | `virtual`, `vtable`/`vptr`, virtual destructor, `override`/`final`, object slicing, đa kế thừa & diamond problem (`virtual` inheritance), 4 loại cast, RTTI (`dynamic_cast`, `typeid`) |
| [Template & Lập trình tổng quát](./templates.md) | Function/class template, specialization, variadic template & fold expression, SFINAE, `std::enable_if`, `if constexpr`, type traits, Concepts (C++20), CRTP |
| [Cấu trúc bên trong STL](./stl-internals.md) | Cài đặt nội bộ và bảng độ phức tạp của container, iterator invalidation, `emplace` vs `push`, `reserve` vs `resize`, `map` vs `unordered_map`, custom hash/comparator, `std::string` (SSO), `std::string_view`, `std::optional`, `std::variant` |
| [Đa luồng & Đồng thời](./concurrency.md) | `std::thread`/`std::jthread`, `mutex`, `lock_guard`/`unique_lock`/`scoped_lock`, `condition_variable` (spurious wakeup), `std::atomic`, memory order, data race & deadlock, `future`/`promise`/`async`, thread-safe singleton |
| [Cạm bẫy, UB & Quá trình biên dịch](./pitfalls.md) | Undefined Behavior (UB), signed overflow, strict aliasing, static initialization order fiasco, ODR & `inline`, linkage (`static`/`extern`), `volatile` vs `atomic`, exception safety & `noexcept`, các từ khóa hay hỏi, quy trình biên dịch & name mangling |
| [Bộ câu hỏi phỏng vấn & Tự cài đặt](./questions.md) | Câu hỏi lý thuyết thường gặp (có đáp án thu gọn) và 6 bài tự cài đặt kinh điển (`unique_ptr`, `shared_ptr`, `String`, LRU Cache, Thread-safe Bounded Queue, `Vector`) |

## Cách dùng khi ôn phỏng vấn

-   **Ôn nền tảng**: đọc lần lượt từ [Quản lý bộ nhớ](./memory.md) → [Hàm đặc biệt & Move Semantics](./special-members.md) → [OOP & Đa hình](./oop.md). Đây là 3 mảng xuất hiện ở gần như mọi vòng phỏng vấn C++ (từ Junior đến Senior).
-   **Ôn hiệu năng & hệ thống**: đọc [Cấu trúc bên trong STL](./stl-internals.md), [Đa luồng & Đồng thời](./concurrency.md) và [Cạm bẫy & UB](./pitfalls.md).
-   **Ôn C++ hiện đại & thư viện**: đọc [Template & Lập trình tổng quát](./templates.md).
-   **Tự kiểm tra & luyện live coding**: làm [Bộ câu hỏi phỏng vấn & Tự cài đặt](./questions.md) trước khi mở đáp án.

## Kiến thức liên quan trong Wiki

Một số khái niệm cú pháp cơ bản đã có sẵn trong phần [Ngôn ngữ lập trình](../index.md):

-   [Lớp (Class)](../class.md), [Con trỏ](../pointer.md), [Tham chiếu](../reference.md), [Hằng số (`const`)](../const.md)
-   [Value Category](../value-category.md), [Biểu thức Lambda](../lambda.md), [Tính năng C++ mới](../new.md)
-   [Tổng quan Thư viện chuẩn C++ (STL)](../csl/index.md)

## Tài liệu tham khảo chung

-   [cppreference.com](https://en.cppreference.com/w/cpp) — tài liệu tham chiếu đầy đủ và chính xác nhất về chuẩn C++.
-   [cplusplus.com](https://cplusplus.com/reference/) — tài liệu tham chiếu trực quan, dễ tra cứu.
-   [C++ Core Guidelines (isocpp)](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) — quy chuẩn viết C++ hiện đại do Bjarne Stroustrup và Herb Sutter biên soạn.
-   Scott Meyers, *Effective Modern C++* (O'Reilly, 2014).
-   Anthony Williams, *C++ Concurrency in Action*, 2nd Edition (Manning, 2019).
