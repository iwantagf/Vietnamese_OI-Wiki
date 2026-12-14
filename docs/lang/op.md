author: aofall, greyqz, Ir1d, Link-cute, Marcythm, ouuan, Shen-Linwood, sshwy, StudyingFather

## Toán tử số học

| Toán tử | Chức năng |
| --------- | --- |
| `+` (một ngôi) | Dấu dương |
| `-` (một ngôi) | Dấu âm |
| `*` (hai ngôi) | Phép nhân |
| `/` | Phép chia |
| `%` | Phép chia lấy dư (Modulo) |
| `+` (hai ngôi) | Phép cộng |
| `-` (hai ngôi) | Phép trừ |

??? note "Toán tử một ngôi và toán tử hai ngôi"
    Toán tử một ngôi (còn gọi là toán tử đơn) là toán tử chỉ có một toán hạng, còn toán tử hai ngôi là toán tử có hai toán hạng. Ví dụ trong `1 + 2`, dấu cộng là toán tử hai ngôi, nó có hai toán hạng là `1` và `2`. Ngoài ra, trong C++ còn có một toán tử ba ngôi duy nhất là `?:`.

Trong các toán tử số học có hai toán tử một ngôi (dương, âm) và năm toán tử hai ngôi (nhân, chia, chia lấy dư, cộng, trừ), trong đó các toán tử một ngôi có độ ưu tiên cao nhất.

Trong đó, toán tử modulo `%` có nghĩa là tính phần dư thu được khi chia hai số nguyên, tức là tìm số dư.

Còn `-` khi là toán tử hai ngôi sẽ đóng vai trò toán tử trừ, như `2-1`; khi là toán tử một ngôi sẽ đóng vai trò toán tử phủ định (lấy số đối), như `-1`.

Cách sử dụng như sau:

 `op=x-y*z` 

Giá trị tính toán của `op` tuân theo quy tắc ưu tiên cộng trừ nhân chia trong toán học: thực hiện các phép toán có độ ưu tiên cao hơn trước, cùng độ ưu tiên thì thực hiện theo tính kết hợp của phép toán, và dấu ngoặc đơn giúp nâng cao độ ưu tiên.

### Ép kiểu trong phép toán số học

