Bài viết này giới thiệu sự khác biệt giữa C++ và các ngôn ngữ phổ biến khác, tập trung vào những điểm khác biệt quan trọng hoặc dễ bị bỏ qua giữa C và C++. Mặc dù C++ gần như là một tập hợp cha (superset) của C và việc dùng lẫn mã nguồn C/C++ nhìn chung không gặp vấn đề gì, nhưng việc nắm rõ những khác biệt quan trọng giữa C và C++ có thể giúp tránh được một số lỗi kỳ lạ. Nếu bạn là một OIer sử dụng C làm ngôn ngữ chính, bài viết này cũng sẽ giúp bạn làm quen với C++ một cách thuận lợi hơn. Về các tính năng đặc trưng mà C++ bổ sung so với C, bạn có thể đọc phần hướng dẫn [C++ nâng cao](./class.md). Ngoài ra, bài viết này cũng giới thiệu ngắn gọn sự khác biệt giữa Python, Java và C++.

## Sự khác biệt giữa C và C++

### Macro và Template

Một trong những mục đích ban đầu của template trong C++ là để thay thế định nghĩa macro. Học lập trình template là một bước quan trọng để chuyển từ C sang C++. Khác với việc thay thế văn bản của macro, template được trình biên dịch kiểm tra toàn diện hơn khi biên dịch, giúp dễ dàng viết mã nguồn chặt chẽ và an toàn hơn. Từ C++11 trở đi, tính năng template hỗ trợ danh sách tham số template có độ dài thay đổi (variadic templates), có thể dùng để thay thế các hàm có số lượng tham số thay đổi (variadic functions) trong C mà vẫn đảm bảo an toàn kiểu (type safety).

### Con trỏ và Tham chiếu

Trong C++, bạn vẫn có thể sử dụng con trỏ theo phong cách C, nhưng khi truyền biến, nên ưu tiên dùng tính năng [tham chiếu](./reference.md) của C++ để thực hiện chức năng tương tự. Vì đối tượng mà tham chiếu trỏ tới không thể rỗng (null), nên có thể tránh được một số vấn đề truy cập địa chỉ rỗng. Tuy nhiên, con trỏ rất linh hoạt nên vẫn có đất dụng võ. Đáng chú ý là con trỏ rỗng `NULL` trong C đã có phương án thay thế an toàn kiểu là `nullptr` từ C++11. Giữa tham chiếu và con trỏ có thể chuyển đổi qua lại thông qua [toán tử `*` và `&`](./op.md).

### bool

