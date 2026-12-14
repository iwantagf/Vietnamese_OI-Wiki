author: Chrogeek, Enter-tainer, HeRaNO, Ir1d, Marcythm, ShadowsEpic, StudyingFather, Xeonacid, bear-good, billchenchina, diauweb, diauweb, greyqz, kawa-yoiko, ouuan, partychicken, sshwy, stevebraveman, zhouyuyang2002, renbaoshuo, Hszzzx, y-kx-b, toprise

## Định nghĩa

Trước khi đọc các nội dung dưới đây, hãy chắc chắn rằng bạn đã đọc phần [Khái niệm cơ bản về Lý thuyết đồ thị](./concept.md) và [Cơ bản về Cây](./tree-basic.md), đồng thời nắm rõ các định nghĩa sau:

1.  Đồ thị con bao trùm (Spanning Subgraph)
2.  Cây khung (Spanning Tree)

Ta định nghĩa **Cây khung nhỏ nhất** (Minimum Spanning Tree, MST) của một đồ thị vô hướng liên thông là cây khung có tổng trọng số các cạnh nhỏ nhất.

Lưu ý: Chỉ đồ thị liên thông mới có cây khung; đối với đồ thị không liên thông, chỉ tồn tại rừng khung (Spanning Forest).

## Thuật toán Kruskal

Thuật toán Kruskal là một thuật toán tìm cây khung nhỏ nhất phổ biến và dễ cài đặt, do Kruskal phát minh. Tư tưởng cơ bản của thuật toán là thêm dần các cạnh theo thứ tự trọng số từ nhỏ đến lớn; đây là một thuật toán tham lam.

### Kiến thức tiên quyết

[DSU (Disjoint Set Union)](../ds/dsu.md), [Tham lam](../basic/greedy.md), [Lưu trữ đồ thị](./save.md).

### Cài đặt

Minh họa:

![](./images/mst-2.apng)

Mã giả:

<!--
```pseudo
\begin{algorithm}
\caption{Kruskal}
\begin{algorithmic}
\INPUT{ The edges of the graph $e$ where each element in $e$ is $(u, v, w)$ denoting that there is an edge between $u$ and $v$ weighted $w$. }
\OUTPUT The edges of the MST of the input graph
\STATE $result \gets \varnothing$
\STATE sort $e$ into nondecreasing order by weight $w$
\FOR{each $(u, v, w)$ in the sorted $e$}
    \IF{$u$ \AND $v$ are not connected in the union-find set}
        \STATE connect $u$ \AND $v$ in the union-find set
        \STATE $result \gets result \bigcup (u, v, w)$
    \ENDIF
\ENDFOR
\RETURN $result$
\end{algorithmic}
\end{algorithm}
```
-->

$$
\begin{array}{ll}
1 &  \textbf{Input. } \text{The edges of the graph } e , \text{ where each element in } e \text{ is } (u, v, w) \\
  &  \text{ denoting that there is an edge between } u \text{ and } v \text{ weighted } w . \\
2 &  \textbf{Output. } \text{The edges of the MST of the input graph}.\\
3 &  \textbf{Method. } \\ 
4 &  result \gets \varnothing \\
5 &  \text{sort } e \text{ into nondecreasing order by weight } w \\ 
6 &  \textbf{for} \text{ each } (u, v, w) \text{ in the sorted } e \\ 
7 &  \qquad \textbf{if } u \text{ and } v \text{ are not connected in the union-find set } \\ 
8 &  \qquad\qquad \text{connect } u \text{ and } v \text{ in the union-find set} \\
9 &  \qquad\qquad  result \gets result\;\bigcup\ \{(u, v, w)\} \\
10 &  \textbf{return }  result
\end{array}
$$

Thuật toán tuy đơn giản nhưng cần cấu trúc dữ liệu tương ứng để hỗ trợ…… Cụ thể là: duy trì một khu rừng, truy vấn xem hai đỉnh có nằm trong cùng một cây hay không, và nối hai cây lại với nhau.

Nói một cách trừu tượng hơn: duy trì một tập hợp các **tập hợp**, truy vấn xem hai phần tử có thuộc cùng một tập hợp không, và hợp nhất hai tập hợp.

Trong đó, việc kiểm tra hai đỉnh có liên thông hay không và nối hai đỉnh có thể được duy trì bằng DSU.

Nếu sử dụng thuật toán sắp xếp có độ phức tạp $O(m\log m)$ và DSU có độ phức tạp $O(m\alpha(m, n))$ hoặc $O(m\log n)$, ta sẽ thu được thuật toán Kruskal với độ phức tạp thời gian là $O(m\log m)$.

### Chứng minh

