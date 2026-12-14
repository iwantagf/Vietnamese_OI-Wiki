## Giới thiệu

Code::Blocks là một môi trường phát triển tích hợp (IDE) mã nguồn mở được phát triển bằng C++, sử dụng wxWidgets làm thư viện giao diện đồ họa. Dự án bắt đầu từ năm 2001, hiện được duy trì bởi cộng đồng chính thức và chủ yếu được dùng để phát triển các ngôn ngữ lập trình như C, C++ và Fortran.[^ref1]

Ưu điểm:

-   **Nhẹ và hiệu quả**: Code::Blocks tiêu tốn ít tài nguyên và khởi động nhanh, phù hợp với môi trường có tài nguyên hạn chế cũng như các lập trình viên ưa thích IDE gọn nhẹ, đồng thời rất thích hợp cho người mới bắt đầu học và sử dụng.

-   **Tương thích đa nền tảng**: Hỗ trợ nhiều hệ điều hành như Windows, Linux và macOS, mang lại trải nghiệm người dùng nhất quán, giúp lập trình viên làm việc liền mạch trên các nền tảng khác nhau.

-   **Hỗ trợ nhiều trình biên dịch**: Hỗ trợ nhiều trình biên dịch bao gồm GCC, MSVC (Microsoft Visual C++), Digital Mars và Borland C++ 5.5, cho phép lập trình viên lựa chọn công cụ biên dịch phù hợp nhất theo nhu cầu của dự án.

Nhược điểm:

-   **Phạm vi tính năng hạn chế**: So với các IDE như CLion hay Eclipse, các tính năng và công cụ tích hợp sẵn ở mức cơ bản hơn, có thể không đủ để đáp ứng nhu cầu của các dự án phức tạp.

-   **Hệ sinh thái plugin yếu**: Mặc dù hỗ trợ mở rộng tính năng thông qua plugin, số lượng và chất lượng plugin của bên thứ ba còn hạn chế, khiến hệ sinh thái plugin tương đối yếu.

## Cài đặt