Xem thêm [Kiểu boolean](var.md#kiểu-boolean).

Khác với C++, ngôn ngữ C ban đầu không có kiểu boolean.

Tiêu chuẩn C99 bổ sung từ khóa `_Bool` (cùng với macro `bool` tương đương) và hai macro `true`, `false`. Nếu cần sử dụng ba macro `bool`, `true`, `false`, bạn cần nhúng tệp tiêu đề `stdbool.h` vào chương trình. Trong khi đó, việc sử dụng `_Bool` không cần nhúng thêm bất kỳ tệp tiêu đề nào.

```c
bool x = true;  // Cần nhúng stdbool.h
_Bool x = 1;    // Không cần nhúng stdbool.h
```

Từ C23 trở đi, `true`, `false` và `bool` trở thành từ khóa trong ngôn ngữ C; khi sử dụng chúng không cần phải nhúng tệp tiêu đề `stdbool.h` nữa, đồng thời vẫn giữ lại `_Bool` như một dạng viết thay thế cho `bool`[^boolean-keyword].

Bảng dưới đây trình bày sự hỗ trợ kiểu bool qua các phiên bản tiêu chuẩn của ngôn ngữ C, đối chiếu với C++:

| Tiêu chuẩn ngôn ngữ | `bool`                                                                       | `true`/`false`                                                                                | `_Bool`                                    |
| ------------------- | ---------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------- | ------------------------------------------ |
| C89                 | /                                                                            | /                                                                                             | Từ khóa dành riêng[^reserved-identifiers]  |
| Từ C99, trước C23   | Macro, tương đương `_Bool`, cần tệp tiêu đề `stdbool.h`                      | Macro, `true` tương đương `1`, `false` tương đương `0`, cần tệp tiêu đề `stdbool.h`           | Từ khóa                                    |
| Từ C23              | Từ khóa                                                                      | Từ khóa                                                                                       | Dạng viết thay thế của từ khóa `bool`      |
| C++                 | Từ khóa                                                                      | Từ khóa                                                                                       | Từ khóa dành riêng[^reserved-identifiers]  |

### struct

Mặc dù cả C và C++ đều có khái niệm struct, nhưng bản chất tương ứng của chúng không thể dùng lẫn với nhau! Struct trong C dùng để mô tả một cấu trúc tổ chức bộ nhớ cố định, còn struct trong C++ chính là một lớp (class), **điểm khác biệt duy nhất giữa nó và class thông thường là các thành viên và hành vi kế thừa của nó mặc định là public**, trong khi thành viên mặc định của class thông thường là private. Điểm này đặc biệt nguy hiểm khi viết mã nguồn kết hợp C/C++.

Ngoài ra, khi khai báo struct, C++ cũng không rườm rà như C. Phiên bản C:

```c
typedef struct Node_t {
  struct Node_t *next;
  int key;
} Node;
```

Phiên bản C++

```cpp
struct Node {
  Node *next;
  int key;
};
```

### const

Trong C, `const` chỉ có chức năng giới hạn biến không được phép sửa đổi, còn trong C++, do sự xuất hiện của nhiều tính năng mới nên `const` cũng có nhiều cách dùng hơn. Người kế nhiệm của `const` trong C ở C++ là `constexpr`, còn cách sử dụng `const` trong C++ xin xem hướng dẫn tại trang [Hằng số](./const.md).

### Cấp phát bộ nhớ

C++ bổ sung từ khóa `new` và `delete` dùng để cấp phát không gian trên "vùng nhớ tự do" (free store); vùng nhớ tự do này có thể là heap hoặc vùng nhớ tĩnh, chúng xuất hiện để phối hợp với "lớp" (class). Trong đó `delete[]` còn có thể giải phóng trực tiếp bộ nhớ của mảng động, rất tiện lợi. Từ khóa `new` và `delete` sẽ gọi hàm tạo (constructor) và hàm hủy (destructor) của kiểu dữ liệu; so với các hàm `malloc()`, `realloc()`, `free()` trong C, chúng hỗ trợ kiểu dữ liệu hoàn thiện hơn, nhưng hiệu năng không bằng các hàm đó trong C.

Nói ngắn gọn, nếu đối tượng bạn cần cấp phát bộ nhớ động là kiểu cơ bản hoặc mảng của chúng, bạn có thể dùng `malloc()` để cấp phát bộ nhớ hiệu quả hơn; nhưng nếu đối tượng tạo mới không phải kiểu cơ bản, nên sử dụng `new` để được kiểm tra an toàn. Cần lưu ý rằng mặc dù cả `new` và `malloc()` đều trả về con trỏ, nhưng con trỏ tạo bởi `new` **chỉ có thể** thu hồi bằng `delete`, còn con trỏ tạo bởi `malloc()` cũng chỉ có thể thu hồi bằng `free()`, nếu không sẽ có nguy cơ rò rỉ bộ nhớ (memory leak).

### Khai báo biến

Trước C99, việc khai báo biến trong C bắt buộc phải nằm ở đầu khối lệnh; C++ và từ C99 trở đi không có giới hạn này.

### Mảng có độ dài thay đổi (VLA)

Từ C99 trở đi, ngôn ngữ C hỗ trợ VLA (Variable Length Array - mảng có độ dài thay đổi), còn C++ từ trước đến nay vẫn không hỗ trợ.

### Khởi tạo struct

Từ C99 trở đi, ngôn ngữ C hỗ trợ [khởi tạo chỉ định (designated initialization)](https://en.cppreference.com/w/c/language/struct_initialization) cho struct (tuy nhiên trong C11 đây là tính năng tùy chọn). C++ mãi đến C++20 mới hỗ trợ khởi tạo chỉ định có yêu cầu thứ tự, và các tính năng mà ngôn ngữ C hỗ trợ như đảo lộn thứ tự, lồng nhau, dùng lẫn với trình khởi tạo thông thường hay khởi tạo chỉ định cho mảng thì C++ đều không hỗ trợ[^cpp-designated-init].

### Cú pháp chú thích

Chú thích một dòng theo phong cách C++ là `//`, C trước phiên bản C99 không hỗ trợ.

## Sự khác biệt giữa Python và C++

Python hiện là ngôn ngữ được sử dụng phổ biến nhất trong giới học máy (machine learning). So với C++, ưu thế của Python nằm ở việc dễ học và dễ thực hành. Python có cú pháp đơn giản và trực tiếp hơn, chẳng hạn khi định nghĩa biến không cần khai báo trước kiểu dữ liệu của biến. Tuy nhiên, sự đơn giản như vậy cũng phải trả giá. So với C++, Python đã hy sinh hiệu năng. C++ hầu như phù hợp với mọi nền tảng bao gồm cả hệ thống nhúng và có tốc độ thực thi nhanh hơn, còn Python chỉ có thể sử dụng trên một số nền tảng hỗ trợ ngôn ngữ bậc cao. C++ gần với tầng thấp hơn, do đó có thể dùng để viết hệ điều hành.

## Sự khác biệt giữa Java và C++

Cả Java và C++ đều là ngôn ngữ hướng đối tượng, đều sử dụng tư tưởng hướng đối tượng (đóng gói, kế thừa, đa hình); nhờ hướng đối tượng có nhiều đặc tính rất tốt (kế thừa, hợp thành, v.v.), nên cả hai đều có khả năng tái sử dụng rất cao. Vì vậy so với Python, Java và C++ giống nhau hơn.

Điểm khác biệt lớn nhất giữa hai ngôn ngữ nằm ở việc Java có cơ chế JVM. Tên đầy đủ của JVM là Java Virtual Machine, nghĩa là Máy ảo Java. Một trong những đặc điểm quan trọng của ngôn ngữ Java là tính độc lập nền tảng, và Máy ảo Java chính là chìa khóa để hiện thực hóa đặc điểm này. Các ngôn ngữ bậc cao thông thường nếu muốn chạy trên các nền tảng khác nhau thì ít nhất cần biên dịch thành các mã đích khác nhau. Nhưng sau khi đưa vào Máy ảo ngôn ngữ Java, ngôn ngữ Java khi chạy trên các nền tảng khác nhau không cần phải biên dịch lại. Máy ảo Java che chắn thông tin của nền tảng cụ thể, do đó trình biên dịch Java chỉ cần tạo ra mã đích chạy trên máy ảo (bytecode), và các đoạn mã này có thể chạy trên nhiều nền tảng mà không cần chỉnh sửa.

Nhờ đặc điểm này, Java thường được dùng để phát triển các chương trình cần chuyển đổi sang nhiều nền tảng khác nhau. Tuy nhiên, cũng do khi biên dịch chương trình Java cần bắt đầu từ bytecode nên hiệu năng của Java không tốt bằng C++.

## Tài liệu tham khảo

[^cpp-designated-init]: <https://en.cppreference.com/w/cpp/language/aggregate_initialization>

[^boolean-keyword]: <https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3054.pdf>.

[^reserved-identifiers]: Cả C và C++ đều quy định rằng các định danh bắt đầu bằng một dấu gạch dưới theo sau là một chữ cái viết hoa thuộc về định danh dành riêng, xem chi tiết tại <https://en.cppreference.com/w/c/language/identifier>.
