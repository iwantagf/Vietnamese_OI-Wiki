author: johnvp22, Ir1d

## `string` là gì

`std::string` là một lớp (class) được cung cấp bởi thư viện chuẩn `<string>` (lưu ý không phải thư viện `<string.h>` trong ngôn ngữ C), về bản chất là tên gọi khác của `std::basic_string<char>`.

## Tại sao nên sử dụng `string`

Ngôn ngữ C cung cấp các thao tác trên string, nhưng chỉ có thể cài đặt string bằng mảng ký tự. Trong khi đó, `string` là một lớp đơn giản, dễ sử dụng và được dùng rộng rãi trong các kỳ thi OI. So với các container STL khác, hằng số thời gian của `string` có thể coi là rất tốt, cơ bản tương đương với mảng ký tự.

### `string` có thể cấp phát bộ nhớ động

Giống như nhiều container STL khác, `string` có thể cấp phát bộ nhớ động, do đó có thể nhập trực tiếp bằng `std::cin`, nhưng tốc độ cũng khá chậm. Điểm này cũng giúp chúng ta không phải bận tâm về bộ nhớ.

### `string` nạp chồng toán tử cộng và các toán tử so sánh

Toán tử cộng của `string` có thể nối trực tiếp hai string hoặc một string với một ký tự. Tương tự `std::vector`, `string` nạp chồng các toán tử so sánh và cũng so sánh theo thứ tự từ điển, vì vậy có thể gọi trực tiếp `std::sort` để sắp xếp nhiều string.

## Cách sử dụng

