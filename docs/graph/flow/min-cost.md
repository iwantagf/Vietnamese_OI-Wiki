Trước khi đọc bài viết này, hãy xem phần định nghĩa trong trang wiki [Giới thiệu về Luồng trên mạng](../flow.md).

## Luồng cực đại chi phí cực tiểu

Cho một mạng $G=(V,E)$, mỗi cạnh ngoài giới hạn dung lượng $c(u,v)$ còn có một chi phí trên mỗi đơn vị luồng là $w(u,v)$.

Khi luồng trên $(u,v)$ là $f(u,v)$, chi phí cần trả là $f(u,v)\times w(u,v)$.

$w$ cũng thỏa mãn tính đối xứng nghiêng, tức là $w(u,v)=-w(v,u)$.

Khi đó, luồng cực đại có tổng chi phí nhỏ nhất trong mạng này được gọi là **luồng cực đại chi phí cực tiểu** (Minimum-Cost Maximum-Flow), tức là cực tiểu hóa $\sum_{(u,v)\in E}f(u,v)\times w(u,v)$ trên cơ sở cực đại hóa $\sum_{(s,v)\in E}f(s,v)$.

## Thuật toán SSP

Thuật toán SSP (Successive Shortest Path) là một thuật toán tham lam. Ý tưởng của nó là mỗi lần tìm đường tăng luồng có chi phí đơn vị nhỏ nhất để tăng luồng, cho đến khi trên đồ thị không còn đường tăng luồng nào nữa.

Nếu trên đồ thị tồn tại chu trình có tổng chi phí đơn vị âm (chu trình âm), thuật toán SSP không thể tìm đúng luồng cực đại chi phí cực tiểu của mạng đó. Khi đó cần sử dụng thuật toán khử chu trình âm trước để loại bỏ các chu trình âm trên đồ thị.

### Chứng minh

Dưới đây chúng ta dùng phương pháp quy nạp toán học và phản chứng để chứng minh tính đúng đắn của thuật toán SSP.

Đặt chi phí nhỏ nhất khi luồng bằng $i$ là $f_i$. Ta giả sử mạng ban đầu **không có chu trình âm**, trong trường hợp này $f_0=0$.

Giả sử $f_i$ tìm được bằng thuật toán SSP là chi phí nhỏ nhất; trên cơ sở $f_i$, ta tìm một đường tăng luồng ngắn nhất để suy ra $f_{i+1}$. Khi đó $f_{i+1}-f_i$ là độ dài của đường tăng luồng ngắn nhất này.

Giả sử tồn tại $f'_{i+1}$ nhỏ hơn $f_{i+1}$. Vì $f_{i+1}-f_i$ đã là đường tăng luồng ngắn nhất nên $f'_{i+1}-f_i$ chắc chắn tương ứng với một đường tăng luồng đi qua **ít nhất một chu trình âm**.

Khi đó mâu thuẫn xuất hiện: đã tồn tại một đường tăng luồng đi qua ít nhất một chu trình âm, thì $f_i$ không còn là chi phí nhỏ nhất nữa. Bởi vì chỉ cần đẩy thêm luồng vào chu trình âm này, ta có thể làm cho chi phí tương ứng với $f_i$ nhỏ đi nữa mà không làm tăng lượng luồng chảy ra từ $s$.

Tóm lại, thuật toán SSP có thể tìm đúng luồng cực đại chi phí cực tiểu trên mạng không có chu trình âm.

### Độ phức tạp thời gian

