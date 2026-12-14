author: StudyingFather, ayalhw, qinyihao, CoderOJ, mcendu, Libaray

Mặc dù giao diện đồ họa ngày càng làm được nhiều việc hơn, nhưng vẫn có rất nhiều thao tác nâng cao cần phải sử dụng dòng lệnh để giải quyết.

Trang này sẽ giới thiệu ngắn gọn một số cách sử dụng dòng lệnh.

## Cơ bản

Windows có sẵn hai giao diện dòng lệnh. «Command Prompt» (`cmd`) là giao diện cũ hơn, chức năng cũng tương đối đơn giản. PowerShell là giao diện dòng lệnh mới hơn, tích hợp sẵn nhiều tính năng phong phú nhưng tương đối cồng kềnh. Cả hai giao diện đều có thể tìm thấy trong Start Menu.

Các hệ thống tương tự Unix (bao gồm macOS và Linux, sau đây gọi là Unix) được chia thành hai trường hợp: có giao diện đồ họa và không có giao diện đồ họa. Nếu hệ thống có giao diện đồ họa (như sử dụng macOS hoặc cài đặt GNOME, KDE trên Linux), dòng lệnh thường có thể mở thông qua chương trình tên là «Terminal» (hoặc Console). Hệ thống không có giao diện đồ họa sẽ tự động vào dòng lệnh sau khi khởi động xong.

Dòng lệnh trên Windows trông như thế này:

```doscon
C:\Users\chtholly>
```

Các lệnh nhập trên dòng lệnh sẽ hiển thị sau dấu `>`.

```doscon
C:\Users\chtholly>echo "Hello World!"
```

Dòng lệnh trên Unix trông như thế này (lấy Debian/Ubuntu làm ví dụ, dòng lệnh trên các hệ thống khác nhìn chung tương tự):

```console
chtholly@seniorious:~$
```

Các lệnh nhập trên dòng lệnh sẽ hiển thị sau dấu `$`.

```console
chtholly@seniorious:~$ echo "Hello World!"
```

Nếu đăng nhập dòng lệnh trên Unix bằng `root`, dấu `$` sẽ được thay thế bằng `#`:

```console
root@seniorious:~# apt-get install gcc
```

Trước dấu `>`, `$` hoặc `#` của dòng lệnh sẽ hiển thị một đường dẫn, đó là thư mục làm việc (working directory), hay thư mục hiện tại. Trên Unix, thư mục hiện tại đôi khi hiển thị dưới dạng như `~/folder`, trong đó `~` ở đầu chính là thư mục chính (home directory) của người dùng đang đăng nhập. Vị trí thư mục chính của người dùng `chtholly` trên các hệ thống khác nhau là khác nhau; trên Linux, thư mục chính nằm tại `/home/chtholly`, còn trên macOS, thư mục chính nằm tại `/Users/chtholly`.

## Cú pháp và các lệnh thường dùng[^1]

### Liên quan đến hệ thống tệp

Trước tiên xin giới thiệu hai cách mô tả vị trí trong hệ thống tệp: đường dẫn tương đối và đường dẫn tuyệt đối.

-   Đường dẫn tương đối: Dùng quan hệ vị trí so với đường dẫn hiện tại để mô tả vị trí. Ví dụ đường dẫn hiện tại là `~/folder`, thì `./a.cpp` thực chất chỉ tệp `~/folder/a.cpp`. **Khi đường dẫn hiện tại thay đổi, vị trí mà đường dẫn tương đối mô tả cũng có thể thay đổi theo**.

-   Đường dẫn tuyệt đối: Dùng đường dẫn đầy đủ để mô tả vị trí. Ví dụ `~/folder/a.cpp` là một ví dụ về đường dẫn tuyệt đối. **Vị trí mà đường dẫn tuyệt đối mô tả không thay đổi khi đường dẫn hiện tại thay đổi**.

    Windows/Unix dùng `.` để đại diện cho thư mục hiện tại, `..` để đại diện cho thư mục cha của thư mục hiện tại. Đặc biệt, trên Unix, dùng `~` để biểu thị thư mục chính của người dùng (lưu ý `~` được shell mở rộng, nên ở những nơi khác có thể không dùng được).

