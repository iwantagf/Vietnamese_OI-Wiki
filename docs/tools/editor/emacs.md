author: ouuan, akakw1, Ir1d, partychicken, Xeonacid

Trang này là hướng dẫn nhập môn Emacs.

> Nhập môn Emacs trong 15 phút.

## Giới thiệu

Emacs là một trình soạn thảo rất dễ làm quen, chỉ cần vài dòng cấu hình ngắn gọn là có thể sử dụng ngay, tuy nhiên để sử dụng thành thạo Emacs cho nhiều công việc khác nhau thì vẫn cần một khoảng thời gian nhất định.

Với tư cách là hướng dẫn nhập môn, bài viết này chỉ giới thiệu các tính năng cơ bản của Emacs, cũng như cách viết và gỡ lỗi (debug) mã nguồn thuận tiện hơn bằng Emacs.

## Nhập môn

### Lệnh (Command)

Lệnh đóng vai trò rất lớn trong Emacs.

Sử dụng phím Application[^note1] (trên hệ điều hành Windows, Emacs không mặc định gán phím này nên cần thiết lập thủ công) hoặc tổ hợp phím M-x (<kbd>Alt</kbd>+<kbd>x</kbd>) để mở khung nhập lệnh, sau khi nhập xong nhấn Enter để thực thi lệnh.

Thông thường, ta dùng lệnh `es` hoặc `eshell` để mở Eshell (tương tự như một terminal).

Việc nhập lệnh thường có thể thay thế bằng phím tắt.

### Buffer (Bộ đệm)

Buffer chính là các tệp và tiến trình đang mở; trước khi lưu, các chỉnh sửa trong buffer sẽ không ảnh hưởng đến tệp gốc.

Ở phía dưới vùng buffer, nhấp vào tên của buffer hoặc sử dụng phím tắt để chuyển đổi giữa các buffer.

### Biên dịch, gỡ lỗi và chạy

Lối vào của tính năng biên dịch và gỡ lỗi nằm ở mục thả xuống Tools trên thanh menu phía trên. Người dùng cũng có thể sử dụng tính năng biên dịch và gỡ lỗi thông qua lệnh hoặc phím tắt tự định nghĩa.

Có thể sử dụng terminal hoặc Eshell để chạy chương trình.

Sau khi nhấn vào mục gỡ lỗi (gud-gdb) trong Tools, nhập tên chương trình (thông thường sẽ tự động điền sẵn, nhưng nếu giữa chừng lưu chương trình dưới tên khác hoặc mở hai chương trình cần gỡ lỗi, **tên tệp tự động điền có thể bị sai**) là có thể bắt đầu gỡ lỗi.

### Chia màn hình

Tính năng này cho phép người dùng xem đồng thời nội dung của nhiều buffer khác nhau mà không cần chuyển qua lại, rất thuận tiện cho việc kiểm thử và gỡ lỗi mã nguồn.

Tính năng chia màn hình có thể hiển thị cùng lúc nhiều cửa sổ; dùng chuột kéo cạnh của cửa sổ để thay đổi kích thước cửa sổ.

Một số phím tắt:

-   Xóa chia màn hình `C-x 0`: Xóa cửa sổ đang chia này
-   Chia màn hình theo chiều ngang `C-x 3`: Chia cửa sổ này thành hai nửa theo chiều ngang (trái/phải)
-   Chia màn hình theo chiều dọc `C-x 2`: Chia cửa sổ này thành hai nửa theo chiều dọc (trên/dưới)

Bố cục cửa sổ được khuyến nghị là chia màn hình thành bốn phần: trước tiên chia ngang, điều chỉnh độ rộng một phần khoảng 3/4 màn hình làm cửa sổ soạn thảo. Phần còn lại chia ngang tiếp: một phần làm cửa sổ hiển thị thông tin gỡ lỗi và biên dịch; phần kia chia dọc làm hai, một phần mở tệp đầu vào (input), một phần mở tệp đầu ra (output).