Đối với toán tử số học hai ngôi, nếu hai toán hạng có cùng kiểu dữ liệu thì không xảy ra [ép kiểu](./var.md#chuyển-đổi-kiểu), kết quả mang kiểu dữ liệu đó; ngược lại sẽ thực hiện ép kiểu để cả hai cùng kiểu, quy tắc xem tại [ép kiểu](./var.md#chuyển-đổi-kiểu).

Ví dụ, với một biến kiểu số nguyên (`int`) $x$ và một biến kiểu số thực dấu phẩy động độ chính xác kép (`double`) $y$:

- Kết quả của `x/3` sẽ là kiểu số nguyên (`int`);
- Kết quả của `x/3.0` sẽ là kiểu số thực độ chính xác kép (`double`);
- Kết quả của `x/y` sẽ là kiểu số thực độ chính xác kép (`double`);
- Kết quả của `x*1/3` sẽ là kiểu số nguyên (`int`);
- Kết quả của `x*1.0/3` sẽ là kiểu số thực độ chính xác kép (`double`);

## Toán tử thao tác bit

Xem thêm: [Phép toán bit](../math/bit.md#phép-toán-bit).

| Toán tử | Chức năng |
| --------- | ---- |
| `~` | NOT theo từng bit (phủ định bit) |
| `&` (hai ngôi) | AND theo từng bit |
| `|` | OR theo từng bit |
| `^` | XOR theo từng bit |
| `<<` | Dịch trái theo từng bit |
| `>>` | Dịch phải theo từng bit |

Ý nghĩa của các thao tác bit vui lòng tham khảo trang [Thao tác bit](../math/bit.md). Lưu ý rằng độ ưu tiên của các toán tử bit thấp hơn toán tử số học (ngoại trừ phép phủ định bit), còn AND, OR và XOR theo bit có độ ưu tiên thấp hơn toán tử so sánh (chi tiết xem tại [Bảng tổng hợp độ ưu tiên toán tử C++](#bảng-tổng-hợp-độ-ưu-tiên-toán-tử-c)), vì vậy cần chú ý khi sử dụng và thêm dấu ngoặc đơn khi cần thiết.

Trong phép dịch bit, nếu xảy ra các trường hợp sau thì hành vi là không xác định (undefined behavior):

1. Toán hạng bên phải (tức số bit cần dịch) là số âm;
2. Toán hạng bên phải lớn hơn hoặc bằng số bit của toán hạng bên trái;

Ví dụ, đối với biến `a` kiểu `int32_t`, cả `a<<-1` và `a<<32` đều có hành vi không xác định.

Đối với phép dịch trái một số có dấu không âm, cần đảm bảo kết quả sau khi dịch có thể chứa được trong kiểu dữ liệu ban đầu, nếu không hành vi cũng không xác định.[^note1] Thực hiện phép dịch trái trên một số âm cũng có hành vi không xác định.[^note2]

Đối với phép dịch phải, các bit thừa ở bên phải sẽ bị loại bỏ, còn bên trái phức tạp hơn: đối với số không dấu, bên trái sẽ được điền thêm $0$[^note3]; còn đối với số có dấu, bên trái sẽ được điền đầy bằng bit cao nhất (chính là bit dấu, $0$ đối với số không âm và $1$ đối với số âm)[^note4].

## Toán tử tăng/giảm

Đôi khi chúng ta cần tăng biến lên 1 (tự tăng) hoặc giảm đi 1 (tự giảm), lúc này toán tử tăng `++` và toán tử giảm `--` sẽ phát huy tác dụng.

Toán tử tăng/giảm có thể đặt trước hoặc sau biến: đặt trước biến gọi là tiền tố (prefix), đặt sau biến gọi là hậu tố (postfix). Khi dùng độc lập thì tiền tố hay hậu tố không cần phân biệt đặc biệt, nhưng nếu cần sử dụng giá trị của biểu thức thì phải chú ý, cụ thể xem ví dụ dưới đây. Chi tiết có thể tham khảo phần ví dụ giới thiệu ở trang [Tham chiếu](./reference.md).

```cpp
i = 100;

op1 = i++;  // op1 = 100, gán op1 = i trước, sau đó i = i + 1

i = 100;

op2 = ++i;  // op2 = 101, tăng i = i + 1 trước, sau đó gán cho op2

i = 100;

op3 = i--;  // op3 = 100, gán cho op3 trước, sau đó i = i - 1

i = 100;

op4 = --i;  // op4 = 99, giảm i = i - 1 trước, sau đó gán cho op4
```

## Toán tử gán phức hợp

Toán tử gán phức hợp thực chất là dạng viết tắt của biểu thức. Có thể chia thành toán tử gán số học phức hợp `+=`, `-=`, `*=`, `/=`, `%=` và toán tử gán bit phức hợp `&=`, `|=`, `^=`, `<<=`, `>>=`.

Ví dụ, `op = op + 2` có thể viết thành `op += 2`, `op = op - 2` có thể viết thành `op -= 2`, `op= op * 2` có thể viết thành `op *= 2`.

## Toán tử điều kiện

Toán tử điều kiện có thể xem như cách viết rút gọn của câu lệnh `if`. Trong `a ? b : c`, nếu biểu thức `a` đúng thì kết quả của biểu thức điều kiện này là `b`, ngược lại kết quả là `c`.
## Toán tử so sánh

| Toán tử | Chức năng |
| ------ | ---- |
| `>` | Lớn hơn |
| `>=` | Lớn hơn hoặc bằng |
| `<` | Nhỏ hơn |
| `<=` | Nhỏ hơn hoặc bằng |
| `==` | Bằng |
| `!=` | Khác (không bằng) |

Cần đặc biệt phân biệt toán tử bằng `==` và toán tử gán `=`, điều này đặc biệt quan trọng trong các câu lệnh điều kiện.

 `if (op=1)` và `if (op==1)` trông có vẻ giống nhau nhưng chức năng thực tế lại khác hẳn. Câu lệnh thứ nhất gán giá trị cho `op`, nếu giá trị gán khác 0 thì là giá trị đúng, điều kiện của biểu thức luôn thỏa mãn, không đạt được tác dụng kiểm tra; câu lệnh thứ hai mới là kiểm tra giá trị của `op`.

## Toán tử logic

| Toán tử | Chức năng |
| ------ | --- |
| `&&` | AND logic |
| `||` | OR logic |
| `!` | NOT logic |

```cpp
Result = op1 && op2;  // Khi cả op1 và op2 đều đúng thì Result đúng

Result = op1 || op2;  // Khi một trong hai op1 hoặc op2 đúng thì Result đúng

Result = !op1;  // Khi op1 sai thì Result đúng
```

Các toán tử **tích hợp sẵn (built-in)** `&&` và `||` thực hiện đánh giá đoản mạch (short-circuit evaluation: nếu sau khi tính toán hạng thứ nhất đã biết kết quả thì không tính toán hạng thứ hai nữa); các toán tử được nạp chồng (overloaded) không có đặc tính này và luôn tính cả hai toán hạng.

## Toán tử dấu phẩy

Toán tử dấu phẩy có thể ngăn cách nhiều biểu thức với nhau; các biểu thức được ngăn cách sẽ được tính lần lượt từ trái sang phải, và giá trị của toàn bộ biểu thức là giá trị của biểu thức cuối cùng. Toán tử dấu phẩy có độ ưu tiên **thấp nhất** trong tất cả các toán tử.

```cpp
exp1, exp2, exp3;  // Giá trị cuối cùng là kết quả tính toán của exp3.

Result = 1 + 2, 3 + 4, 5 + 6;
// Thu được giá trị của Result là 3 chứ không phải 11, vì toán tử gán "="
// có độ ưu tiên cao hơn toán tử dấu phẩy, nên phép gán được thực hiện trước rồi mới tới phép dấu phẩy.

Result = (1 + 2, 3 + 4, 5 + 6);

// Nếu muốn Result nhận được kết quả của phép toán dấu phẩy thì cần dùng dấu ngoặc đơn bao toàn bộ biểu thức để nâng độ ưu tiên, lúc này
// giá trị của Result mới là 11.
```

## Toán tử truy cập thành viên

| Toán tử | Chức năng |
| --------- | -------- |
| `[]` | Chỉ số mảng |
| `.` | Thành viên của đối tượng |
| `&` (một ngôi) | Lấy địa chỉ / lấy tham chiếu |
| `*` (một ngôi) | Định địa chỉ gián tiếp / giải tham chiếu |
| `->` | Thành viên qua con trỏ |

Các toán tử này dùng để truy cập thành viên của đối tượng hoặc bộ nhớ; ngoại trừ `.`, tất cả các toán tử trên đều có thể nạp chồng (overload). Nội dung liên quan đến `&`, `*` và `->` vui lòng đọc hướng dẫn về [Con trỏ](./pointer.md) và [Tham chiếu](./reference.md). Ở đây cũng lược bỏ hai toán tử ít dùng là `.*` và `->*`, cách dùng cụ thể có thể tham khảo [Sổ tay ngôn ngữ C++](https://zh.cppreference.com/w/cpp/language/operator_member_access).

```cpp
auto result1 = v[1];  // Lấy đối tượng có chỉ số 1 trong v
auto result2 = p.q;   // Lấy thành viên q của đối tượng p
auto result3 = p -> q;  // Lấy thành viên q của đối tượng mà con trỏ p trỏ tới, tương đương (*p).q
auto result4 = &v;      // Lấy con trỏ trỏ tới v
auto result5 = *v;      // Lấy đối tượng mà con trỏ v trỏ tới
```

## Bảng tổng hợp độ ưu tiên toán tử C++

Nguồn từ [C++ Operator Precedence - cppreference](https://zh.cppreference.com/w/cpp/language/operator_precedence), có chỉnh sửa.

| Toán tử | Mô tả | Ví dụ | Khả năng nạp chồng |
| :------------------: | :------: | :----------------------------------------------------------: | :--: |
| **Mức độ 1** | | | |
| `::` | Toán tử phân giải phạm vi | `Class::age = 2;` | Không thể nạp chồng |
| **Mức độ 2** | | | |
| `++` | Toán tử tăng hậu tố | `for (int i = 0; i < 10; i++) cout << i;` | Có thể nạp chồng |
| `--` | Toán tử giảm hậu tố | `for (int i = 10; i > 0; i--) cout << i;` | Có thể nạp chồng |
| `type()  type{}` | Ép kiểu | `unsigned int a = unsigned(3.14);` | Có thể nạp chồng |
| `()` | Gọi hàm | `isdigit('1')` | Có thể nạp chồng |
| `[]` | Truy cập phần tử mảng | `array[4] = 2;` | Có thể nạp chồng |
| `.` | Truy cập thành viên đối tượng | `obj.age = 34;` | Không thể nạp chồng |
| `->` | Truy cập thành viên con trỏ | `ptr->age = 34;` | Có thể nạp chồng |
| **Mức độ 3** (Kết hợp từ phải sang trái) | | | |
| `++` | Toán tử tăng tiền tố | `for (i = 0; i < 10; ++i) cout << i;` | Có thể nạp chồng |
| `--` | Toán tử giảm tiền tố | `for (i = 10; i > 0; --i) cout << i;` | Có thể nạp chồng |
| `+` | Dấu dương | `int i = +1;` | Có thể nạp chồng |
| `-` | Dấu âm | `int i = -1;` | Có thể nạp chồng |
| `!` | Phủ định logic | `if (!done) …` | Có thể nạp chồng |
| `~` | Phủ định bit | `flags = ~flags;` | Có thể nạp chồng |
| `(type)` | Ép kiểu kiểu C | `int i = (int) floatNum;` | Có thể nạp chồng |
| `*` | Lấy giá trị từ con trỏ (giải tham chiếu) | `int data = *intPtr;` | Có thể nạp chồng |
| `&` | Lấy địa chỉ con trỏ từ giá trị | `int *intPtr = &data;` | Có thể nạp chồng |
| `sizeof` | Trả về kích thước bộ nhớ của kiểu | `int size = sizeof floatNum; int size = sizeof(float);` | Không thể nạp chồng |
| `new` | Cấp phát bộ nhớ động cho phần tử | `long *pVar = new long; MyClass *ptr = new MyClass(args);` | Có thể nạp chồng |
| `new []` | Cấp phát bộ nhớ động cho mảng | `long *array = new long[n];` | Có thể nạp chồng |
| `delete` | Giải phóng bộ nhớ động của phần tử | `delete pVar;` | Có thể nạp chồng |
| `delete []` | Giải phóng bộ nhớ động của mảng | `delete [] array;` | Có thể nạp chồng |
| **Mức độ 4** | | | |
| `.*` | Tham chiếu thành viên đối tượng lớp | `obj.*var = 24;` | Không thể nạp chồng |
| `->*` | Tham chiếu thành viên con trỏ lớp | `ptr->*var = 24;` | Có thể nạp chồng |
| **Mức độ 5** | | | |
| `*` | Phép nhân | `int i = 2 * 4;` | Có thể nạp chồng |
| `/` | Phép chia | `float f = 10.0 / 3.0;` | Có thể nạp chồng |
| `%` | Chia lấy dư (phép modulo) | `int rem = 4 % 3;` | Có thể nạp chồng |
| **Mức độ 6** | | | |
| `+` | Phép cộng | `int i = 2 + 3;` | Có thể nạp chồng |
| `-` | Phép trừ | `int i = 5 - 1;` | Có thể nạp chồng |
| **Mức độ 7** | | | |
| `<<` | Dịch trái bit | `int flags = 33 << 1;` | Có thể nạp chồng |
| `>>` | Dịch phải bit | `int flags = 33 >> 1;` | Có thể nạp chồng |
| **Mức độ 8** | | | |
| `<=>` | Toán tử so sánh ba chiều | `if ((i <=> 42) < 0) ...` | Có thể nạp chồng |
| **Mức độ 9** | | | |
| `<` | Nhỏ hơn | `if (i < 42) ...` | Có thể nạp chồng |
| `<=` | Nhỏ hơn hoặc bằng | `if (i <= 42) ...` | Có thể nạp chồng |
| `>` | Lớn hơn | `if (i > 42) ...` | Có thể nạp chồng |
| `>=` | Lớn hơn hoặc bằng | `if (i >= 42) ...` | Có thể nạp chồng |
| **Mức độ 10** | | | |
| `==` | Bằng | `if (i == 42) ...` | Có thể nạp chồng |
| `!=` | Không bằng | `if (i != 42) ...` | Có thể nạp chồng |
| **Mức độ 11** | | | |
| `&` | Phép AND bit | `flags = flags & 42;` | Có thể nạp chồng |
| **Mức độ 12** | | | |
| `^` | Phép XOR bit | `flags = flags ^ 42;` | Có thể nạp chồng |
| **Mức độ 13** | | | |
| `|` | Phép OR bit | `flags = flags | 42;` | Có thể nạp chồng |
| **Mức độ 14** | | | |
| `&&` | Phép AND logic | `if (conditionA && conditionB) ...` | Có thể nạp chồng |
| **Mức độ 15** | | | |
| `||` | Phép OR logic | `if (conditionA || conditionB) ...` | Có thể nạp chồng |
| **Mức độ 16** (Kết hợp từ phải sang trái) | | | |
| `? :` | Toán tử điều kiện | `int i = a > b ? a : b;` | Không thể nạp chồng |
| `throw` | Ném ngoại lệ | `throw EClass("Message");` | Không thể nạp chồng |
| `=` | Gán | `int a = b;` | Có thể nạp chồng |
| `+=` | Gán cộng | `a += 3;` | Có thể nạp chồng |
| `-=` | Gán trừ | `b -= 4;` | Có thể nạp chồng |
| `*=` | Gán nhân | `a *= 5;` | Có thể nạp chồng |
| `/=` | Gán chia | `a /= 2;` | Có thể nạp chồng |
| `%=` | Gán chia lấy dư | `a %= 3;` | Có thể nạp chồng |
| `<<=` | Gán dịch trái bit | `flags <<= 2;` | Có thể nạp chồng |
| `>>=` | Gán dịch phải bit | `flags >>= 2;` | Có thể nạp chồng |
| `&=` | Gán AND bit | `flags &= new_flags;` | Có thể nạp chồng |
| `^=` | Gán XOR bit | `flags ^= new_flags;` | Có thể nạp chồng |
| `|=` | Gán OR bit | `flags |= new_flags;` | Có thể nạp chồng |
| **Mức độ 17** | | | |
| `,` | Toán tử dấu phẩy | `for (i = 0, j = 0; i < 10; i++, j++) ...` | Có thể nạp chồng |

Lưu ý, bảng trên không liệt kê các toán tử như `const_cast`, `static_cast`, `dynamic_cast`, `reinterpret_cast`, `typeid`, `sizeof...`, `noexcept` và `alignof`, vì hình thức sử dụng của chúng giống với lời gọi hàm nên không gây nhập nhằng.

## Tài liệu tham khảo và chú thích

[^note1]: Trước C++20, nếu giá trị gốc là kiểu có dấu và kết quả sau khi dịch có thể chứa được trong phiên bản không dấu của kiểu gốc, thì kết quả đó được [ép kiểu](../lang/var.md#chuyển-đổi-kiểu) sang giá trị có dấu tương ứng, nếu không hành vi là không xác định; còn phép dịch trái số không dấu sẽ loại bỏ các bit bị dịch ra ngoài kiểu kết quả. Từ C++20 trở đi, quy định `a << b` là giá trị của $a\cdot 2^b$ theo modulo $2^N$ ($N$ là độ rộng bit của kiểu kết quả), tức là dù số có dấu hay không dấu, dịch trái đều trực tiếp loại bỏ các bit bị dịch ra ngoài kiểu kết quả (tức là [dịch trái số học / dịch trái logic](../math/bit.md#dịch-bit)).

[^note2]: Trước C++20. Hành vi từ C++20 trở đi xem tại [^note1].

[^note3]: Tức là [dịch phải logic](../math/bit.md#dịch-bit).

[^note4]: Tức là [dịch phải số học](../math/bit.md#dịch-bit). Trước C++20, phép dịch phải số có dấu phụ thuộc vào trình biên dịch (implementation-defined); trong đa số trình biên dịch đều dùng dịch phải số học. Từ C++20 trở đi, quy định `a >> b` là $\lfloor a/2^b\rfloor$, do đó phép dịch phải số có dấu là dịch phải số học.
