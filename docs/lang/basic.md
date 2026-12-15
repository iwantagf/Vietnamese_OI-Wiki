## Khung chương trình

Nếu bạn chưa muốn tìm hiểu sâu về nguyên lý đằng sau, khi mới bắt đầu học có thể học thuộc trực tiếp "khung" này:

```cpp
#include <cstdio>
#include <iostream>

int main() {
  // do something...
  return 0;
}
```

??? note "include là gì?"
    `#include` thực chất là một chỉ thị tiền xử lý, có nghĩa là "đặt" một tệp tin vào vị trí của câu lệnh này; tệp tin được "đặt" vào được gọi là tệp tiêu đề (header file). Nói cách khác, khi biên dịch, trình biên dịch sẽ "sao chép" nội dung trong tệp tiêu đề `iostream` và "dán" vào vị trí của câu lệnh `#include <iostream>`. Nhờ vậy, bạn có thể sử dụng các đối tượng được cung cấp trong `iostream` như `std::cin`, `std::cout`, `std::endl`, v.v.
    
    Nếu bạn từng học ngôn ngữ C, bạn sẽ nhận thấy các tệp tiêu đề trong C++ mà chúng ta tiếp xúc hiện nay thường không có hậu tố `.h`, còn các tệp tiêu đề `xx.h` trong C đều đã trở thành `cxx`, ví dụ như `stdio.h` trở thành `cstdio`. Bởi vì để duy trì tính tương thích với C, C++ đều sử dụng trực tiếp các tệp tiêu đề của C, và để phân biệt tệp tiêu đề của C++ với của C, người ta đã dùng tiền tố `c`.
    
    Nói chung, nên xác định cần `#include` những tệp tiêu đề nào dựa trên nhu cầu của chương trình. Tuy nhiên, nếu bạn `#include` dư thừa tệp tiêu đề, điều đó chỉ làm tăng thời gian biên dịch chứ hầu như không ảnh hưởng đến thời gian chạy. Hiện tại chúng ta mới tiếp xúc với hai tệp tiêu đề là `iostream` và `cstdio`; nếu bạn chỉ cần `scanf` và `printf`, bạn có thể không cần `#include <iostream>`.
    
    Bạn cũng có thể `#include` tệp tiêu đề do chính mình viết.
    
    Bạn có thể tự viết một tệp tiêu đề, chẳng hạn: `myheader.h`. Sau đó, đặt nó vào cùng thư mục với mã nguồn của bạn rồi `#include "myheader.h"` là được. Tệp tiêu đề tự định nghĩa cần dùng dấu ngoặc kép thay vì dấu ngoặc nhọn. Tất nhiên, bạn cũng có thể dùng tùy chọn biên dịch `-I <header_file_path>` để báo cho trình biên dịch biết nơi tìm tệp tiêu đề mà không cần đặt tệp tiêu đề vào cùng thư mục với mã nguồn.

