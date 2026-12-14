## Định nghĩa

DAG là viết tắt của [Đồ thị có hướng không chu trình](../graph/dag.md). Một số quan hệ nhị nguyên trong các bài toán thực tế đều có thể được mô hình hóa bằng DAG, từ đó quy các bài toán này về bài toán đường đi dài nhất (hoặc ngắn nhất) trên DAG.

## Giải thích

Lấy bài toán sau làm ví dụ để phân tích quá trình mô hình hóa bằng DAG.

???+ note "Bài tập ví dụ [UVa 437 Tháp Babylon (The Tower of Babylon)](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=378)"
    Có $n (n\leqslant 30)$ loại khối gạch hình hộp chữ nhật, biết độ dài ba cạnh của mỗi loại và mỗi loại đều có vô hạn khối. Cần chọn một số khối để xếp chồng lên nhau thành một tòa tháp cao nhất có thể (mỗi khối gạch có thể tự chọn một cạnh làm chiều cao), sao cho chiều dài và chiều rộng mặt đáy của mỗi khối đều nhỏ hơn nghiêm ngặt so với chiều dài và chiều rộng mặt đáy của khối nằm ngay bên dưới nó. Hãy tìm chiều cao lớn nhất của tòa tháp.

## Quá trình

### Xây dựng DAG

Vì chiều dài và chiều rộng mặt đáy của mỗi khối gạch đều nhỏ hơn nghiêm ngặt so với khối nằm ngay bên dưới nó, nên không khó để lấy mối quan hệ này làm cơ sở dựng đồ thị, và bài toán cũng được quy về bài toán đường đi dài nhất.

Tức là nếu khối gạch $j$ có thể đặt lên trên khối gạch $i$, thì giữa $i$ và $j$ tồn tại một cạnh $(i, j)$ có trọng số bằng chiều cao được chọn của khối gạch $j$.

Một vấn đề khác của bài toán là mỗi khối gạch có ba cách chọn chiều cao, vậy dựng đồ thị như thế nào cho phù hợp?

Ta có thể tách mỗi khối gạch thành ba cách xếp chồng khác nhau, tức là phân rã một khối gạch thành ba khối riêng biệt, mỗi khối thu được sẽ chọn một cạnh khác nhau làm chiều cao.

Điểm xuất phát ban đầu là mặt đất; vì mặt đáy của mặt đất là vô cùng lớn nên từ mặt đất có thể đi tới bất kỳ khối gạch nào. Tất nhiên khi cài đặt chương trình, ta không cần phải biểu diễn giá trị vô cùng một cách tường minh.

Giả sử có hai loại khối gạch với ba cạnh lần lượt là $31, 41, 59$ và $33, 83, 27$, khi đó toàn bộ đồ thị DAG sẽ có dạng như hình dưới đây.

![](./images/dag-babylon.svg)

Khung nét liền màu xanh dương trong hình biểu diễn nhóm các khối thu được khi phân rã một khối gạch; lý do dùng $\{\}$ để biểu diễn độ dài các cạnh đáy là vì một khi khối gạch đã chọn xong chiều cao thì hai cạnh đáy không phân biệt thứ tự.

Khung nét đứt màu vàng trong hình biểu diễn phần bị tính toán lặp lại; ta có thể sử dụng phương pháp [Quy hoạch động có nhớ](./memo.md) để tránh tính toán trùng lặp.

### Chuyển trạng thái

Bài toán yêu cầu tìm chiều cao lớn nhất của tháp, đã được quy về bài toán đường đi dài nhất với điểm xuất phát như đã nêu ở trên là mặt đất. Vậy điểm kết thúc là gì? Hiển nhiên điểm kết thúc được xác định một cách tự nhiên, đó là khi trên một khối gạch nào đó không thể xếp thêm khối gạch nào khác nữa.

Dưới đây ta bắt đầu xét công thức chuyển trạng thái.

Gọi $d(i,r)$ là chiều cao lớn nhất khi khối gạch thứ $i$ nằm ở dưới cùng và được xếp theo cách thứ $r$. Khi đó ta có công thức chuyển trạng thái như sau:

$$
d(i, r) = \max\left\{d(j, r') + h\right\}
$$

trong đó $j$ là tất cả các khối gạch có thể đặt lên trên khối gạch $i$ khi khối $i$ xếp theo cách $r$, $r'$ tương ứng với cách đặt của $j$ lúc này, và $h$ là chiều cao của khối gạch $i$ khi áp dụng cách xếp thứ $r$.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/dp/code/dag/dag_1.cpp"
    ```
