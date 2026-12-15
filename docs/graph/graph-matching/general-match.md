author: H-J-Granger, accelsao, Ir1d, Early0v0, Henry-ZHR, HeliumOI, AntiLeaf, ShizuhaAki, pukui

## Thuật toán Blossom (Blossom Algorithm)

Thuật toán Blossom (còn gọi là thuật toán Cây nở hoa) có thể giải quyết bài toán cặp ghép cực đại trên đồ thị tổng quát (maximum cardinality matchings). Thuật toán này được Jack Edmonds đề xuất vào năm 1961.
Sau một số chỉnh sửa, thuật toán cũng có thể giải quyết bài toán cặp ghép có trọng số cực đại trên đồ thị tổng quát.
Đây là thuật toán đầu tiên chứng minh được rằng cặp ghép cực đại có độ phức tạp đa thức.

Điểm khác biệt giữa cặp ghép trên đồ thị tổng quát và cặp ghép trên đồ thị hai phía (bipartite matching) là đồ thị tổng quát có thể tồn tại chu trình lẻ.

![general-matching-1](./images/general-matching-1.svg)

Lấy đồ thị này làm ví dụ: nếu đảo trực tiếp (đổi chỗ cạnh đã ghép và cạnh chưa ghép), tập $M$ sau khi đảo sẽ không hợp lệ vì một số đỉnh sẽ xuất hiện trên hai cạnh ghép, và vấn đề nằm ở chu trình lẻ.

Dưới đây xét thuật toán tăng luồng (augmenting) cho đồ thị tổng quát.
Xuất phát từ góc nhìn đồ thị hai phía, mỗi lần duyệt qua một đỉnh chưa ghép, đặt đỉnh xuất phát làm gốc, đánh dấu là **「o」**, tiếp theo đánh dấu xen kẽ **「o」** và **「i」**; không khó để thấy các đoạn cạnh từ **「i」** đến **「o」** đều là cạnh ghép.

Giả sử đỉnh hiện tại là $v$, đỉnh kề là $u$, ta có thể chia thành hai trường hợp sau:

1.  $u$ chưa được thăm: nếu $u$ là đỉnh chưa ghép thì tìm thấy đường tăng; ngược lại, tiếp tục tìm đường tăng từ đỉnh ghép cặp với $u$.
2.  $u$ đã được thăm: nếu gặp đỉnh đánh dấu 「o」 nghĩa là cần **thu gọn hoa**, ngược lại nghĩa là gặp chu trình chẵn, bỏ qua.

Khi gặp chu trình chẵn, có thể xem nó như đồ thị hai phía để xử lý nên bỏ qua được. Sau khi **thu gọn hoa**, tiếp tục tìm đường tăng trên đồ thị mới.

![general-matching-2](./images/general-matching-2.svg)

Đặt đồ thị ban đầu là $G$, đồ thị sau khi **thu gọn hoa** là $G'$, ta chỉ cần chứng minh:

1.  Nếu $G$ tồn tại đường tăng thì $G'$ cũng tồn tại.
2.  Nếu $G'$ tồn tại đường tăng thì $G$ cũng tồn tại.

![general-matching-3](./images/general-matching-3.svg)

Đặt cạnh không thuộc cây (cạnh tạo nên chu trình) là $(u,v)$, định nghĩa gốc hoa $h=LCA(u,v)$.
Chu trình lẻ có tính xen kẽ, tồn tại duy nhất $h$ có hai cạnh kề cùng loại, đều là cạnh chưa ghép.
Khi đó cạnh cây đi vào $h$ chắc chắn là cạnh ghép, các cạnh đi ra ngoài chu trình từ những đỉnh khác ngoài $h$ trên chu trình đều là cạnh chưa ghép.

Quan sát cho thấy, khi đi từ cạnh ngoài chu trình vào, có hai hướng đi ra là thuận chiều kim đồng hồ hoặc ngược chiều kim đồng hồ.