Trên Unix, sử dụng lệnh `pwd` có thể in ra thư mục hiện tại (trong Windows PowerShell cũng có lệnh này, nhưng trong Windows Command Prompt không có lệnh này, xem chi tiết ở lưu ý bên dưới). Trong Windows/Unix, lệnh `cd <thư mục>` đều có thể chuyển đổi thư mục hiện tại. Ví dụ, `cd folder` sẽ chuyển vào thư mục con `folder` của thư mục hiện tại; `cd ..` sẽ chuyển lên thư mục cha của thư mục hiện tại.

???+ note "Lưu ý đặc biệt đối với Windows Command Prompt"
    Trong Windows Command Prompt không có lệnh `pwd`, nhưng có thể dùng lệnh `cd` không có tham số nào để thay thế gần đúng.
    
    Đồng thời cần lưu ý, khi dùng lệnh `cd` để chuyển thư mục trong Windows Command Prompt, nếu **ký tự ổ đĩa của thư mục chuyển đến khác với ký tự ổ đĩa của thư mục hiện tại**, thì thư mục hiện tại sẽ không thay đổi. Bạn có thể gõ thêm ký tự ổ đĩa của đường dẫn cần chuyển đến, hoặc sử dụng lệnh `cd /d <thư mục>` để chuyển đổi đồng thời cả ổ đĩa. Giao diện dòng lệnh tương ứng với hai cách như sau:
    
    ```doscon
    C:\Users\Libaray>cd D:\Codes
    C:\Users\Libaray>D:
    D:\Codes>
    ```
    
    ```doscon
    C:\Users\Libaray>cd /d D:\Codes
    D:\Codes>
    ```

Trên Windows, dùng lệnh `dir` có thể liệt kê danh sách tệp trong thư mục hiện tại. Trên Unix, lệnh liệt kê danh sách tệp là `ls`. Đặc biệt, trên PowerShell, có thể sử dụng lệnh `ls` giống như trên Unix.

Trên Windows, dùng lệnh `md <thư mục>` hoặc `mkdir <thư mục>` để tạo một thư mục mới, dùng lệnh `rd <thư mục>` hoặc `rmdir <thư mục>` để xóa một thư mục. Trên Unix, hai lệnh này tương ứng là `mkdir` và `rmdir`. Lưu ý, **trước khi dùng `rd` hoặc `rmdir` để xóa thư mục, thư mục đó phải trống**. Nếu muốn xóa thư mục không trống (và toàn bộ tệp bên trong thư mục đó), trên Unix có thể thực thi lệnh `rm -r <thư mục>`, trên Windows có thể thực thi lệnh `rd /s <thư mục>`.

### Cơ chế chuyển hướng (Redirection)

> Tôi đã biên dịch một chương trình, nó đọc dữ liệu từ đầu vào chuẩn (stdin) và xuất ra đầu ra chuẩn (stdout). Tuy nhiên tệp đầu vào và tệp đầu ra đều rất lớn, lúc này có cách nào chuyển hướng đầu vào tới tệp đầu vào chỉ định và chuyển hướng đầu ra tới tệp đầu ra chỉ định không?

Sử dụng lệnh sau là có thể thực hiện được.

```console
$ command < input > output
```

Ví dụ, lệnh `./prog < 1.in > 1.out` cho phép chương trình `prog` đọc dữ liệu từ `1.in` trong thư mục hiện tại, và ghi đè kết quả đầu ra của chương trình vào `1.out`.

???+ warning "Warning"
    Nội dung ban đầu của `1.out` sẽ bị ghi đè; nếu muốn ghi nối tiếp vào cuối tệp đầu ra ban đầu, hãy dùng `>>`, tức là chuyển hướng đầu ra theo cách `./prog >> 1.out`.

Lưu ý, PowerShell chỉ hỗ trợ chuyển hướng đầu ra, không hỗ trợ chuyển hướng đầu vào.

