## Định nghĩa

Cây khung nhỏ nhất trên đồ thị có hướng (Directed Minimum Spanning Tree, viết tắt là DMST) được gọi là cây khung nhỏ nhất có hướng (hay cây khung có hướng nhỏ nhất).

Thuật toán thường dùng là thuật toán Chu–Liu (còn gọi là thuật toán Edmonds), có thể giải bài toán cây khung nhỏ nhất có hướng trong thời gian $O(nm)$.

## Quy trình

1.  Đối với mỗi đỉnh, chọn cạnh đi vào nó có trọng số nhỏ nhất.
2.  Nếu không có chu trình, thuật toán kết thúc; ngược lại, co chu trình lại thành một đỉnh và cập nhật khoảng cách từ các đỉnh khác đến chu trình đó.

## Cài đặt

```cpp
bool solve() {
  ans = 0;
  int u, v, root = 0;
  for (;;) {
    f(i, 0, n) in[i] = 1e100;
    f(i, 0, m) {
      u = e[i].s;
      v = e[i].t;
      if (u != v && e[i].w < in[v]) {
        in[v] = e[i].w;
        pre[v] = u;
      }
    }
    f(i, 0, m) if (i != root && in[i] > 1e50) return 0;
    int tn = 0;
    memset(id, -1, sizeof id);
    memset(vis, -1, sizeof vis);
    in[root] = 0;
    f(i, 0, n) {
      ans += in[i];
      v = i;
      while (vis[v] != i && id[v] == -1 && v != root) {
        vis[v] = i;
        v = pre[v];
      }
      if (v != root && id[v] == -1) {
        for (int u = pre[v]; u != v; u = pre[u]) id[u] = tn;
        id[v] = tn++;
      }
    }
    if (tn == 0) break;
    f(i, 0, n) if (id[i] == -1) id[i] = tn++;
    f(i, 0, m) {
      u = e[i].s;
      v = e[i].t;
      e[i].s = id[u];
      e[i].t = id[v];
      if (e[i].s != e[i].t) e[i].w -= in[v];
    }
    n = tn;
    root = id[root];
  }
  return ans;
}
```

## Thuật toán DMST của Tarjan

Tarjan đã đề xuất một thuật toán có thể giải bài toán cây khung nhỏ nhất có hướng trong thời gian $O(m+n\log n)$.

Phần mô tả thuật toán và mã nguồn tham khảo ở đây dựa trên bài giảng của giáo sư Uri Zwick; bạn có thể tham khảo tài liệu gốc để biết thêm chi tiết.

### Quy trình

Thuật toán của Tarjan gồm hai giai đoạn: **co (contraction)** và **bung (expansion)**. Trước tiên, hãy tìm hiểu giai đoạn **co**.

Thuật toán yêu cầu đồ thị đầu vào phải liên thông mạnh; nếu chưa thỏa mãn, ta thêm $O(n)$ cạnh có trọng số vô cực để làm cho đồ thị trở nên liên thông mạnh.

Ta cần một heap để lưu thông tin của mỗi đỉnh gồm chỉ số cạnh vào, trọng số cạnh vào, tổng chi phí của đỉnh, v.v. Do trong quá trình thực hiện sẽ có thao tác gộp heap, ở đây ta sử dụng [Cây lệch trái (Leftist Tree)](../ds/leftist-tree.md) kết hợp với [DSU](../ds/dsu.md) để cài đặt. Ở mỗi bước của thuật toán, chọn một đỉnh $v$ bất kỳ, đảm bảo $v$ không phải là đỉnh gốc và trong heap chưa có cạnh vào của nó. Sau đó đưa cạnh vào nhỏ nhất của $v$ vào heap; nếu cạnh vừa thêm tạo thành một chu trình với các cạnh đang có trong heap, ta co các đỉnh tạo nên chu trình đó lại — gọi các đỉnh đã được co này là **siêu đỉnh (supernode)** — rồi tiếp tục quá trình này. Khi tất cả các đỉnh đều đã được co thành một siêu đỉnh duy nhất, giai đoạn co kết thúc. Sau khi kết thúc giai đoạn co, ta thu được một cây co (contraction tree), rồi thực hiện thao tác bung trên cây này.

