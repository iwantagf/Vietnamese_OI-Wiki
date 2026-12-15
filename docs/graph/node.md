author: Anguei, sshwy, Xeonacid, Ir1d, MonkeyOliver, hsfzLZH1

Tách đỉnh là một tư tưởng mô hình hóa trong lý thuyết đồ thị, thường được sử dụng trong [Luồng trên mạng](./flow.md) để xử lý các bài toán có **trọng số đỉnh hoặc giới hạn luồng của đỉnh**, và cũng thường được dùng trong **đồ thị phân tầng**.

## Luồng cực đại khi đỉnh có giới hạn luồng

Nếu chuyển đổi đỉnh thành cạnh, thì bài toán này có thể áp dụng mẫu (template) có sẵn để giải quyết.

Chuyển đỉnh có giới hạn luồng thành cấu trúc sau: một đồ thị con gồm hai đỉnh $u,v$ và một cạnh $\left\langle u,v \right\rangle$. Trong đó, đỉnh $u$ tiếp nhận tất cả các cạnh đi từ các đỉnh khác trên đồ thị gốc tới đỉnh đó, còn đỉnh $v$ dẫn ra tất cả các cạnh xuất phát từ đỉnh đó trên đồ thị gốc đi tới các đỉnh khác. Giới hạn luồng của cạnh $\left\langle u,v \right\rangle$ chính là giới hạn luồng của đỉnh đó trên đồ thị gốc, sau đó áp dụng thuật toán mẫu là có thể giải quyết bài toán. Đây chính là tư tưởng cơ bản của kỹ thuật tách đỉnh.

Nếu đồ thị gốc như sau:

![](./images/node.svg)

Đồ thị sau khi tách đỉnh sẽ trông như thế này:

![](./images/node-split.svg)

## Đường đi ngắn nhất trên đồ thị phân tầng

Đường đi ngắn nhất trên đồ thị phân tầng, ví dụ: có $k$ lần đi qua một cạnh với chi phí bằng $0$, tìm tổng chi phí nhỏ nhất. Đối với dạng bài toán này, ta có thể áp dụng tư tưởng liên quan đến DP, gọi $\text{dis}_{i, j}$ là đường đi ngắn nhất hiện tại từ đỉnh xuất phát đến đỉnh $i$ sau khi đã sử dụng $j$ lần quyền đi qua miễn phí. Hiển nhiên, mảng $\text{dis}$ có công thức chuyển trạng thái như sau:

$\text{dis}_{i, j} = \min\{\min\{\text{dis}_{from, j - 1}\}, \min\{\text{dis}_{from,j} + w\}\}$

Trong đó, $from$ biểu thị đỉnh cha của $i$, $w$ biểu thị trọng số của cạnh đang đi. Khi $j - 1 \geq k$, $\text{dis}_{from, j}$=$\infty$.

Trên thực tế, phép DP này tương đương với việc tách mỗi đỉnh thành $k+1$ đỉnh, mỗi đỉnh mới đại diện cho đỉnh trên đồ thị gốc khi đến nơi với số lần sử dụng quyền đi miễn phí khác nhau. Nói cách khác, mỗi đỉnh $u_i$ biểu thị việc đến đỉnh $u$ sau khi đã sử dụng $i$ lần quyền đi miễn phí.

??? note "[「JLOI2011」Tuyến đường bay](https://www.luogu.com.cn/problem/P4568)"
    Đề bài: Cho một đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh, bạn có thể chọn $k$ con đường để đi qua với chi phí bằng $0$, tìm tổng chi phí nhỏ nhất từ $s$ đến $t$.
    
    Mã nguồn cốt lõi tham khảo:
    
    ```cpp
    struct State {  // Struct đỉnh trong hàng đợi ưu tiên
      int v, w, cnt;  // cnt biểu thị số lần quyền đi miễn phí đã sử dụng
    
      State() {}
    
      State(int v, int w, int cnt) : v(v), w(w), cnt(cnt) {}
    
      bool operator<(const State &rhs) const { return w > rhs.w; }
    };
    
    void dijkstra() {
      memset(dis, 0x3f, sizeof dis);
      dis[s][0] = 0;
      pq.push(State(s, 0, 0));  // Đến đỉnh xuất phát không cần dùng quyền đi miễn
                                // phí, khoảng cách bằng 0
      while (!pq.empty()) {
        const State top = pq.top();
        pq.pop();
        int u = top.v, nowCnt = top.cnt;
        if (done[u][nowCnt]) continue;
        done[u][nowCnt] = true;
        for (int i = head[u]; i; i = edge[i].next) {
          int v = edge[i].v, w = edge[i].w;
          if (nowCnt < k &&
              dis[v][nowCnt + 1] > dis[u][nowCnt]) {  // Có thể đi miễn phí
            dis[v][nowCnt + 1] = dis[u][nowCnt];
            pq.push(State(v, dis[v][nowCnt + 1], nowCnt + 1));
          }
          if (dis[v][nowCnt] > dis[u][nowCnt] + w) {  // Không thể đi miễn phí
            dis[v][nowCnt] = dis[u][nowCnt] + w;
            pq.push(State(v, dis[v][nowCnt], nowCnt));
          }
        }
      }
    }
    
    int main() {
      n = read(), m = read(), k = read();
      // Tác giả quen đánh số từ 1 đến n, còn bài này đánh số từ 0 đến n - 1 nên cần
      // xử lý lại một chút
      s = read() + 1, t = read() + 1;
      while (m--) {
        int u = read() + 1, v = read() + 1, w = read();
        add(u, v, w), add(v, u, w);  // Bài này là cạnh hai chiều
      }
      dijkstra();
      int ans = std::numeric_limits<int>::max();  // Khởi tạo ans bằng giá trị lớn
                                                  // nhất của kiểu int
      for (int i = 0; i <= k; ++i)
        ans = std::min(
            ans,
            dis[t][i]);  // Lấy giá trị tối ưu trong tất cả các trường hợp đến đích
      println(ans);
    }
    ```
