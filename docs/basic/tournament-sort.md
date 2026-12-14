Trang này sẽ giới thiệu ngắn gọn về sắp xếp giải đấu (Tournament sort).

## Định nghĩa

Sắp xếp giải đấu (tiếng Anh: Tournament sort), còn được gọi là sắp xếp chọn dạng cây (tree selection sort), là phiên bản tối ưu của [sắp xếp chọn](./selection-sort.md) và là một biến thể của [sắp xếp vun đống](./heap-sort.md) (đều sử dụng cây nhị phân đầy đủ). Dựa trên sắp xếp chọn, thuật toán sử dụng hàng đợi ưu tiên để tìm phần tử tiếp theo cần chọn.

## Giới thiệu

Tên gọi sắp xếp giải đấu bắt nguồn từ thể thức thi đấu loại trực tiếp (single-elimination tournament). Trong thể thức này, có nhiều đấu thủ tham gia thi đấu theo từng cặp, người thắng sẽ đi tiếp vào vòng sau. Cách loại này có thể xác định được đấu thủ xuất sắc nhất, nhưng đấu thủ bị loại ở vòng cuối cùng chưa chắc đã là người giỏi thứ hai — họ có thể kém hơn một đấu thủ đã bị loại ở các vòng trước.

## Quá trình

Lấy **cây sắp xếp giải đấu nhỏ nhất** làm ví dụ:

![tournament-sort1](./images/tournament-sort1.svg)

Các phần tử cần sắp xếp là những phần tử hiển thị ở các nút lá. Các cạnh màu đỏ biểu diễn đường đi thắng cuộc của phần tử nhỏ hơn trong mỗi vòng so sánh. Hoàn thành một lượt "giải đấu" sẽ chọn ra được giá trị nhỏ nhất của nhóm phần tử này.

Sau mỗi vòng so sánh $n$ phần tử, ta thu được $\left\lceil\dfrac{n}{2}\right\rceil$ "người chiến thắng", phần tử nhỏ hơn trong mỗi cặp sẽ đi tiếp vào vòng so sánh tiếp theo. Nếu không thể ghép đủ một cặp phần tử, phần tử lẻ đó sẽ vào thẳng vòng so sánh tiếp theo.

![tournament-sort2](./images/tournament-sort2.svg)

Sau khi hoàn thành một lượt "giải đấu", cần loại bỏ phần tử vừa được chọn. Ta gán trực tiếp giá trị của nó thành $\infty$ (thao tác này tương tự như trong [sắp xếp vun đống](./heap-sort.md)), sau đó tổ chức lại "giải đấu" để chọn ra phần tử nhỏ thứ hai.

Sau đó cứ lặp lại thao tác này cho đến khi toàn bộ các phần tử được sắp xếp có thứ tự.

## Tính chất

### Tính ổn định

Sắp xếp giải đấu là một thuật toán sắp xếp không ổn định.

### Độ phức tạp thời gian

Độ phức tạp thời gian tốt nhất, trung bình và tệ nhất của sắp xếp giải đấu đều là $O(n\log n)$. Thuật toán mất $O(n)$ thời gian để khởi tạo "giải đấu", sau đó mất $O(\log n)$ thời gian để chọn một phần tử từ $n$ phần tử.

### Độ phức tạp không gian

Độ phức tạp không gian của sắp xếp giải đấu là $O(n)$.

## Cài đặt

=== "C++"
    ```cpp
    --8<-- "docs/basic/code/tournament-sort/tournament-sort_1.cpp:sort"
    ```

=== "Python"
    ```python
    --8<-- "docs/basic/code/tournament-sort/tournament-sort_1.py:sort"
    ```

## Liên kết ngoài

-   [Tournament sort - Wikipedia](https://en.wikipedia.org/wiki/Tournament_sort)
