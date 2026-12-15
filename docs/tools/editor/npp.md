author: ouuan, CBW2007, partychicken, StudyingFather, Xeonacid, Henry-ZHR

## Giới thiệu phần mềm

Notepad++ là trình soạn thảo văn bản trên hệ điều hành Windows, hỗ trợ đa ngôn ngữ, nhiều bảng mã cũng như tô sáng cú pháp và tự động hoàn thành cho nhiều ngôn ngữ lập trình. Logo của nó cũng rất dễ thương, là một chú tắc kè hoa (![npp-logo](./images/npp-logo.webp))

Các tính năng của nó mạnh mẽ hơn nhiều trình soạn thảo khác, mở tệp lớn ổn định hơn và hoàn tác (undo) liên tục không gặp sự cố. Khi đóng cũng không cần lưu, nó sẽ tự động lưu vào bộ nhớ đệm cho bạn (có thể cần cấu hình). Hơn nữa, nó rất nhỏ gọn, chỉ hơn 10MB, thậm chí có thể chép vào USB để mang theo bên mình.

## Tải xuống và cài đặt

Xem thêm [Getting started | Notepad++ User Manual](https://npp-user-manual.org/docs/getting-started/).

## Đổi ngôn ngữ giao diện

![npp-lang](./images/npp-lang.gif)

Sau khi đổi ngôn ngữ xong, bạn có thể tùy biến trình soạn thảo theo ý thích rồi!

## Tính năng cơ bản

Phần này chủ yếu giới thiệu một số tính năng cơ bản và nổi bật.

### Tìm kiếm và thay thế

Nhấn lần lượt `(Thanh menu) Tìm kiếm` -> `Tìm` (phím tắt `CTRL`+`F`) để mở trang "Tìm" (như hình dưới).

![npp-search](./images/npp-search.png)

Nhấn lần lượt `(Thanh menu) Tìm kiếm` -> `Thay thế` (phím tắt `CTRL`+`H`) để mở trang "Thay thế" (như hình dưới).

![npp-replace](./images/npp-replace.png)

Tìm kiếm và thay thế thực chất nằm trong cùng một cửa sổ, chỉ cần nhấn vào các thẻ ở phía trên để chuyển đổi.

Tính năng của nó tương tự các trình soạn thảo thông thường nhưng hỗ trợ nhiều hơn, chẳng hạn như:

1.  Khớp chính xác hoặc phân biệt chữ hoa chữ thường, v.v.
2.  Tìm kiếm trên nhiều tài liệu
3.  Ký tự thoát (escape characters), như '\r', '\n'.
4.  Biểu thức chính quy (Regular Expression)
5.  Đếm số lần xuất hiện

### Sao lưu định kỳ

![npp-settings-1](./images/npp-settings-1.png)

Có tính năng này thì không cần lo bị mất code ngoài ý muốn nữa!

Tuy nhiên, tính năng này chỉ chụp lại một bản sao tạm cho tệp của bạn chứ chưa thực sự lưu tệp, nên vẫn khuyên bạn giữ thói quen lưu tệp cẩn thận. Bạn cũng có thể vào kho plugin tích hợp để cài đặt plugin "Auto Save" (xem chi tiết tại [Tính năng nâng cao -> Plugin](#plugin), các phần sau tương tự)

### Tính năng đánh dấu (Bookmark)

Nhấn `Ctrl`+`F2` ở dòng bạn muốn để đặt/hủy dấu trang (bookmark); ở đầu dòng đã đặt dấu trang sẽ có một chấm tròn màu xanh dương.

Nhấn `F2` để nhảy tới dấu trang tiếp theo.

Nếu thấy chưa tiện, bạn có thể vào kho plugin tích hợp để cài đặt plugin "Bookmarks"

### Tô sáng mã nguồn

Nhấn chuột phải vào dòng "XXX file" ở góc dưới bên trái để chọn tô sáng cho nhiều ngôn ngữ như C, C++, PASCAL, Markdown, v.v. Bạn thậm chí có thể tự định nghĩa kiểu tô sáng!

Nếu thấy mỗi lần mở tệp lại phải đổi kiểu tô sáng quá phiền, bạn có thể vào `Cài đặt -> Tùy chọn -> Tạo mới -> Ngôn ngữ mặc định` để đổi kiểu tô sáng mặc định.

Nếu cần hiển thị (render) Markdown, bạn có thể vào kho plugin để cài "Markdown Viewer", còn rất nhiều plugin tương tự đang chờ bạn khám phá!

### Hiển thị tất cả ký tự

![npp-settings-2](./images/npp-settings-2.png)

Nhấn vào nút được khoanh khung đỏ để hiển thị một cách vô cùng rõ ràng (và rối mắt) các ký tự vốn ẩn như "dấu cách", "TAB", "xuống dòng", v.v.

### Tự động nhận diện bảng mã và ký tự xuống dòng

Notepad++ có thể tự động nhận diện bảng mã của tệp hiện tại là `UTF-8`, `GB2312` hay các bảng mã khác. Không còn phải lo bị lỗi font như `锟斤拷` hay `烫烫烫` nữa.

Nếu muốn xem văn bản bằng bảng mã khác, hãy nhấn lần lượt `(Thanh menu trên cùng) Bảng mã` -> `Sử dụng bảng mã XXX`. Nếu muốn chuyển đổi bảng mã cho tệp, hãy nhấn lần lượt `(Thanh menu trên cùng) Bảng mã` -> `Chuyển sang bảng mã XXX`.

Nó cũng có thể tự động nhận diện ký tự xuống dòng là `CR`, `LF` hay `CRLF`. Không lo dữ liệu tải về bị mất dấu xuống dòng.

Ở thanh thông tin phía dưới, bạn có thể thấy dòng chữ như "Windows(CR LF)", đó chính là ký tự xuống dòng của tệp hiện tại. Nhấn chuột phải vào đó để đổi ký tự xuống dòng cho tệp hiện tại. Thao tác này kết hợp với "Hiển thị tất cả ký tự" sẽ trực quan hơn nhiều!

## Tính năng nâng cao

Phần này dành cho người dùng có nhu cầu cao hơn.

### Macro

Macro giúp bạn tự động hóa nhiều công việc lặp đi lặp lại; ví dụ, đổi "abcde" ở các dòng lẻ thành "afce" chỉ cần hai bước.

#### Ghi macro

![npp-macro-rec](./images/npp-macro-rec.gif)

#### Sử dụng macro

![npp-macro-use](./images/npp-macro-use.gif)

#### Xử lý hàng loạt, chạy lặp lại

Nếu có nhiều dòng hơn thì sao? Thao tác cần thay đổi một chút.

Trước tiên khi ghi, nhất định phải nhấn phím `HOME` hoặc `END` trên bàn phím để đưa con trỏ về đầu dòng hoặc cuối dòng, sau đó dùng phím mũi tên điều chỉnh vị trí theo chiều ngang rồi mới sửa. Cuối cùng, nhất định phải dùng phím mũi tên di chuyển con trỏ xuống dòng tiếp theo cần xử lý.

Ví dụ với trường hợp vừa rồi, có thể nhấn phím `END` trước, rồi nhấn lần lượt `←`, `Backspace`, `←`, `Backspace`, `F`, cuối cùng nhấn hai lần `↓`, rồi dừng ghi.

Sau đó phát lại: đặt con trỏ ở dòng đầu tiên cần xử lý (dòng 3), rồi nhấn `Macro` -> `Chạy macro nhiều lần`. Trong cửa sổ hiện ra, chọn macro cần chạy (thường cái vừa ghi là cái đầu tiên), thiết lập số lần chạy (hoặc chạy thẳng đến cuối tệp), rồi nhấn OK.

#### Lưu macro

Nhấn `Macro` -> `Lưu macro đã ghi`, đặt tên và phím tắt để lưu lại, tiện cho lần sau sử dụng.

### Plugin

#### Quản lý plugin

Mở mục `Plugin` trên thanh công cụ, danh sách sẽ hiển thị tất cả các plugin bạn đã cài đặt.

Chọn tiếp mục `Quản lý Plugin` để quản lý các plugin của bạn.

#### Cài đặt plugin (từ kho)

1.  Mở thẻ `Có sẵn`, đánh dấu chọn plugin bạn muốn trong danh sách
2.  Nhấn nút `Cài đặt` ở góc trên bên phải và khởi động lại phần mềm theo hướng dẫn.

#### Cài đặt plugin (thủ công)

1.  Tải plugin (địa chỉ chính thức do bên thứ ba lưu trữ: <https://sourceforge.net/projects/npp-plugins/>). Lưu ý nhất định phải chọn plugin **có cùng kiến trúc CPU với bản Notepad++ bạn đã cài**.
2.  Tìm một tệp có tên dạng "XXX.dll" (thường đặt theo tên plugin).
3.  Trên thanh công cụ của Notepad++, nhấn `Plugin` và chọn `Mở thư mục Plugin` trong danh sách.
4.  Đặt tệp DLL vừa tìm được vào thư mục đó, sau đó khởi động lại Notepad++.
5.  \[Tùy chọn] Xóa tệp vừa sao chép, **nhưng đừng xóa thư mục mới được tạo ra!**

Mẹo: Nếu thử nhiều lần không thành công, bạn có thể thử tạo một thư mục mới trùng tên với plugin, rồi đặt tệp ".dll" vào trong thư mục vừa tạo

#### Cập nhật plugin

Trong phần Quản lý Plugin, chọn thẻ `Cập nhật`, đánh dấu chọn plugin cần cập nhật rồi nhấn nút `Cập nhật` ở góc trên bên phải.

#### Gỡ bỏ plugin

Tương tự trong Quản lý Plugin, chọn thẻ `Đã cài đặt`, đánh dấu chọn plugin cần gỡ bỏ rồi nhấn nút `Gỡ bỏ` ở góc trên bên phải.

### Thiết lập môi trường phát triển

Không chỉ là trình soạn thảo! "Notepad++" thực sự rất lợi hại, nó có thể biên dịch code một cách cực kỳ đơn giản, thậm chí thay thế cả IDE! Sau đây là ví dụ với C++

1.  Cài đặt trình biên dịch và thêm thư mục tệp cần thiết của nó vào biến môi trường PATH. (C++ cần thêm `%APPPATH%\bin`) Khi bạn gõ `g++` trong cmd mà không còn báo `'g++' is not recognized as an internal or external command...` nữa là được (có thể cần khởi động lại máy ở giữa quá trình). Khuyên dùng [tải ConsolePauser](https://sourceforge.net/projects/orwelldevcpp/files/Tools/ConsolePauser.exe/download) rồi đặt vào đâu đó và thêm thư mục chứa nó vào biến môi trường (đây là công cụ đi kèm của Dev-C++, trong thư mục gốc của Dev-C++ cũng có).

2.  Trên thanh menu, chọn `Chạy` -> `Chạy...` để mở cửa sổ `Chạy`.

3.  Lần lượt nhập các lệnh sau

    ```shell
    # Lệnh biên dịch:
    cmd /c g++.exe -o $(CURRENT_DIRECTORY)\$(NAME_PART).exe $(FULL_CURRENT_PATH)
    # Lệnh chạy:
    cmd /c $(CURRENT_DIRECTORY)\$(NAME_PART).exe $(FULL_CURRENT_PATH) & pause
    # Lệnh gỡ lỗi (debug):
    cmd /c gdb $(CURRENT_DIRECTORY)\$(NAME_PART).exe

    # Nếu đã tải ConsolePauser, có thể dùng các lệnh sau để có trải nghiệm chạy chương trình tốt hơn! (Nhớ thêm vào biến môi trường!)

    # Lệnh biên dịch:
    cmd /c (start ConsolePauser "g++.exe -o $(CURRENT_DIRECTORY)\$(NAME_PART).exe $(FULL_CURRENT_PATH)")
    # Lệnh chạy:
    cmd /c (start ConsolePauser "$(CURRENT_DIRECTORY)\$(NAME_PART).exe")
    # Lệnh gỡ lỗi (debug):
    cmd /c (start ConsolePauser "gdb $(CURRENT_DIRECTORY)\$(NAME_PART).exe")
    ```

4.  Nhấn `Lưu`, tự đặt tên như "Compile", "Run", v.v., rồi đặt phím tắt bạn muốn (chọn phím dễ nhớ, ví dụ giống Dev-C++ là `F9` và `F10`).

5.  Enjoy it!

## Trứng Phục Sinh nhỏ

1.  Khi chạy trình cài đặt, bạn sẽ thấy dòng chữ này ở phía dưới:

    > "The best things in life are free. Notepad++ is free. So Notepad++ is the best(.)"
    >
    > (Những điều tuyệt vời nhất trong cuộc sống đều miễn phí. Notepad++ miễn phí. Vậy nên Notepad++ là tuyệt vời nhất.)

    Phải công nhận là tự tin "nổ" rất có cơ sở.

2.  Trong một trang mới mở, gõ "random" rồi bôi đen, sau đó nhấn `F1` bạn sẽ nhận được một câu rất thú vị.
