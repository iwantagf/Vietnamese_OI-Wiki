## Giới thiệu

CLion là một môi trường phát triển tích hợp (IDE) C/C++ đa nền tảng mạnh mẽ và giàu tính năng do công ty JetBrains phát triển.

![Clion](./images/clion.png)

## Hướng dẫn chính thức

Trang web chính thức cung cấp hướng dẫn [Học CLion](https://www.jetbrains.com/clion/learn/).

## Cài đặt

Xem tại [Download CLion](https://www.jetbrains.com/clion/download/).

## Cấu hình

### Cài đặt chuỗi công cụ (Toolchain)

Mặc định CLion không đi kèm trình biên dịch, công cụ build và công cụ gỡ lỗi, bạn cần cài đặt thủ công.

#### Windows

Xem tại [Tutorial: Configure CLion on Windows | CLion Documentation](https://www.jetbrains.com/help/clion/quick-tutorial-on-configuring-clion-on-windows.html).

Phiên bản CLion trên Windows đã tích hợp sẵn MinGW, do đó không cần cài đặt thêm toolchain MinGW.

#### Linux

##### Debian/Ubuntu và các bản phân phối phái sinh

```bash
sudo apt install make cmake # build tools
sudo apt install gcc g++ gdb # compiler and debugger
sudo apt install clang clang++ llvm lldb # you can also choose to use clang toolchain
```

##### Arch Linux và các bản phân phối phái sinh

```bash
sudo pacman -S make cmake # build tools
sudo pacman -S gcc g++ gdb # compiler and debugger
sudo pacman -S clang clang++ llvm lldb # you can also choose to use clang toolchain
```

##### Fedora/RHEL/CentOS/Rocky Linux

```bash
sudo dnf install make cmake # build tools
sudo dnf install gcc g++ gdb # compiler and debugger
sudo dnf install clang clang++ llvm lldb # you can also choose to use clang toolchain
```

#### macOS

Xem tại [Tutorial: Configure CLion on macOS | CLion Documentation](https://www.jetbrains.com/help/clion/quick-tutorial-on-configuring-clion-on-macos.html).

### Thiết lập chuỗi công cụ (Toolchain)

#### Thiết lập chuỗi công cụ thủ công

CLion mới cài đặt sẽ tự động phát hiện chuỗi công cụ phát triển C/C++ trong hệ thống. Nếu chuỗi công cụ đã cài đặt không thể tự động phát hiện, bạn có thể vào `Settings`, tìm mục `Build, Execution, Deployment`>`Toolchains` để cấu hình thủ công.

![Config Toolchains](./images/clion-toolchain.png)

### Biên dịch, chạy và gỡ lỗi

Mặc dù khi mới ra đời, CLion hướng đến các dự án C/C++ phức tạp gồm nhiều tệp và các phiên bản trước đây mặc định sử dụng [CMake](https://cmake.org/) làm công cụ build, nhưng kể từ phiên bản CLion 2022.3, CLion đã hỗ trợ [chạy một tệp C, C++ đơn lẻ](https://www.jetbrains.com/help/clion/run-single-file.html).

Có nhiều cách để chạy một chương trình C++, một quy trình đơn giản như sau:

1.  Tạo một dự án C/C++: `New -> Project -> C++ Executable`, chọn đường dẫn và phiên bản chuẩn ngôn ngữ phù hợp, nhấn `Create`.
2.  Mở dự án, lúc này trong thư mục dự án sẽ có một thư mục `cmake-build-debug`, một tệp `CMakeLists.txt` và một tệp `main.cpp`. Vì không cần dùng CMake để quản lý dự án, chúng ta có thể xóa tệp `CMakeLists.txt` cùng thư mục `cmake-build-debug` và toàn bộ các tệp bên trong nó.
3.  Nhấn mở tệp `main.cpp` và nhấp chuột phải vào vùng soạn thảo, bạn sẽ thấy tùy chọn `Run 'main.cpp'`. Sau khi chọn tùy chọn này, CLion có thể tự động tạo một cấu hình chạy và thực thi chương trình.

![C++ Single File Execution](./images/clion-single-file-execution.png)

Nếu cần gỡ lỗi chương trình, bạn có thể đặt điểm dừng (breakpoint) trong vùng soạn thảo, nhấp chuột phải vào vùng soạn thảo và chọn tùy chọn `Debug 'main.cpp'`.

### Biên dịch, chạy và gỡ lỗi thông qua CMake

#### Thiết lập

CLion cũng có thể sử dụng [CMake](https://cmake.org/) làm công cụ build; các thiết lập liên quan đến CMake có thể được chỉnh sửa tại `Build, Execution, Deployment -> Toolchains -> CMake`.

![CMake Settings](./images/clion-cmake.png)

#### Tùy chọn biên dịch

Mặc định CMake sử dụng tệp `CMakeLists.txt` ở thư mục gốc của dự án làm tệp cấu hình để build dự án; bạn có thể dùng lệnh `add_compile_options` để thêm các tùy chọn biên dịch, ví dụ:

```cmake
add_compile_options(-std=c++17 -DDEBUG)
```

Các tính năng khác của CMake vui lòng tham khảo [tài liệu chính thức của CMake](https://cmake.org/documentation/).

## Nhận giấy phép CLion IDE miễn phí

CLion là sản phẩm trả phí, nhưng bạn có thể đăng ký giấy phép đặc biệt thông qua email giáo dục hoặc dự án mã nguồn mở. Sau khi đăng ký thành công, bạn không chỉ được sử dụng miễn phí CLion IDE bản quyền mà còn có thể sử dụng miễn phí các sản phẩm trả phí khác do công ty JetBrains phát triển.

???+ note "Lưu ý"
    [Từ tháng 5 năm 2025, CLion miễn phí cho mục đích phi thương mại.](https://blog.jetbrains.com/clion/2025/05/clion-is-now-free-for-non-commercial-use)
    
    Theo định nghĩa trong Thỏa thuận đăng ký sử dụng phi thương mại Toolbox, sản phẩm thương mại là sản phẩm được phân phối hoặc cung cấp có thu phí hoặc được sử dụng như một phần trong hoạt động thương mại của bạn. Tuy nhiên, một số hạng mục được loại trừ rõ ràng khỏi định nghĩa này. Các trường hợp sử dụng phi thương mại phổ biến bao gồm học tập và tự giáo dục, bất kỳ hình thức sáng tạo nội dung nào, mã nguồn mở và phát triển theo sở thích cá nhân.

### Nhận bằng email giáo dục

Truy cập [trang Free Educational Licenses](https://www.jetbrains.com/community/education/#students) trên trang web chính thức, nhấn nút `Apply`, điền các thông tin liên quan để đăng ký.

![Educational Licenses](./images/clion-edu.png)

Lưu ý: Khi đăng ký, ở mục email vui lòng điền email giáo dục có đuôi như @edu.cn; giấy phép đặc biệt cần được xác minh qua email mới có thể nhận được.

Bạn có thể vào trang web trung tâm đào tạo của trường đại học mình để đăng ký email giáo dục; nếu không đăng ký được thì cần sử dụng [CHSI (Học Tín Võng)](https://www.chsi.com.cn) để xác thực (chỉ áp dụng tại Trung Quốc đại lục).

### Nhận bằng dự án mã nguồn mở

Nếu bạn là một trong những nhà phát triển cốt lõi hoặc người duy trì của một dự án mã nguồn mở, bạn có thể thử đăng ký Giấy phép phát triển mã nguồn mở (Open Source Development License). Quy trình đăng ký tương tự như giấy phép giáo dục, nhưng cần điền địa chỉ kho lưu trữ (repository) của dự án mã nguồn mở.

![Open Source Development License](./images/clion-oss.png)
