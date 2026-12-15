author: kexplorning, Ir1d, lvneg1

## Cài đặt nhanh và cấu hình môi trường C++

Các thao tác dưới đây đều được thực hiện trên hệ điều hành Windows.

### Sử dụng IDE

Bạn có thể tham khảo nội dung tại các trang sau:

-   [Dev-C++](../tools/editor/devcpp.md)
-   [Code::Blocks](../tools/editor/codeblocks.md)

### Sử dụng Trình soạn thảo mã nguồn + Trình biên dịch + Trình gỡ lỗi

Bạn có thể tham khảo nội dung tại trang [VS Code](../tools/editor/vscode.md). Trang web chính thức của Visual Studio Code có tài liệu hướng dẫn cách cấu hình C++. Thông thường, dùng VS Code kết hợp với các tiện ích mở rộng sẽ thuận tiện hơn, xem tại [trang web chính thức của VS Code](https://code.visualstudio.com/).

## Tóm tắt nhanh cú pháp C++

Mọi chương trình C++ đều bắt đầu chạy từ `main`.

Cặp dấu ngoặc nhọn biểu thị điểm bắt đầu và kết thúc của một khối lệnh: `{` tương đương với `begin` trong Pascal, còn `}` tương đương với `end`.

Chú ý, giống như Pascal, cuối mỗi câu lệnh trong C++ đều phải thêm dấu chấm phẩy `;`, nhưng cuối dấu ngoặc nhọn thì không cần dấu chấm phẩy, và khi kết thúc chương trình cũng không cần dấu chấm `.`.

`//` biểu thị chú thích trên một dòng, `/* */` biểu thị chú thích khối.

Theo thông lệ, hãy cùng xem ví dụ Hello World.

### Hello World: Chương trình C++ đầu tiên

```cpp
#include <iostream>  // Nhập thư viện iostream

int main()  // Phần main
{
  std::cout << "Hello World!" << std::endl;

  return 0;
}
```

Sau đó biên dịch và chạy thử để xem kết quả.

#### Giải thích ngắn gọn

Dòng đầu tiên, `#include <iostream>` có nghĩa là nhập thư viện `iostream`.

??? note "Tệp thư viện của Pascal"
    Thực ra Pascal cũng có các tệp thư viện, chỉ là nhiều bạn chưa từng dùng đến bao giờ……

Bạn thấy `main` ở dòng thứ ba chứ? Chương trình bắt đầu thực thi từ `main`.

Câu lệnh quan trọng nhất tiếp theo là

```cpp
std::cout << "Hello World!" << std::endl;
```

`std::cout` là lệnh xuất dữ liệu. Có thể bạn đã thấy một số chương trình C++ viết trực tiếp là `cout`.

??? note "Về tiền tố std::"
    Về vấn đề tiền tố `std::` này, vui lòng xem ghi chú "std là gì?" ở cuối [mục này](basic.md#cin-và-cout).

Dấu `<<` ở giữa biểu thị dòng chảy một cách rất trực quan, thực chất nó biểu thị dữ liệu xuất ra "chảy" như thế nào. Ý nghĩa của dòng mã này là trước tiên đẩy `"Hello World!"` vào luồng xuất, sau đó đẩy tiếp `std::endl` vào luồng xuất.

Còn `std::endl` là lệnh **xuất** ký tự xuống dòng, tương tự như `writeln` trong Pascal, tuy nhiên trong C++ không có `coutln`. Sự khác biệt giữa Pascal và C++ nằm ở chỗ, `write('Hello World!')` tương đương với `std::cout << "Hello World!"`, còn `writeln('Hello World!')` tương đương với `std::cout << "Hello World!" << std::endl`.

Ở đây `"Hello World!"` là một string; trong Pascal string đều dùng dấu nháy đơn `'` chứ không được dùng dấu nháy kép, còn string trong C++ bắt buộc phải dùng dấu nháy kép. Ký tự được bao bởi dấu nháy đơn trong C++ sẽ có ý nghĩa khác, phần sau sẽ đề cập lại.

Được rồi, đến đây phần giải thích về Hello World cơ bản đã xong.

Có thể có bạn thắc mắc `return 0` ở phía sau có nghĩa là gì? `int main()` đó là gì? **Khoan hãy bận tâm đến nó**, khi mới học hãy coi nó như một khuôn mẫu (template) để viết theo (ở đây cũng dùng khuôn mẫu). Vì khi mới bắt đầu sẽ không dùng đến tham số trong `main`, nên không cần viết thành `int main(int argc, char const *argv[])`.

#### Bài tập đơn giản

1.  Thử đổi sang xuất một string khác.
2.  Thử tìm hiểu về các ký tự thoát (escape characters).

### A+B Problem: Chương trình C++ thứ hai

Bài toán A+B Problem kinh điển.

```cpp
#include <iostream>

int main() {
  int a, b, c;

  std::cin >> a >> b;

  c = a + b;

  std::cout << c << std::endl;

  return 0;
}
```

Ghi chú: Mã nguồn có khá nhiều dòng trống, nếu không quen bạn có thể xóa bớt dòng trống.

#### Giải thích ngắn gọn

`std::cin` là lệnh đọc dữ liệu (`cin` tức là C-in), `>>` cũng tương tự như cú pháp xuất dữ liệu.

Trong các câu lệnh mới xuất hiện ở đây, quan trọng nhất là hai câu lệnh: một là câu lệnh khai báo biến.

```cpp
int a, b, c;
```

Có thể bạn đã quen với cách khai báo biến trong Pascal:

```pas
var
a, b, c: integer;
```

Khai báo trong C++ bắt đầu trực tiếp bằng tên kiểu dữ liệu; ở đây, `int` (kiểu số nguyên) ở đầu biểu thị tiếp theo sẽ khai báo các biến.

Câu lệnh quan trọng tiếp theo là câu lệnh gán.

```cpp
c = a + b;
```

Đây là điểm khác biệt lớn về cú pháp giữa Pascal và C++: phép gán trong Pascal là `:=`, còn trong C++ là `=`; trong khi đó phép so sánh bằng trong C++ là `==`.

C++ cũng có thể khởi tạo giá trị ngay khi khai báo biến.

```cpp
int a = 0, b = 0, c = 0;
```

#### Bài tập đơn giản

1.  Viết lại đoạn mã một lần, nộp lên OJ và đạt AC.
2.  Tham khảo thêm cú pháp nhập xuất tại [mục này](basic.md#scanf-và-printf), và thử tìm hiểu về xuất dữ liệu có định dạng trong C++.

### Lời kết và bước tiếp theo

Được rồi, đến đây bạn đã nắm được một số kiến thức cơ bản nhất, phần còn lại là tìm các cú pháp tương ứng và những đặc điểm khác biệt giữa Pascal và C++.

Tuy nhiên trước đó, rất khuyến khích bạn xem trước mục [Phạm vi biến: Biến toàn cục và biến cục bộ](#phạm-vi-biến-biến-toàn-cục-và-biến-cục-bộ).

Hãy tận dụng tốt phím <kbd>Alt</kbd>+<kbd>←</kbd> và <kbd>Alt</kbd>+<kbd>→</kbd> để quay lại và chuyển tiếp.

## Cú pháp

### Biến

#### Các kiểu dữ liệu cơ bản

C++ và Pascal về cơ bản khá giống nhau, các kiểu thường gặp gồm có

-   `bool`: Kiểu logic (Boolean)
-   `int`: Kiểu số nguyên
-   `float`: Kiểu số thực dấu phẩy động độ chính xác đơn
-   `double`: Kiểu số thực dấu phẩy động độ chính xác kép
-   `char`: Kiểu ký tự
-   `void`: Kiểu rỗng (không có kiểu)

Dấu nháy đơn trong C++ được dùng riêng để biểu diễn một ký tự đơn lẻ (kiểu ký tự), ví dụ `'a'`, còn string (mảng kiểu ký tự) bắt buộc phải dùng dấu nháy kép.

C++ còn có rất nhiều kiểu dữ liệu bổ sung khác, vui lòng tham khảo [Kiểu cơ bản - cppreference.com](https://zh.cppreference.com/w/cpp/language/types).

#### Khai báo hằng số

```cpp
const double PI = 3.1415926;
```

Nếu chưa nắm rõ các vấn đề liên quan đến việc mở rộng macro, nên sử dụng hằng số thay vì dùng định nghĩa macro.

### Toán tử

Vui lòng tham khảo trực tiếp nội dung trong bài [Phép toán](./op.md). Phần phụ lục cũng cung cấp bảng đối chiếu cú pháp toán tử và hàm toán học.

### Điều kiện

#### Câu lệnh `if`

```pas
if (a = b) and (a > 0) and (b > 0) then
    begin
        b := a;
    end
else
    begin
        a := b;
    end;
```

```cpp
if (a == b && a > 0 && b > 0) {
  b = a;
} else {
  a = b;
}
```

Phép toán logic và so sánh

-   `and -> &&`
-   `or -> ||`
-   `not -> !`
-   `= -> ==`
-   `<> -> !=`

Ghi chú:

1.  Độ ưu tiên của `and` trong Pascal và `&&` trong C++ khác nhau, C++ không cần bọc dấu ngoặc cho từng điều kiện kiểm tra.
2.  Trong Pascal, so sánh bằng là `=`, phép gán là `:=`; trong C++, so sánh bằng là `==`, phép gán là `=`.
3.  Nếu trong ngoặc của câu lệnh `if` bạn viết nhầm `a = b` thay vì `a == b`, chương trình sẽ không báo lỗi mà sẽ gán `b` cho `a`, đồng thời biểu thức gán `a = b` sẽ mang giá trị của `a` sau khi hoàn thành thao tác gán.
4.  C++ không cần phải suy nghĩ xem có nên thêm dấu chấm phẩy sau `end` hay không.
5.  Trong phép toán logic của C++, các giá trị không phải kiểu logic có thể tự động chuyển đổi sang kiểu logic.

???+ warning "Nhắc nhở lỗi dễ mắc"
    Đặc biệt chú ý: **Đừng viết nhầm `==` thành `=`!**
    
    Do cú pháp C/C++ linh hoạt hơn Pascal, nếu bạn viết `if (a=b)` trong câu lệnh điều kiện, chương trình vẫn sẽ chạy tiếp bình thường vì `a=b` trong C++ có giá trị trả về.

#### `case` và `switch`

Ít được dùng đến nên không trình bày chi tiết ở đây.

Cần lưu ý: C++ không có `1..n`, cũng không có bất đẳng thức liên tiếp (ví dụ `1 < x < 2`).

### Vòng lặp

Ba loại vòng lặp với sáu đoạn mã dưới đây thực hiện cùng một chức năng.

#### Vòng lặp `while`

`while` rất giống nhau. (Các đoạn mã C++ dưới đây không phải chương trình hoàn chỉnh mà lược bỏ một số khung mẫu, phần sau cũng tương tự)

```pas
var i: integer;

begin
    i := 1;
    while i <= 10 do
        begin
            write(i,' ');
            inc(i); // hoặc i := i + 1;
        end;
end.
```

```cpp
int i = 1;
while (i <= 10) {
  std::cout << i << " ";
  i++;
}
```

#### Vòng lặp `for`

Câu lệnh `for` của C++ rất khác biệt.

```pas
var i: integer;

begin
    for i:= 1 to 10 do
        begin
            write(i, ' ');
        end;
end.
```

```cpp
for (int i = 1; i <= 10; i++) {
  std::cout << i << " ";
}
```

Ghi chú:

1.  Dòng `for (int i = 1; i <= 10; i++){` có khá nhiều câu lệnh, bên trong `for` có ba thành phần.
2.  Câu lệnh thứ nhất `int i = 1;` lúc này khai báo một biến cục bộ `i` và khởi tạo giá trị cho nó. (Thiết kế này hợp lý hơn Pascal rất nhiều.)
3.  Câu lệnh thứ hai `i <= 10;` đóng vai trò điều kiện kiểm tra xem vòng lặp có tiếp tục hay không.
4.  Câu lệnh thứ ba `i++` được thực thi ở cuối mỗi lượt lặp, ý nghĩa đại khái giống `inc(i)` trong Pascal, ở đây viết `++i` cũng giống nhau. Sự khác biệt giữa `i++` và `++i` vui lòng tham khảo các tài liệu khác.

#### Vòng lặp `repeat until` và `do while`

Chú ý, `repeat until` và `do while` là khác nhau, hãy đối chiếu hai đoạn mã sau

```pas
var i: integer;

begin
    i := 1;
    repeat
        write(i, ' ');
        inc(i);
    until i = 11;
end.
```

```cpp
int i = 1;
do {
  std::cout << i << " ";
  i++;
} while (i <= 10);
```

#### Điều khiển vòng lặp

Tác dụng của `break` trong C++ giống hệt Pascal, dùng để thoát khỏi vòng lặp.

Còn `continue` cũng giống vậy, bỏ qua lượt lặp hiện tại và chuyển sang lượt lặp tiếp theo (quay lại đầu vòng lặp).

### Mảng và string { #mảng-và-chuỗi-ký-tự }

#### Mảng độ dài động: Kiểu Vector trong thư viện chuẩn

Vui lòng tham khảo nội dung tại trang [Container tuần tự](csl/sequence-container.md).

Thư viện chuẩn C++ cung cấp `vector`, tương đương với mảng có độ dài không cố định; trước khi gọi cần nhập tệp thư viện.

```cpp
#include <iostream>
#include <vector>  // Nhập thư viện vector

int main() {
  std::vector<int>
      a;  // Khai báo vector a và định nghĩa a là một đối tượng vector rỗng
  int n;

  std::cin >> n;
  // Đọc a
  for (int i = 0; i < n; i++) {
    int t;
    std::cin >> t;
    a.push_back(t);  // Đưa số t vừa đọc vào cuối vector a; thao tác này có độ
                     // phức tạp O(1)
    /* Ở đây không thể dùng truy cập theo chỉ số để gán giá trị, vì khi khai báo
    kích thước của a vẫn rỗng, việc dùng `a[i] = t;` ở đây là sai.
    */
  }

  // In ra tất cả các số đã đọc vào a
  for (int i = 0; i < n; i++) {
    std::cout << a[i] << ", ";  // !Chú ý, phần tử đầu tiên trong a là a[0];
    // Nếu chỉ số vượt quá giới hạn, nó sẽ trả về một giá trị không xác định
    // (tràn bộ nhớ), chứ không báo lỗi
  }
  std::cout << std::endl;

  return 0;
}
```

Cách truy cập phần tử mảng trong C++ tương tự Pascal, nhưng có một điểm khác biệt rất quan trọng: phần tử đầu tiên của mảng là `a[0]`, trong khi ở Pascal có thể tự chỉ định chỉ số bắt đầu.

#### String: Kiểu String trong thư viện chuẩn { #chuỗi-ký-tự-kiểu-string-trong-thư-viện-chuẩn }

Vui lòng tham khảo nội dung tại trang [string](csl/string.md).

Thư viện chuẩn C++ cung cấp `string`, có một số thao tác giống với `vector` và cũng cần nhập tệp thư viện.

```cpp
#include <iostream>
#include <string>

int main() {
  std::string s;  // Khai báo string s

  std::cin >> s;  // Đọc s;
  // Khi đọc sẽ bỏ qua tất cả ký tự khoảng trắng ở đầu (dấu cách, xuống dòng,
  // tab), chuỗi đọc vào kéo dài cho đến ký tự khoảng trắng tiếp theo.

  std::cout << s << std::endl;

  return 0;
}
```

#### Mảng kiểu C

Vui lòng tham khảo nội dung tại trang [Mảng](array.md).

Nếu cần dùng mảng độ dài động thì hãy dùng `vector`, đừng dùng mảng kiểu C.

Mảng kiểu C có liên hệ mật thiết với con trỏ nên ở đây không trình bày sâu thêm.

## Những điểm khác biệt quan trọng

### Phạm vi biến: Biến toàn cục và biến cục bộ

C++ gần như có thể khai báo biến ở **bất kỳ đâu**. Vui lòng tham khảo [Phạm vi biến](var.md#phạm-vi-của-biến).

Khi viết thủ tục/hàm trong Pascal, rất dễ quên khai báo biến cục bộ `i` hoặc `j`, mà thông thường chương trình chính lại có vòng lặp, nên phần lớn trường hợp `i` và `j` là biến toàn cục; lúc này việc thao tác với `i` trong thủ tục/hàm cực kỳ dễ gây lỗi. Tai hại hơn là nếu quên khai báo biến cục bộ loại này, trình biên dịch không hề báo lỗi và chương trình vẫn chạy được. (Rất nhiều bug khó tìm xuất phát từ đây.)

Vì vậy, khi sử dụng C++, lúc khai báo biến — chẳng hạn biến `i` dùng trong vòng lặp — **đừng dùng biến toàn cục, dùng được biến cục bộ thì cứ dùng biến cục bộ**. Làm như vậy sẽ không phải lo trùng tên biến (như `i`) giữa các hàm.

??? note "Ghi chú thêm"
    Pascal có thể tránh vấn đề này ở một mức độ nhất định bằng cách bắt chước C++: chương trình chính chỉ gọi thủ tục/hàm, không khai báo các biến toàn cục rất dễ trùng tên như `i`, `j`; nếu cần vòng lặp thì viết riêng một thủ tục rồi gọi nó.

### C++ có thể tự động chuyển đổi kiểu dữ liệu

```cpp
int i = 2;
if (i) {  // i = 0 sẽ trả về false, các giá trị còn lại trả về true
  std::cout << "true";
} else {
  std::cout << "false";
}
```

Không chỉ chuyển từ `int` sang `bool`, mà còn có sự chuyển đổi qua lại giữa `int` và `float`. Trong Pascal có thể gán số nguyên cho số thực dấu phẩy động, nhưng không làm ngược lại được. C++ không gặp vấn đề này.

```cpp
int a;
a = 3.2;      // Lúc này a = 3
float b = a;  // Lúc này b = 3.0
```

Phép `/` là chia lấy nguyên hay chia số thực phụ thuộc vào kiểu của số bị chia và số chia

```cpp
float a = 32 / 10;  // Kết quả của 32/10 là 3 (chia lấy nguyên); a = 3.0
float b = 32.0 / 10;  // Kết quả của 32.0/10 là 3.2; b = 3.2
```

`pow(a, b)` tính $a^b$, hàm này trả về kiểu số thực dấu phẩy động; nếu dùng trực tiếp để tính lũy thừa số nguyên, nhờ có tự động chuyển đổi kiểu nên không cần lo nó báo lỗi

```cpp
int a = pow(2, 3);  // Tính 2^3
```

Ngoài ra còn có chuyển đổi qua lại giữa `char` và `int`.

```cpp
char a = 48;              // Mã ASCII 48 là '0'
int b = a + 1;            // b = 49
std::cout << (a == '0');  // true in ra 1
```

Thực chất `char` và `bool` trong C++ về bản chất đều là kiểu số nguyên.

Chi tiết vui lòng tham khảo bài viết [Chuyển đổi ngầm định - cppreference.com](https://zh.cppreference.com/w/cpp/language/implicit_conversion).

### Nhiều câu lệnh C++ có giá trị trả về: Ví dụ cách đọc lượng dữ liệu không xác định trước

Có những lúc cần đọc cho đến khi hết dữ liệu, ví dụ tính tổng một dãy có số lượng phần tử không xác định trước (dữ liệu có thể nằm trên nhiều dòng) cho tới cuối tệp, cách cài đặt là

??? note "Cuối tệp EOF"
    EOF là ký hiệu kết thúc tệp; trong dòng lệnh trên Windows nhập bằng <kbd>Ctrl</kbd>+<kbd>Z</kbd> (cần nhấn thêm <kbd>Enter</kbd>), trên các hệ thống giống Unix nhập bằng <kbd>Ctrl</kbd>+<kbd>D</kbd>.

```cpp
#include <iostream>

int main() {
  int sum = 0, a = 0;

  while (std::cin >> a) {
    sum += a;
  }
  std::cout << sum << std::endl;

  return 0;
}
```

Nguyên lý thực hiện: trong `while (std::cin >> a)`, nếu `std::cin >> a` gặp lỗi nhập liệu hoặc chạm tới cuối tệp thì sẽ trả về `false`, làm vòng lặp dừng lại.

### Hàm

C++ chỉ có hàm chứ không có thủ tục nhưng có `void`, không có biến giá trị hàm nhưng có `return`.

Ví dụ đối chiếu hàm Pascal và hàm C++:

```pas
function abs(x:integer):integer;
begin
    if x < 0 then
        begin
            abs := -x;
        end
    else
        begin
            abs := x;
        end;
end;
```

```cpp
int abs(int x) {
  if (x < 0) {
    return -x;
  } else {
    return x;
  }
}
```

Khai báo hàm `int abs` trong C++ tức là định nghĩa hàm `abs()` có giá trị trả về kiểu `int` (số nguyên), giá trị trả về của hàm chính là giá trị được đưa ra bởi câu lệnh `return`.

Nếu không muốn có giá trị trả về (tức "thủ tục" trong Pascal), hãy dùng `void`. `void` có nghĩa là "trống/rỗng", không trả về gì cả.

```pas
var ans: integer;

procedure printAns(ans:integer);
begin
    writeln(ans);
end;

begin
    ans := 10;
    printAns(ans);
end.
```

```cpp
#include <iostream>

void printAns(int ans) {
  std::cout << ans << std::endl;

  return;
}

int main() {
  int ans = 10;
  printAns(ans);

  return 0;
}
```

`return` trong C++ có một điểm rất khác so với việc gán giá trị cho biến hàm trong Pascal. `return` của C++ tức là trả về một giá trị, thực thi xong câu lệnh này là hàm kết thúc ngay; còn trong Pascal việc gán giá trị cho biến hàm không hề thoát khỏi bản thân hàm đó mà vẫn tiếp tục chạy. Do đó, nếu Pascal cần ngắt hàm/thủ tục tại một chỗ nào đó thì cần thêm một lệnh riêng là `exit`. Còn C++ thì không cần, nếu muốn ngắt ở đâu thì có thể dùng trực tiếp `return`. Ví dụ (vì thực sự không nghĩ ra đoạn mã nào vừa ngắn gọn vừa thiết thực nên tạm viết như vậy)

```cpp
#include <iostream>

void printWarning(int x) {
  if (x >= 0) {
    return;  // Câu lệnh này ở đây tương đương với `exit;` trong Pascal
  }
  std::cout << "Warning: input a negative number.";
}

int main() {
  int a;

  std::cin >> a;
  printWarning(a);

  return 0;
}
```

Và theo một nghĩa nào đó, hàm `abs` ở phía trước nếu viết thế này mới tương đương chặt chẽ

```pas
function abs(x:integer):integer;
begin
    if x < 0 then
        begin
            abs := -x; exit; // !Chú ý chỗ này
        end
    else
        begin
            abs := x;  exit; // !Chú ý chỗ này
        end;
end;
```

```cpp
int abs(int x) {
  if (x < 0) {
    return -x;
  } else {
    return x;
  }
}
```

???+ note "Lưu ý đặc biệt"
    Trong C++, `exit` là thoát toàn bộ chương trình; đừng quen tay gõ nhầm `exit`, phải dùng `return`!

C++ coi tất cả hàm và thủ tục đều là hàm, ngay cả `main` cũng không ngoại lệ; chẳng hạn viết `int main`, C++ coi `main` là một hàm kiểu số nguyên, ở đây giá trị trả về là `0`. Đó là một quy ước thông lệ, trả về `0` biểu thị chương trình kết thúc bình thường.

Có lẽ bạn cũng đã đoán ra, các tham số trong `main(int argc, char const *argv[])` chính là `int argc` và `char const *argv[]`, nhưng ý nghĩa cụ thể của chúng vui lòng tham khảo các tài liệu khác.

### Truyền tham số trong hàm

Trong C++ không có từ khóa `var` của Pascal để thay đổi tham số được truyền vào, nhưng C++ có thể dùng tham chiếu và con trỏ để đạt được hiệu quả tương tự.

```pas
var a, b: integer;

procedure swap(var x,y:integer);
var temp:integer;
begin
    temp := x;
    x := y;
    y := temp;
end;

begin
    a := 10; b:= 20;    
    swap(a, b);
    writeln(a, ' ', b);
end.
```

```cpp
// Mã nguồn sử dụng con trỏ
#include <iostream>

void swap(int* x, int* y) {
  int temp;
  temp = *x;
  *x = *y;
  *y = temp;
}

int main() {
  int a = 10, b = 20;
  swap(&a, &b);
  std::cout << a << " " << b;

  return 0;
}
```

Chú ý, đoạn mã C++ ở đây **liên quan đến vấn đề con trỏ**. Vấn đề con trỏ vẫn khá rắc rối, bạn nên tìm đọc các tài liệu liên quan.

```cpp
// Mã nguồn sử dụng tham chiếu
#include <iostream>

void swap(int& x, int& y) {
  int temp;
  temp = x;
  x = y;
  y = temp;
}

int main(int argc, char const* argv[]) {
  int a = 10, b = 20;
  swap(a, b);
  std::cout << a << " " << b;

  return 0;
}
```

Chú ý, đoạn mã C++ ở đây liên quan đến **vấn đề kiểu dữ liệu của tham chiếu**. Khi dùng tham chiếu để gọi một số thư viện STL hoặc thư viện mẫu (template) có thể sẽ gặp một số trục trặc, lúc đó cần khai báo thủ công các kiểu khác. Tài liệu cụ thể bạn có thể tự tra cứu trong cuốn *C++ Primer* ấn bản thứ 5 hoặc tài liệu trên mạng.

Việc truyền tham số trong hàm C++ còn có những cách khác, một trong số đó là **dùng trực tiếp biến toàn cục để truyền tham số**; nếu chưa biết dùng con trỏ thì bạn có thể dùng tạm cách này trước. Tuy nhiên nhược điểm của cách này là không có ngăn xếp lưu dữ liệu, nên **không thể truyền tham số trong hàm đệ quy**. (Trừ khi tự cài đặt ngăn xếp thủ công; lưu ý rằng tự cài đặt ngăn xếp cũng là một cách để vượt qua giới hạn ngăn xếp của hệ thống.)

## Thư viện chuẩn C++ và tài liệu tham khảo

Tuyệt đối đừng phát minh lại bánh xe (trừ khi để luyện tập); trước khi bắt tay tự cài đặt một chức năng nào đó, hãy xem thử đã có hàm hoặc cấu trúc dữ liệu làm sẵn hay chưa.

### Thư viện chuẩn C++

Trong thư viện chuẩn C++, `<algorithm>` có rất nhiều hàm hữu ích như sắp xếp nhanh, tìm kiếm nhị phân,… có thể gọi dùng trực tiếp. Vui lòng tham khảo trang [Thuật toán STL](csl/algorithm.md).

Ngoài ra còn có các container STL, như mảng, vector (mảng có kích thước thay đổi được), hàng đợi, ngăn xếp,… đi kèm rất nhiều hàm. Vui lòng tham khảo trang [Giới thiệu container STL](csl/container.md).

Nếu cần tìm các hàm thao tác với string, xem tại

-   [std::basic\_string - cppreference.com](https://zh.cppreference.com/w/cpp/string/basic_string)
-   [`<string>`- C++ Reference](https://www.cplusplus.com/reference/string/)

Con trỏ trong C/C++ là thứ rất linh hoạt, bạn có thể tham khảo trang [Con trỏ](pointer.md). Nếu muốn hiểu thấu đáo về con trỏ, nên tìm một cuốn sách hoặc sổ tay tham khảo để đọc kỹ.

### Xử lý lỗi và mẹo vặt

-   [Các lỗi thường gặp](../contest/common-mistakes.md)
-   [Các mẹo thường gặp](../contest/common-tricks.md)

### Tài liệu về ngôn ngữ C++

-   [Tài nguyên học tập](../contest/resources.md)
-   [cppreference.com](https://zh.cppreference.com/): Tài liệu tham khảo C/C++ quan trọng nhất
-   [Hướng dẫn C++ - Runoob](https://www.runoob.com/cplusplus/cpp-tutorial.html)
-   [C++ Language - C++ Tutorials](https://www.cplusplus.com/doc/tutorial/)
-   [Reference - C++ Reference](https://www.cplusplus.com/reference/)
-   [C++ Standard Library - Wikipedia](https://en.wikipedia.org/wiki/C%2B%2B_Standard_Library)
-   [The Ultimate Question of Programming, Refactoring, and Everything](https://www.gitbook.com/book/alexastva/the-ultimate-question-of-programming-refactoring-/details)
-   [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)

## Lời bạt

Viết đến đây, nhiều bạn sẽ thấy bài viết này chẳng "cấp cứu" chút nào cả, còn rất nhiều thứ chưa được nhắc tới. Điều đó cũng đành chịu thôi.

Dù mục đích là để cấp cứu, nhưng nhiều nội dung như làm sao chuyển string thành số, làm sao tìm kiếm ký tự trong string,… đều không phù hợp với một bài viết cấp cứu ngắn gọn súc tích; nếu viết hết những thứ đó ra thì thành giáo trình nhập môn C++ mất rồi, vì vậy hãy tận dụng tối đa Wiki này, sổ tay tham khảo và công cụ tìm kiếm.

Một điểm cần chỉ rõ là trong các cú pháp C++ được nói ở trên, thực ra có rất nhiều cú pháp bắt nguồn từ ngôn ngữ C, nên đặt tiêu đề thế này sẽ chuẩn hơn — *Bài viết cấp cứu chuyển từ Pascal sang C/C++*.

Vào nửa sau thế kỷ trước, Pascal từng là một ngôn ngữ rất phổ biến; nó ra đời sớm hơn ngôn ngữ C, nhưng cùng với sự phổ cập của hệ thống UNIX và việc Microsoft sử dụng ngôn ngữ C, ngày nay Pascal đã trở thành lịch sử. Pascal về sau cũng có bước phát triển, ví dụ như dự án trình biên dịch mã nguồn mở Free Pascal, bổ sung các đặc tính hướng đối tượng (ngôn ngữ Delphi). Hiện nay, ngoài trong các kỳ thi Tin học ra, Pascal còn một điểm mà các ngôn ngữ khác không có — khả năng biên dịch hỗ trợ rất nhiều loại máy cũ kỹ, chẳng hạn như máy chơi game Nintendo Gameboy từ thế kỷ trước; ngoài ra còn một công dụng nữa là xuất hiện dưới dạng mã giả (mã giả phong cách Pascal) trong nhiều sách giáo khoa.

Cuối cùng, cộng đồng Pascal thực ra rất nhỏ, còn cộng đồng C/C++ rất lớn, tài liệu trợ giúp và hướng dẫn vừa nhiều vừa đầy đủ, nhất định phải nắm vững tiếng Anh. Trên thế giới còn rất nhiều ngôn ngữ lập trình khác, và ngành khoa học cùng công nghệ máy tính không chỉ có mỗi thi đấu Tin học và ngôn ngữ lập trình.

### Tài liệu tham khảo về ngôn ngữ Pascal trong bài viết này

-   [Lazarus wiki](https://wiki.freepascal.org/)
-   [Free Pascal Reference guide](https://freepascal.org/docs-html/current/ref/ref.html)

## Phụ lục: Bảng đối chiếu cú pháp toán tử và hàm toán học giữa Pascal và C++

Chỉ bao gồm các toán tử và hàm thường dùng nhất.

### Số học cơ bản

|                 | Pascal    | C++     |
| --------------- | --------- | ------- |
| Phép cộng       | `a + b`   | `a + b` |
| Phép trừ        | `a - b`   | `a - b` |
| Phép nhân       | `a * b`   | `a * b` |
| Chia lấy nguyên | `a div b` | `a / b` |
| Chia số thực    | `a / b`   | `a / b` |
| Chia lấy dư     | `a mod b` | `a % b` |

### Logic

|      | Pascal    | C++                   |
| ---- | --------- | --------------------- |
| Phủ  | `not(a)`  | `!a`                  |
| Và   | `a and b` | `a && b`              |
| Hoặc | `a or b`  | <code>a \|\| b</code> |

### So sánh

|                   | Pascal   | C++      |
| ----------------- | -------- | -------- |
| Bằng              | `a = b`  | `a == b` |
| Khác              | `a <> b` | `a != b` |
| Lớn hơn           | `a > b`  | `a > b`  |
| Nhỏ hơn           | `a < b`  | `a < b`  |
| Lớn hơn hoặc bằng | `a >= b` | `a >= b` |
| Nhỏ hơn hoặc bằng | `a <= b` | `a <= b` |

### Phép gán

| Pascal                           | C++      |
| -------------------------------- | -------- |
| `a := b`                         | `a = b`  |
| `a := a + b`                     | `a += b` |
| `a := a - b`                     | `a -= b` |
| `a := a * b`                     | `a *= b` |
| `a := a div b` hoặc `a := a / b` | `a /= b` |
| `a := a mod b`                   | `a %= b` |

### Tăng / Giảm

|      | Pascal   | C++   |
| ---- | -------- | ----- |
| Tăng | `inc(a)` | `a++` |
| Tăng | `inc(a)` | `++a` |
| Giảm | `dec(a)` | `a--` |
| Giảm | `dec(a)` | `--a` |

### Hàm toán học

Khi sử dụng cần nhập thư viện `<cmath>`.

|                    | Pascal     | C++                  |
| ------------------ | ---------- | -------------------- |
| Giá trị tuyệt đối  | `abs(a)`   | `abs(a)` (số nguyên) |
| Giá trị tuyệt đối  | `abs(a)`   | `fabs(a)` (số thực)  |
| $a^b$              | N/A[^ref1] | `pow(a, b)`          |
| Cắt phần thập phân | `trunc(a)` | `trunc(a)`           |
| Làm tròn gần nhất  | `round(a)` | `round(a)`           |

[^ref1]: Trong Extended Pascal có `a**b`, nhưng cần nhập thư viện `Math`.

Các hàm khác vui lòng tham khảo:

-   [Các hàm toán học thường dùng - cppreference.com](https://zh.cppreference.com/w/cpp/numeric/math)
