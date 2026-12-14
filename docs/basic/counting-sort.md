Kiến thức tiên quyết: [Mảng cộng dồn (Prefix Sum)](./prefix-sum.md)

???+ warning "Lưu ý"
    Trang này không giới thiệu về [**Sắp xếp cơ số (Radix sort)**](./radix-sort.md).

Trang này sẽ giới thiệu ngắn gọn về sắp xếp đếm (Counting sort).

## Định nghĩa

Sắp xếp đếm (Counting sort) là một thuật toán sắp xếp có độ phức tạp thời gian tuyến tính.

## Quy trình

Nguyên lý hoạt động của sắp xếp đếm là sử dụng một mảng phụ $C$, trong đó phần tử thứ $i$ là số lượng phần tử trong mảng cần sắp xếp $A$ có giá trị bằng $i$, sau đó dựa vào mảng $C$ để đưa các phần tử trong $A$ về đúng vị trí.[^ref1]

Quá trình hoạt động của nó gồm ba bước:

1.  Đếm số lần xuất hiện của mỗi số;
2.  Tính [mảng cộng dồn (Prefix Sum)](./prefix-sum.md) của số lần xuất hiện của mỗi số;
3.  Dựa vào mảng cộng dồn số lần xuất hiện, tính thứ hạng của mỗi số từ phải sang trái.

### Lý do tính mảng cộng dồn

Việc tái tạo theo tần suất có thể sắp xếp các khóa thuần túy và xử lý các giá trị trùng lặp; nếu muốn sắp xếp lại một cách ổn định các bản ghi gốc, có thể sử dụng mảng cộng dồn của tần suất để xác định vị trí đầu ra.

Bằng cách tính mảng cộng dồn cho mỗi phần tử trong mảng phụ $C$, kết hợp với giá trị của từng phần tử, ta có thể xác định một thứ hạng duy nhất cho các phần tử trùng nhau:

Mỗi phần tử trong mảng phụ $C$ ghi lại số lượng phần tử ứng với giá trị key tương ứng, và tổng tiền tố tại phần tử đó chính là thứ hạng của phần tử có cùng giá trị đứng cuối cùng.

Nếu duyệt sắp xếp theo thứ tự ngược lại của $A$, thì rõ ràng mảng sau khi sắp xếp sẽ giữ nguyên thứ tự ban đầu của $A$ (trong trường hợp có cùng giá trị key), tức là thu được một thuật toán sắp xếp ổn định.

![counting sort animate example](images/counting-sort-animate.svg)

## Tính chất

### Tính ổn định

Sắp xếp đếm là một thuật toán sắp xếp ổn định.

### Độ phức tạp thời gian

Độ phức tạp thời gian của sắp xếp đếm là $O(n+w)$, trong đó $w$ đại diện cho kích thước miền giá trị của dữ liệu cần sắp xếp.

## Cài đặt

### Mã giả

$$
\begin{array}{ll}
1 & \textbf{Input. } \text{An array } A \text{ consisting of }n\text{ positive integers no greater than } w. \\
2 & \textbf{Output. } \text{Array }A\text{ after sorting in nondecreasing order stably.} \\
3 & \textbf{Method. }  \\
4 & \textbf{for }i\gets0\textbf{ to }w\\
5 & \qquad \textit{cnt}[i]\gets0\\
6 & \textbf{for }i\gets1\textbf{ to }n\\
7 & \qquad \textit{cnt}[A[i]]\gets\textit{cnt}[A[i]]+1\\
8 & \textbf{for }i\gets1\textbf{ to }w\\
9 & \qquad \textit{cnt}[i]\gets \textit{cnt}[i]+\textit{cnt}[i-1]\\
10 & \textbf{for }i\gets n\textbf{ downto }1\\
11 & \qquad B[\textit{cnt}[A[i]]]\gets A[i]\\
12 & \qquad \textit{cnt}[A[i]]\gets \textit{cnt}[A[i]]-1\\
13 & \textbf{return } B
\end{array}
$$

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/counting-sort/counting-sort_1.cpp"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/counting-sort/counting-sort_1.py:core"
    ```

## Tài liệu tham khảo và chú thích

[^ref1]: [Counting sort - Wikipedia, bách khoa toàn thư tự do](https://zh.wikipedia.org/wiki/%E8%AE%A1%E6%95%B0%E6%8E%92%E5%BA%8F)