![](./images/emacs.png)

### Phím tắt

Emacs sở hữu hệ thống phím tắt cực kỳ phong phú, giúp nâng cao đáng kể hiệu suất làm việc. Người dùng có thể tự định nghĩa phím tắt hoặc thiết lập ánh xạ phím tắt trong cấu hình.

Do có quá nhiều phím tắt nên cách dùng phím tắt của Emacs khác với hệ điều hành thông thường.

Để thuận tiện cho việc mô tả, ta quy ước như sau:

| Ký tự | Phím            |
| ----- | --------------- |
| C     | <kbd>Ctrl</kbd> |
| M     | <kbd>Alt</kbd>  |
| ?     | Phím bất kỳ     |

Thông thường có ba dạng sau:

-   `F?`, `ESC`: Nhấn trực tiếp phím chức năng tương ứng.
-   `M-?`, `C-?`, `C-M-?`: Nhấn giữ <kbd>Alt</kbd> hoặc <kbd>Ctrl</kbd> đồng thời nhấn phím `?`.
-   `? ?`: Nhấn phím `?` thứ nhất trước, thả ra rồi nhấn phím `?` thứ hai.

Dưới đây là một số phím tắt thường dùng:

-   `C-x h`: Chọn tất cả
-   `C-x left`, `C-x right`: Chuyển sang buffer trước/sau
-   `C-x d`: Mở một thư mục
-   `C-x C-f`: Mở một tệp (nếu tệp chưa tồn tại thì tạo tệp mới)

## Cá nhân hóa

Emacs mới cài đặt xong có giao diện khá thô và khó dùng, do đó cần thiết lập cá nhân hóa cho nó.

Vì cấu hình khá khó nhớ nên khuyến nghị thiết lập trực tiếp các tùy chọn có thể chỉnh qua giao diện.

### Thiết lập trực tiếp

-   Options: `Highlight Matching Parentheses` Làm nổi bật ngoặc tương ứng
-   Options: `Blink Cursor` Thiết lập con trỏ nhấp nháy
-   Options Show/Hide: `Tool Bar` Hiện/ẩn thanh công cụ (mặc định là hiện, khuyến nghị ẩn đi)
-   Options: `Use CUA Keys` Sau khi đánh dấu có thể dùng các phím tắt như Ctrl + C, Ctrl + V để sao chép và dán
-   Options Customize-Emacs: `Custom Theme` Chọn bảng màu (theme), sau khi chọn xong cần nhấn lưu
-   Options: `Save Options` **Lưu cấu hình**

### Cấu hình

Hiển thị các tệp ẩn trong thư mục home (trên hệ điều hành Windows nằm trong thư mục `AppData\Roaming` của **thư mục người dùng**), `.emacs` chính là tệp cấu hình (nếu không có nghĩa là trước đó chưa từng lưu), mở ra và chỉnh sửa là được. Nếu Emacs đang mở thì cần khởi động lại Emacs để cấu hình có hiệu lực.

Cấu hình khuyến nghị cho phòng thi như sau.

