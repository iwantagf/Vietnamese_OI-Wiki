author: Ir1d, sshwy, GavinZhengOI, Planet6174, ouuan, Marcythm, ylxmf2005, 0xis-cn

Đọc thêm: [Thành phần song liên thông (BCC)](./bcc.md)

Định nghĩa chặt chẽ hơn về khớp và cầu có thể tham khảo tại [Các khái niệm liên quan đến Lý thuyết đồ thị](./concept.md).

## Khớp

> Đối với một đồ thị vô hướng, nếu sau khi xóa một đỉnh mà số thành phần liên thông cực đại của đồ thị tăng lên, thì đỉnh đó là khớp (hay còn gọi là đỉnh cắt) của đồ thị.

### Quy trình

Nếu chúng ta thử xóa từng đỉnh và kiểm tra tính liên thông của đồ thị, độ phức tạp sẽ rất cao. Vì vậy, ta sẽ giới thiệu một thuật toán thường dùng: Tarjan.

Trước tiên, hãy xét đồ thị sau:

![](./images/cut1.svg)

Dễ dàng nhận thấy khớp là 2, và đồ thị này chỉ có duy nhất một khớp đó.

Trước tiên, chúng ta đánh dấu thời điểm (thứ tự duyệt) cho các đỉnh theo thứ tự DFS.

![](./images/cut2.svg)

Chúng ta lưu thông tin này vào một mảng gọi là `dfn`.

Cần thêm một mảng khác là `low`, dùng để lưu thời điểm nhỏ nhất có thể đi tới được mà không đi qua đỉnh cha của nó.

Ví dụ `low[2]` là 1, `low[5]` và `low[6]` là 3.

Sau khi bắt đầu DFS, căn cứ để xác định khớp là: đối với một đỉnh $u$, nếu tồn tại ít nhất một đỉnh $v$ (con của $u$) sao cho $low_v \geq dfn_u$, tức là không thể quay lại tổ tiên, thì đỉnh $u$ là một khớp.

Căn cứ này duy nhất không áp dụng cho đỉnh bắt đầu tìm kiếm, đỉnh này cần được xét đặc biệt: nếu đỉnh đó không phải là khớp, thì các đường đi khác cũng có thể đi tới tất cả các nút, do đó từ đỉnh bắt đầu chỉ "duyệt xuống dưới một lần", tức là trong cây tìm kiếm chỉ có một nút con. Nếu trong cây tìm kiếm có từ hai con trở lên, thì nó chắc chắn là khớp (hãy tưởng tượng ở hình trên nếu bắt đầu tìm kiếm từ 2, trong cây tìm kiếm sẽ có hai nút con: 3 hoặc 4 và 5 hoặc 6). Nếu chỉ có một con, thì việc xóa nó đi sẽ không gây ra bất kỳ ảnh hưởng nào. Chẳng hạn như đồ thị dưới đây, ở đây tạo thành một chu trình.

![](./images/cut3.svg)

Khi duyệt các con của 1, giả sử DFS tới 2 trước, đánh dấu đã thăm, rồi đệ quy tới 4, sau đó từ 4 tới 3; khi quay lui phát hiện 3 đã được thăm, nên 1 không phải là khớp.

Mã giả cập nhật `low` như sau:

$$
\begin{array}{ll}
1 & \textbf{if } v \text{ is a son of } u \\
2 & \qquad \text{low}_u = \min(\text{low}_u, \text{low}_v) \\
3 & \textbf{else} \\
4 & \qquad \text{low}_u = \min(\text{low}_u, \text{dfn}_v) \\
\end{array}
$$

### Bài tập ví dụ

