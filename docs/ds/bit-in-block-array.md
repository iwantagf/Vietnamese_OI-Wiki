author: Backl1ght, Tiphereth-A, Enter-tainer, Ir1d, ksyx, leoleoasd, Xeonacid, aaron20100919

## Giới thiệu

Trong những điều kiện nhất định, chia khối lồng cây chỉ số nhị phân (Fenwick Tree / BIT) có thể thực hiện một phần chức năng của cây lồng cây, đồng thời mã nguồn ngắn gọn hơn và dễ cài đặt hơn.

## Ví dụ đơn giản

Một ví dụ đơn giản là truy vấn số lượng điểm nằm trong một vùng hình chữ nhật trên mặt phẳng hai chiều.

???+ note "Truy vấn vùng hình chữ nhật"
    Cho $n$ điểm trên mặt phẳng hai chiều $(x_i, y_i)$, với $1 \le i \le n, 1 \le x_i, y_i \le n, 1 \le n \le 10^5$, yêu cầu thực hiện các thao tác sau:
    
    1.  Cho $a, b, c, d$, hỏi số lượng điểm nằm trong vùng hình chữ nhật có góc trên bên trái là $(a, b)$ và góc dưới bên phải là $(c, d)$.
    2.  Cho $x, y$, thay đổi tung độ của điểm có hoành độ bằng $x$ thành $y$.
    
    Bài toán **bắt buộc trực tuyến (online)**, đảm bảo $x_i \ne x_j(1 \le i, j \le n, i \ne j)$.

Thao tác 1 có thể dùng bao hàm - loại trừ trên hình chữ nhật để chuyển về 4 truy vấn thứ tự bộ phận hai chiều (2D partial order). Vì bắt buộc trực tuyến nên các thuật toán ngoại tuyến (offline) như chia để trị CDQ không thể giải quyết; ta có thể cân nhắc dùng cây lồng cây, chẳng hạn như cây chỉ số nhị phân (BIT) lồng Treap. Cách này giải quyết được bài toán, nhưng mã nguồn khá dài và cài đặt cũng tương đối phức tạp.

Nhận thấy rằng đề bài còn đảm bảo thêm $x_i \ne x_j(1 \le i, j \le n, i \ne j)$, khi đó ta có thể giải bằng chia khối lồng cây chỉ số nhị phân (BIT).

### Khởi tạo

Trước tiên, một giá trị $x$ chỉ tương ứng với duy nhất một giá trị $y$, do đó có thể dùng một mảng để lưu ánh xạ này, chẳng hạn đặt $Y_i$ là tung độ của điểm có hoành độ $i$.

Sau đó, chia khối theo hoành độ với kích thước mỗi khối là $\sqrt n$. Xây dựng một cây chỉ số nhị phân (BIT) theo giá trị cho mỗi khối. Ký hiệu $T_i$ là cây chỉ số nhị phân (BIT) tương ứng với khối thứ $i$, $T_{i, j}$ biểu thị số lượng điểm trong khối $i$ có tung độ thuộc đoạn $(j - lowbit(j), j]$.

### Truy vấn

Đối với thao tác 1, chuyển nó thành 4 truy vấn thứ tự bộ phận hai chiều. Lúc này chỉ cần giải quyết bài toán: cho $a, b$, hỏi có bao nhiêu điểm thỏa mãn $1 \le x_i \le a, 1\le y_i \le b$.

Hiện tại cần truy vấn trên đoạn hoành độ $[1, a]$. Vì phần bên phải nhất của phạm vi truy vấn có thể là một đoạn không tạo thành khối trọn vẹn, ta duyệt vét cạn qua đoạn này, kiểm tra xem có thỏa mãn $Y_i \le b$ hay không để thống kê số lượng điểm thỏa mãn yêu cầu trong đoạn đó.

Bây giờ chỉ còn cần xử lý các khối trọn vẹn. Duyệt vét cạn qua các khối đứng trước, truy vấn số lượng phần tử có giá trị nhỏ hơn hoặc bằng $b$ trong cây chỉ số nhị phân (BIT) tương ứng của mỗi khối, rồi cộng dồn vào đáp án.

