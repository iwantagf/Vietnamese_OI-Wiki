Trang này giới thiệu một số trạng thái/đối tượng/hàm chung, một số cách dùng và lưu ý của checker/interactor/validator trong Testlib. Vui lòng đọc kỹ toàn bộ nội dung trang này trước khi đọc các trang khác.

## Trạng thái chung

| Kết quả            | Bí danh Testlib | Ý nghĩa                                                                                                                                                                                                                                                                                     |
| ------------------ | --------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Ok                 | `_ok`           | Đáp án chính xác.                                                                                                                                                                                                                                                                           |
| Wrong Answer       | `_wa`           | Đáp án sai.                                                                                                                                                                                                                                                                                 |
| Presentation Error | `_pe`           | Lỗi định dạng đáp án. Lưu ý nhiều OJ bao gồm Codeforces không phân biệt PE và WA.                                                                                                                                                                                                           |
| Partially Correct  | `_pc(score)`    | Đáp án đúng một phần. Chỉ dành cho các test có điểm thành phần, trong đó `score` là một số nguyên không âm, từ $0$ (không có điểm) đến $100$ (điểm tối đa có thể). (`quitf+_pc` chỉ dùng để tương thích ngược với pascal-testlib cũ; nếu muốn trả về điểm thành phần, nên dùng `quitp`[^1]) |
| Fail               | `_fail`         | Trong validator biểu thị dữ liệu đầu vào không hợp lệ, không vượt qua kiểm tra.<br>Trong checker biểu thị lỗi nội bộ của chương trình, đáp án chuẩn bị sai hoặc kết quả của thí sinh tốt hơn đáp án chuẩn, cần giám khảo/người ra đề chú ý. (tức là đề bài bị lỗi)                          |

Thông thường giá trị trả về của chương trình biểu thị kết quả, nhưng cũng có một số phương pháp khác: tạo một tệp xml đầu ra, xuất thông tin ra stdout hoặc vị trí khác... tất cả đều được thực hiện thông qua hàm `quitf` trong bảng hàm bên dưới.

## Đối tượng chung

| Đối tượng | Ý nghĩa                   |
| --------- | ------------------------- |
| `inf`     | Luồng tệp đầu vào         |
| `ouf`     | Luồng đầu ra của thí sinh |
| `ans`     | Luồng đầu ra tham khảo    |

## Hàm chung

Hàm không phải thành viên:

| Lời gọi                                                                                         | Ý nghĩa                                                                                                                                                                                                                                                                                                                                        |
| ----------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `void registerTestlibCmd(int argc, char* argv[])`                                               | Đăng ký chương trình làm checker                                                                                                                                                                                                                                                                                                               |
| `void registerInteraction(int argc, char* argv[])`                                              | Đăng ký chương trình làm interactor                                                                                                                                                                                                                                                                                                            |
| `void registerValidation()`/`void registerValidation(int argc, char* argv[])`                   | Đăng ký chương trình làm validator                                                                                                                                                                                                                                                                                                             |
| `void registerGen(int argc, char* argv[], int randomGeneratorVersion)`                          | Đăng ký chương trình làm generator<br>`randomGeneratorVersion` được khuyến nghị là `1`                                                                                                                                                                                                                                                         |
| `void quit(TResult verdict, string message)`/`void quitf(TResult verdict, string message, ...)` | Kết thúc chương trình, trả về `verdict`, xuất `message`                                                                                                                                                                                                                                                                                        |
| `void quitif(bool condition, TResult verdict, string message, ...)`                             | Nếu `condition` đúng, gọi `quitf(verdict, message, ...)`                                                                                                                                                                                                                                                                                       |
| `void quitp(F points, string message, ...)`                                                     | Kết thúc chương trình, trả về điểm thành phần. Phần lớn các OJ (như Luogu, UOJ) yêu cầu `points` cung cấp một số thực trong $[0,1]$, biểu thị tỷ lệ phần trăm điểm đạt được; cũng có một số OJ (như Lyrio) yêu cầu `points` cung cấp một số thực trong $[0,100]$ (OJ sẽ tự động bỏ phần thập phân), biểu thị điểm của test theo thang điểm 100 |

Hàm thành viên của luồng:

