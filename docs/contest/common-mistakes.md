author: Estrella-Explore, H-J-Granger, orzAtalod, ksyx, Ir1d, Chrogeek, Enter-tainer, yiyangit, shuzhouliu, broken-paint, CarvingAn

Trang này chủ yếu liệt kê các lỗi thường gặp trong thi đấu lập trình.

## Lỗi do sự khác biệt về môi trường

-   Sử dụng đặc tả định dạng `%I64d` trong `scanf` hoặc `printf` trên Linux có thể dẫn đến lỗi định dạng nhập xuất.

## Lỗi gây ra CE (Lỗi biên dịch)

Nhóm lỗi này chủ yếu là lỗi từ vựng, cú pháp và ngữ nghĩa; nguyên nhân gây lỗi khá đơn giản và dễ sửa.

Ví dụ:

-   Lỗi chính tả như viết `int main()` thành `int mian()`.

-   Quên dấu chấm phẩy sau khi viết xong `struct` hoặc `class`.

-   Khai báo mảng quá lớn, sử dụng hàm không hợp lệ (trên OJ, chẳng hạn như đa luồng), hoặc hàm đã khai báo nhưng chưa định nghĩa, sẽ gây ra lỗi liên kết (linker error).

-   Kiểu tham số của hàm không khớp.

    -   Ví dụ: Khi sử dụng hàm `max` trong thư viện `<algorithm>`, truyền vào một tham số kiểu `int` và một tham số kiểu `long long`.

        ```cpp
        // query là hàm tự định nghĩa trả về kiểu long long
        printf("%lld\n", max(0, query(1, 1, n, l, r)));

        // Lỗi: không có instance nào của hàm nạp chồng "std::max" khớp với danh sách
        // đối số
        ```

-   Sử dụng `goto` và `switch-case` làm nhảy qua bước khởi tạo của một số biến cục bộ.

## Lỗi không gây CE nhưng gây Warning (Cảnh báo)

Khi mắc những lỗi này, chương trình tuy vẫn biên dịch được nhưng xác suất cao sẽ cho kết quả chạy sai. Những lỗi này sẽ được trình biên dịch chỉ ra khi biên dịch với cờ `-W{warningtype}`.

-   Nhầm lẫn giữa toán tử gán `=` và toán tử so sánh `==`.

    -   Ví dụ:

        ```cpp
        std::srand(std::time(nullptr));
        int n = std::rand();
        if (n = 1)
          printf("Yes");
        else
          printf("No");

        // Dù giá trị ngẫu nhiên của n là bao nhiêu, kết quả in ra chắc chắn là Yes
        // Cảnh báo: toán tử không hợp lệ: thực hiện phép gán hằng số trong ngữ cảnh
        // Boolean. Nên cân nhắc dùng "==".
        ```

    -   Nếu thực sự muốn dùng `=` trong câu lệnh vốn thường dùng `==` (ví dụ `while (foo = bar)`) mà không muốn nhận Warning, bạn có thể dùng **hai lớp ngoặc đơn**: `while ((foo = bar))`.

-   Lỗi phát sinh do thứ tự ưu tiên của toán tử.

    -   Ví dụ:

        ```cpp
        // Sai
        // std::cout << (1 << 1 + 1);
        // Đúng
        std::cout << ((1 << 1) + 1);

        // Cảnh báo: "<<": kiểm tra khả năng sai thứ tự ưu tiên toán tử; dùng dấu ngoặc
        // đơn để làm rõ thứ tự ưu tiên
        ```

-   Sử dụng từ khóa bổ trợ `static` không đúng cách.

-   Quên thêm toán tử lấy địa chỉ `&` khi đọc dữ liệu bằng `scanf`.

-   Kiểu tham số không khớp với đặc tả định dạng khi sử dụng `scanf` hoặc `printf`.

-   Dùng đồng thời phép toán bit và toán tử so sánh `==` mà không thêm ngoặc đơn.
    -   Ví dụ: `(x >> j) & 3 == 2`

-   Tràn số với hằng số nguyên (literal) kiểu `int`.

    -   Ví dụ: `long long x = 0x7f7f7f7f7f7f7f7f`, `1<<62`.

