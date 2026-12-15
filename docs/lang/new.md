**Lưu ý**: Xét đến tình hình thực tế của các kỳ thi lập trình thuật toán, bài viết này sẽ không nghiên cứu toàn diện về cú pháp mà chỉ trình bày những phần có thể được áp dụng trong thi đấu thuật toán.

Cú pháp trong bài viết này tham chiếu theo chuẩn **C++11**. Các phần có ngữ nghĩa khác nhau sẽ lấy **C++11** làm chuẩn, còn cú pháp của C++14, C++17,... sẽ được đề cập tùy trường hợp và có chú thích riêng.

## Từ khóa chỉ định kiểu `auto`

Từ khóa chỉ định kiểu `auto` dùng để tự động suy luận kiểu dữ liệu của biến,... Ví dụ:

```cpp
auto a = 1;        // a có kiểu int
auto b = a + 0.1;  // b có kiểu double
```

Lưu ý `auto` sẽ loại bỏ tham chiếu; nếu không muốn phát sinh chi phí sao chép, cần chỉ định thủ công:

```cpp
int a = 1;
int& b = a;
auto c = b;   // c có kiểu int, có chi phí sao chép
auto& e = a;  // e có kiểu int&, không có chi phí sao chép
```

## Từ khóa chỉ định `decltype`

`decltype` có thể suy luận kiểu dựa trên **thực thể** hoặc **biểu thức**. Lưu ý rằng cách suy luận kiểu của hai trường hợp này khác nhau, sử dụng sai có thể gây ra tham chiếu lơ lửng (dangling reference). Trong thi đấu ít dùng, ở đây chỉ giới thiệu sơ lược.

```cpp
#include <iostream>
#include <vector>

int main() {
  int a = 1926;
  decltype(a) b;        // Suy luận theo thực thể, b có kiểu int
  decltype(1 + 1) c;    // Suy luận theo biểu thức, c có kiểu int
  decltype((a)) d = a;  // Suy luận theo biểu thức, d có kiểu int&!
  std::vector<decltype(b)>
      vec;  // Suy luận theo thực thể, vec có kiểu std::vector<int>
  return 0;
}
```

## constexpr

