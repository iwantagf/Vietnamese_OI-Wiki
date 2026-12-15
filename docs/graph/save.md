author: Ir1d, sshwy, Xeonacid, partychicken, Anguei, HeRaNO

Trong OI, trước khi thao tác trên đồ thị, chúng ta cần hiểu rõ cách lưu trữ nó.

## Quy ước

Bài viết này mặc định rằng người đọc đã đọc và nắm được các nội dung cơ bản trong [Các khái niệm liên quan đến lý thuyết đồ thị](./concept.md); nếu gặp khó khăn khi đọc, bạn cũng có thể tra cứu thêm tại [Các khái niệm liên quan đến lý thuyết đồ thị](./concept.md).

Trong bài viết này, $n$ ký hiệu cho số đỉnh của đồ thị, $m$ ký hiệu cho số cạnh của đồ thị, và $d^+(u)$ ký hiệu cho bậc ra của đỉnh $u$, tức là số cạnh xuất phát từ $u$.

## Lưu cạnh trực tiếp

### Phương pháp

Sử dụng một mảng để lưu các cạnh, mỗi phần tử trong mảng chứa đỉnh đầu và đỉnh cuối của một cạnh (với đồ thị có trọng số thì chứa thêm trọng số cạnh). (Hoặc dùng nhiều mảng để lần lượt lưu đỉnh đầu, đỉnh cuối và trọng số cạnh.)

??? note "Code tham khảo"
    === "C++"
        ```cpp
        #include <iostream>
        #include <vector>
        
        using namespace std;
        
        struct Edge {
          int u, v;
        };
        
        int n, m;
        vector<Edge> e;
        vector<bool> vis;
        
        bool find_edge(int u, int v) {
          for (int i = 1; i <= m; ++i) {
            if (e[i].u == u && e[i].v == v) {
              return true;
            }
          }
          return false;
        }
        
        void dfs(int u) {
          if (vis[u]) return;
          vis[u] = true;
          for (int i = 1; i <= m; ++i) {
            if (e[i].u == u) {
              dfs(e[i].v);
            }
          }
        }
        
        int main() {
          cin >> n >> m;
        
          vis.resize(n + 1, false);
          e.resize(m + 1);
        
          for (int i = 1; i <= m; ++i) cin >> e[i].u >> e[i].v;
        
          return 0;
        }
        ```
    
    === "Python"
        ```python
        class Edge:
            def __init__(self, u=0, v=0):
                self.u = u
                self.v = v
        
        
        n, m = map(int, input().split())
        
        e = [Edge() for _ in range(m)]
        vis = [False] * n
        
        for i in range(m):
            e[i].u, e[i].v = map(int, input().split())
        
        
        def find_edge(u, v):
            for i in range(m):
                if e[i].u == u and e[i].v == v:
                    return True
            return False
        
        
        def dfs(u):
            if vis[u]:
                return
            vis[u] = True
            for i in range(m):
                if e[i].u == u:
                    dfs(e[i].v)
        ```

### Độ phức tạp

Kiểm tra xem một cạnh có tồn tại hay không: $O(m)$.

Duyệt tất cả các cạnh đi ra từ một đỉnh: $O(m)$.

Duyệt toàn bộ đồ thị: $O(nm)$.

Độ phức tạp không gian: $O(m)$.

### Ứng dụng

Do hiệu suất duyệt của việc lưu cạnh trực tiếp rất thấp, phương pháp này thường không được dùng để duyệt đồ thị.