Ý tưởng rất đơn giản: để tạo ra một cây khung nhỏ nhất, ta bắt đầu từ cạnh có trọng số nhỏ nhất, lần lượt thêm các cạnh theo thứ tự trọng số tăng dần. Nếu một lần thêm cạnh tạo thành chu trình thì bỏ cạnh đó đi, cho đến khi thêm đủ $n-1$ cạnh, tức là đã tạo thành một cây.

Chứng minh: Sử dụng quy nạp để chứng minh rằng tại mọi thời điểm, tập cạnh được thuật toán Kruskal chọn luôn nằm trong một MST nào đó.

Cơ sở: Khi thuật toán mới bắt đầu, điều này hiển nhiên đúng (vì cây khung nhỏ nhất tồn tại).

Quy nạp: Giả sử tại một thời điểm điều này đúng, tập cạnh hiện tại là $F$, gọi $T$ là MST chứa $F$, xét cạnh tiếp theo được thêm vào là $e$.

Nếu $e$ thuộc $T$, thì điều này hiển nhiên đúng.

Ngược lại, $T+e$ chắc chắn tồn tại một chu trình; xét một cạnh khác $f$ trên chu trình này không thuộc $F$ (chắc chắn tồn tại ít nhất một cạnh như vậy).

Thứ nhất, trọng số của $f$ chắc chắn không nhỏ hơn $e$, nếu không $f$ đã được chọn trước $e$.

Thứ hai, trọng số của $f$ chắc chắn không lớn hơn $e$, nếu không $T+e-f$ sẽ là một cây khung tốt hơn $T$.

Do đó, $T+e-f$ vẫn chứa $F$ và cũng là một cây khung nhỏ nhất, phép quy nạp được chứng minh.

### Bài tập ví dụ

???+ note "[Luogu P1195 口袋的天空 (Bầu trời trong túi)](https://www.luogu.com.cn/problem/P1195)"
    Có $n$ đám mây, bạn cần nối chúng thành $k$ cây kẹo bông. Để nối đám mây $X_i$ và $Y_i$ cần chi phí $L_i$. Tìm chi phí nhỏ nhất.

??? note "Mã nguồn bài tập ví dụ"
    === "C++"
        ```cpp
        --8<-- "docs/graph/code/mst/mst_3.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/graph/code/mst/mst_3.py"
        ```
    
    === "Java"
        ```java
        --8<-- "docs/graph/code/mst/mst_3.java"
        ```

## Thuật toán Prim

Thuật toán Prim là một thuật toán tìm cây khung nhỏ nhất phổ biến và dễ cài đặt khác. Tư tưởng cơ bản của thuật toán này là bắt đầu từ một đỉnh, liên tục thêm đỉnh mới (thay vì thêm cạnh như thuật toán Kruskal).

### Cài đặt

Minh họa:

![](./images/mst-3.apng)

Cụ thể, mỗi lần ta chọn một đỉnh có khoảng cách nhỏ nhất, và dùng các cạnh mới từ đỉnh đó để cập nhật khoảng cách của các đỉnh khác.

Thực chất giống như thuật toán Dijkstra, mỗi lần tìm đỉnh có khoảng cách nhỏ nhất, ta có thể tìm trực tiếp (vét cạn) hoặc duy trì bằng heap.

Cách tối ưu bằng heap tương tự như tối ưu heap của Dijkstra, nhưng nếu dùng binary heap hoặc các heap không hỗ trợ thao tác decrease-key trong $O(1)$, độ phức tạp sẽ không tốt hơn Kruskal, hơn nữa hằng số thời gian cũng lớn hơn Kruskal. Vì vậy, trong trường hợp thông thường người ta đều dùng thuật toán Kruskal; trên đồ thị dày đặc, đặc biệt là đồ thị đầy đủ, độ phức tạp của Prim vét cạn tốt hơn Kruskal, nhưng trên thực tế **không nhất thiết** chạy nhanh hơn.

Vét cạn: $O(n^2+m)$.

Binary heap: $O((n+m) \log n)$.

Fibonacci heap: $O(n \log n + m)$.

Mã giả:

$$
\begin{array}{ll}
1 &  \textbf{Input. } \text{The nodes of the graph }V\text{ ; the function }g(u, v)\text{ which}\\
  &  \text{means the weight of the edge }(u, v)\text{; the function }adj(v)\text{ which}\\
  &  \text{means the nodes adjacent to }v.\\
