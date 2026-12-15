> Khai báo một biến có tên là tham chiếu, tức là bí danh (alias) cho một đối tượng hoặc hàm đã tồn tại.

Tham chiếu có thể được xem như một con trỏ khác rỗng được đóng gói trong C++, dùng để truyền đối tượng mà nó trỏ tới, và bắt buộc phải trỏ tới một đối tượng khi khai báo.

Tham chiếu không phải là đối tượng, do đó không tồn tại mảng các tham chiếu, không thể lấy con trỏ tới tham chiếu, và cũng không tồn tại tham chiếu tới tham chiếu.

??? note "Kiểu tham chiếu không thuộc kiểu đối tượng"
    Nếu muốn tham chiếu có thể thực hiện các thao tác sao chép, gán thông thường, chẳng hạn như làm phần tử của container, thì cần sử dụng [`reference_wrapper`](https://zh.cppreference.com/w/cpp/utility/functional/reference_wrapper), thường được cài đặt bằng cách duy trì một con trỏ khác rỗng.

Tham chiếu chủ yếu được chia thành hai loại: tham chiếu lvalue (lvalue reference) và tham chiếu rvalue (rvalue reference).

??? note "lvalue và rvalue"
    Để tìm hiểu về lvalue và rvalue, vui lòng tham khảo trang [Phân loại giá trị](./value-category.md).

## Tham chiếu lvalue T&

Loại chúng ta thường gặp nhất là tham chiếu lvalue, tức là tham chiếu gắn với một lvalue; đồng thời, tham chiếu lvalue có `const` có thể gắn với rvalue. Dưới đây là một đoạn mã ví dụ từ [tài liệu tham khảo](https://zh.cppreference.com/w/cpp/language/reference).

```cpp
#include <iostream>
#include <string>

int main() {
  std::string s = "Ex";
  std::string& r1 = s;
  const std::string& r2 = s;

  r1 += "ample";  // Sửa r1, tức là sửa s
  // r2 += "!"; // Lỗi: không thể sửa đổi thông qua tham chiếu tới const
  std::cout << r2 << '\n';  // In r2, truy cập s, xuất ra "Example"
}
```

Nơi thường dùng tham chiếu lvalue nhất là tham số hàm, nhằm tránh việc sao chép không cần thiết.

```cpp
#include <iostream>
#include <string>

// s trong tham số là tham chiếu, khi gọi hàm sẽ không xảy ra sao chép
char& char_number(std::string& s, std::size_t n) {
  s += s;  // 's' và 'str' trong main()
           // là cùng một đối tượng, ở đây cũng cho thấy lvalue có thể đặt ở vế
           // phải dấu bằng
  return s.at(n);  // string::at() trả về tham chiếu tới char
}

int main() {
  std::string str = "Test";
  char_number(str, 1) =
      'a';  // Giá trị trả về của hàm là lvalue, có thể được gán
  std::cout << str << '\n';  // Xuất ra "TastTest"
}
```

## Tham chiếu rvalue T&& (C++ 11)

Tham chiếu rvalue là tham chiếu gắn với rvalue, dùng để di chuyển (move) đối tượng, hoặc cũng có thể dùng để **kéo dài vòng đời của đối tượng tạm thời**.

```cpp
#include <iostream>
#include <string>

using namespace std;

int main() {
  string s1 = "Test";
  // string&& r1 = s1; // Lỗi: không thể gắn vào lvalue, cần std::move hoặc
  // static_cast

  const string& r2 =
      s1 + s1;  // Hợp lệ: tham chiếu lvalue tới hằng kéo dài vòng đời
  // r2 += "Test"; // Lỗi: không thể sửa đổi thông qua tham chiếu tới hằng
  cout << r2 << '\n';

  string&& r3 = s1 + s1;  // Hợp lệ: tham chiếu rvalue kéo dài vòng đời
  r3 += "Test";
  cout << r3 << '\n';

  const string& r4 =
      r3;  // Tham chiếu rvalue có thể chuyển đổi sang lvalue có const
  cout << r4 << '\n';

  string& r5 = r3;  // Tham chiếu rvalue có thể chuyển đổi sang lvalue
  cout << r5 << '\n';
}
```

## Tham chiếu treo (Dangling reference)

Khi đối tượng mà tham chiếu trỏ tới đã bị hủy, tham chiếu sẽ trở thành tham chiếu treo; việc truy cập tham chiếu treo là hành vi không xác định (undefined behavior) và có thể dẫn đến sập chương trình.

Dưới đây là các ví dụ phổ biến về tham chiếu treo:

-   Tham chiếu tới biến cục bộ

    ```cpp
    #include <iostream>

    int& foo() {
      int a = 1;
      return a;
    }

    int main() {
      int& b = foo();
      std::cout << b << std::endl;  // Hành vi không xác định
    }
    ```

-   Tham chiếu treo do giải phóng bộ nhớ

    ```cpp
    #include <iostream>

    int main() {
      int* ptr = new int(10);
      int& ref = *ptr;
      delete ptr;

      std::cout << ref << std::endl;  // Hành vi không xác định
    }
    ```

-   Tham chiếu treo do cấp phát lại bộ nhớ

    ```cpp
    #include <iostream>

    int main() {
      std::string str = "hello";

      const char& ref = str.front();

      str.append("world");  // Có thể cấp phát lại bộ nhớ, khiến vùng nhớ ref trỏ
                            // tới bị giải phóng

      std::cout << ref << std::endl;  // Hành vi không xác định
    }
    ```

    Thao tác chèn trên các container tương tự như `std::vector`, `std::unordered_map`, v.v. đều có khả năng dẫn đến việc cấp phát lại bộ nhớ.

Khi sử dụng tham chiếu, cần luôn chú ý đến vòng đời của đối tượng mà tham chiếu trỏ tới để tránh tạo ra tham chiếu treo.

Thông thường, các công cụ kiểm tra tĩnh và thói quen viết mã tốt sẽ giúp chúng ta tránh được vấn đề tham chiếu treo.

## Các kỹ thuật tối ưu liên quan đến tham chiếu

### Loại bỏ chi phí sao chép khi truyền đối tượng không nhẹ làm tham số

Các **đối tượng không nhẹ** phổ biến gồm:

-   Các container như `vector`, `array`, `map`, v.v.
-   `string`
-   Các kiểu khác có cài đặt hoặc kế thừa hàm tạo sao chép (copy constructor), hàm tạo di chuyển (move constructor) tùy chỉnh hoặc các hàm đặc biệt tương tự

Ngược lại, việc dùng tham chiếu cho **đối tượng nhẹ** không mang lại lợi ích nào; kiểu tham chiếu khi làm tham số thậm chí có thể chiếm nhiều không gian hơn cả chính kiểu dữ liệu đó.

Điều này có thể gây ra một chút gánh nặng hiệu năng, đồng thời có thể cản trở trình biên dịch tối ưu hóa.

Những kiểu sau thuộc về **đối tượng nhẹ**

-   Các kiểu cơ bản như `int`, `float`, v.v.
-   Các [kiểu tổng hợp (aggregate type)](https://zh.cppreference.com/w/cpp/language/aggregate_initialization) kích thước nhỏ
-   Iterator của các container trong thư viện chuẩn

### Chuyển đổi lvalue thành rvalue

Sử dụng `std::move` để [chuyển giao](./value-category.md#stdmove) quyền sở hữu của đối tượng. Điều này thường thấy giữa các biến cục bộ với nhau, hoặc giữa tham số và biến cục bộ:

```cpp
#include <iostream>
#include <string>
#include <vector>

using namespace std;

string world(string str) { return std::move(str) += " world!"; }

int main() {
  // 1
  cout << world("hello") << '\n';

  vector<string> vec0;

  // 2
  {
    string&& size = to_string(vec0.size());

    size += ", " + to_string(size.size());

    vec0.emplace_back(std::move(size));
  }

  cout << vec0.front();
}
```

Tuy nhiên, không phải lúc nào cũng cần làm vậy, ví dụ như [tối ưu hóa giá trị trả về của hàm](./value-category.md#những-nhầm-lẫn-thường-gặp).

### Tham chiếu rvalue kéo dài vòng đời biến tạm

Về mặt ngữ nghĩa, biến tạm có thể phát sinh thêm thao tác sao chép hoặc di chuyển; mặc dù trong đa số trường hợp trình biên dịch có thể tối ưu thông qua [loại bỏ sao chép (copy elision)](./value-category.md#lược-bỏ-sao-chép), nhưng tham chiếu có thể buộc trình biên dịch bỏ qua các thao tác dư thừa này, tránh sự thiếu chắc chắn.

## Tài liệu tham khảo

1.  [Tài liệu ngôn ngữ C++ — Khai báo tham chiếu](https://zh.cppreference.com/w/cpp/language/reference)
2.  [Tài liệu ngôn ngữ C++ — Phân loại giá trị](https://zh.cppreference.com/w/cpp/language/value_category)
3.  [Does const ref lvalue to non-const func return value specifically reduce copies?](https://stackoverflow.com/questions/38909228/does-const-ref-lvalue-to-non-const-func-return-value-specifically-reduce-copies)
