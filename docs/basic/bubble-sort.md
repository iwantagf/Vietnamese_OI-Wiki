Trang này sẽ giới thiệu ngắn gọn về sắp xếp nổi bọt.

## Định nghĩa

Sắp xếp nổi bọt (Bubble sort) là một thuật toán sắp xếp đơn giản. Khi thuật toán thực thi, các phần tử nhỏ hơn sẽ từ từ «nổi» lên đầu dãy như những bọt khí, do đó có tên là sắp xếp nổi bọt.

## Quá trình

Nguyên lý hoạt động của nó là mỗi lần kiểm tra hai phần tử liền kề, nếu phần tử đứng trước và phần tử đứng sau thỏa mãn điều kiện sắp xếp cho trước thì hoán đổi hai phần tử liền kề đó. Khi không còn phần tử liền kề nào cần hoán đổi nữa thì quá trình sắp xếp hoàn tất.

Sau $i$ lần duyệt, $i$ phần tử cuối cùng của dãy chắc chắn là $i$ phần tử lớn nhất, do đó duyệt $n-1$ lần là đủ để mảng được sắp xếp có thứ tự.

## Tính chất

### Tính ổn định

Sắp xếp nổi bọt là một thuật toán sắp xếp ổn định.

### Độ phức tạp thời gian

Khi dãy đã được sắp xếp hoàn toàn, sắp xếp nổi bọt chỉ cần duyệt qua mảng một lần mà không phải thực hiện bất kỳ thao tác hoán đổi nào, độ phức tạp thời gian là $O(n)$.

Trong trường hợp xấu nhất, sắp xếp nổi bọt phải thực hiện $\dfrac{(n-1)n}{2}$ thao tác hoán đổi, độ phức tạp thời gian là $O(n^2)$.

Độ phức tạp thời gian trung bình của sắp xếp nổi bọt là $O(n^2)$.

## Cài đặt

### Mã giả

$$
\begin{array}{ll}
1 & \textbf{Input. } \text{An array } A \text{ consisting of }n\text{ elements.} \\
2 & \textbf{Output. } A\text{ will be sorted in nondecreasing order stably.} \\
3 & \textbf{Method. }  \\
4 & \textit{flag}\gets \mathrm{True}\\
5 & \textbf{while }\textit{flag}\\
6 & \qquad \textit{flag}\gets \mathrm{False}\\
7 & \qquad\textbf{for }i\gets1\textbf{ to }n-1\\
8 & \qquad\qquad\textbf{if }A[i]>A[i + 1]\\
9 & \qquad\qquad\qquad \textit{flag}\gets \mathrm{True}\\
10 & \qquad\qquad\qquad \text{Swap } A[i]\text{ and }A[i + 1]
\end{array}
$$

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/bubble-sort/bubble-sort_1.cpp"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/bubble-sort/bubble-sort_1.py:core"
    ```

=== "Java"
    ```java
    // Giả sử kích thước mảng là n + 1, sắp xếp nổi bọt bắt đầu từ chỉ số 1
    static void bubble_sort(int[] a, int n) {
        boolean flag = true;
        while (flag) {
            flag = false;
            for (int i = 1; i < n; i++) {
                if (a[i] > a[i + 1]) {
                    flag = true;
                    int t = a[i];
                    a[i] = a[i + 1];
                    a[i + 1] = t;
                }
            }
        }
    }
    ```
