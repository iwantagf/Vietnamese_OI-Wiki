author: topdevst, ksyx, ouuan, Doveqise, hsfzLZH1, wangqingshiyu, sshwy, NanoApe, DawnMagnet, CamberLoid, royqh1979

## Giới thiệu

Dev-C++ là một môi trường phát triển tích hợp (IDE) tự do dùng để phát triển các chương trình C/C++, được phân phối theo giấy phép GPL, sử dụng MinGW và GDB làm hệ thống biên dịch và gỡ lỗi. Dev-C++ chạy trên hệ điều hành Microsoft Windows.

Ưu điểm của Dev-C++ là giao diện đơn giản, thân thiện, cài đặt tiện lợi và hỗ trợ biên dịch đơn tệp, do đó đã trở thành lựa chọn hàng đầu của nhiều thí sinh OI mới nhập môn cũng như người mới học ngôn ngữ C++. Trong kỳ thi NOIP, các tỉnh sử dụng Windows làm hệ thống thi thường cài đặt sẵn Dev-C++.

Dev-C++ bắt nguồn từ Bloodshed Dev-C++ do Colin Laplace viết. Phiên bản này đã ngừng cập nhật từ ngày 22 tháng 2 năm 2005. Năm 2006, nhà phát triển chính của Dev-C++ là Colin Laplace từng giải thích về việc này: "Vì bận rộn với các công việc trong cuộc sống thực, tôi không có thời gian để tiếp tục phát triển Dev-C++."

Orwell Dev-C++ là một phiên bản nhánh của Dev-C++, được phát triển và duy trì bởi lập trình viên độc lập Orwell (Johan Mes). Phiên bản này đã sửa các lỗi của Dev-C++ gốc và cập nhật phiên bản trình biên dịch. Thông thường, các bản Dev-C++ 5.x đều là Orwell Dev-C++. Lần cập nhật cuối cùng của nó là vào năm 2015, với phiên bản 5.11.

Embarcadero Dev-C++[^ref1] là phiên bản kế nhiệm của Bloodshed Dev-C++ và Orwell Dev-C++. Năm 2020, Embarcadero đã tài trợ và tiếp quản dự án Dev-C++ gốc để tiếp tục phát triển. Embarcadero Dev-C++ đã bổ sung hỗ trợ DPI cao, cập nhật trình biên dịch để hỗ trợ các chuẩn C++ mới hơn, cũng như chế độ tối (Dark Mode).

