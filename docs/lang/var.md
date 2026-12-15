## Kiểu dữ liệu

Hệ thống kiểu của C++ bao gồm các phần sau:

1.  Kiểu cơ bản (trong ngoặc là từ khóa đại diện / kiểu đại diện)
    1.  Kiểu không xác định / kiểu `void` (`void`)
    2.  (Từ C++11) Kiểu con trỏ rỗng (`std::nullptr_t`)
    3.  Kiểu số học
        1.  Kiểu số nguyên (`int`)
        2.  Kiểu Boolean / kiểu `bool` (`bool`)
        3.  Kiểu ký tự (`char`)
        4.  Kiểu dấu phẩy động (`float`, `double`)
2.  Kiểu phức hợp[^note11]

### Kiểu Boolean

Một biến kiểu `bool` chỉ có thể nhận một trong hai giá trị: `true` và `false`.

Thông thường, một biến kiểu `bool` chiếm $1$ byte (thông thường, $1$ byte = $8$ bit) bộ nhớ.

???+ tip "Mẹo"
    Có thể lấy số bit của một byte thông qua hằng số macro `CHAR_BIT` trong tệp tiêu đề `<climits>` (C++) / `<limits.h>` (C).

???+ note "Kiểu Boolean trong ngôn ngữ C"
    Xem thêm [Sự khác biệt giữa C++ và các ngôn ngữ phổ biến khác - bool](./cpp-other-langs.md#bool).
    
    Ngôn ngữ C ban đầu không có kiểu Boolean, mãi đến chuẩn C99 mới đưa từ khóa `_Bool` vào làm kiểu Boolean, và coi nó là một kiểu số nguyên không dấu.
    
    ???+ note "Ghi chú"
        Kiểu `bool` trong ngôn ngữ C từ chuẩn C23 trở đi không còn được định nghĩa bằng giá trị bằng 0 và khác 0 của kiểu số nguyên nữa, mà được định nghĩa là kiểu đủ để lưu trữ hai hằng số `true` và `false`.
    
    Để thuận tiện khi sử dụng, `stdbool.h` cung cấp ba macro `bool`, `true`, `false`, được định nghĩa như sau:
    
    ```c
    #define bool _Bool
    #define true 1
    #define false 0
    ```
    
    Các macro này đã bị loại bỏ trong C23, và từ C23 trở đi đưa `true`, `false` và `bool` vào làm từ khóa, đồng thời vẫn giữ lại `_Bool` như một cách viết thay thế[^note10].
    
    Ngoài ra, từ C23 trở đi còn có thể lấy độ rộng bit của kiểu Boolean thông qua hằng số macro `BOOL_WIDTH` trong `<limits.h>`.

### Kiểu số nguyên

Dùng để lưu trữ số nguyên. Kiểu số nguyên cơ bản nhất là `int`.

???+ warning "Chú ý"
    Vì lý do lịch sử, C++ coi kiểu Boolean và kiểu ký tự là các kiểu số nguyên đặc biệt.
    
    Trong hầu hết mọi trường hợp, **không nên** sử dụng các kiểu ký tự ngoài `signed char` và `unsigned char` như kiểu số nguyên.

Các kiểu số nguyên thông thường có 5 mức theo độ rộng bit: `char`, `short`, `int`, `long`, `long long`.

Chuẩn C++ đảm bảo `1 == sizeof(char) <= sizeof(short) <= sizeof(int) <= sizeof(long) <= sizeof(long long)`

Vì lý do lịch sử, độ rộng bit của kiểu số nguyên có nhiều mô hình phổ biến khác nhau; để giải quyết vấn đề này, C99/C++11 đã giới thiệu [Kiểu số nguyên độ rộng cố định](#kiểu-số-nguyên-độ-rộng-cố-định).

???+ note "Kích thước của kiểu `int`"
    Trong chuẩn C++, quy định số bit của `int` **ít nhất** là $16$ bit.
    
    Trên thực tế, ở đại đa số các nền tảng hiện nay, số bit của `int` đều là $32$ bit.

Có thể dùng các từ khóa sau để bổ nghĩa cho `int`:

Tính dấu:

-   `signed`: biểu thị số nguyên có dấu (mặc định);
-   `unsigned`: biểu thị số nguyên không dấu.

Kích thước:

-   `short`: biểu thị số nguyên **ít nhất** $16$ bit;
-   `long`: biểu thị số nguyên **ít nhất** $32$ bit;
-   (Từ C++11) `long long`: biểu thị số nguyên **ít nhất** $64$ bit.

Bảng dưới đây trình bày độ rộng bit và phạm vi biểu diễn của các kiểu số nguyên trong **trường hợp thông thường** (trên một số ít nền tảng, phạm vi biểu diễn của một số kiểu có thể khác với bảng dưới đây):

| Tên kiểu                                                              | Kiểu tương đương         | Độ rộng bit (Chuẩn C++) | Độ rộng bit (Phổ biến) | Độ rộng bit (Ít gặp hơn)                   |
| --------------------------------------------------------------------- | ------------------------ | ----------------------- | ---------------------- | ------------------------------------------ |
| `signed char`                                                         | `signed char`            | $8$                     | -                      | -                                          |
| `unsigned char`                                                       | `unsigned char`          | $8$                     | -                      | -                                          |
| `short`,`short int`,`signed short`,`signed short int`                 | `short int`              | $\geq 16$               | $16$                   | -                                          |
| `unsigned short`,`unsigned short int`                                 | `unsigned short int`     | $\geq 16$               | $16$                   | -                                          |
| `int`,`signed`,`signed int`                                           | `int`                    | $\geq 16$               | $32$                   | $16$ (thường gặp ở Win16 API)              |
| `unsigned`,`unsigned int`                                             | `unsigned int`           | $\geq 16$               | $32$                   | $16$ (thường gặp ở Win16 API)              |
| `long`,`long int`,`signed long`,`signed long int`                     | `long int`               | $\geq 32$               | $32$                   | $64$ (thường gặp trên Linux, macOS 64-bit) |
| `unsigned long`,`unsigned long int`                                   | `unsigned long int`      | $\geq 32$               | $32$                   | $64$ (thường gặp trên Linux, macOS 64-bit) |
| `long long`,`long long int`,`signed long long`,`signed long long int` | `long long int`          | $\geq 64$               | $64$                   | -                                          |
| `unsigned long long`,`unsigned long long int`                         | `unsigned long long int` | $\geq 64$               | $64$                   | -                                          |

Khi độ rộng bit là $x$, phạm vi biểu diễn của kiểu có dấu là $-2^{x-1}\sim 2^{x-1}-1$[^note16], và phạm vi biểu diễn của kiểu không dấu là $0 \sim 2^x-1$. Cụ thể, có bảng sau:

| Độ rộng bit | Phạm vi biểu diễn                                            |
| ----------- | ------------------------------------------------------------ |
| $8$         | Có dấu: $-2^{7}\sim 2^{7}-1$, Không dấu: $0 \sim 2^{8}-1$    |
| $16$        | Có dấu: $-2^{15}\sim 2^{15}-1$, Không dấu: $0 \sim 2^{16}-1$ |
| $32$        | Có dấu: $-2^{31}\sim 2^{31}-1$, Không dấu: $0 \sim 2^{32}-1$ |
| $64$        | Có dấu: $-2^{63}\sim 2^{63}-1$, Không dấu: $0 \sim 2^{64}-1$ |

???+ note "Cách viết kiểu tương đương"
    Nếu không gây nhập nhằng, có thể lược bỏ một số từ khóa bổ nghĩa hoặc thay đổi thứ tự của chúng. Điều này có nghĩa là cùng một kiểu có thể có nhiều cách viết tương đương.
    
    Ví dụ: `int`, `signed`, `int signed`, `signed int` biểu thị cùng một kiểu; còn `unsigned long` và `unsigned long int` biểu thị cùng một kiểu.

Ngoài ra, một số trình biên dịch còn cài đặt các kiểu số nguyên mở rộng, chẳng hạn GCC cài đặt số nguyên 128-bit: bản có dấu `__int128_t` và bản không dấu `__uint128_t`. Nếu bạn muốn sử dụng các kiểu này khi đi thi, **vui lòng đọc kỹ thể lệ kỳ thi** để xác định xem có cho phép hoặc hỗ trợ sử dụng kiểu số nguyên mở rộng hay không.

???+ warning "Chú ý"
    STL không nhất thiết hỗ trợ đầy đủ cho các kiểu số nguyên mở rộng, do đó cần hết sức cẩn trọng khi sử dụng chúng.
    
    ???+ note "Mã ví dụ"
        ```cpp
        #include <cmath>
        #include <iostream>
        
        int f1(int n) {
          return abs(n);  // Good
        }
        
        int f2(int n) {
          return std::abs(n);  // Good
        }
        
        __int128_t f3(__int128_t n) {
          return abs(n);  // Bad
        }
        
        // Wrong
        // __int128_t f4(__int128_t n) {
        //   return std::abs(n);
        // }
        
        int main() {
          std::cout << "f1: " << f1(-42) << std::endl;
          std::cout << "f2: " << f2(-42) << std::endl;
          // std::cout << "f3: " << f3(-42) << std::endl; // Wrong
          // std::cout << "f4: " << f4(-42) << std::endl; // Wrong
          return 0;
        }
        ```
    
    Đoạn mã ví dụ trên tồn tại các vấn đề sau:
    
    1.  Trong `__int128_t f3(__int128_t)`, hàm trị tuyệt đối kiểu C được sử dụng có chữ ký là `int abs(int)`, do đó `n` trước tiên sẽ bị ép kiểu sang `int`, rồi mới gọi hàm `abs`.
    2.  Trong `__int128_t f4(__int128_t)`, hàm trị tuyệt đối kiểu C++ được sử dụng không có hàm nạp chồng nào mang chữ ký `__int128_t std::abs(__int128_t)`, nên không thể biên dịch được.
    3.  Luồng xuất chuẩn của C++ không hỗ trợ `__int128_t` và `__uint128_t`.
    
    Dưới đây là một giải pháp khắc phục:
    
    ??? note "Mã đã chỉnh sửa"
        ```cpp
        #include <cmath>
        #include <iostream>
        
        __int128_t abs(__int128_t n) { return n < 0 ? -n : n; }
        
        std::ostream &operator<<(std::ostream &os, __uint128_t n) {
          if (n > 9) os << n / 10;
          os << (int)(n % 10);
          return os;
        }
        
        std::ostream &operator<<(std::ostream &os, __int128_t n) {
          if (n < 0) {
            os << '-';
            n = -n;
          }
          return os << (__uint128_t)n;
        }
        
        int f1(int n) { return abs(n); }
        
        int f2(int n) { return std::abs(n); }
        
        __int128_t f3(__int128_t n) { return abs(n); }
        
        int main() {
          std::cout << "f1: " << f1(-42) << std::endl;
          std::cout << "f2: " << f2(-42) << std::endl;
          std::cout << "f3: " << f3(-42) << std::endl;
        }
        ```

### Kiểu ký tự

Được chia thành "kiểu ký tự hẹp" và "kiểu ký tự rộng"; do lập trình thi đấu hầu như không dùng đến kiểu ký tự rộng nên ở đây chỉ giới thiệu kiểu ký tự hẹp.

Kiểu ký tự hẹp thường có độ rộng $8$ bit, thực chất cách lưu trữ bên dưới vẫn là số nguyên, thường thực hiện ánh xạ một-một giữa ký tự và số nguyên thông qua [bảng mã ASCII](http://www.asciitable.com/), gồm ba loại sau:

-   `signed char`: kiểu biểu diễn ký tự có dấu, phạm vi biểu diễn từ $-128 \sim 127$.
-   `unsigned char`: kiểu biểu diễn ký tự không dấu, phạm vi biểu diễn từ $0 \sim 255$.
-   `char` có biểu diễn và căn lề giống với một trong hai kiểu `signed char` hoặc `unsigned char`, nhưng luôn là một kiểu độc lập.

    Tính dấu của `char` phụ thuộc vào trình biên dịch và nền tảng đích: thiết lập mặc định trên ARM và PowerPC thường là không dấu, trong khi trên x86 và x64 thường là có dấu.

    GCC có thể thêm `-fsigned-char` hoặc `-funsigned-char` vào tham số biên dịch để chỉ định coi `char` là `signed char` hay `unsigned char`; với các trình biên dịch khác vui lòng tham khảo tài liệu. Cần lưu ý rằng việc chỉ định tính dấu khác với mặc định của kiến trúc có khả năng phá vỡ ABI, khiến chương trình không thể hoạt động bình thường.

???+ warning "Chú ý"
    Khác với các kiểu số nguyên khác, `char`, `signed char`, `unsigned char` là **ba kiểu khác nhau**.
    
    `signed char` và `unsigned char` thông thường không nên dùng để lưu trữ ký tự, mà trong đại đa số trường hợp được coi là kiểu số nguyên.

### Kiểu dấu phẩy động

Dùng để lưu trữ "số thực" (lưu ý đây không phải số thực theo nghĩa chặt chẽ, mà là giá trị xấp xỉ của số thực theo một quy tắc nhất định), bao gồm ba kiểu sau:

-   `float`: kiểu dấu phẩy động độ chính xác đơn. Nếu được hỗ trợ sẽ khớp với định dạng IEEE-754 binary32.
-   `double`: kiểu dấu phẩy động độ chính xác kép. Nếu được hỗ trợ sẽ khớp với định dạng IEEE-754 binary64.
-   `long double`: kiểu dấu phẩy động độ chính xác mở rộng. Nếu được hỗ trợ sẽ khớp với định dạng IEEE-754 binary128; nếu không, nếu được hỗ trợ sẽ khớp với định dạng mở rộng IEEE-754 binary64; nếu không nữa sẽ khớp với một định dạng dấu phẩy động mở rộng không thuộc IEEE-754 có độ chính xác tốt hơn binary64 và miền giá trị ít nhất tốt bằng binary64; nếu không nữa sẽ khớp với định dạng IEEE-754 binary64.

| Định dạng dấu phẩy động             | Độ rộng bit | Số dương lớn nhất          | Số chữ số chính xác |
| ----------------------------------- | ----------- | -------------------------- | ------------------- |
| Định dạng IEEE-754 binary32         | $32$        | $3.4\times 10^{38}$        | $6\sim 9$           |
| Định dạng IEEE-754 binary64         | $64$        | $1.8\times 10^{308}$       | $15\sim 17$         |
| Định dạng mở rộng IEEE-754 binary64 | $\geq 80$   | $\geq 1.2\times 10^{4932}$ | $\geq 18\sim 21$    |
| Định dạng IEEE-754 binary128        | $128$       | $1.2\times 10^{4932}$      | $33\sim 36$         |

> Số âm nhỏ nhất của định dạng dấu phẩy động IEEE-754 là số đối của số dương lớn nhất.

Vì kiểu `float` có phạm vi biểu diễn nhỏ và độ chính xác không cao, trong thực tế thường sử dụng kiểu `double` để biểu diễn số thực dấu phẩy động.

Ngoài ra, kiểu dấu phẩy động có thể hỗ trợ một số giá trị đặc biệt:

-   Vô cùng (dương hoặc âm): `INFINITY`.
-   Số không âm: `-0.0`, ví dụ `1.0 / 0.0 == INFINITY`, `1.0 / -0.0 == -INFINITY`.
-   Không phải số (NaN): `std::nan`, `NAN`, thường có thể sinh ra từ các phép toán như `0.0 / 0.0`. Nó không bằng bất kỳ giá trị nào (kể cả chính nó) khi so sánh; từ C++11 trở đi có thể dùng `std::isnan` để kiểm tra một số dấu phẩy động có phải là NaN hay không.

### Kiểu void

Kiểu `void` là kiểu không có giá trị (vô kiểu). Khác với các kiểu trên, không thể khai báo một biến có kiểu `void`. Tuy nhiên giá trị trả về của hàm được phép là kiểu `void`, biểu thị hàm đó không trả về giá trị.

### Kiểu con trỏ rỗng

Vui lòng tham khảo [chương tương ứng của con trỏ](./pointer.md#con-trỏ-null)

## Kiểu số nguyên độ rộng cố định

Từ C++11 trở đi cung cấp hỗ trợ cho số nguyên độ rộng cố định, cụ thể như sau:

-   `<cstdint>`: cung cấp một số kiểu số nguyên độ rộng cố định và các hằng số macro cho giá trị lớn nhất, nhỏ nhất, v.v. của từng kiểu số nguyên độ rộng cố định.
-   `<cinttypes>`: cung cấp các hằng số macro định dạng cho kiểu số nguyên độ rộng cố định dùng trong họ hàm `std::fprintf` và họ hàm `std::fscanf`.

Số nguyên độ rộng cố định có các loại sau:

-   `intN_t`: kiểu số nguyên có dấu có độ rộng **chính xác bằng** $N$ bit, ví dụ `int32_t`.
-   `int_fastN_t`: kiểu số nguyên có dấu **nhanh nhất** có độ rộng **ít nhất** $N$ bit, ví dụ `int_fast32_t`.
-   `int_leastN_t`: kiểu số nguyên có dấu **nhỏ nhất** có độ rộng **ít nhất** $N$ bit, ví dụ `int_least32_t`.

Phiên bản không dấu chỉ cần thêm một chữ cái `u` vào trước phiên bản có dấu, ví dụ `uint32_t`, `uint_least8_t`.

Chuẩn quy định bắt buộc phải cài đặt 16 kiểu sau:

`int_fast8_t`, `int_fast16_t`, `int_fast32_t`, `int_fast64_t`,

`int_least8_t`, `int_least16_t`, `int_least32_t`, `int_least64_t`,

`uint_fast8_t`, `uint_fast16_t`, `uint_fast32_t`, `uint_fast64_t`,

`uint_least8_t`, `uint_least16_t`, `uint_least32_t`, `uint_least64_t`.

Đại đa số trình biên dịch còn cài đặt thêm 8 kiểu sau trên cơ sở đó:

`int8_t`, `int16_t`, `int32_t`, `int64_t`,

`uint8_t`, `uint16_t`, `uint32_t`, `uint64_t`.

Nếu kiểu tương ứng được cài đặt, chuẩn C++ quy định bắt buộc phải cung cấp hằng số macro biểu thị giá trị lớn nhất, nhỏ nhất và độ rộng bit của kiểu đó, với định dạng là bỏ `_t` ở cuối tên kiểu, chuyển thành chữ in hoa và thêm hậu tố:

-   `_MAX` biểu thị giá trị lớn nhất, ví dụ `INT32_MAX` chính là giá trị lớn nhất của `int32_t`.
-   `_MIN` biểu thị giá trị nhỏ nhất, ví dụ `INT32_MIN` chính là giá trị nhỏ nhất của `int32_t`.

???+ warning "Chú ý"
    Kiểu số nguyên độ rộng cố định về bản chất là bí danh kiểu (type alias) của các kiểu số nguyên thông thường, nên việc dùng lẫn lộn kiểu số nguyên độ rộng cố định và kiểu số nguyên thông thường có thể ảnh hưởng đến việc biên dịch đa nền tảng, ví dụ:
    
    ???+ note "Mã ví dụ"
        ```cpp
        #include <algorithm>
        #include <cstdint>
        #include <iostream>
        
        int main() {
          long long a;
          int64_t b;
          std::cin >> a >> b;
          std::cout << std::max(a, b) << std::endl;
          return 0;
        }
        ```
    
    `int64_t` trên Windows 64-bit thường là `long long int`, trong khi trên Linux 64-bit thường là `long int`. Do đó đoạn mã này khi dùng GCC trên Linux 64-bit sẽ không biên dịch được, còn khi dùng MSVC trên Windows 64-bit thì biên dịch được, vì `std::max` yêu cầu hai tham số đầu vào phải có cùng kiểu.

Ngoài ra, C++ cung cấp mẫu lớp (class template) `std::numeric_limits` trong `<limits>`, dùng để truy vấn thuộc tính của các kiểu số học khác nhau, như giá trị lớn nhất, nhỏ nhất, có phải kiểu số nguyên hay không, có dấu hay không, v.v.

```cpp
#include <cstdint>
#include <limits>

std::numeric_limits<int32_t>::max();  // Giá trị lớn nhất của int32_t,
                                      // 2'147'483'647
std::numeric_limits<int32_t>::min();  // Giá trị nhỏ nhất của int32_t,
                                      // -2'147'483'648

std::numeric_limits<double>::min();  // Giá trị chuẩn hóa dương nhỏ nhất của
                                     // double, xấp xỉ 2.22507e-308
std::numeric_limits<double>::epsilon();  // Hiệu giữa 1.0 và giá trị biểu diễn
                                         // được tiếp theo của double, xấp
                                         // xỉ 2.22045e-16
```

## Chuyển đổi kiểu

Trong một số trường hợp (ví dụ một hàm nhận tham số kiểu `int`, nhưng lại truyền vào biến kiểu `double`), chúng ta cần chuyển đổi một kiểu nào đó sang một kiểu khác.

Cơ chế chuyển đổi kiểu trong C++ khá phức tạp; ở đây chủ yếu giới thiệu hai loại chuyển đổi của kiểu dữ liệu cơ bản: thăng hạng giá trị số (numeric promotion) và chuyển đổi giá trị số (numeric conversion).

### Thăng hạng giá trị số

Trong quá trình thăng hạng giá trị số, bản thân giá trị được giữ nguyên không đổi.

???+ note "Ghi chú"
    Danh sách tham số biến thiên kiểu C sẽ thực hiện thăng hạng tham số mặc định khi truyền theo giá trị. Ví dụ:
    
    ???+ note "Mã ví dụ"
        ```c
        #include <stdarg.h>
        #include <stdio.h>
        
        void test(int tot, ...) {
          va_list valist;
          int i;
        
          // Khởi tạo danh sách tham số biến thiên
          va_start(valist, tot);
        
          for (i = 0; i < tot; ++i) {
            // Lấy giá trị của biến thứ i
            double xx = va_arg(valist, double);  // Correct
            // float xx = va_arg(valist, float); // Wrong
        
            // Xuất nội dung lưu trữ bên dưới của biến thứ i
            printf("i = %d, value = 0x%016llx\n", i, *(long long *)(&xx));
          }
        
          // Dọn dẹp bộ nhớ của danh sách tham số biến thiên
          va_end(valist);
        }
        
        int main() {
          float f;
          double fd, d;
          f = 123.;   // 0x42f60000
          fd = 123.;  // 0x405ec00000000000
          d = 456.;   // 0x407c800000000000
          test(3, f, fd, d);
        }
        ```
    
    Khi gọi `test`, `f` được thăng hạng thành `double`, do đó nội dung lưu trữ bên dưới giống với `fd`, đầu ra là:
    
    ```text
    i = 0, value = 0x405ec00000000000
    i = 1, value = 0x405ec00000000000
    i = 2, value = 0x407c800000000000
    ```
    
    Nếu đổi `double xx = va_arg(valist, double);` thành `float xx = va_arg(valist, float);`, GCC sẽ đưa ra một cảnh báo tương tự như sau:
    
    ```text
    In file included from test.c:2:
    test.c: In function 'test':
    test.c:14:35: warning: 'float' is promoted to 'double' when passed through '...'
      14 |         float xx = va_arg(valist, float);
         |                                   ^
    test.c:14:35: note: (so you should pass 'double' not 'float' to 'va_arg')
    test.c:14:35: note: if this code is reached, the program will abort
    ```
    
    Lúc này chương trình sẽ bị dừng trước khi kịp xuất kết quả.
    
    Điều này cũng giải thích tại sao `%f` của `printf` vừa khớp được với `float` vừa khớp được với `double`.

#### Thăng hạng số nguyên

Giá trị prvalue (pure rvalue) của kiểu số nguyên nhỏ (như `char`) có thể chuyển đổi thành giá trị prvalue của kiểu số nguyên lớn hơn (như `int`).

Cụ thể, các toán tử số học không nhận kiểu nhỏ hơn `int` làm đối số của chúng, và sau khi chuyển đổi từ lvalue sang rvalue, nếu phù hợp sẽ tự động thực hiện thăng hạng số nguyên.

Cụ thể có các quy tắc sau:

-   Khi kiểu nguồn là `signed char`, `signed short / short`, có thể thăng hạng thành `int`.
-   Khi kiểu nguồn là `unsigned char`, `unsigned short`, nếu `int` có thể chứa toàn bộ phạm vi giá trị của kiểu nguồn thì có thể thăng hạng thành `int`, ngược lại có thể thăng hạng thành `unsigned int`. (Từ `C++20`, `char8_t` cũng áp dụng quy tắc này)
-   Quy tắc thăng hạng của `char` phụ thuộc vào kiểu nền bên dưới của nó là `signed char` hay `unsigned char`.
-   Kiểu `bool` có thể chuyển đổi sang `int`: `false` thành `0`, `true` thành `1`.
-   Nếu phạm vi giá trị của kiểu đích bao hàm kiểu nguồn, và phạm vi giá trị của kiểu nguồn không thể được bao hàm bởi `int` và `unsigned int`, thì kiểu nguồn có thể thăng hạng thành kiểu đích.[^note12]

???+ warning "Chú ý"
    `char`->`short` không phải là thăng hạng giá trị số, bởi vì `char` phải ưu tiên thăng hạng thành `int / unsigned int`, sau đó mới là `int / unsigned int`->`short`, không thỏa mãn điều kiện của thăng hạng giá trị số.

Ví dụ (dưới đây giả định `int` là 32-bit, `unsigned short` là 16-bit, `signed char` và `unsigned char` là 8-bit, `bool` là 1-bit):

-   `(signed char)'\0' - (signed char)'\xff'` trước tiên sẽ thăng hạng `(signed char)'\0'` thành `(int)0`, thăng hạng `(signed char)'\xff'` thành `(int)-1`, rồi thực hiện phép toán giữa các `int`, kết quả cuối cùng là `(int)1`.
-   `(unsigned char)'\0' - (unsigned char)'\xff'` trước tiên sẽ thăng hạng `(unsigned char)'\0'` thành `(int)0`, thăng hạng `(unsigned char)'\xff'` thành `(int)255`, rồi thực hiện phép toán giữa các `int`, kết quả cuối cùng là `(int)-255`.
-   `false - (unsigned short)12` trước tiên sẽ thăng hạng `false` thành `(int)0`, thăng hạng `(unsigned short)12` thành `(int)12`, rồi thực hiện phép toán giữa các `int`, kết quả cuối cùng là `(int)-12`.

#### Thăng hạng dấu phẩy động

Số dấu phẩy động có độ rộng bit nhỏ hơn có thể thăng hạng thành số dấu phẩy động có độ rộng bit lớn hơn (ví dụ khi thực hiện phép toán số học giữa biến kiểu `float` và biến kiểu `double`, biến kiểu `float` sẽ được thăng hạng thành biến kiểu `double`), giá trị của nó không đổi.

### Chuyển đổi giá trị số

Trong quá trình chuyển đổi giá trị số, giá trị có thể bị thay đổi.

???+ warning "Chú ý"
    Thăng hạng giá trị số được ưu tiên hơn chuyển đổi giá trị số. Ví dụ `bool`->`int` là thăng hạng giá trị số chứ không phải chuyển đổi giá trị số.

#### Chuyển đổi số nguyên

<!-- scripts.linter.preprocess.fix_details off -->

-   Nếu kiểu đích là kiểu số nguyên không dấu có độ rộng bit $x$, thì kết quả chuyển đổi là giá trị ban đầu $\bmod 2^x$.

    -   Nếu độ rộng bit của kiểu đích lớn hơn độ rộng bit của kiểu nguồn:

        -   Nếu kiểu nguồn là kiểu có dấu, thông thường cần mở rộng bit dấu (sign extension) trước rồi mới chuyển đổi.

            Ví dụ:

            -   Khi chuyển đổi `(short)-1` (`(short)0b1111'1111'1111'1111`) sang kiểu `unsigned int`, trước tiên thực hiện mở rộng bit dấu, thu được `0b1111'1111'1111'1111'1111'1111'1111'1111`, sau đó thực hiện chuyển đổi số nguyên, kết quả là `(unsigned int)4'294'967'295` (`(unsigned int)0b1111'1111'1111'1111'1111'1111'1111'1111`).
            -   Khi chuyển đổi `(short)32'767` (`(short)0b0111'1111'1111'1111`) sang kiểu `unsigned int`, trước tiên thực hiện mở rộng bit dấu, thu được `0b0000'0000'0000'0000'0111'1111'1111'1111`, sau đó thực hiện chuyển đổi số nguyên, kết quả là `(unsigned int)32'767` (`(unsigned int)0b0000'0000'0000'0000'0111'1111'1111'1111`).

        -   Nếu kiểu nguồn là kiểu không dấu, thì cần mở rộng số 0 (zero extension) trước rồi mới chuyển đổi.

            Ví dụ khi chuyển đổi `(unsigned short)65'535` (`(unsigned short)0b1111'1111'1111'1111`) sang kiểu `unsigned int`, trước tiên thực hiện mở rộng số 0, thu được `0b0000'0000'0000'0000'1111'1111'1111'1111`, sau đó thực hiện chuyển đổi số nguyên, kết quả là `(unsigned int)65'535` (`(unsigned int)0b0000'0000'0000'0000'1111'1111'1111'1111`).

    -   Nếu độ rộng bit của kiểu đích không lớn hơn độ rộng bit của kiểu nguồn, thì cần cắt bớt (truncate) trước rồi mới chuyển đổi.

        Ví dụ khi chuyển đổi `(unsigned int)4'294'967'295` (`(unsigned int)0b1111'1111'1111'1111'1111'1111'1111'1111`) sang kiểu `unsigned short`, trước tiên thực hiện cắt bớt, thu được `0b1111'1111'1111'1111`, sau đó thực hiện chuyển đổi số nguyên, kết quả là `(unsigned short)65'535` (`(unsigned short)0b1111'1111'1111'1111`).

-   Nếu kiểu đích là kiểu số nguyên có dấu có độ rộng bit $x$, thì **trong trường hợp thông thường**, kết quả chuyển đổi có thể coi là giá trị ban đầu $\bmod 2^x$.[^note13]

    Ví dụ khi chuyển đổi `(unsigned int)4'294'967'295` (`(unsigned int)0b1111'1111'1111'1111'1111'1111'1111'1111`) sang kiểu `short`, kết quả là `(short)-1` (`(short)0b1111'1111'1111'1111`).

-   Nếu kiểu đích là `bool`, thì đó là [Chuyển đổi Boolean](#chuyển-đổi-boolean).

-   Nếu kiểu nguồn là `bool`, thì `false` chuyển thành 0 của kiểu tương ứng, `true` chuyển thành 1 của kiểu tương ứng.

<!-- scripts.linter.preprocess.fix_details on -->

#### Chuyển đổi dấu phẩy động

Khi chuyển đổi số dấu phẩy động có độ rộng bit lớn hơn sang số dấu phẩy động có độ rộng bit nhỏ hơn, số đó sẽ được làm tròn đến giá trị gần nhất trong kiểu đích.

#### Chuyển đổi giữa dấu phẩy động và số nguyên

-   Khi chuyển đổi số dấu phẩy động sang số nguyên, toàn bộ phần thập phân của số dấu phẩy động sẽ bị loại bỏ.

    Nếu kiểu đích là `bool`, thì đó là [Chuyển đổi Boolean](#chuyển-đổi-boolean).

-   Khi chuyển đổi số nguyên sang số dấu phẩy động, số đó sẽ được làm tròn đến giá trị gần nhất trong kiểu đích.

    Nếu giá trị đó không thể chứa vừa trong kiểu đích, hành vi là không xác định (undefined behavior).

    Nếu kiểu nguồn là `bool`, thì `false` chuyển đổi thành 0, còn `true` chuyển đổi thành 1.

#### Chuyển đổi Boolean

Khi chuyển đổi các kiểu khác sang kiểu `bool`, giá trị bằng 0 chuyển thành `false`, giá trị khác 0 chuyển thành `true`.

## Định nghĩa biến

Nói một cách đơn giản[^note14], để định nghĩa một biến cần có đặc tả kiểu (chỉ rõ kiểu của biến) và tên biến cần định nghĩa.

Ví dụ, mấy câu lệnh dưới đây đều là câu lệnh định nghĩa biến.

```cpp
int oi;
double wiki;
char org = 'c';
```

Trong các đoạn chương trình mà chúng ta tiếp xúc hiện tại, biến được định nghĩa ở nơi được bao bọc bởi dấu ngoặc nhọn là biến cục bộ, còn biến được định nghĩa ở nơi không được bao bọc bởi dấu ngoặc nhọn là biến toàn cục. Thực tế có ngoại lệ, nhưng hiện tại chưa cần tìm hiểu.

Biến toàn cục không có giá trị khởi tạo khi định nghĩa sẽ được khởi tạo thành $0$. Còn biến cục bộ không có đặc tính này, cần gán giá trị ban đầu thủ công, nếu không có thể gây ra các bug khó phát hiện.

## Phạm vi của biến

Phạm vi là khối mã mà biến có thể phát huy tác dụng.

Phạm vi của biến toàn cục bắt đầu từ nơi nó được định nghĩa[^note15], cho đến vị trí kết thúc tệp.

Phạm vi của biến cục bộ bắt đầu từ nơi nó được định nghĩa, cho đến vị trí kết thúc khối mã.

Một số câu lệnh được bao bởi một cặp dấu ngoặc nhọn tạo thành một khối mã.

```cpp
int g = 20;  // Định nghĩa biến toàn cục

int main() {
  int g = 10;         // Định nghĩa biến cục bộ
  printf("%d\n", g);  // Xuất g
  return 0;
}
```

Nếu trong khối lồng bên trong của một khối mã có định nghĩa biến trùng tên, thì trong khối lớp trong sẽ không thể truy cập biến cùng tên ở khối lớp ngoài.

Ví dụ trong đoạn mã trên, giá trị của $g$ được xuất ra sẽ là $10$. Do đó, để tránh lỗi ngoài ý muốn, hãy cố gắng tránh đặt tên biến cục bộ trùng với biến toàn cục.

## Hằng số

Hằng số là giá trị cố định, không thay đổi trong suốt thời gian thực thi chương trình.

Giá trị của hằng số không thể sửa đổi sau khi định nghĩa. Khi định nghĩa chỉ cần thêm từ khóa `const`.

```cpp
const int a = 2;
a = 3;
```

Nếu sửa đổi giá trị của hằng số, ở bước biên dịch sẽ báo lỗi: `error: assignment of read-only variable 'a'`.

## Tài liệu tham khảo và chú thích

1.  [Working Draft, Standard for Programming Language C++](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2022/n4917.pdf)
2.  [类型 - cppreference.com](https://zh.cppreference.com/w/cpp/language/type)
3.  [算术类型 - cppreference.com](https://zh.cppreference.com/w/c/language/arithmetic_types) trong ngôn ngữ C
4.  [基础类型 - cppreference.com](https://zh.cppreference.com/w/cpp/language/types)
5.  [定宽整数类型（C++11 起）- cppreference.com](https://zh.cppreference.com/w/cpp/types/integer)
6.  William Kahan (1 October 1997).["Lecture Notes on the Status of IEEE Standard 754 for Binary Floating-Point Arithmetic"](https://people.eecs.berkeley.edu/~wkahan/ieee754status/IEEE754.PDF).
7.  [隐式转换 - cppreference.com](https://zh.cppreference.com/w/cpp/language/implicit_conversion)
8.  [声明 - cppreference](https://zh.cppreference.com/w/cpp/language/declarations)
9.  [作用域 - cppreference.com](https://zh.cppreference.com/w/cpp/language/scope)

[^note10]: Xem <https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3054.pdf>

[^note11]: Bao gồm kiểu mảng, kiểu tham chiếu, kiểu con trỏ, kiểu lớp, kiểu hàm, v.v. Vì bài viết này hướng tới người mới bắt đầu nên không giới thiệu cụ thể ở đây. Chi tiết vui lòng tham khảo [类型 - cppreference.com](https://zh.cppreference.com/w/cpp/language/type)

[^note12]: Không bao gồm kiểu ký tự rộng, trường bit (bit-field) và kiểu liệt kê (enum), xem chi tiết tại [整型转换 - cppreference](https://zh.cppreference.com/w/cpp/language/implicit_conversion#.E6.95.B4.E5.9E.8B.E8.BD.AC.E6.8D.A2).

[^note13]: Có hiệu lực từ C++20. Trước C++20 kết quả phụ thuộc vào cài đặt của trình biên dịch (implementation-defined). Xem chi tiết tại [整型转换 - cppreference](https://zh.cppreference.com/w/cpp/language/implicit_conversion#.E6.95.B4.E5.9E.8B.E8.BD.AC.E6.8D.A2).

[^note14]: Khi định nghĩa một biến, ngoài đặc tả kiểu còn có thể bao gồm các đặc tả khác. Xem chi tiết tại [声明 - cppreference](https://zh.cppreference.com/w/cpp/language/declarations).

[^note15]: Nói chính xác hơn là [điểm khai báo (point of declaration)](https://zh.cppreference.com/w/cpp/language/scope#.E5.A3.B0.E6.98.8E.E7.82.B9).

[^note16]: Trước C++20 quy định số nguyên có dấu ít nhất phải bao phủ phạm vi biểu diễn của [mã bù 1 (ones' complement)](../math/bit.md#số-nguyên-và-dãy-bit) (tức $-2^{x-1}+1\sim 2^{x-1}-1$), nhưng thực tế đại đa số cài đặt đều dùng [mã bù 2 (two's complement)](../math/bit.md#số-nguyên-và-dãy-bit); từ C++20 quy định thêm rằng số nguyên có dấu bắt buộc phải cài đặt bằng mã bù 2. Xem chi tiết tại [Range of values - cppreference](https://en.cppreference.com/w/cpp/language/types.html#Range_of_values).
