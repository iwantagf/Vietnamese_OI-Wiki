## Giới thiệu

Sublime Text (sau đây gọi tắt là ST, kèm số phía sau để phân biệt phiên bản; nếu không ghi số tức là áp dụng cho mọi phiên bản) là một trình soạn thảo văn bản gọn nhẹ, hỗ trợ tô sáng cú pháp và tự động hoàn thành mã nguồn cho nhiều ngôn ngữ. Nó có khả năng mở rộng cao cùng chế độ Vim, và chế độ khởi động nóng (hot exit) đặc biệt giúp giảm thiểu đáng kể nguy cơ mất tệp.

Phiên bản được hỗ trợ trong NOI Linux mới là phiên bản cuối cùng của ST3 là 3.2.2[^ref1], do đó bài viết này chủ yếu tập trung vào ST3. Hiện tại phiên bản chính thức của ST4 đã được phát hành[^ref2]; nếu hiện nay vẫn sử dụng ST3, phần mềm sẽ hiển thị thông báo cập nhật.

Những điểm khác biệt quan trọng giữa ST4 và ST3 sẽ được bổ sung thêm; trong phần giới thiệu, nếu đề cập đến mục nào đã có bản dịch trong ST3 thì dùng tiếng Việt, ngược lại sẽ giữ tiếng Anh như trong ST4.

## Cài đặt

