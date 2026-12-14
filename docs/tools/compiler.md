Trang này chủ yếu giới thiệu các bước cài đặt các trình biên dịch/trình thông dịch khác nhau trên từng hệ điều hành.

## GCC

### Windows

#### Tải xuống và cài đặt thủ công

Truy cập trang tải xuống của [MinGW-w64](https://www.mingw-w64.org/downloads), có nhiều bản dựng khác nhau. Để thuận tiện, chúng ta sử dụng bản dựng do WinLibs cung cấp.

Trước tiên, truy cập [WinLibs](https://winlibs.com) để tải gói cài đặt mới nhất và chọn phiên bản phù hợp. Bài viết này chọn GCC 12.3.0 + LLVM/Clang/LLD/LLDB 16.0.4 + MinGW-w64 11.0.0 (UCRT):

Mặc định sẽ đi kèm cài đặt LLVM Clang; nếu không muốn cài đặt, bạn cũng có thể chọn mục `without LLVM/Clang/LLD/LLDB` ở bên phải.

![](./images/compiler1.png)

Sau khi tải xong, giải nén vào một vị trí trên máy tính; trong hướng dẫn này, gói được giải nén vào thư mục gốc của ổ C. Tên thư mục tốt nhất không nên chứa ký tự không phải tiếng Anh và dấu cách, nếu không có thể gây ra một số sự cố về sau.

![](./images/compiler2.png)

Tiếp theo, chúng ta cần thêm thư mục chứa tệp thực thi của trình biên dịch vào biến môi trường hệ thống, để khi biên dịch không cần phải chỉ định đường dẫn trình biên dịch, giúp sử dụng thuận tiện hơn. Ở trên chúng ta đã giải nén MinGW vào thư mục `C:\mingw64`, vì vậy thư mục chứa tệp thực thi là `C:\mingw64\bin`.

Nhấn tổ hợp phím Windows + R, nhập `rundll32.exe sysdm.cpl,EditEnvironmentVariables`, mở cửa sổ cài đặt biến môi trường hệ thống, chọn biến có tên "Path" trong mục "Biến hệ thống" (System variables), sau đó nhấn nút "Chỉnh sửa" (Edit):

![](./images/compiler3.png)

Trong cửa sổ chỉnh sửa, nhấn nút "Mới" (New) ở bên phải để tạo một mục mới cho biến "Path", rồi điền thư mục chứa tệp thực thi đã ghi nhận ở trên (trong hướng dẫn là `C:\mingw64\bin`).

![](./images/compiler4.png)

??? note "Lưu ý đối với một số phiên bản hệ thống cũ"
    Một số phiên bản hệ thống cũ chỉ có thể sửa thủ công giá trị văn bản của biến; khi đó cần chèn một **dấu chấm phẩy nửa chiều rộng** vào cuối giá trị biến, rồi dán thư mục chứa tệp thực thi vào ngay sau dấu chấm phẩy này, như hình minh họa:
    
    ![](./images/compiler5.png)

Sau khi hoàn tất, nhấn các nút "OK" để thoát.

Tiếp theo, mở terminal, nhập `g++ --version` và nhấn Enter; nếu xuất hiện thông báo như hình minh họa thì việc cài đặt đã thành công.

![](./images/compiler6.png)

#### Cài đặt qua MSYS2

MSYS2 cung cấp nhiều môi trường phát triển độc lập với nhau. Nếu không chắc nên chọn môi trường nào, trang chủ MSYS2 khuyến nghị sử dụng UCRT64.

Mở PowerShell và chạy lệnh sau để cài đặt MSYS2:

```powershell
winget install MSYS2.MSYS2
```

Sau khi cài đặt xong, tìm và mở terminal MSYS2 UCRT64 từ menu Start. MSYS2 là bản phát hành cuốn chiếu (rolling release), trước tiên hãy cập nhật đầy đủ hệ thống:

```bash
pacman -Suy
```

Nếu trong quá trình cập nhật có thông báo yêu cầu đóng tất cả các tiến trình MSYS2, hãy xác nhận rồi mở lại terminal MSYS2 UCRT64 và chạy lại `pacman -Suy` cho đến khi cập nhật hoàn tất.

Sau đó cài đặt bộ công cụ GNU đầy đủ trong môi trường UCRT64:

```bash
pacman -S ${MINGW_PACKAGE_PREFIX}-toolchain
```

Trong môi trường UCRT64, giá trị của `MINGW_PACKAGE_PREFIX` là `mingw-w64-ucrt-x86_64`, do đó lệnh trên sẽ cài đặt các công cụ như GCC, GDB, Make, v.v. Sau khi cài đặt xong, có thể chạy các lệnh sau để kiểm tra:

```bash
gcc --version
g++ --version
gdb --version
```

??? note "Tại sao lại là UCRT64"
    UCRT64 sử dụng GCC, UCRT và libstdc++, đồng thời cũng là môi trường được MSYS2 khuyến nghị khi bạn không chắc nên chọn môi trường nào. CLANG64 cũng sử dụng UCRT, nhưng mặc định dùng LLVM/Clang, LLD và libc++. MINGW64 sử dụng MSVCRT cũ hơn và hiện đã được MSYS2 xếp vào môi trường legacy. Còn môi trường MSYS chủ yếu dùng để chạy các công cụ Unix phụ thuộc vào lớp tương thích POSIX, không phù hợp để tạo các chương trình thi đấu Windows gốc thông thường.
    
    UCRT có thể cải thiện khả năng tương thích ở tầng C runtime với MSVC, nhưng điều này không có nghĩa là C++ ABI hoặc các tệp đối tượng, thư viện tĩnh của GCC/MinGW và MSVC có thể thay thế trực tiếp cho nhau.

??? warning "Không sửa đổi Path toàn cục"
    Không khuyến nghị thêm `C:\msys64\ucrt64\bin` vào biến `Path` toàn cục của Windows. Terminal MSYS2 UCRT64 khi khởi động đã tự thiết lập `PATH` chính xác cho môi trường hiện tại; việc sử dụng trực tiếp terminal MSYS2 tương ứng giúp tránh lẫn lộn bộ công cụ và thư viện chạy của các môi trường khác nhau.
    
    Lưu ý rằng nếu không thêm thư mục `bin` của UCRT64 vào `Path` toàn cục của Windows, bạn cũng không nên gọi trực tiếp GCC được cài qua MSYS2 từ PowerShell hoặc CMD thông thường. Ví dụ, trong quá trình biên dịch, GCC sẽ khởi chạy các chương trình nội bộ như `cc1.exe`, và các DLL mà chúng phụ thuộc nằm trong thư mục `bin` của môi trường UCRT64; nếu chưa được terminal MSYS2 UCRT64 thiết lập sẵn biến môi trường, chương trình có thể khởi chạy thất bại do không tìm thấy DLL phụ thuộc. Do đó, khi sử dụng bộ công cụ GCC này, bạn nên chạy lệnh biên dịch từ terminal MSYS2 UCRT64 hoặc từ một terminal kế thừa biến môi trường của terminal đó.

#### Cài đặt qua Scoop

Mở PowerShell và chạy đoạn script sau:

```powershell
Set-ExecutionPolicy RemoteSigned -Scope CurrentUser
irm get.scoop.sh | iex
scoop install mingw-winlibs
```

### Linux

#### Debian/Ubuntu

Trước tiên cập nhật danh sách gói phần mềm:

```bash
sudo apt update
```

Sau đó dùng lệnh để cài đặt trực tiếp:

```bash
sudo apt install g++
```

#### Arch Linux

Dùng lệnh để cài đặt trực tiếp:

```bash
sudo pacman -Syu gcc
```

#### openSUSE

Dùng lệnh để cài đặt trực tiếp:

```bash
sudo zypper in gcc-c++
```

### macOS

Trước tiên cập nhật trình quản lý gói:

```bash
brew upgrade
brew update
```

Sau đó dùng lệnh để cài đặt trực tiếp:

```bash
brew install gcc
```

## JDK

Có rất nhiều bản phân phối JDK, dưới đây giới thiệu hai bản:

-   [Eclipse Temurin](https://adoptium.net/zh-cn/)[^temurin] thuộc OpenJDK: tham khảo [Install Eclipse Temurin™ | Adoptium](https://adoptium.net/zh-CN/installation/).
-   Oracle JDK: có thể tham khảo [JDK Installation Guide (JDK 17)](https://docs.oracle.com/en/java/javase/17/install/overview-jdk-installation.html).

## Python 3

Python cũng có nhiều bản cài đặt khác nhau[^pythonimpl], lấy CPython 3 làm ví dụ, tham khảo [Download Python | Python.org](https://www.python.org/downloads/).

## LLVM

### Windows

??? note "Lưu ý về LLVM trên Windows"
    Do LLVM trên Windows thiếu thư viện chuẩn, bạn vẫn cần cài đặt MSVC hoặc GCC.

#### Cài đặt trực tiếp

Truy cập trang tải xuống của [LLVM](https://github.com/llvm/llvm-project/releases/latest), chọn `LLVM-*-win64.exe` để tải về.

Nếu chất lượng mạng không tốt, bạn cũng có thể truy cập [Trang gương phần mềm mã nguồn mở Đại học Thanh Hoa](https://mirrors.tuna.tsinghua.edu.cn/github-release/llvm/llvm-project/LatestRelease/) để tải xuống.

Mở tệp `.exe`, khi cài đặt hãy tích chọn `Add LLVM to system PATH for current user`, sau đó nhấn Next liên tục để hoàn tất cài đặt.

Mở terminal, nhập `clang++ --version` và nhấn Enter; nếu xuất hiện nội dung tương tự như sau thì việc cài đặt đã thành công:

```text
clang version 15.0.1
Target: x86_64-pc-windows-msvc
Thread model: posix
InstalledDir: <omitted>
```

#### Cài đặt qua MSYS2

Trong MSYS2, bạn có thể cài thêm Clang ngay trong môi trường UCRT64, hoặc sử dụng trực tiếp môi trường CLANG64 với bộ công cụ mặc định là LLVM.

##### Môi trường UCRT64

Nếu bình thường bạn chủ yếu dùng GNU GCC và chỉ thỉnh thoảng cần Clang, bạn có thể cài đặt trong terminal MSYS2 UCRT64:

```bash
pacman -S ${MINGW_PACKAGE_PREFIX}-clang ${MINGW_PACKAGE_PREFIX}-llvm
```

Nếu còn cần các công cụ phát triển như `clangd`, `clang-tidy`, hãy cài thêm:

```bash
pacman -S ${MINGW_PACKAGE_PREFIX}-clang-tools-extra
```

UCRT64 thuộc hệ môi trường GCC, vì vậy Clang được cài đặt ở đây mặc định vẫn sử dụng trình liên kết GNU và libstdc++, nên bạn vẫn có thể tiếp tục dùng các thành phần do libstdc++ cung cấp như `bits/stdc++.h`. Sau khi cài đặt xong, có thể chạy các lệnh sau để kiểm tra:

```bash
clang --version
clang++ --version
```

##### Môi trường CLANG64

Nếu muốn sử dụng một môi trường hoàn chỉnh lấy LLVM làm trung tâm, bạn có thể mở terminal MSYS2 CLANG64 từ menu Start. Nếu trước đó chưa cập nhật MSYS2, trước tiên hãy chạy:

```bash
pacman -Suy
```

Nếu trong quá trình cập nhật có thông báo yêu cầu đóng tất cả các tiến trình MSYS2, hãy mở lại terminal MSYS2 CLANG64 và chạy lại lệnh này. Sau đó cài đặt bộ công cụ đầy đủ của môi trường hiện tại:

```bash
pacman -S ${MINGW_PACKAGE_PREFIX}-toolchain
```

Trong môi trường CLANG64, giá trị của `MINGW_PACKAGE_PREFIX` là `mingw-w64-clang-x86_64`; bộ công cụ này bao gồm các thành phần như Clang, LLVM, LLD, LLDB, libc++, Make, v.v. Terminal CLANG64 sẽ tự động thiết lập `PATH` cần thiết cho môi trường hiện tại, và tương tự cũng không khuyến nghị thêm `C:\msys64\clang64\bin` vào biến `Path` toàn cục của Windows.

#### Cài đặt qua Scoop

Mở PowerShell và chạy đoạn script sau:

```powershell
Set-ExecutionPolicy RemoteSigned -Scope CurrentUser
irm get.scoop.sh | iex
scoop install llvm
```

### Linux

#### openSUSE

Dùng lệnh để cài đặt trực tiếp:

```bash
sudo zypper in llvm clang
```

## MSVC (Visual Studio)

Truy cập trang [Tải xuống Visual Studio](https://visualstudio.microsoft.com/zh-hans/downloads/), tìm phần "Community" trong mục "Tải xuống" (Downloads), nhấn "Tải xuống miễn phí" (Free download). Sau khi tải xong, mở trình cài đặt và chọn "Cài đặt Community 2022". Trong cửa sổ hiện ra tiếp theo, chỉ chọn "Phát triển desktop với C++" (Desktop development with C++), sau đó nhấn cài đặt.

Nếu không muốn cài đặt toàn bộ Visual Studio, bạn có thể cuộn xuống mục "Tất cả bản tải xuống" (All downloads) bên dưới, tìm "Build Tools cho Visual Studio" trong phần "Công cụ cho Visual Studio" (Tools for Visual Studio) và nhấn "Tải xuống" ở phía sau. Sau khi tải xong, mở trình cài đặt và làm theo các bước hướng dẫn để chọn "Phát triển desktop với C++" rồi cài đặt. Bạn cũng có thể sử dụng công cụ [PortableBuildTools](https://github.com/Data-Oriented-House/PortableBuildTools) để chỉ cài đặt trình biên dịch MSVC.

[^temurin]: [Eclipse Temurin](https://adoptium.net/) chính là [AdoptOpenJDK](https://adoptopenjdk.net/) trước đây; dự án này đã được chuyển giao cho [Quỹ Eclipse](https://www.eclipse.org/org/foundation/) vào tháng 7 năm 2021. Chi tiết xem tại [thông báo này](https://blog.adoptopenjdk.net/2021/03/transition-to-eclipse-an-update/).

[^pythonimpl]: [Alternative Python Implementations | Python.org](https://www.python.org/download/alternatives/)