![general-matching-4](./images/general-matching-4.svg)

Do đó việc **thu gọn hoa** hay **không thu gọn hoa** đều không ảnh hưởng đến tính đúng đắn.

Trong cài đặt thực tế, sau khi tìm thấy **hoa**, ta không cần thực sự **thu gọn hoa**, mà có thể dùng mảng để lưu xem mỗi đỉnh đang nằm trong bông hoa có gốc là đỉnh nào.

### Phân tích độ phức tạp (Complexity Analysis)

Mỗi lần tìm đường tăng, duyệt qua tất cả các cạnh, khi gặp **hoa** sẽ cập nhật các đỉnh trên **hoa**, tốn $O(|E|^2)$.

Duyệt qua tất cả các đỉnh chưa ghép để tìm đường tăng, tổng cộng tốn $O(|V||E|^2)$.

### Code tham khảo

??? note "Code tham khảo"
    ```cpp
    // graph
    template <typename T>
    class graph {
     public:
      struct edge {
        int from;
        int to;
        T cost;
      };
    
      vector<edge> edges;
      vector<vector<int>> g;
      int n;
    
      graph(int _n) : n(_n) { g.resize(n); }
    
      virtual int add(int from, int to, T cost) = 0;
    };
    
    // undirectedgraph
    template <typename T>
    class undirectedgraph : public graph<T> {
     public:
      using graph<T>::edges;
      using graph<T>::g;
      using graph<T>::n;
    
      undirectedgraph(int _n) : graph<T>(_n) {}
    
      int add(int from, int to, T cost = 1) {
        assert(0 <= from && from < n && 0 <= to && to < n);
        int id = (int)edges.size();
        g[from].push_back(id);
        g[to].push_back(id);
        edges.push_back({from, to, cost});
        return id;
      }
    };
    
    // blossom / find_max_unweighted_matching
    template <typename T>
    vector<int> find_max_unweighted_matching(const undirectedgraph<T> &g) {
      std::mt19937 rng(std::random_device{}());
      vector<int> match(g.n, -1);   // Cặp ghép
      vector<int> aux(g.n, -1);     // Dấu thời gian
      vector<int> label(g.n);       // 「o」hoặc「i」
      vector<int> orig(g.n);        // Gốc hoa
      vector<int> parent(g.n, -1);  // Đỉnh cha
      queue<int> q;
      int aux_time = -1;
    
      auto lca = [&](int v, int u) {
        aux_time++;
        while (true) {
          if (v != -1) {
            if (aux[v] == aux_time) {  // Tìm thấy đỉnh đã thăm, chính là LCA
              return v;
            }
            aux[v] = aux_time;
            if (match[v] == -1) {
              v = -1;
            } else {
              v = orig[parent[match[v]]];  // Tiếp tục tìm từ đỉnh cha của đỉnh ghép
                                           // cặp
            }
          }
          swap(v, u);
        }
      };  // lca
    
      auto blossom = [&](int v, int u, int a) {
        while (orig[v] != a) {
          parent[v] = u;
          u = match[v];
          if (label[u] == 1) {  // Đặt đỉnh ban đầu là「o」để tìm đường tăng
            label[u] = 0;
            q.push(u);
          }
          orig[v] = orig[u] = a;  // Thu gọn hoa
          v = parent[u];
        }
      };  // blossom
    
      auto augment = [&](int v) {
        while (v != -1) {
          int pv = parent[v];
          int next_v = match[pv];
          match[v] = pv;
          match[pv] = v;
          v = next_v;
        }
      };  // augment
    
      auto bfs = [&](int root) {
        fill(label.begin(), label.end(), -1);
        iota(orig.begin(), orig.end(), 0);
        while (!q.empty()) {
          q.pop();
        }
        q.push(root);
        // Đặt đỉnh ban đầu là「o」, ở đây dùng「0」thay cho「o」,「1」thay cho「i」
        label[root] = 0;
        while (!q.empty()) {
          int v = q.front();
          q.pop();
          for (int id : g.g[v]) {
            auto &e = g.edges[id];
            int u = e.from ^ e.to ^ v;
            if (label[u] == -1) {  // Tìm thấy đỉnh chưa thăm
              label[u] = 1;        // Đánh dấu「i」
              parent[u] = v;
              if (match[u] == -1) {  // Tìm thấy đỉnh chưa ghép
                augment(u);          // Tìm đường tăng
                return true;
              }
              // Tìm thấy đỉnh đã ghép, đẩy đỉnh ghép cặp với nó vào queue để mở
              // rộng cây xen kẽ
              label[match[u]] = 0;
              q.push(match[u]);
              continue;
            } else if (label[u] == 0 && orig[v] != orig[u]) {
              // Tìm thấy đỉnh đã thăm cùng nhãn「o」, tức là tìm thấy「hoa」
              int a = lca(orig[v], orig[u]);
              // Tìm LCA rồi thu gọn hoa
              blossom(u, v, a);
              blossom(v, u, a);
            }
          }
        }
        return false;
      };  // bfs
    
      auto greedy = [&]() {
        vector<int> order(g.n);
        // Xáo trộn ngẫu nhiên order
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
    
        // Ghép các đỉnh có thể ghép
        for (int i : order) {
          if (match[i] == -1) {
            for (auto id : g.g[i]) {
              auto &e = g.edges[id];
              int to = e.from ^ e.to ^ i;
              if (match[to] == -1) {
                match[i] = to;
                match[to] = i;
                break;
              }
            }
          }
        }
      };  // greedy
    
      // Ban đầu ghép ngẫu nhiên trước
      greedy();
      // Tìm đường tăng cho các đỉnh chưa ghép
      for (int i = 0; i < g.n; i++) {
        if (match[i] == -1) {
          bfs(i);
        }
      }
      return match;
    }
    ```