Phương pháp cài đặt ST4 xem tại [trang tải xuống Sublime Text 4](https://www.sublimetext.com/download).

Phương pháp cài đặt ST3 xem tại [trang tải xuống Sublime Text 3](https://www.sublimetext.com/3).

???+ note "Thông báo mua bản quyền"
    ST là phần mềm trả phí, nhưng có thời gian dùng thử không giới hạn. Việc dùng thử không làm thiếu hụt tính năng nào, chỉ thỉnh thoảng hiện cửa sổ bật lên nhắc kích hoạt.

## Plugin và tùy chỉnh

### Việt hóa / Ngôn ngữ giao diện

ST mặc định không hỗ trợ tiếng Trung (hoặc ngôn ngữ khác tiếng Anh), nếu cần giao diện bản địa hóa thì cần cài đặt plugin ngôn ngữ.

#### Cài đặt trình quản lý plugin

Sau khi mở ST, nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd> để mở bảng lệnh, nhập `Install` rồi nhấn Enter (lệnh đầy đủ là `Install Package Control`, không phân biệt chữ hoa chữ thường). Lúc này bạn sẽ thấy ở góc dưới bên trái có một dấu `=` di chuyển qua lại liên tục. Sau khi Package Control cài đặt thành công (hoặc thất bại) sẽ có cửa sổ thông báo; thời gian tải cụ thể phụ thuộc vào mạng.

Nếu cửa sổ thông báo hoàn tất hiển thị cài đặt thất bại (do vấn đề mạng), bạn cần tải thủ công [Package Control](https://packagecontrol.io/Package%20Control.sublime-package) và đặt tệp đã tải vào thư mục `\Installed Packages` trong thư mục dữ liệu của ST. Chờ một lát, ST sẽ tự động nhận diện plugin này (đôi khi cần khởi động lại ST).

???+ note "Đường dẫn thư mục dữ liệu của ST"
    Trên Windows, nếu trong **thư mục cài đặt** của ST có sẵn thư mục `\data`, ST sẽ tự động sử dụng (hoặc khởi tạo) thư mục đó làm thư mục dữ liệu.
    
    Đường dẫn của ST3 thường là `C:\Users\Tên người dùng\AppData\Roaming\Sublime Text 3`, của ST4 thường là `C:\Users\Tên người dùng\AppData\Roaming\Sublime Text`. ST sẽ tìm đường dẫn tương ứng với phiên bản trước; nếu không tồn tại sẽ tìm đường dẫn của phiên bản thấp hơn; nếu cả hai đều không tồn tại thì sẽ tạo mới và khởi tạo.
    
    Trong Ubuntu 20.04.1 mà NOI Linux sử dụng, thư mục dữ liệu của ST3 là `$HOME/.config/sublime-text-3`, của ST4 là `$HOME/.config/sublime-text`; quy tắc sử dụng cụ thể giống với môi trường Windows.
    
    Bạn có thể vào `Tùy chọn -> Duyệt thư mục plugin...` (`Preferences -> Browse Packages...`) để xem nhanh thư mục `\Packages` nằm trong thư mục dữ liệu.

#### Cài đặt plugin ngôn ngữ

Nhấn lại <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>, nhập `Install` rồi nhấn Enter (lệnh đầy đủ là `Package Control: Install Package`), chờ tải xong, giao diện tiếp theo sẽ trông như thế này:

![](./images/sublime3-1.png)

Nhập `Chinese`, chọn `ChineseLocalizations` rồi nhấn Enter, chờ cài đặt hoàn tất. Sau khi xong, giao diện sẽ tự động chuyển sang tiếng Trung (nếu là ST4, do plugin ngôn ngữ chưa cập nhật nên sẽ thiếu một số mục menu mới thêm, nhưng nhìn chung không ảnh hưởng đến việc soạn thảo).

### Điều chỉnh phông chữ

Vào `Tùy chọn -> Cài đặt` (`Preferences -> Settings`), thêm một dòng `"font_face": "Tên phông chữ",` vào bên trong dấu ngoặc nhọn ở phần cài đặt người dùng bên phải. Cài đặt của ST được lưu trữ dưới định dạng JSON. Sau khi sửa xong hãy lưu lại; nếu hệ thống đã cài đặt phông chữ tương ứng thì ST sẽ tự động chuyển đổi.

Nói chung, xét riêng về hiệu quả hiển thị chữ Hán, Microsoft Yahei Consolas và Microsoft YaHei Mono là những lựa chọn khá tốt.

???+ warning "Warning"
    Lưu ý không được chỉnh sửa bất kỳ cài đặt nào (bao gồm cả cài đặt plugin) ở phần cài đặt mặc định bên trái ngay cả khi có thể sửa được. Điều này không được khuyến khích vì khi phần mềm (hoặc plugin) cập nhật, cài đặt mặc định sẽ bị đặt lại.

### Cài đặt plugin và giao diện (Theme)

Cách cài đặt plugin và giao diện giống với cách cài đặt plugin ngôn ngữ.

Nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>, nhập `Install` rồi nhấn Enter, sau đó tìm kiếm plugin / giao diện / bảng màu.

Đề xuất một số plugin:

-   BracketHighlighter : Tăng cường khả năng tô sáng dấu ngoặc mặc định, rất cần thiết.
-   C++ Snippets : ST có sẵn tính năng tự động hoàn thành C++ theo phong cách dấu ngoặc nhọn không xuống dòng. Nếu bạn không quen kiểu code dấu ngoặc nhọn xuống dòng mặc định thì có thể cài plugin này, đồng thời nó cũng bổ sung thêm một số đoạn mã gợi ý.
-   C++ 11 : Hỗ trợ tô sáng cú pháp chuẩn C++ 11 (không cần thiết trong ST4).
-   SublimeAstyleFormatter : Astyle, dùng để định dạng mã nguồn.
-   Diffy : Nhấn <kbd>Ctrl</kbd>+<kbd>K</kbd>&<kbd>Ctrl</kbd>+<kbd>D</kbd> để so sánh nhanh sự khác biệt giữa hai tệp đang mở ở khung nhìn thứ nhất và khung nhìn thứ hai theo từng dòng.
-   ConvertToUTF8 : Tự động nhận diện bảng mã của tệp và hỗ trợ chuyển đổi bảng mã.
-   SideBarEnhancements : Tăng cường thanh bên (sidebar), khá khuyến khích dùng.
-   Transparency : Làm trong suốt cửa sổ.

Nếu có nhu cầu khác, bạn có thể thử tìm kiếm thêm.

Một số giao diện (Theme):[^ref3]

1337 (chỉ bảng màu), 3024 (chỉ bảng màu), Grandson-of-Obsidian (chỉ bảng màu), Seti\_UI (chỉ giao diện, có thêm tô sáng cho các định dạng như git, khá khuyến khích), Material Theme, Predawn, Agila, Materialize.

Nếu muốn tự chỉnh sửa bảng màu của riêng mình, bạn có thể truy cập [tmTheme Editor](http://tmtheme-editor.herokuapp.com/).

Nếu là ST4, bạn có thể điều chỉnh bảng màu trong `Preferences->Customize Color Scheme` hoặc điều chỉnh giao diện trong `Preferences->Customize Scheme`.

### Bật Vi Mode

Nhà phát triển ST cung cấp cho người dùng Vi một plugin tùy chọn là Vintage, có thể mô phỏng phần lớn các tính năng của Vi.

#### Cách bật

Plugin Vintage mặc định bị tắt. Bạn có thể vào `Tùy chọn -> Cài đặt` (`Preferences -> Settings`), trong phần cài đặt người dùng, xóa `"Vintage"` khỏi mục `"ignored_packages"` rồi lưu lại (không xóa cả mục, chỉ xóa Vintage). Ở góc trái thanh trạng thái của ST sẽ xuất hiện chữ `INSERT MODE`, lúc này plugin Vintage đã được bật.

Hoặc nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd>, sau đó nhập `Enable`, chọn `Package Control: Enable Package` rồi nhấn Enter, chọn Vintage. Cách này yêu cầu phải có Package Control.

#### Cấu hình liên quan

Nếu muốn vô hiệu hóa các phím mũi tên lên, xuống, trái, phải, bạn có thể thêm vào `Tùy chọn -> Thiết lập phím tắt` (`Preferences -> Key Bindings`):

```JSON
{ "keys": ["left"], "command": ""},
{ "keys": ["right"], "command": ""},
{ "keys": ["up"], "command": ""},
{ "keys": ["down"], "command": ""},
```

Nếu muốn ST khởi động ở chế độ lệnh (Command Mode), bạn có thể thêm vào `Tùy chọn -> Cài đặt` (`Preferences -> Settings`):

```json
"vintage_start_in_command_mode": true,
```

Bạn cũng có thể thiết lập phím vào chế độ lệnh thành bất kỳ phím nào thông qua phần thiết lập phím tắt (chi tiết xem tại [Thiết lập phím tắt](#thiết-lập-phím-tắt)).

#### Khác biệt so với Vi

Plugin Vintage của ST có một số điểm khác biệt so với Vi, một phần được liệt kê dưới đây:

-   Trong chế độ chèn (Insert Mode), việc chọn văn bản sẽ không chuyển sang chế độ trực quan (Visual Mode); lúc này thao tác nhập sẽ không được hiểu là lệnh mà sẽ thay thế trực tiếp văn bản. Chỉ có thể vào chế độ trực quan từ chế độ lệnh.
-   Các lệnh `r`, `R`, `zA`, `za`, `zi`, `z=`, `@` và các lệnh dùng phím <kbd>\[</kbd>, <kbd>]</kbd> hoặc <kbd>"</kbd> không tồn tại.
-   Các phím tắt dùng phím <kbd>Ctrl</kbd>, <kbd>Shift</kbd> và <kbd>Alt</kbd> sẽ giữ nguyên là phím tắt mặc định của ST, ví dụ <kbd>Ctrl</kbd>+<kbd>V</kbd> sẽ không vào chế độ trực quan mà dán văn bản như bình thường.
-   Chế độ dòng lệnh chỉ giữ lại `:e`, `:0`, `:$`, `:s`.
-   Sử dụng lệnh `\` và `?` sẽ tự động mở hộp tìm kiếm, thay vì nhập trực tiếp từ khóa ngay trong lệnh để tìm. Đồng thời, các chữ số sẽ không có tác dụng.
-   Lệnh ghi macro `q` sẽ khởi động trình ghi macro tích hợp sẵn của ST; sau khi nhấn <kbd>Q</kbd> cần nhấn thêm một phím nữa để bắt đầu ghi, nhưng macro được ghi sẽ không gắn với phím đó mà cần nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Q</kbd> mới chạy được. Nếu muốn lưu lại, cần vào `Công cụ -> Lưu Macro` (`Tools -> Save Macro`), và cần thiết lập phím tắt riêng.
-   Không thể sử dụng tổ hợp `số + .`.

### Cài đặt

#### Cài đặt ST

Thiết lập trong `Tùy chọn -> Cài đặt` (`Preferences -> Settings`), dưới đây liệt kê một số tùy chọn khá hữu ích:

```JSON
{
  // Cỡ chữ
  "font_size": 11,
  
  // Phông chữ, có thể không thiết lập, mặc định là Consolas
  "font_face": "",
  
  // Tự động chuyển phím Tab thành khoảng trắng
  "translate_tabs_to_spaces": true,
  
  // Độ rộng thụt lề
  "tab_size": 4,
  
  // Tô sáng dòng hiện tại
  "highlight_line": true,
  
  // Tự động xóa khoảng trắng thừa ở cuối dòng khi lưu
  "trim_trailing_white_space_on_save": true,
  
  // Khi đang chọn văn bản, chỉ tự động tìm kiếm trong phạm vi đã chọn
  "auto_find_in_selection": true,
  
  // Tắt các plugin ít có khả năng dùng tới trong OI, có thể tự điều chỉnh
  "ignored_packages": [
    "ActionScript", "AppleScript", "ASP", "Batch File", "C#", 
    "Clojure", "CSS", "D", "Diff", "Erlang", "Git Formats", 
    "Go", "Graphviz", "Groovy", "Haskell", "HTML", "Java", 
    "LaTeX", "Lisp", "Lua", "Makefile", "Matlab", 
    "Objective-C", "OCaml", "Perl", "PHP", "Python", 
    "R","Rails", "RestructuredText", "Ruby", "Rust", 
    "Scala", "ShellScript", "SQL", "TCL", "Textile", "XML", 
  ],
  
  // Số dòng tương đối, có thể kết hợp với plugin Vintage để nhảy dòng nhanh
  "relative_line_numbers": false,
}
```

#### Thiết lập phím tắt

Thiết lập trong `Tùy chọn -> Thiết lập phím tắt` (`Preferences -> Key Bindings`), tìm chức năng cần sửa ở bên trái, sau đó sao chép sang bên phải rồi sửa lại phím.

Ví dụ, nếu muốn đổi phím tắt biên dịch từ <kbd>Ctrl</kbd>+<kbd>B</kbd> sang <kbd>F9</kbd> (nếu không làm vô hiệu hóa phím tắt cũ thì thực chất là thêm một cách kích hoạt mới), bạn có thể thêm vào `Tùy chọn -> Thiết lập phím tắt`:

```JSON
// Đổi lệnh build sang f9
{ "keys": ["f9"], "command": "build" },

// Đổi phím tắt của chức năng sắp xếp dòng vốn là f9 sang shift+f9; do phần lớn thời gian không dùng đến tính năng này nên có thể không cần thêm dòng này
{ "keys": ["shift+f9"], "command": "sort_lines", "args": {"case_sensitive": false} },
```

#### Cài đặt plugin

Cài đặt của plugin có thể tìm thấy trong `Tùy chọn -> Package Setting -> Tên plugin`; khi chỉnh sửa lưu ý không sửa vào phần cài đặt mặc định.

Ví dụ, dưới đây là một số cài đặt cho BracketHighlighter, chỉnh sửa trong `Tùy chọn -> Package Setting -> BracketHighlighter -> Bracket Setting`:

```JSON
{
  // Hiển thị một đường kẻ ở đầu dòng giữa các cặp ngoặc khớp nhau, giúp tìm nhanh phạm vi của cặp ngoặc
  "content_highlight_bar": true,
  
  // Hiển thị các cặp ngoặc khớp nhau trên bản đồ thu nhỏ (minimap)
  "show_in_minimap": true,
  
  // Bỏ qua giới hạn phạm vi khớp
  "ignore_threshold": true,
  
  // style là kiểu tô sáng: bold là tô sáng khối, underline là gạch chân đậm, outline là viền bao quanh
  // color là màu sắc, phần cài đặt mặc định đã bao gồm tất cả các màu được hỗ trợ
  // icon là biểu tượng hiển thị ở thanh bên
  "bracket_styles": {
    "default": {"icon": "dot", "color": "region.yellowish", "style": "bold",},
    "unmatched": {"icon": "question", "color": "region.redish", "style": "outline",},
    "curly": {"icon": "curly_bracket", "color": "region.purplish",},
    "round": {"icon": "round_bracket", "color": "region.yellowish",},
    "square": {"icon": "square_bracket", "color": "region.bluish",},
    "angle": {"icon": "angle_bracket", "color": "region.orangish",},
    "tag": {"icon": "tag", "color": "region.orangish",},
    "c_define": {"icon": "hash", "color": "region.yellowish",},
    "single_quote": {"icon": "single_quote", "color": "region.greenish",},
    "double_quote": {"icon": "double_quote", "color": "region.greenish",},
    "regex": {"icon": "star", "color": "region.greenish",}
  }
}
```

### Chỉnh sửa và thêm mới

Đôi khi có những chỗ trong plugin chưa vừa ý, hoặc bạn muốn bản địa hóa nó, khi đó cần chỉnh sửa lại plugin.

Vị trí lưu trữ plugin là thư mục `\Installed Packages` nằm trong thư mục dữ liệu.

Các tệp bên trong có đuôi `.sublime-package`, thực chất là định dạng `.zip`, có thể mở bằng phần mềm giải nén.

Ví dụ, nếu muốn sửa phần tự động hoàn thành, bạn có thể mở tệp `\Snippets\*.sublime-snippet` trong plugin `\Packages\C++` ở **thư mục cài đặt** của ST để sửa; nếu muốn **thêm mới** tự động hoàn thành, bạn có thể cài `C++ Snippets` rồi sửa hoặc thêm tệp vào đó (hoặc tạo một plugin mới, nhưng không thể thêm trực tiếp vào plugin C++ có sẵn, nếu không ST sẽ không nhận diện được). Khi lưu bất kỳ chỉnh sửa nào **bắt buộc** phải đóng ST, và hãy sao lưu trước để tránh nguy cơ mất tệp.

Tất nhiên, mọi nội dung thêm mới đều có thể đặt vào `\Packages\User\` trong thư mục dữ liệu; cách này luôn được hỗ trợ.

Ví dụ, một mẫu tệp tự động hoàn thành có thể viết như sau:

```XML
<snippet>
  <description>template_code</description> <!-- Nội dung ở đây là phần xem trước của đoạn mã hoàn thành -->
  <content><![CDATA[#include <cstdio>
using namespace std;

int main() {
  freopen("${1:file name}.in", "r", stdin);
  freopen("$1.out", "w", stdout);
  ${0:/* code */}
  fclose(stdin);
  fclose(stdout);
  return 0;
}]]></content>
  <tabTrigger>code</tabTrigger> <!-- Nội dung ở đây là văn bản kích hoạt hoàn thành -->
  <scope>source.c++</scope> <!-- Nội dung ở đây là ngôn ngữ áp dụng -->
</snippet>
```

Dưới đây liệt kê một số phần mở rộng tệp và công dụng của chúng; hướng dẫn phát triển plugin chi tiết xem tại [tài liệu cộng đồng](https://docs.sublimetext.io/guide/extensibility/plugins/) và [tài liệu chính thức](https://www.sublimetext.com/docs/3/):

| Phần mở rộng         | Công dụng                                                                          |
| -------------------- | ---------------------------------------------------------------------------------- |
| .sublime-build       | Tệp hệ thống biên dịch                                                             |
| .sublime-completions | Danh sách hoàn thành tên tệp (thường là tệp tiêu đề)                               |
| .sublime-syntax      | Tệp tô sáng cú pháp                                                                |
| .sublime-settings    | Tệp cài đặt                                                                        |
| .tmPreferences       | Tệp danh sách trong phần Tùy chọn (Preferences)                                    |
| .sublime-keymap      | Tệp thiết lập phím tắt                                                             |
| .sublime-snippet     | Tệp hoàn thành mã nguồn (snippet)                                                  |
| .sublime-commands    | Tệp định nghĩa lệnh                                                                |
| .sublime-menu        | Tệp giao diện ST, bao gồm thanh bên và thanh menu trên cùng (đối tượng dịch chính) |

Do việc cập nhật plugin sẽ ghi đè trực tiếp lên tệp gốc, bạn nên sao lưu các tệp đã chỉnh sửa.

## Soạn thảo

### Thiết lập cú pháp

Nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>P</kbd> rồi nhập tên cú pháp, hoặc nhấn vào `Plain Text` ở góc dưới bên phải rồi đổi sang ngôn ngữ mong muốn; đồng thời cũng có thể thiết lập trong `Xem -> Cú pháp` (`View -> Syntax`).

![](images/sublime3-2.png)

### Phím tắt

ST có các phím tắt tổ hợp, chẳng hạn <kbd>Ctrl</kbd>+<kbd>K</kbd>&<kbd>Ctrl</kbd>+<kbd>Backspace</kbd> nghĩa là nhấn <kbd>Ctrl</kbd>+<kbd>K</kbd> trước rồi nhấn <kbd>Ctrl</kbd>+<kbd>Backspace</kbd>.

Một số phím tắt:

| Phím                                                                       | Lệnh                                                                                                   |
| -------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| <kbd>Ctrl</kbd>+<kbd>X</kbd>                                               | Cắt dòng hiện tại                                                                                      |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>K</kbd>                              | Xóa dòng                                                                                               |
| <kbd>Ctrl</kbd>+<kbd>Enter</kbd>                                           | Chèn dòng ở bên dưới                                                                                   |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Enter</kbd>                          | Chèn dòng ở bên trên                                                                                   |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Up</kbd>                             | Di chuyển dòng lên trên                                                                                |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>Down</kbd>                           | Di chuyển dòng xuống dưới                                                                              |
| <kbd>Ctrl</kbd>+<kbd>L</kbd>                                               | Chọn dòng, nhấn lặp lại để chọn thêm nhiều dòng bên dưới                                               |
| <kbd>Ctrl</kbd>+<kbd>D</kbd>                                               | Chọn từ, nhấn lặp lại để chọn nhiều từ giống nhau và vào chế độ đa lựa chọn (dùng sửa hàng loạt nhanh) |
| <kbd>Ctrl</kbd>+<kbd>M</kbd>                                               | Nhảy đến dấu ngoặc khớp tương ứng                                                                      |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>M</kbd>                              | Chọn nội dung bên trong cặp ngoặc (không bao gồm ngoặc), nhấn lặp lại để bao gồm cả ngoặc              |
| <kbd>Ctrl</kbd>+<kbd>K</kbd>&<kbd>Ctrl</kbd>+<kbd>K</kbd>                  | Xóa đến cuối dòng (phím tắt tổ hợp, khuyến khích dùng chế độ Vim thay thế)                             |
| <kbd>Ctrl</kbd>+<kbd>K</kbd>&<kbd>Ctrl</kbd>+<kbd>Backspace</kbd>          | Xóa đến đầu dòng (phím tắt tổ hợp, khuyến khích dùng chế độ Vim thay thế)                              |
| <kbd>Ctrl</kbd>+<kbd>]</kbd>                                               | Thụt lề dòng hiện tại (hoặc các dòng đang chọn)                                                        |
| <kbd>Ctrl</kbd>+<kbd>\[</kbd>                                              | Bỏ thụt lề dòng hiện tại (hoặc các dòng đang chọn)                                                     |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>D</kbd>                              | Nhân đôi dòng hiện tại và chèn xuống dòng tiếp theo                                                    |
| <kbd>Ctrl</kbd>+<kbd>J</kbd>                                               | Gộp dòng tiếp theo vào dòng hiện tại                                                                   |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>V</kbd>                              | Dán và tự động thụt lề (dùng khi dán cả đoạn mã)                                                       |
| <kbd>Ctrl</kbd>+<kbd>K</kbd>&<kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>V</kbd> | Dán từ lịch sử (phím tắt tổ hợp, khuyến khích đổi thành <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>V</kbd>)   |
| <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Down</kbd>                             | Thêm con trỏ xuống dòng dưới và giữ nguyên con trỏ ở dòng hiện tại (vào chế độ đa lựa chọn)            |
| <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Up</kbd>                               | Thêm con trỏ lên dòng trên và giữ nguyên con trỏ ở dòng hiện tại (vào chế độ đa lựa chọn)              |
| <kbd>Ctrl</kbd>+<kbd>R</kbd>                                               | Nhảy tới ký hiệu bất kỳ trong tệp (hàm hoặc định nghĩa kiểu)                                           |
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>R</kbd>                              | Nhảy tới ký hiệu bất kỳ trong dự án (hàm hoặc định nghĩa kiểu)                                         |
| <kbd>Ctrl</kbd>+<kbd>P</kbd>                                               | Nhảy tới tệp bất kỳ (tệp đã từng mở hoặc có trong dự án)                                               |
| <kbd>\~</kbd>                                                              | Chuyển đổi chữ hoa/thường của nội dung đang chọn                                                       |

### Tự động hoàn thành

ST có tính năng tự động hoàn thành phong phú; các gợi ý có thể hoàn thành sẽ hiển thị bên dưới con trỏ, nhấn <kbd>Tab</kbd> hoặc <kbd>Enter</kbd> để hoàn thành (trong ST4, nếu thực hiện một hoàn thành không phải dạng Snippet, sau đó nhấn tiếp <kbd>Tab</kbd> có thể tiếp tục chọn các hoàn thành khác có string vừa rồi làm substring).

Hoàn thành dạng Snippet thường có một số khối chỉnh sửa (edit field); sau khi hoàn thành, văn bản thay thế sẽ tự động được chọn. Nếu là các hoàn thành phức tạp chứa nhiều khối chỉnh sửa như `for`, sau khi sửa xong hãy nhấn <kbd>Tab</kbd> lần nữa để chuyển sang khối chỉnh sửa tiếp theo; lúc này nếu muốn kích hoạt tự động hoàn thành bên trong khối chỉnh sửa thì cần dùng <kbd>Enter</kbd> (trong ST4 có thể tiếp tục dùng <kbd>Tab</kbd>).

Nếu không có tự động hoàn thành, hãy khắc phục như sau:

1.  Kiểm tra xem đã chuyển đổi ngôn ngữ chưa; ST mặc định tạo tệp mới là Plain Text.

2.  Vào `Tùy chọn -> Cài đặt` (`Preferences -> Settings`) rồi thêm hai dòng sau:

```JSON
"auto_complete": true,
"auto_match_enabled": true,
```

### Đa lựa chọn (Multiple Selection)

Giữ <kbd>Ctrl</kbd> và nhấp chuột để thêm con trỏ trên màn hình; <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Up</kbd> hoặc <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Down</kbd> có thể thêm con trỏ trực tiếp ở hai dòng liền kề. Mọi thao tác chỉnh sửa sẽ được áp dụng đồng thời lên tất cả các con trỏ.

### Tìm kiếm và thay thế

<kbd>Ctrl</kbd>+<kbd>F</kbd> để tìm kiếm, <kbd>F3</kbd> để tìm kết quả tiếp theo, <kbd>Shift</kbd>+<kbd>F3</kbd> để tìm kết quả trước đó, <kbd>Ctrl</kbd>+<kbd>H</kbd> để thay thế.

Năm tùy chọn tìm kiếm lần lượt là: khớp biểu thức chính quy (Regular Expression), phân biệt chữ hoa/thường (Case Sensitive), khớp toàn bộ từ (Whole Word), tìm kiếm lặp vòng (Wrap), và tìm trong vùng đang chọn (In Selection).

Khuyến khích đặt `"auto_find_in_selection"` thành `true` trong phần Tùy chọn. Như vậy, khi chọn nhiều hơn một từ rồi dùng tính năng tìm kiếm, ST sẽ tự động chỉ tìm trong vùng đã chọn.

## Minh họa

### Khởi động nóng (Hot Exit)

Hãy thử nhập một số nội dung vào ST rồi đóng thẳng ST, phần mềm sẽ không đưa ra bất kỳ thông báo nào. Khi mở lại ST, chỉ cần bạn không khôi phục dữ liệu máy tính thì sẽ không bị mất bất kỳ dữ liệu nào.

### Đa lựa chọn

Nếu muốn đổi tất cả `bok` trong đoạn mã sau thành `book`, chỉ cần đặt con trỏ vào một chữ `bok` bất kỳ và nhấn giữ <kbd>Ctrl</kbd>+<kbd>D</kbd> để chọn nhanh.

```cpp
int check() {
  book[1] = 1, book[2] = 1, book[3] = 1, bok[1] = 1, book[2] = 1, book[3] = 1,
  bok[4] = 1, bok[5] = 1;
}
```

Nếu muốn đổi tất cả phần sau dấu bằng trong tệp sau thành `"good"`, chỉ cần đặt con trỏ trước chữ `aaa` ở dòng đầu tiên, nhấn 5 lần <kbd>Ctrl</kbd>+<kbd>Alt</kbd>+<kbd>Down</kbd>, sau đó nhấn <kbd>Ctrl</kbd>+<kbd>D</kbd> rồi gõ `good`.

Hoặc chọn `"a` rồi nhấn giữ <kbd>Ctrl</kbd>+<kbd>D</kbd>, sau đó nhấn <kbd>Right</kbd>, <kbd>Ctrl</kbd>+<kbd>D</kbd>, rồi gõ nội dung mới.

```cpp
s[1] = "aaa";
s[2] = "aab";
s[3] = "aac";
s[4] = "good";
s[5] = "aae";
s[6] = "aaf";
```

Nếu muốn thêm dấu ngoặc cho tất cả các cụm `a + b` dưới đây, chỉ cần chọn một cụm `a + b`, nhấn giữ <kbd>Ctrl</kbd>+<kbd>D</kbd> rồi nhấn <kbd>(</kbd> (khi đã chọn một vùng nhất định, việc nhấn bất kỳ phím mở ngoặc nào cũng sẽ tự động thêm cặp ngoặc tương ứng ở hai đầu vùng đó).

```plain
a + b*a + b*a + b
```

### Tìm kiếm và thay thế

Nếu muốn đổi tất cả phần sau dấu bằng trong tệp sau thành `"good"`, bạn cũng có thể nhấn <kbd>Ctrl</kbd>+<kbd>H</kbd> để dùng chức năng thay thế, bật biểu thức chính quy (Regex), nhập `".*"` rồi thay thế thành `"good"`.

```cpp
s[1] = "aaa";
s[2] = "aab";
s[3] = "aac";
s[4] = "good";
s[5] = "aae";
s[6] = "aaf";
```

Nếu muốn thêm dấu chấm phẩy cho đoạn mã sau, chỉ cần dùng tính năng thay thế trong vùng chọn, bật biểu thức chính quy, nhập `\n` và thay thế thành `;\n`.

```plain
int main() {  int a, b  cin >> a >> b  cout << a + b  return 0}
```

### Ghi Macro

Nếu muốn thêm dấu chấm phẩy cho đoạn mã sau, bạn có thể nhấn <kbd>Ctrl</kbd>+<kbd>q</kbd> để bắt đầu ghi macro, tiếp theo nhấn lần lượt <kbd>End</kbd>, <kbd>;</kbd>, <kbd>Down</kbd>, rồi nhấn <kbd>Ctrl</kbd>+<kbd>q</kbd> lần nữa để kết thúc ghi macro (trong quá trình đó, góc dưới bên trái không hiển thị trạng thái đang ghi xuyên suốt, nhưng thực tế vẫn đang ghi), sau đó lặp lại tổ hợp <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>q</kbd>.

```plain
int main() {
  int a, b
  cin >> a >> b
  cout << a + b
  return 0
}
```

??? note "Nếu đã bật plugin Vintage"
    Sau khi thực hiện một lần <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>q</kbd>, bạn có thể nhấn <kbd>Esc</kbd> để vào chế độ lệnh rồi nhập `..` (lệnh `.` có thể lặp lại lệnh của ST3).

Chi tiết về cách lưu và gán phím tắt cho macro xem tại [tài liệu cộng đồng](https://docs.sublimetext.io/guide/extensibility/macros.html).

## Biên dịch và chạy

Môi trường biên dịch của ST đã được cấu hình sẵn, có thể sử dụng trực tiếp.

Trong môi trường Windows, cần thêm thư mục chứa `g++` vào biến môi trường và khởi động lại ST.

### Biên dịch

Nhấn trực tiếp <kbd>Ctrl</kbd>+<kbd>B</kbd> để biên dịch; lần đầu sử dụng sẽ cần chọn hệ thống biên dịch (Build System), chọn `C++ Single File` (biên dịch) hoặc `C++ Single File - Run` (biên dịch và chạy).

#### Sửa đổi tùy chọn biên dịch

Tùy chọn biên dịch mặc định của ST là `g++ "${file}" -o "${file_path}/${file_base_name}"`. Nếu muốn sửa đổi tùy chọn biên dịch, bạn có thể tạo một hệ thống biên dịch mới.

Vào `Công cụ -> Hệ thống biên dịch -> Hệ thống biên dịch mới…` (`Tools -> Build System -> New Build System…`) rồi nhập vào giữa cặp dấu ngoặc nhọn:

```JSON
// Tùy chọn biên dịch có thể tự điều chỉnh
// Biên dịch và chạy
"shell_cmd": "g++ -Wall \"${file}\" -o \"${file_path}/${file_base_name}.exe\" && \"${file_path}/${file_base_name}.exe\"",

// Dòng này giúp ST3 hiển thị báo lỗi dạng đồ họa, nếu đã quen xem thông tin trả về của g++ thì có thể bỏ đi
"file_regex": "^(..[^:]*):([0-9]+):?([0-9]+)?:? (.*)$",
```

Sau khi lưu, nhấn <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>B</kbd> để chuyển hệ thống biên dịch là có thể sử dụng; cấu hình ở đây là biên dịch và chạy trong CMD bên ngoài.

Tệp được lưu tại `\Packages\User\Tên_hệ_thống_biên_dịch.sublime-build` trong thư mục dữ liệu và có thể chỉnh sửa lại nhiều lần.

### Chạy

Nếu khi biên dịch bạn chọn `C++ Single File - Run` (tức biên dịch xong sẽ chạy) hoặc đã cấu hình tự động chạy, thì cửa sổ thông tin biên dịch bật lên ở phía dưới sẽ không hiển thị gì (trừ khi có lỗi biên dịch), vì cửa sổ thông tin biên dịch của ST thực chất là một terminal, có thể nhập dữ liệu trực tiếp vào đó.

Sau khi chạy xong sẽ thông báo thời gian chạy của chương trình; thời gian này được tính từ lúc nhấn <kbd>Ctrl</kbd>+<kbd>B</kbd> cho đến khi toàn bộ lệnh CMD chạy xong, tức là bao gồm cả thời gian biên dịch và thời gian nhập liệu, và nếu chạy trong CMD bên ngoài thì còn bao gồm cả thời gian mở và đóng CMD.

???+ warning "Warning"
    Cửa sổ này không thể nhập <kbd>F6</kbd> hoặc <kbd>Ctrl</kbd>+<kbd>Z</kbd>; nếu chạy chương trình đọc dữ liệu đến cuối tệp (EOF), hãy sử dụng đọc từ tệp hoặc cấu hình để chạy trong CMD bên ngoài.

### Gỡ lỗi (Debug)

Bạn có thể cài đặt plugin để ST hỗ trợ gỡ lỗi gdb bằng giao diện đồ họa, nhưng không khuyến khích phụ thuộc vào plugin để gỡ lỗi gdb.

Cách làm tốt hơn là khi cấu hình hệ thống biên dịch, thêm các lệnh liên quan để khởi chạy gdb và thực hiện gỡ lỗi bằng dòng lệnh ở bên ngoài.

## Mục khác

-   Kéo thư mục vào trong ST và nhấn <kbd>Ctrl</kbd>+<kbd>K</kbd>&<kbd>Ctrl</kbd>+<kbd>B</kbd> để mở thanh bên, giúp chuyển đổi giữa các tệp nhanh chóng.
-   Tận dụng tốt các tính năng nhảy nhanh, đặc biệt là <kbd>Ctrl</kbd>+<kbd>P</kbd> để nhảy giữa các tệp và <kbd>Ctrl</kbd>+<kbd>R</kbd> để nhảy đến hàm.
-   ST hỗ trợ git[^ref4].
-   Toàn bộ cấu hình của ST được lưu trong thư mục dữ liệu, có thể tùy ý đóng gói mang đi, nhưng thông tin đăng ký bản quyền không thể sử dụng trên nhiều máy tính.

## Liên kết ngoài

-   [Sử dụng dòng lệnh để gỡ lỗi](../cmd.md)
-   [Tài liệu chính thức Sublime Text 3](https://www.sublimetext.com/docs/3/)
-   [Tài liệu cộng đồng Sublime Text](https://docs.sublimetext.io/)

## Tài liệu tham khảo và chú thích

[^ref1]: [Phát hành NOI Linux 2.0](https://www.noi.cn/gynoi/jsgz/2021-07-16/732450.shtml)

[^ref2]: [Phát hành Sublime Text 4](https://www.sublimetext.com/blog/articles/sublime-text-4)

[^ref3]: [Trình soạn thảo văn bản gọn nhẹ, thanh thoát sublime](https://www.luogu.com.cn/blog/acking/sublime)

[^ref4]: [Tích hợp Git trong Sublime Text](https://www.sublimetext.com/docs/git_integration.html)
