author: GoodCoder666, Ir1d, H-J-Granger, NachtgeistW, StudyingFather, Enter-tainer, abc1763613206, Anti-Li, shenyouran, Chrogeek, SukkaW, Henry-ZHR, Early0v0, andylizf, tootal, Marcythm, CoelacanthusHex, indevn, qinyihao, peasoft

![Ảnh bìa](./images/wsl-header.png)

Chương này chủ yếu giới thiệu cách sử dụng Windows Subsystem for Linux để chạy môi trường Linux trên hệ điều hành Windows.

## Giới thiệu[^ref1]

Hiện nay, môi trường luyện tập lập trình thi đấu ở phần lớn các trường học đều được xây dựng trên hệ điều hành Windows, nhưng trong chuỗi kỳ thi NOI, người ta đã sử dụng NOI Linux — một phiên bản tùy biến của hệ điều hành Ubuntu.

Yêu cầu môi trường của kỳ thi NOI (từ ngày 1 tháng 9 năm 2021) như sau.[^ref2]

| Danh mục                             | Phần mềm hoặc mô-đun      | Phiên bản          | Ghi chú                                                                                        |
| :----------------------------------- | :------------------------ | :----------------- | :--------------------------------------------------------------------------------------------- |
| Hệ thống                             | Nhân Linux                | `5.4.0-42-generic` | 64-bit x86 (AMD64)                                                                             |
| Môi trường ngôn ngữ                  | GCC (`gcc` và `g++`)      | `9.3.0`            | Trình biên dịch C và C++                                                                       |
|                                      | FPC                       | `3.0.4`            | Trình biên dịch Pascal (Lưu ý: Từ năm 2022, chuỗi kỳ thi NOI không còn hỗ trợ ngôn ngữ Pascal) |
|                                      | Python 2                  | `2.7`              | Ngôn ngữ không dùng trong thi đấu                                                              |
|                                      | Python 3                  | `3.8`              | Ngôn ngữ không dùng trong thi đấu                                                              |
| Công cụ gỡ lỗi                       | GDB                       | `9.1`              |                                                                                                |
|                                      | DDD                       | `3.3.12`           | Giao diện đồ họa (GUI) cho GDB                                                                 |
| Môi trường phát triển tích hợp (IDE) | Code::Blocks              | `20.03`            | IDE cho C/C++                                                                                  |
|                                      | Lazarus                   | `2.0.6`            | IDE cho Pascal                                                                                 |
|                                      | Geany                     | `1.36`             | IDE (nhẹ) cho C/C++/Pascal                                                                     |
| Trình soạn thảo văn bản              | Visual Studio Code        | `1.54.3`           |                                                                                                |
|                                      | GNU Emacs                 | `26.3`             |                                                                                                |
|                                      | gedit                     | `3.36.2`           |                                                                                                |
|                                      | Vim                       | `8.1`              |                                                                                                |
|                                      | Joe                       | `4.6`              |                                                                                                |
|                                      | nano                      | `4.8`              |                                                                                                |
|                                      | Sublime Text              | `3.2.2`            |                                                                                                |
| Phần mềm khác                        | Firefox                   | `79.0`             | Trình duyệt                                                                                    |
|                                      | Midnight Commander (`mc`) | `4.8.24`           | Trình quản lý tệp                                                                              |
|                                      | xterm (uxterm)            | `3.5.3`            | Terminal                                                                                       |
|                                      | Arbiter-local             | `1.02`             | Công cụ chấm bài tự động bản độc lập (single-machine)                                          |

Môi trường phòng thi và môi trường thông thường sẽ có hàng loạt điểm khác biệt:

-   Thao tác trên dòng lệnh và thao tác trên giao diện đồ họa có sự khác biệt.
-   Sự khác biệt giữa Linux và Windows, chẳng hạn như sự khác biệt về tính phân biệt chữ hoa chữ thường.
-   Hành vi của các trình biên dịch khác nhau (MSVC và GCC) và các phiên bản trình biên dịch khác nhau (GCC trên Windows và trên Linux, GCC Linux 32-bit và 64-bit, GCC 7 và GCC 8, v.v.), chẳng hạn như cách xử lý khởi tạo biến và truy cập ngoài giới hạn mảng sẽ có sự khác biệt.
-   Các hệ thống chấm bài khác nhau (Luogu và Arbiter) có sự khác biệt trong việc kiểm tra giới hạn thời gian và giới hạn bộ nhớ.

