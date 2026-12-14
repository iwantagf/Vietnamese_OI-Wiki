author: CoelacanthusHex

## Giới thiệu phần mềm

Kate, tên đầy đủ là KDE Advanced Text Editor, là một trình soạn thảo văn bản đa nền tảng với nhiều tính năng. Kate còn đi kèm nhiều plugin, bao gồm một terminal nhúng cho phép bạn chạy trực tiếp các lệnh console từ trong Kate, một plugin tìm kiếm và thay thế mạnh mẽ, cùng một plugin xem trước có thể kết xuất (render) các tệp MD, HTML và thậm chí cả SVG. Trình soạn thảo hỗ trợ khôi phục dữ liệu khi hệ thống gặp sự cố thông qua tệp hoán đổi (swap file), tự động hoàn thành kèm gợi ý tham số, đồng thời hỗ trợ [LSP (Language Server Protocol)](https://microsoft.github.io/language-server-protocol/) để mang lại khả năng gợi ý và hoàn thành mã mạnh mẽ hơn.

## Tải xuống và cài đặt

Bạn có thể mở [trang chủ Kate](https://kate-editor.org/), sau đó truy cập [trang tải về](https://kate-editor.org/zh-cn/get-it/). Tiếp theo, hãy cài đặt tùy theo hệ điều hành bạn đang sử dụng và phương thức cài đặt ưa thích.

## Cách dùng và tính năng

### Tệp hoán đổi giúp chống mất dữ liệu

Tương tự như Vim, Kate sẽ ghi các thay đổi chưa được lưu vào một tệp hoán đổi (thường là tên tệp gốc có thêm dấu chấm ở phía trước và `.kate-swp` ở phía sau). Nếu gặp sự cố mất điện hoặc chương trình bị treo, ở lần khởi động tiếp theo bạn sẽ không bị mất các thay đổi chưa lưu.

### Tô sáng cú pháp

Kate hỗ trợ tô sáng cú pháp (syntax highlighting) cho hơn ba trăm ngôn ngữ. Thông thường, Kate có thể tự động chọn chế độ tô sáng cú pháp tương ứng với ngôn ngữ; đôi khi nếu nhận diện sai, bạn có thể nhấp vào nút ở góc dưới cùng bên phải để chọn đúng ngôn ngữ.

#### Tự viết tệp tô sáng cú pháp

Mặc dù Kate hỗ trợ tô sáng cú pháp cho hơn ba trăm ngôn ngữ, nhưng vẫn khó tránh khỏi việc có những ngôn ngữ chưa được hỗ trợ; lúc này bạn có thể tự tay viết tệp tô sáng cú pháp.

Các tệp có sẵn của Kate nằm tại [Syntax Highlighting Powered By KSyntaxHighlighting Framework](https://kate-editor.org/syntax/), cú pháp có thể tham khảo tại [Working with Syntax Highlighting](https://docs.kde.org/trunk_kf6/en/kate/katepart/highlight.html), và tệp sau khi viết xong được đặt vào đúng vị trí theo hướng dẫn tại [Syntax definition files](https://github.com/KDE/syntax-highlighting#syntax-definition-files). Tại [CoelacanthusHex/dotfiles@80a913c/pam\_env.xml](https://github.com/CoelacanthusHex/dotfiles/blob/80a913cc5b90d7878eb0ed77b8df2d9b97926272/kate/.local/share/katepart5/syntax/pam_env.xml) có một tệp cấu hình do tác giả viết để bạn tham khảo.

### Chuyển đổi ngôn ngữ

Nhấp vào `设置`/`Setting` trên thanh công cụ phía trên, sau đó nhấp vào `配置语言`/`Configure Language`, rồi chọn ngôn ngữ là được; lưu ý rằng bạn cũng có thể chọn ngôn ngữ dự phòng (fallback language).

### Bảng mã và ký tự kết thúc dòng

Kate có thể tự động nhận diện bảng mã (encoding) mà tệp hiện tại đang sử dụng; nếu nhận diện sai, bạn có thể nhấp vào nút thứ hai từ phải sang ở góc dưới cùng bên phải để chọn đúng bảng mã.

Đồng thời, Kate cũng có thể tự động nhận diện ký tự kết thúc dòng (end of line) của tệp hiện tại; nếu nhận diện sai, bạn có thể nhấp vào `工具`→`行尾`/`Tool`→`End of line` để chọn đúng ký tự kết thúc dòng.

### Tìm kiếm và thay thế

Lần lượt nhấp vào `编辑`→`查找` (phím tắt <kbd>Ctrl</kbd>+<kbd>F</kbd>) để mở giao diện "Tìm kiếm". Lần lượt nhấp vào `编辑`→`替换` (phím tắt <kbd>Ctrl</kbd>+<kbd>R</kbd>) để mở giao diện "Tìm kiếm và thay thế". Ngoài ra, nhấp vào nút `搜索与替换` ở góc dưới cùng bên trái cũng có thể mở giao diện "Tìm kiếm và thay thế".

Các thao tác cụ thể không khác biệt nhiều so với các trình soạn thảo khác, nhưng có hỗ trợ thêm một số tính năng bổ sung, ví dụ:

1.  Tùy chọn phân biệt chữ hoa chữ thường
2.  Hỗ trợ biểu thức chính quy (bao gồm cả nhóm bắt - capture group)
3.  Phạm vi tìm kiếm linh hoạt từ tệp hiện tại, nhiều tệp cho đến toàn bộ dự án hiện tại
4.  Thay thế có chọn lọc các kết quả tìm được

### Language Server Protocol

Kate đã hỗ trợ LSP Client từ phiên bản 19.12; ban đầu chỉ hỗ trợ C/C++, D, Fortran, Go, LaTeX/BibTeX, OCaml, Python, Rust, và hiện nay đã hỗ trợ hàng chục ngôn ngữ. Bảng dưới đây là LSP Server của một số ngôn ngữ phổ biến:

|        Language        |                                                      LSP Server                                                      |
| :--------------------: | :------------------------------------------------------------------------------------------------------------------: |
|         C, C++         |                                           [clangd](https://clangd.llvm.org)                                          |
|         Python         |                               [pylsp](https://github.com/python-lsp/python-lsp-server)                               |
|          Java          |                               [jdtls](https://github.com/eclipse-jdtls/eclipse.jdt.ls)                               |
| JavaScript, TypeScript |        [typescript-language-server](https://github.com/typescript-language-server/typescript-language-server)        |
|          Rust          |                                   [rust-analyzer](https://rust-analyzer.github.io)                                   |
|           Go           |                                       [gopls](https://golang.org/x/tools/gopls)                                      |
|           Lua          |                         [lua-language-server](https://github.com/sumneko/lua-language-server)                        |
|          Bash          |                       [bash-language-server](https://github.com/bash-lsp/bash-language-server)                       |
|          JSON          | [vscode-json-languageserver](https://github.com/microsoft/vscode/tree/main/extensions/json-language-features/server) |
|          YAML          |                   [yaml-language-server](https://github.com/redhat-developer/yaml-language-server)                   |
|        Markdown        |                                 [marksman](https://github.com/artempyanykh/marksman)                                 |
|          HTML          | [vscode-html-languageserver](https://github.com/Microsoft/vscode/tree/main/extensions/html-language-features/server) |
|           CSS          |  [vscode-css-languageserver](https://github.com/Microsoft/vscode/tree/main/extensions/css-language-features/server)  |
|          LaTeX         |                                     [texlab](https://github.com/latex-lsp/texlab)                                    |

Danh sách đầy đủ nằm trong [tệp `addons/lspclient/settings.json` thuộc mã nguồn KDE Kate](https://invent.kde.org/utilities/kate/-/raw/master/addons/lspclient/settings.json).

Để bật các tính năng liên quan đến LSP, bạn cần vào thanh menu `设置`→`配置 Kate`, sau đó chọn `LSP 客户端` trong mục `插件` để kích hoạt. Khi mở tệp của ngôn ngữ tương ứng, Kate sẽ tự động khởi chạy LSP Server tương ứng.

#### Thêm cấu hình

Ngoài ra, người dùng cũng có thể tự viết cấu hình thủ công với định dạng cụ thể như sau:

```json
{
    "servers": {
        "bibtex": {
            "use": "latex",
            "highlightingModeRegex": "^BibTeX$"
        },
        "c": {
            "command": ["clangd", "-log=error", "--background-index"],
            "commandDebug": ["clangd", "-log=verbose", "--background-index"],
            "url": "https://clang.llvm.org/extra/clangd/",
            "highlightingModeRegex": "^(C|ANSI C89|Objective-C)$"
        },
        "cpp": {
            "use": "c",
            "highlightingModeRegex": "^(C\\+\\+|ISO C\\+\\+|Objective-C\\+\\+)$"
        },
        "haskell": {
            "command": ["haskell-language-server-wrapper", "--lsp"],
            "rootIndicationFileNames": ["*.cabal", "stack.yaml", "cabal.project", "package.yaml"],
            "url": "https://github.com/haskell/haskell-language-server",
            "highlightingModeRegex": "^Haskell$"
        },
        "latex": {
            "command": ["texlab"],
            "url": "https://texlab.netlify.com/",
            "highlightingModeRegex": "^LaTeX$"
        },
        "rust": {
            "command": ["rls"],
            "rootIndicationFileNames": ["Cargo.lock", "Cargo.toml"],
            "url": "https://github.com/rust-lang/rls",
            "highlightingModeRegex": "^Rust$"
        }
    }
}
```

Trong đó, mỗi mục trong `server` đại diện cho một ngôn ngữ; `command` biểu thị lệnh khởi chạy LSP Server, là một mảng thu được bằng cách tách lệnh cần thực thi theo dấu cách; `url` là địa chỉ trang web của LSP; `rootIndicationFileNames` là các tệp dùng để xác định thư mục gốc của dự án; `highlightingModeRegex` khớp với tên của một chế độ tô sáng cú pháp nào đó để xác định xem sẽ dùng LSP nào; nếu tồn tại mục `use`, điều đó có nghĩa là sử dụng cấu hình của ngôn ngữ tương ứng với giá trị trong mục `use`.

Mục cấu hình này nằm tại `设置`→`配置 Kate`→`LSP 客户端`→`用户服务器设置`, trong đó phần `LSP 客户端` chỉ hiển thị sau khi bạn đã bật plugin `LSP 客户端` trong mục `插件`.

### Terminal tích hợp

???+ note "Lưu ý"
    Terminal tích hợp phụ thuộc vào Konsole của KDE[^ref1], mà Konsole là gói chỉ có trên \*nix. Nói cách khác, tính năng này không khả dụng trên Windows.

Nhấn <kbd>F4</kbd> để mở hoặc đóng terminal tích hợp, hoặc bạn cũng có thể nhấp vào nút `终端` ở góc dưới cùng bên trái để mở. Thư mục hiện tại của terminal tích hợp sẽ tự động đồng bộ với tệp đang mở và thay đổi theo tệp bạn chọn. Các thao tác còn lại không khác nhiều so với một terminal thông thường.

### Công cụ ngoài

Nhấp vào `工具`→`外部工具` để thực thi.

Nhấp vào `工具`→`外部工具`→`配置` để cấu hình công cụ ngoài.

#### Thêm công cụ ngoài

##### Thêm từ cấu hình có sẵn

Sau khi vào trang cấu hình, nhấp vào `添加`→`从默认工具添加` ở góc dưới cùng bên trái, rồi nhấp vào công cụ tương ứng là được.

##### Tự viết cấu hình để thêm

Sau khi vào trang cấu hình, nhấp vào `添加`→`添加工具` ở góc dưới cùng bên trái, rồi điền theo hướng dẫn là được. Bạn có thể tham khảo [tài liệu này (tiếng Anh)](https://docs.kde.org/trunk_kf6/en/kate/kate/kate-application-plugin-external-tools.html) để tự viết cấu hình công cụ ngoài cho riêng mình. Lưu ý rằng bạn có thể nhấp vào biểu tượng như hình dưới để xem các biến có thể sử dụng.

![](images/kate-3-var.png)

#### Các công cụ ngoài thường dùng

##### Biên dịch và chạy một tệp C++ đơn lẻ

Trên hệ thống \*nix, mở bất kỳ tệp mã nguồn C++ nào, tìm `编译执行 cpp` trong phần công cụ ngoài rồi nhấp vào là được.

???+ note "Dành cho người dùng Windows"
    Theo mặc định, do tệp thực thi của công cụ này là `sh` nên công cụ không thể dùng trên Windows. Người dùng có thể chỉnh sửa công cụ này để sử dụng được trên hệ điều hành Windows.
    
    Để chỉnh sửa, trước tiên hãy đảm bảo hệ thống của bạn đã có một trình biên dịch C++ khả dụng. Sau đó thêm `编译运行 cpp` từ các công cụ mặc định, đổi `可执行文件` từ `sh` thành `powershell`, và đổi tham số thành `-ExecutionPolicy Bypass -Command "g++ %{Document:FilePath} -o %{Document:FileBaseName}.exe;./%{Document:FileBaseName}.exe"` [^note1][^note2] là được.

##### Git Blame

Mở bất kỳ tệp nào, tìm `git blame` trong phần công cụ ngoài; sau khi nhấp vào, một cửa sổ sẽ mở ra hiển thị kết quả của `git blame`.

##### Định dạng mã nguồn

Tính năng định dạng yêu cầu gói hoặc ứng dụng tương ứng phải có sẵn; ví dụ, việc định dạng C/C++ yêu cầu `clang-format` khả dụng. Đối với các ngôn ngữ khác, người dùng có thể vào phần cấu hình công cụ ngoài để xem tệp thực thi mặc định làm tham khảo.

Mở bất kỳ tệp mã nguồn nào, tìm `用 xxx 格式化` trong phần công cụ ngoài rồi nhấp vào là được. Ngoài ra, đối với tệp mã nguồn ngôn ngữ C/C++, `clang-format` có thể định dạng phần văn bản đang được chọn.

### Git Blame

Để bật tính năng này, bạn cần vào thanh menu `设置`→`配置 Kate`, sau đó chọn `Git Blame` trong mục `插件`.

Sau khi bật tính năng này, Kate sẽ hiển thị bằng phông chữ nhạt hơn ở cuối mỗi dòng thông tin về việc dòng đó được ai chỉnh sửa lần cuối vào thời điểm nào trong Git; khi di chuột lên dòng chữ đó, một cửa sổ nổi (tooltip) sẽ xuất hiện để hiển thị thông tin chi tiết của commit.

## Liên kết ngoài liên quan

-   [The Kate Handbook](https://docs.kde.org/stable_kf6/en/kate/kate/kate.pdf)
-   [Hướng dẫn tự viết cấu hình LSP Client cho riêng mình (tiếng Anh)](https://docs.kde.org/trunk_kf6/en/kate/kate/kate-application-plugin-lspclient.html#Configuration)
-   [Hướng dẫn tự viết cấu hình công cụ ngoài cho riêng mình (tiếng Anh)](https://docs.kde.org/trunk_kf6/en/kate/kate/kate-application-plugin-external-tools.html)

## Tài liệu tham khảo và chú thích

[^ref1]: Trong [mô tả về gói này trên Arch Linux](https://archlinux.org/packages/extra/x86_64/kate/), nó có phụ thuộc tùy chọn là `konsole`, với mô tả là `open a terminal in Kate` (mở một terminal trong Kate).

[^note1]: Nếu `g++` không nằm trong biến môi trường `PATH`, hãy đổi nó thành đường dẫn tuyệt đối tới trình biên dịch.

[^note2]: Hoặc, nếu sử dụng Clang, hãy đổi `g++` thành `clang++`.