Nếu sử dụng [thuật toán Bellman–Ford](../shortest-path.md#thuật-toán-bellmanford) để tìm đường đi ngắn nhất, độ phức tạp thời gian mỗi lần tìm đường tăng luồng là $O(nm)$. Đặt luồng cực đại của mạng đó là $f$, thì độ phức tạp thời gian trong trường hợp xấu nhất là $O(nmf)$. Thực tế, thuật toán SSP có [thời gian giả đa thức](../../misc/cc-basic.md#pseudo-polynomial-time-thời-gian-giả-đa-thức).

???+ note "Tại sao thuật toán SSP có thời gian giả đa thức?"
    Độ phức tạp thời gian của thuật toán SSP có cận trên là $O(nmf)$, đây là một đa thức theo miền giá trị, nên nó có thời gian giả đa thức.
    
    Có thể xây dựng một mạng có $m=n^2,f=2^{n/2}$[^note1] khiến độ phức tạp thời gian của thuật toán SSP đạt tới $O(n^3 2^{n/2})$, do đó thuật toán SSP không phải là thuật toán thời gian đa thức.

### Cài đặt

Chỉ cần thay thế quá trình tìm đường tăng luồng trong thuật toán EK hoặc thuật toán Dinic bằng việc dùng thuật toán đường đi ngắn nhất để tìm đường tăng luồng có chi phí đơn vị nhỏ nhất.

??? note "Cài đặt dựa trên thuật toán EK"
    ```cpp
    struct qxx {
      int nex, t, v, c;
    };
    
    qxx e[M];
    int h[N], cnt = 1;
    
    void add_path(int f, int t, int v, int c) {
      e[++cnt] = qxx{h[f], t, v, c}, h[f] = cnt;
    }
    
    void add_flow(int f, int t, int v, int c) {
      add_path(f, t, v, c);
      add_path(t, f, 0, -c);
    }
    
    int dis[N], pre[N], incf[N];
    bool vis[N];
    
    bool spfa() {
      memset(dis, 0x3f, sizeof(dis));
      queue<int> q;
      q.push(s), dis[s] = 0, incf[s] = INF, incf[t] = 0;
      while (q.size()) {
        int u = q.front();
        q.pop();
        vis[u] = false;
        for (int i = h[u]; i; i = e[i].nex) {
          const int &v = e[i].t, &w = e[i].v, &c = e[i].c;
          if (!w || dis[v] <= dis[u] + c) continue;
          dis[v] = dis[u] + c, incf[v] = min(w, incf[u]), pre[v] = i;
          if (!vis[v]) q.push(v), vis[v] = true;
        }
      }
      return incf[t];
    }
    
    int maxflow, mincost;
    
    void update() {
      maxflow += incf[t];
      for (int u = t; u != s; u = e[pre[u] ^ 1].t) {
        e[pre[u]].v -= incf[t], e[pre[u] ^ 1].v += incf[t];
        mincost += incf[t] * e[pre[u]].c;
      }
    }
    
    // Cách gọi: while(spfa())update();
    ```

??? note "Cài đặt dựa trên thuật toán Dinic"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <queue>
    
    constexpr int N = 5e3 + 5, M = 1e5 + 5;
    constexpr int INF = 0x3f3f3f3f;
    int n, m, tot = 1, lnk[N], cur[N], ter[M], nxt[M], cap[M], cost[M], dis[N], ret;
    bool vis[N];
    
    void add(int u, int v, int w, int c) {
      ter[++tot] = v, nxt[tot] = lnk[u], lnk[u] = tot, cap[tot] = w, cost[tot] = c;
    }
    
    void addedge(int u, int v, int w, int c) { add(u, v, w, c), add(v, u, 0, -c); }
    
    bool spfa(int s, int t) {
      memset(dis, 0x3f, sizeof(dis));
      memcpy(cur, lnk, sizeof(lnk));
      std::queue<int> q;
      q.push(s), dis[s] = 0, vis[s] = true;
      while (!q.empty()) {
        int u = q.front();
        q.pop(), vis[u] = false;
        for (int i = lnk[u]; i; i = nxt[i]) {
          int v = ter[i];
          if (cap[i] && dis[v] > dis[u] + cost[i]) {
            dis[v] = dis[u] + cost[i];
            if (!vis[v]) q.push(v), vis[v] = true;
          }
        }
      }
      return dis[t] != INF;
    }
    
    int dfs(int u, int t, int flow) {
      if (u == t) return flow;
      vis[u] = true;
      int ans = 0;
      for (int &i = cur[u]; i && ans < flow; i = nxt[i]) {
        int v = ter[i];
        if (!vis[v] && cap[i] && dis[v] == dis[u] + cost[i]) {
          int x = dfs(v, t, std::min(cap[i], flow - ans));
          if (x) ret += x * cost[i], cap[i] -= x, cap[i ^ 1] += x, ans += x;
        }
      }
      vis[u] = false;
      return ans;
    }
    
    int mcmf(int s, int t) {
      int ans = 0;
      while (spfa(s, t)) {
        int x;
        while ((x = dfs(s, t, INF))) ans += x;
      }
      return ans;
    }
    
    int main() {
      int s, t;
      scanf("%d%d%d%d", &n, &m, &s, &t);
      while (m--) {
        int u, v, w, c;
        scanf("%d%d%d%d", &u, &v, &w, &c);
        addedge(u, v, w, c);
      }
      int ans = mcmf(s, t);
      printf("%d %d\n", ans, ret);
      return 0;
    }
    ```

### Thuật toán Primal-Dual (Gốc - Đối ngẫu)

Độ phức tạp thời gian tìm đường đi ngắn nhất bằng Bellman–Ford là $O(nm)$, dù trên đồ thị thưa hay đồ thị dày đều kém hơn thuật toán Dijkstra[^note2]. Tuy nhiên trên mạng tồn tại các cạnh có chi phí đơn vị âm, do đó không thể sử dụng trực tiếp thuật toán Dijkstra.

Ý tưởng của thuật toán Primal-Dual tương tự như [thuật toán đường đi ngắn nhất mọi cặp đỉnh Johnson](../shortest-path.md#thuật-toán-tìm-đường-đi-ngắn-nhất-mọi-cặp-đỉnh-johnson): đặt cho mỗi đỉnh một thế năng, biến chi phí của tất cả các cạnh trên mạng (sau đây gọi tắt là trọng số cạnh) thành giá trị không âm, rồi dùng thuật toán Dijkstra để tìm đường tăng luồng có chi phí đơn vị nhỏ nhất trên mạng.

Đầu tiên chạy thuật toán đường đi ngắn nhất một lần để tìm khoảng cách ngắn nhất từ đỉnh nguồn đến mỗi đỉnh (cũng là thế năng ban đầu của đỉnh đó) $h_i$. Tiếp theo, giống như thuật toán Johnson, đối với một cạnh từ $u$ đến $v$ có chi phí đơn vị là $w$, ta đặt lại trọng số cạnh của nó thành $w+h_u-h_v$.

Có thể thấy, sau khi đặt thế năng như vậy, đường đi ngắn nhất trên mạng mới chắc chắn tương ứng với đường đi ngắn nhất trên mạng ban đầu. Phần chứng minh đã được trình bày khi giới thiệu thuật toán Johnson nên không nhắc lại ở đây.

Khác với bài toán đường đi ngắn nhất thông thường, sau mỗi lần tăng luồng, hình thái của đồ thị sẽ thay đổi, trong trường hợp này thế năng của các đỉnh cần được cập nhật.

Cập nhật như thế nào? Trước hết đưa ra kết luận: đặt khoảng cách ngắn nhất từ đỉnh nguồn đến đỉnh $i$ sau khi tăng luồng là $d'_i$ (khoảng cách ở đây là khoảng cách thu được sau khi đặt lại trọng số cho mỗi cạnh), ta chỉ cần cộng thêm $d'_i$ vào $h_i$. Dưới đây chúng ta chứng minh rằng sau khi cập nhật trọng số cạnh như vậy, trọng số của tất cả các cạnh trên đồ thị đều không âm.

Dễ thấy, sau một lượt tăng luồng, do một số cạnh $(i,j)$ nằm trên đường tăng luồng nên trên mạng thặng dư sẽ xuất hiện thêm các cạnh $(j,i)$ tương ứng, và chắc chắn thỏa mãn $d'_i+(w(i,j)+h_i-h_j)=d'_j$ (nếu không thì cạnh $(i,j)$ đã không nằm trên đường tăng luồng). Biến đổi một chút ta thu được $w(j,i)+(h_j+d'_j)-(h_i+d'_i)=0$. Do đó trọng số của các cạnh mới thêm vào đều không âm.

Còn đối với các cạnh có sẵn, trước khi tăng luồng ta có $d'_i+(w(i,j)+h_i-h_j) - d'_j \geq 0$, suy ra $w(i,j)+(d'_i+h_i)-(d'_j+h_j) \geq 0$, tức là dùng $h_i+d'_i$ làm thế năng mới cũng không làm trọng số của cạnh $(i,j)$ trở thành âm.

Tóm lại, sau khi tăng luồng, trọng số của tất cả các cạnh đều không âm, do đó có thể sử dụng thuật toán Dijkstra để tìm đúng đường đi ngắn nhất trên đồ thị.

??? note "Code tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <queue>
    constexpr int INF = 0x3f3f3f3f;
    using namespace std;
    
    struct edge {
      int v, f, c, next;
    } e[100005];
    
    struct node {
      int v, e;
    } p[10005];
    
    struct mypair {
      int dis, id;
    
      bool operator<(const mypair& a) const { return dis > a.dis; }
    
      mypair(int d, int x) { dis = d, id = x; }
    };
    
    int head[5005], dis[5005], vis[5005], h[5005];
    int n, m, s, t, cnt = 1, maxf, minc;
    
    void addedge(int u, int v, int f, int c) {
      e[++cnt].v = v;
      e[cnt].f = f;
      e[cnt].c = c;
      e[cnt].next = head[u];
      head[u] = cnt;
    }
    
    bool dijkstra() {
      priority_queue<mypair> q;
      for (int i = 1; i <= n; i++) dis[i] = INF;
      memset(vis, 0, sizeof(vis));
      dis[s] = 0;
      q.push(mypair(0, s));
      while (!q.empty()) {
        int u = q.top().id;
        q.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        for (int i = head[u]; i; i = e[i].next) {
          int v = e[i].v, nc = e[i].c + h[u] - h[v];
          if (e[i].f && dis[v] > dis[u] + nc) {
            dis[v] = dis[u] + nc;
            p[v].v = u;
            p[v].e = i;
            if (!vis[v]) q.push(mypair(dis[v], v));
          }
        }
      }
      return dis[t] != INF;
    }
    
    void spfa() {
      queue<int> q;
      memset(h, 63, sizeof(h));
      h[s] = 0, vis[s] = 1;
      q.push(s);
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = e[i].next) {
          int v = e[i].v;
          if (e[i].f && h[v] > h[u] + e[i].c) {
            h[v] = h[u] + e[i].c;
            if (!vis[v]) {
              vis[v] = 1;
              q.push(v);
            }
          }
        }
      }
    }
    
    int main() {
      scanf("%d%d%d%d", &n, &m, &s, &t);
      for (int i = 1; i <= m; i++) {
        int u, v, f, c;
        scanf("%d%d%d%d", &u, &v, &f, &c);
        addedge(u, v, f, c);
        addedge(v, u, 0, -c);
      }
      spfa();  // Tính trước thế năng ban đầu
      while (dijkstra()) {
        int minf = INF;
        for (int i = 1; i <= n; i++) h[i] += dis[i];
        for (int i = t; i != s; i = p[i].v) minf = min(minf, e[p[i].e].f);
        for (int i = t; i != s; i = p[i].v) {
          e[p[i].e].f -= minf;
          e[p[i].e ^ 1].f += minf;
        }
        maxf += minf;
        minc += minf * h[t];
      }
      printf("%d %d\n", maxf, minc);
      return 0;
    }
    ```

## Bài tập

-   [「Luogu 3381」【Mẫu】Luồng cực đại chi phí cực tiểu](https://www.luogu.com.cn/problem/P3381)
-   [「Luogu 4452」Sắp xếp chuyến bay](https://www.luogu.com.cn/problem/P4452)
-   [「SDOI 2009」Chạy bộ buổi sáng](https://www.luogu.com.cn/problem/P2153)
-   [「SCOI 2007」Sửa xe](https://www.luogu.com.cn/problem/P2053)
-   [「HAOI 2010」Đặt hàng](https://www.luogu.com.cn/problem/P2517)
-   [「NOI 2012」Lễ hội ẩm thực](https://loj.ac/problem/2674)

## Tài liệu tham khảo và chú thích

[^note1]: Về cách xây dựng chi tiết có thể tham khảo [blog của min\_25](https://web.archive.org/web/20211009144446/https://min-25.hatenablog.com/entry/2018/03/19/235802).

[^note2]: Trên đồ thị thưa, sử dụng tối ưu bằng heap có thể đạt độ phức tạp thời gian $O(m \log n)$, còn trên đồ thị dày không sử dụng tối ưu bằng heap có thể đạt độ phức tạp thời gian $O(n^2)$.
