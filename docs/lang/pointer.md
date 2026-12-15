author: tsagaanbar, Enter-tainer, Xeonacid

## Địa chỉ của biến và Con trỏ

Trong chương trình, dữ liệu của chúng ta đều có địa chỉ lưu trữ riêng. Mỗi lần chương trình chạy, vị trí lưu trữ của biến trong bộ nhớ vật lý có thể khác nhau. Tuy nhiên, chúng ta vẫn có thể dùng câu lệnh chương trình để lấy địa chỉ của dữ liệu trong bộ nhớ.

Địa chỉ cũng là một loại dữ liệu. Biến dùng để lưu trữ địa chỉ được gọi là "biến con trỏ" (pointer variable), đôi khi gọi tắt là "con trỏ" (pointer).

???+ note "Kích thước của biến con trỏ"
    Kích thước của biến con trỏ khác nhau tùy theo môi trường. Trên máy 32-bit, địa chỉ được biểu diễn bằng số nguyên nhị phân 32-bit, do đó kích thước của một con trỏ là 4 byte. Còn trên máy 64-bit, địa chỉ được biểu diễn bằng số nguyên nhị phân 64-bit, do đó kích thước của một con trỏ là 8 byte.

Địa chỉ chỉ là một dữ liệu giống như vạch chia; để hướng tới các kiểu dữ liệu khác nhau, "biến con trỏ" cũng có các kiểu khác nhau. Ví dụ: có thể có biến con trỏ kiểu `int`, trong đó địa chỉ được lưu (tức giá trị mà biến con trỏ lưu giữ) tương ứng với địa chỉ bắt đầu của một vùng nhớ có kích thước 32 bit; có biến con trỏ kiểu `char`, trong đó địa chỉ được lưu tương ứng với địa chỉ bắt đầu của một vùng nhớ có kích thước 8 bit.

Thực tế, người dùng cũng có thể khai báo biến con trỏ trỏ tới biến con trỏ.

Giả sử người dùng tự định nghĩa một struct:

```cpp
struct ThreeInt {
  int a;
  int b;
  int c;
};
```

Khi đó, biến con trỏ kiểu `ThreeInt` sẽ tương ứng với một vùng nhớ có kích thước 3 × 32 = 96 bit.

## Khai báo và Sử dụng con trỏ

Trong C/C++, kiểu của biến con trỏ được viết bằng tên kiểu theo sau bởi một dấu hoa thị `*`. Ví dụ, tên kiểu của biến con trỏ kiểu `int` là `int*`.

Chúng ta có thể sử dụng ký hiệu `&` để lấy địa chỉ của một biến.

Để truy cập vùng nhớ tương ứng với địa chỉ của biến con trỏ (hay còn gọi là vùng nhớ mà con trỏ **trỏ tới**), ta cần **giải tham chiếu** (dereference) biến con trỏ bằng ký hiệu `*`.

```cpp
int main() {
  int a = 123;  // a: 123
  int* pa = &a;
  *pa = 321;  // a: 321
}
```

Đối với biến struct cũng tương tự. Nếu muốn truy cập thành viên trong struct mà con trỏ trỏ tới, trước tiên cần giải tham chiếu con trỏ, sau đó dùng toán tử truy cập thành viên `.`. Tuy nhiên, cách viết ngắn gọn hơn được khuyên dùng là toán tử "mũi tên" `->`.

```cpp
struct ThreeInt {
  int a;
  int b;
  int c;
};

int main() {
  ThreeInt x{1, 2, 3}, y{6, 7, 8};
  ThreeInt* px = &x;
  (*px) = y;    // x: {6,7,8}
  (*px).a = 4;  // x: {4,7,8}
  px->b = 5;    // x: {4,5,8}
}
```

## Dịch chuyển con trỏ

Biến con trỏ cũng có thể thực hiện phép cộng và trừ **với số nguyên**. Đối với con trỏ kiểu `int`, mỗi lần cộng 1 (tăng thêm 1), địa chỉ mà nó trỏ tới sẽ dịch chuyển 32 bit (tức 4 byte); nếu cộng 2, địa chỉ trỏ tới sẽ dịch chuyển 2 × 32 = 64 bit. Tương tự, đối với con trỏ kiểu `char`, mỗi lần tăng thêm 1, địa chỉ mà nó trỏ tới sẽ dịch chuyển 8 bit (tức 1 byte).

