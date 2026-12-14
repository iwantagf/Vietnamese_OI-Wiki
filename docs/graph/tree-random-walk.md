Cho một cây có gốc, tại một đỉnh nào đó trên cây có một đồng xu, tại một thời điểm đồng xu sẽ di chuyển với xác suất bằng nhau đến các đỉnh kề, hỏi khoảng cách kỳ vọng để đồng xu di chuyển đến đỉnh kề.

## Các định nghĩa cần dùng

-   $T=(V,E)$: Cây đang xét
-   $d(u)$: Bậc của đỉnh $u$
-   $w(u,v)$: Trọng số của cạnh nối giữa đỉnh $u$ và đỉnh $v$
-   $p_u$: Đỉnh cha của đỉnh $u$
-   $\textit{root}$: Đỉnh gốc của cây
-   $\textit{son}_u$: Tập hợp các đỉnh con của đỉnh $u$
-   $\textit{sibling}_u$: Tập hợp các đỉnh anh em của đỉnh $u$

## Khoảng cách kỳ vọng khi đi về phía đỉnh cha

Đặt $f(u)$ là khoảng cách kỳ vọng để đỉnh $u$ đi đến đỉnh cha $p_u$ của nó, khi đó ta có:

$$
f(u) = \cfrac{w(u,p_u) + \sum\limits_{v \in \textit{son}_u}(w(u,v) + f(v) + f(u))}{d(u)}
$$

Nửa đầu ở tử số biểu thị việc đi thẳng đến đỉnh cha, nửa sau biểu thị việc đi đến đỉnh con trước rồi từ đỉnh con quay trở lại, sau đó mới đi về phía đỉnh cha; mẫu số $d(u)$ biểu thị xác suất đi từ đỉnh $u$ đến bất kỳ đỉnh kề nào của nó là như nhau.

Rút gọn như sau:

$$
\begin{aligned}
    f(u) &= \cfrac{w(u,p_u) + \sum\limits_{v \in \textit{son}_u}(w(u,v) + f(v) + f(u))}{d(u)} \\
         &= \cfrac{w(u,p_u) + \sum\limits_{v \in \textit{son}_u}(w(u,v) + f(v)) + (d(u)-1)f(u)}{d(u)} \\
         &= w(u,p_u) + \sum\limits_{v \in \textit{son}_u}(w(u,v) + f(v)) \\
         &= \sum\limits_{(u,t) \in E}w(u,t) + \sum\limits_{v \in \textit{son}_u}f(v)
\end{aligned}
$$

Đối với đỉnh lá $l$, trạng thái ban đầu là $f(l) = w(p_l, l)$.

Khi trọng số của tất cả các cạnh trên cây đều bằng $1$, công thức trên có thể rút gọn thành:

$$
f(u) = d(u) + \sum\limits_{v \in \textit{son}_u}f(v)
$$

Tức là tổng bậc của tất cả các đỉnh trong cây con gốc $u$, hay nói cách khác là hai lần kích thước của cây con gốc $u$ trừ đi $1$ (mỗi đỉnh đều có duy nhất một cạnh nối tới cha của nó, ngoại trừ cạnh giữa $u$ và $p_u$ chỉ đóng góp $1$ bậc, mỗi cạnh còn lại sẽ đóng góp $2$ bậc).

## Khoảng cách kỳ vọng khi đi về phía đỉnh con

Đặt $g(u)$ là khoảng cách kỳ vọng để đỉnh $p_u$ đi đến đỉnh con $u$ của nó, khi đó ta có:

$$
g(u) = \cfrac{w(p_u,u) + \left(w(p_u,p_{p_u})+g(p_u)+g(u)\right) + \sum\limits_{s \in \textit{sibling}_u}(w(p_u,s)+f(s)+g(u))}{d(p_u)}
$$

Phần thứ nhất ở tử số biểu thị việc đi thẳng đến đỉnh con $u$, phần thứ hai biểu thị việc đi đến đỉnh cha trước rồi từ đỉnh cha quay trở lại, sau đó mới đi về phía đỉnh $u$, phần thứ ba biểu thị việc đi đến đỉnh anh em của $u$ trước rồi từ đó quay trở lại, sau đó mới đi về phía đỉnh $u$; mẫu số $d(p_u)$ biểu thị xác suất đi từ đỉnh $p_u$ đến bất kỳ đỉnh kề nào của nó là như nhau.

Rút gọn như sau:

$$
\begin{aligned}
    g(u) &= \cfrac{w(p_u,u) + \left(w(p_u,p_{p_u})+g(p_u)+g(u)\right) + \sum\limits_{s \in \textit{sibling}_u}(w(p_u,s)+f(s)+g(u))}{d(p_u)} \\
         &= \cfrac{w(p_u,u) + w(p_u,p_{p_u}) + g(p_u) + \sum\limits_{s \in \textit{sibling}_u}\left(w(p_u,s)+f(s)\right)+(d(p_u)-1)g(u)}{d(p_u)} \\
         &= w(p_u,u) + w(p_u,p_{p_u}) + g(p_u) + \sum\limits_{s \in \textit{sibling}_u}(w(p_u,s)+f(s)) \\
         &= \sum\limits_{(p_u,t) \in E}w(p_u,t) + g(p_u) + \sum\limits_{s \in \textit{sibling}_u}f(s) \\
         &= \sum\limits_{(p_u,t) \in E}w(p_u,t) + g(p_u) + \left(f(p_u)-\sum\limits_{(p_u,t) \in E}w(p_u,t)-f(u)\right) \\
         &= g(p_u) + f(p_u) - f(u)
\end{aligned}
$$

Trạng thái ban đầu là $g(\text{root}) = 0$.

## Cài đặt (lấy cây không trọng số làm ví dụ)

```cpp
vector<int> G[MAXN];

void dfs1(int u, int p) {
  f[u] = G[u].size();
  for (auto v : G[u]) {
    if (v == p) continue;
    dfs1(v, u);
    f[u] += f[v];
  }
}

void dfs2(int u, int p) {
  if (u != root) g[u] = g[p] + f[p] - f[u];
  for (auto v : G[u]) {
    if (v == p) continue;
    dfs2(v, u);
  }
}
```