-   Không khởi tạo biến cục bộ.

    ???+ note "Điều gì xảy ra khi biến không được khởi tạo"
        Bài gốc: <https://loj.ac/d/3679> bởi @hly1204
        
        Ví dụ, trong C++ khi ta khai báo `int a;` mà không khởi tạo, đôi khi ta có thể nghĩ `a` là một giá trị "ngẫu nhiên" (thực ra có thể không phải ngẫu nhiên thực sự), hoặc coi nó như một giá trị cố định nào đó, nhưng thực tế không phải vậy.
        
        Trong đoạn mã kiểm thử đơn giản tại
        
        <https://wandbox.org/permlink/T2uiVe4n9Hg4EyWT>
        
        Mã nguồn là:
        
        ```cpp
        #include <iostream>
        
        int main() {
          int a;
          std::cout << std::boolalpha << (a < 0 || a == 0 || a > 0);
          return 0;
        }
        ```
        
        Trên một số trình biên dịch và môi trường khi bật tối ưu hóa, kết quả in ra là `false`.
        
        Nếu quan tâm, bạn có thể xem thêm tại <https://www.ralfj.de/blog/2019/07/14/uninit.html>; dù bài viết thử nghiệm bằng Rust, bản chất vẫn giống nhau.

-   Biến cục bộ trùng tên với biến toàn cục, dẫn đến biến toàn cục bị che khuất/ghi đè ngoài ý muốn. (Bật `-Wshadow` có thể kiểm tra loại lỗi này.)

-   Lỗi đầu ra phát sinh sau khi nạp chồng toán tử.
    -   Ví dụ:

        ```cpp
        // Ý định ban đầu: << đầu tiên là toán tử đã nạp chồng, biểu thị xuất dữ liệu;
        // << thứ hai là toán tử dịch bit, biểu thị dịch trái 1 đi 1 bit. Nhưng do quên
        // thêm ngoặc đơn, trình biên dịch hiểu << thứ hai cũng là toán tử xuất dữ liệu,
        // dẫn đến kết quả in ra khác với dự kiến. Sai: std::cout << 1 << 1; Đúng:
        std::cout << (1 << 1);
        ```

## Lỗi không gây CE và cũng không gây Warning

Trình biên dịch không thể phát hiện những lỗi này; bạn chỉ có thể tự kiểm tra và tìm ra.

### Lỗi dẫn đến WA (Kết quả sai)

-   Sau khi xử lý xong bộ test trước, trước khi đọc bộ test tiếp theo lại quên làm rỗng mảng.

-   Hàm đọc nhanh (fast I/O) không xử lý số âm.

-   Độ rộng bit của kiểu dữ liệu sử dụng không đủ, dẫn đến tràn số.
    -   Như câu nói quen thuộc "Ba năm OI thành công cốc, không khai báo `long long` đi gặp tổ tiên" mô tả. Thí sinh vì không khai báo `long long` (dùng kiểu `long long` cho số nguyên) ở đúng chỗ nên ra đáp án sai và mất điểm.

-   Khi lưu đồ thị, chỉ số đỉnh bắt đầu từ 0 nhưng đề bài cho các cạnh với hai đầu mút đánh số từ 1, khi đọc vào lại quên trừ đi 1.

-   Viết nhầm hoặc viết ngược dấu lớn/nhỏ (`>`/`<`).

-   Sau khi gọi `ios::sync_with_stdio(false);` lại dùng lẫn hai kiểu IO là `scanf/printf` và `std::cin/std::cout`, dẫn đến thứ tự nhập/xuất bị xáo trộn.

    -   Ví dụ:

        ```cpp
        // Ví dụ này minh họa hậu quả của việc dùng lẫn hai cách IO sau khi tắt đồng bộ
        // với stdio Khuyến nghị chạy từng bước để quan sát hiệu ứng
        #include <cstdio>
        #include <iostream>

        int main() {
          // Sau khi tắt đồng bộ, cin/cout sẽ dùng bộ đệm riêng thay vì đồng bộ đầu ra
          // sang bộ đệm của scanf/printf, từ đó giảm thời gian IO
          std::ios::sync_with_stdio(false);
          // Với cout, khi xuống dòng bằng '\n', nội dung được đưa vào bộ đệm chứ không
          // in ra ngay lập tức
          std::cout << "a\n";
          // '\n' của printf sẽ xả (flush) bộ đệm của printf, dẫn đến thứ tự đầu ra bị
          // lệch
          printf("b\n");
          std::cout << "c\n";
          // Khi chương trình kết thúc, bộ đệm của cout mới được xuất ra
          return 0;
        }
        ```

