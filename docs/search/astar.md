Bài viết này giới thiệu thuật toán tìm kiếm A\*.

Thuật toán tìm kiếm A\* (A\* search algorithm, A\* đọc là A-star), gọi tắt là thuật toán A\*, là một thuật toán tìm đường đi ngắn nhất giữa điểm bắt đầu và điểm kết thúc cho trước trên đồ thị có hướng có trọng số. Nó thuộc nhóm thuật toán duyệt đồ thị (graph traversal) và tìm kiếm ưu tiên tốt nhất (best-first search), đồng thời cũng là một cải tiến của [BFS](./bfs.md).

## Quá trình thực hiện

Mục tiêu của thuật toán A\* là tìm đường đi ngắn nhất từ đỉnh bắt đầu $s$ đến đỉnh kết thúc $t$ trên đồ thị có hướng. Đặt $d(x,y)$ là khoảng cách giữa hai đỉnh $x$ và $y$, tức là độ dài đường đi ngắn nhất giữa chúng. Ký hiệu $g(x)=d(s,x)$ là hàm khoảng cách từ đỉnh bắt đầu $s$ đến đỉnh $x$, $h^*(x)$ là hàm khoảng cách từ đỉnh $x$ đến đỉnh kết thúc $t$, và $h(x)$ là một ước lượng của $h^*(x)$[^note1]. Cuối cùng, ký hiệu ước lượng độ dài đường đi ngắn nhất xuất phát từ $s$ đi qua $x$ để tới $t$ là

$$
f(x) = g(x) + h(x).
$$

Khi tìm kiếm, mỗi lần thuật toán A\* lấy ra từ hàng đợi ưu tiên một đỉnh có giá trị $f$ nhỏ nhất. Sau đó, đẩy tất cả các đỉnh kề kế tiếp $x$ của nó vào hàng đợi ưu tiên, và sử dụng giá trị thực tế đã ghi nhận $g(x)$ cùng ước lượng $h(x)$ để cập nhật $f(x)$.

## Tính chất

Do giá trị thực tế của $h^*(x)$ chưa được biết trong quá trình tìm kiếm, ta cần sử dụng một hàm $h(x)$ dễ tính toán làm ước lượng cho nó. Độ phức tạp thực tế của tìm kiếm A\* phụ thuộc vào tính chất của hàm ước lượng $h(x)$ này. Dễ hình dung rằng, nếu $h\equiv h^*$, nghĩa là ước lượng hoàn toàn chính xác, thì quá trình tìm kiếm sẽ đi theo đúng đường đi ngắn nhất. Ngược lại, nếu $h\equiv 0$, thuật toán A\* sẽ suy biến thành [thuật toán Dijkstra](./../graph/shortest-path.md#thuật-toán-dijkstra); khi $h\equiv 0$ và trọng số cạnh đều bằng $1$, đó chính là [BFS](./bfs.md).

Giả sử đồ thị không có cạnh trọng số âm. Nếu ước lượng $h(x)$ không bao giờ vượt quá khoảng cách thực tế $h^*(x)$, tức là $0\le h\le h^*$, thì thuật toán A\* chắc chắn sẽ tìm được nghiệm tối ưu. Hàm ước lượng $h(x)$ thỏa mãn điều kiện này được gọi là **khả chấp** (admissible). Theo thảo luận ở trên, $h$ càng gần $h^*$ thì hiệu suất của thuật toán A\* tương ứng càng cao. Nói chung, trong trường hợp tệ nhất, thuật toán sẽ duyệt qua tất cả các đỉnh thỏa mãn

$$
f(x) = g(x) + h(x) \le C^*
$$

trong đó $C^*$ là khoảng cách ngắn nhất giữa đỉnh bắt đầu $s$ và đỉnh kết thúc $t$. Về mặt trực giác, $h$ càng gần $h^*$, thì ở mỗi bước mở rộng, số đỉnh kế tiếp thỏa mãn điều kiện trên càng ít, do đó số nhánh mà thuật toán tìm kiếm càng ít. Vì vậy, thuật toán A\* có thể được xem như một cách tối ưu hóa «cắt tỉa» cho thuật toán tìm kiếm.

Nếu $h$ không chỉ khả chấp mà còn **nhất quán** (consistent), tức là

$$
h(x) \le h(y) + d(x, y),
$$

thì thuật toán A\* sẽ không đưa lại vào hàng đợi những đỉnh đã từng được lấy ra khỏi hàng đợi. Điều kiện nhất quán có thể được hiểu như bất đẳng thức tam giác giữa các đỉnh $x,y,t$.

## Bài tập ví dụ

Một ứng dụng kinh điển của thuật toán A\* là giải bài toán đường đi ngắn thứ $k$. Về mô tả bài toán, cách làm bằng A\*, cũng như cách làm bằng Persistent Mergeable Heap có độ phức tạp tốt hơn, vui lòng xem trang [Bài toán đường đi ngắn thứ k](./../graph/kth-path.md).

Mục này giới thiệu một bài toán kinh điển có thể giải bằng thuật toán A\*.

???+ example "[Bài toán 8 số](https://www.luogu.com.cn/problem/P1379)"
    Trên bàn cờ $3\times 3$ có đặt tám quân cờ, mỗi quân cờ được đánh một số từ $1$ đến $8$. Trên bàn cờ còn lại một ô trống, ô trống được biểu diễn bằng $0$. Các quân cờ xung quanh ô trống có thể di chuyển vào ô trống, khi đó vị trí ban đầu của quân cờ sẽ trở thành ô trống. Cho một trạng thái ban đầu và một trạng thái đích (để bài toán đơn giản, giả sử trạng thái đích như bên dưới), hãy tìm một cách di chuyển từ trạng thái ban đầu đến trạng thái đích với số bước ít nhất.
    
    $$
    \begin{aligned}
    123\\
    804\\
    765
    \end{aligned}
    $$

??? note "Ý tưởng giải"
    Hàm $h$ có thể được định nghĩa là số lượng quân cờ không nằm đúng vị trí cần đứng của nó. Dễ thấy $h$ vừa khả chấp vừa nhất quán. Bài toán này có thể giải bằng thuật toán A\*.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/search/code/astar/astar_1.cpp"
    ```

## Tài liệu tham khảo và chú thích

-   [A\* search algorithm - Wikipedia](https://en.wikipedia.org/wiki/A*_search_algorithm)

[^note1]: Chữ $h$ ở đây mang nghĩa heuristic. Xem chi tiết tại [Tìm kiếm heuristic - Wikipedia](https://zh.wikipedia.org/wiki/%E5%90%AF%E5%8F%91%E5%BC%8F%E6%90%9C%E7%B4%A2) và mục Bounded relaxation trong [A\* search algorithm - Wikipedia](https://en.wikipedia.org/wiki/A*_search_algorithm#Bounded_relaxation).