2 &  \textbf{Output. } \text{The sum of weights of the MST of the input graph.} \\
3 &  \textbf{Method.} \\
4 &  result \gets 0 \\
5 & \text{choose an arbitrary node in }V\text{ to be the }root \\
6 &  dis(root)\gets 0 \\
7 &  \textbf{for } \text{each node }v\in(V-\{root\}) \\
8 &  \qquad  dis(v)\gets\infty \\
9 &  rest\gets V \\
10 &  \textbf{while }  rest\ne\varnothing \\
11 &  \qquad cur\gets \text{the node with the minimum }dis\text{ in }rest \\
12 &  \qquad  result\gets result+dis(cur) \\
13 &  \qquad  rest\gets rest-\{cur\} \\
14 &  \qquad  \textbf{for}\text{ each node }v\in adj(cur) \\
15 &  \qquad\qquad  dis(v)\gets\min(dis(v), g(cur, v)) \\
16 &  \textbf{return }  result 
\end{array}
$$

Lưu ý: Đoạn mã trên chỉ tính tổng trọng số của cây khung nhỏ nhất; nếu muốn in ra cấu trúc cây khung, cần ghi lại xem $dis$ của mỗi đỉnh tương ứng với cạnh nào.

??? note "Cài đặt thuật toán"
    ```cpp
    // Thuật toán Prim tối ưu bằng binary heap.
    #include <cstring>
    #include <iostream>
    #include <queue>
    using namespace std;
    constexpr int N = 5050, M = 2e5 + 10;
    
    struct E {
      int v, w, x;
    } e[M * 2];
    
    int n, m, h[N], cnte;
    
    void adde(int u, int v, int w) { e[++cnte] = E{v, w, h[u]}, h[u] = cnte; }
    
    struct S {
      int u, d;
    };
    
    bool operator<(const S &x, const S &y) { return x.d > y.d; }
    
    priority_queue<S> q;
    int dis[N];
    bool vis[N];
    
    int res = 0, cnt = 0;
    
    void Prim() {
      memset(dis, 0x3f, sizeof(dis));
      dis[1] = 0;
      q.push({1, 0});
      while (!q.empty()) {
        if (cnt >= n) break;
        int u = q.top().u, d = q.top().d;
        q.pop();
        if (vis[u]) continue;
        vis[u] = true;
        ++cnt;
        res += d;
        for (int i = h[u]; i; i = e[i].x) {
          int v = e[i].v, w = e[i].w;
          if (w < dis[v]) {
            dis[v] = w, q.push({v, w});
          }
        }
      }
    }
    
    int main() {
      cin >> n >> m;
      for (int i = 1, u, v, w; i <= m; ++i) {
        cin >> u >> v >> w, adde(u, v, w), adde(v, u, w);
      }
      Prim();
      if (cnt == n)
        cout << res;
      else
        cout << "No MST.";
      return 0;
    }
    ```

### Chứng minh

Bắt đầu từ một đỉnh bất kỳ, chia các đỉnh thành hai loại: đã thêm vào và chưa thêm vào.

Mỗi lần, từ các đỉnh chưa được thêm vào, tìm một đỉnh có trọng số cạnh nối tới tập các đỉnh đã thêm vào là nhỏ nhất.

Sau đó thêm đỉnh này vào, và nối cạnh có trọng số nhỏ nhất đó.

Lặp lại $n-1$ lần là xong.

Chứng minh: Tương tự, ta chứng minh rằng ở mỗi bước, luôn tồn tại một cây khung nhỏ nhất chứa tập cạnh đã chọn.

Cơ sở: Khi chỉ có một đỉnh, hiển nhiên đúng.

Quy nạp: Nếu ở một bước nào đó điều này đúng, tập cạnh hiện tại là $F$, thuộc cây khung nhỏ nhất $T$, tiếp theo sẽ thêm cạnh $e$.

Nếu $e$ thuộc $T$, thì điều này hiển nhiên đúng.

Ngược lại, xét trên chu trình trong $T+e$ một cạnh khác $f$ có thể thêm vào tập cạnh hiện tại.

Thứ nhất, trọng số của $f$ chắc chắn không nhỏ hơn trọng số của $e$, nếu không ta đã chọn $f$ chứ không phải $e$.

Thứ hai, trọng số của $f$ chắc chắn không lớn hơn trọng số của $e$, nếu không $T+e-f$ sẽ là một cây khung nhỏ hơn nữa.

Do đó, trọng số của $e$ và $f$ bằng nhau, $T+e-f$ cũng là một cây khung nhỏ nhất và chứa $F$.

## Thuật toán Boruvka

Tiếp theo xin giới thiệu một thuật toán khác để tìm cây khung nhỏ nhất — thuật toán Boruvka. Tư tưởng của thuật toán này là sự kết hợp của hai thuật toán trước đó. Nó có thể dùng để tìm rừng khung nhỏ nhất của đồ thị vô hướng (với đồ thị vô hướng liên thông thì chính là cây khung nhỏ nhất).