-   Lỗi do mở rộng macro mà không thêm dấu ngoặc đơn.

    -   Ví dụ: Macro dưới đây trả về giá trị không phải $4^2 = 16$ mà là $2+2\times 2+2 = 8$.

        ```cpp
        #define square(x) x* x
        printf("%d", square(2 + 2));
        ```

-   Lỗi tính toán khi cài đặt Hash mà không dùng `unsigned`.
    -   Phép dịch phải trên số âm sẽ điền bit 1 vào bit cao nhất. Xem thêm: [Toán tử bit](../lang/op.md#toán-tử-thao-tác-bit).

-   Không xóa hoặc không chú thích lại các câu lệnh in ra để debug.

-   Thêm nhầm dấu `;`.

    -   Ví dụ:

        ```cpp
        /* clang-format off */
        while (1);
            printf("OI Wiki!\n");
        ```

-   Đặt giá trị lính canh (sentinel) sai. Ví dụ: nút `0` của cây cân bằng.

-   Khi dùng `:` để khởi tạo biến trong hàm tạo (constructor) của lớp hoặc cấu trúc, thứ tự khai báo biến không phù hợp với quan hệ phụ thuộc khi khởi tạo.

    -   Thứ tự khởi tạo các biến thành viên phụ thuộc vào thứ tự khai báo của chúng trong lớp, không phụ thuộc vào thứ tự trong danh sách khởi tạo (initializer list). Xem mục "Thứ tự khởi tạo" tại [Constructor và danh sách khởi tạo thành viên](https://zh.cppreference.com/w/cpp/language/constructor).
    -   Ví dụ:

        ```cpp
        #include <iostream>

        class Foo {
         public:
          int a, b;

          // a sẽ được khởi tạo trước b, giá trị của nó không xác định
          Foo(int x) : b(x), a(b + 1) {}
        };

        int main() {
          Foo bar(1, 2);
          std::cout << bar.a << ' ' << bar.b;
        }

        // Kết quả có thể in ra: -858993459 1
        ```

-   Khi hợp nhất hai tập hợp trong DSU, không hợp nhất tổ tiên (gốc) của hai phần tử.

    -   Ví dụ:

        ```cpp
        f[a] = b;              // Sai
        f[find(a)] = find(b);  // Đúng
        ```

-   `freopen` sử dụng chế độ `a` để ghi nối tiếp (append).
    -   Môi trường chấm bài của CCF không xóa tệp đầu ra cũ; dùng `a` sẽ khiến máy chấm đọc cả kết quả của thí sinh trước đó và gây ra WA.

#### Khác biệt về ký tự xuống dòng

???+ warning "Cảnh báo"
    Trong các kỳ thi chính thức, ban tổ chức sẽ cố gắng đảm bảo môi trường làm bài của thí sinh giống với môi trường chấm bài cuối cùng.
    
    Nội dung mục này chỉ áp dụng cho các kỳ thi thử, v.v., và chúng tôi cũng khuyến nghị người ra đề cố gắng để dữ liệu tuân theo [Định dạng dữ liệu](problemsetting.md#định-dạng-của-dữ-liệu).

Các hệ điều hành khác nhau sử dụng các ký hiệu khác nhau để đánh dấu xuống dòng; dưới đây là ký tự xuống dòng của một số hệ thống phổ biến:

-   LF (biểu thị bằng `\n`): `Unix` hoặc các hệ thống tương thích `Unix`

-   CR+LF (biểu thị bằng `\r\n`): `Windows`

-   CR (biểu thị bằng `\r`): `Mac OS` phiên bản 9 trở về trước

Trong khi đó, C/C++ dùng chuỗi thoát `\n` để xuống dòng, điều này dễ khiến chúng ta lầm tưởng ký tự xuống dòng trong dữ liệu vào cũng luôn là `\n`, và chỉ đọc một ký tự để đại diện cho dấu xuống dòng, dẫn đến việc đọc thiếu hoặc sai lệch tệp đầu vào.

Dưới đây là các cách khắc phục:

-   Gọi `getchar()` nhiều lần cho đến khi đọc được ký tự mong muốn.

-   Dùng `cin` để đọc, **điều này có thể làm tăng hằng số thời gian của mã nguồn**.

-   Dùng `scanf("%s",str)` để đọc một string, sau đó lấy `str[0]` làm ký tự cần đọc.

-   Dùng `scanf(" %c",&c)` để lọc bỏ toàn bộ ký tự khoảng trắng.

### Lỗi dẫn đến kết quả không xác định (Undefined Behavior)

Hành vi không xác định (UB) sẽ dẫn đến kết quả khó lường, có thể là WA, RE, v.v. Trình biên dịch thường giả định chương trình của bạn không chứa hành vi không xác định, do đó có thể xảy ra tình trạng bật O2 và không bật O2 cho hành vi khác nhau.

-   Chia cho 0 (hoặc tìm nghịch đảo modulo của 0).

    ???+ warning "Ví dụ"
        ```cpp
        cout << x / 0 << endl;
        ```

-   Truy cập ngoài giới hạn mảng (chỉ số vượt biên).

    Ví dụ:

    -   Đặt giá trị khởi đầu của vòng lặp sai dẫn đến truy cập chỉ số `-1`.

    -   Mảng cạnh của đồ thị vô hướng không mở rộng kích thước gấp 2 lần.

    -   Segment Tree không cấp phát kích thước gấp 4 lần.

    -   Nhìn nhầm giới hạn dữ liệu, thiếu một chữ số 0.

    -   Ước lượng sai độ phức tạp không gian của thuật toán.

    -   Khi viết Segment Tree, gọi `pushup` hoặc `pushdown` tại nút lá.

        Cách làm đúng: không được vượt quá biên, nhớ kiểm tra lại mã nguồn để đảm bảo mọi chỉ số `x` được truy cập đều nằm trong phạm vi chỉ số đã định nghĩa.

-   Hàm có kiểu trả về (khác `main`) chạy đến cuối hàm mà không thực thi bất kỳ câu lệnh `return` nào.

    Ngay cả khi một nhánh có giá trị trả về nhưng nhánh khác lại không có, kết quả vẫn là không xác định.

    Bạn có thể thêm cờ `-Wall` vào tùy chọn biên dịch để kiểm tra xem trình biên dịch có đưa ra cảnh báo về hàm thiếu `return` hay không.

-   Cố gắng sửa đổi string literal.

    ???+ warning "Ví dụ"
        ```cpp
        char *p = "OI-wiki";
        p[0] = 'o';
        p[1] = 'i';
        ```

    Việc cố sửa đổi string literal như vậy sẽ gây ra **hành vi không xác định**; cần sử dụng kiểu dữ liệu **phù hợp** khác, chẳng hạn như `std::string` hoặc `char[]`.

-   Giải phóng nhiều lần hoặc giải tham chiếu (dereference) bất hợp pháp một vùng nhớ.

    Ví dụ:

    -   Giải tham chiếu con trỏ khi chưa khởi tạo.

    -   Vùng nhớ mà con trỏ trỏ tới đã được giải phóng.

        Khi sử dụng `erase`, `delete` hoặc `free`, cần chú ý không thao tác nhiều lần trên cùng một địa chỉ/đối tượng.

-   Cố gắng giải phóng một phần của khối bộ nhớ được cấp phát bởi `new []`.

    Ví dụ:

    ```cpp
    object *pool = new object[POOL_SIZE];

    object *pointer = pool + 10;

    // Báo lỗi!
    delete pointer;
    ```

    Thường gặp khi dùng memory pool để cấp phát trước cả một khối bộ nhớ lớn, rồi lại cố dùng `delete` hoặc `free()` để giải phóng từng đối tượng đơn lẻ lấy từ memory pool đó.

-   Giải tham chiếu con trỏ null / con trỏ treo (dangling/wild pointer).

    Đối với con trỏ null: nên kiểm tra trước bằng `p == nullptr` hoặc `!p`.

    Đối với con trỏ treo: có thể gán con trỏ thành `nullptr` ngay khi giải phóng để tránh lỗi.

-   Tràn số nguyên có dấu.

    Ví dụ ta có biểu thức `x+1 > x`.

    Kết quả bình thường phải là `true`, nhưng khi `x` là `INT_MAX` thì lại cho ra `false`; trường hợp này gọi là `signed integer overflow`.

    Có thể dùng kiểu dữ liệu lớn hơn (như `long long` hoặc `__int128`), hoặc kiểm tra tràn số. Nếu đảm bảo không có số âm, cũng có thể dùng kiểu số nguyên không dấu.

    Tràn số nguyên có dấu có thể ảnh hưởng đến tối ưu hóa của trình biên dịch, ví dụ đoạn mã:

    ```cpp
    int foo(int x) {
      if (x > x + 1) return 1;
      return 0;
    }
    ```

    Có thể bị trình biên dịch tối ưu trực tiếp thành:

    ```cpp
    int foo(int x) { return 0; }
    ```

    Vì trình biên dịch có thể giả định số nguyên có dấu không bao giờ tràn, nên `x > x + 1` không bao giờ xảy ra.

-   Sử dụng biến chưa được khởi tạo.

    ???+ warning "Ví dụ"
        ```cpp
        int foo(int a) {
          int t; /* Chưa khởi tạo */
          if (/* Sử dụng */ t > 3) return a;
          return 0;
        }
        ```

### Lỗi dẫn đến RE (Lỗi thực thi)

-   Quên xóa thao tác đọc/ghi tệp (trên một số OJ).

-   Lỗi hàm so sánh khi sắp xếp. `std::sort` yêu cầu hàm so sánh phải thỏa mãn thứ tự yếu nghiêm ngặt (strict weak ordering): `a<a` là `false`; nếu `a<b` là `true` thì `b<a` phải là `false`; nếu `a<b` là `true` và `b<c` là `true` thì `a<c` phải là `true`. Trong đó cần đặc biệt chú ý điều kiện thứ hai.
    Nếu không thỏa mãn các yêu cầu trên, khi sắp xếp rất dễ bị RE.
    Ví dụ, khi viết sắp xếp chẵn-lẻ cho Mo's Algorithm, viết như sau là sai:

    ```cpp
    bool operator<(const int a, const int b) {
      if (block[a.l] == block[b.l])
        return (block[a.l] & 1) ^ (a.r < b.r);
      else
        return block[a.l] < block[b.l];
    }
    ```

    Trong đoạn mã trên, `(block[a.l]&1)^(a.r<b.r)` không thỏa mãn điều kiện thứ hai vừa nêu.
    Sửa lại như sau mới đúng:

    ```cpp
    bool operator<(const int a, const int b) {
      if (block[a.l] == block[b.l])
        // Sai: không thỏa mãn yêu cầu thứ tự yếu nghiêm ngặt (strict weak ordering)
        // return (block[a.l] & 1) ^ (a.r < b.r);
        // Đúng
        return (block[a.l] & 1) ? (a.r < b.r) : (a.r > b.r);
      else
        return block[a.l] < block[b.l];
    }
    ```

-   Trên Windows, thiếu không gian ngăn xếp (stack) dẫn đến tràn ngăn xếp (stack overflow), Windows gửi tín hiệu SIGSEGV tới chương trình, chương trình dừng và trả về mã `3221225725` (tức `0xC00000FD`, được NTSTATUS định nghĩa là `STATUS_STACK_OVERFLOW`).  
    Nếu dùng trình biên dịch gcc, có thể thêm tùy chọn `-Wl,--stack=SIZE` khi biên dịch để chỉ định giới hạn kích thước ngăn xếp, trong đó `SIZE` là kích thước ngăn xếp tính bằng byte.

    Trên Linux, thiếu không gian ngăn xếp dẫn đến tràn ngăn xếp, Linux sẽ ghi đè lung tung vào `head_info` trong vùng nhớ stack/heap; thao tác này trong đại đa số trường hợp khiến chương trình thoát ngay lập tức và hiện thông báo như `段错误（核心已转储）/segmentation fault (core dumped)`.  
    Có thể dùng lệnh `ulimit -s SIZE` trong terminal để thay đổi giới hạn ngăn xếp của terminal hiện tại, trong đó `SIZE` là kích thước ngăn xếp tính bằng kilobyte (KB).  
    **Xin lưu ý: nếu bạn đặt giới hạn ngăn xếp quá lớn, đệ quy vô hạn có thể làm ngăn xếp đệ quy phình quá to và gây treo/sập hệ thống.**

### Lỗi dẫn đến TLE (Quá thời gian)

-   Chia để trị không kiểm tra điều kiện biên dẫn đến đệ quy vô hạn.

-   Vòng lặp vô hạn.

    -   Biến vòng lặp trùng tên.

    -   Chiều lặp bị ngược.

-   Khi chạy `BFS` không đánh dấu trạng thái đã được thăm.

-   Dùng mở rộng macro để viết min/max.

    Lỗi này sẽ làm tăng đáng kể thời gian chạy của chương trình, thậm chí ảnh hưởng trực tiếp đến độ phức tạp thời gian của mã nguồn. Rất thường gặp khi người mới học viết Segment Tree.

    Cách viết sai phổ biến như sau:

    ```cpp
    #define Min(x, y) ((x) < (y) ? (x) : (y))
    #define Max(x, y) ((x) > (y) ? (x) : (y))
    ```

    Viết như vậy tuy không sai về mặt logic đơn giản, nhưng nếu lấy max trực tiếp từ giá trị trả về của hàm, ví dụ `a = Max(func1(), func2())`, mà hàm đó chạy khá lâu, thì sẽ ảnh hưởng nặng nề đến hiệu năng chương trình; bởi sau khi mở rộng macro, biểu thức trở thành `a = func1() > func2() ? func1() : func2()`, gọi hàm tới 3 lần, nhiều hơn 1 lần so với hàm `max` thông thường. Lưu ý rằng nếu `func1()` mỗi lần trả về một kết quả khác nhau, cách viết `max` này còn gây ra kết quả sai. Ví dụ khi `func1()` là `return ++a;` với `a` là biến toàn cục.

    Ví dụ: đoạn mã sau sẽ bị đánh chặn xuống $\Theta(n)$ cho mỗi truy vấn và dẫn đến TLE.

    ```cpp
    #define max(x, y) ((x) > (y) ? (x) : (y))

    int query(int t, int l, int r, int ql, int qr) {
      if (ql <= l && qr >= r) {
        ++ti[t];  // Ghi lại số lần truy cập nút để tiện debug
        return vi[t];
      }

      int mid = (l + r) >> 1;
      if (mid >= qr) return query(lt(t), l, mid, ql, qr);
      if (mid < ql) return query(rt(t), mid + 1, r, ql, qr);
      return max(query(lt(t), l, mid, ql, qr), query(rt(t), mid + 1, r, ql, qr));
    }
    ```

-   Dùng toán tử `+` để nối thêm ký tự vào string `std::string`.

    Lỗi này sẽ tạo ra một biến `string` tạm thời, chỉnh sửa xong rồi mới gán lại vào biến ban đầu. Trình biên dịch không thể tối ưu hóa lỗi này, và khi dữ liệu lớn có thể làm suy giảm độ phức tạp thời gian.

    Cách viết sai thường gặp:

    ```cpp
    std::string a;
    char b = 'c';
    a = a + b;
    ```

    Khi thực thi đoạn mã này, chương trình trước tiên tạo một biến `string` tạm thời, sau đó chép giá trị của `a` vào biến tạm, thêm giá trị `b` vào cuối, rồi cuối cùng mới gán ngược lại vào `a`.

    Từ [kết quả hợp ngữ](https://godbolt.org/z/Eo9vn7or5) có thể thấy `a = a + b` gọi ba lần các chức năng của `std::__cxx11::basic_string`, lần lượt là `operator+`, `operator=` và tạo biến.

    Cách viết đúng phải là:

    ```cpp
    std::string a;
    char b = 'c';
    a += b;
    ```

    [Cách viết này](https://godbolt.org/z/eGh33Grf3) sẽ nối trực tiếp ký tự `b` vào string `a`, chỉ gọi một lần `operator+=`. Để so sánh hiệu năng chi tiết hơn, có thể tham khảo [Benchmark](https://quick-bench.com/q/JNDGl7HgOszNG-bo7AgVc42owv4).

-   Quên xóa thao tác đọc/ghi tệp (trên một số OJ).

-   Lặp đi lặp lại việc gọi hàm có độ phức tạp không phải $O(1)$ bên trong vòng lặp `for/while`. Về mặt chặt chẽ, điều này có thể làm thay đổi độ phức tạp thời gian.

-   Sai công thức tính điểm giữa hoặc điều kiện dừng khi thực hiện tìm kiếm nhị phân.

### Lỗi dẫn đến MLE (Quá bộ nhớ)

-   Khai báo mảng quá lớn.

    ??? note "Giải thích chi tiết các chỉ số chiếm dụng bộ nhớ trên Linux"
        > Bản tóm tắt nhanh: Nếu bạn khai báo một mảng tĩnh toàn cục cực lớn trong các kỳ thi thuộc hệ thống CCF, lúc này cần đặc biệt thận trọng. Bởi vì toàn bộ mảng do chương trình khai báo sẽ được tính hết vào mức chiếm dụng bộ nhớ (không giống phần lớn các nền tảng chấm bài trực tuyến chỉ tính phần thực sự sử dụng), trong một số trường hợp điều này thậm chí có thể khiến cả bài bị MLE.
        
        -   Về RSS và VSZ[^ref1][^ref2]
        
            1.  VSZ (Virtual Memory Size, kích thước bộ nhớ ảo)[^ref3]
        
                VSZ biểu thị **kích thước bộ nhớ ảo** của tiến trình, là tổng dung lượng không gian địa chỉ ảo mà tiến trình có thể truy cập, thường hiển thị theo đơn vị KB.
        
                Bộ nhớ ảo là một khái niệm logic, thường lớn hơn rất nhiều so với bộ nhớ vật lý thực tế sử dụng.
        
                Trên Linux có thể dùng lệnh `top` để xem thành phần chiếm dụng bộ nhớ của một tiến trình, trong đó cột `VIRT` chính là bộ nhớ ảo mà nó chiếm dụng.
        
                Bộ nhớ ảo thường bao gồm cả không gian địa chỉ mà tiến trình đã xin cấp phát nhưng chưa thực sự sử dụng; nói ngắn gọn, xin bao nhiêu thì bộ nhớ ảo xấp xỉ bấy nhiêu.
        
                Cần đặc biệt lưu ý rằng các nền tảng chấm bài trực tuyến thông thường chỉ thống kê mức chiếm dụng bộ nhớ vật lý. Tuy nhiên, **môi trường chấm bài của CCF thống kê bộ nhớ ảo**, nghĩa là nếu bạn khai báo một mảng tĩnh toàn cục lớn, dù chỉ dùng một phần nhỏ trong đó thì vẫn bị tính chiếm dụng một lượng không gian rất lớn.
            2.  RSS (Resident Set Size, kích thước tập thường trú)[^ref4]
        
                RSS biểu thị **kích thước bộ nhớ vật lý** mà tiến trình thực sự chiếm dụng, tức kích thước các khung trang (page frame) đang nằm trong RAM, thường hiển thị theo đơn vị KB.
        
                Tương tự, bạn cũng có thể dùng `top` để xem bộ nhớ vật lý của một tiến trình tại cột `RES`.
        
                RSS thường chỉ bao gồm phần đã thực sự được nạp vào bộ nhớ vật lý, tức là dùng thực tế bao nhiêu thì tính bấy nhiêu.
        -   Phân tích hành vi chiếm dụng bộ nhớ
        
            Giả sử khai báo mảng sau:
        
            ```cpp
            const int SIZE = 1e8;
            int arr[SIZE];  // Chiếm dung lượng: 4 byte * 100 triệu = 400 MB
            ```
        
            Đây là một mảng tĩnh, được cấp phát trong phân đoạn dữ liệu toàn cục. Mảng này không được khởi tạo tường minh nên thường được cấp phát trong phân đoạn BSS (nếu được khởi tạo tường minh, chẳng hạn toàn 0 hoặc giá trị khác, thì cấp phát trong phân đoạn DATA).
        
            -   Khi hoàn toàn không sử dụng mảng này (giả sử trình biên dịch không tối ưu hóa loại bỏ mảng)
        
                -   Bộ nhớ vật lý: Nếu mảng chưa từng được truy cập, cơ chế phân trang theo yêu cầu (Demand Paging) sẽ khiến các trang bộ nhớ chưa được nạp vào bộ nhớ vật lý. Bộ nhớ vật lý sẽ không tăng hoặc chỉ tăng rất ít (có thể do nạp một số trang siêu dữ liệu).
                -   Bộ nhớ ảo: Kích thước mảng sẽ được tính vào bộ nhớ ảo (tăng `400MB`), vì không gian địa chỉ ảo cho toàn bộ mảng đã được cấp phát.
            -   Khi chỉ sử dụng một phần mảng này
        
                Giả sử chỉ sử dụng một vài phần tử của mảng, ví dụ:
        
                ```cpp
                arr[0] = 1;
                arr[999999] = 2;
                ```
        
                -   Bộ nhớ ảo: Bộ nhớ ảo không thay đổi, vẫn là `400MB`.
                -   Bộ nhớ vật lý: Mỗi khi truy cập một phần tử của mảng, trang ảo tương ứng sẽ được nạp vào bộ nhớ vật lý. Giả sử kích thước trang (page size) của hệ thống là `4KB`, khi đó mỗi trang chứa $4 \text{KB} ÷ 4 \text{B} = 1024$ phần tử `int`. Truy cập mảng 2 lần có thể nạp 2 trang, tức là tăng khoảng $2 \times 4 \text{KB} = 8 \text{KB}$ bộ nhớ vật lý.
            -   Khi phần lớn mảng được sử dụng
        
                Giả sử gán giá trị cho $50,000,000$ phần tử đầu tiên của mảng:
        
                ```cpp
                for (int i = 0; i < 50000000; ++i) {
                  arr[i] = i;
                }
                ```
        
                -   Bộ nhớ ảo (VSZ): VSZ vẫn là `400MB`, không thay đổi.
                -   Bộ nhớ vật lý (RSS): Lúc này là truy cập liên tiếp ($50,000,000$ phần tử được truy cập nằm liền kề nhau về mặt địa chỉ bộ nhớ), số trang cần nạp là $\left\lceil \dfrac{50,000,000}{1024} \right\rceil = 48,829$ trang.
        
                    Giả sử mỗi trang có kích thước `4KB`, tổng cộng $48,829 \times 4 \text{KB} \approx 190 \text{MB}$, bộ nhớ vật lý tăng lên khoảng `190MB`.
        
                    Lưu ý: Nếu khi gán giá trị cho mảng mà các chỉ số là ngẫu nhiên, mức chiếm dụng bộ nhớ vật lý sẽ chênh lệch khá lớn so với dự đoán (vì việc nạp trang bộ nhớ dựa theo địa chỉ, nên gán ngẫu nhiên sẽ làm nạp rất nhiều trang bộ nhớ).
        
                Tóm tắt ngắn gọn: Khi tỷ lệ phần được truy cập tăng lên, bộ nhớ vật lý tiến dần về bộ nhớ ảo (giả sử không có thu hồi trang).
-   Chèn quá nhiều phần tử vào các container của STL.

    -   Thường là do bị lặp vô hạn trong một vòng lặp có thao tác chèn phần tử vào STL.

    -   Cũng có khả năng bị test đánh chặn.

### Lỗi làm hằng số thời gian quá lớn

-   Khi định nghĩa modulo, không khai báo nó là hằng số (`const`).

    -   Ví dụ:

        ```cpp
        // int mod = 998244353;      // Sai
        const int mod = 998244353;  // Đúng, giúp trình biên dịch xử lý như hằng số
        ```

-   Sử dụng đệ quy không cần thiết (không tính đệ quy đuôi).

-   Khi chuyển đệ quy sang vòng lặp (khử đệ quy), lại đưa thêm nhiều phép tính dư thừa vào.

### Lỗi chỉ gây ảnh hưởng khi chạy cục bộ trên máy cá nhân

-   Các lỗi có thể xảy ra khi thao tác tệp:

    -   Khi sinh test/chấm đối chứng (stress test), chưa đóng con trỏ tệp `fclose(fp)` mà đã gán tiếp `fp = fopen()`. Điều này khiến tiến trình xuất hiện nhiều con trỏ tệp bị treo/rò rỉ.

    -   Tên tệp trong `freopen()` thiếu đuôi `.in`/`.out`.

-   Quên `delete` hoặc `free` sau khi sử dụng bộ nhớ trên heap.

## Tài liệu tham khảo và chú thích

[^ref1]: [What is RSS and VSZ in Linux memory management - Stack Overflow](https://stackoverflow.com/questions/7880784/what-is-rss-and-vsz-in-linux-memory-management)

[^ref2]: [Need explanation on Resident Set Size/Virtual Size - Stack Overflow](https://unix.stackexchange.com/questions/35129/need-explanation-on-resident-set-size-virtual-size)

[^ref3]: [Bộ nhớ ảo](https://zh.wikipedia.org/wiki/%E8%99%9A%E6%8B%9F%E5%86%85%E5%AD%98)

[^ref4]: [Kích thước tập thường trú (RSS)](https://zh.wikipedia.org/wiki/%E5%B8%B8%E9%A9%BB%E9%9B%86%E5%A4%A7%E5%B0%8F)
