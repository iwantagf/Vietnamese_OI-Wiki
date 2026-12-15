author: Enter-tainer, ouuan, Xeonacid, Ir1d, partychicken, ChungZH, LuoshuiTianyi, Kewth, s0cks5, Doveqise, StudyingFather, SukkaW, SodaCris, SkyeYoung, 383494, danielqfmai, yui-ng

Vim - Trình soạn thảo văn bản có mặt ở khắp mọi nơi.

## Giới thiệu

Vim là một trình soạn thảo văn bản được phát triển từ vi. Với các tính năng hỗ trợ lập trình vô cùng phong phú như tự động hoàn thành mã nguồn, biên dịch và nhảy đến lỗi, Vim được sử dụng rộng rãi trong cộng đồng lập trình viên.

## Cài đặt

Các hệ thống Linux thường được cài sẵn Vim; mở terminal và nhập `vim` để khởi chạy, nhập `vim filename` để mở trực tiếp tệp, hoặc cũng có thể vào Vim rồi gõ `:e filename` để mở.

Nếu cần cài đặt thủ công, [trang web chính thức](https://www.vim.org/) của Vim có cung cấp [tài liệu hướng dẫn tải xuống](https://www.vim.org/download.php), bạn chỉ cần biên dịch và cài đặt theo nhu cầu.

## Các chế độ và phím tắt thường dùng của Vim

Các thao tác cơ bản của Vim được trình bày trong phần hướng dẫn tích hợp sẵn của Vim. Mở terminal và nhập `vimtutor` để vào phần hướng dẫn.

Những thao tác này thường mất khoảng 20–30 phút để làm quen sơ bộ.

### Chế độ lệnh (Command Mode)

Đây là chế độ mặc định sau khi vào Vim.

Ở trạng thái này, các thao tác gõ phím sẽ được Vim hiểu là lệnh chứ không phải nhập ký tự; ví dụ khi ta nhấn <kbd>i</kbd>, nó sẽ không nhập ký tự mà <kbd>i</kbd> được xem như một lệnh.

Các phím điều hướng của Vim là <kbd>↑</kbd>, <kbd>↓</kbd>, <kbd>←</kbd>, <kbd>→</kbd>, hoặc <kbd>h</kbd>, <kbd>j</kbd>, <kbd>k</kbd>, <kbd>l</kbd>.

```text
        ↑(k)
        ^
(h)← <     > →(l)
        v
        ↓(j)
```

Dưới đây là các lệnh thường dùng trong chế độ lệnh:

-   `i` chuyển sang chế độ chèn, bắt đầu nhập văn bản tại **vị trí hiện tại của con trỏ**. Nhấn phím <kbd>Esc</kbd> để quay lại chế độ thường.
-   `r` thay thế ký tự dưới con trỏ; sau khi nhấn phím này thì nhấn phím khác để thay thế, nhấn phím <kbd>Esc</kbd> để hủy.
-   `R` chuyển sang chế độ thay thế, bắt đầu thay thế văn bản phía sau từ vị trí hiện tại của con trỏ. Nhấn phím <kbd>Esc</kbd> để quay lại chế độ thường.
-   `x` dùng để xóa một ký tự dưới con trỏ.
-   `:` chuyển sang chế độ dòng lệnh (Last Line Mode) để nhập lệnh ở dòng cuối cùng.
-   `a` chuyển sang chế độ chèn, bắt đầu nhập văn bản ở **sau con trỏ**.
-   `o` chuyển sang chế độ chèn, chèn một dòng mới ở bên dưới con trỏ.
-   `O` chuyển sang chế độ chèn, chèn một dòng mới ở bên trên con trỏ.
-   `p` dán nội dung trong bảng nhớ tạm (clipboard) xuống bên dưới con trỏ; `P` dán nội dung trong bảng nhớ tạm lên bên trên con trỏ.
-   `dd` xóa toàn bộ dòng hiện tại nơi con trỏ đang đứng.
-   Lệnh `d` cũng dùng để xóa, thường kết hợp với các lệnh di chuyển, hoặc cũng có thể dùng trong chế độ trực quan.
-   Lệnh `c` dùng để sửa đổi; `cX` nhìn chung tương đương với `dX` rồi nhấn `i` để vào chế độ chèn. Tuy nhiên `cw`/`cW` là ngoại lệ, tương đương với `ce`/`cE`, chỉ sửa đến hết từ, không xóa khoảng trắng sau từ như `dw`.
-   `u` hoàn tác thay đổi văn bản gần nhất.
-   Lệnh `y` có thể sao chép vùng được chọn. Cần nhấn `v` để vào chế độ trực quan rồi thao tác.
-   `yy` sao chép dòng hiện tại.
-   `Ctrl + r` làm lại (redo) thao tác vừa hoàn tác.
-   `:w` lưu tệp, thường kết hợp với `q` để lưu và thoát.
-   `:q` thoát Vim.
-   `:q!` buộc thoát Vim mà không lưu thay đổi.

??? info "Về bảng nhớ tạm (Clipboard)"
    Bảng nhớ tạm trong Vim nguyên bản bị cô lập với bên ngoài; có thể nhấn <kbd>Ctrl</kbd>+<kbd>V</kbd> (trên hệ thống giống Unix là <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>V</kbd>) trong chế độ chèn/thay thế để dán nội dung từ bên ngoài.

Các lệnh di chuyển (nhấn riêng lẻ để di chuyển, có thể kết hợp với các lệnh `c`, `d`, `y`):

-   `w` đầu từ tiếp theo
-   `e` cuối từ hiện tại hoặc cuối từ tiếp theo
-   `b` đầu từ hiện tại hoặc đầu từ trước đó
-   `0` đầu dòng
-   `$` cuối dòng
-   `gg` dòng đầu tiên của tệp
-   `G` dòng cuối cùng

Ví dụ trong tình huống sau:

```cpp
int a = 1 << 32;
```

Tìm đến dòng này, nhấn `0` để nhảy về đầu dòng, nhấn `cw` để sửa từ, nhập `long long`, nhấn <kbd>Esc</kbd> là hoàn tất chỉnh sửa.

Một số lệnh khác:

-   Lệnh `=` có thể áp dụng thụt lề tự động theo định dạng mặc định cho các dòng được chọn.
-   `==` tự động thụt lề dòng hiện tại.
-   Lệnh `.` có thể lặp lại lệnh vừa thực hiện trước đó. (Xem phần 「Kiến thức nâng cao」)

Ở chế độ lệnh, nhấn <kbd>/</kbd>, phía dưới sẽ xuất hiện ô tìm kiếm; nhập string cần tìm rồi nhấn Enter để xem kết quả tìm kiếm. Nếu có nhiều kết quả, nhấn <kbd>n</kbd> để nhảy đến kết quả tiếp theo; nhấn <kbd>N</kbd> để nhảy về kết quả trước đó.

Ở chế độ lệnh, nhấn <kbd>\*</kbd> có thể tìm kiếm từ đang nằm dưới con trỏ hiện tại.

Nhập một số `n` trước khi nhập một lệnh nào đó thì lệnh sẽ được lặp lại `n` lần.

### Chế độ chèn (Insert Mode)

Trong chế độ lệnh, nhấn <kbd>i</kbd> để vào chế độ chèn, nhấn phím <kbd>Esc</kbd> để quay lại chế độ lệnh.

Trong chế độ chèn, có thể sử dụng các phím sau:

-   Các phím ký tự và tổ hợp với <kbd>Shift</kbd> để nhập ký tự
-   <kbd>ENTER</kbd>, phím Enter, xuống dòng
-   <kbd>BACK SPACE</kbd>, phím lùi, xóa một ký tự trước con trỏ
-   <kbd>DEL</kbd>, phím xóa, xóa một ký tự sau con trỏ
-   Các phím mũi tên để di chuyển con trỏ trong văn bản
-   <kbd>HOME/END</kbd>, di chuyển con trỏ về đầu dòng/cuối dòng
-   <kbd>Page Up/Page Down</kbd>, cuộn lên/xuống một trang
-   <kbd>Insert</kbd>, chuyển đổi con trỏ giữa chế độ chèn/thay thế, con trỏ sẽ biến thành vạch đứng/gạch dưới
-   <kbd>ESC</kbd>, thoát chế độ chèn, chuyển sang chế độ lệnh

Trong chế độ chèn, nhấn <kbd>Ctrl</kbd>+<kbd>o</kbd> để vào 「chế độ Chèn - Lệnh」, sau khi thực hiện xong một thao tác sẽ tự động quay lại chế độ chèn.

### Chế độ dòng lệnh (Last Line Mode)

Trong chế độ lệnh, nhấn <kbd>:</kbd> để vào chế độ dòng lệnh.

Chế độ dòng lệnh cho phép nhập các lệnh gồm một hoặc nhiều ký tự, số lượng lệnh khả dụng rất nhiều.

Trong chế độ dòng lệnh, các lệnh cơ bản gồm có:

-   `:help`/`:h` xem tài liệu trợ giúp trực tuyến của Vim bằng tiếng Anh.
-   `:e` mở tệp, nhập tên tệp chưa tồn tại để tạo tệp mới
-   `:split` mở một khung chia màn hình ở phía dưới để mở tệp
-   `:vsplit` mở một khung chia màn hình ở bên trái để mở tệp
-   `:w` lưu tệp.
-   `:q` thoát Vim.
-   `:wq` lưu tệp và thoát Vim.
-   `:q!` buộc thoát Vim, không lưu thay đổi.
-   `:read src` đọc nội dung chỉ định vào bên dưới con trỏ, có thể là một tệp hoặc đầu ra của lệnh `!command`.
-   Lệnh `:s` dùng để thay thế.

```vim
" Thay thế chuỗi str1 khớp đầu tiên trên dòng hiện tại thành str2
:s/str1/str2/
" Thay thế tất cả str1 trên dòng hiện tại thành str2
:s/str1/str2/g
" Thay thế tất cả str1 trên dòng hiện tại thành str2, hỏi trước khi thay thế
:s/str1/str2/gc
" Từ dòng x1 đến dòng x2, thay thế str1 khớp đầu tiên trên mỗi dòng thành str2
:x1,x2 s/str1/str2/
" Thay thế tất cả str1 từ dòng x1 đến dòng x2 thành str2
:x1,x2 s/str1/str2/g
" Thay thế tất cả str1 từ dòng x1 đến dòng x2 thành str2, hỏi trước khi thay thế
:x1,x2 s/str1/str2/gc
" Thay thế str1 khớp đầu tiên trên tất cả các dòng thành str2
:%s/str1/str2/
" Thay thế tất cả str1 trong toàn bộ tệp thành str2
:%s/str1/str2/g
" Thay thế tất cả str1 trong toàn bộ tệp thành str2, hỏi trước khi thay thế
:%s/str1/str2/gc
```

Nếu lệnh có dạng `:!command`, lệnh đó sẽ được thực thi trong terminal bash.

Nhấn phím <kbd>Esc</kbd> để thoát chế độ dòng lệnh.

### Chế độ trực quan (Visual mode)

Nhấn `v` để vào chế độ trực quan, thường dùng để chọn vùng văn bản. Nhấn `V` (`Shift+v`) để vào chế độ trực quan theo dòng, dùng để chọn các dòng.

Nhấn <kbd>Ctrl</kbd>+<kbd>v</kbd> hoặc <kbd>Ctrl</kbd>+<kbd>q</kbd> để vào chế độ trực quan theo khối (visual block).

Sau khi vào chế độ trực quan theo khối, nhấn <kbd>I</kbd> hoặc <kbd>A</kbd> để vào chế độ chèn (tương ứng với `i` và `a`); sau khi thoát chế độ chèn, các thay đổi thực hiện trên dòng hiện tại sẽ được áp dụng vào cùng vị trí trên mỗi dòng đã chọn. Thường dùng để thêm chú thích hàng loạt.

Sau khi chọn xong, nhập `y` hoặc `d` cũng có thể thực hiện lệnh tương ứng.

Ba chế độ trực quan này có thể chuyển đổi qua lại cho nhau bằng phím bấm.

## Phím tắt của Vim

Có thể tham khảo [Sơ đồ phím tắt Vim đầy đủ nhất từ trước đến nay — Từ cơ bản đến nâng cao](https://cenalulu.github.io/linux/all-vim-cheatsheat/)

## Kiến thức nâng cao

### Lệnh `.`

Người dùng Vim khó tránh khỏi việc ngại các thao tác chỉnh sửa văn bản lặp đi lặp lại, vì Vim chắc chắn tốn thêm hai lần nhấn phím so với các trình soạn thảo khác — <kbd>Esc</kbd> và <kbd>i</kbd>. Tuy nhiên, Vim thực ra có cung cấp lệnh lặp lại `.`, rất phù hợp cho các thao tác thêm, sửa, xóa văn bản lặp đi lặp lại.

Lệnh `.` có thể lặp lại lệnh đã thực hiện lần trước. Nhưng 「lệnh」 ở đây không chỉ giới hạn ở một lệnh đơn lẻ, mà còn có thể là tổ hợp `số + lệnh`; chuỗi `vào chế độ chèn + nhập văn bản + Esc` cũng là một dạng lệnh. Vì vậy, sử dụng lệnh `.` hợp lý mới đạt được hiệu suất cao nhất.

Ví dụ, mỗi dòng trong đoạn mã sau đều bị thiếu dấu chấm phẩy ở cuối:

```text
int a, b
cin >> a >> b
cout << a + b
return 0
```

Kết hợp `.` với lệnh `A` (di chuyển đến cuối dòng và chèn), ta có thể bổ sung dấu chấm phẩy ở cuối dòng một cách rất hiệu quả.

```vim
A;<Esc>
" Lặp lại lệnh ở dòng dưới
j.
```

Một ví dụ khác, trong đoạn mã dưới đây, tên mảng ở năm câu lệnh gán phía sau đều bị viết sai:

```cpp
int check() {
  book[1] = 1, book[2] = 1, book[3] = 1, bok[1] = 1, bok[2] = 1, bok[3] = 1,
  bok[4] = 1, bok[5] = 1;
  return 0;
}
```

Sửa từng cái một thì quá phiền phức, còn lệnh `s` ở chế độ dòng lệnh lại sửa hết toàn bộ.

Cách sửa thứ nhất là kết hợp với lệnh `s` trong chế độ thường (xóa ký tự tại con trỏ và vào chế độ chèn). Di chuyển đến chữ cái đầu tiên của tên mảng bị sai đầu tiên, nhấn `3s`/`cw`, nhập tên mảng đúng rồi thoát ra. Sau đó di chuyển con trỏ lần lượt qua các chỗ còn lại và dùng lệnh `.`.

Cách sửa thứ hai tiết kiệm thời gian hơn là tận dụng chế độ tìm kiếm. Gõ `/bok`, sau đó nhấn Enter, dùng phím `n` để đến chữ cái đầu tiên của tên mảng sai đầu tiên, gõ `3s tên_mảng_mới <Esc>`, cuối cùng lặp lại `n.`.

Cách sửa thứ ba là lệnh tìm kiếm đơn giản `f`. Trong chế độ thường trên một dòng, `f + một ký tự` sẽ tìm kiếm ký tự đó trong dòng và đưa con trỏ đến vị trí ký tự; nhấn `;` để tìm ký tự tiếp theo, `,` để tìm ký tự trước đó. Vì vậy với đoạn mã trên, chỉ cần gõ `fb;;;` rồi vào chế độ chèn để sửa, sau đó cứ `;.` là được. Cách sửa này phù hợp khi chỉ cần di chuyển trong cùng một dòng.

### Macro

Tính năng macro của Vim có thể lặp lại một chuỗi lệnh dài tùy ý.

Trước khi dùng macro cần phải 「ghi lại」 (record), tức là ghi lại một chuỗi thao tác phím rồi phát lại để lặp lại thao tác. Cách ghi rất đơn giản: trong chế độ thường, gõ `q` để bắt đầu ghi. Bước tiếp theo, chỉ định một phím lệnh để lưu và chạy macro vừa ghi bằng cách nhấn một trong 26 chữ cái bất kỳ. Lúc này góc dưới bên trái sẽ hiển thị `recording @<chữ cái vừa chọn>`. Sau đó bạn có thể bắt đầu ghi các lệnh. Tương tự, ở chế độ thường nhấn `q` để dừng ghi.

Cách sử dụng: nhấn `:` để vào chế độ dòng lệnh (hoặc trực tiếp trong chế độ thường), gõ `@<chữ cái đã chọn để ghi>`, khi đó các lệnh đã ghi trước đó sẽ được gọi lại.

Kết hợp `.` và macro, tức là ghi macro → gọi macro → lặp lại bằng `.` → `số + .`, có thể đạt hiệu suất rất cao.

### Lệnh `normal`

Lệnh này liên quan đến chế độ thường, có tác dụng lặp lại lệnh trên các dòng được chỉ định.

Nhấn `:` để vào chế độ dòng lệnh, nhập lệnh sau:

```vim
:a,b normal command
```

Hoặc:

```vim
:a,b norm command
```

Ý nghĩa của lệnh trên là thực hiện lệnh `command` ở chế độ thường đối với các dòng từ `a` đến `b`.

Do lệnh `normal` có thể được lặp lại bằng lệnh `.` và rất dễ hiểu, tần suất sử dụng của nó thậm chí còn cao hơn cả macro.

### Số + `.` + Macro + normal

Ba lệnh trên có thể kết hợp với nhau. Ví dụ:

> Tôi tải về một cuốn sách, tôi cần biến mỗi chương của nó thành 「tiêu đề」 để tiện chuyển đổi sang định dạng như mobi hoặc tiện tạo mục lục TOC để nhảy trang, làm thế nào bây giờ?

Dưới đây là quy trình xử lý bằng Vim:

1.  Nhấn <kbd>/</kbd> để mở ô tìm kiếm, nhập biểu thức chính quy để tìm kiếm;
2.  Dùng lệnh `q` để bắt đầu ghi macro;
3.  Gõ lệnh `I#`, sau đó nhấn <kbd>ESC</kbd>;
4.  Dùng lệnh `q` để kết thúc ghi macro;
5.  Gõ `normal n@<chữ_cái>` để chuyển đến vị trí tiếp theo và lặp lại thao tác trên;
6.  Gõ `số + .` để lặp lại nhiều lần.

## Liên kết ngoài

-   [Trang chủ Vim](https://www.vim.org/)
-   [Cấu hình do tác giả gốc cung cấp](https://github.com/LuoshuiTianyi/Vim-for-OIWiki)
-   [Gỡ lỗi trong Vim: Nhập môn termdebug](https://fzheng.me/2018/05/28/termdebug/)
-   [Vim scripting cheatsheet](https://devhints.io/vimscript)
-   [Learn Vimscript the Hard Way](https://learnvimscriptthehardway.stevelosh.com)
-   [Linux vi/vim | Runoob Tutorial](https://www.runoob.com/linux/linux-vim.html)
