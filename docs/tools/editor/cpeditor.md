author: zarttic, xk2013

## Giới thiệu

[CP Editor](https://github.com/cpeditor/cpeditor) được thiết kế chuyên biệt cho lập trình thi đấu, không giống như các IDE khác vốn chủ yếu phục vụ mục đích phát triển phần mềm. Nó có thể giúp bạn tự động hóa việc biên dịch, chạy và kiểm thử, từ đó giúp bạn tập trung vào việc thiết kế thuật toán. Thậm chí nó còn có thể lấy test mẫu từ nhiều trang web thi đấu thuật toán khác nhau và nộp code lên [Codeforces](https://codeforces.com/)!

## Tải xuống và cài đặt

Xem tại [Cài đặt | CP Editor](https://cpeditor.org/zh/docs/installation/).

## Cấu hình cơ bản

> CP Editor không tích hợp sẵn trình biên dịch bên trong, bạn cần tự cài đặt và cấu hình trình biên dịch. Nếu cần, vui lòng tham khảo các bài viết liên quan đến cài đặt trình biên dịch trên trang web này[^compiler]. Tất nhiên, nếu khi tải xuống bạn chọn gói cài đặt có hậu tố `with-gcc-<phiên bản GCC>-llvm-<phiên bản LLVM>`, bạn có thể sử dụng trình biên dịch đi kèm sẵn của CP Editor tại đường dẫn `{thư mục cài đặt}/mingw64/bin/`.

-   Thiết lập ngôn ngữ mặc định

    Ngôn ngữ mặc định của trình soạn thảo là `C++`.

    ![cp-setting-lang-1](images/cp-setting-lang-1.png)

    ![cp-setting-lang-2](images/cp-setting-lang-2.png)

-   Thiết lập lệnh `C++`

    Cần thiết lập các lệnh biên dịch cần thiết tùy theo trình biên dịch.

    ![cp-setting-lang-3](images/cp-setting-lang-3.png)

-   Thiết lập mẫu (Template)

    Mẫu dùng để tự động khởi tạo khi tạo tệp mới. Lưu ý, CP Editor yêu cầu sử dụng tệp `xxx.cpp` làm mẫu.

    ![cp-setting-lang-4](images/cp-setting-lang-4.png)

> Sau khi hoàn tất các thao tác cơ bản trên, bạn đã có thể sử dụng những tính năng cơ bản nhất.

## Tính năng cơ bản

-   Phím tắt

    |                      Lệnh                     |          Thao tác          |
    | :-------------------------------------------: | :------------------------: |
    | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>C</kbd> |         Biên dịch.         |
    | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>R</kbd> |     Biên dịch và chạy.     |
    |          <kbd>Ctrl</kbd>+<kbd>R</kbd>         |           Chạy.            |
    |  <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>D</kbd>  |   Chạy trong terminal.     |
    |          <kbd>Ctrl</kbd>+<kbd>K</kbd>         |   Dừng tất cả tiến trình.  |
    | <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>I</kbd> |       Định dạng code.      |

    Chi tiết có thể xem tại [Tài liệu chính thức](https://cpeditor.org/zh/docs/preferences/key-bindings/).

-   Kiểm thử với test mẫu

    Bạn có thể sao chép test mẫu từ đề bài để CP Editor tự động chấm, ngoài ra còn có thể thiết lập giới hạn thời gian!

    ![cp-setting-limits](images/cp-setting-limits.png)

    ![cp-judge-1](images/cp-judge-1.png)

    ![cp-judge-2](images/cp-judge-2.png)

    ![cp-judge-3](images/cp-judge-3.png)

    ![cp-judge-4](images/cp-judge-4.png)

## Tài liệu tham khảo

[^compiler]: [Trình biên dịch - OI Wiki](../compiler.md)