Thế là xong rồi sao? Không, nhận thấy khi xử lý các khối trọn vẹn, thực chất tương đương với việc truy vấn mảng cộng dồn (Prefix Sum) của $T$; nếu khi cập nhật ta cũng dùng kỹ thuật cây chỉ số nhị phân (BIT) để xử lý $T$, thì độ phức tạp khi truy vấn sẽ thấp hơn nữa.

### Cập nhật

Cách làm thông thường là tìm khối chứa điểm $x$, sau đó thực hiện hai thao tác cập nhật điểm (một trừ, một cộng) trên cây chỉ số nhị phân (BIT) theo giá trị, rồi gán $Y_x$ thành $y$.

Nếu sử dụng tối ưu hóa vừa nêu ở trên, thì đối với $T$ cũng thực hiện theo quy trình cập nhật của cây chỉ số nhị phân (BIT), mỗi lần cập nhật cũng gồm hai thao tác cập nhật điểm (một trừ, một cộng) trên các cây chỉ số nhị phân (BIT) theo giá trị.

Chỉnh sửa nhẹ các bước trên, chẳng hạn đổi "một trừ, một cộng" thành chỉ trừ thì là xóa điểm; đổi thành chỉ cộng thì là thêm điểm. Tuy nhiên phải lưu ý rằng một giá trị $x$ chỉ có thể tương ứng với một giá trị $y$.

### Độ phức tạp không gian

Chia khối thành $\sqrt n$ khối, mỗi khối cần một cây chỉ số nhị phân (BIT) tốn $O(n)$ không gian, nên độ phức tạp không gian là $O(n \sqrt n)$.

### Độ phức tạp thời gian

Về truy vấn, duyệt đoạn không tạo thành khối trọn vẹn tốn $O(\sqrt n)$. Sau đó, thực hiện truy vấn cây chỉ số nhị phân (BIT) trên $T$, mỗi $T_i$ đi qua lại thực hiện truy vấn cây chỉ số nhị phân (BIT), bước này có độ phức tạp $O(\log (\sqrt n) \log n)$. Do đó độ phức tạp thời gian của truy vấn là $O (\sqrt n + \log (\sqrt n) \log n)$.

Cập nhật cũng giống như truy vấn, độ phức tạp là $O (\sqrt n + \log (\sqrt n) \log n)$.

## Bài tập ví dụ 1

???+ note "[Intersection of Permutations](https://codeforces.com/problemset/problem/1093/E)"
    Cho hai hoán vị $a$ và $b$, yêu cầu thực hiện hai loại thao tác sau:
    
    1.  Cho $l_a, r_a, l_b, r_b$, yêu cầu truy vấn số lượng phần tử vừa xuất hiện trong $a[l_a ... r_a]$ vừa xuất hiện trong $b[l_b ... r_b]$.
    2.  Cho $x, y$, thực hiện $swap(b_x, b_y)$.
    
    Độ dài dãy $n$ thỏa mãn $2 \le n \le 2 \cdot 10^5$, số lượng thao tác $q$ thỏa mãn $1 \le q \le 2 \cdot 10^5$.

Với mỗi giá trị $i$, ký hiệu $x_i$ là chỉ số của nó trong hoán vị $b$, $y_i$ là chỉ số của nó trong hoán vị $a$. Như vậy, thao tác 1 chuyển thành truy vấn số điểm trong vùng hình chữ nhật, thao tác 2 có thể xem như hai lần cập nhật. Vì là hoán vị nên thỏa mãn một $x$ tương ứng với một $y$, do đó có thể giải bằng chia khối lồng cây chỉ số nhị phân (BIT).

