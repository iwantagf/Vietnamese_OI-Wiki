author: CoelacanthusHex, qinyihao, StudyingFather, ksyx, NachtgeistW, CoderOJ, Enter-tainer, mcendu, Tiphereth-A, ayalhw, CCXXXI, Early0v0, HeRaNO, ouuan, swiftqwq, Xeonacid, xiaofu-15191

Trước khi đọc phần này, vui lòng cài đặt GCC và gdb trước; để biết cách thực hiện cụ thể, hãy xem bài viết [Trình biên dịch](compiler.md).

## Sử dụng g++ trên dòng lệnh để biên dịch tệp cpp

### Biên dịch thủ công

Nhập `g++ a.cpp` trên dòng lệnh để biên dịch tệp `a.cpp` (trên hệ thống Windows cần thêm trước thư mục chứa trình biên dịch vào biến môi trường `PATH`).

Trong quá trình biên dịch có thể thêm một số tùy chọn biên dịch:

-   `-o <tên_tệp>`: Chỉ định tên tệp thực thi đầu ra của trình biên dịch.
-   `-g`: Thêm thông tin gỡ lỗi khi biên dịch (cần thiết khi sử dụng gdb để gỡ lỗi).
-   `-Wall`: Hiển thị tất cả các thông báo cảnh báo biên dịch.
-   `-O1`, `-O2`, `-O3`, `-Ofast`: Tối ưu hóa chương trình được biên dịch; mức tối ưu hóa càng về sau thì các kỹ thuật tối ưu hóa được áp dụng càng nhiều (bật tối ưu hóa sẽ ảnh hưởng đến việc gỡ lỗi bằng gdb).
-   `-DDEBUG`: Định nghĩa ký hiệu `DEBUG` khi biên dịch (ký hiệu có thể thay đổi tùy ý, ví dụ `-DONLINE_JUDGE` định nghĩa ký hiệu `ONLINE_JUDGE`).
-   `-UDEBUG`: Hủy định nghĩa ký hiệu `DEBUG` khi biên dịch.
-   `-lm`, `-lgmp`: Liên kết một thư viện nào đó (ở đây là math và gmp; tên cụ thể cần tra cứu tài liệu của thư viện, nhưng thông thường giống với tên thư viện).

???+ note "Lưu ý"
    Trên Unix, nếu sử dụng thư viện math trong thư viện chuẩn C (`math.h`), thì cần thêm tham số `-lm` khi biên dịch.[^have-to-link-libm-in-gcc]

???+ note "Làm thế nào để mở rộng kích thước ngăn xếp (stack)?"
    Trên Windows, có thể sử dụng tùy chọn biên dịch `-Wl,--stack=536870912` để mở rộng kích thước ngăn xếp lên 512 MB, trong đó con số sau dấu bằng là **số byte**.
    
    Trên Unix, sử dụng `ulimit -s [num]` để điều chỉnh kích thước ngăn xếp của **terminal hiện tại** thành `[num]` **KiB**.

### Sử dụng quy tắc tích hợp sẵn của GNU Make[^gnu-make-built-in-rules]

Đối với mã nguồn chương trình C/C++ có tên `qwq.c/cpp`, có thể sử dụng `make qwq` để tự động biên dịch thành chương trình tương ứng có tên `qwq`.

Nếu cần thêm các tùy chọn biên dịch bổ sung, có thể sử dụng `export CFLAGS="xxx"` (chương trình C) hoặc `export CXXFLAGS="xxx"` (chương trình C++) để chỉ định. Nếu cần thêm các tùy chọn tiền biên dịch bổ sung, có thể sử dụng `export CPPFLAGS="xxx"` để chỉ định. Cách thiết lập trên cũng có thể viết dưới dạng tương tự như `CFLAGS="xxx" CPPFLAGS="xxx" make qwq` để chỉ định biến môi trường được sử dụng trong một lần thực thi lệnh duy nhất.

### Sanitizers

#### Giới thiệu