### Sử dụng dịch chuyển con trỏ để truy cập mảng

Như chúng ta đã nói ở phần trước, mảng là một vùng nhớ liên tiếp. Trong C/C++, khi sử dụng trực tiếp tên mảng, giá trị nhận được chính là địa chỉ bắt đầu của mảng.

```cpp
int main() {
  int a[3] = {1, 2, 3};
  int* p = a;  // p trỏ tới a[0]
  *p = 4;      // a: [4, 2, 3]
  p = p + 1;   // p trỏ tới a[1]
  *p = 5;      // a: [4, 5, 3]
  p++;         // p trỏ tới a[2]
  *p = 6;      // a: [4, 5, 6]
}
```

Khi truy cập các phần tử trong mảng thông qua con trỏ, ta thường cần dùng đến "dịch chuyển con trỏ" (pointer offset), nói cách khác là truy cập bằng cách lấy một địa chỉ cơ sở (địa chỉ bắt đầu của mảng) cộng với độ dời (offset).

Chúng ta thường dùng toán tử `[]` để truy cập phần tử tại một độ dời chỉ định trong mảng, ví dụ `a[3]` hoặc `p[4]`. Cách viết này tương đương với việc tính toán con trỏ trước rồi mới giải tham chiếu, tức là `p[4]` và `*(p + 4)` là hai cách viết tương đương nhau.

## Con trỏ null

Trước C++11, C++ giống như C sử dụng macro `NULL` để biểu thị hằng con trỏ null. Cách cài đặt `NULL` trong C++ thông thường như sau:

```cpp
// Trước C++11
#define NULL 0
```

???+ note "Định nghĩa `NULL` trong ngôn ngữ C"
    Trước C23, ngôn ngữ C có hai định nghĩa cho `NULL`, chỉ khác nhau về kiểu: một là biểu thức hằng kiểu số nguyên, một là biểu thức hằng được ép kiểu sang `void *`, nhưng giá trị của cả hai đều là 0; trình biên dịch có thể chọn một trong hai cách cài đặt.

Việc dùng lẫn lộn con trỏ null và số nguyên `0` trong C++ dẫn đến nhiều vấn đề, chẳng hạn:

```cpp
int f(int x);
int f(int* p);
```

Khi gọi `f(NULL)`, hàm thực tế được gọi có kiểu là `int(int)` chứ không phải `int(int *)`.

???+ note "Vấn đề do `NULL` gây ra trong ngôn ngữ C"
    So với trong C++, vì có hai định nghĩa nên vấn đề do `NULL` gây ra trong ngôn ngữ C còn nghiêm trọng hơn: nếu trong một hàm nhận tham số biến thiên (variadic function), người viết hàm muốn nhận một con trỏ, nhưng người gọi hàm lại truyền vào `NULL` được định nghĩa dưới dạng số nguyên, thì sẽ gây ra hành vi không xác định (undefined behavior), vì khi sử dụng tham số biến thiên được truyền vào bên trong hàm, cần thực hiện chuyển đổi kiểu, mà việc chuyển từ kiểu số nguyên sang kiểu con trỏ là hành vi không xác định.[^note1]

Để giải quyết các vấn đề này, C++11 đã giới thiệu từ khóa `nullptr` làm hằng con trỏ null.

C++ quy định `nullptr` có thể chuyển đổi ngầm định sang bất kỳ kiểu con trỏ nào, và kết quả của phép chuyển đổi này là giá trị con trỏ null của kiểu đó.

Kiểu của `nullptr` là `std::nullptr_t`, được gọi là kiểu con trỏ null, có thể được cài đặt như sau:

```cpp
namespace std {
typedef decltype(nullptr) nullptr_t;
}
```

Ngoài ra, từ C++11 trở đi, cách cài đặt của macro `NULL` cũng được sửa thành:

```cpp
// Từ C++11 trở đi
#define NULL nullptr
```

