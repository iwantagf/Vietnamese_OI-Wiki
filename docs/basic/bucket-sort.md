Trang này sẽ giới thiệu ngắn gọn về sắp xếp theo thùng (Bucket Sort).

## Định nghĩa

Sắp xếp theo thùng (Bucket sort) là một thuật toán sắp xếp, phù hợp với trường hợp dữ liệu cần sắp xếp có miền giá trị lớn nhưng phân bố tương đối đều.

## Quy trình

Sắp xếp theo thùng được thực hiện theo các bước sau:

1.  Khởi tạo một mảng có kích thước cố định làm các thùng rỗng;
2.  Duyệt qua dãy và đưa từng phần tử vào thùng tương ứng;
3.  Sắp xếp từng thùng không rỗng;
4.  Đưa các phần tử từ các thùng không rỗng trở lại dãy ban đầu.

## Tính chất

### Tính ổn định

Nếu sử dụng thuật toán sắp xếp bên trong ổn định và không làm thay đổi thứ tự tương đối giữa các phần tử khi đưa vào thùng, thì sắp xếp theo thùng là một thuật toán sắp xếp ổn định.

Do số lượng phần tử trong mỗi thùng không nhiều, người ta thường sử dụng sắp xếp chèn (Insertion Sort). Khi đó, sắp xếp theo thùng là một thuật toán sắp xếp ổn định.

### Độ phức tạp thời gian

Giả sử $n$ là số phần tử và $k$ là số thùng. Nếu các phần tử rơi vào các thùng một cách độc lập và đồng đều, độ phức tạp thời gian trung bình của sắp xếp theo thùng là $O(n + n^2/k + k)$ (chia đều miền giá trị thành $k$ khối + sắp xếp + gộp lại các phần tử), khi $k\approx n$ thì là $O(n)$.[^ref1]

Độ phức tạp thời gian tệ nhất của sắp xếp theo thùng là $O(n^2+k)$.

## Cài đặt

Dưới đây chỉ số của `a[]` bắt đầu từ $1$, yêu cầu $0\le a_i\le w$, $0\le n<N$, trong đó $w$ là cận trên của khóa lớn nhất.

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/bucket-sort/bucket-sort_1.cpp:sort"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/bucket-sort/bucket-sort_1.py:sort"
    ```

## Tài liệu tham khảo và chú thích

[^ref1]: [Bucket sort - Wikipedia](https://en.wikipedia.org/wiki/Bucket_sort#Average-case_analysis)
