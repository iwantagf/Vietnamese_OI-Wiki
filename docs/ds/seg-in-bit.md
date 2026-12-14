author: Ir1d, sshwy, Enter-tainer, H-J-Granger, ouuan, GavinZhengOI, hsfzLZH1, xyf007

Bài toán [Giá trị nhỏ thứ k trên đoạn tĩnh (POJ 2104 K-th Number)](http://poj.org/problem?id=2104) có thể được giải quyết bằng [cây phân đoạn theo giá trị](./persistent-seg.md) trong độ phức tạp thời gian $O(n\log n)$.

Vậy nếu đoạn trở thành động thì sao? Tức là, nếu còn yêu cầu hỗ trợ một thao tác nữa: cập nhật giá trị tại một vị trí đơn lẻ, thì phải làm thế nào?

??? note "Bài tập ví dụ [Cây cân bằng (Cây lồng cây / 二逼平衡树)](https://loj.ac/problem/106)"
    Duy trì một dãy số có thứ tự, trong đó cần cung cấp các thao tác sau:
    
    -   Truy vấn thứ hạng của $x$ trong đoạn;
    -   Truy vấn giá trị có thứ hạng $k$ trong đoạn;
    -   Sửa đổi giá trị tại một vị trí;
    -   Truy vấn phần tử đứng trước của $x$ trong đoạn (phần tử đứng trước được định nghĩa là số lớn nhất nhỏ hơn $x$);
    -   Truy vấn phần tử đứng sau của $x$ trong đoạn (phần tử đứng sau được định nghĩa là số nhỏ nhất lớn hơn $x$).

??? note "Bài tập ví dụ [Luogu P2617 Dynamic Rankings](https://www.luogu.com.cn/problem/P2617)"
    Cho một dãy gồm $n$ số $a_1,a_2 \dots a_n$, cần hỗ trợ hai loại thao tác:
    
    -   `Q l r k` biểu thị truy vấn số nhỏ thứ $k$ trong đoạn chỉ số $[l,r]$
    -   `C x y` biểu thị đổi $a_x$ thành $y$

Nếu sử dụng phương pháp [cây phân đoạn lồng cây cân bằng](./balanced-in-seg.md), ta sẽ duy trì một cây cân bằng cho đoạn mà mỗi nút trên cây phân đoạn biểu diễn, sau đó dùng tìm kiếm nhị phân để tìm giá trị nhỏ thứ $k$. Vì mỗi thao tác truy vấn đều phải phủ nhiều đoạn, tức là có nhiều nút, nhưng cây cân bằng không thể tìm kiếm nhiều giá trị cùng lúc, nên độ phức tạp thời gian là $O(n\log^3 n)$, không phải là tối ưu.

Ý tưởng tối ưu là kết hợp hai thao tác: chặt nhị phân kết quả và truy vấn số lượng phần tử nhỏ hơn một giá trị, sử dụng **cây phân đoạn lồng cây phân đoạn theo giá trị cấp phát động**. Do cấu trúc của tất cả các cây phân đoạn là giống nhau, ta có thể thực hiện tìm kiếm nhị phân trên cây phân đoạn đồng thời trên nhiều cây.

Khi sửa đổi, trước tiên nhảy từ trên xuống dưới trên cây phân đoạn đến điểm bị sửa đổi, xóa giá trị cũ trong các cây phân đoạn theo giá trị cấp phát động mà các nút dọc đường đi trỏ tới, sau đó chèn giá trị mới vào. Cần đi qua $O(\log n)$ nút trên cây phân đoạn, mỗi thao tác sửa đổi trên cây phân đoạn theo giá trị cấp phát động tốn $O(\log n)$, vì vậy độ phức tạp thời gian của thao tác sửa đổi là $O(\log^2 n)$.

Khi truy vấn kết quả, trước tiên lấy ra tất cả các nút trên cây phân đoạn phủ đoạn đó, sau đó dùng phương pháp tương tự như bài toán giá trị nhỏ thứ $k$ trên đoạn tĩnh, cho tất cả các nút này cùng nhảy sang con trái hoặc con phải. Nếu tổng các giá trị lưu ở con trái của tất cả các nút này lớn hơn hoặc bằng $k$, thì nhảy sang trái, ngược lại nhảy sang phải. Vì chỉ có thể phủ tối đa $O(\log n)$ nút, nên mỗi lần chỉ có tối đa bấy nhiêu nút nhảy xuống, độ phức tạp thời gian là $O(\log^2 n)$.

Do hằng số của cây phân đoạn khá lớn, trong cài đặt thực tế người ta thường dùng **cây chỉ số nhị phân (Fenwick Tree / BIT)** có hằng số nhỏ hơn và thuận tiện hơn cho việc xử lý mảng cộng dồn. Ngoài ra độ phức tạp không gian là $O(n\log^2 n)$, khi sử dụng cần **chú ý giới hạn bộ nhớ**.

Dưới đây là một cách cài đặt:

??? note "Cài đặt"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <map>
    #include <set>
    #define LC o << 1
    #define RC o << 1 | 1
    using namespace std;
    constexpr int MAXN = 1000010;
    int n, m, a[MAXN], u[MAXN], x[MAXN], l[MAXN], r[MAXN], k[MAXN], cur, cur1, cur2,
        q1[MAXN], q2[MAXN], q[MAXN], v[MAXN];
    char op[MAXN];
    set<int> ST;
    map<int, int> mp;
    
    struct segment_tree  // Cây phân đoạn theo giá trị cấp phát động được đóng gói
    {
      int cur, rt[MAXN * 4], sum[MAXN * 60], lc[MAXN * 60], rc[MAXN * 60];
    
      void build(int& o) { o = ++cur; }
    
      void print(int o, int l, int r) {
        if (!o) return;
        if (l == r && sum[o]) printf("%d ", l);
        int mid = (l + r) >> 1;
        print(lc[o], l, mid);
        print(rc[o], mid + 1, r);
      }
    
      void update(int& o, int l, int r, int x, int v) {
        if (!o) o = ++cur;
        sum[o] += v;
        if (l == r) return;
        int mid = (l + r) >> 1;
        if (x <= mid)
          update(lc[o], l, mid, x, v);
        else
          update(rc[o], mid + 1, r, x, v);
      }
    } st;
    
    // Cài đặt bằng Fenwick Tree (BIT)
    namespace fenwick_impl {
    int lowbit(int o) { return (o & (-o)); }
    
    void upd(int o, int x, int v) {
      for (; o <= n; o += lowbit(o)) st.update(st.rt[o], 1, n, x, v);
    }
    
    void gtv(int o, int* A, int& p) {
      p = 0;
      for (; o; o -= lowbit(o)) A[++p] = st.rt[o];
    }
    
    int qry(int l, int r, int k) {
      if (l == r) return l;
      int mid = (l + r) >> 1, siz = 0;
      for (int i = 1; i <= cur1; i++) siz += st.sum[st.lc[q1[i]]];
      for (int i = 1; i <= cur2; i++) siz -= st.sum[st.lc[q2[i]]];
      // printf("j %d %d %d %d\n",cur1,cur2,siz,k);
      if (siz >= k) {
        for (int i = 1; i <= cur1; i++) q1[i] = st.lc[q1[i]];
        for (int i = 1; i <= cur2; i++) q2[i] = st.lc[q2[i]];
        return qry(l, mid, k);
      } else {
        for (int i = 1; i <= cur1; i++) q1[i] = st.rc[q1[i]];
        for (int i = 1; i <= cur2; i++) q2[i] = st.rc[q2[i]];
        return qry(mid + 1, r, k - siz);
      }
    }
    }  // namespace fenwick_impl
    
    using namespace fenwick_impl;
    
    // Cài đặt bằng Segment Tree
    namespace segtree_impl {
    void build(int o, int l, int r) {
      st.build(st.rt[o]);
      if (l == r) return;
      int mid = (l + r) >> 1;
      build(LC, l, mid);
      build(RC, mid + 1, r);
    }
    
    void print(int o, int l, int r) {
      printf("%d %d:", l, r);
      st.print(st.rt[o], 1, n);
      printf("\n");
      if (l == r) return;
      int mid = (l + r) >> 1;
      print(LC, l, mid);
      print(RC, mid + 1, r);
    }
    
    void update(int o, int l, int r, int q, int x, int v) {
      st.update(st.rt[o], 1, n, x, v);
      if (l == r) return;
      int mid = (l + r) >> 1;
      if (q <= mid)
        update(LC, l, mid, q, x, v);
      else
        update(RC, mid + 1, r, q, x, v);
    }
    
    void getval(int o, int l, int r, int ql, int qr) {
      if (l > qr || r < ql) return;
      if (ql <= l && r <= qr) {
        q[++cur] = st.rt[o];
        return;
      }
      int mid = (l + r) >> 1;
      getval(LC, l, mid, ql, qr);
      getval(RC, mid + 1, r, ql, qr);
    }
    
    int query(int l, int r, int k) {
      if (l == r) return l;
      int mid = (l + r) >> 1, siz = 0;
      for (int i = 1; i <= cur; i++) siz += st.sum[st.lc[q[i]]];
      if (siz >= k) {
        for (int i = 1; i <= cur; i++) q[i] = st.lc[q[i]];
        return query(l, mid, k);
      } else {
        for (int i = 1; i <= cur; i++) q[i] = st.rc[q[i]];
        return query(mid + 1, r, k - siz);
      }
    }
    }  // namespace segtree_impl
    
    int main() {
      scanf("%d%d", &n, &m);
      for (int i = 1; i <= n; i++) scanf("%d", a + i), ST.insert(a[i]);
      for (int i = 1; i <= m; i++) {
        scanf(" %c", op + i);
        if (op[i] == 'C')
          scanf("%d%d", u + i, x + i), ST.insert(x[i]);
        else
          scanf("%d%d%d", l + i, r + i, k + i);
      }
      for (set<int>::iterator it = ST.begin(); it != ST.end(); it++)
        mp[*it] = ++cur, v[cur] = *it;
      for (int i = 1; i <= n; i++) a[i] = mp[a[i]];
      for (int i = 1; i <= m; i++)
        if (op[i] == 'C') x[i] = mp[x[i]];
      n += m;
      // build(1,1,n);
      for (int i = 1; i <= n; i++) upd(i, a[i], 1);
      // print(1,1,n);
      for (int i = 1; i <= m; i++) {
        if (op[i] == 'C') {
          upd(u[i], a[u[i]], -1);
          upd(u[i], x[i], 1);
          a[u[i]] = x[i];
        } else {
          gtv(r[i], q1, cur1);
          gtv(l[i] - 1, q2, cur2);
          printf("%d\n", v[qry(1, n, k[i])]);
        }
      }
      return 0;
    }
    ```
