author: jifbt, Mayuri0v0

## Định nghĩa

Để biết định nghĩa của các khái niệm sau, vui lòng xem [Các khái niệm liên quan đến lý thuyết đồ thị](./concept.md):

-   Độ liên thông cạnh, tập cắt cạnh;
-   Độ liên thông đỉnh, tập cắt đỉnh;
-   Clique (đồ thị đầy đủ con).

## Tính chất

### Bất đẳng thức Whitney

**Bất đẳng thức Whitney** (1932) chỉ ra mối quan hệ giữa độ liên thông đỉnh $\kappa$, độ liên thông cạnh $\lambda$ và bậc nhỏ nhất $\delta$:

$$
\kappa \le \lambda \le \delta
$$

???+ note "Chứng minh"
    Về mặt trực giác, nếu có một tập cắt cạnh kích thước $\lambda$, bằng cách chọn tùy ý một đầu mút của mỗi cạnh trong đó, ta có thể thu được một tập cắt đỉnh kích thước $\lambda$, do đó bất đẳng thức thứ nhất đúng.
    
    Tất cả các cạnh kề với đỉnh có bậc nhỏ nhất (nếu có nhiều đỉnh như vậy, chọn tùy ý một đỉnh) tạo thành một tập cắt cạnh kích thước $\delta$, do đó bất đẳng thức thứ hai cũng đúng.

Bất đẳng thức này không thể cải thiện được nữa; nói cách khác, với mỗi bộ ba số thỏa mãn bất đẳng thức này, luôn có thể tìm được một đồ thị thỏa mãn bộ ba số đó.

???+ note "Cách xây dựng"
    Nối hai clique có kích thước $\delta + 1$ bằng $\lambda$ cạnh, sao cho trên hai clique lần lượt có $\lambda$ và $\kappa$ đỉnh khác nhau được nối với các cạnh này.

### Định lý Menger

Từ [Định lý Luồng cực đại - Lát cắt cực tiểu](./flow/min-cut.md) (còn gọi là định lý Ford–Fulkerson), ta có thể suy ra rằng số lượng tối đa các đường đi rời nhau (tức là đôi một không có cạnh chung) giữa hai đỉnh bằng kích thước nhỏ nhất của tập cắt (hệ quả này còn được gọi là **Định lý Menger** — chú thích của người dịch).

## Cách tính

Các đồ thị dưới đây đều có trọng số cạnh bằng $1$.

### Tính độ liên thông cạnh bằng luồng cực đại

Duyệt các cặp đỉnh $(s, t)$, lấy $s$ làm đỉnh nguồn và $t$ làm đỉnh đích rồi chạy thuật toán luồng cực đại với trọng số cạnh bằng $1$. Cần chạy luồng cực đại $O(n^2)$ lần; nếu sử dụng thuật toán Edmonds–Karp, độ phức tạp là $O(|V|^3 |E|^2)$. Sử dụng thuật toán Dinic có thể tối ưu hơn, với độ phức tạp là $O(|V|^2 |E| \min(|V|^{2/3}, |E|^{1/2}))$.

### Lát cắt cực tiểu toàn cục

Sử dụng [thuật toán Stoer–Wagner](./stoer-wagner.md) chỉ cần chạy một lần thuật toán lát cắt cực tiểu không có nguồn và đích. Độ phức tạp là $O(|V||E| + |V|^{2}\log|V|)$, thông thường có thể xấp xỉ là $O(|V|^3)$.

### Độ liên thông đỉnh

Vẫn duyệt các cặp đỉnh, lần này tách mỗi đỉnh $x$ không phải nguồn hay đích thành hai đỉnh $x_1$ và $x_2$, đồng thời nối cạnh $(x_1, x_2)$. Thay tất cả các cạnh $(u, v)$ trong đồ thị ban đầu bằng hai cạnh $(u_2, v_1)$ và $(v_2, u_1)$. Khi đó, luồng cực đại bằng kích thước tập cắt đỉnh nhỏ nhất giữa $s$ và $t$ (còn gọi là độ liên thông đỉnh cục bộ). Độ phức tạp tương tự như khi tính độ liên thông cạnh bằng luồng cực đại.

**Trang này được dịch từ các bài viết [Рёберная связность. Свойства и нахождение](http://e-maxx.ru/algo/rib_connectivity), [Вершинная связность. Свойства и нахождение](http://e-maxx.ru/algo/vertex_connectivity) và bản dịch tiếng Anh của chúng [Edge connectivity/Vertex connectivity](https://cp-algorithms.com/graph/edge_vertex_connectivity.html). Trong đó, bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**

## Đọc thêm

-   Bài báo [*Connectivity Algorithms*](https://www.cse.msu.edu/~cse835/Papers/Graph_connectivity_revised.pdf) giới thiệu những tiến bộ gần đây trong các thuật toán tính độ liên thông. Độc giả quan tâm có thể tự tham khảo thêm.
