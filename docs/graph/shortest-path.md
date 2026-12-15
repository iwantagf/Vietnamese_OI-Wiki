author: du33169, lingkerio, Taoran-01

## Định nghĩa

(Bạn còn nhớ những định nghĩa này không? Trước khi đọc các nội dung dưới đây, hãy chắc chắn rằng bạn đã nắm vững phần cơ bản trong [Các khái niệm liên quan đến Lý thuyết đồ thị](./concept.md).)

-   Đường đi
-   Đường đi ngắn nhất
-   Đường đi ngắn nhất trong đồ thị có hướng, đường đi ngắn nhất trong đồ thị vô hướng
-   Đường đi ngắn nhất từ một nguồn (Single-Source Shortest Path), đường đi ngắn nhất giữa mọi cặp đỉnh (All-Pairs Shortest Path)

## Ký hiệu

Để thuận tiện cho việc trình bày, dưới đây là ý nghĩa của một số ký hiệu sẽ được sử dụng trong bài viết.

-   $n$ là số lượng đỉnh trên đồ thị, $m$ là số lượng cạnh trên đồ thị;
-   $s$ là đỉnh nguồn của đường đi ngắn nhất;
-   $D(u)$ là độ dài đường đi ngắn nhất **thực tế** từ đỉnh $s$ đến đỉnh $u$;
-   $dis(u)$ là độ dài đường đi ngắn nhất **ước lượng** từ đỉnh $s$ đến đỉnh $u$. Tại mọi thời điểm ta luôn có $dis(u) \geq D(u)$. Đặc biệt, khi thuật toán tìm đường đi ngắn nhất kết thúc, ta phải có $dis(u)=D(u)$.
-   $w(u,v)$ là trọng số của cạnh $(u,v)$.

## Tính chất

Đối với đồ thị có trọng số cạnh dương, đường đi ngắn nhất giữa hai đỉnh bất kỳ sẽ không đi qua đỉnh nào quá một lần.

Đối với đồ thị có trọng số cạnh dương, đường đi ngắn nhất giữa hai đỉnh bất kỳ sẽ không đi qua cạnh nào quá một lần.

Đối với đồ thị có trọng số cạnh dương, đường đi ngắn nhất giữa hai đỉnh bất kỳ có số lượng đỉnh không vượt quá $n$, và số lượng cạnh không vượt quá $n-1$.

## Thuật toán Floyd

Dùng để tìm đường đi ngắn nhất giữa hai đỉnh bất kỳ.

Độ phức tạp khá cao, nhưng hằng số nhỏ, dễ cài đặt (chỉ có ba vòng `for`).

Áp dụng được cho mọi loại đồ thị, bất kể có hướng hay vô hướng, trọng số cạnh âm hay dương, nhưng đường đi ngắn nhất phải tồn tại (không được có chu trình âm).

### Cài đặt

