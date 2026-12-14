author: NachtgeistW, Ir1d, ouuan, Enter-tainer, Xeonacid, ChungZH, keepthethink, abc1763613206, partychicken, Chrogeek, xkww3n, HeliumOI, Pinghigh, xiaofu-15191, Sekakou, fuxianhu

## Giới thiệu

Visual Studio Code (sau đây gọi tắt là VS Code) là trình soạn thảo mã nguồn mở do Microsoft phát triển, hỗ trợ các hệ điều hành như Windows, Linux và macOS. Nó được viết bằng TypeScript và sử dụng kiến trúc Electron. VS Code hỗ trợ sẵn JavaScript, TypeScript và Node.js, đồng thời cung cấp một hệ sinh thái tiện ích mở rộng phong phú cho các ngôn ngữ khác (như C, C++, Java, Python, PHP, Go).

Trang chủ: [Visual Studio Code - The open source AI code editor](https://code.visualstudio.com/)

Trước khi đọc các nội dung dưới đây, bạn nên tìm hiểu sơ qua cách sử dụng cơ bản của VS Code: [Bắt đầu sử dụng Get started](https://code.visualstudio.com/docs/getstarted/getting-started).

## Chạy mã nguồn bằng tiện ích mở rộng C/C++ Compile Run

C/C++ Compile Run là một tiện ích mở rộng chuyên dùng để biên dịch và chạy tệp đơn C/C++. Nó giúp lược bỏ các bước cấu hình rườm rà trong tiện ích C/C++ truyền thống, rất phù hợp với nhu cầu lập trình thi đấu, dễ làm quen và thao tác đơn giản.

Mở VS Code, nhấp vào biểu tượng "Tiện ích mở rộng" (Extensions) ở thanh bên trái (hoặc nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>X</kbd>), nhập `C++` vào ô tìm kiếm, tìm C/C++ Compile Run và nhấp "Install" (Cài đặt).

![](./images/vscode-14.png)

Sau khi cài đặt xong, không cần cấu hình thêm, tiện ích sẽ tự động nhận diện trình biên dịch MinGW đã được cấu hình sẵn theo biến môi trường.

Mở tệp cần chạy, nhấp vào biểu tượng hình tam giác ở góc trên bên phải để chạy mã.

Phím tắt:

-   <kbd>F6</kbd>- Biên dịch và chạy trong terminal tích hợp sẵn của VS Code
-   <kbd>F7</kbd>- Biên dịch với tham số tùy chỉnh và chạy với tham số tùy chỉnh trong terminal tích hợp sẵn của VS Code
-   <kbd>F8</kbd>- Biên dịch và chạy trong terminal bên ngoài

## Chạy mã nguồn bằng tiện ích mở rộng Code Runner

Sau khi cài đặt và cấu hình tiện ích mở rộng, VS Code có thể hỗ trợ C/C++, nhưng quá trình cấu hình khá phức tạp. Một giải pháp đơn giản để biên dịch và chạy chương trình C++ là cài đặt tiện ích mở rộng Code Runner.

Code Runner là tiện ích mở rộng cho phép chạy mã chỉ với một cú nhấp chuột, trong kỹ thuật thường dùng để kiểm tra nhanh các đoạn mã, hỗ trợ hơn 40 ngôn ngữ như Node.js, Python, C, C++, Java, PHP, Perl, Ruby, Go, v.v.

Khi cài đặt, hãy tìm Code Runner trong cửa hàng tiện ích mở rộng và nhấp Install; hoặc truy cập [Marketplace](https://marketplace.visualstudio.com/items?itemName=formulahendry.code-runner) và nhấp Install, trình duyệt sẽ tự động mở VS Code để tiến hành cài đặt.

![](./images/vscode-1.jpg)

Sau khi cài đặt xong, mở tệp cần chạy, nhấp vào biểu tượng hình tam giác nhỏ ở góc trên bên phải để chạy mã; nhấn phím tắt <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>N</kbd> (trên macOS là <kbd>Control</kbd>+<kbd>Option</kbd>+<kbd>N</kbd>) cũng cho hiệu quả tương tự.

???+ warning "Cảnh báo"
    Nếu sau khi cài đặt VS Code và Code Runner mà mã vẫn không chạy được, rất có thể hệ thống chưa cài đặt môi trường chạy C/C++, hãy tham khảo [trang Hello, World!](../../lang/helloworld.md) để cài đặt.
    
    Nhớ đánh dấu tùy chọn Run In Terminal trong phần cài đặt, như hình: ![](./images/vscode-7.png)

## Sử dụng tiện ích mở rộng C/C++ để biên dịch, gỡ lỗi và tự động hoàn thành mã thông minh

### Cài đặt tiện ích mở rộng

Mở cửa hàng tiện ích mở rộng trong VS Code, nhập `C++` hoặc `@category:"programming languages"` vào thanh tìm kiếm, sau đó tìm C/C++ và nhấp Install để cài đặt tiện ích.

![](./images/vscode-2.png)

???+ warning "Cảnh báo"
    Trước khi cấu hình, hãy đảm bảo hệ thống đã cài đặt G++ hoặc Clang và đã thêm vào biến môi trường `PATH`. Hãy sử dụng CMD hoặc PowerShell làm terminal tích hợp thay vì Git Bash.

### Cấu hình trình gỡ lỗi GDB/LLDB

#### GDB

Tạo một tệp mã C++ mới trong VS Code, viết một số nội dung theo cú pháp C++ (ví dụ `int main(){}`), lưu lại và nhấn <kbd>F5</kbd> để vào chế độ gỡ lỗi.
Nếu xuất hiện thông báo "Chọn trình gỡ lỗi" (Select debugger), hãy chọn `C++ (GDB/LLDB)`. Trong phần "Chọn cấu hình" (Select a configuration), người dùng G++ chọn `g++.exe - Build and debug active file`; người dùng Clang chọn `clang++ - Build and debug active file`.

???+ warning "Cảnh báo"
    Tên cấu hình không cố định mà có thể tùy chỉnh. Các hệ điều hành khác nhau có thể có tên cấu hình khác nhau.

Sau khi hoàn tất, VS Code sẽ tự động thực hiện thao tác khởi tạo và bắt đầu gỡ lỗi trong terminal tích hợp ở phía dưới. Đến đây, toàn bộ quy trình cấu hình GDB đã hoàn tất.

#### LLDB

Nếu cần sử dụng LLDB, bạn cần cài đặt thêm một tiện ích mở rộng khác[^ref1]——[CodeLLDB](https://github.com/vadimcn/vscode-lldb/). Sau khi tải tệp .vsix từ trang Release của dự án đó[^ref2], hãy cài đặt từ trang tiện ích mở rộng của VS Code.

![](images/vscode-9.png)

Trước tiên hãy thực hiện theo quy trình cấu hình GDB ở trên một lần, sau đó xóa `.vscode/launch.json`, nhấn <kbd>F5</kbd>, chọn `LLDB`, rồi đổi `${workspaceFolder}/<executable file>` trong `launch.json` thành `${fileDirname}/${fileBasenameNoExtension}`.

Đến đây, việc cấu hình LLDB đã hoàn tất. Nhấn <kbd>F5</kbd> một lần nữa để xem thông tin gỡ lỗi ở phía dưới phần mềm.

Nếu muốn sử dụng VS Code để biên dịch và gỡ lỗi mã sau này, tất cả mã nguồn đều cần được lưu trong thư mục này. Nếu muốn biên dịch và gỡ lỗi mã lưu ở thư mục khác, bạn cần thực hiện lại các bước trên (hoặc sao chép thư mục con `.vscode` trong thư mục cũ sang thư mục mới).

### Bắt đầu gỡ lỗi mã

Mở một tệp mã bằng VS Code, di chuột qua vùng trống bên trái số dòng và nhấp vào chấm đỏ xuất hiện để đặt điểm dừng (breakpoint) cho dòng mã đó. Nhấp lại lần nữa để hủy đặt điểm dừng.

![](images/vscode-5.apng)

Nhấn <kbd>F5</kbd> để vào chế độ gỡ lỗi, một thanh công cụ gỡ lỗi sẽ xuất hiện ở phía trên trình soạn thảo, bốn nút màu xanh lam từ trái sang phải lần lượt đại diện cho `continue`, `next`, `step` và `until` trong GDB:

![](images/vscode-6.png)

Nếu trình soạn thảo không tự động chuyển sang, hãy nhấp vào biểu tượng "Gỡ lỗi" (Run and Debug) ở thanh công cụ bên trái để vào cửa sổ gỡ lỗi, bạn sẽ thấy giá trị của các biến ở phía bên trái.

Trong mục "Theo dõi" (Watch), bạn có thể nhập biểu thức, mỗi khi thực hiện các thao tác như `next` hoặc `step`, biểu thức sẽ được tính lại và hiển thị.

Trong mục "Ngăn xếp lời gọi" (Call Stack), bạn có thể thấy khung ngăn xếp (stack frame) của hàm đang thực thi hiện tại.

???+ note "Mẹo"
    Bạn có thể tham khảo [tài liệu chính thức của GDB](https://sourceware.org/gdb/current/onlinedocs/gdb.html/Arrays.html) để xem nội dung một đoạn của mảng.

Trong chế độ gỡ lỗi, trình soạn thảo sẽ làm nổi bật bằng nền màu vàng dòng mã chuẩn bị được thực thi tiếp theo.

### Cấu hình IntelliSense

Dùng để điều chỉnh tính năng tự động hoàn thành mã thông minh của VS Code.

Nếu bạn dùng trình biên dịch Clang, hãy chọn `clang-x64` thay vì `msvc-x64` mặc định trong mục "IntelliSense Mode"; nếu bạn dùng trình biên dịch G++, hãy chọn `gcc-x64` để sử dụng các tính năng như tự động hoàn thành mã. Nếu không, bạn sẽ gặp lỗi "IntelliSense mode msvc-x64 is incompatible with compiler path.".

![](images/vscode-4.png)

## Cấu hình clangd

???+ warning "Cảnh báo"
    Do xung đột chức năng, sau khi cài đặt tiện ích mở rộng clangd, tính năng IntelliSense của tiện ích C/C++ sẽ bị vô hiệu hóa (các tính năng như gỡ lỗi vẫn sử dụng tiện ích C/C++). Nếu chức năng của tiện ích clangd gặp sự cố, bạn có thể kiểm tra xem đã tắt tính năng IntelliSense của tiện ích C/C++ hay chưa.

### Giới thiệu về clangd

Trang chủ LLVM giới thiệu về clangd như sau:

> Clangd is an implementation of the Language Server Protocol leveraging Clang. Clangd’s goal is to provide language "smartness" features like code completion, find references, etc. for clients such as C/C++ Editors.

Nói một cách đơn giản, clangd là bản triển khai của Clang cho Giao thức Máy chủ Ngôn ngữ (Language Server Protocol - LSP), cung cấp các tính năng thông minh như lập chỉ mục toàn dự án, nhảy đến định nghĩa mã, đổi tên biến, tự động hoàn thành mã nhanh hơn, hiển thị thông tin gợi ý, định dạng mã, v.v., đồng thời có thể dùng LSP để phối hợp với các trình soạn thảo như Vim, Emacs, VS Code. Mặc dù định nghĩa chính thức là bản triển khai của LSP, nhưng chức năng của clangd gần với một Máy chủ Ngôn ngữ (Language Server) hơn là chỉ riêng giao thức đó.

Tiện ích mở rộng C/C++ của VS Code cũng có các tính năng như tự động hoàn thành mã, nhưng về độ dễ đọc của thông tin gợi ý và độ chính xác thì hơi kém hơn clangd, nên đôi khi chúng ta sẽ dùng clangd thay cho tiện ích C/C++ để thực hiện các tính năng như tự động hoàn thành mã.

### Cài đặt

Xem tại [Getting started](https://clangd.llvm.org/installation).

### Tiện ích mở rộng VS Code

Mở cửa hàng tiện ích mở rộng của VS Code, nhập `clangd` vào thanh tìm kiếm, tìm tiện ích mở rộng clangd và cài đặt

![](images/vscode-8.png)

Nếu bên dưới xuất hiện hộp thoại yêu cầu tắt IntelliSense của clangd, hãy nhấp vào "Disable Intellisense", tải lại không gian làm việc (workspace) là bạn đã có thể tận hưởng các tính năng như tự động hoàn thành mã của clangd.

## Soạn thảo

### Thiết lập cú pháp

Trong trình soạn thảo mới mở, nhấp vào "Chọn ngôn ngữ" (Select a language) để bật tô sáng cú pháp tương ứng, như hình:

![](images/vscode-11.apng)

### Phím tắt

Tài liệu PDF phím tắt chính thức nằm bên dưới, bạn cũng có thể nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd> trong VS Code để mở bảng lệnh (Command Palette) và nhập lệnh `> Help: Keyboard Shortcuts Reference` để mở.[^ref3]

-   [Phím tắt hệ thống Windows](https://code.visualstudio.com/shortcuts/keyboard-shortcuts-windows.pdf)
-   [Phím tắt hệ thống Linux](https://code.visualstudio.com/shortcuts/keyboard-shortcuts-linux.pdf)
-   [Phím tắt hệ thống Mac OS](https://code.visualstudio.com/shortcuts/keyboard-shortcuts-macos.pdf)

Một số phím tắt:

| Phím                                                          | Thao tác                                                           |
| ------------------------------------------------------------- | ------------------------------------------------------------------ |
| <kbd>Ctrl</kbd>+<kbd>C</kbd>/<kbd>X</kbd>                     | Sao chép/Cắt dòng hiện tại (khi không có nội dung nào được chọn)   |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>K</kbd>                 | Xóa dòng hiện tại                                                  |
| <kbd>Alt</kbd>+<kbd>Up</kbd>/<kbd>Down</kbd>                  | Di chuyển dòng lên/xuống                                           |
| <kbd>Alt</kbd>+<kbd>Shift</kbd>+<kbd>Up</kbd>/<kbd>Down</kbd> | Sao chép dòng lên trên/xuống dưới                                  |
| <kbd>Ctrl</kbd>+<kbd>/</kbd>                                  | Bật/tắt chú thích dòng                                             |
| <kbd>Ctrl</kbd>+<kbd>\[</kbd>/<kbd>]</kbd>                    | Thụt lề dòng sang trái/phải                                        |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>\[</kbd>/<kbd>]</kbd>   | Thu gọn/Mở rộng dòng                                               |
| <kbd>Ctrl</kbd>+<kbd>P</kbd>                                  | Mở các tệp đã mở gần đây                                           |
| <kbd>Alt</kbd>+<kbd>Z</kbd>                                   | Bật/tắt tự động xuống dòng (Word Wrap)                             |
| <kbd>Alt</kbd>+<kbd>F12</kbd>                                 | Xem nhanh định nghĩa (như định nghĩa của hàm)                      |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>\\</kbd>                | Nhảy đến dấu ngoặc khớp tương ứng                                  |
| <kbd>Ctrl</kbd>+<kbd>T</kbd>                                  | Tìm kiếm ký hiệu trong workspace (tìm hàm theo tên trong thư mục)  |

### Đa con trỏ

Giữ <kbd>Alt</kbd> và nhấp chuột để thêm con trỏ trong trình soạn thảo, hầu hết các thao tác chỉnh sửa đều có thể thực hiện đồng thời; giữ nút chuột giữa và kéo trong trình soạn thảo cũng có thể thêm con trỏ trên nhiều dòng, như hình:

![](images/vscode-12.gif)

Nhấn <kbd>Ctrl</kbd>+<kbd>F2</kbd> để thay đổi đồng thời tất cả các mục khớp trong trình soạn thảo, hoặc bạn cũng có thể tìm thấy Change All Occurrences trong menu chuột phải, như hình:

![](images/vscode-13.gif)

Lưu ý lúc này ở góc trên bên phải sẽ có một thanh công cụ, trong đó bạn có thể thiết lập việc bật/tắt khớp chữ hoa/thường, khớp toàn bộ từ, v.v. khi tìm các mục khớp.

## Tài liệu tham khảo và chú thích

[^ref1]: Tiện ích mở rộng C/C++ của VS Code nếu chọn lldb làm trình gỡ lỗi thì mặc định sẽ dùng chương trình lldb-mi, nhưng chương trình này đã được đội ngũ phát triển LLVM tách ra khỏi dự án và cần phải tự biên dịch. Bản thân nó cũng có một số lỗi (bug), trải nghiệm sử dụng và mức độ tiện lợi đều không bằng tiện ích mở rộng CodeLLDB.

[^ref2]: Sau khi cài đặt CodeLLDB từ cửa hàng tiện ích mở rộng, nó sẽ tải phần lõi từ GitHub, tốc độ tải rất chậm và đôi khi bị lỗi tải xuống, vì vậy tốt nhất nên tải trực tiếp phần lõi rồi cài đặt. Khi cập nhật cũng có thể làm theo các bước tải và cài đặt như trên.

[^ref3]: [Tài liệu chính thức của VS Code](https://code.visualstudio.com/docs/).