Thực tế, hầu hết các hệ thống OJ đều sử dụng cơ chế chuyển hướng như vậy. Chương trình thí sinh nộp sử dụng đầu vào/đầu ra chuẩn; thông qua cơ chế chuyển hướng, chương trình của thí sinh có thể đọc dữ liệu từ tệp đầu vào cho trước, xuất ra tệp đầu ra chỉ định, rồi so sánh tệp để chấm bài.

### Thực thi chương trình

Đối với một chương trình thực thi hoặc tập lệnh batch, chỉ cần nhập trực tiếp tên tệp của nó trong dòng lệnh là có thể thực thi.

Tất nhiên, khi thực thi một tệp, dòng lệnh sẽ không tìm hết tất cả các tệp trong mọi thư mục. Biến môi trường `PATH` mô tả phạm vi đường dẫn tìm kiếm của dòng lệnh, dòng lệnh sẽ tìm tệp mục tiêu trong các đường dẫn thuộc `PATH`.

Đối với hệ thống Windows, **thư mục hiện tại cũng nằm trong phạm vi tìm kiếm mặc định của dòng lệnh**. Ví dụ trên hệ thống Windows, nhập lệnh `hello` là có thể thực thi tệp `hello.exe` trong thư mục hiện tại. Nhưng PowerShell mặc định không tìm tệp thực thi từ thư mục hiện tại (giống với Unix), do đó cần dùng đường dẫn tương đối hoặc đường dẫn tuyệt đối để gọi tệp thực thi trong thư mục hiện tại, ví dụ `.\hello.exe`, nếu không bạn sẽ thấy báo lỗi sau:

```ps1con
PS> hello
hello: The term 'hello' is not recognized as a name of a cmdlet,
function, script file, or executable program.
Check the spelling of the name, or if a path was included, verify that
the path is correct and try again.

Suggestion [3,General]: The command hello was not found, but does exist
in the current location. PowerShell does not load commands from the
current location by default. If you trust this command, instead type:
".\hello". See "get-help about_Command_Precedence" for more details.
```

Trong hệ thống Unix, **thư mục hiện tại không nằm trong phạm vi tìm kiếm mặc định của dòng lệnh**, nên lệnh để thực thi chương trình `hello` trong thư mục hiện tại trở thành `./hello`:

```console
$ hello
hello: command not found
$ ./hello
Hello World!
```

### Tổng kết

Các cách dùng giới thiệu ở trên chỉ là một phần nhỏ trong các lệnh dòng lệnh, vẫn còn rất nhiều lệnh chưa được đề cập. Nhập lệnh trợ giúp `help` trong dòng lệnh có thể tra cứu tất cả các lệnh cơ bản cũng như công dụng của chúng.

Dưới đây là bảng đối chiếu các lệnh giữa hệ thống Windows và hệ thống Unix để tham khảo.

| Phân loại         | Hệ thống Windows | Hệ thống Unix |
| ----------------- | ---------------- | ------------- |
| Liệt kê tệp       | `dir`            | `ls`          |
| Chuyển thư mục    | `cd`             | `cd`          |
| Tạo thư mục       | `md`             | `mkdir`       |
| Xóa thư mục       | `rd`             | `rmdir`       |
| So sánh tệp       | `fc`             | `diff`        |
| Sao chép tệp      | `copy`           | `cp`          |
| Di chuyển tệp     | `move`           | `mv`          |
| Đổi tên tệp       | `ren`            | `mv`          |
| Xóa tệp           | `del`            | `rm`          |

## Biên dịch / Gỡ lỗi bằng dòng lệnh

Xem thêm: [Biên dịch và gỡ lỗi bằng dòng lệnh](compile-debug.md).

## Mẹo sử dụng dòng lệnh

### Tự động hoàn thành (Auto-completion)

Tự động hoàn thành là một trong những tính năng cơ bản do Shell cung cấp, chủ yếu dùng để giảm lượng phím phải gõ và xác suất gõ nhầm (typo) khi sử dụng dòng lệnh.

Thông thường, phím tắt để sử dụng tự động hoàn thành là <kbd>Tab</kbd>, sau khi nhấn Shell sẽ tự động điền thông tin dựa trên các ký tự đã nhập.

