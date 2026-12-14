author: SDLTF, Ethkuil

## Giới thiệu bài toán

Cho một dãy gồm $n$ phần tử, đảm bảo có một phần tử $a$ xuất hiện với số lần **lớn hơn hẳn** $n/2$. Hãy tìm phần tử này.

## Cách làm

### Thuật toán ngoại tuyến (Offline)

Nếu ngay từ đầu có thể biết toàn bộ dãy, một ý tưởng tự nhiên là thống kê số lần xuất hiện của từng phần tử trong dãy; phần tử nào có số lần xuất hiện lớn hơn $n/2$ chính là phần tử chính (majority element). Có thể tạo một mảng đếm (bucket) để thống kê số lần xuất hiện của mỗi loại phần tử, sau đó xuất ra phần tử có số lần xuất hiện lớn hơn $n/2$.

Tuy nhiên, phương án dùng mảng đếm ở trên không tối ưu về mặt không gian. Hiển nhiên, nếu dãy tồn tại phần tử chính, thì sau khi sắp xếp, phần tử thứ $\lfloor n/2\rfloor+1$ của dãy chắc chắn là phần tử chính; ta có thể dùng [`nth_element`](https://en.cppreference.com/w/cpp/algorithm/nth_element.html) để tìm phần tử này. Như vậy, ta đã tìm được phần tử chính với độ phức tạp thời gian tuyến tính mà không cần dùng thêm không gian phụ.

### Thuật toán trực tuyến (Online)

Trong một số trường hợp, ta cần xử lý dữ liệu dạng luồng (streaming data) theo thời gian thực. Lúc này, ta cần một thuật toán không cần biết trước toàn bộ dữ liệu, mà chỉ sử dụng dữ liệu hiện có để từng bước tìm ra đáp án. **Thuật toán bỏ phiếu đa số (Boyer–Moore majority vote algorithm)**[^ref1] chính là một thuật toán có thể giải bài toán phần tử chính theo kiểu trực tuyến.

Do phần tử chính xuất hiện quá $n/2$ lần, nên với một dãy hoàn chỉnh, sau khi liên tục triệt tiêu một phần tử chính cùng với một phần tử khác với phần tử chính, cuối cùng chắc chắn sẽ còn lại phần tử chính. Dựa vào đó, ta có thể thiết kế một thuật toán trực tuyến thực hiện thao tác triệt tiêu này. Đặt hai biến `val` và `cnt` lần lượt đại diện cho ứng cử viên phần tử chính hiện tại và số lượng ứng cử viên phần tử chính còn lại nếu thực hiện thao tác triệt tiêu như vậy cho đến hiện tại. Ban đầu gán `cnt` bằng $0$. Mỗi lần lấy một phần tử từ luồng dữ liệu, nếu `cnt` hiện tại bằng $0$, điều đó có nghĩa là ứng cử viên phần tử chính đã bị triệt tiêu hết, `val` đang lưu chắc chắn không phải là phần tử chính, do đó đặt phần tử hiện tại làm ứng cử viên phần tử chính mới. Sau đó kiểm tra phần tử hiện tại có phải là ứng cử viên phần tử chính hay không: nếu phải thì tăng `cnt` lên $1$; nếu không phải thì phần tử đó sẽ cùng triệt tiêu với một ứng cử viên phần tử chính, giảm `cnt` đi $1$. Lặp lại thao tác trên cho đến khi đọc xong luồng dữ liệu, khi đó `val` chính là phần tử chính.

???+ warning "Lưu ý"
    Khi dữ liệu ban đầu không tồn tại phần tử chính, kết quả mà thuật toán này đưa ra là sai. Nếu muốn kiểm tra dãy có tồn tại phần tử chính hay không, cần đọc lại luồng dữ liệu một lần nữa, thống kê số lần xuất hiện của `val` và kiểm tra xem nó có vượt quá $n/2$ hay không.
    
    Để đọc lại luồng dữ liệu, có thể đặt lại con trỏ vị trí đầu vào, sử dụng các hàm thư viện như [`std::basic_istream<CharT,Traits>::seekg`](https://en.cppreference.com/w/cpp/io/basic_istream/seekg) (nhập dạng luồng C++) hoặc [`rewind`](https://en.cppreference.com/w/c/io/rewind), [`fseek`](https://en.cppreference.com/w/c/io/fseek) (nhập kiểu C).

## Bài tập ví dụ

???+ example "[Luogu P2397 yyy loves Maths VI (mode)](https://www.luogu.com.cn/problem/P2397)"
    Tìm phần tử chính của dãy đã cho.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/misc/code/main-element/main-element_1.cpp"
    ```

???+ example "[LeetCode 229. Phần tử đa số II](https://leetcode.cn/problems/majority-element-ii)"
    Cho một mảng số nguyên kích thước $n$, tìm tất cả các phần tử xuất hiện nhiều hơn $\lfloor n/3\rfloor$ lần.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/misc/code/main-element/main-element_2.cpp:core"
    ```

## Tài liệu tham khảo

[^ref1]: [多数投票算法 - 维基百科](https://zh.wikipedia.org/zh-cn/%E5%A4%9A%E6%95%B0%E6%8A%95%E7%A5%A8%E7%AE%97%E6%B3%95)
