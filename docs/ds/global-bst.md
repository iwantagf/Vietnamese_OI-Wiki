## Giới thiệu

Kiến thức tiên quyết: [Heavy-Light Decomposition (HLD)](../graph/hld.md)

Do độ phức tạp thời gian của Heavy-Light Decomposition (HLD) là $O(n\log^2 n)$, trong khi LCT quen thuộc tuy có độ phức tạp thời gian là $O(n\log n)$ nhưng hằng số lại khá lớn, đôi khi còn chậm hơn cả HLD. Vậy có phương pháp nào vừa đạt $O(n\log n)$ vừa có hằng số tương đối nhỏ không? Lúc này, Cây nhị phân cân bằng toàn cục (Global Balanced Binary Tree) xuất hiện.

Cây nhị phân cân bằng toàn cục là một rừng các cây nhị phân, mỗi cây nhị phân quản lý một chuỗi nặng (heavy chain). Tuy nhiên, các cây nhị phân trong rừng này lại có liên kết với nhau, trong đó gốc của mỗi cây nhị phân nối tới nút cha của đỉnh đầu chuỗi nặng tương ứng, giống như trong LCT. Nhưng cây nhị phân cân bằng toàn cục là cây tĩnh; khác với LCT, hình dạng của cây không thay đổi sau khi dựng xong.

Cây nhị phân cân bằng toàn cục là một cấu trúc dữ liệu có thể xử lý các thao tác cập nhật/truy vấn trên đường đi (chuỗi) trên cây, có thể đạt được:

-   $O(\log n)$ cập nhật toàn bộ một đường đi.
-   $O(\log n)$ truy vấn toàn bộ một đường đi.
-   $O(\log n)$ tìm tổ tiên chung gần nhất (LCA), cập nhật cây con, truy vấn cây con, v.v., độ phức tạp của các thao tác này giống với Heavy-Light Decomposition.

## Tính chất chính

1.  Cây nhị phân cân bằng toàn cục được tạo thành từ nhiều cây nhị phân nối với nhau bằng các cạnh nhẹ; mỗi cây nhị phân quản lý một chuỗi nặng của cây ban đầu, và thứ tự duyệt trung thứ tự (in-order traversal) của nó chính là thứ tự độ sâu tăng dần nghiêm ngặt của chuỗi nặng đó. Mỗi nút chỉ xuất hiện trong đúng một cây nhị phân.
2.  Các cạnh được chia thành cạnh nặng và cạnh nhẹ. Cạnh nặng là cạnh nằm bên trong cây nhị phân; khi quản lý, ta làm như cây nhị phân thông thường, lưu con trái, con phải và nút cha. Cạnh nhẹ hướng từ nút gốc của một cây nhị phân tới nút cha của đỉnh đầu chuỗi nặng tương ứng. Khi quản lý cạnh nhẹ, ta áp dụng nguyên tắc "nhận cha không nhận con", tức là chỉ có thể đi từ nút con lên nút cha, không thể đi ngược lại. Lưu ý rằng các cạnh trong cây nhị phân cân bằng toàn cục không tương ứng trực tiếp với các cạnh trong cây ban đầu.
3.  Tính cả cạnh nặng và cạnh nhẹ, chiều cao của cây nhị phân cân bằng toàn cục ở mức $O(\log n)$. Đây là tính chất đảm bảo độ phức tạp thời gian của cây nhị phân cân bằng toàn cục.

Dưới đây là một ví dụ về dựng cây nhị phân cân bằng toàn cục. Hình đầu tiên là cây ban đầu, lấy nút 1 làm gốc. Nét liền là cạnh nặng.

![global-bst-1](images/global-bst-1.svg)

Hình thứ hai là cây nhị phân cân bằng toàn cục sau khi dựng, trong đó nét đứt là cạnh nhẹ, nét liền là cạnh nặng, mỗi cây nhị phân được biểu diễn bằng vòng tròn màu đỏ.

![global-bst-2](images/global-bst-2.svg)

## Dựng cây

Trước hết, giống như Heavy-Light Decomposition thông thường, dùng một lần DFS để tìm con nặng của mỗi nút. Sau đó bắt đầu từ gốc, tìm chuỗi nặng chứa nút gốc, đệ quy dựng cây cho các con nhẹ của từng nút trên chuỗi và nối cạnh nhẹ. Tiếp theo, dựng một cây nhị phân cho các nút trên chuỗi nặng: trước tiên lưu các nút trên chuỗi vào một mảng, tính tổng kích thước cây con của các con nhẹ của mỗi nút cộng thêm một (tức phần size do chính nút đó đóng góp). Lấy giá trị này làm trọng số để tìm trung điểm có trọng số của chuỗi nặng làm gốc của cây nhị phân, rồi đệ quy dựng cây cho hai bên và nối cạnh nặng.

