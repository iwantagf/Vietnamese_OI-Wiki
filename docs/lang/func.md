author: Ir1d, tsagaanbar, yang-lile

## Khai báo hàm

Trong lập trình, hàm (function) thường là tập hợp của một số câu lệnh, còn gọi là "**chương trình con**" (subroutine). Chúng ta có thể tách các quy trình lặp lại thành hàm. Hàm có thể nhận vào một số giá trị, gọi là tham số (parameter) của hàm. Hàm cũng có thể trả về một giá trị nào đó, gọi là giá trị trả về (return value) của hàm.

Để khai báo một hàm, chúng ta cần kiểu giá trị trả về, tên hàm và danh sách tham số.

```cpp
// Kiểu giá trị trả về int
// Tên hàm some_function
// Danh sách tham số int, int
int some_function(int, int);
```

Như hình trên, chúng ta đã khai báo một hàm có tên `some_function`, nhận vào hai tham số kiểu `int` và có kiểu giá trị trả về cũng là `int`. Có thể hiểu rằng hàm này sẽ xử lý hai số nguyên được truyền vào và trả về kết quả có cùng kiểu.

## Cài đặt hàm: Viết định nghĩa hàm

Chỉ có khai báo hàm (declaration) là chưa đủ; nó chỉ cho chúng ta biết kiểu **giao diện** (interface) của hàm khi gọi (tức là nhận dữ liệu gì, trả về dữ liệu gì), nhưng lại thiếu phần cài đặt cụ thể bên trong, tức là **định nghĩa** (definition) của hàm. Chúng ta có thể viết mã để **cài đặt** (implement) hàm này ở **một nơi khác sau khi khai báo** (cũng có thể cài đặt ở một tệp khác, nhưng cần đưa tất cả các tệp đã biên dịch riêng lẻ vào cùng lúc khi liên kết).

Nếu hàm có giá trị trả về, cần dùng câu lệnh `return` để trả giá trị đó về cho nơi gọi. Một khi hàm thực thi đến câu lệnh `return`, nó sẽ kết thúc ngay lập tức hàm hiện tại và không thực thi các câu lệnh phía sau nữa.

```cpp
int some_function(int, int);  // Khai báo

/* some other code here... */

int some_function(int x, int y) {  // Định nghĩa
  int result = 2 * x + y;
  return result;
  result = 3;  // Câu lệnh này sẽ không được thực thi
}
```

Khi định nghĩa hàm, chúng ta đặt tên cho các biến trong danh sách tham số để có thể sử dụng các biến đó trong phần định nghĩa hàm.

Trong cùng một tệp, cũng có thể **gộp chung khai báo và định nghĩa lại với nhau**, tức là định nghĩa ngay khi khai báo.

```cpp
int some_function(int x, int y) { return 2 * x + y; }
```

Nếu hàm không cần giá trị trả về, ta đặt kiểu giá trị trả về là `void`; nếu hàm không cần tham số, có thể để trống danh sách tham số. Tương tự, hàm không có giá trị trả về khi thực thi đến câu lệnh `return;` cũng sẽ kết thúc việc thực thi.

```cpp
void say_hello() {
  cout << "hello!\n";
  cout << "hello!\n";
  cout << "hello!\n";
  return;
  cout << "hello!\n";  // Câu lệnh này sẽ không được thực thi
}
```

## Gọi hàm

Giống như biến, hàm cần được khai báo trước khi sử dụng. Hành động sử dụng hàm được gọi là "gọi" (call). Chúng ta có thể gọi các hàm khác bên trong bất kỳ hàm nào, bao gồm cả chính hàm đó. Hành động hàm tự gọi chính nó được gọi là **đệ quy** (recursion).

Trong hầu hết các ngôn ngữ, cú pháp gọi hàm là **tên hàm kèm theo một cặp dấu ngoặc đơn** `()`, ví dụ `foo()`. Nếu hàm cần tham số, hãy điền các tham số theo thứ tự vào trong ngoặc, ngăn cách bằng dấu phẩy, ví dụ `foo(1, 2)`. Lời gọi hàm cũng là một biểu thức, và **giá trị trả về của hàm** chính là **giá trị của biểu thức**.

Các tham số trong khai báo hàm có thể được hiểu là các biến dùng được **bên trong lần gọi hiện tại** của hàm, giá trị của những biến này được khởi tạo từ các giá trị truyền vào tại nơi gọi. Hãy xem ví dụ dưới đây:

```cpp
void foo(int, int);

/* ... */

void foo(int x, int y) {
  x = x * 2;
  y = y + 3;
}

/* ... */

a = 1;
b = 1;
// Trước khi gọi: a = 1, b = 1
foo(a, b);  // Gọi foo
            // Sau khi gọi: a = 1, b = 1
```

Trong ví dụ trên, `foo(a, b)` là một lần gọi tới `foo`. Khi gọi, các biến `x` và `y` trong `foo` lần lượt được khởi tạo bằng giá trị của `a` và `b` tại nơi gọi. Do đó, việc sửa đổi biến `x` và `y` trong `foo` **sẽ không ảnh hưởng đến giá trị của các biến tại nơi gọi**.

Nếu muốn thay đổi giá trị của biến tại nơi gọi bên trong hàm (chương trình con), cần sử dụng cách "truyền tham chiếu" (pass by reference).

```cpp
void foo(int& x, int& y) {
  x = x * 2;
  y = y + 3;
}

/* ... */

a = 1;
b = 1;
// Trước khi gọi: a = 1, b = 1
foo(a, b);  // Gọi foo
            // Sau khi gọi: a = 2, b = 4
```

Trong đoạn mã trên, ta thấy phía sau "`int`" trong danh sách tham số của hàm có thêm một ký hiệu "`&` (dấu và)", biểu thị **tham chiếu** (reference) tới kiểu `int`. Khi gọi `foo`, hai biến `a` và `b` tại nơi gọi lần lượt khởi tạo hai tham chiếu kiểu `int` là `x` và `y` trong `foo`. Biến `x` và `y` trong `foo` có thể hiểu là "bí danh" (alias) của biến `a` và `b` tại nơi gọi, tức là mọi thao tác lên `x` và `y` trong `foo` chính là thao tác lên `a` và `b` tại nơi gọi.

## Hàm `main`

Đặc biệt, mỗi chương trình C/C++ đều cần có một hàm tên là `main`. Mọi chương trình đều sẽ bắt đầu chạy từ hàm `main`.

> Hàm `main` cũng có thể có tham số; thông qua tham số của hàm `main`, chúng ta có thể nhận được các chỉ thị từ bên ngoài truyền cho chương trình (tức là "tham số dòng lệnh" - command-line arguments) để đưa ra các phản hồi khác nhau.

Dưới đây là một đoạn mã có gọi hàm (chương trình con):

```cpp
// hello_subroutine.cpp

#include <iostream>

void say_hello() {
  std::cout << "hello!\n";
  std::cout << "hello!\n";
  std::cout << "hello!\n";
}

int main() {
  say_hello();
  say_hello();
}
```
