author: HeRaNO, Xeonacid, saffahyjp

Tên đầy đủ của thư viện pb\_ds là Policy-Based Data Structures.

Thư viện pb\_ds đóng gói rất nhiều cấu trúc dữ liệu, ví dụ như bảng băm (Hash), cây nhị phân cân bằng, cây tiền tố (Trie), đống (hàng đợi ưu tiên), v.v.

Giống như `vector`, `set`, `map`, các thành phần của thư viện này đều tuân theo các quy chuẩn giao diện liên quan của STL. Một số thành phần (như hàng đợi ưu tiên) bao gồm toàn bộ chức năng của thành phần tương ứng trong STL, nhưng có nhiều tính năng hơn STL.

pb\_ds chỉ có thể sử dụng trên các trình biên dịch dùng libstdc++ làm thư viện chuẩn.

Có thể dùng `begin()` và `end()` để lấy `iterator` nhằm duyệt qua các phần tử

Có thể thực hiện `increase_key`, `decrease_key` cũng như xóa một phần tử đơn lẻ

Do nội dung chính của thư viện pb\_ds nằm trong không gian tên `__gnu_pbds` bắt đầu bằng dấu gạch dưới, tính hợp lệ của nó trong chuỗi hoạt động NOI trước đây chưa từng được xác định rõ. Ngày 1 tháng 9 năm 2021, theo [Thông báo bổ sung về hạn chế sử dụng ngôn ngữ lập trình trong chuỗi hoạt động NOI](https://www.noi.cn/xw/2021-09-01/735729.shtml), việc sử dụng các hàm thư viện hoặc macro bắt đầu bằng dấu gạch dưới đã được cho phép (ngoại trừ các hàm thư viện và macro có thao tác bị cấm rõ ràng), từ đó việc sử dụng thư viện pb\_ds trong chuỗi hoạt động NOI đã có cơ sở văn bản chính thức.

**Tài liệu tham khảo: [Ứng dụng thư viện pb\_ds của C++ trong OI](https://github.com/OI-Wiki/libs/blob/master/lang/pb-ds/C%2B%2B的pb_ds库在OI中的应用.pdf)**