Tất cả các bản phân phối Dev-C++ trên đều được coi là "chính thức". Ngoài ra, sau khi Orwell Dev-C++ ngừng cập nhật vào năm 2015, vì nhu cầu giảng dạy, một nhà phát triển cá nhân đến từ Trung Quốc là [royqh1979](https://github.com/royqh1979) đã quyết định tiếp tục phát triển nhánh Dev-C++ cá nhân của mình, đặt tên là Red Panda Dev-C++ (Tiểu Hùng Miêu Dev-C++)[^ref2], tích hợp gợi ý mã thông minh và phiên bản MinGW64 mới, rất thuận tiện cho việc sử dụng và học tập cá nhân trong nước.

Sau khi phát hành phiên bản Red Panda Dev-C++ 6.7.5, tác giả đã sử dụng Qt5 để phát triển Red Panda C++[^ref3] hoàn toàn mới, có thể chạy trực tiếp trên các hệ điều hành như Windows, Linux và macOS. Giao diện của Red Panda C++ tương tự như Dev-C++; ngoài việc cung cấp các tính năng tương tự nhưng hoàn thiện hơn Dev-C++ như biên dịch đơn tệp, gỡ lỗi, tô sáng cú pháp, tìm kiếm/thay thế, nó còn cung cấp các tính năng cơ bản phổ biến của IDE hiện đại như **giao diện tối**, **gợi ý mã thông minh**, **đổi tên biến/hàm**, **chuyển đổi/tự động nhận diện bảng mã tệp**. Ngoài ra, Red Panda C++ còn có tính năng bộ đề thi tương tự như CP Editor, cho phép tự viết hoặc **tải xuống các test mẫu từ các trang web chấm bài trực tuyến (OJ) phổ biến**, cũng như **tự động chạy và kiểm thử chương trình**.

## Hướng dẫn sử dụng

### Phím tắt thường dùng

#### Tệp tin

-   `Ctrl + N`: Tạo mã nguồn mới
-   `Ctrl + O`: Mở tệp
-   `Ctrl + W`: Đóng tệp
-   `Ctrl + Shift + W`: Đóng tất cả tệp
-   `Ctrl + P`: In tệp

#### Định dạng

-   `Ctrl + /`: Chú thích và bỏ chú thích
-   `Tab`: Thụt lề
-   `Shift + Tab`: Giảm thụt lề

#### Thao tác dòng

-   `Ctrl + E`: Nhân bản dòng
-   `Ctrl + D`: Xóa dòng
-   `Ctrl + Shift + Up`: Di chuyển lên trên
-   `Ctrl + Shift + Down`: Di chuyển xuống dưới

#### Di chuyển / Tìm kiếm

-   `Ctrl + F`: Tìm kiếm
-   `Ctrl + R`: Thay thế
-   `F3`: Tìm kết quả tiếp theo
-   `Shift + F3`: Tìm kết quả trước đó
-   `Ctrl + G`: Đi tới số dòng chỉ định
-   `Shift + Ctrl + G`: Đi tới hàm chỉ định
-   `Ctrl + [1 ~ 9]`: Đặt dấu trang (bookmark)
-   `Alt + [1 ~ 9]`: Nhảy tới dấu trang

#### Hiển thị

-   `Ctrl + Cuộn chuột`: Phóng to hoặc thu nhỏ cỡ chữ
-   `Ctrl + F11`: Toàn màn hình hoặc khôi phục

#### Chạy chương trình

-   `F9`: Chỉ biên dịch
-   `F10`: Chỉ chạy
-   `F11`: Biên dịch và chạy
-   `F12`: Biên dịch lại tất cả

#### Gỡ lỗi (Debug)

-   `F2`: Đi tới điểm ngắt (breakpoint)
-   `F4`: Đặt hoặc bỏ điểm ngắt
-   `F5`: Chạy gỡ lỗi
-   `F6`: Dừng
-   `F7`: Gỡ lỗi từng bước

### Quy trình gỡ lỗi

1.  Đặt cấu hình trình biên dịch thành `TDM-GCC 4.9.2 64-bit Debug`
2.  Nhấn `F4` để đặt hoặc bỏ điểm ngắt gỡ lỗi
3.  Đặt con trỏ vào biến, nhấn `Alt + A` để thêm biến theo dõi vào cửa sổ gỡ lỗi
4.  Nhấn `F5` để bắt đầu gỡ lỗi
5.  Nhấn `F7` hoặc `Alt + N` để gỡ lỗi từng bước
6.  Nhấn `Alt + S` để nhảy tới điểm ngắt tiếp theo
7.  Nhấn `F6` để dừng gỡ lỗi

## Mở rộng

### Thêm tùy chọn biên dịch

Nhấn Công cụ (Tools) -> Tùy chọn biên dịch (Compiler Options), sau đó chọn thẻ "Tạo mã/Tối ưu hóa" (Code Generation/Optimization), dưới đây giới thiệu một số tùy chọn biên dịch mà tác giả thường dùng.

#### Bật tối ưu hóa

Tối ưu thời gian chạy hoặc bộ nhớ sử dụng của mã nguồn.

Chọn mục "Mức độ tối ưu hóa (-Ox)" (Optimization level (-Ox)) trong thẻ con "Tạo mã" (Code Generation).

![](./images/Dev-C++-11.png)

#### Thay đổi chuẩn ngôn ngữ

Sử dụng các tính năng ngôn ngữ mới hoặc biên dịch mã nguồn theo chuẩn cũ.

Chọn mục "Chuẩn ngôn ngữ (-std)" (Language standard (-std)) trong thẻ con "Tạo mã" (Code Generation).

![](./images/Dev-C++-12.png)

#### Hiển thị tối đa thông báo cảnh báo

Trợ thủ đắc lực để tìm lỗi.

Chọn mục "Hiển thị tất cả cảnh báo (-Wall)" (Show most warnings (-Wall)) trong thẻ con "Cảnh báo mã" (Code Warnings).

![](./images/Dev-C++-13.png)

#### Tạo thông tin gỡ lỗi

Khi xuất hiện thông báo "Dự án không có thông tin gỡ lỗi, bạn có muốn bật tùy chọn gỡ lỗi của dự án và biên dịch lại không?" mà bị văng ứng dụng sau khi nhấn, hoặc khi muốn sử dụng tính năng gỡ lỗi, cần bật tính năng này.

Chọn mục "Tạo thông tin gỡ lỗi" (Generate debugging information) trong thẻ con "Trình liên kết" (Linker).

![](./images/Dev-C++-14.png)

### Một số mẹo biên dịch

Nhấn Công cụ (Tools) -> Tùy chọn biên dịch (Compiler Options), sau đó chọn thẻ "Trình biên dịch" (Compiler), tiếp theo sẽ giới thiệu một vài mẹo thường dùng.

#### Tăng kích thước ngăn xếp (Stack)

Tránh xảy ra các tình trạng như tràn ngăn xếp hệ thống khi chạy DFS.

Thêm lệnh `-Wl,--stack=128000000` vào ô "Thêm các lệnh sau vào dòng lệnh trình liên kết" (Add the following commands when calling the linker).

Lệnh này sẽ mở rộng ngăn xếp lên khoảng 128MB, nếu cần bạn có thể tự tăng thêm.

![](./images/Dev-C++-15.png)

#### Định nghĩa Macro

Thuận tiện cho việc chấm bài cục bộ sử dụng nhập xuất bằng tệp hoặc dùng cho các mục đích khác.

Thêm lệnh `-D[String]` vào ô "Thêm các lệnh sau vào dòng lệnh trình liên kết".

Trong đó `[String]` được thay bằng tên macro bạn cần.

Như hình minh họa, khi bật tùy chọn biên dịch này, đoạn mã sau có thể đọc dữ liệu từ tệp `test.in` và xuất kết quả ra tệp `test.out`.

![](./images/Dev-C++-16.png)

```cpp
#ifdef LOCAL
freopen("test.in", "r", stdin);
freopen("test.out", "w", stdout);
#endif
```

#### Định dạng mã nguồn

Nhấn Astyle -> Định dạng tệp hiện tại hoặc nhấn `Ctrl+Shift+A` để định dạng mã nguồn.

![](./images/Dev-C++-17.png)

### Tùy chỉnh giao diện

#### Phông chữ

Nhấn Công cụ (Tools) -> Tùy chọn trình soạn thảo (Editor Options), sau đó chọn thẻ "Hiển thị" (Display).

![](./images/Dev-C++-9.png)

#### Giao diện (Theme)

Nhấn Công cụ (Tools) -> Tùy chọn trình soạn thảo (Editor Options), sau đó chọn thẻ "Cú pháp" (Syntax), bạn có thể sử dụng các giao diện có sẵn hoặc tự điều chỉnh.

![](./images/Dev-C++-10.png)

## Tài liệu tham khảo

[^ref1]: Mã nguồn dự án được lưu trữ trên [GitHub](https://github.com/Embarcadero/Dev-Cpp) và [SourceForge](https://sourceforge.net/projects/embarcadero-devcpp/).

[^ref2]: Mã nguồn được lưu trữ trên [GitHub](https://github.com/royqh1979/Dev-Cpp)

[^ref3]: Trang chủ dự án đặt tại [Red Panda C++](https://royqh1979.gitee.io/redpandacpp), mã nguồn được lưu trữ trên [GitHub](https://github.com/royqh1979/RedPanda-CPP/)