Sanitizers là một công cụ được tích hợp trong trình biên dịch dùng để gỡ lỗi mã C/C++, hoạt động bằng cách chèn mã kiểm tra trong quá trình biên dịch để phát hiện các lỗi khi chạy chương trình như truy cập bộ nhớ ngoài giới hạn, hành vi không xác định (undefined behavior), v.v.

Nó được chia thành các loại sau:

-   AddressSanitizer[^address-sanitizer]: Phát hiện truy cập ngoài giới hạn đối với heap, stack, biến toàn cục, giải phóng bộ nhớ không hợp lệ, rò rỉ bộ nhớ (thử nghiệm).
-   ThreadSanitizer[^thread-sanitizer]: Phát hiện tranh chấp dữ liệu (data race) trong đa luồng.
-   MemorySanitizer[^memory-sanitizer]: Phát hiện việc đọc bộ nhớ chưa được khởi tạo.
-   UndefinedBehaviorSanitizer[^ub-san]: Phát hiện hành vi không xác định (undefined behavior).

#### Cách sử dụng

Các phiên bản mới nhất của clang++, g++ cũng như MSVC (hỗ trợ một phần) đều đã tích hợp sẵn sanitizers, nhưng tính năng và cách sử dụng có sự khác biệt; ở đây lấy clang++ làm ví dụ, cách sử dụng như sau:

```console
$ clang++ -fsanitize=<name> test.cc
```

Trong đó `<name>` là tính năng cần kích hoạt (một sanitizer có thể được hiểu là tập hợp của một số tính năng), ví dụ:

```console
$ clang++ -fsanitize=memory test.cc # Kích hoạt MemorySanitizer
$ clang++ -fsanitize=signed-integer-overflow test.cc # Kích hoạt phát hiện tràn số nguyên có dấu
```

Sau đó chỉ cần chạy tệp thực thi như bình thường; nếu sanitizer phát hiện lỗi, nó sẽ xuất thông báo ra luồng `stderr`, ví dụ:

```console
$ ./a.out
test.cc:3:5: runtime error: signed integer overflow: 2147483647 + 1 cannot be represented in type 'int'
```