Mã nguồn như sau:

???+ note "Cài đặt"
    ```cpp
    std::vector<int> G[N];
    int n, fa[N], son[N], sz[N];
    
    void dfsS(int u) {
      sz[u] = 1;
      for (int v : G[u]) {
        dfsS(v);
        sz[u] += sz[v];
        if (sz[v] > sz[son[u]]) son[u] = v;
      }
    }
    
    int b[N], bs[N], l[N], r[N], f[N], ss[N];
    
    // Dựng cây nhị phân cho các điểm trong [bl, br) của mảng b, trả về gốc cây nhị
    // phân
    int cbuild(int bl, int br) {
      int x = bl, y = br;
      while (y - x > 1) {
        int mid = (x + y) >> 1;
        if (2 * (bs[mid] - bs[bl]) <= bs[br] - bs[bl])
          x = mid;
        else
          y = mid;
      }
      // Tìm kiếm nhị phân để tìm trung điểm theo trọng số bs
      y = b[x];
      ss[y] = br - bl;  // ss: kích thước cây con nặng trong cây nhị phân
      if (bl < x) {
        l[y] = cbuild(bl, x);
        f[l[y]] = y;
      }
      if (x + 1 < br) {
        r[y] = cbuild(x + 1, br);
        f[r[y]] = y;
      }
      return y;
    }
    
    int build(int x) {
      int y = x;
      do
        for (int v : G[y])
          if (v != son[y])
            f[build(v)] = y;  // Đệ quy dựng cây và nối cạnh nhẹ, lưu ý phải nối từ
                              // gốc cây nhị phân, không phải từ con
      while (y = son[y]);
      y = 0;
      do {
        b[y++] = x;  // Lưu các điểm trong chuỗi nặng
        bs[y] = bs[y - 1] + sz[x] -
                sz[son[x]];  // bs: tổng size con nhẹ + 1, tính mảng cộng dồn
      } while (x = son[x]);
      return cbuild(0, y);
    }
    ```

Từ mã nguồn có thể thấy độ phức tạp thời gian của việc dựng cây là $O(n\log n)$. Tiếp theo ta có thể chứng minh chiều cao cây là $O(\log n)$: xét việc nhảy từ một nút bất kỳ lên cha cho tới gốc. Nhảy qua cạnh nhẹ tương đương với việc nhảy sang một chuỗi nặng khác trong cây ban đầu; theo tính chất của Heavy-Light Decomposition, số lần nhảy cạnh nhẹ tối đa là $O(\log n)$. Vì khi dựng cây nhị phân, nút gốc được chọn là trung điểm có trọng số tính cả các con nhẹ, nên mỗi lần nhảy qua một cạnh nặng thì kích thước tính cả con nhẹ ít nhất tăng gấp đôi, do đó số lần nhảy cạnh nặng tối đa cũng là $O(\log n)$. Tổng thể chiều cao cây là $O(\log n)$.

## Truy vấn

Phương pháp cập nhật và truy vấn trên đường đi tương đối đơn giản: chỉ cần xuất phát từ nút cần thao tác, nhảy liên tục lên đến nút gốc. Thao tác trên tất cả các nút có độ sâu nhỏ hơn nút đang xét trên cùng chuỗi nặng về bản chất tương đương với việc thao tác trên tất cả các nút nằm bên trái nút mục tiêu trong cây nhị phân của chuỗi nặng đó. Các thao tác này có thể phân rã thành một loạt thao tác trên cây con, tương tự cách quản lý cây nhị phân thông thường: cần lưu tổng cây con và gắn nhãn cây con; ở đây ta dùng kỹ thuật gắn nhãn vĩnh viễn (permanent lazy tag). Cũng có thể dùng `pushdown` để đẩy nhãn và `pushup` để cập nhật tổng cây con, tuy nhiên cách này có thể tương đối phức tạp, vì thông thường cây nhị phân xử lý từ trên xuống dưới, còn ở đây cần xác định đường nhảy trước rồi mới `pushdown` từ trên xuống dưới, có thể dẫn đến hằng số lớn.

Mã nguồn như sau:

???+ note "Cài đặt"
    ```cpp
    // a: nhãn cộng trên cây con
    // s: tổng cây con (chưa tính nhãn cộng)
    int a[N], s[N];
    
    void add(int x) {
      bool t = true;
      int z = 0;
      while (x) {
        s[x] += z;
        if (t) {
          a[x]++;
          if (r[x]) a[r[x]]--;
          z += 1 + ss[l[x]];
          s[x] -= ss[r[x]];
        }
        t = (x != l[f[x]]);
        if (t && x != r[f[x]]) z = 0;  // Nhảy qua cạnh nhẹ thì phải xóa z về 0
        x = f[x];
      }
    }
    
    int query(int x) {
      int ret = 0;
      bool t = true;
      int z = 0;
      while (x) {
        if (t) {
          ret += s[x] - s[r[x]];
          ret -= 1ll * ss[r[x]] * a[r[x]];
          z += 1 + ss[l[x]];
        }
        ret += 1ll * z * a[x];
        t = (x != l[f[x]]);
        if (t && x != r[f[x]]) z = 0;  // Nhảy qua cạnh nhẹ thì phải xóa z về 0
        x = f[x];
      }
      return ret;
    }
    ```

Ngoài ra, đối với thao tác trên cây con, tức là phải xét cả các con nhẹ, ta cần quản lý thêm một tổng cây con và nhãn cây con bao gồm cả các con nhẹ; bạn có thể làm bài "[P3384 【Mẫu】Heavy-Light Decomposition](https://www.luogu.com.cn/problem/P3384)" để luyện tập.

## Bài tập ví dụ