[Luogu P3388【Mẫu】Khớp (Đỉnh cắt)](https://www.luogu.com.cn/problem/P3388)

??? note "Mã nguồn bài tập ví dụ"
    ```cpp
    --8<-- "docs/graph/code/cut/cut_1.cpp"
    ```

## Cầu (Khi không có cạnh bội)

Tương tự như khớp, còn gọi là cầu.

> Đối với một đồ thị vô hướng, nếu sau khi xóa một cạnh mà số thành phần liên thông trong đồ thị tăng lên, thì cạnh đó được gọi là cầu (hay cạnh cắt). Nói một cách chặt chẽ: giả sử có đồ thị liên thông $G=\{V,E\}$, $e$ là một cạnh trong đó (tức $e \in E$), nếu $G-e$ không liên thông, thì cạnh $e$ là một cầu (cạnh cắt) của đồ thị $G$.

Chẳng hạn, trong hình dưới đây,

![Hình minh họa cầu](./images/bridge1.svg)

Cạnh màu đỏ chính là cầu.

### Quy trình

Tương tự như khớp, chỉ cần sửa một chỗ thành $low_v>dfn_u$ là được, và không cần xét riêng vấn đề đỉnh gốc.

Cầu không liên quan đến việc có phải là đỉnh gốc hay không. Trước đây khi tìm khớp, ta xét việc đỉnh $v$ không thể quay lại đỉnh tổ tiên (bao gồm cả đỉnh cha) mà không đi qua đỉnh cha $u$, nên đỉnh $u$ là khớp. Nếu $low_v=dfn_u$ có nghĩa là vẫn có thể quay lại đỉnh cha; nếu đỉnh $v$ không thể quay lại tổ tiên và cũng không có đường nào khác quay lại cha, thì cạnh $u-v$ chính là cầu.

### Cài đặt

Đoạn mã dưới đây cài đặt thuật toán tìm cầu cho đồ thị vô hướng **không có cạnh bội**, trong đó, khi `isbridge[x]` đúng, `(father[x],x)` là một cầu.

=== "C++"
    ```cpp
    int low[MAXN], dfn[MAXN], idx;
    bool isbridge[MAXN];
    vector<int> G[MAXN];
    int cnt_bridge;
    int father[MAXN];
    
    void tarjan(int u, int fa) {
      father[u] = fa;
      low[u] = dfn[u] = ++idx;
      for (const auto &v : G[u]) {
        if (!dfn[v]) {
          tarjan(v, u);
          low[u] = min(low[u], low[v]);
          if (low[v] > dfn[u]) {
            isbridge[v] = true;
            ++cnt_bridge;
          }
        } else if (v != fa) {
          low[u] = min(low[u], dfn[v]);
        }
      }
    }
    ```

=== "Python"
    ```python
    low = [0] * MAXN
    dfn = [0] * MAXN
    idx = 0
    isbridge = [False] * MAXN
    G = [[] for i in range(MAXN)]
    cnt_bridge = 0
    father = [0] * MAXN
    
    
    def tarjan(u, fa):
        global idx, cnt_bridge
        father[u] = fa
        idx = idx + 1
        low[u] = dfn[u] = idx
        for i in range(0, len(G[u])):
            v = G[u][i]
            if dfn[v] == False:
                tarjan(v, u)
                low[u] = min(low[u], low[v])
                if low[v] > dfn[u]:
                    isbridge[v] = True
                    cnt_bridge = cnt_bridge + 1
            elif v != fa:
                low[u] = min(low[u], dfn[v])
    ```

## Cầu (Khi có cạnh bội)

Tuy nhiên, cách làm khi không có cạnh bội ở trên sẽ gặp vấn đề trên đồ thị vô hướng có cạnh bội.

Vì giữa hai nút có thể có nhiều hơn một cạnh, khi đó không cạnh nào trong số chúng là cầu.

### Quy trình

Một hướng tiếp cận là đổi tham số `fa` thành chỉ số của cạnh vừa đi qua (mỗi cạnh có một chỉ số thống nhất), tức là đổi "không cập nhật bằng đỉnh cha" thành "không cập nhật bằng cạnh vừa đi tới".

Một hướng tiếp cận đơn giản hơn là đặt một biến đánh dấu để kiểm tra xem đã có một cạnh đi tới đỉnh cha hay chưa; sau khi đã đánh dấu, nếu gặp lại đỉnh cha thì cập nhật bình thường.

Đoạn mã dưới đây cài đặt thuật toán tìm cầu cho đồ thị vô hướng có thể **có cạnh bội**.

=== "C++"
    ```cpp
    int low[MAXN], dfn[MAXN], idx;
    bool isbridge[MAXN];
    vector<int> G[MAXN];
    int cnt_bridge;
    int father[MAXN];
    
    void tarjan(int u, int fa) {
      bool flag = false;
      father[u] = fa;
      low[u] = dfn[u] = ++idx;
      for (const auto &v : G[u]) {
        if (!dfn[v]) {
          tarjan(v, u);
          low[u] = min(low[u], low[v]);
          if (low[v] > dfn[u]) {
            isbridge[v] = true;
            ++cnt_bridge;
          }
        } else {
          if (v != fa || flag)
            low[u] = min(low[u], dfn[v]);
          else
            flag = true;
        }
      }
    }
    ```

## Luyện tập

-   [P3388【Mẫu】Khớp (Đỉnh cắt)](https://www.luogu.com.cn/problem/P3388)
-   [POJ2117 Electricity](http://poj.org/problem?id=2117)
-   [HDU4738 Caocao's Bridges](https://acm.hdu.edu.cn/showproblem.php?pid=4738)
-   [HDU2460 Network](https://acm.hdu.edu.cn/showproblem.php?pid=2460)
-   [POJ1523 SPF](http://poj.org/problem?id=1523)

Thuật toán Tarjan còn có nhiều ứng dụng khác, phổ biến như tìm thành phần liên thông mạnh (SCC), nén đồ thị (thu gọn điểm), hay giải bài toán 2-SAT, v.v.