??? note "Mã tham khảo (Chia khối lồng cây chỉ số nhị phân (BIT) - 1s)"
    ```cpp
    #include <cmath>
    #include <cstdio>
    using namespace std;
    constexpr int N = 2e5 + 5;
    constexpr int M = 447 + 5;  // sqrt(N) + 5
    
    int n, m, pa[N], pb[N];
    
    int nn, block_size, block_cnt, block_id[N], L[N], R[N], T[M][N];
    
    void build(int n) {
      nn = n;
      block_size = sqrt(nn);
      block_cnt = nn / block_size;
      for (int i = 1; i <= block_cnt; ++i) {
        L[i] = R[i - 1] + 1;
        R[i] = i * block_size;
      }
      if (R[block_cnt] < nn) {
        ++block_cnt;
        L[block_cnt] = R[block_cnt - 1] + 1;
        R[block_cnt] = nn;
      }
      for (int j = 1; j <= block_cnt; ++j)
        for (int i = L[j]; i <= R[j]; ++i) block_id[i] = j;
    }
    
    int lb(int x) { return x & -x; }
    
    void add(int p, int v, int d) {
      for (int i = block_id[p]; i <= block_cnt; i += lb(i))
        for (int j = v; j <= nn; j += lb(j)) T[i][j] += d;
    }
    
    int getsum(int p, int v) {
      if (!p) return 0;
      int res = 0;
      int id = block_id[p];
      for (int i = L[id]; i <= p; ++i)
        if (pb[i] <= v) ++res;
      for (int i = id - 1; i; i -= lb(i))
        for (int j = v; j; j -= lb(j)) res += T[i][j];
      return res;
    }
    
    void update(int x, int y) {
      add(x, pb[x], -1);
      add(y, pb[y], -1);
      swap(pb[x], pb[y]);
      add(x, pb[x], 1);
      add(y, pb[y], 1);
    }
    
    int query(int la, int ra, int lb, int rb) {
      int res = getsum(rb, ra) - getsum(rb, la - 1) - getsum(lb - 1, ra) +
                getsum(lb - 1, la - 1);
      return res;
    }
    
    int main() {
      scanf("%d %d", &n, &m);
      int v;
      for (int i = 1; i <= n; ++i) scanf("%d", &v), pa[v] = i;
      for (int i = 1; i <= n; ++i) scanf("%d", &v), pb[i] = pa[v];
    
      build(n);
      for (int i = 1; i <= n; ++i) add(i, pb[i], 1);
    
      int op, la, lb, ra, rb, x, y;
      for (int i = 1; i <= m; ++i) {
        scanf("%d", &op);
        if (op == 1) {
          scanf("%d %d %d %d", &la, &ra, &lb, &rb);
          printf("%d\n", query(la, ra, lb, rb));
        } else if (op == 2) {
          scanf("%d %d", &x, &y);
          update(x, y);
        }
      }
      return 0;
    }
    ```

