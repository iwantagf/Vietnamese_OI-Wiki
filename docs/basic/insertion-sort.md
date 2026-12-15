Trang này sẽ giới thiệu ngắn gọn về sắp xếp chèn.

## Định nghĩa

Sắp xếp chèn (Insertion sort) là một thuật toán sắp xếp đơn giản và trực quan. Nguyên lý hoạt động của nó là chia các phần tử cần sắp xếp thành hai phần: "đã sắp xếp" và "chưa sắp xếp", mỗi lần chọn một phần tử "chưa sắp xếp" và chèn vào đúng vị trí trong phần "đã sắp xếp".

Một thao tác tương tự như sắp xếp chèn là khi chơi bài tú lơ khơ, ta rút một lá bài từ trên bàn, chèn vào đúng vị trí theo giá trị trên tay, rồi mới rút lá bài tiếp theo.

![insertion sort animate example](images/insertion-sort-animate.svg)

## Tính chất

### Tính ổn định

Sắp xếp chèn là một thuật toán sắp xếp ổn định.

### Độ phức tạp thời gian

Độ phức tạp thời gian tốt nhất của sắp xếp chèn là $O(n)$, đạt hiệu quả rất cao khi dãy số gần như đã có thứ tự.

Độ phức tạp thời gian tệ nhất và độ phức tạp thời gian trung bình của sắp xếp chèn đều là $O(n^2)$.

## Cài đặt

### Mã giả

$$
\begin{array}{ll}
1 & \textbf{Input. } \text{An array } A \text{ consisting of }n\text{ elements.} \\
2 & \textbf{Output. } A\text{ will be sorted in nondecreasing order stably.} \\
3 & \textbf{Method. }  \\
4 & \textbf{for } i\gets 2\textbf{ to }n\\
5 & \qquad \textit{key}\gets A[i]\\
6 & \qquad j\gets i-1\\
7 & \qquad\textbf{while }j>0\textbf{ and }A[j]>\textit{key}\\
8 & \qquad\qquad A[j + 1]\gets A[j]\\
9 & \qquad\qquad j\gets j - 1\\
10 & \qquad A[j + 1]\gets \textit{key}
\end{array}
$$

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/insertion-sort/insertion-sort_1.cpp"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/insertion-sort/insertion-sort_1.py:core"
    ```

=== "Java"
    ```java
    --8<-- "docs/basic/code/insertion-sort/insertion-sort_1.java"
    ```

## Sắp xếp chèn nhị phân

Sắp xếp chèn cũng có thể được tối ưu hiệu năng bằng thuật toán tìm kiếm nhị phân, hiệu quả tối ưu sẽ thể hiện rõ hơn khi số lượng phần tử cần sắp xếp lớn.

### Độ phức tạp thời gian

Sắp xếp chèn nhị phân sử dụng tìm kiếm nhị phân để xác định vị trí chèn, giúp giảm tổng số lần so sánh xuống $O(n\log n)$, nhưng trong trường hợp tệ nhất vẫn cần di chuyển $\Theta(n^2)$ phần tử, do đó độ phức tạp thời gian tệ nhất vẫn là $\Theta(n^2)$.

### Cài đặt

=== "C++"
    ```cpp
    void insertion_sort(int arr[], int len) {
      if (len < 2) return;
      for (int i = 1; i != len; ++i) {
        int key = arr[i];
        auto index = upper_bound(arr, arr + i, key) - arr;
        // Sử dụng memmove để di chuyển phần tử, nhanh hơn so với vòng lặp for, độ
        // phức tạp thời gian vẫn là O(n)
        memmove(arr + index + 1, arr + index, (i - index) * sizeof(int));
        arr[index] = key;
      }
    }
    ```