| Lời gọi                                                                                                                                                           | Ý nghĩa                                                                                                                                                                                                        |
| ----------------------------------------------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `char readChar()`                                                                                                                                                 | Đọc một ký tự                                                                                                                                                                                                  |
| `char readChar(char c)`                                                                                                                                           | Đọc một ký tự, bắt buộc phải là `c`                                                                                                                                                                            |
| `char readSpace()`                                                                                                                                                | Tương đương với `readChar(' ')`                                                                                                                                                                                |
| `string readToken()`/`string readWord()`                                                                                                                          | Đọc một string, dừng lại khi gặp ký tự khoảng trắng (dấu cách, Tab, EOLN, v.v.)                                                                                                                                |
| `string readToken(string regex)`/`string readWord(string regex)`                                                                                                  | Đọc một string, bắt buộc phải khớp với `regex`                                                                                                                                                                 |
| `long long readLong()`                                                                                                                                            | Đọc một số nguyên 64-bit                                                                                                                                                                                       |
| `long long readLong(long long L, long long R)`                                                                                                                    | Đọc một số nguyên 64-bit, bắt buộc nằm trong $[L,R]$                                                                                                                                                           |
| `vector<long long> readLongs(int n, long long L, long long R)`                                                                                                    | Đọc $n$ số nguyên 64-bit, tất cả đều phải nằm trong $[L,R]$                                                                                                                                                    |
| `int readInt()`/`int readInteger()`                                                                                                                               | Đọc một số nguyên 32-bit                                                                                                                                                                                       |
| `int readInt(int L, int R)`/`int readInteger(L, R)`                                                                                                               | Đọc một số nguyên 32-bit, bắt buộc nằm trong $[L,R]$                                                                                                                                                           |
| `vector<int> readInts(int n, int L, int R)`/`vector<int> readIntegers(int n, int L, int R)`                                                                       | Đọc $n$ số nguyên 32-bit, tất cả đều phải nằm trong $[L,R]$                                                                                                                                                    |
| `double readReal()`/`double readDouble()`                                                                                                                         | Đọc một số thực dấu phẩy động độ chính xác kép                                                                                                                                                                 |
| `double readReal(double L, double R)`/`double readDouble(double L, double R)`                                                                                     | Đọc một số thực dấu phẩy động độ chính xác kép, bắt buộc nằm trong $[L,R]$                                                                                                                                     |
| `double readStrictReal(double L, double R, int minPrecision, int maxPrecision)`/`double readStrictDouble(double L, double R, int minPrecision, int maxPrecision)` | Đọc một số thực dấu phẩy động độ chính xác kép, bắt buộc nằm trong $[L,R]$, số chữ số thập phân phải nằm trong $[minPrecision,maxPrecision]$, không được sử dụng các định dạng bất thường như ký pháp khoa học |
| `string readString()`/`string readLine()`                                                                                                                         | Đọc một dòng (bao gồm cả ký tự xuống dòng), đồng thời di chuyển con trỏ luồng đến đầu dòng tiếp theo                                                                                                           |
| `string readString(string regex)`/`string readLine(string regex)`                                                                                                 | Đọc một dòng, bắt buộc phải khớp với `regex`                                                                                                                                                                   |
| `void readEoln()`                                                                                                                                                 | Đọc EOLN (trên môi trường Linux đọc `LF`, trên môi trường Windows đọc `CR LF`)                                                                                                                                 |
| `void readEof()`                                                                                                                                                  | Đọc EOF                                                                                                                                                                                                        |
| `void quit(TResult verdict, string message)`/`void quitf(TResult verdict, string message, ...)`                                                                   | Kết thúc chương trình, nếu `Stream` là `ouf` thì trả về `verdict`, ngược lại trả về `_fail`; xuất `message`                                                                                                    |
| `void quitif(bool condition, TResult verdict, string message, ...)`                                                                                               | Nếu `condition` đúng, gọi `quitf(verdict, message, ...)`                                                                                                                                                       |

Còn tiếp……

## Biểu thức chính quy tối giản

Một phần trong các hàm nhập ở trên cho phép sử dụng tính năng "biểu thức chính quy tối giản", như sau:

