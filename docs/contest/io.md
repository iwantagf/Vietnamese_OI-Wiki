author: Marcythm, YZircon, Chaigidel, Tiger3018, voidge, H-J-Granger, ouuan, Enter-tainer, lcfsih, Xeonacid, Ir1d

Bài viết này sẽ giới thiệu cách tối ưu hóa I/O dựa trên luồng (stream-based I/O) và I/O theo phong cách C.

???+ note "Lưu ý"
    Tốc độ thực tế của I/O dựa trên luồng và I/O theo phong cách C sẽ có sự thay đổi nhất định tùy thuộc vào môi trường (như trình biên dịch, hệ điều hành và thông số phần cứng). Nếu muốn phân tích sâu hơn, hãy lấy kết quả thực nghiệm làm chuẩn. Tuy nhiên cần chú ý kiểm soát biến số trong thực nghiệm để tránh việc nhiều biến tác động dẫn đến kết luận sai lệch.

## I/O dựa trên luồng

Đối với I/O dựa trên luồng (như `std::cin` và `std::cout`), phương pháp tối ưu thường dùng nhất là tắt đồng bộ với luồng C và hủy liên kết giữa luồng nhập và luồng xuất.

### Tắt đồng bộ

Sử dụng hàm [`std::ios::sync_with_stdio(false)`](https://en.cppreference.com/w/cpp/io/ios_base/sync_with_stdio) để tắt đồng bộ với luồng C. Để tương thích với C, tức là để đảm bảo chương trình không bị lộn xộn khi sử dụng đồng thời `printf` và `std::cout`, C++ thực hiện đồng bộ hai loại luồng này. Các luồng C++ được đồng bộ được đảm bảo an toàn luồng (thread-safe).

Đây thực chất là biện pháp thận trọng mà C++ áp dụng để giữ tính tương thích. Nếu bật đồng bộ, trong mỗi thao tác I/O, luồng C++ sẽ ngay lập tức áp dụng thao tác đó vào bộ đệm (buffer) C tương ứng; nhưng nếu mã nguồn không liên quan đến I/O phong cách C thì thao tác này là dư thừa. Do đó, có thể tắt đồng bộ với luồng C trước khi thực hiện các thao tác I/O, nhưng sau khi làm vậy cần lưu ý rằng trong phần mã nguồn tiếp theo không được dùng đồng thời `std::cin` và `scanf`, cũng không được dùng đồng thời `std::cout` và `printf`; tuy nhiên vẫn có thể dùng đồng thời `std::cin` và `printf`, hoặc dùng đồng thời `scanf` và `std::cout`.

### Hủy liên kết

Sử dụng hàm [`tie()`](https://en.cppreference.com/w/cpp/io/basic_ios/tie) để hủy liên kết giữa luồng nhập và luồng xuất.

Mặc định, `std::cin` được liên kết với `&std::cout`, nên mỗi lần nhập có định dạng đều phải gọi `std::cout.flush()` để xả bộ đệm xuất, điều này làm tăng gánh nặng I/O. Có thể dùng `std::cin.tie(nullptr)` để hủy liên kết, giúp tăng tốc độ thực thi hơn nữa.

???+ warning "Lưu ý"
    Khi sử dụng không được lược bỏ tham số mà viết là `std::cin.tie()`, làm vậy sẽ không hủy liên kết mà trả về luồng xuất đang liên kết với `std::cin`. Ngoài ra cũng không cần thực hiện `std::cout.tie(nullptr)`, vì mặc định không có luồng xuất nào khác liên kết với `std::cout`.

### Cài đặt

```cpp
std::ios::sync_with_stdio(false);
std::cin.tie(nullptr);
```

???+ note "Lưu ý"
    Sau khi thực hiện hai thao tác trên, trong chương trình bắt buộc phải `flush` thủ công để đảm bảo nội dung hiển thị từ `std::cout` xuất hiện trước `std::cin`. Nguyên nhân là trong trường hợp này, khi gọi `std::cin`, `std::cout` sẽ không tự động xả bộ đệm. Ví dụ:
    
    ```cpp
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout << "Please input your name: "
              << std::flush;  // Hoặc: std::endl;
                              // Vì mỗi lần gọi std::endl đều sẽ flush bộ đệm xuất, còn \n
                              // thì không.
    // Nếu bỏ std::flush, thông báo nhắc sẽ không hiển thị trước khi nhập tên
    std::cin >> name;
    ```

## I/O theo phong cách C

`scanf` và `printf` vẫn còn dư địa để cải thiện hiệu năng, các phương pháp cải thiện đều dựa trên việc chuyển đổi giữa số nguyên và chuỗi ký tự.

???+ note "Lưu ý"
    Các tối ưu hóa đọc và xuất được giới thiệu trong trang này đều nhắm vào dữ liệu kiểu số nguyên. Việc tối ưu hóa đọc và xuất số thực dấu phẩy động rất phức tạp; về tối ưu hóa đọc có thể tham khảo [thuật toán Bellerophon](https://dl.acm.org/doi/10.1145/93542.93557), về tối ưu hóa xuất có thể tham khảo [thuật toán Ryū](https://dl.acm.org/doi/10.1145/3192366.3192369).

### Thiết kế cài đặt

???+ note "Lưu ý"
    Các phương pháp tối ưu hiện tại tập trung vào việc tăng tốc I/O, còn trong quá trình chuyển đổi dữ liệu đều dùng phương pháp ngây thơ, chưa tận dụng hết đặc tính phần cứng. Ngày nay phần lớn CPU kiến trúc x86 đều hỗ trợ tập lệnh AVX2, có thể tận dụng SIMD để tăng tốc chuyển đổi giữa số nguyên và chuỗi ký tự. Các hàm thư viện chuẩn chưa sử dụng tối ưu hóa SIMD, chẳng hạn [cài đặt](https://github.com/gcc-mirror/gcc/blob/releases/gcc-14.3.0/libstdc%2B%2B-v3/include/bits/charconv.h#L81) của libstdc++ chuyển đổi hai chữ số liên tiếp mỗi lần và tra bảng để đổi thành ký tự, do đó tối ưu hóa quá trình chuyển đổi dữ liệu cũng có thể mang lại lợi ích. Tuy nhiên trong phạm vi thi đấu, các phương pháp tối ưu được đề cập trong bài viết này đã đủ đáp ứng phần lớn các tình huống.

#### Tối ưu hóa đọc

Mỗi số nguyên gồm hai phần là dấu và chữ số, trong đó phần dấu luôn đứng trước phần chữ số, nên trước tiên sẽ đọc phần dấu. Đối với phần dấu, dấu `+` của số nguyên dương thường được lược bỏ và không ảnh hưởng đến giá trị của các chữ số phía sau, còn dấu `-` không thể lược bỏ nên cần kiểm tra. Nếu đầu vào không chứa số nguyên âm, có thể lược bỏ phần kiểm tra này. Đối với phần chữ số, chỉ gồm các chữ số từ 0 đến 9, do đó khi đọc phải ký tự không được phép tồn tại trong số nguyên (thường là khoảng trắng), có thể kết luận số nguyên này đã được đọc xong.

Do khi đọc ta đọc các chữ số từ trái sang phải, vừa khéo có thể áp dụng thuật toán Horner (Tần Cửu Thiều) để chuyển đổi thành số nguyên, nên có thể vừa đọc vừa chuyển đổi.

Trong quá trình đọc phần chữ số, cần kiểm tra xem ký tự đọc vào có phải là ký tự chữ số thập phân hay không. Có thể kiểm tra đơn giản bằng điều kiện `ch >= '0' && ch <= '9'`, hoặc sử dụng hàm [`isdigit()`](https://en.cppreference.com/w/cpp/string/byte/isdigit).

#### Tối ưu hóa xuất

Khi xuất cần chuyển đổi số nguyên thành chuỗi ký tự, thông thường áp dụng thuật toán ngây thơ, tức là tính trực tiếp từng chữ số của số nguyên từ hàng thấp đến hàng cao, chuyển thành ký tự rồi in theo thứ tự ngược lại.

### Chi tiết cài đặt

#### Vấn đề tràn số nguyên

Trong quá trình cài đặt cần chú ý vấn đề tràn số nguyên. Ví dụ, trong tối ưu hóa xuất, việc lấy số đối một cách không phù hợp đối với giá trị nhỏ nhất của kiểu số nguyên sẽ vượt quá giá trị lớn nhất mà kiểu số nguyên đó biểu diễn được, điều này có thể dẫn đến xuất sai. Khi đọc giá trị nhỏ nhất của kiểu số nguyên cũng có thể xảy ra tràn số tương tự, nhưng trong trường hợp đó có thể không dẫn đến đọc sai dữ liệu, do giá trị thu được sau khi tràn số có thể bằng đúng giá trị đầu vào thực tế.

Tràn số nguyên có dấu là hành vi không xác định (undefined behavior); khi cài đặt có thể tận dụng tính chất làm tròn về 0 của phép chia số nguyên âm trong ngôn ngữ C để tránh vấn đề trên. Tuy nhiên, nếu không cần nhập xuất số âm, hoặc không thể có trường hợp nhập xuất giá trị nhỏ nhất của kiểu số nguyên này, thì vấn đề này sẽ không xảy ra.

#### Nâng cao tính tổng quát của cài đặt

Nếu chương trình sử dụng biến số nguyên thuộc nhiều kiểu khác nhau, có thể cần cài đặt nhiều hàm nhập xuất khác kiểu nhưng giống nhau về logic. Khi đó có thể sử dụng [`template`](https://en.cppreference.com/w/cpp/language/templates.html) trong C++ để cài đặt thống nhất các hàm nhập xuất tối ưu cho nhiều kiểu số nguyên khác nhau. Ví dụ, theo chuẩn C++11 sử dụng

```cpp
template <typename T>
typename std::enable_if<std::is_integral<T>::value &&
                        std::is_signed<T>::value>::type
read(T &x);
```

hoặc theo chuẩn C++20 sử dụng

```cpp
template <std::signed_integral T>
void read(T &x);
```

để định nghĩa hàm.

Để thuận tiện cho việc theo dõi, các cài đặt ở phần sau giả định chỉ cần đọc số nguyên kiểu `int`; những cài đặt này đã đủ đáp ứng nhu cầu của hầu hết các bài toán.

### Cài đặt

Các cài đặt phổ biến chỉ khác nhau ở hàm đọc và xuất được sử dụng, còn logic ở phần chuyển đổi số nguyên đều giống nhau. Dưới đây sẽ trình bày theo từng hàm đọc và xuất được sử dụng.

#### Cài đặt bằng `getchar` và `putchar`

Mã nguồn cốt lõi như sau.

```cpp
--8<-- "docs/contest/code/io/io_1.cpp:core"
```

#### Cài đặt bằng `fread` và `fwrite`

Thông qua `fread` và `fwrite` có thể đạt được tốc độ đọc và xuất nhanh hơn. Nguyên mẫu hàm như sau.

```cpp
std::size_t fread(void* buffer, std::size_t size, std::size_t count,
                  std::FILE* stream);
std::size_t fwrite(const void* buffer, std::size_t size, std::size_t count,
                   std::FILE* stream);
```

Chẳng hạn `fread(Buf, 1, SIZE, stdin)` biểu thị đọc `SIZE` khối dữ liệu có kích thước 1 byte từ đầu vào chuẩn vào `Buf`. Giá trị trả về cho biết đã đọc thành công bao nhiêu byte dữ liệu.

Do `fread` và `fwrite` đọc và ghi theo cả đoạn, nên tốc độ có ưu thế hơn so với `getchar()` và `putchar()`. Nếu bộ đệm đủ lớn, có thể đọc toàn bộ tệp trong một lần. Nhưng nếu bộ đệm không đủ lớn, cần đọc nhiều lần để đảm bảo đọc hết toàn bộ nội dung đầu vào. Để thực hiện chức năng này, chỉ cần định nghĩa lại `getchar`.

```cpp
char buf[1 << 20], *p1, *p2;
#define gc()                                                               \
  (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 20, stdin), p1 == p2) \
       ? EOF                                                               \
       : *p1++)
```

Việc xuất tương tự như đọc: trước tiên đưa nội dung cần xuất vào một bộ đệm, cuối cùng dùng `fwrite` để xuất toàn bộ nội dung bộ đệm trong một lần là được.

Mã nguồn cốt lõi như sau.

```cpp
--8<-- "docs/contest/code/io/io_2.cpp:core"
```

Khi sử dụng phương pháp này cần lưu ý:

-   Khi tắt công tắc gỡ lỗi thì sử dụng `fread()`, `fwrite()`, khi thoát chương trình hàm hủy sẽ tự động thực thi `fwrite()`. Khi bật công tắc gỡ lỗi thì sử dụng `getchar()`, `putchar()` để thuận tiện cho việc gỡ lỗi.
-   Nếu cần đọc ghi tệp, phải thêm `freopen()` trước tất cả các thao tác đọc ghi.

#### Cài đặt bằng `mmap`

`mmap` là lời gọi hệ thống (system call) của Linux, có thể ánh xạ toàn bộ tệp vào bộ nhớ trong một lần, tương tự như một vùng nhớ có thể tham chiếu bằng con trỏ, mang lại tốc độ tốt hơn trong một số kịch bản. Nguyên mẫu hàm như sau:

```c
void *mmap(void addr[.length], size_t length, int prot, int flags, int fd,
           off_t offset);
```

???+ warning "Lưu ý"
    `mmap` không thể sử dụng trong môi trường Windows (ví dụ hệ thống máy chấm của CodeForces và HDU), đồng thời cũng không khuyến khích sử dụng trong các kỳ thi chính thức. Thực tế sử dụng `fread` đã đủ nhanh rồi, hơn nữa nếu dùng `mmap` để đọc lặp đi lặp lại một tệp nhỏ, chi phí thực hiện ánh xạ bộ nhớ một lần và việc nhân hệ điều hành xử lý lỗi trang (page fault) sẽ lớn hơn nhiều so với chi phí sử dụng `fread`.

Trước tiên cần lấy bộ mô tả tệp (file descriptor) `fd`, sau đó dùng `fstat` để lấy kích thước tệp, rồi thông qua `mmap` để lấy con trỏ `*pc` trỏ tới vùng nhớ đã ánh xạ của tệp. Sau đó có thể dùng trực tiếp `*pc++` thay thế cho `getchar()` để đọc tệp.

Nếu cần đọc từ đầu vào chuẩn, có thể đặt `fd` thành `0`. **Tuy nhiên, việc sử dụng `mmap` đối với đầu vào chuẩn là hành vi cực kỳ nguy hiểm, đồng thời không thể nhập từ thiết bị đầu cuối (terminal); có thể chọn chuyển hướng tệp vào đầu vào chuẩn.**

???+ note "Bài tập ví dụ: [Luogu P10815 【Mẫu】 Đọc nhanh](https://www.luogu.com.cn/problem/P10815)"
    Đọc vào $n$ số nguyên trong phạm vi $[-n, n]$, tính tổng và xuất ra. Trong đó $n \leq 10^8$. Dữ liệu đảm bảo với mọi tiền tố của dãy, tổng của tiền tố đó nằm trong phạm vi lưu trữ của kiểu số nguyên có dấu $32$ bit.

Mã nguồn tham khảo như sau.

```cpp
--8<-- "docs/contest/code/io/io_3.cpp"
```

## Tài liệu tham khảo

[Tăng tốc nhập xuất với cin.tie và sync\_with\_stdio - 码农场](https://www.hankcs.com/program/cpp/cin-tie-with-sync_with_stdio-acceleration-input-and-output.html)

[Tối ưu hóa tốc độ C++ - Heavy Watal](https://heavywatal.github.io/cxx/speed.html)

['Re: mmap/mlock performance versus read' - MARC](https://marc.info/?l=linux-kernel&m=95496636207616&w=2)
