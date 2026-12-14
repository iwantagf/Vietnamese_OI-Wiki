Trang này sẽ giới thiệu ngắn gọn về sắp xếp vun đống (Heapsort).

## Định nghĩa

Sắp xếp vun đống (Heapsort) là một thuật toán sắp xếp được thiết kế dựa trên [Heap nhị phân](../ds/binary-heap.md). Cấu trúc dữ liệu phù hợp cho sắp xếp vun đống là mảng.

## Quá trình

Bản chất của sắp xếp vun đống là thuật toán sắp xếp chọn (Selection Sort) được xây dựng trên cấu trúc dữ liệu heap.

### Sắp xếp

Đầu tiên, ta xây dựng một max-heap, sau đó lấy phần tử ở đỉnh heap (là giá trị lớn nhất) hoán đổi với phần tử ở cuối mảng, đồng thời duy trì tính chất của phần heap còn lại;

Tiếp theo, lấy phần tử ở đỉnh heap (lúc này là giá trị lớn thứ hai) hoán đổi với phần tử kế cuối của mảng, và tiếp tục duy trì tính chất của phần heap còn lại;

Cứ tiếp tục như vậy, sau $n-1$ thao tác, toàn bộ mảng sẽ được sắp xếp hoàn chỉnh.

### Xây dựng heap nhị phân trên mảng

Bắt đầu từ nút gốc, lần lượt sắp xếp các nút của từng tầng vào trong mảng.

Khi đó, đối với một nút có chỉ số `i` trong mảng, nút cha, nút con trái và nút con phải tương ứng của nó như sau:

```cpp
iParent(i) = (i - 1) / 2;
iLeftChild(i) = 2 * i + 1;
iRightChild(i) = 2 * i + 2;
```

## Tính chất

### Tính ổn định

Tương tự như sắp xếp chọn, việc hoán đổi trong sắp xếp vun đống có thể làm thay đổi thứ tự tương đối của các phần tử bằng nhau, do đó đây là một thuật toán sắp xếp không ổn định.

### Độ phức tạp thời gian

Độ phức tạp thời gian trong trường hợp xấu nhất của sắp xếp vun đống là $O(n\log n)$.

### Độ phức tạp không gian

Vì có thể xây dựng heap trực tiếp trên mảng đầu vào nên đây là một thuật toán tại chỗ (in-place).

## Cài đặt

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/heap-sort/heap-sort_1.cpp:sort"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/heap-sort/heap-sort_1.py:sort"
    ```

## Liên kết ngoài

-   [Sắp xếp vun đống - Wikipedia, bách khoa toàn thư mở](https://zh.wikipedia.org/wiki/%E5%A0%86%E6%8E%92%E5%BA%8F)