Ta định nghĩa một mảng `f[k][x][y]`, biểu diễn độ dài đường đi ngắn nhất từ đỉnh $x$ đến đỉnh $y$ khi chỉ cho phép đi qua các đỉnh trung gian từ $1$ đến $k$ (tức là đường đi nằm trong đồ thị con $V'={1, 2, \ldots, k}$, lưu ý rằng $x$ và $y$ không nhất thiết phải thuộc đồ thị con này).

Rõ ràng, `f[n][x][y]` chính là độ dài đường đi ngắn nhất từ đỉnh $x$ đến đỉnh $y$ (vì $V'={1, 2, \ldots, n}$ chính là bản thân $V$, nên đường đi ngắn nhất mà nó biểu diễn chính là đường đi cần tìm).

Tiếp theo ta xét cách tính giá trị của mảng `f`.

`f[0][x][y]`: bằng trọng số cạnh giữa $x$ và $y$, hoặc $0$, hoặc $+\infty$ (khi nào `f[0][x][y]` nên là $+\infty$? Khi giữa $x$ và $y$ có cạnh nối trực tiếp, giá trị là trọng số cạnh của chúng; khi $x = y$, giá trị bằng $0$ vì khoảng cách tới chính nó bằng $0$; khi giữa $x$ và $y$ không có cạnh nối trực tiếp, giá trị là $+\infty$).

`f[k][x][y] = min(f[k-1][x][y], f[k-1][x][k]+f[k-1][k][y])` (`f[k-1][x][y]` là đường đi ngắn nhất không đi qua đỉnh $k$, còn `f[k-1][x][k]+f[k-1][k][y]` là đường đi ngắn nhất có đi qua đỉnh $k$).

Hai dòng trên hiển nhiên đều đúng, do đó cách làm này tốn không gian $O(N^3)$. Ta cần tăng dần quy mô bài toán ($k$ từ $1$ đến $n$) để tính đường đi ngắn nhất giữa hai đỉnh bất kỳ ứng với quy mô hiện tại.

=== "C++"
    ```cpp
    for (k = 1; k <= n; k++) {
      for (x = 1; x <= n; x++) {
        for (y = 1; y <= n; y++) {
          f[k][x][y] = min(f[k - 1][x][y], f[k - 1][x][k] + f[k - 1][k][y]);
        }
      }
    }
    ```

=== "Python"
    ```python
    for k in range(1, n + 1):
        for x in range(1, n + 1):
            for y in range(1, n + 1):
                f[k][x][y] = min(f[k - 1][x][y], f[k - 1][x][k] + f[k - 1][k][y])
    ```

Vì chiều thứ nhất không ảnh hưởng đến kết quả, ta nhận thấy có thể lược bỏ chiều thứ nhất của mảng, từ đó sửa trực tiếp thành `f[x][y] = min(f[x][y], f[x][k]+f[k][y])`.

???+ note "Chứng minh chiều thứ nhất không ảnh hưởng đến kết quả"
    Với một giá trị `k` cho trước, khi cập nhật `f[k][x][y]`, các phần tử liên quan luôn đến từ hàng thứ `k` và cột thứ `k` của mảng `f[k-1]`. Sau đó ta có thể nhận thấy rằng, với một `k` cho trước, khi cập nhật `f[k][k][y]` hoặc `f[k][x][k]`, giá trị sẽ không bao giờ bị cập nhật thay đổi, bởi vì theo công thức `f[k][k][y] = min(f[k-1][k][y], f[k-1][k][k]+f[k-1][k][y])`, `f[k-1][k][k]` bằng 0, nên giá trị này luôn bằng `f[k-1][k][y]`. Chứng minh cho `f[k][x][k]` hoàn toàn tương tự.
    
    Do đó, nếu lược bỏ chiều thứ nhất, với một `k` cho trước, các phần tử được sử dụng trong quá trình cập nhật mỗi phần tử khác đều chưa bị cập nhật trong lần lặp này, vì vậy việc lược bỏ chiều thứ nhất không làm ảnh hưởng đến kết quả.

=== "C++"
    ```cpp
    for (k = 1; k <= n; k++) {
      for (x = 1; x <= n; x++) {
        for (y = 1; y <= n; y++) {
          f[x][y] = min(f[x][y], f[x][k] + f[k][y]);
        }
      }
    }
    ```

=== "Python"
    ```python
    for k in range(1, n + 1):
        for x in range(1, n + 1):
            for y in range(1, n + 1):
                f[x][y] = min(f[x][y], f[x][k] + f[k][y])
    ```

Tổng hợp lại, độ phức tạp thời gian là $O(N^3)$ và độ phức tạp không gian là $O(N^2)$.

### Ứng dụng

???+ question "Cho một đồ thị vô hướng có trọng số dương, tìm một chu trình có tổng trọng số nhỏ nhất."
    Trước hết, đây chắc chắn phải là một chu trình đơn.
    
    Hãy nghĩ xem chu trình này được cấu tạo như thế nào.
    
    Xét đỉnh $u$ có chỉ số lớn nhất trên chu trình.
    
    `f[u-1][x][y]` cùng với $(u,x)$ và $(u,y)$ tạo thành chu trình đó.
    
    Trong quá trình chạy Floyd, ta duyệt qua $u$ và tính giá trị nhỏ nhất của tổng này là được.
    
    Độ phức tạp thời gian là $O(n^3)$.
    
    Xem thêm tại phần [Chu trình nhỏ nhất](./min-cycle.md).

???+ question "Cho một đồ thị có hướng biết trước hai đỉnh bất kỳ có cạnh nối hay không, hãy kiểm tra xem hai đỉnh bất kỳ có liên thông với nhau không."
    Bài toán này chính là tìm **Bao đóng bắc cầu của đồ thị (Transitive Closure)**.
    
    Ta chỉ cần làm theo quy trình của Floyd, thêm từng đỉnh vào để kiểm tra.
    
    Chỉ khác ở chỗ trọng số cạnh lúc này trở thành $1/0$, còn phép lấy $\min$ trở thành phép toán **OR**.
    
    Tối ưu thêm bằng bitset, độ phức tạp có thể đạt $O(\frac{n^3}{w})$.
    
    ```cpp
    // std::bitset<SIZE> f[SIZE];
    for (k = 1; k <= n; k++)
      for (i = 1; i <= n; i++)
        if (f[i][k]) f[i] = f[i] | f[k];
    ```

## Thuật toán Bellman–Ford

Thuật toán Bellman–Ford là một thuật toán tìm đường đi ngắn nhất dựa trên thao tác nới lỏng (relax), có thể tìm được đường đi ngắn nhất trên đồ thị có trọng số âm, đồng thời có thể kiểm tra xem đường đi ngắn nhất có tồn tại hay không.

Trong cộng đồng OI tại Trung Quốc, thuật toán "SPFA" mà bạn có thể từng nghe đến chính là một cách cài đặt của thuật toán Bellman–Ford.

### Quy trình

Trước tiên hãy giới thiệu thao tác nới lỏng dùng trong thuật toán Bellman–Ford (thuật toán Dijkstra cũng dùng thao tác nới lỏng).

Với cạnh $(u,v)$, thao tác nới lỏng tương ứng với công thức sau: $dis(v) = \min(dis(v), dis(u) + w(u, v))$.

Ý nghĩa của việc này rất rõ ràng: ta thử dùng đường đi $S \to u \to v$ (trong đó đường đi $S \to u$ lấy đường đi ngắn nhất) để cập nhật độ dài đường đi ngắn nhất tới đỉnh $v$; nếu đường đi này tốt hơn thì thực hiện cập nhật.

Việc mà thuật toán Bellman–Ford làm là liên tục thử nới lỏng mọi cạnh trên đồ thị. Mỗi vòng lặp sẽ thử nới lỏng tất cả các cạnh trên đồ thị một lần; khi trong một vòng lặp không có thao tác nới lỏng nào thành công, thuật toán sẽ dừng lại.

Mỗi vòng lặp tốn $O(m)$, vậy thuật toán sẽ lặp tối đa bao nhiêu lần?

Trong trường hợp đường đi ngắn nhất tồn tại, do một lần nới lỏng thành công sẽ làm số cạnh của đường đi ngắn nhất tăng ít nhất $+1$, mà số cạnh của đường đi ngắn nhất tối đa là $n-1$, nên toàn bộ thuật toán thực hiện tối đa $n-1$ vòng nới lỏng. Do đó tổng độ phức tạp thời gian là $O(nm)$.

Nhưng còn một trường hợp nữa: nếu xuất phát từ đỉnh $S$ mà đi tới được một chu trình âm, thao tác nới lỏng sẽ diễn ra không ngừng nghỉ. Lưu ý rằng lập luận ở trên đã chỉ ra rằng với đồ thị tồn tại đường đi ngắn nhất, thao tác nới lỏng chỉ thực hiện tối đa $n-1$ vòng, do đó nếu ở vòng lặp thứ $n$ vẫn còn cạnh có thể nới lỏng được, điều đó chứng tỏ xuất phát từ đỉnh $S$ có thể đi tới một chu trình âm.

???+ warning "Những hiểu lầm thường gặp khi kiểm tra chu trình âm"
    Cần lưu ý rằng, khi lấy đỉnh $S$ làm đỉnh nguồn để chạy thuật toán Bellman–Ford, nếu kết quả không báo có chu trình âm, ta chỉ có thể kết luận rằng xuất phát từ $S$ không thể đi tới chu trình âm nào, chứ không thể kết luận rằng trên đồ thị không tồn tại chu trình âm.
    
    Do đó, nếu cần kiểm tra toàn bộ đồ thị xem có tồn tại chu trình âm hay không, cách làm chặt chẽ nhất là tạo một siêu đỉnh nguồn (super source), nối từ siêu đỉnh nguồn tới mỗi đỉnh trên đồ thị một cạnh có trọng số bằng 0, sau đó lấy siêu đỉnh nguồn làm điểm xuất phát để thực hiện thuật toán Bellman–Ford.

### Cài đặt

??? note "Cài đặt tham khảo"
    === "C++"
        ```cpp
        struct Edge {
          int u, v, w;
        };
        
        vector<Edge> edge;
        
        int dis[MAXN], u, v, w;
        constexpr int INF = 0x3f3f3f3f;
        
        bool bellmanford(int n, int s) {
          memset(dis, 0x3f, (n + 1) * sizeof(int));
          dis[s] = 0;
          bool flag = false;  // Kiểm tra xem trong một vòng lặp có xảy ra thao tác nới
                              // lỏng hay không
          for (int i = 1; i <= n; i++) {
            flag = false;
            for (int j = 0; j < edge.size(); j++) {
              u = edge[j].u, v = edge[j].v, w = edge[j].w;
              if (dis[u] == INF) continue;
              // Vô cùng cộng trừ với hằng số vẫn là vô cùng
              // Do đó cạnh xuất phát từ đỉnh có độ dài đường đi ngắn nhất là INF không
              // thể xảy ra thao tác nới lỏng
              if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                flag = true;
              }
            }
            // Dừng thuật toán khi không còn cạnh nào có thể nới lỏng
            if (!flag) {
              break;
            }
          }
          // Nếu vòng lặp thứ n vẫn nới lỏng được chứng tỏ từ s có thể đi tới một chu
          // trình âm
          return flag;
        }
        ```
    
    === "Python"
        ```python
        class Edge:
            def __init__(self, u=0, v=0, w=0):
                self.u = u
                self.v = v
                self.w = w
        
        
        INF = 0x3F3F3F3F
        edge = []
        
        
        def bellmanford(n, s):
            dis = [INF] * (n + 1)
            dis[s] = 0
            for i in range(1, n + 1):
                flag = False
                for e in edge:
                    u, v, w = e.u, e.v, e.w
                    if dis[u] == INF:
                        continue
                    # Vô cùng cộng trừ với hằng số vẫn là vô cùng
                    # Do đó cạnh xuất phát từ đỉnh có độ dài đường đi ngắn nhất là INF không thể xảy ra thao tác nới lỏng
                    if dis[v] > dis[u] + w:
                        dis[v] = dis[u] + w
                        flag = True
                # Dừng thuật toán khi không còn cạnh nào có thể nới lỏng
                if not flag:
                    break
            # Nếu vòng lặp thứ n vẫn nới lỏng được chứng tỏ từ s có thể đi tới một chu trình âm
            return flag
        ```

### Tối ưu bằng hàng đợi: SPFA

Tức là Shortest Path Faster Algorithm.

Trong rất nhiều trường hợp, ta không cần đến nhiều thao tác nới lỏng vô ích như vậy.

Rất rõ ràng, chỉ những cạnh nối với các đỉnh vừa được nới lỏng ở lần trước mới có khả năng gây ra thao tác nới lỏng ở lần tiếp theo.

Vậy ta dùng hàng đợi để duy trì "những đỉnh nào có khả năng gây ra thao tác nới lỏng", từ đó chỉ cần duyệt các cạnh thực sự cần thiết.

SPFA cũng có thể dùng để kiểm tra xem đỉnh $s$ có thể đi tới chu trình âm hay không: chỉ cần đếm số cạnh mà đường đi ngắn nhất đã đi qua, khi đi qua ít nhất $n$ cạnh thì chứng tỏ đỉnh $s$ có thể đi tới một chu trình âm.

??? note "Cài đặt"
    === "C++"
        ```cpp
        struct edge {
          int v, w;
        };
        
        vector<edge> e[MAXN];
        int dis[MAXN], cnt[MAXN], vis[MAXN];
        queue<int> q;
        
        bool spfa(int n, int s) {
          memset(dis, 0x3f, (n + 1) * sizeof(int));
          dis[s] = 0, vis[s] = 1;
          q.push(s);
          while (!q.empty()) {
            int u = q.front();
            q.pop(), vis[u] = 0;
            for (auto ed : e[u]) {
              int v = ed.v, w = ed.w;
              if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                cnt[v] = cnt[u] + 1;  // Ghi lại số cạnh mà đường đi ngắn nhất đã đi qua
                if (cnt[v] >= n) return false;
                // Trong trường hợp không đi qua chu trình âm, đường đi ngắn nhất đi qua
                // tối đa n - 1 cạnh Do đó nếu đi qua nhiều hơn hoặc bằng n cạnh, chắc
                // chắn đã đi qua chu trình âm
                if (!vis[v]) q.push(v), vis[v] = 1;
              }
            }
          }
          return true;
        }
        ```
    
    === "Python"
        ```python
        from collections import deque
        
        
        class Edge:
            def __init__(self, v=0, w=0):
                self.v = v
                self.w = w
        
        
        e = [[] for i in range(MAXN)]
        INF = 0x3F3F3F3F
        
        
        def spfa(n, s):
            dis = [INF] * (n + 1)
            cnt = [0] * (n + 1)
            vis = [False] * (n + 1)
            q = deque()
        
            dis[s] = 0
            vis[s] = True
            q.append(s)
            while q:
                u = q.popleft()
                vis[u] = False
                for ed in e[u]:
                    v, w = ed.v, ed.w
                    if dis[v] > dis[u] + w:
                        dis[v] = dis[u] + w
                        cnt[v] = cnt[u] + 1  # Ghi lại số cạnh mà đường đi ngắn nhất đã đi qua
                        if cnt[v] >= n:
                            return False
                        # Trong trường hợp không đi qua chu trình âm, đường đi ngắn nhất đi qua tối đa n - 1 cạnh
                        # Do đó nếu đi qua nhiều hơn hoặc bằng n cạnh, chắc chắn đã đi qua chu trình âm
                        if not vis[v]:
                            q.append(v)
                            vis[v] = True
            return True
        ```

Mặc dù trong đa số trường hợp SPFA chạy rất nhanh, nhưng độ phức tạp thời gian trong trường hợp xấu nhất của nó là $O(nm)$, và việc tạo bộ test để ép nó về độ phức tạp này cũng không khó, vì vậy khi đi thi cần sử dụng hết sức thận trọng (khi không có cạnh trọng số âm thì tốt nhất nên dùng thuật toán Dijkstra; khi có cạnh trọng số âm và đồ thị trong đề bài không có tính chất đặc biệt, nếu SPFA là một phần của lời giải chuẩn thì đề bài không nên cho giới hạn dữ liệu mà thuật toán Bellman–Ford không thể chạy qua).

???+ note "Các tối ưu hóa khác của Bellman–Ford"
    Ngoài tối ưu bằng hàng đợi (SPFA), Bellman–Ford còn có các dạng tối ưu khác. Những tối ưu này mang lại hiệu quả rõ rệt trên một số đồ thị, nhưng trên một số đồ thị đặc biệt, độ phức tạp xấu nhất có thể lên tới cấp số mũ.
    
    -   Tối ưu bằng Heap: Thay hàng đợi bằng heap, điểm khác biệt với Dijkstra là cho phép một đỉnh vào hàng đợi nhiều lần. Trên đồ thị có cạnh trọng số âm có thể bị ép thành độ phức tạp cấp số mũ.
    -   Tối ưu bằng Ngăn xếp (Stack): Thay hàng đợi bằng ngăn xếp (tức là biến quá trình BFS ban đầu thành DFS), có thể hiệu quả hơn khi tìm chu trình âm, nhưng độ phức tạp thời gian xấu nhất vẫn là cấp số mũ.
    -   Tối ưu LLL: Thay hàng đợi thông thường bằng hàng đợi hai đầu (deque), mỗi lần đưa đỉnh vào hàng đợi sẽ so sánh khoảng cách của nó với giá trị trung bình khoảng cách trong hàng đợi, nếu lớn hơn thì chèn vào cuối hàng đợi, ngược lại chèn vào đầu hàng đợi.
    -   Tối ưu SLF: Thay hàng đợi thông thường bằng hàng đợi hai đầu, mỗi lần đưa đỉnh vào hàng đợi sẽ so sánh khoảng cách của nó với đỉnh ở đầu hàng đợi, nếu lớn hơn thì chèn vào cuối hàng đợi, ngược lại chèn vào đầu hàng đợi.
    -   Thuật toán D´Esopo–Pape: Thay hàng đợi thông thường bằng hàng đợi hai đầu, nếu một đỉnh trước đó chưa từng vào hàng đợi thì chèn vào cuối, ngược lại chèn vào đầu.
    
    Để biết thêm các tối ưu hóa khác cũng như các phương pháp Hack đối với những tối ưu này, có thể xem [câu trả lời của fstqwq trên Zhihu](https://www.zhihu.com/question/292283275/answer/484871888).

## Thuật toán Dijkstra

Thuật toán Dijkstra (/ˈdikstrɑ/ hoặc /ˈdɛikstrɑ/) do nhà khoa học máy tính người Hà Lan E. W. Dijkstra phát hiện vào năm 1956 và công bố năm 1959. Đây là một thuật toán giải bài toán đường đi ngắn nhất từ một nguồn trên **đồ thị có trọng số không âm**.

### Quy trình

Chia các đỉnh thành hai tập hợp: tập hợp các đỉnh đã xác định được độ dài đường đi ngắn nhất (ký hiệu là tập $S$) và tập hợp các đỉnh chưa xác định được độ dài đường đi ngắn nhất (ký hiệu là tập $T$). Ban đầu tất cả các đỉnh đều thuộc tập $T$.

Khởi tạo $dis(s)=0$, giá trị $dis$ của các đỉnh khác đều bằng $+\infty$.

Sau đó lặp lại các thao tác sau:

1.  Từ tập $T$, chọn một đỉnh có độ dài đường đi ngắn nhất nhỏ nhất, chuyển vào tập $S$.
2.  Thực hiện thao tác nới lỏng đối với tất cả các cạnh đi ra từ đỉnh vừa được thêm vào tập $S$.

Cho đến khi tập $T$ rỗng, thuật toán kết thúc.

### Độ phức tạp thời gian

Cách cài đặt cơ bản là sau mỗi lần thực hiện xong thao tác 2, ta duyệt trâu trực tiếp trong tập $T$ để tìm đỉnh có độ dài đường đi ngắn nhất nhỏ nhất. Tổng độ phức tạp thời gian của thao tác 2 là $O(m)$, tổng độ phức tạp thời gian của thao tác 1 là $O(n^2)$, độ phức tạp thời gian toàn bộ quá trình là $O(n^2 + m) = O(n^2)$.

Có thể dùng heap để tối ưu quá trình này: mỗi khi nới lỏng thành công một cạnh $(u,v)$, ta chèn $v$ vào heap (nếu $v$ đã ở trong heap, thực hiện trực tiếp thao tác Decrease-key); thao tác 1 chỉ cần lấy đỉnh ở đầu heap là được. Tổng cộng có $O(m)$ lần Decrease-key và $O(n)$ lần pop. Chọn các loại heap khác nhau sẽ đạt được các độ phức tạp khác nhau, tham khảo trang [Heap](../ds/heap.md). Độ phức tạp tối ưu nhất mà tối ưu hóa bằng heap có thể đạt được là $O(n\log n+m)$, những cấu trúc đạt được độ phức tạp này có Fibonacci Heap, v.v.

Đặc biệt, có thể sử dụng hàng đợi ưu tiên (`priority_queue`) để duy trì; lúc này không thể thực hiện thao tác Decrease-key, nhưng có thể chèn lại đỉnh đó mỗi khi nới lỏng, và khi pop ra thì kiểm tra xem đỉnh đó đã được xử lý hay chưa, nếu rồi thì bỏ qua. Độ phức tạp là $O(m\log n)$, ưu điểm là cài đặt tương đối đơn giản.

Heap ở đây cũng có thể được cài đặt bằng Segment Tree, độ phức tạp là $O(m\log n)$; với một số cách cài đặt Segment Tree không đệ quy đặc biệt, hằng số của cách này còn nhỏ hơn cả heap. Hơn nữa Segment Tree hỗ trợ nhiều thao tác hơn, trong một số bài toán đồ thị đặc biệt chỉ có thể dùng Segment Tree để duy trì.

Trong đồ thị thưa, $m = O(n)$, thuật toán Dijkstra tối ưu bằng heap có ưu thế lớn về hiệu năng; còn trong đồ thị dày, $m = O(n^2)$, lúc này dùng cách cài đặt cơ bản sẽ tối ưu hơn.

### Chứng minh tính đúng đắn

Dưới đây ta dùng phương pháp quy nạp toán học để chứng minh tính đúng đắn của thuật toán Dijkstra với tiền đề **tất cả các cạnh có trọng số không âm**[^1].

Nói một cách đơn giản, điều ta cần chứng minh là khi thực hiện thao tác 1, đỉnh $u$ được lấy ra luôn đã xác định được đường đi ngắn nhất, tức là thỏa mãn $D(u) = dis(u)$.

Ban đầu $S = \varnothing$, giả thiết đúng.

Tiếp theo ta dùng phương pháp phản chứng.

Giả sử đỉnh $u$ là đỉnh đầu tiên trong thuật toán không thỏa mãn $D(u) = dis(u)$ khi được thêm vào tập $S$. Vì đỉnh $s$ chắc chắn thỏa mãn $D(u)=dis(u)=0$, và nó chắc chắn là đỉnh đầu tiên được thêm vào tập $S$, nên trước khi thêm $u$ vào tập $S$, ta có $S \neq \varnothing$. Nếu không tồn tại đường đi từ $s$ đến $u$, thì $D(u) = dis(u) = +\infty$, mâu thuẫn với giả thiết.

Do đó chắc chắn tồn tại đường đi $s \to x \to y \to u$, trong đó $y$ là đỉnh đầu tiên trên đường đi $s \to u$ thuộc tập $T$, còn $x$ là đỉnh liền trước của $y$ (hiển nhiên $x \in S$). Cần lưu ý rằng có thể xảy ra trường hợp $s = x$ hoặc $y = u$, tức là $s \to x$ hoặc $y \to u$ có thể là đường đi rỗng.

Vì tất cả các đỉnh được thêm vào trước đỉnh $u$ đều thỏa mãn $D(u) = dis(u)$, nên khi đỉnh $x$ được thêm vào tập $S$, ta có $D(x) = dis(x)$, lúc này cạnh $(x,y)$ sẽ được nới lỏng, từ đó có thể chứng minh được rằng khi thêm $u$ vào $S$, chắc chắn có $D(y)=dis(y)$.

Dưới đây chứng minh $D(u) = dis(u)$. Trong đường đi $s \to x \to y \to u$, vì mọi cạnh trên đồ thị đều có trọng số không âm, nên $D(y) \leq D(u)$. Từ đó suy ra $dis(y) = D(y) \leq D(u)\leq dis(u)$. Tuy nhiên, vì khi đỉnh $u$ được lấy ra khỏi tập $T$ ở bước 1, đỉnh $y$ vẫn chưa được lấy ra khỏi tập $T$, nên lúc này phải có $dis(u)\leq dis(y)$. Từ đó thu được $dis(y) = D(y) = D(u) = dis(u)$, điều này mâu thuẫn với giả thiết $D(u)\neq dis(u)$, vậy giả thiết phản chứng không đúng.

Do đó ta đã chứng minh được rằng ở mỗi lần thực hiện thao tác 1, đỉnh được lấy ra luôn đã xác định được đường đi ngắn nhất. Mệnh đề được chứng minh.

Lưu ý rằng bất đẳng thức then chốt $D(y) \leq D(u)$ trong quá trình chứng minh được rút ra dựa trên điều kiện mọi cạnh trên đồ thị đều có trọng số không âm. Khi trên đồ thị tồn tại cạnh có trọng số âm, bất đẳng thức này không còn đúng nữa, tính đúng đắn của thuật toán Dijkstra sẽ không thể được đảm bảo, và thuật toán có thể đưa ra kết quả sai.

### Cài đặt

Dưới đây cung cấp đồng thời cách cài đặt vét cạn $O(n^2)$ và cách cài đặt bằng hàng đợi ưu tiên $O(m \log m)$.

???+ note "Cài đặt cơ bản"
    === "C++"
        ```cpp
        struct edge {
          int v, w;
        };
        
        vector<edge> e[MAXN];
        int dis[MAXN], vis[MAXN];
        
        void dijkstra(int n, int s) {
          memset(dis, 0x3f, (n + 1) * sizeof(int));
          dis[s] = 0;
          for (int i = 1; i <= n; i++) {
            int u = 0, mind = 0x3f3f3f3f;
            for (int j = 1; j <= n; j++)
              if (!vis[j] && dis[j] < mind) u = j, mind = dis[j];
            vis[u] = true;
            for (auto ed : e[u]) {
              int v = ed.v, w = ed.w;
              if (dis[v] > dis[u] + w) dis[v] = dis[u] + w;
            }
          }
        }
        ```
    
    === "Python"
        ```python
        class Edge:
            def __init__(self, v=0, w=0):
                self.v = v
                self.w = w
        
        
        e = [[] for i in range(MAXN)]
        INF = 0x3F3F3F3F
        
        
        def dijkstra(n, s):
            dis = [INF] * (n + 1)
            vis = [0] * (n + 1)
        
            dis[s] = 0
            for i in range(1, n + 1):
                u = 0
                mind = INF
                for j in range(1, n + 1):
                    if not vis[j] and dis[j] < mind:
                        u = j
                        mind = dis[j]
                vis[u] = True
                for ed in e[u]:
                    v, w = ed.v, ed.w
                    if dis[v] > dis[u] + w:
                        dis[v] = dis[u] + w
        ```

???+ note "Cài đặt bằng hàng đợi ưu tiên"
    === "C++"
        ```cpp
        struct edge {
          int v, w;
        };
        
        struct node {
          int dis, u;
        
          bool operator>(const node& a) const { return dis > a.dis; }
        };
        
        vector<edge> e[MAXN];
        int dis[MAXN], vis[MAXN];
        priority_queue<node, vector<node>, greater<node>> q;
        
        void dijkstra(int n, int s) {
          memset(dis, 0x3f, (n + 1) * sizeof(int));
          memset(vis, 0, (n + 1) * sizeof(int));
          dis[s] = 0;
          q.push({0, s});
          while (!q.empty()) {
            int u = q.top().u;
            q.pop();
            if (vis[u]) continue;
            vis[u] = 1;
            for (auto ed : e[u]) {
              int v = ed.v, w = ed.w;
              if (dis[v] > dis[u] + w) {
                dis[v] = dis[u] + w;
                q.push({dis[v], v});
              }
            }
          }
        }
        ```
    
    === "Python"
        ```python
        import heapq
        from collections import defaultdict
        
        
        def dijkstra(e, s):
            """
            Đầu vào:
            e: danh sách kề
            s: đỉnh xuất phát
            Trả về:
            dis: độ dài đường đi ngắn nhất từ s đến mỗi đỉnh
            """
            dis = defaultdict(lambda: float("inf"))
            dis[s] = 0
            q = [(0, s)]
            vis = set()
            while q:
                _, u = heapq.heappop(q)
                if u in vis:
                    continue
                vis.add(u)
                for v, w in e[u]:
                    if dis[v] > dis[u] + w:
                        dis[v] = dis[u] + w
                        heapq.heappush(q, (dis[v], v))
            return dis
        ```

## Thuật toán tìm đường đi ngắn nhất mọi cặp đỉnh Johnson

Johnson cũng giống như Floyd, là một thuật toán có thể tìm đường đi ngắn nhất giữa hai đỉnh bất kỳ trên đồ thị không có chu trình âm. Thuật toán này được Donald B. Johnson đề xuất vào năm 1977.

Đường đi ngắn nhất giữa hai đỉnh bất kỳ có thể giải quyết bằng cách duyệt qua các đỉnh xuất phát rồi chạy $n$ lần thuật toán Bellman–Ford, độ phức tạp thời gian là $O(n^2m)$, hoặc dùng trực tiếp thuật toán Floyd với độ phức tạp thời gian là $O(n^3)$.

Nhận thấy độ phức tạp thời gian của thuật toán Dijkstra tối ưu bằng heap để tìm đường đi ngắn nhất từ một nguồn tốt hơn so với Bellman–Ford; nếu duyệt qua các đỉnh xuất phát và chạy $n$ lần thuật toán Dijkstra, ta có thể giải quyết bài toán này trong độ phức tạp thời gian $O(nm\log m)$ (tùy thuộc vào cách cài đặt thuật toán Dijkstra), tốt hơn so với độ phức tạp của việc chạy $n$ lần thuật toán Bellman–Ford nói trên, và trên đồ thị thưa cũng tốt hơn so với độ phức tạp thời gian của thuật toán Floyd.

Tuy nhiên thuật toán Dijkstra không thể giải đúng bài toán đường đi ngắn nhất khi có cạnh trọng số âm, do đó cần tiền xử lý các cạnh của đồ thị ban đầu để đảm bảo trọng số của mọi cạnh đều không âm.

Một cách dễ nghĩ đến là cộng thêm cùng một số dương $x$ vào trọng số của tất cả các cạnh, sao cho trọng số của mọi cạnh đều không âm. Nếu đường đi ngắn nhất từ đỉnh đầu đến đỉnh cuối trên đồ thị mới đi qua $k$ cạnh, ta chỉ cần lấy độ dài đường đi ngắn nhất trừ đi $kx$ là thu được đường đi ngắn nhất thực tế.

Nhưng cách làm như vậy là sai. Hãy xét đồ thị dưới đây:

![](./images/shortest-path1.svg)

Đường đi ngắn nhất từ $1 \to 2$ là $1 \to 5 \to 3 \to 2$, độ dài là $−2$.

Nhưng giả sử ta cộng thêm $5$ vào trọng số của mỗi cạnh thì sao?

![](./images/shortest-path2.svg)

Trên đồ thị mới, đường đi ngắn nhất từ $1 \to 2$ là $1 \to 4 \to 2$, không còn là đường đi ngắn nhất thực tế nữa.

Thuật toán Johnson sử dụng một phương pháp khác để gán lại trọng số cho mỗi cạnh.

Ta tạo mới một đỉnh ảo (ở đây ta đặt chỉ số của nó là $0$). Từ đỉnh này nối tới tất cả các đỉnh khác một cạnh có trọng số bằng $0$.

Tiếp theo dùng thuật toán Bellman–Ford để tìm đường đi ngắn nhất từ đỉnh số $0$ đến tất cả các đỉnh khác, ký hiệu là $h_i$.

Nếu tồn tại một cạnh từ đỉnh $u$ đến đỉnh $v$ có trọng số là $w$, ta đặt lại trọng số của cạnh đó thành $w+h_u-h_v$.

Tiếp theo lấy mỗi đỉnh làm đỉnh xuất phát, chạy $n$ lượt thuật toán Dijkstra là có thể tìm được đường đi ngắn nhất giữa hai đỉnh bất kỳ.

Thuật toán Bellman–Ford ban đầu không phải là nút thắt về thời gian; nếu sử dụng `priority_queue` để cài đặt thuật toán Dijkstra, độ phức tạp thời gian của thuật toán này là $O(nm\log m)$.

### Chứng minh tính đúng đắn

Tại sao cách gán lại trọng số cạnh như vậy lại đúng?

Trước khi thảo luận vấn đề này, hãy cùng nói về một khái niệm vật lý — thế năng.

Các loại thế năng như thế năng hấp dẫn hay thế năng điện đều có một đặc điểm: độ biến thiên thế năng chỉ phụ thuộc vào vị trí tương đối của điểm đầu và điểm cuối, chứ không phụ thuộc vào đường đi từ điểm đầu đến điểm cuối.

Thế năng còn có một đặc điểm nữa: giá trị tuyệt đối của thế năng thường phụ thuộc vào mốc thế năng được chọn, nhưng dù chọn mốc thế năng ở đâu đi nữa, hiệu thế năng giữa hai điểm là không đổi.

Bây giờ quay trở lại vấn đề chính.

Trên đồ thị sau khi đã gán lại nhãn, biểu thức độ dài của một đường đi $s \to p_1 \to p_2 \to \dots \to p_k \to t$ từ đỉnh $s$ đến đỉnh $t$ như sau:

$(w(s,p_1)+h_s-h_{p_1})+(w(p_1,p_2)+h_{p_1}-h_{p_2})+ \dots +(w(p_k,t)+h_{p_k}-h_t)$

Sau khi rút gọn ta được:

$w(s,p_1)+w(p_1,p_2)+ \dots +w(p_k,t)+h_s-h_t$

Bất kể ta đi theo con đường nào từ $s$ đến $t$, giá trị của $h_s-h_t$ là không đổi, điều này hoàn toàn trùng khớp với tính chất của thế năng!

Để thuận tiện, dưới đây ta gọi $h_i$ là thế năng của đỉnh $i$.

Biểu thức độ dài của đường đi ngắn nhất $s \to t$ trong đồ thị mới gồm hai phần: tổng trọng số cạnh ở phía trước là đường đi ngắn nhất $s \to t$ trong đồ thị gốc, còn phía sau là hiệu thế năng giữa hai điểm. Vì hiệu thế năng giữa hai điểm là một hằng số, nên đường đi ngắn nhất $s \to t$ trên đồ thị gốc tương ứng với đường đi ngắn nhất $s \to t$ trên đồ thị mới.

Phần trên đã chứng minh rằng sau khi gán lại trọng số cạnh, đường đi ngắn nhất trên đồ thị mới vẫn là đường đi ngắn nhất trên đồ thị gốc. Ta vẫn cần chứng minh mọi trọng số cạnh trên đồ thị mới đều không âm để đảm bảo tính đúng đắn của thuật toán Dijkstra.

Theo bất đẳng thức tam giác, hai đầu mút của một cạnh bất kỳ $(u,v)$ trên đồ thị thỏa mãn: $h_v \leq h_u + w(u,v)$. Trọng số mới của cạnh này sau khi gán lại là $w'(u,v)=w(u,v)+h_u-h_v \geq 0$. Như vậy ta đã chứng minh được trọng số các cạnh trên đồ thị mới đều không âm.

Như vậy, ta đã chứng minh xong tính đúng đắn của thuật toán Johnson.

## So sánh các phương pháp khác nhau

| Thuật toán đường đi ngắn nhất         | Floyd                                | Bellman–Ford                    | Dijkstra                        | Johnson                              |
| ------------------------------------- | ------------------------------------ | ------------------------------- | ------------------------------- | ------------------------------------ |
| Loại đường đi ngắn nhất               | Đường đi ngắn nhất giữa mọi cặp đỉnh | Đường đi ngắn nhất từ một nguồn | Đường đi ngắn nhất từ một nguồn | Đường đi ngắn nhất giữa mọi cặp đỉnh |
| Áp dụng cho                           | Mọi đồ thị                           | Mọi đồ thị                      | Đồ thị có trọng số không âm     | Mọi đồ thị                           |
| Có phát hiện được chu trình âm không? | Có                                   | Có                              | Không                           | Có                                   |
| Độ phức tạp thời gian                 | $O(N^3)$                             | $O(NM)$                         | $O(M\log M)$                    | $O(NM\log M)$                        |

Ghi chú: Thuật toán Dijkstra trong bảng khi tính độ phức tạp đều được cài đặt bằng `priority_queue`.

## In ra đường đi

Mở một mảng `pre`, khi cập nhật khoảng cách thì ghi lại nguồn chuyển trạng thái, trước khi thuật toán kết thúc chỉ cần đệ quy in ra đường đi là được.

Ví dụ: Floyd thì ghi lại `pre[i][j] = k;`, Bellman–Ford và Dijkstra thường ghi lại `pre[v] = u`.

## Một số trường hợp đặc biệt

-   Đường đi ngắn nhất trên đồ thị có trọng số cạnh chỉ gồm $0$ và $1$: [0-1 BFS](./bfs.md#bfs-hàng-đợi-hai-đầu-0-1-bfs);
-   Bài toán đường đi ngắn nhất cho phép tối đa $k$ lần thay đổi chi phí đường đi, v.v.: [Đường đi ngắn nhất trên đồ thị phân tầng](./node.md#đường-đi-ngắn-nhất-trên-đồ-thị-phân-tầng).

## Tài liệu tham khảo và chú thích

[^1]: *Introduction to Algorithms* (Bản dịch tiếng Trung lần thứ 3), Nhà xuất bản Công nghiệp Cơ khí (China Machine Press), năm 2013, trang 384 - 385.