???+ note "Cải tiến hằng con trỏ null trong ngôn ngữ C"
    Với lý do tương tự, C23 cũng đã đưa vào `nullptr` làm hằng con trỏ null, đồng thời đưa vào `nullptr_t` làm kiểu của nó[^note1].

## Sử dụng con trỏ nâng cao

Con trỏ cho phép người viết chương trình thao tác dữ liệu ở khắp mọi nơi trong lúc chương trình chạy mà không bị giới hạn bởi phạm vi (scope).

### Sử dụng tham số kiểu con trỏ

Trong C/C++, các tham số được dùng khi gọi hàm (thủ tục) đều được truyền vào dưới dạng sao chép (trừ tham chiếu, sẽ được giới thiệu sau). Theo mặc định, hàm chỉ có thể trả kết quả về nơi gọi thông qua giá trị trả về. Tuy nhiên, nếu một hàm muốn sửa đổi dữ liệu bên ngoài nó, hoặc lượng dữ liệu của một struct/class quá lớn không tiện sao chép, lúc này ta có thể truyền địa chỉ của dữ liệu bên ngoài vào hàm để truy cập hoặc thậm chí sửa đổi dữ liệu bên ngoài ngay bên trong hàm.

Hàm `my_swap` dưới đây nhận hai con trỏ kiểu `int`, sử dụng biến trung gian bên trong hàm để hoán đổi giá trị của hai biến kiểu `int`.

```cpp
void my_swap(int *a, int *b) {
  int t;
  t = *a;
  *a = *b;
  *b = t;
}

int main() {
  int a = 6, b = 10;
  my_swap(&a, &b);
  // Sau khi gọi, giá trị của biến a trong hàm main trở thành 10, giá trị của
  // biến b trở thành 6
}
```

