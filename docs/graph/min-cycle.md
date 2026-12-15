## Giới thiệu

???+ question "Vấn đề"
    Cho một đồ thị, hỏi chu trình gồm $n$ đỉnh có tổng trọng số các cạnh nhỏ nhất $(n\ge 3)$ bằng bao nhiêu.

Chu trình nhỏ nhất của đồ thị còn được gọi là chu vi của đồ thị (girth).

## Quy trình

### Thuật toán vét cạn

Giả sử giữa $u$ và $v$ có một cạnh độ dài $w$, và $dis(u,v)$ biểu thị đường đi ngắn nhất giữa $u$ và $v$ sau khi xóa cạnh nối giữa $u$ và $v$.

Khi đó chu trình nhỏ nhất trong đồ thị vô hướng là $dis(u,v)+w$.

Lưu ý rằng nếu tìm chu trình nhỏ nhất trong đồ thị có hướng, công thức tương ứng cần được sửa lại, chu trình nhỏ nhất là $dis(v,u)+w$.

Tổng độ phức tạp thời gian là $O(n^2m)$.

### Dijkstra

Liên kết liên quan: [Đường đi ngắn nhất / Dijkstra](./shortest-path.md#thuật-toán-dijkstra)

#### Quy trình

Duyệt qua tất cả các cạnh, mỗi lần xóa một cạnh rồi chạy Dijkstra từ đỉnh xuất phát của cạnh đó, nguyên lý tương tự như trên.

#### Tính chất

Độ phức tạp thời gian là $O(m(n+m)\log n)$.

### Floyd

Liên kết liên quan: [Đường đi ngắn nhất / Floyd](./shortest-path.md#thuật-toán-floyd)

#### Quy trình

Ký hiệu trọng số của cạnh giữa $u,v$ trong đồ thị ban đầu là $val\left(u,v\right)$.

Ta nhận thấy thuật toán Floyd có một tính chất: ở vòng lặp ngoài cùng khi xét đến đỉnh $k$ (chưa bắt đầu lần lặp thứ $k$), trong mảng đường đi ngắn nhất $dis$, $dis_{u,v}$ biểu thị đường đi ngắn nhất từ $u$ đến $v$ mà chỉ đi qua các đỉnh có chỉ số nằm trong đoạn $\left[1, k\right)$.

Theo định nghĩa của chu trình nhỏ nhất, nó có ít nhất ba đỉnh. Giả sử đỉnh có chỉ số lớn nhất trong đó là $w$, và hai đỉnh kề hai bên $w$ trên chu trình là $u,v$, thì khi vòng lặp ngoài cùng duyệt đến $k=w$, độ dài của chu trình này chính là $dis_{u,v}+val\left(v,w\right)+val\left(w,u\right)$.

Do đó, trong khi lặp, với mỗi $k$ ta duyệt các cặp $(i,j)$ thỏa mãn $i<k,j<k$ để cập nhật đáp án.

#### Lưu vết đường đi

Hiện tại ta đã biết chu trình có dạng $u\to k\to v$, sau đó quay từ $v$ về $u$ (các đỉnh đi qua đều có chỉ số $<k$).

Bài toán chuyển về việc tìm đường đi $v\leadsto u$. Theo bất đẳng thức tam giác $dis_{u,v}\le dis_{u,i}+dis_{i,v}$, ta xét việc lưu $pos_{u,v}=j$ biểu thị đỉnh làm cho $dis_{u,v}=dis_{u,j}+dis_{j,v}$. Rõ ràng $j$ nằm trên đường đi $v\leadsto u$.

Do đó có thể tách đường đi thành hai đoạn $v\leadsto j$ và $j\leadsto u$, rồi xử lý đệ quy riêng từng đoạn.

???+ note "Chứng minh đệ quy không rơi vào vòng lặp vô hạn"
    Sử dụng phương pháp phản chứng.
    
    Giả sử chu trình đi qua lặp lại một đỉnh $u$, khi đó trên chu trình chắc chắn sẽ có một đường đi xuất phát từ $u$ qua một số cạnh rồi quay lại $u$. Điều này tạo thành một chu trình mới.
    
    Do trong đồ thị không xuất hiện chu trình âm (nếu có chu trình âm thì sẽ không tồn tại chu trình nhỏ nhất), nên tổng trọng số các cạnh của chu trình mới chắc chắn nhỏ hơn hoặc bằng chu trình ban đầu.
    
    Vì vậy chỉ cần cắt lấy chu trình này thì sẽ không đi qua lặp lại đỉnh $u$, giả sử phản chứng không đúng, do đó chu trình sẽ không đi qua lặp lại một đỉnh.
    
    Do đó khi đệ quy đến hai đỉnh $u,v$, giá trị $pos_{u,v}$ của chúng chắc chắn không bằng chỉ số của hai đỉnh này, tức là đã thêm vào một đỉnh mới.
    
    Đặc biệt, khi $u$ và $v$ kề nhau, chỉ cần trả về trực tiếp.
    
    Vì tổng số đỉnh là $n$, số lần thêm mới (tức số lần đệ quy) sẽ không vượt quá $n$, do đó đệ quy không rơi vào vòng lặp vô hạn.

#### Tính chất

Độ phức tạp thời gian: $O(n^3)$.

#### Cài đặt

Dưới đây là cài đặt tham khảo bằng C++ và Python (có lưu vết đường đi):

=== "C++"
    ```cpp
    // Số đỉnh của đồ thị là n
    int val[MAXN + 1][MAXN + 1];  // Ma trận kề của đồ thị ban đầu
    int cnt, path[MAXN + 5];  // Lưu đường đi và độ dài của chu trình nhỏ nhất
    
    void get_path(int u, int v) {  // Lấy đường đi giữa u và v
      if (pos[u][v] == 0) return;
    
      int k = pos[u][v];
      get_path(u, k);
      path[++cnt] = k;
      get_path(k, v);
    }
    
    void Floyd(const int &n) {
      static int dis[MAXN + 1][MAXN + 1];  // Ma trận đường đi ngắn nhất
      static int pos[MAXN + 1][MAXN + 1];
      memcpy(dis, val, sizeof(val));
      memset(pos, 0, sizeof(pos));
      for (int k = 1; k <= n; ++k) {
        for (int i = 1; i < k; ++i)
          for (int j = 1; j < i; ++j)
            if (ans > (long long)val[i][k] + val[k][j] +
                          dis[i][j]) {  // Tìm thấy chu trình ngắn hơn
              // Vì ở đây đảm bảo j<i<k nên ba đỉnh khác nhau, không xuất hiện chu
              // trình 0 cạnh.
              ans = val[i][k] + val[k][j] + dis[i][j], cnt = 0;
              path[++cnt] = i, path[++cnt] = k,
              path[++cnt] = j;  // Lần lượt thêm ba đỉnh i, k, j
              get_path(j, i);   // Thêm đường đi từ j đến i
            }
    
        for (int i = 1; i <= n;
             ++i)  // Cập nhật đường đi ngắn nhất theo Floyd thông thường
          for (int j = 1; j <= n; ++j) {
            if (dis[i][j] > dis[i][k] + dis[k][j]) {
              dis[i][j] = dis[i][k] + dis[k][j];
              pos[i][j] = k;  // Đường đi hiện tại có thể cập nhật thông qua k
            }
          }
      }
    }
    ```

=== "Python"
    ```python
    # Định nghĩa một giá trị đủ lớn để biểu diễn vô cực
    INF = sys.maxsize
    
    
    def get_path(i, j, pos, path, cnt):
        """
        Lấy đệ quy các đỉnh trung gian trên đường đi ngắn nhất từ đỉnh i đến đỉnh j.
    
        Args:
            i (int): Đỉnh bắt đầu (chỉ số 0-based).
            j (int): Đỉnh kết thúc (chỉ số 0-based).
            pos (list[list[int]]): Ma trận lưu đỉnh trung gian của đường đi ngắn nhất. pos[i][j] = k nghĩa là đường đi ngắn nhất từ i đến j đi qua k.
            path (list[int]): Danh sách lưu các đỉnh trên đường đi (dùng chỉ số 0-based).
            cnt (int): Số lượng đỉnh hiện có trong đường đi.
    
        Returns:
            int: Số lượng đỉnh trong đường đi sau khi cập nhật.
        """
        # Nếu pos[i][j] là -1, nghĩa là từ i đến j không có đỉnh trung gian
        if pos[i][j] == -1:
            return cnt
    
        # Lấy đỉnh trung gian k
        k = pos[i][j]
        # Đệ quy lấy đường đi từ i đến k
        cnt = get_path(i, k, pos, path, cnt)
        # Thêm đỉnh trung gian k vào đường đi
        path[cnt] = k
        cnt += 1
        # Đệ quy lấy đường đi từ k đến j
        cnt = get_path(k, j, pos, path, cnt)
        return cnt
    
    
    def find_minimum_cycle_undirected(n, edges):
        """
        Tìm chu trình nhỏ nhất trong đồ thị vô hướng bằng thuật toán Floyd-Warshall.
    
        Args:
            n (int): Số đỉnh của đồ thị (từ 1 đến n).
            edges (list[tuple]): Danh sách cạnh, mỗi phần tử là (u, v, w), biểu thị cạnh nối đỉnh u và v có trọng số w.
                                 Chỉ số đỉnh từ 1 đến n.
    
        Returns:
            tuple: Chứa độ dài và đường đi của chu trình nhỏ nhất.
                   Nếu không tồn tại chu trình, trả về (INF, []).
                   Đường đi là một danh sách chỉ số đỉnh (chỉ số 1-based).
        """
        # Bên trong sử dụng chỉ số 0-based
        N = n
        # Khởi tạo ma trận kề g, biểu thị trọng số cạnh ban đầu
        g = [[INF for _ in range(N)] for _ in range(N)]
        # Khởi tạo ma trận đường đi ngắn nhất dis, ban đầu giống g
        dis = [[INF for _ in range(N)] for _ in range(N)]
        # Khởi tạo ma trận pos, lưu đỉnh trung gian của đường đi ngắn nhất
        pos = [[-1 for _ in range(N)] for _ in range(N)]
    
        # Khởi tạo đường chéo chính bằng 0 (khoảng cách từ đỉnh đến chính nó)
        for i in range(N):
            g[i][i] = 0
            dis[i][i] = 0
    
        # Xây dựng ma trận kề từ các cạnh đầu vào (đồ thị vô hướng)
        for u, v, w in edges:
            # Chuyển chỉ số 1-based sang 0-based
            u -= 1
            v -= 1
            # Với đồ thị vô hướng, cạnh có hai chiều
            g[u][v] = min(g[u][v], w)
            g[v][u] = min(g[v][u], w)
            dis[u][v] = min(dis[u][v], w)
            dis[v][u] = min(dis[v][u], w)
    
        # Khởi tạo độ dài chu trình nhỏ nhất là vô cực
        min_cycle_len = INF
        # Khởi tạo đường đi chu trình nhỏ nhất
        min_cycle_path = []
    
        # Phần cốt lõi của thuật toán Floyd-Warshall
        # k đóng vai trò là đỉnh trung gian (chỉ số 0-based)
        for k in range(N):
            # Trước khi cập nhật dis[i][j], kiểm tra xem qua đỉnh k có tạo thành chu trình nhỏ hơn không
            # Chu trình gồm i -> k -> j -> ... -> i
            # dis[i][j] ở đây là đường đi ngắn nhất khi xét các đỉnh từ 0 đến k-1 làm đỉnh trung gian
            # Code C++ dùng thứ tự lặp i < k và j < i, ở đây cũng tuân theo logic đó (0-based)
            for i in range(k):  # 0 <= i < k
                for j in range(i):  # 0 <= j < i
                    # Kiểm tra i, k, j có tạo thành chu trình và kết nối qua dis[i][j] hay không
                    # Đảm bảo cạnh gốc g[i][k] và g[k][j] tồn tại (khác INF)
                    # và đường đi ngắn nhất từ i đến j là dis[i][j] tồn tại (khác INF)
                    if g[i][k] != INF and g[k][j] != INF and dis[i][j] != INF:
                        current_cycle_len = g[i][k] + g[k][j] + dis[i][j]
                        if current_cycle_len < min_cycle_len:
                            min_cycle_len = current_cycle_len
                            # Khôi phục đường đi
                            path = [0] * (N + 5)  # Mảng tạm lưu đường đi, độ dài đủ lớn
                            cnt = 0
                            # Thêm các đỉnh vào đường đi theo thứ tự i, k, j
                            path[cnt] = i
                            cnt += 1
                            path[cnt] = k
                            cnt += 1
                            path[cnt] = j
                            cnt += 1
                            # Lấy các đỉnh trung gian trên đường đi ngắn nhất từ j đến i (dùng dis và pos đã tính trước đó)
                            cnt = get_path(j, i, pos, path, cnt)
                            # Trích xuất các đỉnh đường đi thực tế (bỏ phần chưa dùng)
                            # Chuyển chỉ số 0-based sang 1-based
                            min_cycle_path = [node + 1 for node in path[:cnt]]
    
            # Cập nhật đường đi ngắn nhất theo Floyd-Warshall chuẩn
            for i in range(N):
                for j in range(N):
                    if (
                        dis[i][k] != INF
                        and dis[k][j] != INF
                        and dis[i][j] > dis[i][k] + dis[k][j]
                    ):
                        dis[i][j] = dis[i][k] + dis[k][j]
                        # Lưu đường đi ngắn nhất từ i đến j đi qua k
                        pos[i][j] = k
    
        return min_cycle_len, min_cycle_path
    ```

## Bài tập mẫu

??? note "[AcWing 344 Chuyến tham quan](https://www.acwing.com/problem/content/346)"
    Cho một đồ thị vô hướng gồm $n$ đỉnh, hãy tìm một chu trình trong đồ thị chứa ít nhất $3$ đỉnh, các đỉnh trên chu trình không lặp lại, và tổng độ dài các cạnh trên chu trình là nhỏ nhất.
    
    Bài toán này được gọi là bài toán chu trình nhỏ nhất trên đồ thị vô hướng.
    
    Bạn cần in ra phương án chu trình nhỏ nhất; nếu chu trình nhỏ nhất không duy nhất, in ra bất kỳ phương án nào đều được.
    
    $n \le 100$

Độ phức tạp thời gian chấp nhận cách làm $O(n^3)$, chỉ cần áp dụng thuật toán Floyd tìm chu trình nhỏ nhất là được.

=== "C++"
    ```cpp
    #include <bits/stdc++.h>
    using lint = long long;
    // Định nghĩa một hằng số đủ lớn để biểu thị số đỉnh tối đa của đồ thị
    const int MAXN = 110;
    
    // Định nghĩa một giá trị đủ lớn để biểu thị vô cực, khởi tạo độ dài chu trình
    // nhỏ nhất
    lint ans = 1e9;  // lint là bí danh của long long
    
    // Số đỉnh n, số cạnh m của đồ thị
    // cnt lưu số lượng đỉnh trong đường đi của chu trình nhỏ nhất
    // path lưu các đỉnh trên đường đi của chu trình nhỏ nhất
    int n, m, cnt, path[MAXN];
    
    // g lưu ma trận kề của đồ thị ban đầu
    // dis lưu ma trận đường đi ngắn nhất (cập nhật trong quá trình chạy thuật toán
    // Floyd-Warshall) pos lưu đỉnh trung gian của đường đi ngắn nhất, pos[i][j] = k
    // nghĩa là đường đi ngắn nhất từ i đến j đi qua k
    int g[MAXN][MAXN], dis[MAXN][MAXN], pos[MAXN][MAXN];
    
    // Hàm đệ quy: lấy các đỉnh trung gian trên đường đi ngắn nhất từ đỉnh u đến
    // đỉnh v Khôi phục đường đi dựa trên ma trận pos
    void get_path(int u, int v) {
      // Nếu pos[u][v] bằng 0, nghĩa là từ u đến v không có đỉnh trung gian, trả về
      // trực tiếp
      if (pos[u][v] == 0) return;
    
      // Lấy đỉnh trung gian k
      int k = pos[u][v];
      // Đệ quy lấy đường đi từ u đến k
      get_path(u, k);
      // Thêm đỉnh trung gian k vào đường đi
      path[++cnt] = k;
      // Đệ quy lấy đường đi từ k đến v
      get_path(k, v);
    }
    
    // Hàm thuật toán Floyd-Warshall: tìm chu trình nhỏ nhất trong đồ thị
    void Floyd() {
      // Vòng lặp ngoài: k đóng vai trò đỉnh trung gian (từ 1 đến n)
      for (int k = 1; k <= n; ++k) {
        // Vòng lặp trong: i và j, dùng để kiểm tra qua đỉnh k có tạo thành chu
        // trình nhỏ hơn không Thứ tự lặp ở đây là i từ 1 đến k-1, j từ 1 đến i-1
        // Như vậy có thể kiểm tra chu trình tạo bởi i -> k -> j -> ... -> i
        for (int i = 1; i < k; ++i)
          for (int j = 1; j < i; ++j)
            // Kiểm tra xem nối i và j qua đỉnh k có tạo thành chu trình nhỏ hơn
            // không Độ dài chu trình là trọng số cạnh gốc từ i đến k g[i][k] +
            // trọng số cạnh gốc từ k đến j g[k][j]
            // + đường đi ngắn nhất hiện tại từ i đến j dis[i][j]
            if (ans > (long long)g[i][k] + g[k][j] + dis[i][j]) {
              // Tìm thấy chu trình nhỏ hơn
              ans = g[i][k] + g[k][j] +
                    dis[i][j];  // Cập nhật độ dài chu trình nhỏ nhất
              cnt = 0;          // Đặt lại bộ đếm đường đi
              // Lần lượt thêm i, k, j vào đường đi
              path[++cnt] = i, path[++cnt] = k, path[++cnt] = j;
              // Lấy các đỉnh trung gian trên đường đi ngắn nhất từ j đến i, thêm
              // vào đường đi
              get_path(j, i);
            }
    
        // Cập nhật đường đi ngắn nhất theo Floyd-Warshall chuẩn
        // i từ 1 đến n, j từ 1 đến n
        for (int i = 1; i <= n; ++i)
          for (int j = 1; j <= n; ++j) {
            // Nếu đi qua đỉnh trung gian k thu được đường đi từ i đến j ngắn hơn
            if (dis[i][j] > dis[i][k] + dis[k][j]) {
              // Cập nhật đường đi ngắn nhất
              dis[i][j] = dis[i][k] + dis[k][j];
              // Lưu đường đi ngắn nhất từ i đến j đi qua k
              pos[i][j] = k;
            }
          }
      }
    }
    
    // Hàm main
    int main() {
      // Đọc số đỉnh n và số cạnh m
      std::cin >> n >> m;
      // Khởi tạo ma trận kề gốc g, gán trọng số tất cả các cạnh bằng vô cực (0x3f
      // thường biểu thị một giá trị rất lớn)
      memset(g, 0x3f, sizeof(g));
      // Gán khoảng cách từ một đỉnh đến chính nó bằng 0
      for (int i = 1; i <= n; ++i) g[i][i] = 0;
      // Đọc m cạnh, xây dựng ma trận kề gốc g
      // Với đồ thị vô hướng, cạnh có hai chiều, lấy trọng số nhỏ hơn
      for (int i = 0, u, v, w; i < m; ++i) {
        std::cin >> u >> v >> w;
        g[u][v] = g[v][u] = std::min(g[u][v], w);
      }
      // Sao chép ma trận kề gốc g sang ma trận đường đi ngắn nhất dis
      memcpy(dis, g, sizeof(g));
      // Gọi thuật toán Floyd để tìm chu trình nhỏ nhất
      Floyd();
      // Dựa vào độ dài chu trình nhỏ nhất để kiểm tra xem có tồn tại chu trình hay
      // không
      if (ans == 1e9) {  // Nếu độ dài chu trình nhỏ nhất vẫn là vô cực, nghĩa là
                         // không tồn tại chu trình
        puts("No solution.");
      } else {
        // Nếu tồn tại chu trình, in các đỉnh trên đường đi
        // std::cout << "ans = " << ans << std::endl; // In độ dài chu trình nhỏ
        // nhất (đã comment) In các đỉnh trên đường đi, cách nhau bởi dấu cách
        for (int i = 1; i <= cnt; ++i)
          std::cout << path[i]
                    << (i == cnt ? ""
                                 : " ");  // Sau đỉnh cuối cùng không có dấu cách
        std::cout << std::endl;  // Xuống dòng sau khi in xong đường đi
      }
      return 0;
    }
    ```

=== "Python"
    ```python
    import copy
    import sys
    
    # Định nghĩa một giá trị đủ lớn để biểu diễn vô cực
    INF = sys.maxsize
    
    
    def get_path(i, j, pos, path, cnt):
        """
        Lấy đệ quy các đỉnh trung gian trên đường đi ngắn nhất từ đỉnh i đến đỉnh j.
    
        Args:
            i (int): Đỉnh bắt đầu (chỉ số 0-based).
            j (int): Đỉnh kết thúc (chỉ số 0-based).
            pos (list[list[int]]): Ma trận lưu đỉnh trung gian của đường đi ngắn nhất. pos[i][j] = k nghĩa là đường đi ngắn nhất từ i đến j đi qua k.
            path (list[int]): Danh sách lưu các đỉnh trên đường đi (dùng chỉ số 0-based).
            cnt (int): Số lượng đỉnh hiện có trong đường đi.
    
        Returns:
            int: Số lượng đỉnh trong đường đi sau khi cập nhật.
        """
        # Nếu pos[i][j] là -1, nghĩa là từ i đến j không có đỉnh trung gian
        if pos[i][j] == -1:
            return cnt
    
        # Lấy đỉnh trung gian k
        k = pos[i][j]
        # Đệ quy lấy đường đi từ i đến k
        cnt = get_path(i, k, pos, path, cnt)
        # Thêm đỉnh trung gian k vào đường đi
        path[cnt] = k
        cnt += 1
        # Đệ quy lấy đường đi từ k đến j
        cnt = get_path(k, j, pos, path, cnt)
        return cnt
    
    
    def find_minimum_cycle_undirected(n, edges):
        """
        Tìm chu trình nhỏ nhất trong đồ thị vô hướng bằng thuật toán Floyd-Warshall.
    
        Args:
            n (int): Số đỉnh của đồ thị (từ 1 đến n).
            edges (list[tuple]): Danh sách cạnh, mỗi phần tử là (u, v, w), biểu thị cạnh nối đỉnh u và v có trọng số w.
                                 Chỉ số đỉnh từ 1 đến n.
    
        Returns:
            tuple: Chứa độ dài và đường đi của chu trình nhỏ nhất.
                   Nếu không tồn tại chu trình, trả về (INF, []).
                   Đường đi là một danh sách chỉ số đỉnh (chỉ số 1-based).
        """
        # Bên trong sử dụng chỉ số 0-based
        N = n
        # Khởi tạo ma trận kề g, biểu thị trọng số cạnh ban đầu
        g = [[INF for _ in range(N)] for _ in range(N)]
        # Khởi tạo ma trận đường đi ngắn nhất dis, ban đầu giống g
        dis = [[INF for _ in range(N)] for _ in range(N)]
        # Khởi tạo ma trận pos, lưu đỉnh trung gian của đường đi ngắn nhất
        pos = [[-1 for _ in range(N)] for _ in range(N)]
    
        # Khởi tạo đường chéo chính bằng 0 (khoảng cách từ đỉnh đến chính nó)
        for i in range(N):
            g[i][i] = 0
            dis[i][i] = 0
    
        # Xây dựng ma trận kề từ các cạnh đầu vào (đồ thị vô hướng)
        for u, v, w in edges:
            # Chuyển chỉ số 1-based sang 0-based
            u -= 1
            v -= 1
            # Với đồ thị vô hướng, cạnh có hai chiều
            g[u][v] = min(g[u][v], w)
            g[v][u] = min(g[v][u], w)
            dis[u][v] = min(dis[u][v], w)
            dis[v][u] = min(dis[v][u], w)
    
        # Khởi tạo độ dài chu trình nhỏ nhất là vô cực
        min_cycle_len = INF
        # Khởi tạo đường đi chu trình nhỏ nhất
        min_cycle_path = []
    
        # Phần cốt lõi của thuật toán Floyd-Warshall
        # k đóng vai trò là đỉnh trung gian (chỉ số 0-based)
        for k in range(N):
            # Trước khi cập nhật dis[i][j], kiểm tra xem qua đỉnh k có tạo thành chu trình nhỏ hơn không
            # Chu trình gồm i -> k -> j -> ... -> i
            # dis[i][j] ở đây là đường đi ngắn nhất khi xét các đỉnh từ 0 đến k-1 làm đỉnh trung gian
            # Code C++ dùng thứ tự lặp i < k và j < i, ở đây cũng tuân theo logic đó (0-based)
            for i in range(k):  # 0 <= i < k
                for j in range(i):  # 0 <= j < i
                    # Kiểm tra i, k, j có tạo thành chu trình và kết nối qua dis[i][j] hay không
                    # Đảm bảo cạnh gốc g[i][k] và g[k][j] tồn tại (khác INF)
                    # và đường đi ngắn nhất từ i đến j là dis[i][j] tồn tại (khác INF)
                    if g[i][k] != INF and g[k][j] != INF and dis[i][j] != INF:
                        current_cycle_len = g[i][k] + g[k][j] + dis[i][j]
                        if current_cycle_len < min_cycle_len:
                            min_cycle_len = current_cycle_len
                            # Khôi phục đường đi
                            path = [0] * (N + 5)  # Mảng tạm lưu đường đi, độ dài đủ lớn
                            cnt = 0
                            # Thêm các đỉnh vào đường đi theo thứ tự i, k, j
                            path[cnt] = i
                            cnt += 1
                            path[cnt] = k
                            cnt += 1
                            path[cnt] = j
                            cnt += 1
                            # Lấy các đỉnh trung gian trên đường đi ngắn nhất từ j đến i (dùng dis và pos đã tính trước đó)
                            cnt = get_path(j, i, pos, path, cnt)
                            # Trích xuất các đỉnh đường đi thực tế (bỏ phần chưa dùng)
                            # Chuyển chỉ số 0-based sang 1-based
                            min_cycle_path = [node + 1 for node in path[:cnt]]
    
            # Cập nhật đường đi ngắn nhất theo Floyd-Warshall chuẩn
            for i in range(N):
                for j in range(N):
                    if (
                        dis[i][k] != INF
                        and dis[k][j] != INF
                        and dis[i][j] > dis[i][k] + dis[k][j]
                    ):
                        dis[i][j] = dis[i][k] + dis[k][j]
                        # Lưu đường đi ngắn nhất từ i đến j đi qua k
                        pos[i][j] = k
    
        return min_cycle_len, min_cycle_path
    
    
    # --- Điểm vào chương trình chính ---
    if __name__ == "__main__":
        # Đọc số đỉnh n và số cạnh m
        n, m = map(int, sys.stdin.readline().split())
    
        # Đọc thông tin các cạnh
        edges = []
        for _ in range(m):
            u, v, w = map(int, sys.stdin.readline().split())
            edges.append((u, v, w))
    
        # Tìm chu trình nhỏ nhất
        min_len, path = find_minimum_cycle_undirected(n, edges)
    
        # Xuất kết quả
        if min_len == INF:
            print("No solution.")
        else:
            # In các đỉnh trên đường đi (chỉ số 1-based), cách nhau bởi dấu cách
            print(" ".join(map(str, path)))
    ```

## Ví dụ 2

GDOI2018 Day2 Tuần tra

Cho một đồ thị vô hướng gồm $n$ đỉnh không có cạnh trọng số âm, yêu cầu thực hiện $q$ thao tác thuộc ba loại:

1.  Xóa một đỉnh trong đồ thị cùng các cạnh liên quan đến nó
2.  Khôi phục một đỉnh đã bị xóa cùng các cạnh liên quan đến nó
3.  Hỏi kích thước chu trình nhỏ nhất chứa đỉnh $x$

Với $50\%$ số test, có $n,q \le 100$

Với mỗi chu trình đơn chứa đỉnh $x$, đều tồn tại hai cạnh kề với $x$; xóa đi bất kỳ một trong hai cạnh đó, chu trình đơn sẽ trở thành đường đi đơn.

Khi đó duyệt qua tất cả các cạnh kề với $x$, mỗi lần xóa đi một cạnh, rồi chạy Dijkstra một lần.

Hoặc chạy trực tiếp Floyd tìm chu trình nhỏ nhất cho mỗi truy vấn, độ phức tạp $O(qn^3)$.

Với $100\%$ số test, có $n,q \le 400$.

Vẫn sử dụng thuật toán Floyd tìm chu trình nhỏ nhất.

Nếu không có thao tác xóa, việc xóa đỉnh được truy vấn sẽ tách chu trình đơn thành một đường đi đơn.

Tuy nhiên bước giải thứ hai được chuyển sang dùng Floyd để tính.

Do đó cần tính khoảng cách giữa hai đỉnh bất kỳ khi không đi qua đỉnh truy vấn $x$.

Làm thế nào để xử lý trực tuyến?

Ép thành ngoại tuyến (offline), dùng phương pháp ngoại tuyến để tránh thao tác xóa.

Sắp xếp các truy vấn theo thứ tự thời gian, xây dựng một Segment Tree trên các truy vấn này.

Thời gian tồn tại của mỗi đỉnh phủ toàn bộ các truy vấn ngoại trừ thời điểm truy vấn đỉnh đó; giả sử một đỉnh bị truy vấn $x$ lần, thì thời gian tồn tại của nó có thể xem như $x + 1$ đoạn, chèn vào Segment Tree.

Sau khi hoàn thành, duyệt toàn bộ Segment Tree; khi đi qua một nút thì lưu lại một bản sao lưu của mảng Floyd, rồi thêm tất cả các đỉnh đã chèn vào đoạn này, và khi rời khỏi nút thì dùng mảng sao lưu để khôi phục lại.

Độ phức tạp thời gian của cách làm này là $O(qn^2\log q)$.

Còn có một cách làm trực tuyến có độ phức tạp thời gian tốt hơn.

Khi truy vấn đỉnh $x$, lấy $x$ làm đỉnh xuất phát tìm đường đi ngắn nhất, dựng cây đường đi ngắn nhất, và lưu lại mỗi đỉnh thuộc cây con nào của $x$.

Khi đó chắc chắn tìm được một cạnh không thuộc cây, thỏa mãn hai đầu mút của cạnh này nằm ở hai cây con khác nhau của gốc, sao cho cạnh không thuộc cây này $+$ đường đi từ hai đầu mút về gốc chính là chu trình nhỏ nhất.

Chứng minh:

Rõ ràng chu trình nhỏ nhất chứa ít nhất một cạnh không thuộc cây có hai đầu mút nằm ở hai cây con khác nhau của gốc.

Giả sử cạnh này là $(u,v)$, khi đó đường đi từ $x$ đến $u$ trên cây đường đi ngắn nhất là đường đi ngắn nhất trong tất cả các đường đi từ $x$ đến $u$, đường đi từ $x$ đến $v$ cũng là đường đi ngắn nhất, do đó chu trình $x\to u\to v\to x$ chắc chắn không dài hơn chu trình nhỏ nhất.

Khi đó có thể duyệt qua tất cả các cạnh không thuộc cây để cập nhật đáp án.

Độ phức tạp mỗi truy vấn là độ phức tạp chạy một lần đường đi ngắn nhất đơn nguồn, tức là $O(n^2)$.

Tổng độ phức tạp thời gian là $O(qn^2)$.