???+ warning "Cảnh báo"
    g++ trên Windows không hỗ trợ sanitizers, cần sử dụng [MinGW64 đã được chỉnh sửa](https://github.com/ssbssa/gcc/releases) hoặc sử dụng trình biên dịch khác.
    
    MSVC từ phiên bản 16.0 đến phiên bản 17.14 chỉ hỗ trợ AddressSanitizer.

#### Chi phí thời gian/bộ nhớ

Rõ ràng, các công cụ gỡ lỗi này sẽ làm kéo dài đáng kể thời gian chạy của mã nguồn và tăng lượng bộ nhớ sử dụng; dưới đây là chi phí thời gian/bộ nhớ khi sử dụng chúng:

| Tên                        | Hệ số tăng bộ nhớ | Hệ số tăng thời gian |
| :------------------------- | :---------------- | :------------------- |
| AddressSanitizer           | N/A               | 2                    |
| ThreadSanitizer            | 5\~15             | 5\~10                |
| MemorySanitizer            | N/A               | 3                    |
| UndefinedBehaviorSanitizer | N/A               | N/A                  |

## Sử dụng gdb trên dòng lệnh để gỡ lỗi

```console
$ g++ a.cpp -o a -g
$ gdb ./a
GNU gdb (Ubuntu 12.1-0ubuntu1~22.04.2) 12.1
Copyright (C) 2022 Free Software Foundation, Inc.
License GPLv3+: GNU GPL version 3 or later <http://gnu.org/licenses/gpl.html>
This is free software: you are free to change and redistribute it.
There is NO WARRANTY, to the extent permitted by law.
Type "show copying" and "show warranty" for details.
This GDB was configured as "x86_64-linux-gnu".
Type "show configuration" for configuration details.
For bug reporting instructions, please see:
<https://www.gnu.org/software/gdb/bugs/>.
Find the GDB manual and other documentation resources online at:
    <http://www.gnu.org/software/gdb/documentation/>.
--Type <RET> for more, q to quit, c to continue without paging--
```

Nhấn `c` để tiếp tục. Tiếp theo sẽ hiển thị `Reading symbols from [filename]...`, khi xuất hiện dòng chữ `(gdb)` là bạn có thể nhập lệnh để gỡ lỗi.

Dưới đây là các lệnh thường dùng được liệt kê theo phân loại:

### Lệnh gdb cơ bản

| Lệnh              | Mô tả                                    |
| ----------------- | ---------------------------------------- |
| `help`            | Hiển thị thông tin trợ giúp              |
| `quit`            | Thoát gdb                                |
| `file [filename]` | Tải chương trình cần gỡ lỗi `[filename]` |

### Lệnh điều khiển chạy chương trình

| Lệnh                 | Mô tả                                                                                               |
| -------------------- | --------------------------------------------------------------------------------------------------- |
| `run`                | Chạy chương trình cho đến khi gặp điểm dừng (breakpoint) hoặc chương trình kết thúc                 |
| `continue`           | Tiếp tục chạy cho đến khi gặp điểm dừng hoặc chương trình kết thúc                                  |
| `next`               | Thực thi từng bước, khi gặp lời gọi hàm thì không đi vào bên trong hàm                              |
| `step`               | Thực thi từng bước, khi gặp lời gọi hàm thì đi vào bên trong hàm                                    |
| `finish`             | Chạy cho đến khi hàm hiện tại trả về rồi dừng lại chờ lệnh                                          |
| `until [num]`        | Chạy đến dòng số `[num]` được chỉ định rồi dừng lại chờ lệnh                                        |
| `break [num]`        | Đặt điểm dừng tại dòng `[num]`; chương trình chạy đến dòng này sẽ dừng lại chờ lệnh                 |
| `condition [id] [p]` | Đặt điều kiện cho điểm dừng có số hiệu `[id]`; điểm dừng chỉ kích hoạt khi biểu thức `[p]` thỏa mãn |
| `ignore [id] [num]`  | Bỏ qua `[num]` lần kích hoạt đầu tiên của điểm dừng                                                 |
| `delete [id]`        | Xóa điểm dừng có số hiệu được chỉ định                                                              |
| `disable [id]`       | Vô hiệu hóa điểm dừng có số hiệu được chỉ định                                                      |
| `enable [id]`        | Kích hoạt điểm dừng có số hiệu được chỉ định                                                        |
| `list`               | Liệt kê mã nguồn, tiếp tục từ vị trí lần trước, mỗi lần liệt kê 10 dòng                             |
| `list [num]`         | Liệt kê mã nguồn lấy dòng `[num]` làm trung tâm                                                     |
| `list [func-name]`   | Liệt kê mã nguồn lấy hàm được chỉ định làm trung tâm                                                |
| `call [function]`    | Gọi hàm và in ra giá trị trả về                                                                     |

`break [num]` sẽ xuất ra số hiệu của điểm dừng; bạn cũng có thể dùng `break [func-name]` để đặt điểm dừng theo hàm;

Bạn cũng có thể dùng `break [num] [p]` khi đặt điểm dừng để đạt hiệu quả tương tự như `condition [id] [p]`.

### Lệnh khung ngăn xếp (stack frame)

| Lệnh        | Mô tả                                  |
| ----------- | -------------------------------------- |
| `info args` | Xem tham số của hàm                    |
| `backtrace` | Xem các cấp lời gọi hàm và tham số     |
| `frame`     | Chọn khung ngăn xếp                    |
| `up`        | Di chuyển lên một cấp khung ngăn xếp   |
| `down`      | Di chuyển xuống một cấp khung ngăn xếp |

### Lệnh biến

| Lệnh               | Mô tả                                                                                     |
| ------------------ | ----------------------------------------------------------------------------------------- |
| `print [p]`        | In giá trị của biểu thức `[p]`; thông qua biểu thức có thể sửa đổi giá trị của biến       |
| `display [p]`      | In giá trị của biểu thức `[p]` mỗi khi tạm dừng, nhưng không đi vào trong hàm             |
| `watch [var]`      | Theo dõi giá trị biến `[var]`; khi biến bị ghi, giá trị sẽ tự động được in ra và tạm dừng |
| `rwatch [var]`     | Theo dõi giá trị biến `[var]`; khi biến bị đọc, giá trị sẽ tự động được in ra             |
| `awatch [var]`     | Khi biến `[var]` bị đọc hoặc ghi, giá trị sẽ tự động được in ra và tạm dừng               |
| `set [assignment]` | Thực thi câu lệnh gán                                                                     |

Cả hai lệnh `display` và `print` đều hỗ trợ điều khiển định dạng đầu ra bằng cách thêm ngay sau lệnh dấu `/` và ký tự định dạng, ví dụ `print/display [var]` (in giá trị biến `[var]` theo hệ thập phân); các ký tự định dạng được hỗ trợ gồm:

| Ký tự định dạng | Định dạng tương ứng                         |
| --------------- | ------------------------------------------- |
| `d`             | Hiển thị biến theo định dạng thập phân      |
| `x`             | Hiển thị biến theo định dạng thập lục phân  |
| `a`             | Hiển thị biến theo định dạng thập lục phân  |
| `t`             | Hiển thị biến theo định dạng nhị phân       |
| `c`             | Hiển thị biến theo định dạng ký tự          |
| `f`             | Hiển thị biến theo định dạng dấu phẩy động  |
| `u`             | Hiển thị số nguyên không dấu theo thập phân |
| `o`             | Hiển thị biến theo định dạng bát phân       |

### Lệnh thông tin

| Lệnh               | Mô tả                                               |
| ------------------ | --------------------------------------------------- |
| `info breakpoints` | Liệt kê tất cả các điểm dừng                        |
| `info locals`      | Liệt kê các biến cục bộ của khung ngăn xếp hiện tại |
| `info args`        | Liệt kê các tham số hàm của khung ngăn xếp hiện tại |
| `info threads`     | Liệt kê tất cả các luồng                            |
| `info program`     | Hiển thị trạng thái hiện tại của chương trình       |
| `info registers`   | Hiển thị giá trị của các thanh ghi hiện tại         |
| `info frame`       | Hiển thị thông tin của khung ngăn xếp hiện tại      |

### Lệnh khác

| Lệnh                          | Mô tả                                                                    |
| ----------------------------- | ------------------------------------------------------------------------ |
| `enable pretty-printer`       | Kích hoạt pretty-printer, cho phép in các STL container theo dạng dễ đọc |
| `checkpoint`[^checkpoint]     | Tạo điểm kiểm tra (checkpoint), có thể quay lại điểm kiểm tra đó         |
| `restart [num]`[^checkpoint]  | Quay lại điểm kiểm tra thứ `[num]`                                       |
| `save breakpoints [filename]` | Lưu các điểm dừng vào tệp                                                |
| `source [filename]`           | Nạp tệp điểm dừng                                                        |

???+ tip "Mẹo"
    Phần lớn các lệnh gỡ lỗi của gdb có thể viết tắt bằng các chữ cái xác định duy nhất lệnh đó, ví dụ `breakpoint` viết tắt thành `b`, `step` viết tắt thành `s`, `info args` viết tắt thành `i ar`. Xem chi tiết qua lệnh `help`.

## Tài liệu tham khảo và chú thích

[^have-to-link-libm-in-gcc]: [Why do you have to link the math library in C?](https://stackoverflow.com/questions/1033898/why-do-you-have-to-link-the-math-library-in-c)

[^address-sanitizer]: <https://clang.llvm.org/docs/AddressSanitizer.html>

[^thread-sanitizer]: <https://clang.llvm.org/docs/ThreadSanitizer.html>

[^memory-sanitizer]: <https://clang.llvm.org/docs/MemorySanitizer.html>

[^ub-san]: <https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html>

[^gnu-make-built-in-rules]: [Catalogue of Built-In Rules](https://www.gnu.org/software/make/manual/html_node/Catalogue-of-Rules.html)

[^checkpoint]: Các lệnh liên quan đến checkpoint chỉ áp dụng cho nền tảng GNU/Linux. Xem chi tiết tại [Tài liệu chính thức của GDB](https://sourceware.org/gdb/current/onlinedocs/gdb#Checkpoint_002fRestart).
