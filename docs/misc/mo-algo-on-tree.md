author: StudyingFather, Backl1ght, countercurrent-time, Ir1d, greyqz, MicDZ, ouuan, Linky, yinqf

## Mo's Algorithm trên cây theo thứ tự ngoặc

Mo's Algorithm thông thường chỉ có thể xử lý các bài toán tuyến tính trên mảng, nên ta cần ép cây thành một dãy tuyến tính.

Ta có thể chạy thứ tự ngoặc (Euler Tour) của cây, chia khối (block) trên dãy thứ tự ngoặc đó, rồi chạy Mo's Algorithm trên dãy thứ tự ngoặc.

Cụ thể thực hiện như thế nào?

### Quá trình

Ta dùng DFS để duy trì dãy thứ tự ngoặc của cây (khi bước vào đỉnh $x$ thì thêm $x$ vào dãy, khi rời khỏi đỉnh $x$ lại thêm $x$ vào dãy một lần nữa; tổng độ dài của dãy là $2N$).

Gọi $st_x$ là thời điểm bước vào $x$, và $ed_x$ là thời điểm rời khỏi $x$.

Theo tính chất của dãy thứ tự ngoặc, đối với đường đi trên cây $u \to v$ (giả sử $st_u \le st_v$):

-   Nếu $\text{LCA}(u, v) = u$, các đỉnh nằm trên đường đi xuất hiện đúng 1 lần trong đoạn $[st_u, st_v]$; các đỉnh không nằm trên đường đi xuất hiện 0 hoặc 2 lần.
-   Nếu $\text{LCA}(u, v) \neq u$, các đỉnh nằm trên đường đi ngoại trừ $\text{LCA}(u, v)$ xuất hiện đúng 1 lần trong đoạn $[ed_u, st_v]$; các đỉnh không nằm trên đường đi xuất hiện 0 hoặc 2 lần. Lưu ý cần xét riêng $\text{LCA}(u, v)$, vì số lần xuất hiện của nó trong đoạn là 0.

Do đó, khi xử lý bằng Mo's Algorithm, bất kể đỉnh được đẩy vào hay lấy ra khỏi ngăn xếp DFS, nó đều làm thay đổi số lần xuất hiện của mình trong đoạn hiện tại. Ta chỉ cần duy trì số lần xuất hiện của mỗi đỉnh $x$: các đỉnh có số lần xuất hiện là 0 hoặc 2 thì không thuộc tập hợp đường đi đang duy trì, còn đỉnh có số lần xuất hiện là 1 thì thuộc tập hợp đường đi đang duy trì. Vì vậy, khi các con trỏ Mo's Algorithm dừng ở $[st_u, st_v]$ (hoặc $[ed_u, st_v]$), tập hợp đỉnh đang duy trì gần như chính là tập hợp các đỉnh trên đường đi $u \to v$.

Trong cài đặt thực tế, ta có thể duy trì số lần xuất hiện của mỗi đỉnh $x$ theo modulo 2, giá trị này cho biết đỉnh $x$ có đang xuất hiện hay không. Khi di chuyển con trỏ, dù là thao tác thêm vào hay xóa đi thì việc cập nhật đều tương đương với việc đảo trạng thái xuất hiện của đỉnh $x$.

Lưu ý khi xử lý truy vấn có $\text{LCA} \neq u$, sau khi các con trỏ Mo's Algorithm đã di chuyển đến đúng vị trí, ta cần tạm thời thêm $\text{LCA}(u, v)$ vào tập hợp một cách thủ công (đảo trạng thái), tính và ghi nhận đáp án của truy vấn đó, rồi sau đó loại $\text{LCA}(u, v)$ ra khỏi tập hợp (đảo trạng thái một lần nữa), nhằm đảm bảo không làm ảnh hưởng đến các bước di chuyển con trỏ tiếp theo.

### Bài tập ví dụ