Xem [trang web chính thức của Code::Blocks](https://www.codeblocks.org/downloads/), chọn tải trình cài đặt nhị phân (Binary Release) hoặc tải mã nguồn để biên dịch và cài đặt (Source Code), sau đó chọn trình cài đặt phù hợp theo nhu cầu và hệ điều hành, rồi làm theo trình hướng dẫn cài đặt để hoàn tất.

???+ note "Tải gói cài đặt bao gồm MinGW"
    Đối với người dùng Windows, nếu không muốn cấu hình trình biên dịch thủ công, bạn nên tải trình cài đặt đã bao gồm MinGW, ví dụ `codeblocks-xxxxmingw-setup.exe`. Phiên bản này đã tích hợp sẵn trình biên dịch GCC, bạn có thể bắt đầu phát triển các dự án C và C++ ngay mà không cần cài đặt hay cấu hình thêm.

![CodeBlocks DownLoad](./images/codeblocks-1.png)

## Cấu hình

Nếu bạn đã chọn trình cài đặt không bao gồm MinGW khi cài đặt, hoặc cần sử dụng trình biên dịch khác, bạn cần cài đặt và cấu hình trình biên dịch thủ công, sau đó thiết lập để Code::Blocks sử dụng trình biên dịch đó.

### Cài đặt toolchain

Tham khảo hướng dẫn cài đặt [Trình biên dịch](../compiler.md) trên trang này để tải xuống và cài đặt trình biên dịch bạn cần.

### Thiết lập toolchain

Khi khởi động Code::Blocks lần đầu tiên, phần mềm sẽ tự động quét các trình biên dịch đã cài đặt trên hệ thống. Nếu không tìm thấy trình biên dịch nào, bạn có thể thêm thủ công theo các bước sau:

1.  Mở Code::Blocks, nhấp vào `Settings -> Compiler` trên thanh menu để mở hộp thoại cài đặt trình biên dịch (như hình bên dưới). ![CodeBlocks Compiler Settings](./images/codeblocks-2.png)
2.  Trong hộp thả xuống `Selected compiler`, chọn trình biên dịch cần cấu hình, ví dụ `GNU GCC Compiler`.
3.  Trong tab `Toolchain executables`, nhấp vào nút `Auto-detect`, Code::Blocks sẽ tự động quét trình biên dịch đã cài đặt trên hệ thống.
4.  Nếu tự động quét thất bại, bạn có thể thiết lập đường dẫn trình biên dịch thủ công. Nhập đường dẫn cài đặt trình biên dịch vào `Compiler's installation directory`, ví dụ `C:\MinGW\bin`.
5.  Sau khi thiết lập xong, nhấp `OK` để lưu cài đặt; bây giờ bạn có thể biên dịch và chạy dự án bằng trình biên dịch này.

## Sử dụng

Code::Blocks tích hợp trình quản lý dự án, hỗ trợ người dùng tùy chỉnh việc xây dựng dự án. Bạn có thể thiết lập các tùy chọn biên dịch, chọn trình biên dịch, tùy chọn biên dịch, tùy chọn liên kết, v.v. trong `Project -> Build options`, hoặc thiết lập các thuộc tính dự án như tên dự án, đường dẫn, danh sách tệp, v.v. trong `Project -> Properties`.

??? note "Cấu hình Makefile"
    Mặc định Code::Blocks không yêu cầu viết Makefile. Nếu cần sử dụng Makefile tùy chỉnh, bạn có thể đánh dấu chọn tùy chọn `This is a custom Makefile` trong `Project -> Properties`, sau đó thiết lập đường dẫn tới Makefile trong `Project -> Build options`.

### Tạo dự án

Các ngôn ngữ lập trình mà Code::Blocks hỗ trợ bao gồm C, C++ và Fortran, v.v. Sau khi khởi động Code::Blocks, bạn có thể tạo dự án mới qua `File -> New -> Project`, chọn loại dự án và mẫu (template), sau đó làm theo chỉ dẫn của trình hướng dẫn để thiết lập tên dự án, đường dẫn, trình biên dịch, v.v., cuối cùng nhấp `Finish` để hoàn tất việc tạo dự án.

Code::Blocks cũng hỗ trợ biên dịch và chạy tệp đơn lẻ. Bạn có thể tạo tệp mới qua `File -> New -> File`, sau khi viết mã và lưu lại, nhấp vào nút `Build and run` trên thanh công cụ hoặc nhấn phím `F9` để tự động biên dịch và chạy tệp hiện tại.

### Xây dựng và chạy

Lấy ví dụ một dự án Console Application đơn giản, phần tiếp theo hướng dẫn cách xây dựng (build) và chạy dự án:

1.  Sau khi tạo dự án xong, bạn sẽ thấy một tệp `main.cpp` mặc định; bạn có thể viết mã vào tệp này rồi lưu lại.
2.  Sau khi viết xong mã, nhấp vào nút `Build and run` trên thanh công cụ hoặc nhấn phím `F9`, Code::Blocks sẽ tự động biên dịch và chạy dự án.
3.  Sau khi biên dịch và chạy, cửa sổ đầu ra (output window) sẽ hiển thị kết quả xuất ra của chương trình; bạn có thể xem kết quả tại đó và điều chỉnh mã khi cần.
4.  Nếu chỉ muốn biên dịch dự án mà không chạy, bạn có thể nhấp vào nút `Build` trên thanh công cụ hoặc nhấn tổ hợp phím `Ctrl + F9`, Code::Blocks sẽ chỉ biên dịch dự án mà không chạy chương trình.

### Gỡ lỗi (Debug)

Code::Blocks tích hợp sẵn trình gỡ lỗi; bạn có thể thiết lập và khởi chạy trình gỡ lỗi trong menu `Debug` để hỗ trợ định vị và khắc phục lỗi trong chương trình.

Tương tự, lấy ví dụ một dự án Console Application đơn giản, phần tiếp theo hướng dẫn cách gỡ lỗi dự án:

1.  **Đặt điểm dừng (Breakpoint)**: Nhấp chuột trái vào bên trái dòng mã cần gỡ lỗi để đặt điểm dừng; chương trình sẽ tạm dừng thực thi tại điểm dừng đó.
2.  **Khởi chạy trình gỡ lỗi**: Nhấp vào nút `Debug` trên thanh công cụ hoặc nhấn phím `F8`, Code::Blocks sẽ tự động biên dịch và khởi chạy trình gỡ lỗi.
3.  **Gỡ lỗi chương trình**: Trong trình gỡ lỗi, bạn có thể chạy từng bước (step-by-step), xem giá trị biến, ngăn xếp lời gọi (call stack), v.v. để hỗ trợ định vị và xử lý lỗi trong chương trình.
4.  **Dừng gỡ lỗi**: Sau khi gỡ lỗi xong, bạn có thể nhấp vào nút `Stop` trên thanh công cụ hoặc nhấn `Shift + F8` để dừng trình gỡ lỗi.

## Tùy chỉnh cài đặt

Code::Blocks cung cấp nhiều tùy chọn cài đặt phong phú giúp điều chỉnh hành vi của trình soạn thảo. Dưới đây là một số cài đặt thường dùng:

### Cài đặt giao diện

1.  Trong `Settings -> Editor`, bạn có thể thiết lập phông chữ, màu sắc, thụt lề, tự động hoàn thành (auto-completion), v.v. của trình soạn thảo.
2.  Trong `Settings -> Environment`, bạn có thể thiết lập hành vi toàn cục của Code::Blocks, chẳng hạn như tự động lưu, tự động sao lưu, tự động gợi ý, v.v.
3.  Trong menu `View`, bạn có thể điều chỉnh bố cục của trình soạn thảo, ví dụ bật/tắt trình duyệt tệp, thanh công cụ, thanh trạng thái, cửa sổ đầu ra, v.v.

### Cài đặt plugin

Code::Blocks hỗ trợ plugin để mở rộng tính năng. Bạn có thể xem và cài đặt các plugin khả dụng qua `Settings -> Plugins`, chẳng hạn như DoxyBlocks, wxSmith, v.v. Dưới đây là một số plugin thường dùng:

-   **DoxyBlocks**: Plugin tích hợp công cụ tạo tài liệu nổi tiếng Doxygen, cho phép tạo trực tiếp tài liệu dự án ngay trong Code::Blocks.
-   **wxSmith**: Plugin dùng để phát triển các ứng dụng wxWidgets, cung cấp công cụ thiết kế giao diện trực quan, cho phép tạo và bố trí giao diện GUI nhanh chóng, giúp đơn giản hóa quy trình phát triển.
-   **Thread Search**: Plugin hỗ trợ tìm kiếm đa luồng, giúp tìm kiếm và thay thế nhanh chóng các ký hiệu và văn bản trong dự án, phù hợp cho việc phát triển các dự án lớn.

Cách cài đặt và sử dụng plugin vui lòng tham khảo [tài liệu plugin của Code::Blocks](https://wiki.codeblocks.org/index.php/Code::Blocks_Plugins), tùy theo nhu cầu và chức năng để lựa chọn plugin phù hợp để cài đặt và sử dụng.

???+ warning "Lưu ý"
    Các plugin của Code::Blocks tương đối đơn giản và cơ bản, phần lớn đã được tích hợp sẵn vào phần mềm; số lượng và chất lượng plugin của bên thứ ba còn hạn chế, bạn nên chọn plugin phù hợp dựa trên nhu cầu thực tế.

### Cài đặt phím tắt

Bạn có thể xem và chỉnh sửa cài đặt phím tắt qua tab `Settings -> Editor -> Keyboard shortcuts` để điều chỉnh phím tắt theo thói quen của mình.

Dưới đây là một số phím tắt thường dùng:

| Chức năng                               | Phím tắt            |
| --------------------------------------- | ------------------- |
| Tạo tệp mới                             | `Ctrl + Shift + N`  |
| Mở tệp                                  | `Ctrl + O`          |
| Lưu tệp hiện tại                        | `Ctrl + S`          |
| Lưu tất cả                              | `Ctrl + Shift + S`  |
| Đóng tệp hiện tại                       | `Ctrl + W`          |
| Đóng tất cả các tệp                     | `Ctrl + Shift + W`  |
| Xây dựng và chạy dự án hiện tại         | `F9`                |
| Chỉ xây dựng dự án hiện tại             | `Ctrl + F9`         |
| Chỉ biên dịch dự án hiện tại            | `Ctrl + Shift + F9` |
| Chạy dự án hiện tại                     | `Ctrl + F10`        |
| Gỡ lỗi: Bắt đầu / Tiếp tục              | `F8`                |
| Gỡ lỗi: Dừng                            | `Shift + F8`        |
| Gỡ lỗi: Bước tiếp theo                  | `F7`                |
| Gỡ lỗi: Bước vào trong (Step into)      | `Shift + F7`        |
| Gỡ lỗi: Bước ra ngoài (Step out)        | `Ctrl + F7`         |
| Gỡ lỗi: Bật/tắt điểm dừng               | `F5`                |
| Tìm kiếm                                | `Ctrl + F`          |
| Tìm kiếm và thay thế                    | `Ctrl + R`          |
| Đi tới dòng chỉ định                    | `Ctrl + G`          |
| Đi tới dấu ngoặc khớp                   | `Ctrl + B`          |
| Chuyển đổi toàn màn hình                | `F11`               |
| Bật/tắt tất cả phần thu gọn (folding)   | `Ctrl + Shift + -`  |
| Mở rộng tất cả phần thu gọn (folding)   | `Ctrl + Shift + +`  |
| Chọn kết quả khớp tiếp theo             | `Ctrl + E`          |
| Chọn và nhảy tới kết quả khớp tiếp theo | `Ctrl + Shift + E`  |

## Tài liệu tham khảo và chú thích

[^ref1]: [Code::Blocks - Wikipedia](https://zh.wikipedia.org/wiki/Code::Blocks)
