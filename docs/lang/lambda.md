**Lưu ý**: Xét theo tình huống thực tế của lập trình thi đấu, bài viết này không giới thiệu toàn diện về cú pháp mà chỉ trình bày những phần có thể được sử dụng trong lập trình thi đấu.

Cú pháp trong bài viết này tham chiếu theo chuẩn **C++11**, các cú pháp ở phiên bản chuẩn cao hơn sẽ được đề cập tùy trường hợp và có chú thích riêng.

## Biểu thức Lambda

Biểu thức Lambda được đặt tên theo phép tính $\lambda$ trong toán học, tương ứng trực tiếp với trừu tượng hóa lambda trong đó. Trình biên dịch khi biên dịch sẽ dựa vào cú pháp để sinh ra một [**hàm đối tượng**](./new.md#đối-tượng-hàm) ẩn danh, lấy các biến được bắt (capture) làm thành viên của nó, còn tham số và thân hàm được dùng để cài đặt nạp chồng `operator()`.

??? note "Hàm đối tượng (Function Object)"
    Hàm đối tượng là một loại đối tượng lớp, thường được cài đặt bằng cách nạp chồng `operator()`, do đó có thể được gọi giống như hàm. So với hàm thông thường, hàm đối tượng có nhiều ưu điểm, chẳng hạn như có thể lưu giữ trạng thái, có thể truyền làm tham số cho các hàm khác, v.v.

Dưới đây là một dạng cú pháp của lambda:

```text
[capture] (parameters) mutable -> return-type {statement}
```

Bản thân biểu thức Lambda là một lớp, sau khi khai triển sẽ có dạng như sau:

<!-- scripts.linter.preprocess.fix_details off -->

```text
class Lambda_1 {
 private:
  Lambda_1() : capture-list(init-value) { }

 public:
  return-type operator()(parameters) const { statement }

 private:
  mutable capture-list
};
```

<!-- scripts.linter.preprocess.fix_details on -->

Capture rỗng có thể chuyển đổi ngầm định thành con trỏ hàm, ví dụ:

```cpp
void (*f)(int, int) = [](int, int) -> void {};
```

Dưới đây sẽ giới thiệu lần lượt từng phần trong cú pháp.

### statement (Thân hàm)

Thân hàm của biểu thức Lambda tương tự như thân hàm của hàm thông thường; ngoài việc có thể truy cập tham số và biến toàn cục, nó còn có thể truy cập các biến đã [bắt (capture)](#capture-mệnh-đề-bắt-giữ).

### capture (Mệnh đề bắt giữ)

Lambda bắt đầu bằng mệnh đề capture, chỉ định các biến cần bắt. Danh sách bắt có thể để trống, hoặc chỉ định cách thức bắt: các biến có tiền tố `&` được truy cập thông qua [tham chiếu](./reference.md), các biến không có tiền tố này được truy cập theo giá trị.

Chúng ta cũng có thể sử dụng chế độ bắt mặc định để bắt toàn bộ các biến được nhắc đến trong Lambda: `&` biểu thị tất cả các biến được bắt đều truy cập thông qua tham chiếu, `=` biểu thị tất cả các biến được bắt đều truy cập theo giá trị.

Sau khi dùng bắt mặc định, vẫn có thể chỉ định **tường minh** chế độ bắt cho một số biến cụ thể.

Nếu cần truy cập biến bên ngoài `a` theo tham chiếu và biến bên ngoài `b` theo giá trị, tất cả các mệnh đề capture sau đều hợp lệ:

-   `[&a, b]`
-   `[b, &a]`
-   `[&, b]`
-   `[b, &]`
-   `[=, &a]`

Đồng thời, danh sách bắt cũng có thể dùng để khai báo biến, kiểu dữ liệu được suy luận từ bộ khởi tạo, tương tự như việc khai báo biến bằng `auto`.

Dưới đây là một số ví dụ phổ biến:

```cpp
int a = 0;
auto f0 = []() { return a * 9; };   // Error, không thể truy cập 'a'
auto f1 = [a]() { return a * 9; };  // OK, 'a' được "bắt" theo giá trị
auto f2 = [&a]() { return a++; };  // OK, 'a' được "bắt" theo tham chiếu
auto f3 = [v = a + 1]() {
  return v + 1;
};  // OK, khai báo biến v bằng bộ khởi tạo, có cùng kiểu với a

// Lưu ý, khi sử dụng bắt theo tham chiếu, hãy đảm bảo a chưa bị hủy tại thời
// điểm được gọi
auto b = f2();  // f2 lấy giá trị của a từ danh sách bắt, không cần truyền a qua
                // tham số
```

#### generalized capture (Bắt kèm khởi tạo) (C++14)

Kể từ C++14, capture không chỉ có thể bắt biến bên ngoài mà còn có thể khai báo và khởi tạo biến mới, ví dụ:

```cpp
auto f1 = [val = 520]() {
  return val;
};  // OK, định nghĩa val kiểu int, giá trị khởi tạo 520, kiểu trả về int

auto f2 = [val = 520LL]() {
  return val;
};  // OK, định nghĩa val kiểu long long, giá trị khởi tạo 520, kiểu trả về long
    // long

auto f3 = [val = "520"]() {
  return val;
};  // OK, định nghĩa val kiểu const char*, giá trị khởi tạo "520", kiểu trả về
    // const char*

auto f4 = [val = "520"s]() {
  return val;
};  // OK, từ C++14 trở đi, cần using namespace std; hoặc using namespace
    // std::literals; định nghĩa val kiểu std::string, giá trị khởi tạo
    // std::string("520"), kiểu trả về std::string

auto f5 = [val = std::string("520")]() {
  return val;
};  // OK, định nghĩa val kiểu std::string, giá trị khởi tạo std::string("520"),
    // kiểu trả về std::string

auto f6 = [val = std::vector<int>(3, 6)]() {
  return val;
};  // OK, định nghĩa val kiểu std::vector<int>, kích thước 3, các phần tử điền
    // 6, kiểu trả về std::vector<int>

auto f7 = [val = 520]() -> int {
  return val;
};  // OK, định nghĩa val kiểu int, giá trị khởi tạo 520, kiểu trả về int

auto f8 = [val = 520]() -> long long {
  return val;
};  // OK, định nghĩa val kiểu int, giá trị khởi tạo 520, kiểu trả về long long
```

Khi định nghĩa biến mới không được phép bỏ qua giá trị khởi tạo, kiểu của biến được quyết định bởi kiểu của giá trị khởi tạo, tương đương với:

```text
auto val = init-value;
```

Dưới đây là cách viết sai:

```cpp
auto f = [val]() { return val; };  // Error: 'val' was not declared in this
                                   // scope, identifier "val" is undefined
```

Giá trị khởi tạo cũng có thể là biến bên ngoài, ví dụ:

```cpp
int value = 520;
auto f = [val = value]() { return val; };
std::cout << f();  // Output: 520
```

`val` cũng có thể là kiểu tham chiếu, tham chiếu đến một biến bên ngoài, qua đó đặt bí danh cho biến bên ngoài được bắt theo tham chiếu, ví dụ:

```cpp
int value = 520;

auto f = [&val = value]() {
  return val;
};  // OK, định nghĩa val kiểu int&, kiểu trả về int, tương đương int& val =
    // value;

std::cout << f() << '\n';  // Output: 520

value = 1314;

std::cout << f() << '\n';  // Output: 1314
```

Việc bắt biến bên ngoài và định nghĩa biến mới có thể được sử dụng đồng thời.

Nếu bạn muốn sửa đổi biến mới được định nghĩa trong capture ở bên trong biểu thức Lambda, cần sử dụng từ khóa `mutable`; nếu là tham chiếu thì không cần, ví dụ:

```cpp
int value = 520;

{
  auto f = [val = value]() mutable -> int {
    return val = 1314;
  };  // Cần mutable
  auto val_f = f();
  std::cout << value << ' ' << val_f << std::endl;  // Output: 520 1314
}

{
  auto f = [&val = value]() -> int { return val = 1314; };  // Không cần mutable
  auto val_f = f();
  std::cout << value << ' ' << val_f << std::endl;  // Output: 1314 1314
}
```

Xem chi tiết tại [mutable (Đặc tả khả biến)](#mutable-đặc-tả-khả-biến).

Vòng đời của biến được định nghĩa trong capture đi theo đối tượng tiếp nhận biểu thức Lambda, trong các ví dụ trên là biến $f$, bởi vì bản thân Lambda thực chất là một lớp, mọi nội dung trong capture đều là biến thành viên `private` của lớp này, ví dụ:

```cpp
int main() {
  auto f = [val = 0]() mutable -> int {
    return ++val;
  };  // val được khởi tạo và gán giá trị ban đầu

  std::cout << f() << '\n';  // Output: 1
  std::cout << f() << '\n';  // Output: 2
  std::cout << f() << '\n';  // Output: 3
}  // val bị hủy cùng với f
```

### parameters (Danh sách tham số)

Trong đa số trường hợp, nó tương tự như danh sách tham số của hàm, ví dụ:

```cpp
int x[] = {5, 1, 7, 6, 1, 4, 2};
std::sort(x, x + 7, [](int a, int b) { return (a > b); });
for (auto i : x) std::cout << i << " ";
```

Đoạn mã này sẽ in ra kết quả mảng `x` sau khi được sắp xếp từ lớn đến nhỏ.

Vì **parameters (Danh sách tham số)** là tùy chọn, nếu không truyền tham số cho lambda, đồng thời khai báo của nó không chứa [mutable](#mutable-đặc-tả-khả-biến) và không có kiểu trả về đặt sau (trailing return type), thì có thể lược bỏ cặp dấu ngoặc đơn rỗng.

??? note "Tham số khai báo bằng `auto`"
    Từ **C++14** trở đi, nếu tham số sử dụng `auto` để khai báo kiểu, thì sẽ tạo ra một [biểu thức Lambda tổng quát](#lambda-tổng-quát-c14).

#### Tham số đối tượng tường minh (C++23)

Từ **C++23** trở đi, [tham số đối tượng tường minh](https://zh.cppreference.com/w/cpp/language/function#.E5.BD.A2.E5.8F.82.E5.88.97.E8.A1.A8) có thể được sử dụng trong danh sách tham số của lambda.

```cpp
auto nth_fibonacci = [](this auto self, unsigned n) -> unsigned {
  return n < 2 ? n : self(n - 1) + self(n - 2);
};

cout << nth_fibonacci(10u);
```

### mutable (Đặc tả khả biến)

Cho phép thân hàm sửa đổi các biến được bắt theo giá trị.

```cpp
int a = 0;
auto by_value = [a]() mutable { ++a; };
auto by_ref = [&a] { ++a; };

by_value();
by_ref();
```

Sau khi thực thi `by_value()`, thành viên được bắt `a` của `by_value` có giá trị là 1, nhưng biến `a` bên ngoài vẫn là 0.
Còn sau khi thực thi `by_ref()`, giá trị của biến `a` bên ngoài trở thành 1.

### return-type (Kiểu trả về)

Dùng để chỉ định kiểu trả về của biểu thức lambda. Nếu lược bỏ, trình biên dịch sẽ tự động suy luận kiểu trả về (hành vi giống hệt như hàm khai báo giá trị trả về bằng `auto`).

Khi có nhiều câu lệnh `return` mà kiểu suy luận không nhất quán, lỗi biên dịch sẽ xảy ra.

```cpp
auto lam = [](int a, int b) -> int { return 0; };

auto x1 = [](int i) { return i; };

auto x2 = [](bool condition) {
  if (condition) return 1;
  return 1.0;
};  // Error, kiểu suy luận không nhất quán
```

### Lambda tổng quát (C++14)

Sử dụng `auto` làm kiểu tham số có thể tạo ra lambda tổng quát (generic lambda).

```cpp
auto add = [](auto a, auto b) { return a + b; };
```

Trong [cpp insights](https://cppinsights.io), ta có thể quan sát định nghĩa lớp `lambda` do trình biên dịch sinh ra:

```cpp
class add_lambda {
 public:
  template <class T, class U>
  auto operator()(T a, U b) const {
    return a + b;
  }
};

add_lambda add{};
```

Cả hai khai báo tham số của `add` đều dùng `auto`, tương ứng với hai tham số mẫu `T` và `U` của hàm mẫu `operator()` trong lớp `add_lambda`.

### Đệ quy trong Lambda

Trước tiên hãy xem một ví dụ biên dịch thất bại:

```cpp
int n = 10;

auto dfs = [&](int i) -> void {
  if (i == n)
    return;
  else
    dfs(i + 1);  // Error: a variable declared with an auto type specifier
                 // cannot appear in its own initializer
};
```

Ở đây chúng ta thử bắt $dfs$ trong danh sách bắt, nhưng có một vấn đề: kiểu của $dfs$ là `auto`, phải đợi vế phải dấu bằng suy luận kiểu xong thì mới suy luận được kiểu của $dfs$, trong khi Lambda muốn bắt $dfs$ thì bắt buộc phải xác định được kiểu của $dfs$ trước mới có thể tạo biến tham chiếu của nó, điều này sẽ rơi vào vòng lặp luẩn quẩn.

Làm thế nào để giải quyết vấn đề này?

1.  Chỉ định tường minh kiểu của $dfs$, có thể dùng `std::function` thay thế.

    ???+ example "Sửa đoạn mã trên thành:"
        ```cpp
        int n = 10;
        
        std::function<void(int)> dfs = [&](int i) -> void {
          if (i == n)
            return;
          else
            dfs(i + 1);  // OK
        };
        
        dfs(1);
        ```

    ??? warning "Không khuyến khích sử dụng đệ quy cài đặt bằng [`std::function`](./new.md#stdfunction)"
        Cơ chế xóa kiểu (type erasure) của `std::function` thường cần cấp phát thêm bộ nhớ, đồng thời thao tác định địa chỉ do gọi gián tiếp mang lại sẽ làm giảm hiệu năng thêm nữa.
        
        Trong bài kiểm tra [Benchmark](https://quick-bench.com/q/U5qf_dHHKsSyVU83jmt0p_U541c), sử dụng trình biên dịch Clang 17 với thư viện chuẩn libc++, cách cài đặt bằng `std::function` chậm hơn khoảng 2.5 lần so với cài đặt đệ quy bằng lambda.
        
        ??? note "Mã kiểm thử"
            ```cpp
            #include <algorithm>
            #include <functional>
            #include <numeric>
            #include <random>
            
            using namespace std;
            
            const auto& nums = [] {
              random_device rd;
              mt19937 gen{rd()};
              array<unsigned, 32> arr{};
            
              std::iota(arr.begin(), arr.end(), 0u);
              ranges::shuffle(arr, gen);
            
              return arr;
            }();
            
            static void std_function_fib(benchmark::State& state) {
              std::function<int(int)> fib;
            
              fib = [&](int n) { return n <= 2 ? 1 : fib(n - 1) + fib(n - 2); };
            
              unsigned i = 0;
            
              for (auto _ : state) {
                auto res = fib(nums[i]);
                benchmark::DoNotOptimize(res);
            
                ++i;
            
                if (i == nums.size()) i = 0;
              }
            }
            
            BENCHMARK(std_function_fib);
            
            static void template_lambda_fib(benchmark::State& state) {
              auto n_fibonacci = [](const auto& self, int n) -> int {
                return n <= 2 ? 1 : self(self, n - 1) + self(self, n - 2);
              };
            
              unsigned i = 0;
            
              for (auto _ : state) {
                auto res = n_fibonacci(n_fibonacci, nums[i]);
                benchmark::DoNotOptimize(res);
            
                ++i;
            
                if (i == nums.size()) i = 0;
              }
            }
            
            BENCHMARK(template_lambda_fib);
            ```
2.  Không bắt $dfs$, mà lấy thông qua việc truyền tham số hàm.

    ???+ example "Sửa đoạn mã trên thành:"
        ```cpp
        int n = 10;
        
        // Trong danh sách tham số có tham số kiểu auto, khi đó hàm operator() trong lớp
        // Lambda này sẽ được định nghĩa là hàm mẫu (function template), hàm mẫu có thể
        // được khởi tạo thực thể (instantiate) sau khi được gọi
        auto dfs = [&](auto& self,
                       int i)
            -> void  // [&] chỉ bắt các biến được sử dụng, nên sẽ không bắt auto dfs
        {
          if (i == n)
            return;
          else
            self(self, i + 1);  // OK
        };
        
        dfs(dfs, 1);
        ```

    ???+ note "Sự khác biệt giữa `auto self`, `auto& self` và `auto&& self`:"
        Về mặt lý thuyết, `auto& self` và `auto&& self` đều chỉ sử dụng $8$ byte (kích thước của con trỏ) để truyền tham số, không phát sinh sao chép nào khác. Cụ thể còn phụ thuộc vào cách cài đặt Lambda và tối ưu hóa tương ứng của trình biên dịch.
        Còn khi dùng `auto self` sẽ phát sinh sao chép đối tượng, kích thước sao chép phụ thuộc vào các phần tử trong danh sách bắt, vì chúng đều là biến thành viên riêng tư (private) trong lớp Lambda này.
3.  Có thể tự khai triển lớp Lambda thủ công, hoặc dùng cách viết tương tự để trực tiếp khai báo kiểu của $dfs$.

    ???+ example "Sửa đoạn mã trên thành:"
        ```cpp
        int n = 10;
        
        class Lambda_1 {
         public:
          auto operator()(int i) const -> void {
            if (i == n)
              return;
            else
              (*this)(i + 1);  // OK
          }
        
          explicit Lambda_1(int& __n) : n(__n) {}
        
         private:
          int& n;
        } dfs(n);
        
        dfs(1);
        ```
4.  Nếu lambda không bắt bất kỳ biến nào, chúng ta cũng có thể tận dụng con trỏ hàm.

    Nếu lambda không bắt bất kỳ biến nào, thì nó có thể chuyển đổi ngầm định thành con trỏ hàm. Đồng thời lúc này lambda cũng có thể được khai báo là `static`, kiểu con trỏ hàm cũng có thể được khai báo là `static`. Như vậy, lambda không cần bắt vẫn có thể truy cập con trỏ hàm, qua đó thực hiện đệ quy.

    ???+ example "Ví dụ"
        ```cpp
        static unsigned (*fptr)(unsigned);
        
        static const auto lambda = [](const unsigned a) {
          return a < 2 ? a : (*fptr)(a - 2) + (*fptr)(a - 1);
        };
        
        static auto init = [] {
          fptr = +lambda;
          // Or
          // fptr = static_cast<unsigned (*)(unsigned)>(lambda);
          return 0;
        }();
        
        cout << lambda(10);
        ```

### Ứng dụng của biểu thức Lambda

#### Làm Predicate (vị từ) cho các thuật toán trong thư viện chuẩn

Sắp xếp từ lớn đến nhỏ:

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};
std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
```

Sử dụng [std::find\_if](https://zh.cppreference.com/w/cpp/algorithm/find) để tìm phần tử đầu tiên lớn hơn 3:

```cpp
std::vector<int> v = {1, 2, 3, 4, 5};
auto it = std::find_if(v.begin(), v.end(), [](int a) { return a > 3; });
```

#### Kiểm soát vòng đời của biến trung gian

Trong lập trình thi đấu, chúng ta sẽ gặp tình huống như sau: việc khởi tạo một biến cần sử dụng các biến đã khai báo trước đó, và quá trình khởi tạo đó lại sinh ra các biến trung gian chiếm nhiều không gian bộ nhớ.

Chúng ta mong muốn hủy các biến trung gian này sớm nhất có thể để giảm mức tiêu thụ bộ nhớ. Lúc này, có thể dùng lambda để kiểm soát vòng đời của các biến trung gian đó.

```cpp
void solution(const vector<int>& input) {
  int b = [&] {
    vector<int> large_objects(input.size());
    int c = 0;

    for (int i = 0; i < large_objects.size(); ++i)
      large_objects[i] = i + input[i];

    for (int i = 0; i < input.size(); ++i) c += large_objects[input[i]];

    return c;
  }();

  // ...
}
```

So với phạm vi khối (block scope), lambda cho phép sử dụng giá trị trả về, giúp mã nguồn gọn gàng hơn; so với hàm, lambda không cần đặt thêm tên và khai báo các tham số cần bắt, giúp mã nguồn súc tích hơn.

## Tài liệu tham khảo

-   [cppreference-lambda](https://en.cppreference.com/w/cpp/language/lambda)
-   [Stackoverflow: Overhead with std::function](https://stackoverflow.com/a/33881130/11120338)
