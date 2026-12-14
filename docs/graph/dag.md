## Định nghĩa

Cạnh có hướng, không có chu trình.

Tên tiếng Anh là Directed Acyclic Graph, viết tắt là DAG.

## Tính chất

-   Đồ thị có thể [sắp xếp Topo](./topo.md) chắc chắn là đồ thị có hướng không chu trình;

    Nếu có chu trình, thì hai đỉnh bất kỳ trên chu trình đó trong bất kỳ dãy nào đều không thỏa mãn điều kiện.

-   Đồ thị có hướng không chu trình chắc chắn có thể sắp xếp Topo;

    (Quy nạp) Giả sử mọi đồ thị có hướng không chu trình có số đỉnh không vượt quá $k$ đều có thể sắp xếp Topo, khi đó với đồ thị có số đỉnh bằng $k+1$, chỉ cần xét trường hợp sau khi thực hiện bước đầu tiên của sắp xếp Topo là được.

## Kiểm tra

Làm thế nào để kiểm tra một đồ thị có phải là đồ thị có hướng không chu trình hay không?

Chỉ cần kiểm tra xem nó có thể thực hiện [sắp xếp Topo](./topo.md) hay không.

Một cách khác là chạy [DFS](../search/dfs.md) một lần trên đồ thị, kiểm tra xem trên cây DFS thu được có cạnh ngoài cây nối tới tổ tiên (cạnh ngược) hay không. Nếu có, đồ thị có chu trình.

## Ứng dụng

### Quy hoạch động (DP) tìm đường đi dài (ngắn) nhất

Trên đồ thị tổng quát, độ phức tạp thời gian tối ưu để tìm đường đi dài (ngắn) nhất từ một nguồn là $O(nm)$ ([Thuật toán Bellman–Ford](./shortest-path.md#thuật-toán-bellmanford), áp dụng cho đồ thị có trọng số âm) hoặc $O(m \log m)$ ([Thuật toán Dijkstra](./shortest-path.md#thuật-toán-dijkstra), áp dụng cho đồ thị không có trọng số âm).

Nhưng trên DAG, chúng ta có thể dùng DP để tìm đường đi dài (ngắn) nhất, tối ưu độ phức tạp thời gian xuống $O(n+m)$. Công thức chuyển trạng thái là $dis_v = min(dis_v, dis_u + w_{u,v})$ hoặc $dis_v = max(dis_v, dis_u + w_{u,v})$.

Sau khi sắp xếp Topo, duyệt qua từng đỉnh theo thứ tự Topo, dùng đỉnh hiện tại để cập nhật cho các đỉnh phía sau.

```cpp
struct edge {
  int v, w;
};

int n, m;
vector<edge> e[MAXN];
vector<int> L;                               // Lưu kết quả sắp xếp Topo
int max_dis[MAXN], min_dis[MAXN], in[MAXN];  // in lưu bậc vào của mỗi đỉnh

void toposort() {  // Sắp xếp Topo
  queue<int> S;
  memset(in, 0, sizeof(in));
  for (int i = 1; i <= n; i++) {
    for (int j = 0; j < e[i].size(); j++) {
      in[e[i][j].v]++;
    }
  }
  for (int i = 1; i <= n; i++)
    if (in[i] == 0) S.push(i);
  while (!S.empty()) {
    int u = S.front();
    S.pop();
    L.push_back(u);
    for (int i = 0; i < e[u].size(); i++) {
      if (--in[e[u][i].v] == 0) {
        S.push(e[u][i].v);
      }
    }
  }
}

void dp(int s) {  // Tìm đường đi dài (ngắn) nhất từ một nguồn với s là đỉnh bắt đầu
  toposort();     // Sắp xếp Topo trước
  memset(min_dis, 0x3f, sizeof(min_dis));
  memset(max_dis, 0, sizeof(max_dis));
  min_dis[s] = 0;
  for (int i = 0; i < L.size(); i++) {
    int u = L[i];
    for (int j = 0; j < e[u].size(); j++) {
      min_dis[e[u][j].v] = min(min_dis[e[u][j].v], min_dis[u] + e[u][j].w);
      max_dis[e[u][j].v] = max(max_dis[e[u][j].v], max_dis[u] + e[u][j].w);
    }
  }
}
```

Xem thêm: [DP trên DAG](../dp/dag.md).