Các Shell khác nhau cung cấp khả năng tự động hoàn thành không hoàn toàn giống nhau.

Dưới đây là khả năng tự động hoàn thành của các Shell phổ biến[^autocomplete]:

| Shell                                    | Khả năng hoàn thành (phạm vi hoàn thành)                                                                                                                            |
| ---------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| cmd (bảng điều khiển truyền thống Windows) | Đường dẫn tệp                                                                                                                                                         |
| PowerShell                               | Đường dẫn tệp, tên lệnh trong PATH, tên lệnh nội tại, tên hàm, tham số lệnh; hỗ trợ khớp mờ (fuzzy matching), tự động sửa lỗi                                         |
| Bash                                     | Đường dẫn tệp, tên lệnh trong PATH, tên lệnh nội tại, tên hàm, tham số lệnh                                                                                           |
| Zsh                                      | Đường dẫn tệp, tên lệnh trong PATH, tên lệnh nội tại, tên hàm, tham số lệnh; hỗ trợ khớp mờ, tự động sửa lỗi và gợi ý                                                 |
| Fish                                     | Đường dẫn tệp, tên lệnh trong PATH, tên lệnh nội tại, tên hàm, tham số lệnh; hỗ trợ khớp mờ, hiển thị chức năng tham số khi hoàn thành, tự động sửa lỗi và gợi ý |

???+ note "Note"
    Một số tính năng của PowerShell yêu cầu nạp PSReadline Module hoặc chạy trong PowerShell ISE.  
    Tính năng hoàn thành của Bash thường cần một gói tên là `bash-completions` để có đầy đủ chức năng; tệp hoàn thành của một số phần mềm được gói phần mềm đi kèm cung cấp sẵn.  
    Tính năng hoàn thành đầy đủ của Zsh cần kết hợp với các tệp do người dùng định nghĩa sẵn (thường được cài đặt kèm gói Zsh hoặc gói phần mềm tương ứng).  
    Fish ở cấu hình mặc định đã cung cấp tính năng hoàn thành tốt và đầy đủ, nhưng vẫn có một số phần mềm chưa được hỗ trợ chính thức sẽ tự cung cấp tệp hoàn thành riêng.

### Tài liệu trợ giúp

Nói chung, các chương trình dòng lệnh đều đi kèm «trợ giúp» (help): trên Windows thường dùng `command /?` hoặc `command -?` để xem, trên các hệ thống tương tự Unix (ví dụ Linux) thường dùng `command --help` hoặc `command -h` để xem (nhưng «trợ giúp» trên BSD thường quá sơ sài nên khó sử dụng).

Ngoài ra, trên các hệ thống tương tự Unix, còn có «sổ tay hướng dẫn» (manual) có thể xem qua `man command`, thường chi tiết hơn nhiều so với «trợ giúp».

### built-in time và GNU time

Khi đo thời gian chạy của chương trình, chúng ta thường có thể sử dụng lệnh `time`.

Tuy nhiên lệnh này thực chất có hai lệnh tương ứng trong hệ thống: một là lệnh tích hợp sẵn (built-in) của một số Shell (ví dụ Bash), một là GNU time (là một phần mềm riêng biệt). Giữa hai lệnh này tồn tại một số khác biệt.

Thông thường trong Bash, việc gọi trực tiếp `time` sẽ gọi phiên bản tích hợp sẵn của Bash; chúng ta có thể dùng biến môi trường `TIMEFORMAT` để điều khiển định dạng đầu ra của nó, ví dụ đặt thành `%3lR` để xuất thời gian chạy thực tế với độ chính xác 3 chữ số thập phân, đặt thành `%3lU` để xuất thời gian chạy trong không gian người dùng (user space) với độ chính xác 3 chữ số thập phân.[^bash-time-format]

Nếu muốn gọi phiên bản GNU time, cần dùng `\time` hoặc `/usr/bin/time` để gọi, nhưng định dạng đầu ra của nó không dễ đọc; chúng ta có thể thêm tham số `-p` (tức là `\time -p`) để nhận được đầu ra dễ đọc hơn.