Điều này có thể dẫn đến hàng loạt tình huống trớ trêu:

-   Muốn dùng <kbd>Ctrl</kbd>+<kbd>C</kbd> để sao chép, kết quả lại thoát chương trình.
-   Code mẫu bình thường được AC mang lên Linux lại bị WA.

Để tránh gặp phải những tình huống trớ trêu như vậy trong phòng thi, chúng ta bắt buộc phải làm quen trước với cách thao tác trên hệ điều hành Linux.

Mặc dù trang web chính thức của NOI đã phát hành file ảnh ISO của NOI Linux, việc cấu hình máy ảo khá phiền phức. Hơn nữa, vì NOI Linux mặc định đi kèm giao diện đồ họa nên không thể đảm bảo chạy mượt mà trên các máy cấu hình thấp.

Windows 10 trong bản cập nhật Anniversary Update đã ra mắt Hệ thống con Linux (WSL), và trong bản cập nhật tháng 5 năm 2020 đã nâng cấp lên WSL 2. Tính đến ngày 1 tháng 6 năm 2020, WSL đã hỗ trợ cài đặt các bản phân phối Linux phổ biến như Ubuntu, openSUSE Leap, Kali, Debian, v.v. Tuy nhiên, WSL không hỗ trợ phần mềm Arbiter dùng để chấm bài trong NOI.

???+ note "[Hệ thống con Windows cho Linux (WSL) là gì](https://zh.wikipedia.org/zh-cn/%E9%80%82%E7%94%A8%E4%BA%8ELinux%E7%9A%84Windows%E5%AD%90%E7%B3%BB%E7%BB%9F)"
    Hệ thống con Windows cho Linux (tiếng Anh: Windows Subsystem for Linux, viết tắt là WSL) là một lớp tương thích cho phép chạy nguyên bản các tệp thực thi nhị phân của Linux (định dạng ELF) trên Windows 10, Windows 11 và Windows Server 2019.
    
    WSL cho phép các nhà phát triển chạy nguyên vẹn môi trường GNU/Linux — bao gồm hầu hết các công cụ dòng lệnh, tiện ích và ứng dụng — mà không phát sinh chi phí tài nguyên của máy ảo.
    
    WSL chỉ khả dụng trên Windows 10 64-bit phiên bản 1607 trở lên, Windows 11 và Windows Server 2019/2022.

## Kích hoạt WSL[^ref3]

### Cài đặt tự động

???+ warning "Warning"
    Phần này áp dụng cho Windows 10 phiên bản 2004 trở lên (bản dựng nội bộ 19041 trở lên) hoặc Windows 11.
    
    Nếu bạn đang sử dụng phiên bản dưới 2004 hoặc máy tính của bạn không hỗ trợ ảo hóa, vui lòng đọc mục Cài đặt thủ công bên dưới.
    
    Nếu bạn đang sử dụng phiên bản Windows 10 dưới 1607, hệ thống của bạn không hỗ trợ WSL.

1.  Mở Windows PowerShell với quyền quản trị viên (nhấp chuột phải vào nút "Start", chọn Windows PowerShell (Admin) hoặc Windows Terminal (Admin))

2.  Nhập `wsl --install` và đợi tất cả các thành phần được cài đặt tự động hoàn tất. Trong quá trình này, bạn có thể cần khởi động lại máy tính để kích hoạt các tính năng Windows cần thiết.

3.  Sau khi cài đặt xong, bạn có thể tìm thấy bản phân phối đã cài đặt trong menu "Start" hoặc trong các tab của Windows Terminal.

4.  Tiếp theo, vui lòng chuyển sang mục "Cấu hình bản phân phối" bên dưới để hoàn tất các thiết lập khác.