???+ note "Bài tập ví dụ [「WC2013」Công viên Kẹo (Candy Park)](https://uoj.ac/problem/58)"
    Đề bài: Cho một cây, đỉnh thứ $i$ trên cây có màu $c_i$. Mỗi lần truy vấn một đường đi $u_i, v_i$, hãy tính giá trị trên đường đi này:
    
    $\sum_{c}val_c\sum_{i=1}^{cnt_c}w_i$
    
    Trong đó: $val$ biểu thị giá trị của màu đó, $cnt$ biểu thị số lần màu đó xuất hiện, $w$ biểu thị giá trị khi màu đó xuất hiện lần thứ $i$.

#### Quá trình

Trước tiên chuyển cây thành dãy, sau đó mỗi lần thêm một đỉnh, đóng góp của đỉnh này vào đáp án có thể tính được trong thời gian $O(1)$, tức là $val_c\times w_{cnt_c+1}$.

Nhận thấy rằng cách duyệt này cũng sẽ quét qua cây con của điểm xuất phát, tạo ra các đóng góp dư thừa. Vậy phải làm sao?

Bởi vì trong quá trình quét, các đỉnh nằm trong cây con của điểm xuất phát chắc chắn sẽ bị quét đúng 2 lần, nên tổng đóng góp bằng 0.

Vì vậy có thể tạo một mảng $vis$, mỗi lần quét đến đỉnh $x$ thì thực hiện phép XOR $vis_x$ với 1.

Nếu $vis_x=0$, đóng góp của đỉnh này sẽ không được tính (bị trừ đi khi rời khỏi).

Do đó ta có thể dùng Mo's Algorithm trên cây để giải.

Nếu có thao tác chỉnh sửa (cập nhật), chỉ cần thêm chiều thời gian vào, biến thành Mo's Algorithm trên cây có cập nhật.

Cuối cùng, vì trong đoạn đang xét có thể không chứa LCA, đối với trường hợp thiếu LCA ta chỉ cần cộng bù phần đóng góp còn thiếu vào là hoàn tất.

#### Cài đặt