> Xem thêm [Biểu thức hằng constexpr (C++11)](const.md#biểu-thức-hằng-constexpr-c11)

## Vòng lặp `for` dựa trên phạm vi (Range-based `for` loop)

Việc dùng vòng lặp `for` theo phạm vi để duyệt các đối tượng có thể lặp có hiệu suất tương đương với việc dùng iterator. Hai cách trên thường nhanh hơn việc duyệt theo chỉ số, vì không cần đánh địa chỉ dựa trên chỉ số.

Dưới đây là cú pháp đơn giản của vòng lặp `for` dựa trên phạm vi:

```cpp
for (item_declaration : range_initializer) statement
```

Ví dụ:

```cpp
std::array<int, 4> arr = {1, 2, 3, 4};
for (int x : arr) {
  std::cout << x << std::endl;
}
```

Đoạn mã sinh ra từ cú pháp trên tương đương về mặt hiệu quả với đoạn mã sau:

```cpp
std::array<int, 4> arr = {1, 2, 3, 4};
for (auto px = arr.begin(), ed = arr.end(); px != ed; ++px) {
  std::cout << *px << std::endl;
}
```

### item-declaration (Khai báo phần tử)

Khai báo một biến để nhận phần tử từ container ở vế phải; kiểu của biến phải khớp với kiểu phần tử con bên trong container. Có thể dùng `auto` để tự động suy luận kiểu; với kiểu phức tạp thường dùng `auto&` để tránh chi phí sao chép.

### range-initializer (Trình khởi tạo phạm vi)

Trình khởi tạo phạm vi có thể là bất kỳ đối tượng có thể lặp nào (ví dụ như mảng, hoặc đối tượng lớp có định nghĩa các hàm thành viên `begin` và `end`). Nếu đưa vào một biểu thức, biểu thức đó cũng chỉ được tính một lần.

Ví dụ:

```cpp
int a[] = {1, 1, 4, 5, 1, 4};
std::vector<int> b{1, 1, 4, 5, 1, 4};
std::map<std::string, int> c{{"114", 114}, {"514", 514}};
for (int i : a) std::cout << i;
for (auto i : b) std::cout << i;
// Kiểu của i bên dưới là std::pair<const std::string, int>&
for (auto& i : c) std::cout << i.first << i.second;
for (auto i : {1, 1, 4, 5, 1, 4}) std::cout << i;
```

### Hỗ trợ `for` theo phạm vi cho kiểu tự định nghĩa

Chỉ cần cung cấp các hàm thành viên `begin` và `end`, kiểu trả về cần hỗ trợ phép so sánh, phép tăng (`++`) và giải tham chiếu (toán tử `*`).

Dưới đây là một ví dụ:

```cpp
#include <iostream>

struct C {
  int a[4];

  int* begin() { return a; }

  int* end() { return a + 4; }
};

int main() {
  C c = {1, 9, 2, 6};
  for (auto i : c) std::cout << i << " ";
  std::cout << std::endl;
  // output: 1 9 2 6
  return 0;
}
```

### Câu lệnh khởi tạo (C++20)

Trong C++20 còn có thể sử dụng câu lệnh khởi tạo (init-statement) để thực hiện một số chức năng, ví dụ như bộ đếm vòng lặp:

```cpp
#include <iostream>
#include <vector>

int main() {
  std::vector<int> v = {0, 1, 2, 3, 4, 5};

  for (int counter = 0; auto i : v)  // câu lệnh khởi tạo (C++20)
    std::cout << counter++ << ' ' << i << std::endl;
}
```

## Ràng buộc có cấu trúc (C++17)

Ràng buộc có cấu trúc (Structured binding) là một cú pháp tiện lợi (syntactic sugar) do C++17 cung cấp, giúp trích xuất thuận tiện các phần tử con hoặc tham chiếu tới phần tử con, như sau:

```cpp
struct C {
  int x{1}, y{2};
};

int arr[]{4, 5, 6};

auto [c1, c2] = C{};       // c1=1, c2=2; kiểu int
auto& [a1, a2, a3] = arr;  // a1=arr[0], a2=arr[1], a3=arr[2]; kiểu int&
```

Lưu ý các điểm sau:

-   Số lượng biến khai báo ở vế trái và số lượng phần tử con của đối tượng ở vế phải phải bằng nhau
-   Khai báo kiểu cần sử dụng `auto`
-   Có thể dùng bổ ngữ `&` để lấy tham chiếu

Bạn có thể viết như sau khi duyệt container `map`:

```cpp
std::map<std::string, int> m = {{"k1", 1}, {"k2", 2}};

// Dùng "auto&", không có chi phí sao chép
for (auto& [k, v] : m) {
  // Kiểu của k là const std::string&, vì khóa mặc định có từ khóa const
  // Kiểu của v là int&
  std::cout << k << ' ' << v << std::endl;
}
```

## Bộ giá trị `std::tuple`

[Tuple](https://zh.cppreference.com/w/cpp/utility/tuple) được định nghĩa trong tệp tiêu đề `<tuple>`, là sự mở rộng của `std::pair`, có thể lưu trữ nhiều giá trị thuộc các kiểu khác nhau. Hãy xem một ví dụ sau:

```cpp
#include <iostream>
#include <tuple>
#include <vector>

constexpr auto expr = 4 - 1;  // expr = 3

int main() {
  std::vector<int> vec = {1, 9, 2, 6, 0};
  std::tuple<int, int, std::string, std::vector<int>> tup =
      std::make_tuple(817, 114, "514", vec);

  // Dùng get<> để lấy phần tử con, biểu thức trong ngoặc nhọn phải là biểu thức
  // hằng nguyên
  for (auto i : std::get<expr>(tup)) std::cout << i << " ";
  // Phần tử đầu tiên có chỉ số là 0, nên std::get<3> cho ta một
  // std::vector<int>
  return 0;
}
```

Từ C++17 trở đi có thể dùng ràng buộc có cấu trúc để trích xuất giá trị, như sau:

```cpp
std::vector<int> vec = {1, 9, 2, 6, 0};
std::tuple<int, int, std::string, std::vector<int>> tup =
    std::make_tuple(817, 114, "514", vec);

auto& [a, b, c, d] = tup;  // Ràng buộc có cấu trúc C++17
std::cout << a << ' ' << b << c << std::endl;
std::cout << d.size() << ' ' << d[2] << std::endl;
```

### Hàm thành viên

| Hàm         | Tác dụng                                      |
| ----------- | --------------------------------------------- |
| `operator=` | Gán nội dung của một `tuple` cho `tuple` khác |
| `swap`      | Hoán đổi nội dung của hai `tuple`             |

Ví dụ:

```cpp
constexpr std::tuple<int, int> tup = {1, 2};
std::tuple<int, int> tupA = {2, 3}, tupB;
tupB = tup;
tupB.swap(tupA);
```

### Hàm không phải thành viên

| Hàm                | Tác dụng                                                                      |
| ------------------ | ----------------------------------------------------------------------------- |
| `make_tuple`       | Tạo một đối tượng `tuple`, kiểu của nó được xác định theo từng đối số thực tế |
| `std::get`         | Truy cập phần tử chỉ định theo kiểu tuple                                     |
| `std::tie`         | Gán các giá trị trong tuple vào các biến đã có                                |
| `operator==`, v.v. | So sánh các giá trị trong `tuple` theo thứ tự từ điển                         |
| `std::swap`        | Thuật toán `std::swap` được chuyên biệt hóa                                   |

Ví dụ:

```cpp
std::tuple<int, int> tupA = {2, 3}, tupB;
tupB = std::make_tuple(1, 2);
std::swap(tupA, tupB);
std::cout << std::get<1>(tupA) << std::endl;
int x;
std::tie(x, std::ignore) = tupB;
std::cout << x << std::endl;
```

`std::tie` gán các phần tử của tuple vào các biến đã có, có thể dùng `std::ignore` để bỏ qua các phần tử không cần thiết. Ràng buộc có cấu trúc trực tiếp khai báo các biến mới (hỗ trợ ràng buộc theo giá trị hoặc tham chiếu), và bắt buộc phải nhận tất cả các phần tử.

## Đối tượng hàm

Đối tượng có thể sử dụng toán tử gọi hàm `operator()` được gọi là đối tượng hàm (FunctionObject).

Đây không phải là một tính năng ngôn ngữ, mà là một [khái niệm hoặc yêu cầu (concept/named requirement)](https://zh.cppreference.com/w/cpp/named_req/FunctionObject), được sử dụng rộng rãi trong thư viện chuẩn.

Đối tượng hàm có thể chia đại khái thành hai loại:

1.  Con trỏ hàm
2.  Đối tượng lớp nạp chồng toán tử `operator()`

[Lambda](./lambda.md) là một ví dụ điển hình của loại đối tượng hàm thứ hai: nó lưu trữ các nội dung được bắt giữ (capture) trong các biến thành viên và nạp chồng toán tử gọi hàm.

## Biểu thức Lambda

> Vui lòng tham khảo trang [Biểu thức Lambda](lambda.md).

## std::function

???+ warning "Lưu ý chi phí hiệu năng"
    `std::function` sẽ tạo ra một mức chi phí hiệu năng nhất định; qua kiểm thử [Benchmark](./lambda.md#đệ-quy-trong-lambda), thông thường nó gây suy giảm hiệu năng từ 2 đến 3 lần trở lên.
    
    Nguyên nhân là do nó sử dụng kỹ thuật xóa kiểu (type erasure), thường được hiện thực thông qua cơ chế hàm ảo (virtual function), mà việc gọi hàm ảo sẽ phát sinh thêm [chi phí](https://stackoverflow.com/questions/5057382/what-is-the-performance-overhead-of-stdfunction).
    
    Hãy cân nhắc sử dụng [**Biểu thức Lambda**](./lambda.md) hoặc [**Đối tượng hàm**](#đối-tượng-hàm) để thay thế.

`std::function` là trình bao bọc hàm đa năng, được định nghĩa trong tệp tiêu đề `<functional>`.

Một thực thể của `std::function` có thể lưu trữ, sao chép và gọi bất kỳ đối tượng [**Callable (Có thể gọi)**](https://zh.cppreference.com/w/cpp/named_req/Callable) nào, bao gồm [**Biểu thức Lambda**](./lambda.md), con trỏ hàm thành viên hoặc các [**Đối tượng hàm**](#đối-tượng-hàm) khác.

Nếu `std::function` không chứa bất kỳ đối tượng có thể gọi nào (ví dụ như khi khởi tạo mặc định), việc gọi nó sẽ ném ra ngoại lệ [`std::bad_function_call`](https://zh.cppreference.com/w/cpp/utility/functional/bad_function_call).

```cpp
#include <functional>
#include <iostream>

struct Foo {
  Foo(int num) : num_(num) {}

  void print_add(int i) const { std::cout << num_ + i << '\n'; }

  int num_;
};

void print_num(int i) { std::cout << i << '\n'; }

struct PrintNum {
  void operator()(int i) const { std::cout << i << '\n'; }
};

int main() {
  // Lưu trữ hàm tự do
  std::function<void(int)> f_display = print_num;
  f_display(-9);

  // Lưu trữ Lambda
  std::function<void()> f_display_42 = []() { print_num(42); };
  f_display_42();

  // Lưu trữ lời gọi tới hàm thành viên
  std::function<void(const Foo&, int)> f_add_display = &Foo::print_add;
  const Foo foo(314159);
  f_add_display(foo, 1);
  f_add_display(314159, 1);

  // Lưu trữ lời gọi tới bộ truy cập thành viên dữ liệu
  std::function<int(Foo const&)> f_num = &Foo::num_;
  std::cout << "num_: " << f_num(foo) << '\n';

  // Lưu trữ lời gọi tới đối tượng hàm
  std::function<void(int)> f_display_obj = PrintNum();
  f_display_obj(18);
}
```

## Khuôn mẫu hàm khả biến (Variadic function template)

Trước C++11, cả khuôn mẫu lớp (class template) và khuôn mẫu hàm (function template) đều chỉ có thể nhận một số lượng cố định các tham số khuôn mẫu. C++11 cho phép số lượng **tùy ý**, kiểu **tùy ý** các tham số khuôn mẫu.

Ở đây chỉ giới thiệu ngắn gọn về khuôn mẫu **hàm** khả biến.

Khuôn mẫu hàm `fun` được khai báo trong đoạn mã sau có thể nhận số lượng tùy ý, kiểu tùy ý các tham số khuôn mẫu làm tham số hình thức khuôn mẫu của nó.

```cpp
template <typename... Clazz>
void fun(Clazz... paras) {}
```

`paras` là một gói tham số hàm (function parameter pack), nhận 0 hoặc nhiều đối số hàm. `Clazz` là một gói tham số khuôn mẫu (template parameter pack), nhận 0 hoặc nhiều đối số khuôn mẫu (phi kiểu, kiểu hoặc khuôn mẫu); khi đánh dấu bằng `typename` thì chỉ nhận kiểu.

Có thể hiểu đơn giản như sau:

-   Gói tham số khuôn mẫu thường là các tên kiểu (nhưng cũng có thể dùng hằng số thời điểm biên dịch hoặc tên khuôn mẫu)
-   Gói tham số hàm thường là các tên biến

Bây giờ có thể gọi hàm `fun` như sau:

```cpp
fun();
fun(1);
fun(1, 2, 3);
fun(1, 0.0, "abc");
```

### Mở rộng gói tham số (Parameter pack expansion)

#### Cú pháp mở rộng gói tham số

Mở rộng gói tham số rất đơn giản, chỉ cần dùng `...`, các phần tử sẽ tự động được ngăn cách bằng `,`. Ví dụ:

```cpp
template <class A, class... C>
void func(A arg1, C... arg2) {
  // C là gói tham số khuôn mẫu
  tuple<A, C...>();  // Mở rộng thành tuple<int, int, double, bool>();

  // arg2 là gói tham số hàm
  func(arg2...);  // Mở rộng thành func( 2, 1.1, true );
}

func(1, 2, 1.1, true);
```

Khi mở rộng gói tham số còn có thể kèm theo phép toán cần thiết, ví dụ:

```cpp
template <class A, class... C>
void func(A arg1, C... arg2) {
  func((arg2 + 1)...);
  // Mở rộng thành func( (2+1) , (1.1+1), (2.1f+1) );
}

func(1, 2, 1.1, 2.1f);
```

#### Hàm kết thúc (Base case)

Hàm trên không thể chạy được, vì số lượng tham số giảm dần, cuối cùng trở thành không có tham số và báo lỗi.

Ta cần chỉ định điều kiện dừng bằng cách cung cấp một hàm thông thường, như sau:

```cpp
void func() {}

template <class A, class... C>
void func(A arg1, C... arg2) {
  std::cout << arg1 << std::endl;
  func((arg2 + 1)...);
}

func(1, 2, 1.1, 2.1f);
```

Như vậy, khi số lượng tham số khác 0 sẽ gọi khuôn mẫu, còn khi không có tham số sẽ gọi hàm thông thường, và chương trình có thể chạy bình thường.

### Biểu thức gập (Fold expressions, C++17)

C++17 cung cấp một cú pháp tiện lợi để xử lý **gói tham số hàm**, cú pháp của nó như sau (bắt buộc phải bọc trong ngoặc đơn):

1.  `( pack op ... )`, sẽ trở thành `(E1 op (... op (EN-1 op EN)))`
2.  `( ... op pack )`, sẽ trở thành `(((E1 op E2) op ...) op EN)`
3.  `( pack op ... op init )`, sẽ trở thành `(E1 op (... op (EN−1 op (EN op I))))`
4.  `( init op ... op pack )`, sẽ trở thành `((((I op E1) op E2) op ...) op EN)`

Minh họa đơn giản sẽ dễ hiểu ngay:

```cpp
template <class... C>
void func(C... args) {
  (std::cout << ... << args) << std::endl;
  // Cú pháp 4, tương đương với ↓
  // ( ( ( std::cout << 1 ) << 2.1 ) << true ) << std::endl;
  // Xuất ra: 12.11  Lưu ý true được xuất thành 1, vì ở đây không chỉ định
  // boolalpha

  std::cout << (args && ...) << std::endl;
  // Cú pháp 1, tương đương với ↓
  // std::cout << ( 1 && ( 2.1 && true ) ) ) << std::endl;
  // Xuất ra: 1
}

func(1, 2.1, true);
```

### Khuôn mẫu hàm viết tắt (Abbreviated function template, C++20)

Từ C++20 có thể trực tiếp dùng `auto ...` làm kiểu tham số để viết tắt khuôn mẫu hàm:

```cpp
void func(auto... args) { (std::cout << ... << args) << std::endl; }
```

Lưu ý về bản chất nó vẫn là khuôn mẫu hàm, tương đương với cách viết sau:

```cpp
template <class... T>
void func(T... args) {
  (std::cout << ... << args) << std::endl;
}
```

## Thư viện Ranges (C++20)

> Thư viện Ranges là một phần mở rộng của thư viện iterator và thuật toán tổng quát, giúp iterator và thuật toán trở nên mạnh mẽ hơn thông qua việc kết hợp, đồng thời giảm thiểu lỗi.

Range (phạm vi) là một dãy có thể duyệt qua, bao gồm mảng, container, view, v.v.

Khi cần thực hiện các thao tác phức tạp trên các phạm vi như container, [thư viện Ranges](https://zh.cppreference.com/w/cpp/ranges) có thể đơn giản hóa việc viết thuật toán và làm mã nguồn rõ ràng hơn.

### View (Khung nhìn)

View là một đối tượng gọn nhẹ, hiện thực một số thuật toán thông qua cơ chế đặc biệt (như iterator tùy chỉnh), cung cấp thêm nhiều cách duyệt cho phạm vi nhằm đáp ứng nhu cầu.

Thư viện Ranges đã hiện thực sẵn một số view thường dùng, chia đại khái thành hai loại:

1.  **Range factories (Trình tạo phạm vi)**, dùng để khởi tạo một số phạm vi đặc biệt; dùng loại này giúp lược bỏ bước khởi tạo container thủ công, giảm chi phí và sinh trực tiếp một phạm vi.
2.  **Range adaptors (Bộ điều hợp phạm vi)**, cung cấp đa dạng hỗ trợ duyệt, vừa có thể gọi như hàm, vừa có thể nối bằng toán tử đường ống `|` để thực hiện gọi chuỗi (method chaining).

**Range adaptors** đóng vai trò là [**RangeAdaptorClosureObject**](https://zh.cppreference.com/w/cpp/named_req/RangeAdaptorClosureObject), cũng thuộc nhóm [**Đối tượng hàm**](#đối-tượng-hàm); chúng nạp chồng `operator|` để có thể lắp ghép lại giống như đường ống.

??? note "Toán tử đường ống (Pipe operator)"
    Ở đây `|` cần được hiểu là toán tử đường ống, chứ không phải toán tử OR theo bit; cách dùng này bắt nguồn từ [pipe (đường ống)](https://zh.wikipedia.org/wiki/%E7%AE%A1%E9%81%93_%28Unix%29) trong Linux.

Ngay cả trong các thao tác phức tạp, nó vẫn giữ được tính dễ đọc tốt với đặc tính sau:

Nếu A, B, C là các RangeAdaptorClosureObject, R là một phạm vi nào đó, các chữ cái khác là các đối số hợp lệ có thể có, thì biểu thức

    R | A(a) | B(b) | C(c, d)

tương đương với

    C(B(A(R, a), b), c, d)

Dưới đây là ví dụ với `ranges::filter_view` và `ranges::iota_view`:

```cpp
#include <iostream>
#include <ranges>

int main() {
  const auto even = [](int i) { return 0 == i % 2; };

  for (int i : std::views::iota(0, 6) | std::views::filter(even))
    std::cout << i << ' ';
}
```

1.  Range factory `std::views::iota(0, 6)` sinh ra một phạm vi dãy số nguyên từ 0 đến 5
2.  Range adaptor `std::views::filter(even)` lọc phạm vi trước đó, tạo ra một phạm vi chỉ còn lại các số chẵn
3.  Hai thao tác được nối với nhau bằng toán tử đường ống

Đoạn mã trên không cần cấp phát thêm vùng nhớ heap để lưu phạm vi sinh ra ở mỗi bước; các phép sinh và lọc thực tế diễn ra trong quá trình duyệt (cụ thể hơn là quá trình khởi tạo, tăng và giải tham chiếu iterator bên trong), tức là chi phí bằng không (Zero Overhead).

Đồng thời, vòng đời của phạm vi đầu vào bên ngoài tương đương với vòng đời các phần tử bên trong của **Range adaptor**. Nếu phạm vi bên ngoài (như container, range factory) đã bị hủy, thì việc tiếp tục duyệt các view này sẽ có hiệu ứng giống như giải tham chiếu con trỏ lơ lửng, thuộc về hành vi không xác định (Undefined Behavior).

Để tránh tình huống trên, cần yêu cầu nghiêm ngặt vòng đời của bộ điều hợp phải nằm gọn trong vòng đời của bất kỳ phạm vi nào mà nó sử dụng.

???+ note "Khi phạm vi bị hủy, các phần tử trong view đều bị lơ lửng"
    ```cpp
    #include <iostream>
    #include <ranges>
    #include <vector>
    
    using namespace std;
    
    int main() {
      auto view = [] {
        vector<int> vec{1, 2, 3, 4, 5};
        return vec | std::views::filter([](int i) { return 0 == i % 2; });
      }();
    
      for (int i : view)
        cout
            << i
            << ' ';  // hành vi không xác định lúc chạy (runtime undefined behavior)
    
      return 0;
    }
    ```

### Thuật toán có ràng buộc (Constrained Algorithm)

> C++20 cung cấp phiên bản có ràng buộc cho hầu hết các thuật toán trong không gian tên `std::ranges`, cho phép chỉ định phạm vi bằng cặp iterator - sentinel hoặc một range đơn lẻ làm đối số, đồng thời hỗ trợ projection (phép chiếu) và các đối tượng có thể gọi dạng con trỏ thành viên. Ngoài ra còn thay đổi kiểu trả về của hầu hết thuật toán để trả về toàn bộ thông tin hữu ích tiềm năng được tính toán trong quá trình thực thi thuật toán.

Các thuật toán này có thể được hiểu là phiên bản cải tiến của các thuật toán trong thư viện chuẩn cũ; tất cả đều là đối tượng hàm, cung cấp các hàm nạp chồng thân thiện hơn và kiểm tra kiểu tham số đầu vào (dựa trên [`concept`](https://zh.cppreference.com/w/cpp/language/constraints)). Trước tiên hãy xem ví dụ so sánh giữa `std::sort` và `ranges::sort`:

```cpp
#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
  vector<int> vec{4, 2, 5, 3, 1};

  sort(vec.begin(), vec.end());  // {1, 2, 3, 4, 5}

  for (const int i : vec) cout << i << ", ";
  cout << '\n';

  ranges::sort(vec, ranges::greater{});  // {5, 4, 3, 2, 1}

  for (const int i : vec) cout << i << ", ";

  return 0;
}
```

`ranges::sort` và `sort` có cách hiện thực thuật toán giống nhau, nhưng `ranges::sort` cung cấp bản nạp chồng dựa trên phạm vi, giúp truyền tham số gọn gàng hơn. Đa số các thuật toán khác trong không gian tên `std` cũng có phiên bản nạp chồng theo phạm vi tương ứng nằm trong không gian tên `ranges`.

Kết hợp các tham số phạm vi này với các view ở phần trên, ta có thể thực hiện các thao tác phức tạp mà vẫn giữ được tính dễ đọc của mã nguồn. Hãy xem một ví dụ (yêu cầu C++23):

```cpp
#include <algorithm>
#include <array>
#include <iostream>
#include <ranges>

using namespace std;

int main() {
  const auto& inputs = views::iota(0u, 9u);  // Sinh dãy số nguyên từ 0 đến 8
  const auto& chunks =
      inputs | views::chunk(3);  // Chia dãy thành các khối, mỗi khối 3 phần tử
  const auto& cartesian_product = views::cartesian_product(
      chunks, chunks);  // Tính tích Descartes của các khối với chính nó

  for (const auto [l_chunk, r_chunk] : cartesian_product)
    // Tính tổng các số nguyên trong hai khối thuộc tích Descartes
    cout << ranges::fold_left(l_chunk, 0u, plus{}) +
                ranges::fold_left(r_chunk, 0u, plus{})
         << ' ';
}
```

???+ note "Đầu ra:"
    6 15 24 15 24 33 24 33 42

## Tham khảo

1.  [Tài liệu tham khảo C++](https://zh.cppreference.com/)
