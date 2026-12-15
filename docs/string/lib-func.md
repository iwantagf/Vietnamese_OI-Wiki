author: Frankaiyou, henrytbtrue, zymooll

## Thư viện chuẩn C

Thư viện chuẩn C thao tác với mảng ký tự `char[]`/`const char*`.

Tham khảo: [fprintf](https://zh.cppreference.com/w/c/io/fprintf), [fscanf](https://zh.cppreference.com/w/c/io/fscanf), [String byte kết thúc bằng ký tự null](https://zh.cppreference.com/w/c/string/byte)

-   `printf("%s", s)`: dùng `%s` để in ra một string (mảng ký tự).
-   `scanf("%s", s)`: dùng `%s` để đọc vào một string (mảng ký tự).
-   `sscanf(const char *__source, const char *__format, ...)`: đọc biến từ string `__source`, ví dụ `sscanf(str,"%d",&a)`.
-   `sprintf(char *__stream, const char *__format, ...)`: xuất nội dung trong string `__format` vào `__stream`, ví dụ `sprintf(str,"%d",i)`.
-   `strlen(const char *str)`: trả về số ký tự tính từ `str[0]` cho đến `'\0'`. Lưu ý, khi chưa bật tối ưu O2, nếu đặt thao tác này trong điều kiện vòng lặp thì độ phức tạp sẽ là $\Theta(N)$.
-   `strcmp(const char *str1, const char *str2)`: so sánh `str1` và `str2` theo thứ tự từ điển; nếu `str1` nhỏ hơn theo thứ tự từ điển thì trả về giá trị âm, hai string giống nhau trả về `0`, còn `str1` lớn hơn theo thứ tự từ điển thì trả về giá trị dương. Lưu ý, đừng mặc nhiên cho rằng giá trị trả về chỉ có ba loại `0`, `1`, `-1`; trên các nền tảng khác nhau giá trị trả về đều tuân theo dấu âm/dương, nhưng không phải lúc nào cũng là `0`, `1`, `-1`.
-   `strcpy(char *str, const char *src)`: sao chép các ký tự trong `src` vào `str`, `str` và `src` đều là con trỏ đầu của mảng ký tự, giá trị trả về là `str`, khi sao chép có bao gồm cả ký tự kết thúc null `'\0'`.
-   `strncpy(char *str, const char *src, size_t cnt)`: sao chép tối đa `cnt` ký tự vào `str`; nếu `src` kết thúc mà số lượng chưa đạt `cnt` thì ghi thêm ký tự null vào `str` cho đến khi ghi đủ tổng cộng `cnt` ký tự. Nếu trong `cnt` ký tự đầu tiên của `src` không có `'\0'`, thì `str` sẽ không kết thúc bằng `'\0'`.
-   `strcat(char *str1, const char *str2)`: nối `str2` vào cuối `str1`, thay thế `'\0'` ở cuối `str1` bằng `*str2`, trả về `str1`.
-   `strstr(const char *str1, const char *str2)`: nếu `str2` là substring của `str1`, trả về địa chỉ lần xuất hiện đầu tiên của `str2` trong `str1`; nếu `str2` không phải là substring của `str1`, trả về `NULL`.
-   `strchr(const char *str, int c)`: tìm vị trí xuất hiện đầu tiên của ký tự `c` trong string `str` và trả về địa chỉ của vị trí này. Nếu không tìm thấy ký tự đó thì trả về `NULL`.
-   `strrchr(const char *str, int c)`: tìm vị trí xuất hiện cuối cùng của ký tự `c` trong string `str` và trả về địa chỉ của vị trí này. Nếu không tìm thấy ký tự đó thì trả về `NULL`.

## Thư viện chuẩn C++

Thư viện chuẩn C++ thao tác với đối tượng string [`std::string`](../lang/csl/string.md), đồng thời cũng cung cấp khả năng tương thích với mảng ký tự.

Tham khảo: [std::basic\_string](https://zh.cppreference.com/w/cpp/string/basic_string), [std::basic\_string\_view](https://zh.cppreference.com/w/cpp/string/basic_string_view)

-   Nạp chồng toán tử cộng `+`: khi một bên của `+` là `string` và bên còn lại thuộc kiểu `string/char/char[]/const char*`, có thể nối hai biến này lại và trả về string sau khi nối (`string`).
-   Toán tử gán `=`: vế phải có thể là `const string/string/const char*/char*`.
-   Toán tử truy cập `[cur]` trả về tham chiếu tới vị trí `cur`.
-   Hàm truy cập `data()/c_str()` trả về một con trỏ `const char*` có nội dung giống với `string` đó.
-   Hàm dung lượng `size()` trả về số lượng ký tự của string.
-   `find(ch, start = 0)` tìm và trả về vị trí của ký tự `ch` bắt đầu từ `start`; `rfind(ch)` bắt đầu từ cuối string, tìm và trả về vị trí của ký tự `ch` đầu tiên tìm thấy (tất cả đều đánh số từ `0`) (nếu không tìm thấy, trả về `std::string::npos`).
-   `substr(start, len)` có thể cắt một substring có độ dài `len` từ vị trí `start` (đánh số từ `0`) của string (khi khuyết `len` thì cắt đến cuối string).
-   `append(s)` nối thêm `s` vào cuối string.
-   `append(s, pos, n)` nối `n` ký tự bắt đầu từ vị trí `pos` trong string `s` vào cuối string hiện tại.
-   `replace(pos, n, s)` xóa `n` ký tự bắt đầu từ vị trí `pos`, sau đó chèn string `s` vào vị trí `pos`.
-   `erase(pos, n)` xóa `n` ký tự bắt đầu từ vị trí `pos`.
-   `insert(pos, s)` chèn string `s` vào vị trí `pos`.
-   `std::string` nạp chồng các toán tử so sánh logic, độ phức tạp là $\Theta(N)$.
