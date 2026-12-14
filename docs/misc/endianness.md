Trang này sẽ giới thiệu ngắn gọn khái niệm và phân loại thứ tự byte (endianness).

## Giới thiệu

Thứ tự byte (endianness) là quy tắc lưu trữ cho các đối tượng chương trình chiếm nhiều byte, biểu thị cách sắp xếp các byte của một đối tượng.

## Phân loại

Thứ tự byte có hai loại, được chia thành thứ tự đầu nhỏ (little endian) và thứ tự đầu lớn (big endian).

Để tiện giới thiệu, tiếp theo ta lấy ví dụ một biến nằm tại địa chỉ `0x100`, kiểu `int`, có giá trị hệ thập lục phân là `0x01234567`. Trong đó, `0x01` là byte có trọng số cao nhất (MSB), còn `0x67` là byte có trọng số thấp nhất (LSB).

### Thứ tự đầu nhỏ (Little Endian)

Little endian là việc máy tính lựa chọn lưu trữ đối tượng trong bộ nhớ theo thứ tự từ byte có trọng số **thấp nhất** đến byte có trọng số **cao nhất**.

Biến được đề cập ở trên được biểu diễn như sau:

| .... | 0x100 | 0x101 | 0x102 | 0x103 | .... |
| ---- | ----- | ----- | ----- | ----- | ---- |
| .... | 67    | 45    | 23    | 01    | .... |

### Thứ tự đầu lớn (Big Endian)

Big endian là việc máy tính lựa chọn lưu trữ đối tượng trong bộ nhớ theo thứ tự từ byte có trọng số **cao nhất** đến byte có trọng số **thấp nhất**.

Biến được đề cập ở trên được biểu diễn như sau:

| .... | 0x100 | 0x101 | 0x102 | 0x103 | .... |
| ---- | ----- | ----- | ----- | ----- | ---- |
| .... | 01    | 23    | 45    | 67    | .... |

### Sự khác biệt giữa hai thứ tự

Thực tế, không có sự phân định thứ tự byte nào tốt hơn hay kém hơn. Tên gọi "đầu nhỏ" (little endian) và "đầu lớn" (big endian) của hai thứ tự này xuất phát từ cuốn sách *Gulliver du ký* (Gulliver's Travels). Trong sách, nguyên nhân khiến hai phe phái ở xứ sở người tí hon giao chiến không ngừng là vì không thể thống nhất nên bóc trứng từ đầu nhỏ hay đầu lớn. Cũng giống như cuộc tranh luận về việc bóc trứng, cuộc tranh luận về việc chọn thứ tự byte nào mang tính phi kỹ thuật.

Tất nhiên, sự không nhất quán về thứ tự byte sẽ dẫn đến việc dữ liệu nhị phân bị đảo ngược thứ tự khi truyền giữa các loại máy khác nhau. Để tránh điều này, các ứng dụng mạng đã thiết lập một bộ tiêu chuẩn, đảm bảo rằng trong quá trình truyền tải sẽ sử dụng chuẩn mạng đã quy ước, thay vì biểu diễn nội bộ của các máy khác nhau.

## Thông lệ lựa chọn thứ tự

-   Little Endian: x86, các bộ xử lý ARM chạy Android, iOS và Windows

-   Big Endian: Sun, PPC Mac, Internet