??? note "Code tham khảo"
    ```cpp
    #include <algorithm>
    #include <cmath>
    #include <cstdio>
    using namespace std;
    
    constexpr int MAXN = 200010;
    
    int f[MAXN], g[MAXN], id[MAXN], head[MAXN], cnt, last[MAXN], dep[MAXN],
        fa[MAXN][22], v[MAXN], w[MAXN];
    int block, index, n, m, q;
    int pos[MAXN], col[MAXN], app[MAXN];
    bool vis[MAXN];
    long long ans[MAXN], cur;
    
    struct edge {
      int to, nxt;
    } e[MAXN];
    
    int cnt1 = 0, cnt2 = 0;  // Dấu thời gian
    
    struct query {
      int l, r, t, id;
    
      bool operator<(const query &b) const {
        return (pos[l] < pos[b.l]) || (pos[l] == pos[b.l] && pos[r] < pos[b.r]) ||
               (pos[l] == pos[b.l] && pos[r] == pos[b.r] && t < b.t);
      }
    } a[MAXN], b[MAXN];
    
    void addedge(int x, int y) {
      e[++cnt] = edge{y, head[x]};
      head[x] = cnt;
    }
    
    void dfs(int x) {
      id[f[x] = ++index] = x;
      for (int i = head[x]; i; i = e[i].nxt) {
        if (e[i].to != fa[x][0]) {
          fa[e[i].to][0] = x;
          dep[e[i].to] = dep[x] + 1;
          dfs(e[i].to);
        }
      }
      id[g[x] = ++index] = x;  // Thứ tự ngoặc
    }
    
    int lca(int x, int y) {
      if (dep[x] < dep[y]) swap(x, y);
      if (dep[x] != dep[y]) {  // Nhảy lên cùng độ cao
        int dis = dep[x] - dep[y];
        for (int i = 20; i >= 0; i--)
          if (dis >= (1 << i)) dis -= 1 << i, x = fa[x][i];
      }
      if (x == y) return x;
      for (int i = 20; i >= 0; i--) {
        if (fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
      }
      return fa[x][0];
    }
    
    void add(int x) {
      if (vis[x])
        cur -= (long long)v[col[x]] * w[app[col[x]]--];
      else
        cur += (long long)v[col[x]] * w[++app[col[x]]];
      vis[x] ^= 1;
    }
    
    // Di chuyển trên chiều thời gian
    void modify(int x, int t) {
      if (vis[x]) {
        add(x);
        col[x] = t;
        add(x);
      } else
        col[x] = t;
    }
    
    int main() {
      scanf("%d%d%d", &n, &m, &q);
      for (int i = 1; i <= m; i++) scanf("%d", &v[i]);
      for (int i = 1; i <= n; i++) scanf("%d", &w[i]);
      for (int i = 1; i < n; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        addedge(x, y);
        addedge(y, x);
      }
      for (int i = 1; i <= n; i++) {
        scanf("%d", &last[i]);
        col[i] = last[i];
      }
      dfs(1);
      for (int j = 1; j <= 20; j++)
        for (int i = 1; i <= n; i++)
          fa[i][j] = fa[fa[i][j - 1]][j - 1];  // Tiền xử lý tổ tiên
      int block = pow(index, 2.0 / 3);
      for (int i = 1; i <= index; i++) {
        pos[i] = (i - 1) / block;
      }
      while (q--) {
        int opt, x, y;
        scanf("%d%d%d", &opt, &x, &y);
        if (opt == 0) {
          b[++cnt2].l = x;
          b[cnt2].r = last[x];
          last[x] = b[cnt2].t = y;
        } else {
          if (f[x] > f[y]) swap(x, y);
          a[++cnt1] = query{lca(x, y) == x ? f[x] : g[x], f[y], cnt2, cnt1};
        }
      }
      sort(a + 1, a + cnt1 + 1);
      int L, R, T;  // Tọa độ các con trỏ
      L = R = 0;
      T = 1;
      for (int i = 1; i <= cnt1; i++) {
        while (T <= a[i].t) {
          modify(b[T].l, b[T].t);
          T++;
        }
        while (T > a[i].t) {
          modify(b[T].l, b[T].r);
          T--;
        }
        while (L > a[i].l) {
          L--;
          add(id[L]);
        }
        while (L < a[i].l) {
          add(id[L]);
          L++;
        }
        while (R > a[i].r) {
          add(id[R]);
          R--;
        }
        while (R < a[i].r) {
          R++;
          add(id[R]);
        }
        int x = id[L], y = id[R];
        int llca = lca(x, y);
        if (x != llca && y != llca) {
          add(llca);
          ans[a[i].id] = cur;
          add(llca);
        } else
          ans[a[i].id] = cur;
      }
      for (int i = 1; i <= cnt1; i++) {
        printf("%lld\n", ans[i]);
      }
      return 0;
    }
    ```

## Mo's Algorithm trên cây thực thụ

Cách làm Mo's Algorithm trên cây ở trên chỉ là biến cây thành dãy tuyến tính, phần dưới đây mới thực sự là Mo's Algorithm trực tiếp trên cây.

Do các bài toán liên quan đến Mo's Algorithm đều mang tính khuôn mẫu, nên phần cài đặt sẽ không giải thích quá nhiều.

### Sắp xếp các truy vấn

Trước tiên, ta biết Mo's Algorithm dựa trên kỹ thuật chia khối, vì vậy ta cần tìm một phương pháp chia khối trên cây để đảm bảo độ phức tạp thời gian.

Các điều kiện cần thỏa mãn:

-   Khoảng cách giữa các đỉnh thuộc cùng một khối không vượt quá kích thước khối cho trước
-   Số lượng đỉnh trong mỗi khối không được quá nhiều cũng không được quá ít
-   Mỗi đỉnh đều phải thuộc về một khối
-   Khoảng cách giữa các khối có chỉ số liền kề nhau không được quá lớn

Sau khi hiểu các điều kiện này, ta xét bài toán [「SCOI2005」Liên bang Hoàng gia (Royal Federation)](https://loj.ac/problem/2152).

Trên cơ sở bài toán này, ta chỉ cần đảm bảo thêm điều kiện cuối cùng là có thể giải quyết được bài toán chia khối trên cây.

??? note "Ý tưởng"
    Gọi `lim` là kích thước khối mong muốn. Trước tiên, thực hiện DFS trên toàn bộ cây; khi kích thước một phần cây con lớn hơn `lim`, ta gom chúng thành một khối. Dễ thấy với gốc cây có thể còn sót lại một số đỉnh, khi đó ta gom toàn bộ các đỉnh còn lại này vào khối cuối cùng.

Cách làm: Dùng ngăn xếp (stack) để duy trì các đỉnh con được thăm từ đỉnh cha hiện tại. Khi số phần tử từ đỉnh ngăn xếp đến vị trí trước khi duyệt cây con vượt quá kích thước khối mong muốn, ta lấy phần tử đó ra khỏi ngăn xếp để tạo thành một khối; phần còn lại ở cuối cùng tạo thành một khối riêng.

Cách sắp xếp cuối cùng: Nếu dấu thời gian của chiều thứ nhất lớn hơn chiều thứ hai thì hoán đổi chúng, sau đó sắp xếp theo khóa thứ nhất là chỉ số khối chứa đỉnh ở chiều thứ nhất, và khóa thứ hai là dấu thời gian của chiều thứ hai.

### Di chuyển con trỏ

#### Quá trình

Dễ nghĩ đến việc ta có thể đánh dấu các đỉnh đã được tính vào đáp án, cho con trỏ di chuyển thẳng tới đích, đồng thời đảo trạng thái các đỉnh trên đường đi.

Tuy nhiên, cách này có một vấn đề: nếu ban đầu hai con trỏ cùng nằm ở đỉnh `x` (hiển nhiên `x` đang được đánh dấu), khi hai con trỏ cùng di chuyển về phía một đỉnh con (và nhiều trường hợp khác), đáng lẽ `x` không nên bị hủy đánh dấu hoặc ngược lại, nhưng thực tế hai con trỏ đã cùng tác động lên `x` một lần nên tự triệt tiêu lẫn nhau.

Làm thế nào để giải quyết?

Có một tính chất rất hiển nhiên: những đỉnh bị sai lệch như vậy chắc chắn là các LCA, vì chỉ tại LCA mới có khả năng bị hủy lặp lại dẫn đến sai trạng thái.

Vì vậy mỗi lần di chuyển ta không đánh dấu LCA, đến khi cần tính đáp án cho truy vấn mới đánh dấu LCA, sau đó lại hủy đánh dấu ngay.

#### Cài đặt

```cpp
// Đảo trạng thái tất cả các đỉnh trên đường đi trừ LCA
void move(int x, int y) {
  if (dp[x] < dp[y]) swap(x, y);
  while (dp[x] > dp[y]) update(x), x = fa[x];
  while (x != y) update(x), update(y), x = fa[x], y = fa[y];
  // x!=y đảm bảo LCA không bị đảo trạng thái
}
```

Để tìm LCA, ta có thể dùng Heavy-Light Decomposition (HLD), khi đó ta có thể gộp bước chia khối vào trong lần DFS thứ nhất của HLD, còn dấu thời gian có thể lấy trực tiếp từ thứ tự DFS của lần DFS thứ hai.

```cpp
int bl[100002], bls = 0;  // Khối chứa đỉnh, số lượng khối
unsigned step;            // Kích thước khối
int fa[100002], dp[100002], hs[100002] = {0}, sz[100002] = {0};
// Đỉnh cha, độ sâu, con nặng (heavy child), kích thước cây con
stack<int> sta;

void dfs1(int x) {
  sz[x] = 1;
  unsigned ss = sta.size();
  for (int i = head[x]; i; i = nxt[i])
    if (ver[i] != fa[x]) {
      fa[ver[i]] = x;
      dp[ver[i]] = dp[x] + 1;
      dfs1(ver[i]);
      sz[x] += sz[ver[i]];
      if (sz[ver[i]] > sz[hs[x]]) hs[x] = ver[i];
      if (sta.size() - ss >= step) {
        bls++;
        while (sta.size() != ss) bl[sta.top()] = bls, sta.pop();
      }
    }
  sta.push(x);
}

// main
if (!sta.empty()) {
  bls++;  // Dòng này có thể viết hoặc không
  while (!sta.empty()) bl[sta.top()] = bls, sta.pop();
}
```

### Độ phức tạp thời gian

Điểm mấu chốt nằm ở đây, liên quan đến việc chọn kích thước khối.

Đặt kích thước khối là $unit$:

-   Đối với con trỏ `x`, do khoảng cách giữa các đỉnh trong mỗi khối vào khoảng $unit$, trong mỗi khối con trỏ `x` di chuyển $unit^2$ lần ($unit\times dis_{\max}$), tổng cộng $n\times unit$ lần ($unit^2 \times (\frac{n}{unit})$);
-   Đối với con trỏ `y`, trong mỗi khối di chuyển tối đa $O(n)$ lần, tổng cộng $\frac{n^2}{unit}$ lần ($n \times (\frac{n}{unit})$).

Cộng lại sẽ đạt giá trị nhỏ nhất vào khoảng căn bậc hai (do kích thước khối trong Mo's Algorithm trên cây không cố định nên không nhất thiết phải lấy chính xác tuyệt đối).

### Bài tập ví dụ 「WC2013」Công viên Kẹo (Candy Park)

Do có thêm chiều thời gian, kích thước khối chọn khoảng $n^{0.6}$ là phù hợp.

??? note "Code tham khảo"
    ```cpp
    #include <algorithm>
    #include <cmath>
    #include <cstdio>
    #include <stack>
    using namespace std;
    
    int gi() {
      int x, c, op = 1;
      while (c = getchar(), c < '0' || c > '9')
        if (c == '-') op = -op;
      x = c ^ 48;
      while (c = getchar(), c >= '0' && c <= '9')
        x = (x << 3) + (x << 1) + (c ^ 48);
      return x * op;
    }
    
    int head[100002], nxt[200004], ver[200004], tot = 0;
    
    void add(int x, int y) {
      ver[++tot] = y, nxt[tot] = head[x], head[x] = tot;
      ver[++tot] = x, nxt[tot] = head[y], head[y] = tot;
    }
    
    int bl[100002], bls = 0;
    unsigned step;
    int fa[100002], dp[100002], hs[100002] = {0}, sz[100002] = {0}, top[100002],
                                id[100002];
    stack<int> sta;
    
    void dfs1(int x) {
      sz[x] = 1;
      unsigned ss = sta.size();
      for (int i = head[x]; i; i = nxt[i])
        if (ver[i] != fa[x]) {
          fa[ver[i]] = x, dp[ver[i]] = dp[x] + 1;
          dfs1(ver[i]);
          sz[x] += sz[ver[i]];
          if (sz[ver[i]] > sz[hs[x]]) hs[x] = ver[i];
          if (sta.size() - ss >= step) {
            bls++;
            while (sta.size() != ss) bl[sta.top()] = bls, sta.pop();
          }
        }
      sta.push(x);
    }
    
    int cnt = 0;
    
    void dfs2(int x, int hf) {
      top[x] = hf, id[x] = ++cnt;
      if (!hs[x]) return;
      dfs2(hs[x], hf);
      for (int i = head[x]; i; i = nxt[i])
        if (ver[i] != fa[x] && ver[i] != hs[x]) dfs2(ver[i], ver[i]);
    }
    
    int lca(int x, int y) {
      while (top[x] != top[y]) {
        if (dp[top[x]] < dp[top[y]]) swap(x, y);
        x = fa[top[x]];
      }
      return dp[x] < dp[y] ? x : y;
    }
    
    struct qu {
      int x, y, t, id;
    
      bool operator<(const qu a) const {
        return bl[x] == bl[a.x] ? (bl[y] == bl[a.y] ? t < a.t : bl[y] < bl[a.y])
                                : bl[x] < bl[a.x];
      }
    } q[100001];
    
    int qs = 0;
    
    struct ch {
      int x, y, b;
    } upd[100001];
    
    int ups = 0;
    long long ans[100001];
    int b[100001] = {0};
    int a[100001];
    long long w[100001];
    long long v[100001];
    long long now = 0;
    bool vis[100001] = {false};
    
    void back(int t) {
      if (vis[upd[t].x]) {
        now -= w[b[upd[t].y]--] * v[upd[t].y];
        now += w[++b[upd[t].b]] * v[upd[t].b];
      }
      a[upd[t].x] = upd[t].b;
    }
    
    void change(int t) {
      if (vis[upd[t].x]) {
        now -= w[b[upd[t].b]--] * v[upd[t].b];
        now += w[++b[upd[t].y]] * v[upd[t].y];
      }
      a[upd[t].x] = upd[t].y;
    }
    
    void update(int x) {
      if (vis[x])
        now -= w[b[a[x]]--] * v[a[x]];
      else
        now += w[++b[a[x]]] * v[a[x]];
      vis[x] ^= 1;
    }
    
    void move(int x, int y) {
      if (dp[x] < dp[y]) swap(x, y);
      while (dp[x] > dp[y]) update(x), x = fa[x];
      while (x != y) update(x), update(y), x = fa[x], y = fa[y];
    }
    
    int main() {
      int n = gi(), m = gi(), k = gi();
      step = (int)pow(n, 0.6);
      for (int i = 1; i <= m; i++) v[i] = gi();
      for (int i = 1; i <= n; i++) w[i] = gi();
      for (int i = 1; i < n; i++) add(gi(), gi());
      for (int i = 1; i <= n; i++) a[i] = gi();
      for (int i = 1; i <= k; i++)
        if (gi())
          q[++qs].x = gi(), q[qs].y = gi(), q[qs].t = ups, q[qs].id = qs;
        else
          upd[++ups].x = gi(), upd[ups].y = gi();
      for (int i = 1; i <= ups; i++) upd[i].b = a[upd[i].x], a[upd[i].x] = upd[i].y;
      for (int i = ups; i; i--) back(i);
      fa[1] = 1;
      dfs1(1), dfs2(1, 1);
      if (!sta.empty()) {
        bls++;
        while (!sta.empty()) bl[sta.top()] = bls, sta.pop();
      }
      for (int i = 1; i <= n; i++)
        if (id[q[i].x] > id[q[i].y]) swap(q[i].x, q[i].y);
      sort(q + 1, q + qs + 1);
      int x = 1, y = 1, t = 0;
      for (int i = 1; i <= qs; i++) {
        if (x != q[i].x) move(x, q[i].x), x = q[i].x;
        if (y != q[i].y) move(y, q[i].y), y = q[i].y;
        int f = lca(x, y);
        update(f);
        while (t < q[i].t) change(++t);
        while (t > q[i].t) back(t--);
        ans[q[i].id] = now;
        update(f);
      }
      for (int i = 1; i <= qs; i++) printf("%lld\n", ans[i]);
      return 0;
    }
    ```