```text
;; Thiết lập biên dịch một phím, có thể tự thêm tham số, khó nhớ nên không khuyến nghị dùng trong phòng thi và không nên phụ thuộc vào biên dịch một phím
(defun compile-file ()(interactive)(compile (format "g++ -o %s %s -g -lm -Wall" (file-name-sans-extension (buffer-name))(buffer-name))))
(global-set-key [f9] 'compile-file)
;;;; Thiết lập phím tắt biên dịch (nếu đã đặt biên dịch một phím thì đừng để xung đột với nó)
;;(global-set-key [f9] 'compile)

(global-set-key (kbd "C-a") 'mark-whole-buffer) ;; Phím tắt chọn tất cả
(global-set-key (kbd "C-z") 'undo) ;; Phím tắt hoàn tác (undo)
(global-set-key [f10] 'gud-gdb) ;; Phím tắt gỡ lỗi GDB
(global-set-key (kbd "RET") 'newline-and-indent) ;; Tự động thụt lề khi xuống dòng
(global-set-key (kbd "C-s") 'save-buffer) ;; Thiết lập phím tắt lưu tệp
(setq-default kill-ring-max 65535) ;; Mở rộng lịch sử có thể hoàn tác

;; Phong cách code C++, thường dùng để kiểm soát quy tắc thụt lề
;;;"bsd" Tất cả dấu ngoặc nhọn đều xuống dòng
;;;"java" Tất cả dấu ngoặc nhọn không xuống dòng. else viết tiếp sau dấu ngoặc nhọn đóng
;;;"awk" Chỉ xuống dòng dấu ngoặc nhọn khi ở cạnh namespace, định nghĩa class, định nghĩa hàm. else viết tiếp sau dấu ngoặc nhọn đóng
;;;"linux" Chỉ xuống dòng dấu ngoặc nhọn khi ở cạnh namespace, định nghĩa class, định nghĩa hàm. else viết tiếp sau dấu ngoặc nhọn đóng. Thông thường phong cách này sẽ thụt lề 8 dấu cách
(setq-default c-default-style "awk")
```

??? note "Cấu hình đầy đủ"
    ```text
    ;; Thiết lập biên dịch một phím
    (defun compile-file ()(interactive)(compile (format "g++ -o %s %s -g -lm -Wall" (file-name-sans-extension (buffer-name))(buffer-name))))
    (global-set-key [f9] 'compile-file)
    ;;;; Thiết lập phím tắt biên dịch (nếu đã đặt biên dịch một phím thì đừng để xung đột với nó)
    ;;(global-set-key [f9] 'compile)
    
    ;; Cần thiết cho phòng thi
    (global-set-key (kbd "C-a") 'mark-whole-buffer) ;; Phím tắt chọn tất cả
    (global-set-key (kbd "C-z") 'undo) ;; Phím tắt hoàn tác (undo)
    (global-set-key [f10] 'gud-gdb) ;; Phím tắt gỡ lỗi GDB
    (global-set-key (kbd "RET") 'newline-and-indent) ;; Tự động thụt lề khi xuống dòng
    (global-set-key (kbd "C-s") 'save-buffer) ;; Thiết lập phím tắt lưu tệp
    (setq-default kill-ring-max 65535) ;; Mở rộng lịch sử có thể hoàn tác
    ;;(define-key key-translation-map [apps] (kbd "M-x")) ;; Thiết lập phím tắt nhập lệnh trên hệ điều hành Windows
    
    ;; Thiết lập thụt lề
    ;;; Độ dài thụt lề của mã C++.
    (setq-default c-basic-offset 4)
    ;;; Sử dụng tab để thụt lề
    (setq-default indent-tabs-mode t)
    ;;; Độ dài của tab. Nhất thiết phải khớp với độ dài thụt lề
    (setq-default default-tab-width 4)
    (setq-default tab-width 4)
    
    ;; Thiết lập môi trường mã hóa ký tự mặc định
    (set-language-environment "UTF-8")
    (set-default-coding-systems 'utf-8)
    
    ;; Không hiển thị màn hình chào mừng
    (setq-default inhibit-startup-screen t)
    
    ;; Thiết lập tiêu đề cửa sổ
    (setq-default frame-title-format "")
    
    ;; Hiển thị số dòng
    (global-display-line-numbers-mode t)
    
    ;; Làm nổi bật (Highlight)
    (global-hl-line-mode 1);; Làm nổi bật dòng hiện tại
    (show-paren-mode t);; Làm nổi bật ngoặc tương ứng
    (global-font-lock-mode t);; Tô màu cú pháp
    
    ;; Cho phép sao chép dán giữa Emacs và các chương trình bên ngoài khác (hình như mặc định đã cho phép)
    (setq-default x-select-enable-clipboard t)
    
    ;; Đặt phông chữ là Ubuntu Mono cỡ 16; nếu phông chữ không tồn tại sẽ báo lỗi
    (set-face-attribute 'default nil :font "Ubuntu Mono-16")
    ;(set-face-attribute 'default nil :font "Consolas-16") ;; Trên hệ điều hành Windows vui lòng dùng dòng này
    
    ;; Hỗ trợ con lăn chuột
    (mouse-wheel-mode t)
    
    ;; Đặt hình dạng con trỏ thành vạch đứng (mặc định là hình khối)
    (setq-default cursor-type 'bar)
    
    ;; Đổi câu trả lời yes/no thành y/n
    (fset 'yes-or-no-p 'y-or-n-p)
    
    ;; Độ trong suốt
    (set-frame-parameter (selected-frame) 'alpha (list 85 60))
    (add-to-list 'default-frame-alist (cons 'alpha (list 85 60)))
    
    ;; Giảm số dòng cuộn trang, tránh cuộn cả trang cùng lúc
    (setq-default scroll-margin 3 scroll-conservatively 10000)
    
    ;; Tối ưu hóa cấu trúc cây tệp
    (ido-mode t)
    
    ;; Bảng màu
    (setq default-frame-alist
             '((vertical-scroll-bars)
               (top . 25)
               (left . 45)
               (width . 120)
               (height . 40)
               (background-color . "grey15")
               (foreground-color . "grey")
               (cursor-color . "gold1")
               (mouse-color . "gold1")
               (tool-bar-lines . 0)
               (menu-bar-lines . 1)
               (scroll-bar-lines . 0)
               (right-fringe)
               (left-fringe)))
    
    (set-face-background 'highlight "gray5")
    (set-face-foreground 'region "cyan")
    (set-face-background 'region "blue")
    (set-face-foreground 'secondary-selection "skyblue")
    (set-face-background 'secondary-selection "darkblue")
    (set-cursor-color "wheat")
    (set-mouse-color "wheat")
    
    (custom-set-variables
     '(ansi-color-faces-vector
       [default default default italic underline success warning error])
    ;; Bật Ctrl-x Ctrl-c Ctrl-v = Cắt Sao chép Dán
     '(cua-mode t nil (cua-base))
     '(show-paren-mode t)
    ;; Ẩn thanh công cụ
     '(tool-bar-mode nil))
    ;; Tắt nhấp nháy con trỏ
     '(blink-cursor-mode nil)
    (custom-set-faces)
    ```

