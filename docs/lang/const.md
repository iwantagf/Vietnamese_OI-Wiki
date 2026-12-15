C++ định nghĩa một hệ thống hoàn chỉnh các phương pháp khai báo đại lượng chỉ đọc; mọi biến được bổ nghĩa bởi `const` đều là đại lượng chỉ đọc, trình biên dịch sẽ kiểm tra xung đột ở thời điểm biên dịch để tránh việc sửa đổi đại lượng chỉ đọc, đồng thời cũng có thể thực hiện một số tối ưu hóa.

Thông thường nên dùng `const` để bổ nghĩa cho biến và tham số bất cứ khi nào có thể nhằm nâng cao tính vững chắc (robustness) của mã nguồn.

## Bộ định tính kiểu `const`

### Hằng số

Biến được bổ nghĩa bởi `const` không thể thay đổi giá trị sau khi khởi tạo.

```cpp
const int a = 0;  // Kiểu của a là const int

// a = 1; // Không thể sửa đổi hằng số
```

### Tham chiếu hằng, con trỏ hằng

Cả tham chiếu hằng và con trỏ hằng đều hạn chế việc sửa đổi giá trị mà chúng trỏ tới.

```cpp
int a = 0;
const int b = 0;

int *p1 = &a;
*p1 = 1;
const int *p2 = &a;
// *p2 = 2; // Không thể sửa đổi biến thông qua con trỏ hằng
// int *p3 = &b; // Không thể dùng int* để trỏ tới biến const int
const int *p4 = &b;

int &r1 = a;
r1 = 1;
const int &r2 = a;
// r2 = 2; // Không thể sửa đổi biến thông qua tham chiếu hằng
// int &p3 = b; // Không thể dùng int& để tham chiếu tới biến const int
const int &r4 = b;
```

Ngoài ra cần phân biệt con trỏ hằng (`const t*`) và hằng con trỏ (`t* const`), ví dụ như các khai báo dưới đây:

```cpp
int* const p1;  // Hằng con trỏ, sau khi khởi tạo không thể đổi địa chỉ trỏ tới,
                // có thể thay đổi giá trị tại địa chỉ đó
const int* p2;  // Con trỏ hằng, giá trị khi giải tham chiếu không thể sửa, có
                // thể trỏ tới biến int khác
const int* const p3;  // Hằng con trỏ hằng, cả giá trị lẫn địa chỉ trỏ tới đều
                      // không thể thay đổi

// Dùng bí danh (alias) có thể cải thiện đáng kể khả năng đọc hiểu
using const_int = const int;
using ptr_to_const_int = const_int*;
using const_ptr_to_const_int = const ptr_to_const_int;
```

Việc sử dụng `const` để giới hạn kiểu tham số trong hàm giúp tránh việc biến bị sửa đổi nhầm lẫn, đồng thời tăng tính dễ đọc cho mã nguồn.

```cpp
void sum(const std::vector<int> &data, int &total) {
  for (auto iter = data.begin(); iter != data.end(); ++iter)
    total +=
        *iter;  // iter là iterator, kiểu sau khi giải tham chiếu là const int
}
```

## Hàm thành viên `const`

Hàm thành viên được bổ nghĩa `const` trong một kiểu dữ liệu có thể hạn chế việc sửa đổi các thành viên của đối tượng.

```cpp
#include <iostream>

struct ConstMember {
  int s = 0;

  void func() { std::cout << "General Function" << std::endl; }

  void constFunc1() const { std::cout << "Const Function 1" << std::endl; }

  void constFunc2(int ss) const {
    // func(); // Hàm thành viên const không thể gọi hàm thành viên không phải
    // const
    constFunc1();

    // s = ss; // Hàm thành viên const không thể sửa đổi biến thành viên
  }
};

int main() {
  int b = 1;
  ConstMember c{};
  const ConstMember d = c;
  // d.func(); // Đối tượng hằng không thể gọi hàm thành viên không phải const
  d.constFunc2(b);
  return 0;
}
```

## Biểu thức hằng `constexpr` (C++11)

Biểu thức hằng là biểu thức có thể tính ra kết quả ngay tại thời điểm biên dịch; `constexpr` yêu cầu trình biên dịch có thể tính được giá trị của hàm hoặc biến ở thời điểm biên dịch.

Việc tính toán ở thời điểm biên dịch cho phép tối ưu hóa tốt hơn, chẳng hạn như mã hóa cứng kết quả vào mã hợp ngữ (assembly), loại bỏ chi phí tính toán khi chạy chương trình. Khác với tối ưu hóa do `const` mang lại, khi biến được bổ nghĩa bởi `constexpr` thỏa mãn điều kiện của biểu thức hằng, trình biên dịch bắt buộc phải tính ra kết quả ở thời điểm biên dịch chứ không phải lúc chạy.

???+ note "Cách hiểu trực quan hơn là coi `const` là 'chỉ đọc' (read-only), còn `constexpr` là 'bất biến' (immutable)"
    ```cpp
    constexpr int a = 10;  // Định nghĩa trực tiếp hằng số
    
    constexpr int FivePlus(int x) { return 5 + x; }
    
    void test(const int x) {
      std::array<int, x> c1;  // Lỗi, x không thể biết trước ở thời điểm biên dịch
      std::array<int, FivePlus(6)>
          c2;  // Hợp lệ, FivePlus có thể biết ở thời điểm biên dịch
    }
    ```

Ví dụ sau minh họa sự khác biệt giữa `const` và `constexpr`: đoạn mã tính dãy Fibonacci bằng đệ quy và xuất kết quả ra luồng chuẩn.