??? note "[P4751 【Mẫu】"Dynamic DP" & Phân rã cây động (Bản nâng cao)](https://www.luogu.com.cn/problem/P4751)"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    constexpr int MAXN = 1000000;
    constexpr int MAXM = 3000000;
    constexpr int INF = 0x3FFFFFFF;
    using namespace std;
    
    struct edge {
      int to;
      edge *nxt;
    } edges[MAXN * 2 + 5];
    
    edge *ncnt = &edges[0], *Adj[MAXN + 5];
    int n, m;
    
    struct Matrix {
      int M[2][2];
    
      Matrix operator*(const Matrix &B) const {
        static Matrix ret;
        for (int i = 0; i < 2; i++)
          for (int j = 0; j < 2; j++) {
            ret.M[i][j] = -INF;
            for (int k = 0; k < 2; k++)
              ret.M[i][j] = max(ret.M[i][j], M[i][k] + B.M[k][j]);
          }
        return ret;
      }
    } matr1[MAXN + 5], matr2[MAXN + 5];  // Mỗi điểm quản lý hai ma trận
    
    int root;
    int w[MAXN + 5], dep[MAXN + 5], son[MAXN + 5], siz[MAXN + 5], lsiz[MAXN + 5];
    int g[MAXN + 5][2], f[MAXN + 5][2], trfa[MAXN + 5], bstch[MAXN + 5][2];
    int stk[MAXN + 5], tp;
    bool vis[MAXN + 5];
    
    void AddEdge(int u, int v) {
      edge *p = ++ncnt;
      p->to = v;
      p->nxt = Adj[u];
      Adj[u] = p;
    
      edge *q = ++ncnt;
      q->to = u;
      q->nxt = Adj[v];
      Adj[v] = q;
    }
    
    void DFS(int u, int fa) {
      siz[u] = 1;
      for (edge *p = Adj[u]; p != NULL; p = p->nxt) {
        int v = p->to;
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        DFS(v, u);
        siz[u] += siz[v];
        if (!son[u] || siz[son[u]] < siz[v]) son[u] = v;
      }
      lsiz[u] = siz[u] - siz[son[u]];  // Tổng siz con nhẹ + 1
    }
    
    void DFS2(int u, int fa) {
      f[u][1] = w[u], f[u][0] = 0;
      g[u][1] = w[u], g[u][0] = 0;
      if (son[u]) {
        DFS2(son[u], u);
        f[u][0] += max(f[son[u]][0], f[son[u]][1]);
        f[u][1] += f[son[u]][0];
      }
      for (edge *p = Adj[u]; p != NULL; p = p->nxt) {
        int v = p->to;
        if (v == fa || v == son[u]) continue;
        DFS2(v, u);
        f[u][0] += max(f[v][0], f[v][1]);  // f[][] là mảng DP thông thường
        f[u][1] += f[v][0];
        g[u][0] += max(f[v][0], f[v][1]);  // Mảng g[][] chỉ thống kê thông tin của
                                           // chính nó và các con nhẹ
        g[u][1] += f[v][0];
      }
    }
    
    void PushUp(int u) {
      matr2[u] = matr1[u];  // matr1 là thông tin của riêng điểm cộng với các con
                            // nhẹ, matr2 là thông tin đoạn
      if (bstch[u][0]) matr2[u] = matr2[bstch[u][0]] * matr2[u];
      // Lưu ý hướng chuyển trạng thái, nhưng nếu định nghĩa nhân ma trận khác đi
      // thì hướng cũng có thể khác
      if (bstch[u][1]) matr2[u] = matr2[u] * matr2[bstch[u][1]];
    }
    
    int getmx2(int u) { return max(matr2[u].M[0][0], matr2[u].M[0][1]); }
    
    int getmx1(int u) { return max(getmx2(u), matr2[u].M[1][0]); }
    
    int SBuild(int l, int r) {
      if (l > r) return 0;
      int tot = 0;
      for (int i = l; i <= r; i++) tot += lsiz[stk[i]];
      for (int i = l, sumn = lsiz[stk[l]]; i <= r; i++, sumn += lsiz[stk[i]])
        if (sumn * 2 >= tot)  // Đã là trọng tâm
        {
          int lch = SBuild(l, i - 1), rch = SBuild(i + 1, r);
          bstch[stk[i]][0] = lch;
          bstch[stk[i]][1] = rch;
          trfa[lch] = trfa[rch] = stk[i];
          PushUp(stk[i]);  // Tổng hợp thông tin của đoạn lên trên
          return stk[i];
        }
      return 0;
    }
    
    int Build(int u) {
      for (int pos = u; pos; pos = son[pos]) vis[pos] = true;
      for (int pos = u; pos; pos = son[pos])
        for (edge *p = Adj[pos]; p != NULL; p = p->nxt)
          if (!vis[p->to])  // Là con nhẹ
          {
            int v = p->to, ret = Build(v);
            trfa[ret] = pos;  // Nối treefa[] của con nhẹ lên
          }
      tp = 0;
      for (int pos = u; pos; pos = son[pos])
        stk[++tp] = pos;  // Lấy các điểm trên chuỗi nặng ra
      int ret = SBuild(
          1, tp);  // Gọi SBuild riêng cho chuỗi nặng (đoán là Special Build?)
      return ret;  // Trả về gốc cây nhị phân của chuỗi nặng hiện tại
    }
    
    void Modify(int u, int val) {
      matr1[u].M[1][0] += val - w[u];
      w[u] = val;
      for (int pos = u; pos; pos = trfa[pos])
        if (trfa[pos] && bstch[trfa[pos]][0] != pos && bstch[trfa[pos]][1] != pos) {
          matr1[trfa[pos]].M[0][0] -= getmx1(pos);
          matr1[trfa[pos]].M[0][1] = matr1[trfa[pos]].M[0][0];
          matr1[trfa[pos]].M[1][0] -= getmx2(pos);
          PushUp(pos);
          matr1[trfa[pos]].M[0][0] += getmx1(pos);
          matr1[trfa[pos]].M[0][1] = matr1[trfa[pos]].M[0][0];
          matr1[trfa[pos]].M[1][0] += getmx2(pos);
        } else
          PushUp(pos);
    }
    
    int read() {
      int ret = 0, f = 1;
      char c = 0;
      while (c < '0' || c > '9') {
        c = getchar();
        if (c == '-') f = -f;
      }
      ret = 10 * ret + c - '0';
      while (true) {
        c = getchar();
        if (c < '0' || c > '9') break;
        ret = 10 * ret + c - '0';
      }
      return ret * f;
    }
    
    void print(int x) {
      if (x == 0) return;
      print(x / 10);
      putchar(x % 10 + '0');
    }
    
    int main() {
      scanf("%d %d", &n, &m);
      for (int i = 1; i <= n; i++) w[i] = read();
      int u, v;
      for (int i = 1; i < n; i++) {
        u = read(), v = read();
        AddEdge(u, v);
      }
      DFS(1, -1);
      // Tìm con nặng
      DFS2(1, -1);
      // Tính giá trị DP ban đầu; cũng có thể tính trong Build(), nhưng viết thế này
      // sẽ đồng nhất với cách viết của HLD
      for (int i = 1; i <= n; i++) {
        matr1[i].M[0][0] = matr1[i].M[0][1] = g[i][0];
        matr1[i].M[1][0] = g[i][1], matr1[i].M[1][1] = -INF;  // Khởi tạo ma trận
      }
      root = Build(1);  // root chính là trọng tâm của chuỗi nặng chứa nút gốc
      int lastans = 0;
      for (int i = 1; i <= m; i++) {
        u = read(), v = read();
        u ^= lastans;  // Bắt buộc xử lý trực tuyến (online)
        Modify(u, v);
        lastans = getmx1(root);  // Lấy trực tiếp kết quả
        if (lastans == 0)
          putchar('0');
        else
          print(lastans);
        putchar('\n');
      }
      return 0;
    }
    ```

## Tham khảo

[P4211 \[LNOI2014\] LCA | 全局平衡二叉树](https://www.luogu.com.cn/blog/nederland/globalbst)