??? note "`main()` là gì?"
    Có thể hiểu rằng khi chương trình chạy thì mã nguồn bên trong `main()` sẽ được thực thi.
    
    Trên thực tế, hàm `main` được gọi bởi hệ thống hoặc chương trình bên ngoài. Ví dụ, khi bạn gọi chương trình của mình trong dòng lệnh, tức là bạn đang gọi hàm `main` trong chương trình đó (trước đó đã hoàn tất việc khởi tạo các [biến](./var.md) toàn cục).
    
    Lệnh `return 0;` ở cuối biểu thị chương trình chạy thành công. Theo mặc định, khi chương trình kết thúc, trả về 0 có nghĩa là mọi thứ bình thường; ngược lại, giá trị trả về biểu thị mã lỗi (trên Windows, bạn có thể tra cứu mã lỗi này theo hệ thập lục phân trên [trang web Windows Error Codes](https://docs.microsoft.com/en-us/openspecs/windows_protocols/ms-erref/)). Khi chương trình kết thúc, giá trị này sẽ được trả về cho hệ thống hoặc chương trình bên ngoài đã gọi nó. Nếu không viết câu lệnh `return`, khi chương trình kết thúc bình thường cũng mặc định trả về 0.
    
    Trong C hoặc C++, giá trị trả về của chương trình khác 0 sẽ dẫn đến lỗi thực thi (Runtime Error - RE).

## Chú thích

Trong mã nguồn C++, có hai cách viết chú thích:

1.  Chú thích trên một dòng

    Bắt đầu bằng `//`, toàn bộ nội dung nằm sau nó trên cùng một dòng đều là chú thích.

2.  Khối chú thích

    Bắt đầu bằng `/*` và kết thúc bằng `*/`, toàn bộ nội dung ở giữa đều là chú thích, có thể kéo dài nhiều dòng.

Chú thích không ảnh hưởng đến việc chạy chương trình; nó có thể giải thích ý nghĩa của chương trình và cũng có thể làm cho một đoạn mã nào đó không được thực thi (nhưng vẫn được giữ lại trong tệp mã nguồn).

Trong phát triển phần mềm thực tế, chú thích giúp việc bảo trì sau này và việc đọc hiểu của người khác trở nên dễ dàng hơn.

Trong OI, rất ít người viết nhiều chú thích, nhưng chú thích giúp sắp xếp rõ ràng luồng suy nghĩ khi viết mã và cũng tiện cho việc ôn tập sau này. Khi viết lời giải hoặc bài hướng dẫn, lượng chú thích vừa phải sẽ giúp người đọc dễ hiểu ý đồ của đoạn mã. Mong các bạn có thể rèn luyện thói quen viết chú thích tốt.

## Nhập và xuất

### `cin` và `cout`

```cpp
#include <iostream>

int main() {
  int x, y;                          // Khai báo biến
  std::cin >> x >> y;                // Đọc vào x và y
  std::cout << y << std::endl << x;  // Xuất y, xuống dòng, rồi xuất x
  return 0;                          // Kết thúc hàm main
}
```

???+ note "Biến là gì?"
    Bạn có thể tham khảo trang [Biến](./var.md).

???+ note "`std` là gì?"
    `std` là **không gian tên (namespace)** mà thư viện chuẩn C++ sử dụng. Việc sử dụng không gian tên là để tránh trùng tên.
    
    Để biết kiến thức chi tiết về không gian tên, bạn có thể tham khảo trang [Không gian tên](./namespace.md).

### `scanf` và `printf`

`scanf` và `printf` thực chất là các hàm do ngôn ngữ C cung cấp. Trong đa số trường hợp, tốc độ của chúng nhanh hơn `cin` và `cout`, đồng thời có thể kiểm soát định dạng nhập xuất một cách thuận tiện.

???+ note "Tối ưu hóa nhập xuất"
    Để biết sự khác biệt cụ thể giữa `cin`/`cout` với `scanf`/`printf` và các kỹ thuật tối ưu hóa nhập xuất, vui lòng tham khảo trang [Tối ưu hóa nhập, xuất](../contest/io.md).

```cpp
#include <cstdio>

int main() {
  int x, y;
  scanf("%d%d", &x, &y);   // Đọc vào x và y
  printf("%d\n%d", y, x);  // Xuất y, xuống dòng, rồi xuất x
  return 0;
}
```

Trong đó, `%d` biểu thị biến được đọc/xuất là số nguyên có dấu (kiểu `int`).

Tương tự:

1.  `%s` biểu thị string.
2.  `%c` biểu thị ký tự (`char`).
3.  `%lf` biểu thị số thực dấu phẩy động độ chính xác kép (`double`).
4.  `%lld` biểu thị số nguyên dài (`long long`). Tùy theo hệ thống khác nhau, cũng có thể là `%I64d`.
5.  `%u` biểu thị số nguyên không dấu (`unsigned int`).
6.  `%llu` biểu thị số nguyên dài không dấu (`unsigned long long`), cũng có thể là `%I64u`.

Ngoài các đặc tả kiểu dữ liệu, còn có một số cách kiểm soát định dạng; nhiều cách trong số đó ít được dùng, dưới đây liệt kê hai cách thường dùng:

1.  `%1d` biểu thị số nguyên có độ dài là 1. Khi đọc vào, ngay cả khi không có dấu cách vẫn có thể đọc từng chữ số một. Khi xuất ra, nếu độ dài chỉ định lớn hơn số chữ số của số đó, phần phía trước số sẽ được điền bằng dấu cách. Nếu độ dài chỉ định nhỏ hơn số chữ số, nó sẽ không có tác dụng.
2.  `%.6lf`, dùng khi xuất ra, giữ lại sáu chữ số thập phân.

Ở vị trí tương ứng của hai đặc tả định dạng này đều có thể điền các con số khác, ví dụ `%.3lf` biểu thị giữ lại ba chữ số thập phân.

??? note ""Số thực dấu phẩy động độ chính xác kép", "số nguyên dài" là gì"
    Những khái niệm này biểu thị kiểu dữ liệu của biến. Giống như trên, chúng sẽ được giải thích thống nhất trong mục [Biến](./var.md).

??? note "Tại sao trong `scanf` lại có toán tử `&`?"
    `&` ở đây là toán tử lấy địa chỉ, trả về địa chỉ của biến trong bộ nhớ. Còn tham số mà `scanf` nhận vào chính là địa chỉ của biến. Giải thích chi tiết xem tại [Con trỏ](./pointer.md), hiện tại bạn chỉ cần ghi nhớ cách dùng này.

??? note "`\n` là gì?"
    `\n` là một loại **ký tự thoát (escape character)**, biểu thị xuống dòng.
    
    Ký tự thoát được dùng để biểu diễn một số ký tự không thể nhập trực tiếp, chẳng hạn như ký tự xuống dòng không thể nhập trực tiếp do không thể xuống dòng trong hằng string (string literal), dấu ngoặc kép không thể nhập trực tiếp do có ý nghĩa đặc biệt, hoặc dấu gạch chéo ngược do dùng để biểu thị ký tự thoát.
    
    Các ký tự thoát thường dùng gồm:
    
    1.  `\t` biểu thị ký tự tab.
    
    2.  `\\` biểu thị `\`.
    
    3.  `\"` biểu thị `"`.
    
    4.  `\0` biểu thị ký tự rỗng (null character), dùng để đánh dấu kết thúc của string kiểu C.
    
    5.  `\r` biểu thị ký tự về đầu dòng (carriage return). Trong Linux ký tự xuống dòng là `\n`, còn trong Windows ký tự xuống dòng là `\r\n`. Trong OI, nếu khi xuất cần xuống dòng thì chỉ cần dùng `\n`. Nhưng khi đọc từng ký tự một, cần chú ý vấn đề mà ký tự xuống dòng có thể gây ra. Ví dụ, `gets` coi `\n` là kết thúc string; khi đó nếu ký tự xuống dòng là `\r\n`, `\r` sẽ bị giữ lại ở cuối string.
    
    6.  Đặc biệt, `%%` biểu thị `%`, chỉ có thể dùng trong `printf` hoặc `scanf`; trong các hằng string khác chỉ cần dùng trực tiếp `%` là được.
    
    ??? note "Hằng (literal) là gì?"
        "Hằng" (literal) là một đoạn chương trình đóng vai trò trực tiếp như một giá trị trong mã nguồn, ví dụ `3` là một hằng `int`, `'c'` là một hằng `char`. `"hello world"` trong chương trình chúng ta viết ở trên cũng là một hằng string (string literal).
        
        Những hằng không được giải thích và không rõ nguyên do còn được gọi là "số ma thuật" (magic number); nếu mã nguồn cần cho người khác đọc thì rất không khuyến khích cách viết này.

## Một số nội dung mở rộng

### Ký tự khoảng trắng trong C++

Trong C++, mọi ký tự khoảng trắng (dấu cách, tab, xuống dòng), dù là nhiều ký tự hay một ký tự, đều được xử lý theo cùng một cách. (Tất nhiên, những khoảng trắng nằm trong dấu ngoặc kép được xem là một phần của string thì không tính.)

Do đó, bạn có thể tự do sử dụng bất kỳ phong cách viết mã nào (ngoại trừ chú thích trên một dòng, hằng string và chỉ thị tiền xử lý bắt buộc phải nằm trên một dòng đơn), ví dụ:

```cpp
--8<-- "docs/lang/code/basic/basic_1.cpp:main"
```

Tất nhiên, chúng tôi không khuyến khích làm như vậy.

Còn có một phong cách viết mã được sử dụng rộng rãi nhưng khác với phong cách mã nguồn mà **OI Wiki** yêu cầu:

```cpp
--8<-- "docs/lang/code/basic/basic_2.cpp:main"
```

### Lệnh `#define`

`#define` là một chỉ thị tiền xử lý dùng để định nghĩa macro, về bản chất là thay thế văn bản. Ví dụ:

```cpp
#include <iostream>
#define n 233

// n không phải là biến, mà trình biên dịch sẽ thay thế toàn bộ văn bản n trong
// mã nguồn thành 233, nhưng n là một phần của định danh sẽ không bị thay thế,
// ví dụ fn sẽ không bị thay thế thành f233; tương tự, bên trong xâu ký tự cũng
// sẽ không bị thay thế

int main() {
  std::cout << n;  // Xuất 233
  return 0;
}
```

??? note "Định danh là gì?"
    Định danh (identifier) là một nhóm ký tự có thể dùng làm tên biến. Ví dụ, `abcd` và `abc1` đều là các định danh hợp lệ, còn `1a` và `c+b` đều không phải là định danh hợp lệ.
    
    Định danh bắt đầu bằng chữ cái tiếng Anh hoặc dấu gạch dưới, ở giữa chỉ cho phép xuất hiện chữ cái tiếng Anh, dấu gạch dưới và chữ số. Cần lưu ý rằng từ khóa (như `int`, `for`, `if`) không thể dùng làm định danh.

??? note "Chỉ thị tiền xử lý là gì?"
    Chỉ thị tiền xử lý là các lệnh được bộ tiền xử lý tiếp nhận, dùng để thực hiện các biến đổi văn bản bước đầu đối với mã nguồn, chẳng hạn như thao tác chèn tệp `#include` và xử lý macro `#define`, v.v. Đối với GCC, mặc định sẽ không giữ lại tệp đầu ra `.i` của giai đoạn tiền xử lý. Có thể dùng tùy chọn `-E` để giữ lại tệp đầu ra.

Macro có thể nhận tham số, macro có tham số có thể được sử dụng giống như hàm:

```cpp
#include <iostream>
#define sum(x, y) ((x) + (y))
#define square(x) ((x) * (x))

int main() {
  std::cout << sum(1, 2) << ' ' << 2 * sum(3, 5) << std::endl;  // Xuất 3 16
}
```

Tuy nhiên, macro có tham số và hàm có sự khác biệt. Vì macro là thay thế văn bản nên nó có thể gây ra nhiều vấn đề. Ví dụ:

```cpp
#include <iostream>
#define sum(x, y) x + y
// Ở đây đáng lẽ phải là #define sum(x, y) ((x) + (y))
#define square(x) ((x) * (x))

int main() {
  std::cout << sum(1, 2) << ' ' << 2 * sum(3, 5) << std::endl;
  // Kết quả xuất ra là 3 11, vì #define là thay thế văn bản, câu lệnh phía sau
  // bị thay thế thành 2 * 3 + 5
  int i = 1;
  std::cout << square(++i) << ' ' << i;
  // Kết quả xuất ra không xác định, vì ++i bị thực thi hai lần
  // Mà việc sửa đổi cùng một biến nhiều lần trong cùng một câu lệnh là hành vi
  // không xác định (có ngoại lệ)
}
```

Sử dụng `#define` tiềm ẩn rủi ro (do phạm vi của `#define` là toàn bộ chương trình nên có thể dẫn đến việc văn bản bị thay thế ngoài ý muốn, cần dùng `#undef` để hủy định nghĩa kịp thời), vì vậy nên sử dụng thận trọng. Khuyến khích dùng từ khóa `const` để khai báo hằng số và dùng hàm thay cho macro hơn.

Tuy nhiên, trong OI, `#define` vẫn có đất dụng võ (hai cách dùng dưới đây không được khuyến khích vì sẽ làm giảm tính chuẩn mực của mã nguồn):

1.  `#define int long long` + `signed main()`. Thường dùng để tránh lỗi do quên khai báo `long long`, hoặc để loại trừ khả năng lỗi do quên dùng `long long` khi gỡ lỗi (cũng có thể làm tăng hằng số thời gian thậm chí gây TLE, hoặc gây MLE do tràn bộ nhớ).
2.  `#define For(i, l, r) for (int i = (l); i <= (r); ++i)`, `#define pb push_back`, `#define mid ((l + r) / 2)`, dùng để rút ngắn độ dài mã nguồn.

Tuy vậy, `#define` cũng có ưu điểm, chẳng hạn khi kết hợp với các chỉ thị tiền xử lý như `#ifdef` sẽ phát huy hiệu quả rất tốt, ví dụ:

```cpp
#ifdef LINUX
// code for linux
#else
// code for other OS
#endif
```

Khi biên dịch, bạn có thể dùng `-DLINUX` để điều khiển phần mã được biên dịch ra mà không cần sửa tệp mã nguồn. Điều này còn có một ưu điểm nữa: trong tệp thực thi được biên dịch bằng `-DLINUX` sẽ không có mã nguồn của các hệ điều hành khác, vì những đoạn mã đó đã bị xóa bỏ trong quá trình tiền xử lý.

`#define` còn có thể sử dụng các toán tử `#`, `##`, giúp ích rất nhiều cho việc gỡ lỗi.
