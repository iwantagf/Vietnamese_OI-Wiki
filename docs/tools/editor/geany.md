author: xingjiapeng, MingqiHuang

Geany là một trình soạn thảo gọn nhẹ, tiện lợi, khá thân thiện với người mới bắt đầu trên môi trường Linux.

Giống như Dev-C++, nó có thể biên dịch và chạy từng tệp riêng lẻ.

Tuy nhiên, nó có thể chạy trên Linux/Windows/macOS.

Trang chủ chính thức: <https://geany.org/>

## Ưu và nhược điểm

### Ưu điểm

1.  Gọn nhẹ;
2.  Có thể biên dịch và chạy từng tệp riêng lẻ;
3.  Không cần cấu hình nhiều;
4.  Đa nền tảng.

### Nhược điểm

1.  Không có quá nhiều người sử dụng;
2.  Có một số vấn đề về quyền truy cập trên macOS Catalina[^1];
3.  Khi tạo tệp mới, mặc định sẽ không có tô sáng cú pháp (syntax highlighting), cần chuyển đổi loại tệp thủ công.

## Cài đặt

Xem tại [Download | Geany](https://geany.org/download/)

## Mẹo sử dụng

### Chuyển đổi loại tệp

Chuyển đổi trong *Tài liệu -> Đặt loại tệp* (*Document -> Set Filetype*).

Ví dụ với ngôn ngữ C++, nhấp vào *Tài liệu -> Đặt loại tệp -> Ngôn ngữ lập trình -> Tệp nguồn C++*, bạn sẽ thấy tệp đã bật tô sáng cú pháp C++.

### Thiết lập mẫu tệp

Tạo thư mục `templates/files` trong thư mục cấu hình, các tệp được tạo bên trong đó sẽ là tệp mẫu. Khi mở lại Geany, bạn có thể tìm thấy chúng trong *Tệp -> Tạo mới từ mẫu* (*File -> New (with Template)*).

Có thể tìm thấy đường dẫn thư mục cấu hình ở dòng thứ hai và thứ ba trong *Trợ giúp -> Thông tin gỡ lỗi* (*Help -> Debug Messages*).

Dưới đây là thư mục tệp cấu hình mẫu mặc định trên macOS và Linux:

-   Thư mục hệ thống: `/usr/share/geany/templates/files/`
-   Thư mục người dùng: `~/.config/geany/templates/files/`[^2]

## Câu hỏi thường gặp

### Tương thích với Deepin Terminal

Trong *Tùy chọn -> Công cụ -> Thiết bị đầu cuối ảo* (*Preferences -> Tools -> VTE*), sửa lệnh của terminal thành:

```bash
deepin-terminal -x "/bin/sh" %c
```

Nhấn nút "Áp dụng" (Apply) là được.[^3]

## Tài liệu tham khảo và chú thích

[^1]: Xem chi tiết: <https://github.com/geany/geany/issues/2344>

[^2]: Nguồn: <https://wiki.geany.org/config/templates>

[^3]: Nguồn: Deepin Wiki <https://wiki.deepin.org/>