Các cạnh trong heap luôn tạo thành một đường đi $v_0\leftarrow v_1\leftarrow \dots\leftarrow v_k$. Vì đồ thị liên thông mạnh nên đường đi này chắc chắn tồn tại, trong đó các $v_i$ có thể là đỉnh đơn ban đầu hoặc là các siêu đỉnh sau khi nén.

Ban đầu có $v_0=a$, với $a$ là một đỉnh bất kỳ trong đồ thị. Mỗi lần chọn một cạnh vào nhỏ nhất $v_k\leftarrow u$: nếu $u$ không nằm trong $v_0,v_1,\dots,v_k$, ta mở rộng đường đi thành $v_{k+1}=u$. Nếu $u$ là một đỉnh $v_i$ nào đó trong số chúng, tức là đã tìm thấy một chu trình $v_i\leftarrow\dots\leftarrow v_k\leftarrow v_i$, ta co chúng lại thành một siêu đỉnh $c$.

Đưa tất cả các đỉnh hoặc siêu đỉnh vào hàng đợi $P$, chọn một đỉnh $a$ bất kỳ làm điểm bắt đầu. Khi hàng đợi chưa rỗng, thực hiện các bước sau:

1.  Chọn cạnh vào nhỏ nhất của $a$, đảm bảo không có khuyên (self-loop), và tìm đỉnh ở đầu bên kia là $b$. Nếu đỉnh $b$ chưa từng được đánh dấu, chứng tỏ chưa tạo thành chu trình; gán $a\leftarrow b$ và tiếp tục thao tác hiện tại để tìm chu trình.

2.  Nếu $b$ đã được đánh dấu, chứng tỏ đã xuất hiện chu trình. Tăng tổng số đỉnh lên 1, đánh số lại toàn bộ các đỉnh trên chu trình, gộp các heap lại và cập nhật tổng trọng số của đỉnh/siêu đỉnh. Thao tác cập nhật trọng số là gom toàn bộ các cạnh vào của tất cả các đỉnh trên chu trình, rồi trừ đi trọng số của các cạnh vào thuộc chu trình đó.

![dmst1](./images/dmst-1.svg)

Lấy hình trên làm ví dụ: đồ thị liên thông mạnh bên trái sau khi co sẽ tạo thành cây co bên phải, trong đó $a$ là siêu đỉnh sau khi co đỉnh 1 và đỉnh 2, $b$ là siêu đỉnh sau khi co đỉnh 3, đỉnh 4 và đỉnh 5, còn $A$ được tạo thành sau khi co hai siêu đỉnh $a$ và $b$.

Quá trình bung tương đối đơn giản: bắt đầu từ đỉnh gốc $r$ ban đầu theo yêu cầu, bung mọi chu trình trên đường đi từ $r$ đến gốc của cây co. Sau đó lấy đỉnh cha $f_r$ của $r$ làm điểm bắt đầu, bung các chu trình từ nó đến gốc, lặp lại cho đến khi duyệt hết toàn bộ các đỉnh.

### Cài đặt