???+ tip "Mẹo"
    Nếu thanh tiến trình của `wsl --install` chạy quá chậm hoặc thất bại nhiều lần, hãy tải gói cài đặt ngoại tuyến có đuôi `.msi` tại [trang release trên GitHub](https://github.com/microsoft/wsl/releases).

### Cài đặt thủ công[^ref4]

???+ warning "Warning"
    Dưới đây là hướng dẫn các bước cài đặt WSL thủ công. Nếu bạn đã hoàn tất cài đặt tự động, vui lòng bỏ qua phần này.

#### Kích hoạt Hệ thống con Windows cho Linux

Trước khi cài đặt bất kỳ bản phân phối Linux nào cho WSL, bạn phải chọn một trong hai phương pháp dưới đây để đảm bảo đã bật tính năng tùy chọn "Windows Subsystem for Linux":

Sử dụng dòng lệnh:

1.  Mở PowerShell với quyền quản trị viên và chạy:

    ```powershell
    Enable-WindowsOptionalFeature -Online -FeatureName Microsoft-Windows-Subsystem-Linux
    # Nếu bạn chỉ muốn sử dụng WSL 1, hãy bỏ qua bước này
    Enable-WindowsOptionalFeature -Online -FeatureName VirtualMachinePlatform
    ```

2.  Khi được nhắc, hãy khởi động lại máy tính.

Sử dụng giao diện đồ họa:

![Tính năng Windows](./images/wsl-windows-features.png)

1.  Mở "Control Panel" (Bảng điều khiển)

2.  Truy cập menu con "Turn Windows features on or off" trong "Programs and Features"

3.  Chọn "Windows Subsystem for Linux" và "Virtual Machine Platform"

4.  Nhấp OK

5.  Khởi động lại

#### Cài đặt gói cập nhật nhân (Kernel)

Nếu bạn muốn sử dụng WSL 1, vui lòng bỏ qua bước này.

Tải xuống [Gói cập nhật nhân Linux WSL2 cho máy tính x64](https://wslstorestorage.blob.core.windows.net/wslblob/wsl_update_x64.msi) và cài đặt.

#### Thiết lập phiên bản mặc định của WSL

Trong phần lớn các trường hợp, khuyến nghị sử dụng WSL 2.
Về sự khác biệt giữa WSL 1 và WSL 2, vui lòng xem [So sánh WSL 2 và WSL 1](https://docs.microsoft.com/zh-cn/windows/wsl/compare-versions)

??? note "Về systemd"
    WSL 1 hoàn toàn không hỗ trợ systemd (điều này có nghĩa là một số tính năng cần systemd sẽ không thể thực hiện được hoặc cần giải pháp thay thế khác). WSL 2 đã tích hợp sẵn hỗ trợ systemd. Nếu cần sử dụng systemd mà bản phân phối đang chạy chưa được cấu hình để bật systemd, bạn có thể tham khảo [Cấu hình thiết lập nâng cao trong WSL](https://learn.microsoft.com/zh-cn/windows/wsl/wsl-config#systemd-support).

```powershell
# Đặt phiên bản mặc định của WSL thành WSL 2
wsl --set-default-version 2
```

#### Cài đặt bản phân phối WSL

![Trang tìm kiếm](./images/wsl-search-page.png)

Vào Microsoft Store, tìm kiếm "Ubuntu", sau đó chọn "Ubuntu" và nhấp vào "Install" (Cài đặt). Bạn cũng có thể mở [Trang cửa hàng của Ubuntu](https://www.microsoft.com/zh-cn/p/ubuntu/9nblggh4msv6).

???+ warning "Warning"
    Ubuntu trên Microsoft Store được cập nhật theo các bản cập nhật của Ubuntu, do đó nội dung có thể thay đổi. Nếu muốn có phiên bản Ubuntu hỗ trợ dài hạn ổn định, bạn có thể cài đặt phiên bản Ubuntu LTS từ Microsoft Store.

Do tốc độ tải từ Microsoft Store tại Trung Quốc đại lục không ổn định, bạn nên truy cập [Trang chủ Ubuntu](https://ubuntu.com/download/wsl) để tải phiên bản LTS mới nhất, hoặc vào [Ubuntu Release](https://releases.ubuntu.com/) để tải các phiên bản trước đó, sau khi tải tệp có đuôi `.wsl` chỉ cần nhấp đúp để cài đặt; đối với các phiên bản khác, bạn cũng có thể tìm thấy URL tương ứng trong [WSL/Distribution.json](https://github.com/microsoft/WSL/blob/master/distributions/DistributionInfo.json).

## Cấu hình bản phân phối[^ref5]

Chương này lấy Ubuntu được cài đặt tự động trên Windows làm ví dụ.

### Chạy Ubuntu

Mở menu "Start", tìm Ubuntu và khởi chạy, hoặc sử dụng lệnh `wsl` từ dòng lệnh Windows để khởi động.

Bạn có thể tạo ô ứng dụng (tile) hoặc ghim Ubuntu vào thanh tác vụ (taskbar) để tiện mở trong những lần sau.

### Khởi tạo

Lần đầu tiên chạy Ubuntu, bạn cần hoàn tất quá trình khởi tạo.

```console
    Installing, this may take a few minutes...
```

Đợi khoảng một đến hai phút, hệ thống sẽ nhắc tạo tài khoản người dùng mới.

```console
    Please create a default UNIX user account. The username does not need to match your Windows username.
    For more information visit: https://aka.ms/wslusers
    Enter new UNIX username: chtholly
```

Sau khi nhập tên người dùng, hệ thống sẽ nhắc nhập mật khẩu. Trong Linux, khi nhập mật khẩu sẽ không hiển thị ký tự trên màn hình, đây là hiện tượng bình thường.

```console
    Enter new UNIX password:
```

Sau khi thiết lập tên tài khoản và mật khẩu xong, quá trình cài đặt WSL đã hoàn tất.

```console
    Installation successful!
    To run a command as administrator (user "root"), use "sudo <command>".
    See "man sudo_root" for details.
    
    chtholly@SENIORIOUS:~$
```

## Cấu hình cơ bản

Hệ thống mới cài đặt lần đầu không đi kèm bất kỳ trình biên dịch C/C++ nào, cần phải cấu hình môi trường thủ công.

```console
$ gcc
The program 'gcc' is currently not installed. You can install it by typing:
sudo apt install gcc
$ g++
The program 'g++' is currently not installed. You can install it by typing:
sudo apt install g++
```

### Đổi sang nguồn phần mềm trong nước (Trung Quốc)

Nguồn phần mềm mặc định của Ubuntu nằm ở nước ngoài, bạn có thể đổi sang mirror trong nước để tăng tốc độ tải. Vui lòng tham khảo [Trang trợ giúp Ubuntu của MirrorZ](https://help.mirrorz.org/ubuntu/), chọn cấu hình khớp với phiên bản hệ thống của bạn (có thể dùng `lsb_release -a` để xem phiên bản Ubuntu), và làm theo các lệnh được cung cấp trên trang.

???+ warning "Sử dụng nguồn phần mềm khớp với phiên bản hệ thống của bạn"
    Trừ khi bạn biết rõ mình đang làm gì, nếu không đừng sử dụng nguồn không khớp với phiên bản hệ thống của bạn!

Sau khi đổi nguồn, chạy các lệnh sau để cập nhật phần mềm:

```console
$ sudo su # Sau khi thực thi lệnh này, dấu nhắc terminal sẽ đổi từ $ sang #, hãy chú ý dấu nhắc trước khi chạy các lệnh bên dưới
[sudo] mật khẩu cho xxx:
# apt update
# apt upgrade -y
```

### Cài đặt môi trường tiếng Trung

```console
# apt install language-pack-zh-hans -y
# apt install fontconfig -y
# apt install fonts-noto-cjk fonts-wqy-microhei fonts-wqy-zenhei -y # Phông chữ tiếng Trung
# dpkg-reconfigure locales
```

Lúc này sẽ vào một menu cài đặt, không cần quan tâm, nhấn trực tiếp phím Enter.

Ở menu tiếp theo, chọn `zh_CN.UTF-8` rồi nhấn Enter.

<!-- scripts.linter.preprocess.fix_details off -->

```text
    Default locale for the system environment:

                 None
                 C.UTF-8
                 en_US.UTF-8
                [zh_CN.UTF-8]

            <Ok>            <Cancel>
```

<!-- scripts.linter.preprocess.fix_details on -->

Sau đó đóng WSL và khởi động lại, hệ thống sẽ chuyển sang tiếng Trung.

Tiếp tục nhập lần lượt các lệnh sau để thay thế trang trợ giúp `man` sang tiếng Trung.[^ref6]

```console
# apt install manpages-zh
# sed -i 's|/usr/share/man|/usr/share/man/zh_CN|g' /etc/manpath.config
```

Có thể kiểm tra bằng lệnh `man help`.

### Cài đặt môi trường biên dịch[^ref7]

```console
# apt install -y build-essential vim ddd gdb fpc emacs gedit anjuta lazarus
```

Để cài đặt GUIDE, vui lòng tham khảo [Cài đặt GUIDE trên Debian hoặc Ubuntu](./editor/guide.md#cài-đặt-trên-debian-hoặc-ubuntu).

Những gì được cài đặt ở đây là môi trường cơ bản + môi trường theo yêu cầu chính thức của NOI; nếu cần, bạn có thể dùng `sudo apt install <tên chương trình>` để cài đặt các gói phần mềm khác.
Nếu muốn cài đặt các phiên bản khác, bạn có thể tham khảo [Sổ tay quản lý gói](https://www.debian.org/doc/manuals/debian-reference/ch02.zh-cn.html) chính thức của Debian.

Dưới đây là một chương trình ví dụ:

```console
$ vim cpuid.cpp
...
$ g++ -Wall cpuid.cpp -o cpuid
$ ./cpuid
AMD Ryzen 5 1400 Quad-Core Processor
```

???+ note "Note"
    Trong môi trường Linux, tệp thực thi có thể không cần phần mở rộng, cách chạy xem ở lệnh phía trên.

## Thao tác nâng cao

### Chạy chương trình GUI bằng WSLg

Nếu bạn đang sử dụng Windows 10 phiên bản 19044 trở lên hoặc Windows 11, bạn có thể sử dụng trải nghiệm desktop tích hợp do WSL 2 cung cấp. Tính năng này cho phép bạn cài đặt và khởi chạy trực tiếp các ứng dụng desktop Linux mà không cần cấu hình thêm.

Xem [Chạy ứng dụng GUI Linux trên Hệ thống con Windows cho Linux](https://docs.microsoft.com/zh-cn/windows/wsl/tutorials/gui-apps)

### Cài đặt môi trường đồ họa và kết nối bằng Remote Desktop

Nếu phiên bản bạn đang dùng chưa hỗ trợ WSLg, bạn có thể thử làm theo hướng dẫn sau để bật tính năng giao diện đồ họa.

Dưới đây lấy Xfce làm ví dụ.

Nếu chỉ muốn cài đặt Xfce, có thể thực thi lệnh sau:

```console
$ sudo apt install xfce4 tightvncserver -y
```

Nếu ngoài Xfce ra bạn muốn thêm nhiều phần mềm hơn, có thể thực thi lệnh sau:

```console
$ sudo apt install xubuntu-desktop -y
```

Các tệp của môi trường đồ họa khá lớn, việc tải xuống và giải nén sẽ mất một khoảng thời gian nhất định.

Cấu hình xrdp:

```console
$ sudo apt install xrdp -y
$ echo "xfce4-session" >~/.xsession
$ sudo service xrdp restart
```

Để tránh xung đột với Remote Desktop có sẵn của máy tính, cần phải đổi cổng (port) mặc định.

![Kết quả khi không đổi cổng](./images/wsl-result-of-not-changing-ports.png)

Chạy lệnh `sudo sed -i 's/port=[0-9]\{1,5\}/port=otherport/' /etc/xrdp/xrdp.ini`, trong đó `otherport` là một cổng khác (như `3390`).

    [globals]
    ...
    port=3390

Chạy `sudo service xrdp restart`, sau đó vào menu Start, dùng `localhost:otherport` để truy cập.

![](./images/wsl-login-using-non-root.png)

![](./images/wsl-first-login.png)

### Kết nối bằng Xming

Vào môi trường Ubuntu, cài đặt xterm:

```console
# apt install xterm -y
```

Thoát khỏi Ubuntu.

Tải Xming Server mới nhất từ [Trang tải xuống Xming X Server](https://sourceforge.net/projects/xming/), sau đó cài đặt:

![](./images/wsl-xming-setup-wizard.png)

Nếu sau khi cài đặt xong bạn quên đánh dấu Launch Xming, cần mở Xming trong menu Start:

![Đừng quên!](./images/wsl-xming.png)

Sau đó quay lại Ubuntu, nhập lệnh sau:

```console
$ DISPLAY=:0 xterm
```

![](./images/wsl-open-xterm.png)

Nếu đã cài đặt xfce4, có thể dùng lệnh sau trong cửa sổ vừa bật lên để kích hoạt xfce4:

```console
$ xfce4-session
```

![](./images/wsl-open-xfce4-session.png)

Kết quả chạy như hình dưới. (Trong Xming, sử dụng <kbd>Ctrl</kbd>+<kbd>C</kbd> là có thể thoát khỏi giao diện này.)

![](./images/wsl-xfce.png)

### Truy cập tệp qua lại giữa WSL và Windows

Các ổ cứng trên Windows sẽ tự động được gắn (mount) vào thư mục `/mnt` trong môi trường Linux.
Ví dụ, ổ C trong WSL có đường dẫn là `/mnt/c`

```console
PS C:\Users\chtholly> bash
/mnt/c/Users/chtholly$ echo "Hello world!" > hello
/mnt/c/Users/chtholly$ exit
PS C:\Users\chtholly> cat hello
Hello world!
PS C:\Users\chtholly> echo "Welcome!" > welcome
PS C:\Users\chtholly> bash
/mnt/c/Users/chtholly$ cat welcome
Welcome!
```

Ngoài ra, bạn cũng có thể truy cập thư mục WSL từ trình quản lý tệp (File Explorer). Sau khi cài đặt WSL, bạn có thể thấy mục Linux ở thanh bên của File Explorer, trong đó có thể truy cập các tệp của tất cả các bản phân phối đã cài đặt.

Tương tự, bạn cũng có thể nhập trực tiếp `\\wsl$` vào thanh đường dẫn của File Explorer hoặc hộp thoại Run (Win+R) để chuyển đến thư mục của WSL.

Bạn cũng có thể sử dụng trực tiếp các đường dẫn như `\\wsl$\Ubuntu\home\` để truy cập các thư mục con của nó.

### Kết hợp với Visual Studio Code để chỉnh sửa

Nếu bạn quen sử dụng [Visual Studio Code](./editor/vscode.md) trong môi trường Windows để viết code, bạn có thể cài đặt tiện ích mở rộng `Remote - WSL` trong VS Code để chỉnh sửa các tệp trong hệ thống WSL thuận tiện hơn.

Thông qua `Remote - WSL`, bạn có thể thao tác trực tiếp trên hệ thống con WSL ngay trong giao diện VS Code trên Windows, giúp chỉnh sửa tệp trong thư mục của hệ thống con và sử dụng terminal để gỡ lỗi dễ dàng hơn.

Bằng cách nhập trực tiếp `code .` trong WSL, bạn có thể gọi trực tiếp Visual Studio Code tại thư mục đó để chỉnh sửa các tệp bên trong.

Đồng thời, bạn có thể chỉnh sửa tệp chỉ định thông qua các lệnh tương tự như `code filename`.

Trong trang Getting Started của tiện ích `Remote - WSL` có chứa hướng dẫn chi tiết về các thao tác chỉnh sửa.

Ngoài ra, bạn cũng có thể tham khảo nội dung về WSL trong tài liệu chính thức của Visual Studio Code ([Remote development in WSL](https://code.visualstudio.com/docs/remote/wsl-tutorial)); bài viết này giới thiệu chi tiết hơn toàn bộ quy trình từ cài đặt WSL đến việc kết hợp sử dụng với tiện ích mở rộng.

## Nâng cấp WSL1 lên WSL2

???+ warning "Warning"
    Vui lòng xác nhận đã hoàn tất các bước cài đặt WSL1 ở trên.

Thực thi lệnh `wsl -l -v` nếu thấy số phiên bản WSL là 1 thì cần thực hiện nâng cấp để lên 2.

1.  Bật tính năng "Virtual Machine Platform" (Nền tảng máy ảo)

    Mở PowerShell với quyền quản trị viên và chạy:

    ```shell
    dism.exe /online /enable-feature /featurename:VirtualMachinePlatform /all /norestart
    ```

    Sau đó **khởi động lại máy tính**.

2.  Tải gói cập nhật nhân Linux

    -   Gói cập nhật nhân cho [x64](https://wslstorestorage.blob.core.windows.net/wslblob/wsl_update_x64.msi).
    -   Gói cập nhật nhân cho [ARM64/AArch64](https://wslstorestorage.blob.core.windows.net/wslblob/wsl_update_arm64.msi).

3.  Thiết lập phiên bản của bản phân phối

    Thực thi lệnh: `wsl --set-version <tên bản phân phối> <số phiên bản>`

    Ví dụ: Lệnh để đặt Ubuntu 18.04 thành WSL 2 là `wsl --set-version Ubuntu-18.04 2`

    Bước này khá tốn thời gian; sau khi thực thi xong, kiểm tra xem việc nâng cấp đã thành công hay chưa bằng lệnh `wsl -l -v`.

## FAQ

Xem thêm: [Câu hỏi thường gặp](https://docs.microsoft.com/zh-cn/windows/wsl/faq), [Giải đáp câu hỏi thường gặp về WSL 2](https://docs.microsoft.com/zh-cn/windows/wsl/wsl2-faq)

-   Làm thế nào để thực hiện xxx trong hệ thống con?

    Bạn có thể dùng dòng lệnh có sẵn, hoặc sử dụng giao diện đồ họa.
    Ví dụ như vim, nhập `man vim` vào dòng lệnh sẽ hiển thị hướng dẫn sử dụng chi tiết.
    Cũng có thể dùng `vim --help`.

    Về dòng lệnh, bạn có thể đọc bài [Dòng lệnh](./cmd.md)

-   Mức độ tiêu tốn tài nguyên hệ thống?

    Hệ thống này dùng chung Host với Windows 10, nên về mặt lý thuyết sẽ tiêu tốn ít tài nguyên hơn máy ảo.

## Liên kết ngoài

-   [Giới thiệu về Hệ thống con Windows cho Linux](https://docs.microsoft.com/zh-cn/windows/wsl/about)
-   [Kho phần mềm Ubuntu - MirrorZ Help](https://help.mirrorz.org/ubuntu/)
-   [Dev on Windows with WSL (Phát triển trên Windows với WSL một cách tao nhã)](https://dowww.spencerwoo.com)
-   [Awesome-WSL trên GitHub](https://github.com/sirredbeard/Awesome-WSL)
-   [Khắc phục sự cố Hệ thống con Windows cho Linux](https://docs.microsoft.com/zh-cn/windows/wsl/troubleshooting)
-   [Nâng cấp WSL1 lên WSL2](https://www.cnblogs.com/stulzq/p/13926936.html)

## Tài liệu tham khảo và chú thích

[^ref1]: [Nhật báo Luogu #6](https://www.luogu.com.cn/blog/asfr/Run-Ubuntu-On-Windows10)

[^ref2]: [NOI Linux 2.0 phát hành, chính thức đưa vào sử dụng từ ngày 1 tháng 9!](https://noi.cn/gynoi/jsgz/2021-07-16/732450.shtml)

[^ref3]: [Cài đặt WSL, Microsoft Docs](https://docs.microsoft.com/zh-cn/windows/wsl/install)

[^ref4]: [Các bước cài đặt thủ công cho WSL phiên bản cũ](https://docs.microsoft.com/zh-cn/windows/wsl/install-manual)

[^ref5]: [WSL-Ubuntu Wiki, ubuntu wiki](https://wiki.ubuntu.com/WSL)

[^ref6]: [Cách thiết lập bản tiếng Trung cho trợ giúp lệnh man trên Ubuntu, Frank 看庐山, 2017-06-09](https://blog.csdn.net/qq_14989227/article/details/72954523)

[^ref7]: [Run Bash on Ubuntu on Windows, Mike Harsh, 2016-05-30, Windows Blog](https://blogs.windows.com/buildingapps/2016/03/30/run-bash-on-ubuntu-on-windows/#cie8WdR3uSjgR5Ru.97)