## Ống dẫn (Pipe)

Giả sử hiện tại chúng ta có hai chương trình A và B, đều dùng đầu vào/đầu ra chuẩn, làm thế nào để chuyển hướng đầu ra của A sang đầu vào của B?

Chúng ta có thể dùng cách chuyển hướng đã nêu ở trên: chuyển hướng đầu ra của A vào một tệp tạm trước, rồi chuyển hướng đầu vào của B từ tệp tạm đó.

Nhưng cách này rất kém hiệu quả: không chỉ cần tạo tệp mới, thao tác IO đĩa cũng có thể trở thành nút thắt cổ chai, hơn nữa hai chương trình không thể chạy đồng thời, bắt buộc phải đợi A chạy xong mới bắt đầu chạy B. Có cách nào tốt hơn không?

Có, đó chính là **ống dẫn (pipe)**, cách sử dụng cũng rất đơn giản, chỉ cần thao tác như sau:

```console
$ A | B
```

Lệnh này sẽ tạo một ống dẫn trong bộ nhớ, sau đó khởi chạy đồng thời cả hai chương trình. Mỗi lần chương trình A xuất dữ liệu, đầu ra sẽ được chuyển hướng vào ống dẫn này, mà bản thân ống dẫn này không lưu trữ dữ liệu (thực ra có một bộ đệm rất nhỏ). Trước khi B đọc, thao tác xuất của A sẽ bị chặn (block); đợi đến khi B đọc dữ liệu vào rồi, thao tác xuất của A mới có thể tiếp tục. Như vậy đã giải quyết được vấn đề nêu trên: không có thao tác IO đĩa, hai chương trình chạy đồng thời, và cũng không tiêu tốn nhiều bộ nhớ phụ để lưu kết quả trung gian.

### Ống dẫn có tên (Named Pipe)

Đôi khi chúng ta không chỉ muốn chuyển hướng đầu ra của một chương trình sang đầu vào của chương trình khác. Ví dụ khi làm bài tập tương tác (interactive) qua IO, thường cần chuyển hướng đầu ra của A sang đầu vào của B, và đầu ra của B sang đầu vào của A; lúc này ống dẫn thông thường nêu trên sẽ bất lực. Còn chuyển hướng ra tệp thì lại không thể cho hai chương trình chạy đồng thời. Điều này đòi hỏi một ống dẫn trông giống như một tệp — ống dẫn có tên (named pipe).

Trên hệ thống Unix, có thể dùng lệnh sau để tạo ống dẫn có tên (lấy tên `my_pipe` làm ví dụ):

```console
$ mkfifo my_pipe
```

Lúc này dùng lệnh `ls` để liệt kê các tệp trong thư mục hiện tại, sẽ thấy xuất hiện thêm một tệp `my_pipe|`. Như vậy đã tạo xong một ống dẫn có tên, dấu `|` sau tên tệp biểu thị đây là một tệp ống dẫn. Sau đó có thể đọc ghi vào ống dẫn này giống như chuyển hướng tệp.

Sử dụng ống dẫn có tên, chúng ta có thể cho hai chương trình tương tác với nhau như sau:

```console
$ mkfifo input output
$ ./checker > input < output # Ở đây nhất định phải viết > input ở phía trước, nếu không shell sẽ mở ống dẫn output trước, mà ống dẫn này hiện chưa có dữ liệu, sẽ làm tắc nghẽn quá trình chạy của checker.
$ ./my_code < input > output
```

Sau khi dùng xong, có thể xóa ống dẫn có tên bằng lệnh `rm` giống như tệp thông thường.

## Tài liệu tham khảo và chú thích

[^1]: Lưu Nhữ Giai, *Thuật toán Thi đấu Nhập môn Kinh điển (Ấn bản thứ 2)*, Phụ lục A: Môi trường và phương pháp phát triển

[^autocomplete]: [Comparison\_of\_command\_shells#Interactive\_features](https://en.wikipedia.org/wiki/Comparison_of_command_shells#Interactive_features)

[^bash-time-format]: <https://unix.stackexchange.com/a/70655>