```cpp
#include <cstdio>
#include <cstring>
#include <queue>
#include <vector>
using namespace std;

using ll = long long;
constexpr int MAXN = 102;
constexpr int INF = 0x3f3f3f3f;

struct UnionFind {
  int fa[MAXN << 1];

  UnionFind() { memset(fa, 0, sizeof(fa)); }

  void clear(int n) { memset(fa + 1, 0, sizeof(int) * n); }

  int find(int x) { return fa[x] ? fa[x] = find(fa[x]) : x; }

  int operator[](int x) { return find(x); }
};

struct Edge {
  int u, v, w, w0;
};

struct Heap {
  Edge *e;
  int rk, constant;
  Heap *lch, *rch;

  Heap(Edge *_e) : e(_e), rk(1), constant(0), lch(NULL), rch(NULL) {}

  void push() {
    if (lch) lch->constant += constant;
    if (rch) rch->constant += constant;
    e->w += constant;
    constant = 0;
  }
};

Heap *merge(Heap *x, Heap *y) {
  if (!x) return y;
  if (!y) return x;
  if (x->e->w + x->constant > y->e->w + y->constant) swap(x, y);
  x->push();
  x->rch = merge(x->rch, y);
  if (!x->lch || x->lch->rk < x->rch->rk) swap(x->lch, x->rch);
  if (x->rch)
    x->rk = x->rch->rk + 1;
  else
    x->rk = 1;
  return x;
}

Edge *extract(Heap *&x) {
  Edge *r = x->e;
  x->push();
  x = merge(x->lch, x->rch);
  return r;
}

vector<Edge> in[MAXN];
int n, m, fa[MAXN << 1], nxt[MAXN << 1];
Edge *ed[MAXN << 1];
Heap *Q[MAXN << 1];
UnionFind id;

void contract() {
  bool mark[MAXN << 1];
  // Ghi nhận mỗi đỉnh trên đồ thị cùng với các cạnh nối vào nó.
  for (int i = 1; i <= n; i++) {
    queue<Heap *> q;
    for (int j = 0; j < in[i].size(); j++) q.push(new Heap(&in[i][j]));
    while (q.size() > 1) {
      Heap *u = q.front();
      q.pop();
      Heap *v = q.front();
      q.pop();
      q.push(merge(u, v));
    }
    Q[i] = q.front();
  }
  mark[1] = true;
  for (int a = 1, b = 1, p; Q[a]; b = a, mark[b] = true) {
    // Tìm cạnh vào nhỏ nhất cùng đầu mút của nó, đảm bảo không có khuyên.
    do {
      ed[a] = extract(Q[a]);
      a = id[ed[a]->u];
    } while (a == b && Q[a]);
    if (a == b) break;
    if (!mark[a]) continue;
    // Co chu trình vừa tìm thấy, đánh số lại các đỉnh trong chu trình và cập
    // nhật tổng trọng số.
    for (a = b, n++; a != n; a = p) {
      id.fa[a] = fa[a] = n;
      if (Q[a]) Q[a]->constant -= ed[a]->w;
      Q[n] = merge(Q[n], Q[a]);
      p = id[ed[a]->u];
      nxt[p == n ? b : p] = a;
    }
  }
}

ll expand(int x, int r);

ll expand_iter(int x) {
  ll r = 0;
  for (int u = nxt[x]; u != x; u = nxt[u]) {
    if (ed[u]->w0 >= INF)
      return INF;
    else
      r += expand(ed[u]->v, u) + ed[u]->w0;
  }
  return r;
}

ll expand(int x, int t) {
  ll r = 0;
  for (; x != t; x = fa[x]) {
    r += expand_iter(x);
    if (r >= INF) return INF;
  }
  return r;
}

void link(int u, int v, int w) { in[v].push_back({u, v, w, w}); }

int main() {
  int rt;
  scanf("%d %d %d", &n, &m, &rt);
  for (int i = 0; i < m; i++) {
    int u, v, w;
    scanf("%d %d %d", &u, &v, &w);
    link(u, v, w);
  }
  // Đảm bảo tính liên thông mạnh
  for (int i = 1; i <= n; i++) link(i > 1 ? i - 1 : n, i, INF);
  contract();
  ll ans = expand(rt, n);
  if (ans >= INF)
    puts("-1");
  else
    printf("%lld\n", ans);
  return 0;
}
```

## Tài liệu tham khảo

Uri Zwick. (2013),[Directed Minimum Spanning Trees](http://www.cs.tau.ac.il/~zwick/grad-algo-13/directed-mst.pdf), Lecture notes on "Analysis of Algorithms"

<https://riteme.site/blog/2018-6-18/mdst.html#_3>