??? note "Mã tham khảo (Cây chỉ số nhị phân (BIT) lồng Treap — TLE)"
    ```cpp
    #include <cstdio>
    #include <random>
    using namespace std;
    constexpr int N = 2e5 + 5;
    mt19937 rng(random_device{}());
    
    int n, m, pa[N], pb[N];
    
    // Treap
    struct Treap {
      struct node {
        node *l, *r;
        int sz, rnd, v;
    
        node(int _v) : l(NULL), r(NULL), sz(1), rnd(rng()), v(_v) {}
      };
    
      int get_size(node*& p) { return p ? p->sz : 0; }
    
      void push_up(node*& p) {
        if (!p) return;
        p->sz = get_size(p->l) + get_size(p->r) + 1;
      }
    
      node* root;
    
      node* merge(node* a, node* b) {
        if (!a) return b;
        if (!b) return a;
        if (a->rnd < b->rnd) {
          a->r = merge(a->r, b);
          push_up(a);
          return a;
        } else {
          b->l = merge(a, b->l);
          push_up(b);
          return b;
        }
      }
    
      void split_val(node* p, const int& k, node*& a, node*& b) {
        if (!p)
          a = b = NULL;
        else {
          if (p->v <= k) {
            a = p;
            split_val(p->r, k, a->r, b);
            push_up(a);
          } else {
            b = p;
            split_val(p->l, k, a, b->l);
            push_up(b);
          }
        }
      }
    
      void split_size(node* p, int k, node*& a, node*& b) {
        if (!p)
          a = b = NULL;
        else {
          if (get_size(p->l) <= k) {
            a = p;
            split_size(p->r, k - get_size(p->l), a->r, b);
            push_up(a);
          } else {
            b = p;
            split_size(p->l, k, a, b->l);
            push_up(b);
          }
        }
      }
    
      void ins(int val) {
        node *a, *b;
        split_val(root, val, a, b);
        a = merge(a, new node(val));
        root = merge(a, b);
      }
    
      void del(int val) {
        node *a, *b, *c, *d;
        split_val(root, val, a, b);
        split_val(a, val - 1, c, d);
        delete d;
        root = merge(c, b);
      }
    
      int qry(int val) {
        node *a, *b;
        split_val(root, val, a, b);
        int res = get_size(a);
        root = merge(a, b);
        return res;
      }
    
      int qry(int l, int r) { return qry(r) - qry(l - 1); }
    };
    
    // Fenwick Tree
    Treap T[N];
    
    int lb(int x) { return x & -x; }
    
    void ins(int x, int v) {
      for (; x <= n; x += lb(x)) T[x].ins(v);
    }
    
    void del(int x, int v) {
      for (; x <= n; x += lb(x)) T[x].del(v);
    }
    
    int qry(int x, int mi, int ma) {
      int res = 0;
      for (; x; x -= lb(x)) res += T[x].qry(mi, ma);
      return res;
    }
    
    int main() {
      scanf("%d %d", &n, &m);
      int v;
      for (int i = 1; i <= n; ++i) scanf("%d", &v), pa[v] = i;
      for (int i = 1; i <= n; ++i) scanf("%d", &v), pb[i] = pa[v];
      for (int i = 1; i <= n; ++i) ins(i, pb[i]);
    
      int op, la, lb, ra, rb, x, y;
      for (int i = 1; i <= m; ++i) {
        scanf("%d", &op);
        if (op == 1) {
          scanf("%d %d %d %d", &la, &ra, &lb, &rb);
          printf("%d\n", qry(rb, la, ra) - qry(lb - 1, la, ra));
        } else if (op == 2) {
          scanf("%d %d", &x, &y);
          del(x, pb[x]);
          del(y, pb[y]);
          swap(pb[x], pb[y]);
          ins(x, pb[x]);
          ins(y, pb[y]);
        }
      }
      return 0;
    }
    ```

## Bài tập ví dụ 2

???+ note "[Complicated Computations](https://codeforces.com/contest/1436/problem/E)"
    Cho một dãy số $a$, gọi mảng $b$ là mảng gồm MEX của tất cả các đoạn con liên tiếp của $a$, hỏi MEX của $b$. MEX của một dãy là **số nguyên dương** nhỏ nhất chưa xuất hiện trong dãy đó.
    
    Độ dài dãy $n$ thỏa mãn $1 \le n \le 10^5$.

**Nhận xét**: MEX của một dãy bằng $mex$ khi và chỉ khi dãy đó chứa các số từ $1$ đến $mex-1$, nhưng không chứa $mex$.

Lần lượt kiểm tra xem có tồn tại đoạn con liên tiếp có MEX bằng $1$ đến $n+1$ hay không. Nếu không có đoạn con liên tiếp nào có MEX bằng $i$, thì đáp án chính là $i$. Nếu tất cả đều tồn tại, thì đáp án là $n + 2$.

Khi kiểm tra $i$, xem dãy số như được chia thành nhiều đoạn bởi không hoặc nhiều số $i$. Nếu tồn tại một đoạn mà trong đoạn đó chứa các số từ $1$ đến $i - 1$, nhưng không chứa $i$, thì điều đó chứng tỏ tồn tại đoạn con liên tiếp có MEX bằng $i$.

Dùng một mảng $Y_j$ lưu vị trí gần nhất trước đó của phần tử có giá trị bằng $a_j$, lấy $j$ làm $x$, $Y_j$ làm $y$, và $a_j$ làm $z$. Như vậy, việc tính xem trong đoạn có chứa các số từ $1$ đến $i - 1$ hay không chính là một bài toán thứ tự bộ phận ba chiều (3D partial order). Nói một cách hình thức, kiểm tra xem giá trị MEX của đoạn $[l, r]$ có bằng $i$ hay không chính là xem số lượng điểm thỏa mãn $l \le j \le r, Y_j \le l - 1, a_j \le i - 1$ có bằng $i-1$ hay không.