-   Tập ký tự. Ví dụ `[a-z]` biểu thị tất cả các chữ cái tiếng Anh viết thường, `[^a-z]` biểu thị bất kỳ ký tự nào ngoại trừ chữ cái tiếng Anh viết thường.
-   Phạm vi. Ví dụ `[a-z]{1,5}` biểu thị một string có độ dài trong phạm vi $[1,5]$ và chỉ chứa các chữ cái tiếng Anh viết thường.
-   Toán tử "hoặc". Ví dụ `mike|john` biểu thị một trong hai `mike` hoặc `john`.
-   Toán tử "tùy chọn". Ví dụ `-?[1-9][0-9]{0,3}` biểu thị số nguyên khác 0 trong phạm vi $[-9999,9999]$ (chú ý dấu trừ tùy chọn đó).
-   Toán tử "lặp". Ví dụ `[0-9]*` biểu thị không hoặc nhiều chữ số, `[0-9]+` biểu thị một hoặc nhiều chữ số.
-   Lưu ý rằng biểu thức chính quy ở đây là "tham lam" ("lặp" sẽ khớp nhiều nhất có thể). Ví dụ `[0-9]?1` sẽ không khớp với `1` (vì `[0-9]?` đã khớp với `1`, dẫn đến ký tự `1` còn lại trong mẫu không thể khớp được).

## Include testlib.h đầu tiên

Hãy đảm bảo testlib.h là tệp tiêu đề **đầu tiên** bạn include, Testlib sẽ ghi đè/vô hiệu hóa (thông qua xung đột tên) một số hàm liên quan đến ngẫu nhiên (như `random()`), đảm bảo kết quả ngẫu nhiên không phụ thuộc vào môi trường, điều này rất quan trọng đối với generator, [trang generator](./generator.md) sẽ giải thích chi tiết vấn đề này.

## Sử dụng bí danh cho mục đọc

Khuyến nghị truyền thêm một tham số `string` vào cuối các lời gọi có giới hạn như `readInt/readInteger/readLong/readDouble/readWord/readToken/readString/readLine`, tức là bí danh của mục đang đọc, để thông báo lỗi dễ đọc hơn. Ví dụ dùng `inf.readInt(1, 100, "n")` thay vì `inf.readInt(1, 100)`, thông báo lỗi sẽ là `FAIL Integer parameter [name=n] equals to 0, violates the range [1, 100]`.

## Sử dụng `ensuref/ensure()`

Hai hàm này dùng để kiểm tra xem điều kiện có đúng hay không (tương tự như `assert()`). Ví dụ kiểm tra $x_i \neq y_i$, chúng ta có thể dùng

```cpp
ensuref(x[i] != y[i], "Graph can't contain loops");
```

Cũng có thể sử dụng các placeholder kiểu C như

```cpp
ensuref(s.length() % 2 == 0,
        "String 's' should have even length, but s.length()=%d",
        int(s.length()));
```

Nó có một phiên bản rút gọn `ensure()`, chúng ta có thể dùng trực tiếp `ensure(x> y)` mà không cần thêm nội dung giải thích (cũng không hỗ trợ thêm nội dung giải thích), nếu điều kiện không thỏa mãn thông báo lỗi sẽ là `FAIL Condition failed: "x > y"`. Trong nhiều trường hợp, loại thông báo lỗi thiếu giải thích này rất thiếu thân thiện, vì vậy chúng ta thường dùng `ensuref()` kèm theo giải thích thay vì dùng `ensure()`.

???+ warning "Warning"
    Lưu ý sự khác biệt giữa `ensuref/ensure()` toàn cục và thành viên
    
    Hàm toàn cục `::ensuref/ensure()` thường được dùng trong generator và validator, nếu kiểm tra thất bại sẽ thống nhất trả về `_fail`.
    
    Hàm thành viên `InStream::ensuref/ensure()` thường dùng để phán đoán đầu ra của thí sinh và chương trình tham khảo có hợp lệ hay không. Khi `InStream` là `ouf`, trả về `_wa`; khi là `inf` (thông thường không kiểm tra dữ liệu đầu vào trong checker, việc này nên làm trong validator) hoặc `ans`, trả về `_fail`. Xem chi tiết tại [Checker - Viết hàm readAns](./checker.md#cài-đặt-tốt).

**Bài viết này chủ yếu được dịch và tổng hợp từ loạt bài [Testlib - Codeforces](https://codeforces.com/testlib). Kho lưu trữ GitHub của `testlib.h` là [MikeMirzayanov/testlib](https://github.com/MikeMirzayanov/testlib).**

[^1]: [Liên kết issue](https://github.com/MikeMirzayanov/testlib/issues/115#issuecomment-863414940)