Dưới đây giới thiệu các thao tác cơ bản của `string`, chi tiết có thể xem tại [Tài liệu C++](https://zh.cppreference.com/w/cpp/string/basic_string).

### Khai báo

```cpp
std::string s;
```

### Chuyển sang mảng char

Ngôn ngữ C cũng có nhiều hàm xử lý string, nhưng tham số đều là kiểu con trỏ char. Để thuận tiện khi sử dụng, `string` có hai hàm thành viên có thể tự chuyển đổi sang con trỏ char — `data()`/`c_str()` (trước C++11, `c_str()` đảm bảo có ký tự rỗng ở cuối, còn `data()` không đảm bảo; từ C++11 trở đi hành vi của cả hai là như nhau[^string1]), ví dụ:

```cpp
printf("%s", s);  // Không đảm bảo biên dịch thành công, hành vi không xác định
printf(
    "%s",
    s.data());  // Hành vi không xác định trước C++11, xuất đúng từ C++11 trở đi
printf("%s", s.c_str());  // Chắc chắn xuất đúng
```

### Lấy độ dài

Nhiều hàm có thể trả về độ dài của string:

```cpp
printf("s 的长度为 %zu", s.size());
printf("s 的长度为 %zu", s.length());
printf("s 的长度为 %zu", strlen(s.c_str()));
```

???+ note "Độ phức tạp của các hàm này"
    Độ phức tạp của `strlen()` luôn tỷ lệ tuyến tính với độ dài string.
    
    C++98 không quy định độ phức tạp của `size()` và `length()`, còn C++11 quy định chúng có độ phức tạp hằng số. Tuy nhiên, trên các trình biên dịch phổ biến, ngay cả ở C++98 thì độ phức tạp của hai hàm này cũng là hằng số.

???+ warning "Warning"
    Kiểu trả về của cả ba hàm này (cũng như hàm `find` sẽ đề cập bên dưới) đều là `size_t` (`unsigned long`). Do đó, các giá trị trả về này không hỗ trợ so sánh hay tính toán trực tiếp với số âm; bạn nên ép kiểu khi cần thiết.

### Tìm vị trí xuất hiện đầu tiên của một ký tự (hoặc string) { #tìm-vị-trí-xuất-hiện-đầu-tiên-của-một-ký-tự-hoặc-xâu }

`find(str,pos)` có thể tìm vị trí xuất hiện đầu tiên của một ký tự/string trong string kể từ vị trí `pos` (bao gồm `pos`; nếu không truyền tham số cho `pos` thì mặc định là `0`). Nếu không xuất hiện, hàm trả về `string::npos` (được định nghĩa là `-1`, nhưng kiểu vẫn là `size_t`/`unsigned long`).

Ví dụ:

```cpp
string s = "OI Wiki", t = "OI", u = "i";
int pos = 5;
printf("字符 I 在 s 的 %lu 位置第一次出现\n", s.find('I'));
printf("字符 a 在 s 的 %lu 位置第一次出现\n", s.find('a'));
printf("字符 a 在 s 的 %d 位置第一次出现\n", s.find('a'));
printf("字符串 t 在 s 的 %lu 位置第一次出现\n", s.find(t));
printf("在 s 中自 pos 位置起字符串 u 第一次出现在 %lu 位置", s.find(u, pos));
```

Kết quả:

```text
字符 I 在 s 的 1 位置第一次出现
字符 a 在 s 的 18446744073709551615 位置第一次出现 // Chính là size_t(-1), giá trị cụ thể phụ thuộc vào nền tảng.
字符 a 在 s 的 -1 位置第一次出现 // Ép kiểu sang int thì xuất ra -1 như bình thường
字符串 t 在 s 的 0 位置第一次出现
在 s 中自 pos 位置起字符串 u 第一次出现在 6 位置
```

### Cắt substring { #cắt-xâu-con }

Hàm `substr(pos, len)` trả về string gồm tối đa `len` ký tự được cắt bắt đầu từ vị trí `pos` (nếu độ dài hậu tố bắt đầu từ `pos` nhỏ hơn `len` thì cắt toàn bộ hậu tố đó).

Ví dụ:

```cpp
string s = "OI Wiki", t = "OI";
printf("从字符串 s 的第四位开始的最多三个字符构成的子串是 %s\n",
       s.substr(3, 3).c_str());
printf("从字符串 t 的第二位开始的最多三个字符构成的子串是 %s",
       t.substr(1, 3).c_str());
```

Kết quả:

```text
从字符串 s 的第四位开始的最多三个字符构成的子串是 Wik
从字符串 t 的第二位开始的最多三个字符构成的子串是 I
```

### Chèn/xóa ký tự (hoặc string) { #chènxóa-ký-tự-hoặc-xâu }

`insert(index,count,ch)` và `insert(index,str)` là các hàm chèn khá phổ biến. Chúng lần lượt biểu thị việc chèn liên tiếp `count` lần ký tự `ch` và chèn string `str` tại vị trí `index`.

Hàm `erase(index,count)` sẽ xóa `count` ký tự bắt đầu từ vị trí `index` (bao gồm `index`; nếu không truyền tham số cho `count` thì biểu thị xóa tất cả các ký tự từ vị trí `index` trở về sau).

Ví dụ:

```cpp
string s = "OI Wiki", t = " Wiki";
char u = '!';
s.erase(2);
printf("从字符串 s 的第三位开始删去所有字符后得到的字符串是 %s\n", s.c_str());
s.insert(2, t);
printf("在字符串 s 的第三位处插入字符串 t 后得到的字符串是 %s\n", s.c_str());
s.insert(7, 3, u);
printf("在字符串 s 的第八位处连续插入 3 次字符 u 后得到的字符串是 %s",
       s.c_str());
```

Kết quả:

```text
从字符串 s 的第三位开始删去所有字符后得到的字符串是 OI
在字符串 s 的第三位处插入字符串 t 后得到的字符串是 OI Wiki
在字符串 s 的第八位处连续插入 3 次字符 u 后得到的字符串是 OI Wiki!!!
```

### Thay thế ký tự (hoặc string) { #thay-thế-ký-tự-hoặc-xâu }

`replace(pos,count,str)` và `replace(first,last,str)` là các hàm thay thế khá phổ biến. Chúng lần lượt biểu thị việc thay thế substring gồm `count` ký tự bắt đầu từ vị trí `pos` bằng `str`, và thay thế substring bắt đầu từ `first` (bao gồm) đến `last` (không bao gồm) bằng `str`, trong đó `first` và `last` đều là iterator.

Ví dụ:

```cpp
string s = "OI Wiki";
s.replace(2, 5, "");
printf("将字符串 s 的第 3~7 位替换为空串后得到的字符串是 %s\n", s.c_str());
s.replace(s.begin(), s.begin() + 2, "NOI");
printf("将字符串 s 的前两位替换为 NOI 后得到的字符串是 %s", s.c_str());
```

Kết quả:

```text
将字符串 s 的第 3~7 位替换为空串后得到的字符串是 OI
将字符串 s 的前两位替换为 NOI 后得到的字符串是 NOI
```

## Tài liệu tham khảo và chú thích

[^string1]: [Bản nháp chuẩn C++ \[basic.string\]](https://eel.is/c++draft/basic.string#general-3)