Nếu sau khi kiểm tra xong các phần tử có giá trị $i$ mới chèn các điểm tương ứng vào, thì lúc này vì trong $[l, r]$ chỉ tồn tại các phần tử $a_j \le i - 1$, nên bài toán thứ tự bộ phận ba chiều nêu trên có thể chuyển thành bài toán thứ tự bộ phận hai chiều.

??? note "Mã tham khảo (Chia khối lồng cây chỉ số nhị phân (BIT) - 78ms)"
    ```cpp
    #include <cmath>
    #include <cstdio>
    #include <vector>
    using namespace std;
    constexpr int N = 1e5 + 5;
    constexpr int M = 316 + 5;  // sqrt(N) + 5
    
    // Chia khối
    int nn, b[N], block_size, block_cnt, block_id[N], L[N], R[N], T[M][N];
    
    void build(int n) {
      nn = n;
      block_size = sqrt(nn);
      block_cnt = nn / block_size;
      for (int i = 1; i <= block_cnt; ++i) {
        L[i] = R[i - 1] + 1;
        R[i] = i * block_size;
      }
      if (R[block_cnt] < nn) {
        ++block_cnt;
        L[block_cnt] = R[block_cnt - 1] + 1;
        R[block_cnt] = nn;
      }
      for (int j = 1; j <= block_cnt; ++j)
        for (int i = L[j]; i <= R[j]; ++i) block_id[i] = j;
    }
    
    int lb(int x) { return x & -x; }
    
    // d = 1: Thêm điểm (p, v)
    // d = -1: Xóa điểm (p, v)
    void add(int p, int v, int d) {
      for (int i = block_id[p]; i <= block_cnt; i += lb(i))
        for (int j = v; j <= nn; j += lb(j)) T[i][j] += d;
    }
    
    // Hỏi trong [1, p] có bao nhiêu điểm có tung độ nhỏ hơn hoặc bằng v
    int getsum(int p, int v) {
      if (!p) return 0;
      int res = 0;
      int id = block_id[p];
      for (int i = L[id]; i <= p; ++i)
        if (b[i] && b[i] <= v) ++res;
      for (int i = id - 1; i; i -= lb(i))
        for (int j = v; j; j -= lb(j)) res += T[i][j];
      return res;
    }
    
    // Hỏi trong [l, r] có bao nhiêu điểm có tung độ nhỏ hơn hoặc bằng val
    int query(int l, int r, int val) {
      if (l > r) return -1;
      int res = getsum(r, val) - getsum(l - 1, val);
      return res;
    }
    
    // Thêm điểm (p, v)
    void update(int p, int v) {
      b[p] = v;
      add(p, v, 1);
    }
    
    int n, a[N];
    vector<int> g[N];
    
    int main() {
      scanf("%d", &n);
    
      // Để giảm bớt các trường hợp cần xét, thêm các nút lính canh
      // Vì khi thêm vào cây chỉ số nhị phân (BIT), giá trị 0 có thể gây lặp vô hạn, nên dịch toàn bộ sang phải 1 vị trí
      // a_1 và a_{n+2} là các nút lính canh
      for (int i = 2; i <= n + 1; ++i) scanf("%d", &a[i]);
      for (int i = 2; i <= n + 1; ++i) g[a[i]].push_back(i);
    
      // Chia khối
      build(n + 2);
    
      int ans = n + 2, lst, ok;
      for (int i = 1; i <= n + 1; ++i) {
        g[i].push_back(n + 2);
    
        lst = 1;
        ok = 0;
        for (int pos : g[i]) {
          if (query(lst + 1, pos - 1, lst) == i - 1) {
            ok = 1;
            break;
          }
          lst = pos;
        }
    
        if (!ok) {
          ans = i;
          break;
        }
    
        lst = 1;
        g[i].pop_back();
        for (int pos : g[i]) {
          update(pos, lst);
          lst = pos;
        }
      }
      printf("%d\n", ans);
      return 0;
    }
    ```