??? note "[UOJ #79. Cặp ghép cực đại trên đồ thị tổng quát](https://uoj.ac/problem/79)"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/general-match/general-match_1.cpp"
    ```

## Thuật toán cặp ghép đồ thị tổng quát dựa trên Khử Gauss

???+ tip "Gợi ý"
    Trước khi đọc nội dung dưới đây, bạn có thể cần đọc trước phần kiến thức về ma trận trong mục "Đại số tuyến tính":
    
    -   [Ma trận](../../math/linear-algebra/matrix.md)
    -   [Định thức](../../math/linear-algebra/determinant.md)
    -   [Khử Gauss](../../math/numerical/gauss.md)

Phần này giới thiệu một thuật toán cặp ghép đồ thị tổng quát dựa trên Khử Gauss. So với thuật toán Blossom truyền thống, ưu điểm của nó là dễ hiểu và dễ cài đặt hơn, đồng thời thuận tiện để giải quyết các bài toán như "đỉnh bắt buộc trong cặp ghép cực đại"; nhược điểm là hằng số khá lớn, vì độ phức tạp $O(n^3)$ của Khử Gauss gần như chạy hết tối đa, trong khi thuật toán Blossom thường chạy không hết cận trên.

### Kiến thức nền tảng: Ma trận Tutte

**Định nghĩa**: Với một đồ thị vô hướng $n$ đỉnh $G = (V, E)$, ma trận Tutte $\tilde{A}(G)$ của nó là một ma trận cỡ $n \times n$, trong đó:

$$
\tilde{A}(G)_{i,j} = \begin{cases}
x_{i,j}, & i<j,\; (v_i, v_j)\in E \\
-x_{i,j}, & i > j,\; (v_i, v_j) \in E \\
0, & \text{otherwise}
\end{cases}
$$

Trong đó $x_{i, j}$ là một biến, do đó trong $\tilde{A}(G)$ có tổng cộng $|E|$ biến.

Nếu không gây nhầm lẫn, dưới đây sẽ viết tắt $\tilde{A}(G)$ thành $\tilde{A}$.

**Định lý** (Định lý Tutte): $G$ tồn tại cặp ghép hoàn hảo khi và chỉ khi $\det \tilde{A} \ne 0$.

??? note "Chứng minh"
    Ở đây đưa vào khái niệm "phủ chu trình chẵn": một phủ chu trình chẵn của đồ thị vô hướng $G$ là việc dùng một số chu trình chẵn (bao gồm cả chu trình 2 đỉnh) để phủ tất cả các đỉnh sao cho không trùng lặp và không bỏ sót.
    
    Dễ chứng minh $G$ tồn tại cặp ghép hoàn hảo khi và chỉ khi $G$ tồn tại phủ chu trình chẵn.
    
    -   Nếu $G$ tồn tại phủ chu trình chẵn, ta chỉ cần trên mỗi chu trình lấy cách một cạnh chọn một cạnh là có thể thu được một cặp ghép hoàn hảo.
    -   Nếu $G$ tồn tại cặp ghép hoàn hảo, ta chỉ cần lấy các chu trình 2 đỉnh tương ứng với các cạnh ghép là có thể thu được một phủ chu trình chẵn.
    
    Tiếp theo chứng minh $G$ tồn tại phủ chu trình chẵn khi và chỉ khi $\tilde{A} \ne 0$.
    
    Xét định nghĩa của định thức
    
    $$
    \det A = \sum_{\pi} (-1)^{\pi} \prod_{i} A_{i, \pi_i}
    $$
    
    Trong đó $\pi$ là một hoán vị bất kỳ, $(-1)^{\pi}$ biểu thị bằng $-1$ nếu số cặp nghịch thế trong $\pi$ là lẻ, ngược lại bằng $1$.
    
    Không khó để thấy mỗi hoán vị đều có thể xem như một phủ chu trình của $G$. Nếu trong phủ chu trình này có tồn tại chu trình lẻ, thì tổng sau khi đảo chiều chu trình đó chắc chắn bằng $0$, do đó chỉ có phủ chu trình chẵn mới có thể làm định thức khác $0$, điều phải chứng minh.

**Định lý**: $\operatorname{rank}\tilde{A}$ chắc chắn là số chẵn, và kích thước cặp ghép cực đại của $G$ bằng một nửa $\operatorname{rank}\tilde{A}$.

??? note "Chứng minh"
    Hạng của ma trận phản đối xứng chỉ có thể là số chẵn; phần sau xin dành cho bạn đọc tự suy nghĩ.

Trong ứng dụng thực tế không thể mang theo $|E|$ biến để tính toán, nhưng ta có thể chọn một trường số, ví dụ lấy hệ thặng dư $\mathcal{Z}_p$ theo một số nguyên tố $p$ nào đó, thay thế ngẫu nhiên các biến bằng các số trong $\mathcal{Z}_p$, rồi thực hiện tính toán. Để tiện trình bày, nếu không gây nhầm lẫn, dưới đây dùng $\tilde{A}$ để chỉ trực tiếp ma trận sau khi thay thế.

**Định lý**: $\operatorname{rank}\tilde{A}$ tối đa bằng hai lần kích thước cặp ghép cực đại của $G$, và xác suất hai giá trị này bằng nhau ít nhất là $1 - \frac n p$.

Xét thấy trong bài toán cặp ghép cực đại trên đồ thị tổng quát thì $n$ cơ bản không vượt quá $10^3$, trong thực tế chỉ cần chọn số nguyên tố $p$ cỡ $10^9$ là đủ.

Từ định lý có thể thấy, nếu chỉ cần tìm số lượng cạnh trong cặp ghép cực đại mà không cần phương án ghép, thì chỉ cần dùng một lần Khử Gauss để tính $\operatorname{rank}\tilde{A}$ là được, gọn nhẹ hơn thuật toán Blossom rất nhiều. Tuy nhiên nếu cần xuất ra phương án ghép thì sẽ phức tạp hơn một chút, cần dùng đến thuật toán được giới thiệu dưới đây.

### Xây dựng cặp ghép hoàn hảo

Từ định lý Tutte và định lý trên có thể thấy, nếu $G$ tồn tại cặp ghép hoàn hảo thì $\tilde{A}$ có xác suất rất lớn là đủ hạng. Để thuận tiện, các trình bày dưới đây đều lược bỏ cụm "có xác suất rất lớn".

Ký hiệu đỉnh có nhãn $i$ trong $G$ là $v_i$, sâu hơn nữa ta có định lý sau:

**Định lý**: $\tilde{A}^{-1}_{j,i} \ne 0 \iff G - \{v_i, v_j\}$ có cặp ghép hoàn hảo.

???+ tip "Ma trận nghịch đảo và ma trận phụ hợp"
    Với mọi ma trận vuông $A$ cấp $n$, định nghĩa ma trận phụ hợp của nó là $A^*_{i, j} = (-1)^{i + j} M_{j, i}$, trong đó $M_{j, i}$ là định thức con khi xóa hàng $j$ cột $i$. Nói cách khác, đặt ma trận phần bù đại số của $A$ là $M$, thì $A^* = M^T$.
    
    **Định lý**: Nếu $A$ khả nghịch, thì $A^{-1} = \frac 1 {\det A} A^*$.
    
    Vì vậy ở đây $A^{-1}_{j, i} \ne 0 \iff M_{i, j} \ne 0$, tức là phần ma trận $A$ sau khi xóa hàng $i$ cột $j$ là đủ hạng.

Nói cách khác, nếu $(v_i, v_j) \in E$ và $\tilde{A}^{-1}_{j, i} \ne 0$, điều đó chứng tỏ tồn tại một phương án cặp ghép hoàn hảo chứa cạnh $(v_i, v_j)$. Dưới đây gọi loại cạnh này là **cạnh khả thi**.

Dựa vào định lý trên, với đồ thị vô hướng $G$ có tồn tại cặp ghép hoàn hảo, ta có thể dùng thuật toán vét cạn sau để tìm một bộ cặp ghép hoàn hảo: mỗi lần duyệt $i, j$, nếu $(v_i, v_j)$ là một cạnh khả thi (tồn tại cạnh nối và $\tilde{A}^{-1}_{j, i} \ne 0$), ta thêm $(v_i, v_j)$ vào phương án ghép, xóa cả hai đỉnh này khỏi $G$, rồi tính lại $\tilde{A}^{-1}$ mới.

Tổng cộng phải làm $\frac n 2$ vòng, mỗi vòng tốn $O(n^3)$, tổng độ phức tạp là $O(n ^ 4)$, hơi chậm. Thực tế khi tính lại $\tilde{A}^{-1}$, ta không cần mỗi lần đều phải dùng lại Khử Gauss để tìm ma trận nghịch đảo, mà có thể tận dụng định lý sau:

**Định lý** (Định lý khử): Đặt

$$
A = \begin{bmatrix}
  a_{1, 1} & v^T \\
  u & B
\end{bmatrix} \quad A^{-1} = \begin{bmatrix}
  \hat a^{1, 1} & \hat v^T \\
  \hat u & \hat B
\end{bmatrix}
$$

và $\hat a_{1, 1} \ne 0$, khi đó ta có

$$
B^{-1} = \hat B - \frac {\hat u \hat v^T} {\hat a_{1, 1}}
$$

Định lý mô tả trường hợp khử hàng thứ nhất và cột thứ nhất, cũng có thể tổng quát hóa lên việc khử một hàng và một cột bất kỳ. Do đó chỉ cần tính $\tilde{A}^{-1}$ một lần lúc bắt đầu thuật toán, sau này mỗi khi xóa hai đỉnh, chỉ cần thực hiện hai lần quá trình khử tốn $O(n^2)$ là được.

??? note "Mô tả hơi trừu tượng, có thể tham khảo code C++"
    ```cpp
    void eliminate(int A[][MAXN], int r, int c) {  // Khử hàng r cột c
      row_marked[r] = col_marked[c] = true;        // Đã bị khử
    
      int inv = quick_power(A[r][c], p - 2);  // Nghịch đảo modulo
    
      for (int i = 1; i <= n; i++)
        if (!row_marked[i] && A[i][c]) {
          int tmp = (long long)A[i][c] * inv % p;
    
          for (int j = 1; j <= n; j++)
            if (!col_marked[j] && A[r][j])
              A[i][j] = (A[i][j] - (long long)tmp * A[r][j]) % p;
        }
    }
    ```

Tổng cộng cần làm $\frac n 2$ vòng, mỗi vòng có độ phức tạp $O(n^2)$, do đó thuật toán trên có thể tìm ra một bộ cặp ghép hoàn hảo trong thời gian $O(n^3)$.

### Xây dựng cặp ghép cực đại

Chúng ta vừa giải quyết xong bài toán xây dựng một bộ cặp ghép hoàn hảo, nhưng khi giải bài tập thông thường sẽ cần cặp ghép cực đại.

Trước đó đã đề cập, kích thước cặp ghép cực đại của $G$ bằng một nửa $\operatorname{rank}\tilde{A}$. Nếu chúng ta có thể tìm được một ma trận con vuông đủ hạng lớn nhất của $\tilde{A}$, thì việc tìm một bộ cặp ghép hoàn hảo cho đồ thị con cảm sinh tương ứng với ma trận con vuông đó sẽ thu được một bộ cặp ghép cực đại của $G$.

Xét theo một góc nhìn khác, nếu $G$ có cặp ghép hoàn hảo thì $\tilde{A}$ đủ hạng, nói cách khác, $\tilde{A}$ độc lập tuyến tính. Vậy nếu $\tilde{A}$ không đủ hạng, ta có thể tìm một cơ sở tuyến tính của $\tilde{A}$, rồi chỉ giữ lại các hàng và cột tương ứng với cơ sở tuyến tính đó, là có thể thu được một ma trận con vuông đủ hạng lớn nhất của $\tilde{A}$.

Sau khi tìm được ma trận con vuông đủ hạng lớn nhất, dùng tiếp thuật toán ở trên để tìm một bộ cặp ghép hoàn hảo của đồ thị con cảm sinh, ta sẽ thu được một bộ cặp ghép cực đại của đồ thị ban đầu. Lưu ý rằng do trong Khử Gauss có thể có sự hoán đổi hàng, nên khi cài đặt cần chú ý duy trì đúng chỉ số của các đỉnh.

??? note "[UOJ #79. Cặp ghép cực đại trên đồ thị tổng quát](https://uoj.ac/problem/79)"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/general-match/general-match_2.cpp"
    ```

## Bài tập

-   [UOJ #79. Cặp ghép cực đại trên đồ thị tổng quát](https://uoj.ac/problem/79)
-   [UOJ#171.【WC2016】Thách thức NPC](https://uoj.ac/problem/171)

## Tài liệu tham khảo

1.  Mucha M, Sankowski P.[Maximum matchings via Gaussian elimination](http://web.eecs.umich.edu/~pettie/matching/Mucha-Sankowski-maximum-matching-matrix-multiplication.pdf)
2.  Chu Tử Hâm, Dương Gia Tề《Dựa trên đại số tuyến tính cho cặp ghép đồ thị tổng quát》(基于线性代数的一般图匹配)
3.  ZYQN [《Thuật toán cặp ghép đồ thị tổng quát dựa trên đại số tuyến tính》](https://oi.cyo.ng/wp-content/uploads/2017/02/maximum_matchings_via_gaussian_elimination.pdf)
