Trang này sẽ giới thiệu ngắn gọn về sắp xếp chọn.

## Định nghĩa

Sắp xếp chọn (Selection sort) là một thuật toán sắp xếp đơn giản và trực quan. Nguyên lý hoạt động của nó là mỗi lần tìm phần tử nhỏ thứ $i$ (tức là phần tử nhỏ nhất trong $A_{i..n}$), sau đó hoán đổi phần tử này với phần tử ở vị trí thứ $i$ trong mảng.

![selection sort animate example](images/selection-sort-animate.svg)

## Tính chất

### Tính ổn định

Tính ổn định của sắp xếp chọn phụ thuộc vào cách cài đặt cụ thể của nó.

Nếu sử dụng danh sách liên kết để cài đặt, do việc chèn và xóa tại vị trí bất kỳ trên danh sách liên kết đều có độ phức tạp $O(1)$, nên không cần sử dụng thao tác swap (hoán đổi hai phần tử): mỗi lần sau khi chọn phần tử nhỏ nhất từ phần chưa được sắp xếp (nếu có nhiều phần tử bằng nhau, chọn phần tử đầu tiên), ta chèn nó vào trước phần tử đầu tiên của phần chưa được sắp xếp, nhờ đó có thể đảm bảo tính ổn định.

Cách cài đặt bằng mảng thường sử dụng `swap` để đưa phần tử nhỏ nhất về phần đã được sắp xếp nhằm giảm số lần di chuyển, do đó không ổn định.

Các ví dụ cài đặt được đưa ra dưới đây đều dựa trên việc hoán đổi phần tử mảng, vì vậy đều **không ổn định**.

### Độ phức tạp thời gian

Độ phức tạp thời gian tốt nhất, trung bình và tệ nhất của sắp xếp chọn đều là $O(n^2)$.

## Cài đặt

### Mã giả

$$
\begin{array}{ll}
1 & \textbf{Input. } \text{An array } A \text{ consisting of }n\text{ elements.} \\
2 & \textbf{Output. } A\text{ will be sorted in nondecreasing order.} \\
3 & \textbf{Method. }  \\
4 & \textbf{for } i\gets 1\textbf{ to }n-1\\
5 & \qquad \textit{ith}\gets i\\
6 & \qquad \textbf{for }j\gets i+1\textbf{ to }n\\
7 & \qquad\qquad\textbf{if }A[j]<A[\textit{ith}]\\
8 & \qquad\qquad\qquad \textit{ith}\gets j\\
9 & \qquad \text{swap }A[i]\text{ and }A[\textit{ith}]\\
\end{array}
$$

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/selection-sort/selection-sort_1.cpp"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/selection-sort/selection-sort_1.py:core"
    ```

=== "Java"
    ```java
    // Chỉ số của mảng arr bắt đầu từ 1
    static void selection_sort(int[] arr, int n) {
        for (int i = 1; i < n; i++) {
            int ith = i;
            for (int j = i + 1; j <= n; j++) {
                if (arr[j] < arr[ith]) {
                    ith = j;
                }
            }
            // swap
            int temp = arr[i];
            arr[i] = arr[ith];
            arr[ith] = temp;
        }
    }
    ```
