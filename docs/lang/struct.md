author: Ir1d, cjsoft, Lans1ot

**Cấu trúc** (`struct`) có thể được xem là một tập hợp gồm nhiều phần tử thành viên.

Nó có thể được xem như một kiểu dữ liệu tự định nghĩa.

???+ note "Note"
    `struct` được mô tả trong trang này khác với `struct` trong C; trong C++, `struct` được mở rộng thành một từ khóa khai báo lớp tương tự như [`class`](./class.md).

## Định nghĩa cấu trúc

```cpp
struct Object {
  int weight;
  int value;
} e[array_length];

const Object a;
Object b, B[array_length], tmp;
Object *c;
```

Trong ví dụ trên, ta đã định nghĩa một cấu trúc có tên là `Object` với hai phần tử thành viên `value, weight`, cả hai đều có kiểu `int`.

Sau dấu `}`, ta định nghĩa hằng số `a`, biến `b`, biến `tmp`, mảng `B`, con trỏ `c` có kiểu dữ liệu là `Object`. Đối với bất kỳ kiểu dữ liệu nào đã tồn tại, ta đều có thể sử dụng cách này để định nghĩa hằng số, biến, con trỏ, mảng, v.v.

*Về con trỏ: không nhất thiết phải thành thạo ngay.*

### Định nghĩa con trỏ

Nếu định nghĩa con trỏ cho kiểu dữ liệu dựng sẵn, cách làm giống như bình thường.

Khi định nghĩa con trỏ cấu trúc, ta sử dụng `StructName*`.

```cpp
struct Edge {
  /*
  ...
  */
  Edge* nxt;
};
```

Ví dụ trên chỉ mang tính minh họa, không cần bận tâm đến ý nghĩa thực tế.

## Truy cập / sửa đổi phần tử thành viên

Có thể sử dụng `tên_biến.tên_phần_tử_thành_viên` để truy cập thành viên. Ví dụ, có thể dùng `cout << var.v` để in ra thành viên `v` của `var`.

Cũng có thể sử dụng `tên_con_trỏ->tên_phần_tử_thành_viên` hoặc `(*tên_con_trỏ).tên_phần_tử_thành_viên` để truy cập thành viên. Ví dụ, dùng `(*ptr).v = tmp` hoặc `ptr->v = tmp` có thể gán giá trị `tmp` cho phần tử thành viên `v` của cấu trúc mà con trỏ cấu trúc `ptr` đang trỏ tới.

## Tại sao cần cấu trúc?

Trước hết, mọi con đường đều dẫn đến thành Rome, bạn hoàn toàn có thể không dùng cấu trúc mà vẫn đạt được hiệu quả tương tự. Tuy nhiên, cấu trúc có thể gộp tường minh các phần tử thành viên (trong lập trình thi đấu thường là các biến) lại với nhau, như cấu trúc `Object` trong ví dụ này đã gộp `value, weight` lại với nhau (ý nghĩa thực tế của việc định nghĩa cấu trúc này là biểu diễn khối lượng và giá trị của một món đồ). Lợi ích của việc này là giới hạn phạm vi sử dụng của các phần tử thành viên.  
Hãy tưởng tượng nếu không dùng cấu trúc mà có hai mảng `value[], Value[]`, rất dễ viết nhầm lẫn. Nhưng nếu dùng cấu trúc, ta có thể giảm thiểu xác suất xảy ra lỗi khi sử dụng biến.

Hơn nữa, các cấu trúc khác nhau (kiểu cấu trúc, như cấu trúc `Object`) hoặc các biến cấu trúc khác nhau (thể hiện của cấu trúc, như mảng `e` ở trên) có thể có các phần tử thành viên trùng tên (như `tmp.value, b.value`), và các phần tử thành viên trùng tên này hoàn toàn độc lập với nhau (có vùng nhớ riêng, ví dụ sửa `tmp.value` không làm ảnh hưởng đến giá trị của `b.value`).  
Nhờ vậy, ta có thể dùng các tên biến giống hoặc gần giống nhau nhất có thể để mô tả một đối tượng. Chẳng hạn trong `Object` có biến thành viên `value`; ta cũng có thể định nghĩa thêm một cấu trúc `Car` đồng thời có thành viên `value`; nếu không dùng cấu trúc, có lẽ ta sẽ phải định nghĩa các mảng có tên khác nhau như `valueOfObject[], valueOfCar[]` để phân biệt.

*Nếu muốn mô tả một sự vật chi tiết hơn nữa, ta còn có thể định nghĩa các hàm thành viên. Vui lòng tham khảo [Lớp (class)](./class.md) để biết nội dung chi tiết.*

## Nhiều thao tác hơn?

Xem chi tiết tại [Lớp (class)](./class.md).

## Lưu ý

Để nâng cao hiệu suất truy cập bộ nhớ, khi sắp xếp vị trí lưu trữ các thành viên của cấu trúc, trình biên dịch có thể căn chỉnh (align) các thành viên tại một số vị trí byte nhất định, điều này đồng nghĩa với việc có thể tồn tại khoảng trống (padding) trong cấu trúc. Do đó, không gian bộ nhớ mà cấu trúc chiếm dụng có thể lớn hơn tổng không gian của tất cả các thành viên bên trong nó.

## Tài liệu tham khảo

1.  [Class - zh.cppreference.com](https://zh.cppreference.com/w/cpp/language/class)
2.  [Data structures - cplusplus.com](http://www.cplusplus.com/doc/tutorial/structures/)
3.  [Căn chỉnh bộ nhớ (Alignment) - Microsoft Docs](https://docs.microsoft.com/zh-cn/cpp/cpp/alignment-cpp-declarations)
