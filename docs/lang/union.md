**Kiểu hợp** (union) là một kiểu lớp đặc biệt, tại một thời điểm nó chỉ có thể lưu giữ một thành viên dữ liệu không tĩnh của nó.

Đề cương NOI năm 2023 đã chính thức đưa union vào nội dung cấp độ nhập môn.

## Định nghĩa union

Bộ chỉ định lớp khi khai báo union tương tự như khai báo lớp hoặc [struct](./struct.md):

```cpp
union MyUnion {
  int x;
  long long y;
} x;
```

Định nghĩa union tương tự như struct. Theo định nghĩa trên, `MyUnion` cũng có thể được sử dụng như một kiểu dữ liệu tự định nghĩa. Tên `MyUnion` có thể được lược bỏ.

## Truy cập/Sửa đổi phần tử thành viên

Tương tự như struct, có thể dùng `tên_biến.tên_thành_viên` để truy cập thành viên.

Kích thước vùng nhớ mà union chiếm dụng **không nhỏ hơn** kích thước của thành viên lớn nhất trong nó, tất cả các thành viên **dùng chung vùng nhớ và địa chỉ**. Khi một thành viên được gán giá trị, do dùng chung bộ nhớ nên các thành viên khác trong union đó đều bị ghi đè. Nghĩa là tại cùng một thời điểm, union chỉ có thể lưu giữ giá trị của một thành viên.

Để biết thêm các cách dùng khác của union, có thể tham khảo [cppreference: Khai báo union](https://zh.cppreference.com/w/cpp/language/union).