???+ note "Cài đặt"
    ```cpp
    #include <iostream>
    
    using namespace std;
    
    constexpr unsigned fib0(unsigned n) {
      return n <= 1 ? 1 : (fib0(n - 1) + fib0(n - 2));
    }
    
    unsigned fib1(unsigned n) { return n <= 1 ? 1 : (fib1(n - 1) + fib1(n - 2)); }
    
    int main() {
      constexpr auto v0 = fib0(9);
      const auto v1 = fib1(9);
    
      cout << v0;
      cout << ' ';
      cout << v1;
    }
    ```

???+ note "Mã hợp ngữ có thể sinh ra sau khi biên dịch (sử dụng Compiler Explorer, Clang 19)"
    ```nasm
    fib1(unsigned int):
            push    r14
            push    rbx
            push    rax
            mov     ebx, 1
            cmp     edi, 2
            jb      .LBB0_4
            mov     r14d, edi
            xor     ebx, ebx
    .LBB0_2:
            lea     edi, [r14 - 1]
            call    fib1(unsigned int)
            add     r14d, -2
            add     ebx, eax
            cmp     r14d, 1
            ja      .LBB0_2
            inc     ebx
    .LBB0_4:
            mov     eax, ebx
            add     rsp, 8
            pop     rbx
            pop     r14
            ret
    
    main:
            push    r14
            push    rbx
            push    rax
            mov     edi, 9
            call    fib1(unsigned int) # Khởi tạo `v1` đã thực hiện lời gọi hàm
            mov     ebx, eax
            mov     r14, qword ptr [rip + std::__1::cout@GOTPCREL]
            mov     rdi, r14
            mov     esi, 55 # `v0` đã được thay thế bằng kết quả tính toán cuối cùng
            call    std::__1::basic_ostream<char, std::__1::char_traits<char>>::operator<<(unsigned int)@PLT
            mov     byte ptr [rsp + 7], 32
            lea     rsi, [rsp + 7]
            mov     edx, 1
            mov     rdi, r14
            call    std::__1::basic_ostream<char, std::__1::char_traits<char>>& std::__1::__put_character_sequence[abi:ne200000]<char, std::__1::char_traits<char>>(std::__1::basic_ostream<char, std::__1::char_traits<char>>&, char const*, unsigned long)
            mov     rdi, r14
            mov     esi, ebx # Đọc giá trị của biến
            call    std::__1::basic_ostream<char, std::__1::char_traits<char>>::operator<<(unsigned int)@PLT
            xor     eax, eax
            add     rsp, 8
            pop     rbx
            pop     r14
            ret
    ```

Hàm `fib0` được bổ nghĩa `constexpr` sử dụng tham số hằng tại vị trí gọi duy nhất, khiến toàn bộ hàm chỉ chạy ở thời điểm biên dịch. Do hàm không cần thực thi lúc chạy chương trình, trình biên dịch nhận thấy không cần sinh mã hợp ngữ cho nó.

Đồng thời có thể thấy trong mã hợp ngữ, `v0` không có đoạn mã khởi tạo; trong phần mã gọi `cout` để xuất `v0`, giá trị của `v0` đã được thay thế bằng kết quả tính toán cuối cùng, chứng tỏ giá trị biến đã được tính sẵn ở thời điểm biên dịch và phép tính lúc chạy đã được tối ưu hóa bỏ đi.
Trong khi đó, việc khởi tạo `v1` vẫn là lời gọi đệ quy `fib1` thông thường.

Vì vậy `constexpr` có thể thay thế các hằng số định nghĩa bằng macro, tránh được [rủi ro của định nghĩa macro](./basic.md#lệnh-define).

Trong các bài toán thuật toán, có thể dùng `constexpr` để lưu các biến có kích thước dữ liệu nhỏ nhằm loại bỏ chi phí tính toán tương ứng khi chạy. Đặc biệt phổ biến trong kỹ thuật "[lập bảng (tính trước)](../contest/dictionary.md)", sử dụng các container như mảng được bổ nghĩa `constexpr` để lưu đáp án.

???+ note "Khối lượng tính toán ở thời điểm biên dịch quá lớn sẽ gây lỗi biên dịch"
    Trình biên dịch sẽ giới hạn chi phí tính toán ở thời điểm biên dịch. Nếu khối lượng tính toán quá lớn dẫn đến không thể biên dịch thành công, nên cân nhắc sử dụng `const`.
    
    ```cpp
    #include <iostream>
    
    using namespace std;
    
    constexpr unsigned long long fib(unsigned long long i) {
      return i <= 2 ? i : fib(i - 2) + fib(i - 1);
    }
    
    int main() {
      // constexpr auto v = fib(32); evaluation exceeded maximum depth
      const auto v = fib(32);
      cout << v;
      return 0;
    }
    ```

???+ note "Lỗi biên dịch do Clang đưa ra khi dùng constexpr"
    ```text
    <source>:10:20: error: constexpr variable 'v' must be initialized by a constant expression
        10 |     constexpr auto v = fib(32);
           |                    ^   ~~~~~~~~~~~~
    <source>:6:25: note: constexpr evaluation exceeded maximum depth of 512 calls
        6 |     return i <= 2 ? i : fib(i - 2) + fib(i - 1);
          |                         ^
    <source>:6:25: note: in call to 'fib(32)'
        6 |     return i <= 2 ? i : fib(i - 2) + fib(i - 1);
          |                         ^~~~~~~~~~
    <source>:6:25: note: in call to ...
    ```

## Tài liệu tham khảo

-   [Từ khóa C++ — const](https://zh.cppreference.com/w/cpp/keyword/const)
-   [Từ khóa C++ — constexpr](https://zh.cppreference.com/w/cpp/keyword/constexpr)