??? note "Mã tham khảo (Cây phân đoạn (Segment Tree) lồng Treap - 468ms)"
    ```cpp
    #include <cstdio>
    #include <random>
    #include <vector>
    using namespace std;
    constexpr int N = 1e5 + 5;
    
    vector<int> g[N];
    int n, a[N];
    
    mt19937 rng(random_device{}());
    
    struct Treap {
      struct node {
        node *l, *r;
        unsigned rnd;
        int sz, v;
    
        node(int _v) : l(NULL), r(NULL), rnd(rng()), sz(1), v(_v) {}
      };
    
      int get_size(node*& p) { return p ? p->sz : 0; }
    
      void push_up(node*& p) {
        if (!p) return;
        p->sz = get_size(p->l) + get_size(p->r) + 1;
      }
    
      node* root;
    
      node* merge(node* a, node* b) {
        if (!a) return b;
        if (!b) return a;
        if (a->rnd < b->rnd) {
          a->r = merge(a->r, b);
          push_up(a);
          return a;
        } else {
          b->l = merge(a, b->l);
          push_up(b);
          return b;
        }
      }
    
      void split_val(node* p, const int& k, node*& a, node*& b) {
        if (!p)
          a = b = NULL;
        else {
          if (p->v <= k) {
            a = p;
            split_val(p->r, k, a->r, b);
            push_up(a);
          } else {
            b = p;
            split_val(p->l, k, a, b->l);
            push_up(b);
          }
        }
      }
    
      void split_size(node* p, int k, node*& a, node*& b) {
        if (!p)
          a = b = NULL;
        else {
          if (get_size(p->l) <= k) {
            a = p;
            split_size(p->r, k - get_size(p->l), a->r, b);
            push_up(a);
          } else {
            b = p;
            split_size(p->l, k, a, b->l);
            push_up(b);
          }
        }
      }
    
      void insert(int val) {
        node *a, *b;
        split_val(root, val, a, b);
        a = merge(a, new node(val));
        root = merge(a, b);
      }
    
      int query(int val) {
        node *a, *b;
        split_val(root, val, a, b);
        int res = get_size(a);
        root = merge(a, b);
        return res;
      }
    
      int qry(int l, int r) { return query(r) - query(l - 1); }
    };
    
    // Segment Tree
    Treap T[N << 2];
    
    void insert(int x, int l, int r, int p, int val) {
      T[x].insert(val);
      if (l == r) return;
      int mid = (l + r) >> 1;
      if (p <= mid)
        insert(x << 1, l, mid, p, val);
      else
        insert(x << 1 | 1, mid + 1, r, p, val);
    }
    
    int query(int x, int l, int r, int L, int R, int val) {
      if (l == L && r == R) return T[x].query(val);
      int mid = (l + r) >> 1;
      if (R <= mid) return query(x << 1, l, mid, L, R, val);
      if (L > mid) return query(x << 1 | 1, mid + 1, r, L, R, val);
      return query(x << 1, l, mid, L, mid, val) +
             query(x << 1 | 1, mid + 1, r, mid + 1, R, val);
    }
    
    int query(int l, int r, int val) {
      if (l > r) return -1;
      return query(1, 1, n, l, r, val);
    }
    
    int main() {
      scanf("%d", &n);
      for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
      for (int i = 1; i <= n; ++i) g[a[i]].push_back(i);
    
      // a_0 và a_{n+1} là các nút lính canh
      int ans = n + 2, lst, ok;
      for (int i = 1; i <= n + 1; ++i) {
        g[i].push_back(n + 1);
    
        lst = 0;
        ok = 0;
        for (int pos : g[i]) {
          if (query(lst + 1, pos - 1, lst) == i - 1) {
            ok = 1;
            break;
          }
          lst = pos;
        }
    
        if (!ok) {
          ans = i;
          break;
        }
    
        lst = 0;
        g[i].pop_back();
        for (int pos : g[i]) {
          insert(1, 1, n, pos, lst);
          lst = pos;
        }
      }
      printf("%d\n", ans);
      return 0;
    }
    ```
