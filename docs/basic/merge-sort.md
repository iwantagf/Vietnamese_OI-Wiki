Trang này sẽ giới thiệu về sắp xếp trộn (Merge Sort) và ứng dụng của nó trong việc tính số cặp nghịch thế.

## Định nghĩa

Sắp xếp trộn ([merge sort](https://en.wikipedia.org/wiki/Merge_sort)) là một thuật toán sắp xếp ổn định dựa trên so sánh có hiệu năng cao.

## Tính chất

Sắp xếp trộn dựa trên tư tưởng chia để trị, chia mảng thành các đoạn để sắp xếp rồi trộn lại. Độ phức tạp thời gian trong trường hợp tốt nhất, xấu nhất và trung bình đều là $\Theta (n \log n)$, độ phức tạp không gian là $\Theta (n)$.

Sắp xếp trộn có thể chỉ sử dụng không gian phụ $\Theta (1)$, nhưng để thuận tiện, người ta thường sử dụng một mảng phụ có độ dài bằng với mảng ban đầu.

## Quá trình

### Trộn

Phần cốt lõi nhất của sắp xếp trộn là quá trình trộn (merge): gộp hai mảng đã có thứ tự `a` và `b` thành một mảng có thứ tự `c`.

Duyệt `a[i]` và `b[j]` từ trái sang phải, mỗi lần ghi phần tử nhỏ hơn vào `c[k]`; khi một mảng đã duyệt xong, nối các phần tử còn lại của mảng kia vào cuối `c`.

Để đảm bảo tính ổn định của phép sắp xếp, khi phần tử đầu của đoạn trước nhỏ hơn hoặc bằng phần tử đầu của đoạn sau (`a[i] <= b[j]`) chứ không chỉ nhỏ hơn (`a[i] < b[j]`), ta phải lấy nó làm giá trị nhỏ nhất để đưa vào `c[k]`.

#### Cài đặt

=== "C/C++"
    === "Cài đặt bằng mảng"
        ```cpp
        --8<-- "docs/basic/code/merge-sort/merge-sort_1.cpp:array"
        ```
    
    === "Cài đặt bằng con trỏ"
        ```cpp
        --8<-- "docs/basic/code/merge-sort/merge-sort_1.cpp:pointer"
        ```
    
    Cũng có thể sử dụng hàm `std::merge` trong thư viện `<algorithm>`, cách dùng giống với cách viết bằng con trỏ ở trên.

=== "Python"
    ```python
    --8<-- "docs/basic/code/merge-sort/merge-sort_1.py:merge"
    ```

### Cài đặt sắp xếp trộn bằng chia để trị

1.  Khi mảng có độ dài bằng $1$, mảng đó đã có thứ tự, không cần chia nhỏ thêm nữa.
2.  Khi mảng có độ dài lớn hơn $1$, mảng đó rất có thể chưa có thứ tự. Lúc này chia mảng thành hai đoạn, sau đó kiểm tra xem hai mảng con đã có thứ tự chưa (theo bước 1). Nếu đã có thứ tự thì trộn chúng thành một mảng có thứ tự; nếu chưa thì lặp lại bước 2 đối với mảng chưa có thứ tự rồi trộn lại.

Bằng phương pháp quy nạp toán học, có thể chứng minh quy trình này biến một mảng bất kỳ thành mảng có thứ tự.

Để đảm bảo độ phức tạp của thuật toán sắp xếp, thông thường ta chia mảng thành hai đoạn có độ dài bằng nhau nhất có thể ($\textit{mid} = \left\lfloor \dfrac{l + r}{2} \right\rfloor$).

#### Cài đặt

Lưu ý, các khoảng được biểu diễn trong đoạn mã dưới đây lần lượt là $[l, r)$, $[l, \textit{mid})$, $[\textit{mid}, r)$.

=== "C/C++"
    ```cpp
    --8<-- "docs/basic/code/merge-sort/merge-sort_1.cpp:recursive"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/merge-sort/merge-sort_1.py:recursive"
    ```

### Cài đặt sắp xếp trộn bằng nâng nhị phân

Đã biết khi mảng có độ dài bằng $1$, mảng đó đã có thứ tự.

Cắt toàn bộ mảng thành các đoạn có độ dài bằng $1$.

Từ trái sang phải lần lượt trộn hai đoạn có thứ tự độ dài $1$, thu được một loạt các đoạn có thứ tự độ dài $\le 2$;

Từ trái sang phải lần lượt trộn hai đoạn có thứ tự độ dài $\le 2$, thu được một loạt các đoạn có thứ tự độ dài $\le 4$;

Từ trái sang phải lần lượt trộn hai đoạn có thứ tự độ dài $\le 4$, thu được một loạt các đoạn có thứ tự độ dài $\le 8$;

……

Lặp lại quá trình trên cho đến khi mảng chỉ còn một đoạn có thứ tự, đoạn đó chính là mảng ban đầu đã được sắp xếp.

???+ note "Tại sao lại là $\le$ mà không phải $=$"
    Độ dài mảng rất có thể không phải là $2^x$, khi đó đoạn cuối có thể không đủ độ dài, hoặc cũng có thể không có đoạn nào khác để trộn cùng.

#### Cài đặt

=== "C/C++"
    ```cpp
    --8<-- "docs/basic/code/merge-sort/merge-sort_1.cpp:iterative"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/merge-sort/merge-sort_1.py:iterative"
    ```

## Cặp nghịch thế

Đọc thêm và cài đặt tham khảo: [Cặp nghịch thế](../math/permutation.md#số-nghịch-thế)

Cặp nghịch thế là cặp số có thứ tự $(i, j)$ thỏa mãn $i < j$ và $a_i > a_j$.

Mảng sau khi sắp xếp không còn cặp nghịch thế nào. Trong thao tác trộn của sắp xếp trộn, mỗi khi lấy phần tử đầu của đoạn sau làm giá trị nhỏ nhất hiện tại, tổng số phần tử còn lại của đoạn trước chính là số lượng cặp nghịch thế được giảm đi bởi thao tác trộn; do đó độ phức tạp thời gian để tính số lượng cặp nghịch thế bằng sắp xếp trộn là $\Theta (n \log n)$. Ngoài ra, việc đếm cặp nghịch thế cũng có thể được giải quyết bằng cây chỉ số nhị phân (Fenwick Tree / BIT) hoặc cây phân đoạn (Segment Tree), độ phức tạp thời gian cũng là $O(n \log n)$; phần giải thích chi tiết của thuật toán này xem tại mô tả tương ứng trong [Cây chỉ số nhị phân (Fenwick Tree / BIT)](../ds/fenwick.md#cặp-nghịch-thế-toàn-cục-thứ-tự-bộ-phận-2-chiều-toàn-cục). Cài đặt tham khảo của cả hai thuật toán đều có trong chương [Cặp nghịch thế](../math/permutation.md#số-nghịch-thế).

## Liên kết ngoài

-   [Merge Sort - GeeksforGeeks](https://www.geeksforgeeks.org/merge-sort/)
-   [Sắp xếp trộn - Wikipedia](https://zh.wikipedia.org/wiki/%E5%BD%92%E5%B9%B6%E6%8E%92%E5%BA%8F)
-   [Cặp nghịch thế - Wikipedia](https://zh.wikipedia.org/wiki/%E9%80%86%E5%BA%8F%E5%AF%B9)