Trong các bài toán mà cạnh có nhiều tính chất đặc biệt, thuật toán Boruvka có ưu thế rõ rệt. Ví dụ như bài toán đồ thị đầy đủ [CF888G](https://codeforces.com/problemset/problem/888/G).

Để mô tả thuật toán này, ta cần đưa ra một số định nghĩa:

1.  Định nghĩa $E'$ là tập các cạnh của rừng khung nhỏ nhất hiện tại ta tìm được. Trong quá trình thực thi thuật toán, ta thêm dần các cạnh vào $E'$, định nghĩa **thành phần liên thông** là một tập đỉnh $V'\subseteq V$ sao cho hai đỉnh $u$, $v$ bất kỳ trong tập đỉnh này liên thông với nhau (đi được tới nhau) trên đồ thị con tạo bởi các cạnh trong $E'$.
2.  Định nghĩa **cạnh nhỏ nhất** của một thành phần liên thông là cạnh có trọng số nhỏ nhất trong số các cạnh nối nó tới các thành phần liên thông khác.

Ban đầu, $E'=\varnothing$, mỗi đỉnh tự tạo thành một thành phần liên thông:

1.  Xác định xem mỗi đỉnh thuộc về thành phần liên thông nào. Đặt trạng thái cho mọi thành phần liên thông là «chưa có cạnh nhỏ nhất».
2.  Duyệt qua từng cạnh $(u, v)$, nếu $u$ và $v$ không nằm trong cùng một thành phần liên thông, dùng trọng số của cạnh này để cập nhật cạnh nhỏ nhất cho thành phần liên thông chứa $u$ và thành phần liên thông chứa $v$.
3.  Nếu tất cả các thành phần liên thông đều không có cạnh nhỏ nhất, thoát khỏi chương trình; lúc này $E'$ chính là tập cạnh của rừng khung nhỏ nhất của đồ thị ban đầu. Ngược lại, thêm cạnh nhỏ nhất của mỗi thành phần liên thông (có cạnh nhỏ nhất) vào $E'$, rồi quay lại bước 1.

Dưới đây là một ví dụ minh họa bằng ảnh động (hình lấy từ [Wikipedia](https://en.wikipedia.org/wiki/Bor%C5%AFvka%27s_algorithm)):

![eg](./images/mst-1.apng)

Khi đồ thị ban đầu liên thông, sau mỗi lần lặp số lượng thành phần liên thông giảm đi ít nhất một nửa, thuật toán sẽ chỉ lặp không quá $O(\log V)$ lần; còn khi đồ thị ban đầu không liên thông thì tương đương với nhiều bài toán con, do đó độ phức tạp của thuật toán là $O(E\log V)$. Dưới đây là mã giả của thuật toán (chỉnh sửa từ [Wikipedia](https://en.wikipedia.org/wiki/Bor%C5%AFvka%27s_algorithm)):

$$
\begin{array}{ll}
1 &  \textbf{Input. } \text{A graph }G\text{ whose edges have distinct weights. } \\
2 &  \textbf{Output. } \text{The minimum spanning forest of }G .  \\
3 &  \textbf{Method. }  \\
4 & \text{Initialize a forest }F\text{ to be a set of one-vertex trees} \\
5 &  \textbf{while } \text{True} \\
6 &  \qquad \text{Find the components of }F\text{ and label each vertex of }G\text{ by its component } \\
7 &  \qquad \text{Initialize the cheapest edge for each component to "None"} \\
8 &  \qquad  \textbf{for } \text{each edge }(u, v)\text{ of }G  \\
9 &  \qquad\qquad  \textbf{if }  u\text{ and }v\text{ have different component labels} \\
10 &  \qquad\qquad\qquad  \textbf{if }  (u, v)\text{ is cheaper than the cheapest edge for the component of }u  \\
11 &  \qquad\qquad\qquad\qquad\text{ Set }(u, v)\text{ as the cheapest edge for the component of }u \\
12 &  \qquad\qquad\qquad  \textbf{if }  (u, v)\text{ is cheaper than the cheapest edge for the component of }v  \\
13 &  \qquad\qquad\qquad\qquad\text{ Set }(u, v)\text{ as the cheapest edge for the component of }v  \\
14 &  \qquad  \textbf{if }\text{ all components'cheapest edges are "None"} \\
15 &  \qquad\qquad  \textbf{return }  F \\
16 &  \qquad  \textbf{for }\text{ each component whose cheapest edge is not "None"} \\
17 &  \qquad\qquad\text{ Add its cheapest edge to }F \\
\end{array}
$$

Cần lưu ý rằng việc so sánh giữa các cạnh thường cần một tiêu chí phụ (ví dụ sắp xếp theo chỉ số cạnh), để phân biệt thứ tự khi trọng số các cạnh bằng nhau.

## Bài tập luyện tập

-   [「HAOI2006」聪明的猴子 (Chú khỉ thông minh)](https://www.luogu.com.cn/problem/P2504)
-   [「SCOI2005」繁忙的都市 (Đô thị bận rộn)](https://loj.ac/problem/2149)

## Tính duy nhất của cây khung nhỏ nhất

Xét tính duy nhất của cây khung nhỏ nhất. Nếu tồn tại một cạnh **không nằm trong tập cạnh của cây khung nhỏ nhất**, mà có thể thay thế cho một cạnh khác **có cùng trọng số và đang nằm trong tập cạnh của cây khung nhỏ nhất**, thì cây khung nhỏ nhất đó không duy nhất.

Đối với thuật toán Kruskal, ta chỉ cần đếm xem với trọng số hiện tại có thể thêm vào tối đa bao nhiêu cạnh, và thực tế đã thêm vào bao nhiêu cạnh. Nếu hai giá trị này khác nhau, điều đó chứng tỏ nhóm cạnh này cùng với các cạnh trước đó đã tạo thành một chu trình (trong chu trình này có ít nhất hai cạnh mang trọng số hiện tại, nếu không theo DSU thì cạnh này đã không thể thêm vào được), tức là cây khung nhỏ nhất không duy nhất.

Để tìm các cạnh có cùng trọng số với cạnh hiện tại, ta chỉ cần ghi lại con trỏ đầu và cuối, dùng hàng đợi đơn điệu là có thể giải quyết tốt bài toán trong độ phức tạp thời gian $O(\alpha(m))$ ($m$ là số cạnh) (về cơ bản tương đương thời gian của thuật toán gốc).

??? note "Bài tập ví dụ: [POJ 1679](http://poj.org/problem?id=1679)"
    ```cpp
    --8<-- "docs/graph/code/mst/mst_1.cpp"
    ```

## Cây khung nhỏ thứ hai

### Cây khung nhỏ thứ hai không nghiêm ngặt

#### Định nghĩa

Trong đồ thị vô hướng, là cây khung có tổng trọng số nhỏ nhất thỏa mãn tổng trọng số cạnh **lớn hơn hoặc bằng** tổng trọng số cạnh của cây khung nhỏ nhất.

#### Phương pháp giải

-   Tìm cây khung nhỏ nhất $T$ của đồ thị vô hướng, gọi tổng trọng số của nó là $M$.
-   Duyệt qua từng cạnh không được chọn $e = (u,v,w)$, tìm cạnh $e' = (s,t,w')$ có trọng số lớn nhất trên đường đi từ $u$ đến $v$ trong $T$, khi đó thay $e'$ bằng $e$ trong $T$, ta thu được một cây khung $T'$ có tổng trọng số $M' = M + w - w'$.
-   Lấy giá trị nhỏ nhất trong tất cả các kết quả $M'$ thu được từ các phép thay thế.

Làm thế nào để tìm giá trị lớn nhất của trọng số cạnh trên đường đi từ $u$ đến $v$?

Ta có thể dùng nâng nhị phân (Binary Lifting) để duy trì, tiền xử lý tổ tiên bậc $2^i$ của mỗi nút và trọng số cạnh lớn nhất trên đường đi tới tổ tiên bậc $2^i$ của nó, nhờ vậy trong quá trình tìm LCA bằng nâng nhị phân có thể trực tiếp tính được.

### Cây khung nhỏ thứ hai nghiêm ngặt

#### Định nghĩa

Trong đồ thị vô hướng, là cây khung có tổng trọng số nhỏ nhất thỏa mãn tổng trọng số cạnh **lớn hơn hẳn** tổng trọng số cạnh của cây khung nhỏ nhất.

#### Phương pháp giải

Xét quá trình tìm cây khung nhỏ thứ hai không nghiêm ngặt vừa rồi, tại sao nghiệm tìm được lại là không nghiêm ngặt?

Vì cây khung nhỏ nhất đảm bảo rằng trọng số cạnh lớn nhất trên đường đi từ $u$ đến $v$ trong cây khung chắc chắn **không lớn hơn** trọng số cạnh lớn nhất trên bất kỳ đường đi nào khác từ $u$ đến $v$. Nói cách khác, khi trọng số của cạnh dùng để thay thế bằng đúng trọng số của cạnh bị thay thế trong cây khung ban đầu, cây khung nhỏ thứ hai thu được sẽ là không nghiêm ngặt.

Cách giải quyết rất tự nhiên: khi duy trì trọng số cạnh lớn nhất trên đường đi tới tổ tiên bậc $2^i$, ta đồng thời duy trì **trọng số cạnh lớn thứ hai nghiêm ngặt**; khi trọng số của cạnh dùng để thay thế bằng với trọng số cạnh lớn nhất trên đường đi trong cây khung ban đầu, ta dùng giá trị lớn thứ hai nghiêm ngặt đó để thay thế.

Quá trình này có thể giải bằng nâng nhị phân với độ phức tạp $O(m \log m)$.

??? note "Cài đặt thuật toán"
    ```cpp
    #include <algorithm>
    #include <iostream>
    
    constexpr int INF = 0x3fffffff;
    constexpr long long INF64 = 0x3fffffffffffffffLL;
    
    struct Edge {
      int u, v, val;
    
      bool operator<(const Edge &other) const { return val < other.val; }
    };
    
    Edge e[300010];
    bool used[300010];
    
    int n, m;
    long long sum;
    
    class Tr {
     private:
      struct Edge {
        int to, nxt, val;
      } e[600010];
    
      int cnt, head[100010];
    
      int pnt[100010][22];
      int dpth[100010];
      // Trọng số cạnh lớn nhất trên đường đi tới tổ tiên
      int maxx[100010][22];
      // Trọng số cạnh lớn thứ hai trên đường đi tới tổ tiên, nếu không tồn tại thì là -INF
      int minn[100010][22];
    
     public:
      void addedge(int u, int v, int val) {
        e[++cnt] = Edge{v, head[u], val};
        head[u] = cnt;
      }
    
      void insedge(int u, int v, int val) {
        addedge(u, v, val);
        addedge(v, u, val);
      }
    
      void dfs(int now, int fa) {
        dpth[now] = dpth[fa] + 1;
        pnt[now][0] = fa;
        minn[now][0] = -INF;
        for (int i = 1; (1 << i) <= dpth[now]; i++) {
          pnt[now][i] = pnt[pnt[now][i - 1]][i - 1];
          int kk[4] = {maxx[now][i - 1], maxx[pnt[now][i - 1]][i - 1],
                       minn[now][i - 1], minn[pnt[now][i - 1]][i - 1]};
          // Lấy giá trị lớn nhất trong bốn giá trị
          std::sort(kk, kk + 4);
          maxx[now][i] = kk[3];
          // Lấy giá trị lớn thứ hai nghiêm ngặt
          int ptr = 2;
          while (ptr >= 0 && kk[ptr] == kk[3]) ptr--;
          minn[now][i] = (ptr == -1 ? -INF : kk[ptr]);
        }
    
        for (int i = head[now]; i; i = e[i].nxt) {
          if (e[i].to != fa) {
            maxx[e[i].to][0] = e[i].val;
            dfs(e[i].to, now);
          }
        }
      }
    
      int lca(int a, int b) {
        if (dpth[a] < dpth[b]) std::swap(a, b);
    
        for (int i = 21; i >= 0; i--)
          if (dpth[pnt[a][i]] >= dpth[b]) a = pnt[a][i];
    
        if (a == b) return a;
    
        for (int i = 21; i >= 0; i--) {
          if (pnt[a][i] != pnt[b][i]) {
            a = pnt[a][i];
            b = pnt[b][i];
          }
        }
        return pnt[a][0];
      }
    
      int query(int a, int b, int val) {
        int res = -INF;
        for (int i = 21; i >= 0; i--) {
          if (dpth[pnt[a][i]] >= dpth[b]) {
            if (val != maxx[a][i])
              res = std::max(res, maxx[a][i]);
            else
              res = std::max(res, minn[a][i]);
            a = pnt[a][i];
          }
        }
        return res;
      }
    } tr;
    
    int fa[100010];
    
    int find(int x) { return fa[x] == x ? x : fa[x] = find(fa[x]); }
    
    void Kruskal() {
      int tot = 0;
      std::sort(e + 1, e + m + 1);
      for (int i = 1; i <= n; i++) fa[i] = i;
    
      for (int i = 1; i <= m; i++) {
        int a = find(e[i].u);
        int b = find(e[i].v);
        if (a != b) {
          fa[a] = b;
          tot++;
          tr.insedge(e[i].u, e[i].v, e[i].val);
          sum += e[i].val;
          used[i] = true;
        }
        if (tot == n - 1) break;
      }
    }
    
    int main() {
      std::ios::sync_with_stdio(false);
      std::cin.tie(nullptr);
    
      std::cin >> n >> m;
      for (int i = 1; i <= m; i++) {
        int u, v, val;
        std::cin >> u >> v >> val;
        e[i] = Edge{u, v, val};
      }
    
      Kruskal();
      long long ans = INF64;
      tr.dfs(1, 0);
    
      for (int i = 1; i <= m; i++) {
        if (!used[i]) {
          int _lca = tr.lca(e[i].u, e[i].v);
          // Tìm trọng số cạnh lớn nhất trên đường đi mà khác e[i].val
          long long tmpa = tr.query(e[i].u, _lca, e[i].val);
          long long tmpb = tr.query(e[i].v, _lca, e[i].val);
          // Cạnh như vậy có thể không tồn tại, chỉ cập nhật đáp án khi tồn tại
          if (std::max(tmpa, tmpb) > -INF)
            ans = std::min(ans, sum - std::max(tmpa, tmpb) + e[i].val);
        }
      }
      // In ra -1 nếu không tồn tại cây khung nhỏ thứ hai
      std::cout << (ans == INF64 ? -1 : ans) << '\n';
      return 0;
    }
    ```

## Cây khung nút cổ chai (Bottleneck Spanning Tree)

### Định nghĩa

Cây khung nút cổ chai của đồ thị vô hướng $G$ là một cây khung sao cho trọng số cạnh lớn nhất của nó là nhỏ nhất trong tất cả các cây khung của $G$.

### Tính chất

**Cây khung nhỏ nhất là điều kiện đủ nhưng không cần của cây khung nút cổ chai.** Tức là cây khung nhỏ nhất chắc chắn là cây khung nút cổ chai, còn cây khung nút cổ chai không nhất thiết là cây khung nhỏ nhất.

Chứng minh bằng phản chứng rằng cây khung nhỏ nhất chắc chắn là cây khung nút cổ chai: Giả sử trọng số cạnh lớn nhất trong cây khung nhỏ nhất là $w$. Nếu cây khung nhỏ nhất không phải là cây khung nút cổ chai, thì mọi cạnh của cây khung nút cổ chai đều có trọng số nhỏ hơn $w$. Ta chỉ cần xóa cạnh dài nhất trong cây khung nhỏ nhất ban đầu, rồi dùng một cạnh trong cây khung nút cổ chai để nối hai cây vừa tách ra; cây khung mới thu được chắc chắn có tổng trọng số nhỏ hơn cây khung nhỏ nhất ban đầu, điều này dẫn đến mâu thuẫn.

### Bài tập ví dụ

???+ note "POJ 2395 Out of Hay"
    Cho $n$ trang trại và $m$ con đường, các trang trại được đánh số từ $1$ đến $n$. Hiện có một người xuất phát từ trang trại số $1$ đi đến các trang trại khác. Hỏi trên đường đi anh ta cần mang theo lượng nước tối đa là bao nhiêu, biết rằng mỗi khi đến một trang trại anh ta có thể tiếp thêm nước, và tổng độ dài đường đi phải nhỏ nhất.
    Đề bài yêu cầu chính là cạnh lớn nhất của cây khung nút cổ chai, có thể giải quyết bằng cách tìm cây khung nhỏ nhất.

## Đường đi nút cổ chai nhỏ nhất

### Định nghĩa

Đường đi nút cổ chai nhỏ nhất từ $x$ đến $y$ trong đồ thị vô hướng $G$ là loại đường đi đơn sao cho trọng số cạnh lớn nhất trên đường đi này là nhỏ nhất trong tất cả các đường đi đơn từ $x$ đến $y$.

### Tính chất

Theo định nghĩa cây khung nhỏ nhất, trọng số cạnh lớn nhất trên đường đi nút cổ chai nhỏ nhất từ $x$ đến $y$ bằng trọng số cạnh lớn nhất trên đường đi từ $x$ đến $y$ trên cây khung nhỏ nhất. Mặc dù cây khung nhỏ nhất không duy nhất, nhưng trọng số cạnh lớn nhất trên đường đi từ $x$ đến $y$ ở mọi cây khung nhỏ nhất đều giống nhau và đều là giá trị nhỏ nhất. Nói cách khác, đường đi từ $x$ đến $y$ trên mọi cây khung nhỏ nhất đều là đường đi nút cổ chai nhỏ nhất.

Tuy nhiên, không phải mọi đường đi nút cổ chai nhỏ nhất đều tồn tại một cây khung nhỏ nhất sao cho nó là đường đi đơn từ $x$ đến $y$ trên cây đó.

Ví dụ hình dưới đây:

![](./images/mst-5.svg)

Đường đi nút cổ chai nhỏ nhất từ 1 đến 4 hiển nhiên có hai đường sau: 1-2-3-4 và 1-3-4.

Nhưng cạnh 1-2 sẽ không xuất hiện trong bất kỳ cây khung nhỏ nhất nào.

### Ứng dụng

Vì đường đi nút cổ chai nhỏ nhất không duy nhất, trong trường hợp thông thường đề bài sẽ hỏi trọng số cạnh lớn nhất trên đường đi nút cổ chai nhỏ nhất.

Nói cách khác, ta cần tìm giá trị max trên đường đi (chain) của cây khung nhỏ nhất.

Cả nâng nhị phân (Binary Lifting) và Heavy-Light Decomposition (HLD) đều có thể giải quyết bài toán này, ở đây không trình bày chi tiết thêm.

## Cây tái cấu trúc Kruskal (Kruskal Reconstruction Tree)

### Định nghĩa

Trong quá trình chạy Kruskal, ta sẽ lần lượt thêm các cạnh từ nhỏ đến lớn. Bây giờ ta vẫn làm theo thứ tự đó.

Đầu tiên tạo mới $n$ tập hợp, mỗi tập hợp có đúng một nút với trọng số đỉnh là $0$.

Mỗi lần thêm cạnh sẽ hợp nhất hai tập hợp; ta có thể tạo một nút mới có trọng số đỉnh bằng trọng số cạnh vừa thêm, đồng thời đặt gốc của hai tập hợp đó làm con trái và con phải của nút mới. Sau đó ta hợp nhất hai tập hợp và nút mới thành một tập hợp, lấy nút mới làm gốc.

Không khó để nhận thấy, sau $n-1$ lượt, ta thu được một cây nhị phân có đúng $n$ lá, đồng thời mỗi nút không phải lá có đúng hai con. Cây này được gọi là Cây tái cấu trúc Kruskal.

Lấy một ví dụ:

![](./images/mst-5.svg)

Cây tái cấu trúc Kruskal của đồ thị này như sau:

![](./images/mst-6.svg)

### Tính chất

Không khó để nhận thấy: giá trị nhỏ nhất của trọng số cạnh lớn nhất trên mọi đường đi đơn giữa hai đỉnh trong đồ thị gốc = giá trị lớn nhất trên đường đi đơn giữa hai đỉnh trên cây khung nhỏ nhất = trọng số của LCA của hai đỉnh trên Cây tái cấu trúc Kruskal.

Nói cách khác, tất cả các đỉnh $y$ có giá trị nhỏ nhất của trọng số cạnh lớn nhất trên đường đi đơn tới đỉnh $x$ thỏa mãn $\leq val$ đều nằm trong một cây con nào đó trên Cây tái cấu trúc Kruskal, và chính xác là toàn bộ các nút lá của cây con đó.

Trên Cây tái cấu trúc Kruskal, ta tìm nút nông nhất trên đường đi từ $x$ về gốc có trọng số $\leq val$. Hiển nhiên đây chính là nút gốc của cây con chứa tất cả các đỉnh thỏa mãn điều kiện.

Nếu cần tìm giá trị lớn nhất của trọng số cạnh nhỏ nhất trên mọi đường đi đơn giữa hai đỉnh trong đồ thị gốc, thì trong quá trình chạy Kruskal ta thêm cạnh theo thứ tự trọng số từ lớn đến nhỏ.

??? note "[「LOJ 137」Đường đi nút cổ chai nhỏ nhất - Bản nâng cao](https://loj.ac/problem/137)"
    ```cpp
    --8<-- "docs/graph/code/mst/mst_2.cpp"
    ```

??? note "[NOI 2018 归程 (Đường về)](https://uoj.ac/problem/393)"
    Đầu tiên tiền xử lý đường đi ngắn nhất từ mỗi đỉnh tới nút gốc.
    
    Ta dựng cây khung lớn nhất theo độ cao. Hiển nhiên ở mỗi truy vấn, các đỉnh có thể đi tới được là các nút trên cây khung lớn nhất mà trên đường đi tới đỉnh truy vấn có trọng số cạnh nhỏ nhất $> p$.
    
    Theo tính chất của Cây tái cấu trúc Kruskal, các đỉnh này đều nằm trong một cây con và chính là toàn bộ các nút lá của cây con đó.
    
    Nói cách khác, ta chỉ cần tính giá trị min của trọng số các nút lá trong mỗi cây con trên Cây tái cấu trúc Kruskal là có thể hỗ trợ truy vấn cây con.
    
    Nút gốc của truy vấn có thể tìm bằng nâng nhị phân trên Cây tái cấu trúc Kruskal.
    
    Độ phức tạp thời gian $O((n+m+Q) \log n)$.