### Đọc thêm

Để khởi động Emacs ở chế độ terminal, hãy thêm tham số `-nw` khi khởi chạy. Emacs có nhiều biến thể khác nhau, chẳng hạn như [GCC Emacs](http://akrl.sdf.org/gccemacs.html) sử dụng native-comp để giảm độ trễ cùng biến thể thuần GTK của nó, hoặc Emacs Macport được tối ưu hóa cho macOS.

Emacs có kho phần mềm tập trung; sau khi cấu hình, bạn có thể cài đặt plugin qua lệnh `M-x package-install`. Sử dụng [mirror site](https://mirrors.bfsu.edu.cn/help/elpa/) có thể giúp tăng tốc độ tải xuống.

Emacs có thể sử dụng máy chủ ngôn ngữ (Language Server Protocol) để cải thiện trải nghiệm soạn thảo; backend C++ được khuyến nghị hiện nay là [Clangd](https://clangd.llvm.org/). Frontend có thể dùng [Eglot](https://github.com/joaotavora/eglot) hoặc [Emacs LSP](https://emacs-lsp.github.io/lsp-mode/), tham khảo [mục này](https://github.com/joaotavora/eglot#historical-differences-to-lsp-modeel) có thể hữu ích cho việc lựa chọn frontend.

Các tài liệu Org Mode có phần mở rộng `.org` có thể được chuyển đổi sang tài liệu Markdown thông qua [Pandoc](https://pandoc.org/).

## Tài liệu tham khảo và chú thích

[^note1]: Tác dụng của phím này là mở menu chuột phải, thường là phím đầu tiên nằm bên trái phím <kbd>Ctrl</kbd> phải.