C++ đã giới thiệu khái niệm tham chiếu (reference), dễ sử dụng hơn và cũng an toàn hơn so với con trỏ. Chi tiết có thể xem tại [C++: Tham chiếu](./reference.md) và [Sự khác biệt giữa C và C++: Con trỏ và Tham chiếu](./cpp-other-langs.md#con-trỏ-và-tham-chiếu).

### Khởi tạo đối tượng động

Ngoài ra, khi viết chương trình thường xuyên liên quan đến cấp phát bộ nhớ động, tức là chương trình sẽ xin cấp phát hoặc trả lại bộ nhớ cần thiết để lưu trữ dữ liệu cho hệ điều hành một cách linh hoạt trong thời gian chạy. Khi chương trình xin cấp phát bộ nhớ thông qua giao diện của hệ điều hành, hệ điều hành sẽ trả về địa chỉ của vùng nhớ mà chương trình đã xin. Để sử dụng vùng nhớ này, chúng ta cần lưu địa chỉ của nó vào một biến con trỏ.

Trong C++, chúng ta sử dụng toán tử `new` để lấy một vùng nhớ và sử dụng toán tử `delete` để giải phóng vùng nhớ mà một con trỏ đang trỏ tới.

```cpp
int* p = new int(1234);
/* ... */
delete p;
```

Câu lệnh trên sử dụng toán tử `new` để xin hệ điều hành một vùng nhớ có kích thước bằng `int`, khởi tạo giá trị bên trong là 1234, đồng thời khai báo một con trỏ `p` kiểu `int` trỏ tới vùng nhớ này.

Tương tự, cũng có thể dùng `new` để cấp phát đối tượng mới:

```cpp
class A {
  int a;

 public:
  A(int a_) : a(a_) {}
};

int main() {
  A* p = new A(1234);
  /* ... */
  delete p;
}
```

Như trên, "biểu thức `new`" sẽ cố gắng cấp phát một vùng nhớ có kích thước tương ứng, khởi tạo đối tượng trên vùng nhớ đó và trả về địa chỉ của vùng nhớ này.

```cpp
struct ThreeInt {
  int a;
  int b;
  int c;
};

int main() {
  ThreeInt* p = new ThreeInt{1, 2, 3};
  /* ... */
  delete p;
}
```

???+ note "Khởi tạo danh sách (List initialization)"
    Toán tử `{}` có thể khởi tạo các struct không có hàm tạo (constructor). Ngoài ra, việc sử dụng toán tử `{}` giúp thống nhất hình thức khởi tạo biến. Chi tiết xem tại "[list initialization (since C++11)](https://en.cppreference.com/w/cpp/language/list_initialization)".

Cần lưu ý rằng khi vùng nhớ được cấp phát bằng `new` không còn sử dụng nữa, ta cần dùng `delete` để giải phóng nó. Không được giải phóng cùng một vùng nhớ hai lần trở lên. Trong khi đó, việc thực hiện thao tác `delete` đối với con trỏ null `nullptr` là hợp lệ.

### Cấp phát mảng động

Ta cũng có thể sử dụng toán tử `new[]` để tạo mảng; khi đó toán tử `new[]` sẽ trả về địa chỉ đầu tiên của mảng, tức là địa chỉ của phần tử đầu tiên trong mảng, và chúng ta có thể dùng con trỏ có kiểu tương ứng để lưu địa chỉ này. Khi giải phóng, cần sử dụng toán tử `delete[]`.

```cpp
size_t element_cnt = 5;
int *p = new int[element_cnt];
delete[] p;
```

Các phần tử trong mảng được lưu trữ liên tiếp, tức là `p + 1` trỏ tới phần tử kế tiếp của `p`.

### Mảng hai chiều

Khi lưu trữ dữ liệu dạng ma trận, ta có thể sử dụng kiểu dữ liệu như "mảng hai chiều". Về mặt ngữ nghĩa, mảng hai chiều là một mảng của các mảng. Trong khi đó, bộ nhớ máy tính có thể được xem như một mảng một chiều rất dài. Để lưu trữ một mảng hai chiều trong bộ nhớ máy tính, có khái niệm "liên tiếp" hay không.

Cái gọi là "liên tiếp" nghĩa là phần cuối của bất kỳ hàng (row) nào trong mảng hai chiều và phần đầu của hàng tiếp theo nằm liền kề nhau về mặt địa chỉ vật lý; nói cách khác, toàn bộ mảng hai chiều có thể được xem như một mảng một chiều. Ngược lại, hai phần đó không nhất thiết phải nằm liền kề nhau về mặt vật lý.

Để duyệt toàn bộ dữ liệu trong mảng hai chiều "liên tiếp", chỉ cần một vòng lặp và cho con trỏ tăng dần liên tục. Còn đối với mảng hai chiều không liên tiếp, do mỗi hàng không liên tiếp nhau, nên trước tiên cần lấy địa chỉ đầu của một hàng nào đó rồi mới truy cập các phần tử trong hàng này.

???+ note "Cách lưu trữ mảng hai chiều"
    Cách lưu trữ dữ liệu theo "hàng (row)" như vậy được gọi là lưu trữ ưu tiên theo hàng (row-major); ngược lại, cũng có thể lưu trữ dữ liệu theo cột (column). Do đặc tính truy cập bộ nhớ của máy tính, nhìn chung việc truy cập dữ liệu liên tiếp sẽ mang lại hiệu suất cao hơn. Do đó, cần lựa chọn cách lưu trữ "ưu tiên theo hàng" hoặc "ưu tiên theo cột" tùy theo cách sử dụng dữ liệu có thể xảy ra.

### Cấp phát mảng hai chiều động

Trong C/C++, có thể dùng câu lệnh sau để khai báo mảng hai chiều gồm N hàng (row) và M cột (column), với vùng nhớ liên tiếp về mặt vật lý.

???+ note "Mô tả số chiều của mảng"
    Cách nói tổng quát hơn là sử dụng khái niệm chiều (dimension) thứ n. Đối với dạng lưu trữ "ưu tiên theo hàng", chiều thứ nhất của mảng có độ dài N, chiều thứ hai có độ dài M.

```cpp
int a[N][M];
```

Cách khai báo này yêu cầu N và M phải là các biểu thức hằng có thể xác định được tại thời điểm biên dịch.

Trong C/C++, phần tử đầu tiên của mảng có chỉ số là 0, do đó biểu thức như `a[r][c]` đại diện cho phần tử ở hàng thứ r + 1, cột thứ c + 1 trong mảng hai chiều a; chúng ta cũng gọi chỉ số của phần tử này là `(r, c)`.

Tuy nhiên, trong sử dụng thực tế, kích thước của mảng (hai chiều) có thể không cố định và cần cấp phát bộ nhớ động.

Cách phổ biến là khai báo một **mảng một chiều** có độ dài N × M, và thông qua chỉ số `r * M + c` để truy cập phần tử có chỉ số `(r, c)` trong mảng hai chiều.

```cpp
int* a = new int[N * M];
```

Cách này có thể đảm bảo mảng hai chiều là **liên tiếp**.

???+ note "Lưu trữ tuyến tính của mảng ở tầng vật lý"
    Thực tế, dữ liệu trong bộ nhớ đều có thể xem là được lưu trữ tuyến tính, do đó dưới một quy tắc nhất định, thông qua việc cấp phát động không gian cho một mảng một chiều, ta có thể lưu trữ mảng n chiều trên đó.

Ngoài ra, cũng có thể xin cấp phát và sử dụng bộ nhớ theo khái niệm "mảng của các mảng". Đối với một mảng chứa nhiều mảng, thực chất nó là một mảng chứa địa chỉ đầu của nhiều mảng, tức là một mảng chứa nhiều biến con trỏ.

Chúng ta cần một biến để lưu địa chỉ đầu của "mảng các mảng" này — tức là địa chỉ của một con trỏ. Biến này chính là "con trỏ trỏ tới con trỏ", đôi khi còn gọi là "con trỏ hai cấp" (double pointer), ví dụ:

```cpp
int** a = new int*[5];
```

Tiếp theo, chúng ta cần xin cấp phát vùng nhớ cho từng mảng:

```cpp
for (int i = 0; i < 5; i++) {
  a[i] = new int[5];
}
```

Đến đây, chúng ta đã hoàn thành việc xin cấp phát bộ nhớ. Để giải phóng vùng nhớ đã cấp phát theo cách này, cần thao tác ngược lại: tức là giải phóng từng mảng trước, sau đó mới giải phóng mảng lưu địa chỉ đầu của các mảng đó, ví dụ:

```cpp
for (int i = 0; i < 5; i++) {
  delete[] a[i];
}
delete[] a;
```

Cần lưu ý rằng mảng hai chiều được tạo theo cách này không đảm bảo vùng nhớ của nó là liên tiếp.

Còn có một cách khác, cần sử dụng đến "con trỏ trỏ tới mảng".

???+ note "Sự khác biệt giữa tên mảng và địa chỉ phần tử đầu tiên của mảng"
    Trước đây chúng ta đã nói rằng trong C/C++, khi sử dụng trực tiếp tên mảng, giá trị của nó bằng địa chỉ của phần tử đầu tiên của mảng. Nhưng kiểu của biến mà tên mảng biểu thị thực chất là toàn bộ mảng, chứ không phải một phần tử đơn lẻ.
    
    ```cpp
    int main() { int a[5] = {1, 2, 3, 4, 5}; }
    ```
    
    Về mặt khái niệm, kiểu của định danh `a` trong đoạn mã là `int[5]`; về mặt thực tế, độ dời của địa chỉ mà `a + 1` trỏ tới so với địa chỉ mà `a` trỏ tới bằng độ dài của 5 biến kiểu `int`.

```cpp
int main() {
  int(*a)[5] = new int[5][5];
  int* p = a[2];
  a[2][1] = 1;
  delete[] a;
}
```

Bộ nhớ thu được theo cách này cũng là liên tiếp, nhưng có thể sử dụng trực tiếp dạng `a[n]` để lấy địa chỉ đầu của hàng (row) thứ n + 1 của mảng, do đó sử dụng dạng `a[r][c]` là có thể truy cập được phần tử có chỉ số `(r, c)`.

Vì con trỏ trỏ tới mảng cũng là một kiểu dữ liệu xác định, nên ngoại trừ chiều thứ nhất của mảng, độ dài của các chiều khác đều phải là một hằng số có thể xác định tại thời điểm biên dịch. Nếu không, trình biên dịch sẽ không thể dịch được các biểu thức như `a[n]` (với `a` là con trỏ trỏ tới mảng).

## Con trỏ hàm

Về phần giới thiệu hàm, vui lòng xem chương [Hàm trong C++](./func.md).

Nói một cách đơn giản, để gọi một hàm, cần biết kiểu tham số, số lượng tham số và kiểu giá trị trả về của hàm đó; những thông tin này cũng được gọi chung là kiểu giao diện (interface type).

Có thể gọi hàm thông qua con trỏ hàm. Nếu một vài hàm có kiểu giao diện giống nhau, ta có thể dùng con trỏ hàm để lựa chọn **một cách linh hoạt (động)** hàm cần gọi trong lúc chương trình đang chạy. Nói cách khác, không cần sửa đổi hàm, chỉ cần thay đổi tham số truyền vào (con trỏ hàm) là có thể thay đổi hành vi của hàm.

Giả sử chúng ta có một số hàm phép toán hai ngôi đối với kiểu `int`, khi đó tham số của hàm là 2 biến `int` và giá trị trả về cũng là `int`. Dưới đây là một ví dụ sử dụng con trỏ hàm:

```cpp
#include <iostream>

int (*binary_int_op)(int, int);

int foo1(int a, int b) { return a * b + b; }

int foo2(int a, int b) { return (a + b) * b; }

int main() {
  int choice;
  std::cin >> choice;
  if (choice == 1) {
    binary_int_op = foo1;
  } else {
    binary_int_op = foo2;
  }

  int m, n;
  std::cin >> m >> n;
  std::cout << binary_int_op(m, n);
}
```

???+ note "`&`, `*` và con trỏ hàm"
    Trong ngôn ngữ C, các cách viết như `void (*p)() = foo;`, `void (*p)() = &foo;`, `void (*p)() = *foo;`, `void (*p)() = ***foo` đều cho kết quả giống nhau.
    
    Vì hàm (như `foo`) có thể chuyển đổi ngầm định thành con trỏ trỏ tới hàm, nên cách viết `void (*p)() = foo;` là hợp lệ.
    
    Sử dụng toán tử `&` có thể lấy địa chỉ của đối tượng, điều này cũng đúng với hàm, do đó cách viết `void (*p)() = &foo;` vẫn hợp lệ.
    
    Sử dụng toán tử `*` trên con trỏ hàm có thể lấy được hàm mà con trỏ trỏ tới, còn đối với cách viết như `**foo`, `*foo` thu được chính là hàm `foo`, ngay sau đó lại được chuyển đổi ngầm định thành con trỏ trỏ tới `foo`. Cứ suy luận như vậy, kết quả cuối cùng của `**foo` vẫn là con trỏ hàm trỏ tới `foo`; người dùng có thể dùng bao nhiêu dấu `*` tùy ý thì kết quả vẫn giống nhau.
    
    Tương tự, khi gọi hàm, việc dùng các câu lệnh như `(*p)()` và `p()` là giống nhau, có thể lược bỏ toán tử `*`.
    
    Tài liệu tham khảo: [Why do function pointer definitions work with any number of ampersands '&' or asterisks '\*'? - stackoverflow.com](https://stackoverflow.com/questions/6893285/why-do-function-pointer-definitions-work-with-any-number-of-ampersands-or-as)

Có thể sử dụng từ khóa `typedef` để khai báo kiểu của con trỏ hàm.

```cpp
typedef int (*p_bi_int_op)(int, int);
```

Như vậy, sau này chúng ta có thể sử dụng kiểu `p_bi_int_op`, tức là con trỏ trỏ tới hàm "nhận 2 tham số `int` và trả về `int`".

Có thể dùng `std::function` để tham chiếu hàm một cách thuận tiện hơn. (Còn tiếp)

Sử dụng con trỏ hàm có thể hiện thực hóa "hàm gọi lại" (callback function). (Còn tiếp)

## Tài liệu tham khảo và Chú thích

[^note1]: Xem [Introduce the nullptr constant](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3042.htm)