Trong [Thuật toán Kruskal](./mst.md#thuật-toán-kruskal), vì cần sắp xếp các cạnh theo trọng số nên cần lưu cạnh trực tiếp.

Một số bài toán cần dựng đồ thị nhiều lần (như đồ thị gốc và đồ thị đảo), có thể dùng nhiều cấu trúc dữ liệu để lưu riêng từng đồ thị, hoặc lưu trực tiếp tất cả các cạnh rồi khi cần mới dựa vào đó để dựng đồ thị.

## Ma trận kề

### Phương pháp

Sử dụng một mảng hai chiều `adj` để lưu các cạnh, trong đó `adj[u][v]` bằng 1 biểu thị tồn tại cạnh từ $u$ đến $v$, bằng 0 biểu thị không tồn tại. Nếu là đồ thị có trọng số, có thể lưu trọng số của cạnh từ $u$ đến $v$ vào `adj[u][v]`.

??? note "Code tham khảo"
    === "C++"
        ```cpp
        #include <iostream>
        #include <vector>
        
        using namespace std;
        
        int n, m;
        vector<bool> vis;
        vector<vector<bool>> adj;
        
        bool find_edge(int u, int v) { return adj[u][v]; }
        
        void dfs(int u) {
          if (vis[u]) return;
          vis[u] = true;
          for (int v = 1; v <= n; ++v) {
            if (adj[u][v]) {
              dfs(v);
            }
          }
        }
        
        int main() {
          cin >> n >> m;
        
          vis.resize(n + 1);
          adj.resize(n + 1, vector<bool>(n + 1));
        
          for (int i = 1; i <= m; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u][v] = true;
          }
        
          return 0;
        }
        ```
    
    === "Python"
        ```python
        vis = [False] * (n + 1)
        adj = [[False] * (n + 1) for _ in range(n + 1)]
        
        for i in range(1, m + 1):
            u, v = map(lambda x: int(x), input().split())
            adj[u][v] = True
        
        
        def find_edge(u, v):
            return adj[u][v]
        
        
        def dfs(u):
            if vis[u]:
                return
            vis[u] = True
            for v in range(1, n + 1):
                if adj[u][v]:
                    dfs(v)
        ```

### Độ phức tạp

Kiểm tra xem một cạnh có tồn tại hay không: $O(1)$.

Duyệt tất cả các cạnh đi ra từ một đỉnh: $O(n)$.

Duyệt toàn bộ đồ thị: $O(n^2)$.

Độ phức tạp không gian: $O(n^2)$.

### Ứng dụng

Ma trận kề chỉ phù hợp với trường hợp không có cạnh song song (hoặc có thể bỏ qua cạnh song song).

Ưu điểm nổi bật nhất của nó là có thể kiểm tra sự tồn tại của một cạnh trong $O(1)$.

Do ma trận kề có hiệu suất rất thấp trên đồ thị thưa (đặc biệt trên đồ thị có số đỉnh lớn, không gian bộ nhớ không thể chịu nổi), nên thông thường chỉ sử dụng ma trận kề trên đồ thị dày.

## Danh sách kề

### Phương pháp

Sử dụng một mảng gồm các cấu trúc dữ liệu hỗ trợ thêm phần tử động, chẳng hạn như `vector<int> adj[n + 1]` để lưu cạnh, trong đó `adj[u]` lưu thông tin liên quan đến tất cả các cạnh đi ra từ đỉnh $u$ (đỉnh cuối, trọng số cạnh, v.v.).

??? note "Code tham khảo"
    === "C++"
        ```cpp
        #include <iostream>
        #include <vector>
        
        using namespace std;
        
        int n, m;
        vector<bool> vis;
        vector<vector<int>> adj;
        
        bool find_edge(int u, int v) {
          for (int i = 0; i < adj[u].size(); ++i) {
            if (adj[u][i] == v) {
              return true;
            }
          }
          return false;
        }
        
        void dfs(int u) {
          if (vis[u]) return;
          vis[u] = true;
          for (int i = 0; i < adj[u].size(); ++i) dfs(adj[u][i]);
        }
        
        int main() {
          cin >> n >> m;
        
          vis.resize(n + 1);
          adj.resize(n + 1);
        
          for (int i = 1; i <= m; ++i) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
          }
        
          return 0;
        }
        ```
    
    === "Python"
        ```python
        vis = [False] * (n + 1)
        adj = [[] for _ in range(n + 1)]
        
        for i in range(1, m + 1):
            u, v = map(lambda x: int(x), input().split())
            adj[u].append(v)
        
        
        def find_edge(u, v):
            for i in range(0, len(adj[u])):
                if adj[u][i] == v:
                    return True
            return False
        
        
        def dfs(u):
            if vis[u]:
                return
            vis[u] = True
            for i in range(0, len(adj[u])):
                dfs(adj[u][i])
        ```

### Độ phức tạp

Kiểm tra xem có tồn tại cạnh từ $u$ đến $v$ hay không: $O(d^+(u))$ (nếu sắp xếp trước thì có thể sử dụng [Tìm kiếm nhị phân](../basic/binary.md) để đạt $O(\log(d^+(u)))$).

Duyệt tất cả các cạnh đi ra từ đỉnh $u$: $O(d^+(u))$.

Duyệt toàn bộ đồ thị: $O(n+m)$.

Độ phức tạp không gian: $O(m)$.

### Ứng dụng

Rất phù hợp để lưu nhiều loại đồ thị khác nhau, trừ khi có nhu cầu đặc biệt (chẳng hạn cần kiểm tra nhanh một cạnh có tồn tại hay không và số đỉnh ít, khi đó có thể dùng ma trận kề).

Đặc biệt phù hợp trong các trường hợp cần sắp xếp tất cả các cạnh đi ra của một đỉnh.

## Forward Star liên kết

### Phương pháp

Về bản chất đây là danh sách kề được cài đặt bằng danh sách liên kết, đoạn code cốt lõi như sau:

=== "C++"
    ```cpp
    // Giá trị ban đầu của head[u] và cnt đều là -1
    void add(int u, int v) {
      nxt[++cnt] = head[u];  // Cạnh kế tiếp của cạnh hiện tại
      head[u] = cnt;         // Cạnh đầu tiên xuất phát từ u
      to[cnt] = v;           // Đỉnh cuối của cạnh hiện tại
    }
    
    // Duyệt các cạnh đi ra từ u
    for (int i = head[u]; ~i; i = nxt[i]) {  // ~i biểu thị i != -1
      int v = to[i];
    }
    ```

=== "Python"
    ```python
    # Giá trị ban đầu của head[u] và cnt đều là -1
    def add(u, v):
        global cnt
        cnt = cnt + 1
        nxt[cnt] = head[u]  # Cạnh kế tiếp của cạnh hiện tại
        head[u] = cnt  # Cạnh đầu tiên xuất phát từ u
        to[cnt] = v  # Đỉnh cuối của cạnh hiện tại
    
    
    # Duyệt các cạnh đi ra từ u
    i = head[u]
    while ~i:  # ~i biểu thị i != -1
        v = to[i]
        i = nxt[i]
    ```

??? note "Code tham khảo"
    ```cpp
    #include <iostream>
    #include <vector>
    
    using namespace std;
    
    int n, m;
    vector<bool> vis;
    vector<int> head, nxt, to;
    
    void add(int u, int v) {
      nxt.push_back(head[u]);
      head[u] = to.size();
      to.push_back(v);
    }
    
    bool find_edge(int u, int v) {
      for (int i = head[u]; ~i; i = nxt[i]) {  // ~i biểu thị i != -1
        if (to[i] == v) {
          return true;
        }
      }
      return false;
    }
    
    void dfs(int u) {
      if (vis[u]) return;
      vis[u] = true;
      for (int i = head[u]; ~i; i = nxt[i]) dfs(to[i]);
    }
    
    int main() {
      cin >> n >> m;
    
      vis.resize(n + 1, false);
      head.resize(n + 1, -1);
    
      for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
      }
    
      return 0;
    }
    ```

### Độ phức tạp

Kiểm tra xem có tồn tại cạnh từ $u$ đến $v$ hay không: $O(d^+(u))$.

Duyệt tất cả các cạnh đi ra từ đỉnh $u$: $O(d^+(u))$.

Duyệt toàn bộ đồ thị: $O(n+m)$.

Độ phức tạp không gian: $O(m)$.

### Ứng dụng

Rất phù hợp để lưu nhiều loại đồ thị khác nhau, nhưng không thể kiểm tra nhanh sự tồn tại của một cạnh, cũng không thuận tiện để sắp xếp các cạnh đi ra của một đỉnh.

Ưu điểm là các cạnh đều được đánh số, điều này đôi khi rất hữu ích; hơn nữa nếu giá trị ban đầu của `cnt` là số lẻ, khi lưu cạnh hai chiều thì `i ^ 1` chính là cạnh ngược của `i` (thường dùng trong [Luồng trên mạng](./flow.md)).
