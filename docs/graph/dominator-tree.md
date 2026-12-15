## Lời nói đầu

Năm 1959, khái niệm "chi phối" (dominance) được Reese T. Prosser đề xuất trong [một bài báo về luồng trên mạng](http://portal.acm.org/ft_gateway.cfm?id=1460314&type=pdf&coll=GUIDE&dl=GUIDE&CFID=79528182&CFTOKEN=33765747), nhưng ông chưa đưa ra thuật toán giải cụ thể; mãi đến năm 1969, Edward S. Lowry và C. W. Medlock mới lần đầu tiên đề xuất [một thuật toán giải hiệu quả](http://portal.acm.org/ft_gateway.cfm?id=362838&type=pdf&coll=GUIDE&dl=GUIDE&CFID=79528182&CFTOKEN=33765747). Còn thuật toán Lengauer–Tarjan được sử dụng rộng rãi nhất hiện nay thì do Lengauer và Tarjan đề xuất vào năm 1979 trong [một bài báo](https://www.cs.princeton.edu/courses/archive/fall03/cs528/handouts/a%20fast%20algorithm%20for%20finding.pdf).

Trong cộng đồng OI, khái niệm cây chi phối (Dominator Tree) lần đầu được giới thiệu trong bài [ZJOI2012 灾难 (Thảm họa)](https://www.luogu.com.cn/problem/P2597), khi đó còn được gọi là "cây diệt vong"; Trần Tôn Lập cũng đã giới thiệu thuật toán này trong bài luận văn đội tuyển quốc gia năm 2020.

Hiện nay, cây chi phối chưa quá phổ biến trong giới lập trình thi đấu và số bài tập liên quan không nhiều; tuy nhiên trong công nghiệp, đặc biệt là các lĩnh vực liên quan đến trình biên dịch (compiler), cây chi phối đã được ứng dụng rộng rãi.

Bài viết này sẽ giới thiệu khái niệm cây chi phối và một số phương pháp xây dựng nó.

## Quan hệ chi phối

Trên một đồ thị có hướng bất kỳ, ta chọn cố định một đỉnh bắt đầu $s$. Đối với một đỉnh $u$, nếu mọi đường đi từ $s$ đến $u$ đều đi qua một đỉnh $v$ nào đó, thì ta nói $v$ **chi phối** $u$, hay $v$ là một **đỉnh chi phối** (dominator) của $u$, ký hiệu là $v\ dom\ u$.

Đối với các đỉnh không thể đi tới từ $s$, việc xét quan hệ chi phối không có ý nghĩa, do đó nếu không có giải thích gì thêm, bài viết này mặc định $s$ có thể đi tới mọi đỉnh trên đồ thị.

![](images/dominator-tree-1.svg)

Ví dụ trong đồ thị có hướng này, $2$ bị $1$ chi phối, $3$ bị $1, 2$ chi phối, $4$ bị $1, 2, 3$ chi phối, $5$ bị $1, 2$ chi phối, v.v.

### Bổ đề

Trong các bổ đề dưới đây, mặc định $u, v, w\ne s$

**Bổ đề 1:** $s$ là đỉnh chi phối của mọi đỉnh; bất kỳ đỉnh nào cũng là đỉnh chi phối của chính nó.

**Chứng minh:** Rõ ràng mọi đường đi từ $s$ đến $u$ đều phải đi qua hai đỉnh $s$ và $u$.

**Bổ đề 2:** Quan hệ chi phối thu được khi chỉ xét các đường đi đơn giống với quan hệ thu được khi xét tất cả các đường đi.

**Chứng minh:** Đối với một đường đi không đơn, ta đặt tập hợp tất cả các đỉnh đi qua giữa hai lần đi qua một đỉnh nào đó là $S$. Nếu xóa các đỉnh trong $S$ đi, ta có thể tương ứng mỗi đường đi không đơn với một đường đi đơn.

Trong $S$, các đỉnh nằm trên đường đi không đơn mà không nằm trên đường đi đơn chắc chắn không thể trở thành đỉnh chi phối, vì có ít nhất một đường đi đơn từ $s$ đến $u$ không chứa đỉnh đó; đồng thời các đỉnh nằm trên cả đường đi đơn và đường đi không đơn chỉ cần xét trên đường đi đơn là đủ.

Tóm lại, việc loại bỏ các đường đi không đơn không ảnh hưởng đến quan hệ chi phối.

**Bổ đề 3:** Nếu $u$ $dom$ $v$, $v$ $dom$ $w$, thì $u$ $dom$ $w$.

**Chứng minh:** Mọi đường đi qua $w$ chắc chắn phải đi qua $v$, mọi đường đi qua $v$ chắc chắn phải đi qua $u$, do đó mọi đường đi qua $w$ chắc chắn phải đi qua $u$, tức là $u \ dom \ w$.

**Bổ đề 4:** Nếu $u \ dom \ v$, $v \ dom\ u$, thì $u=v$.

**Chứng minh:** Giả sử $u \ne v$, khi đó bất kỳ đường đi nào tới $v$ đều đã đi qua $u$, đồng thời bất kỳ đường đi nào tới $u$ đều đã đi qua $v$, mâu thuẫn.

**Bổ đề 5:** Nếu $u \ne v \ne w$, $u \ dom \ w$ và $v \ dom \ w$, thì $u \ dom \ v$ hoặc $v \ dom \ u$.

**Chứng minh:** Xét một đường đi $s \rightarrow \dots \rightarrow u \rightarrow \dots \rightarrow v \rightarrow \dots \rightarrow w$. Nếu giữa $u$ và $v$ không tồn tại quan hệ chi phối, thì chắc chắn tồn tại một đường đi từ $s$ đến $v$ không đi qua $u$, tức là tồn tại một đường đi $s \rightarrow \dots \rightarrow v \rightarrow \dots \rightarrow w$ không qua $u$, mâu thuẫn với $u\ dom\ w$.

### Tìm quan hệ chi phối

#### Phương pháp xóa đỉnh

Một kết luận tương đương với định nghĩa: nếu sau khi ta xóa một đỉnh nào đó khỏi đồ thị, có một số đỉnh trở nên không thể đi tới được từ $s$, thì đỉnh bị xóa đó chi phối các đỉnh trở nên không thể đi tới này.

Do đó, ta chỉ cần thử xóa từng đỉnh rồi chạy DFS là được, độ phức tạp của thuật toán là $O(n^3)$. Dưới đây là phần code cốt lõi.

```cpp
// Giả sử đồ thị có n đỉnh, đỉnh bắt đầu s = 1
std::bitset<N> vis;
std::vector<int> edge[N];
std::vector<int> dom[N];

void dfs(int u, int del) {
  vis[u] = true;
  for (int v : edge[u]) {
    if (v == del or vis[v]) {
      continue;
    }
    dfs(v, del);
  }
}

void getdom() {
  for (int i = 2; i <= n; ++i) {
    vis.reset();
    dfs(1, i);
    for (int j = 1; j <= n; ++j) {
      if (!vis[j]) {
        dom[j].push_back(i);
      }
    }
  }
}
```

#### Phương pháp lặp luồng dữ liệu (Data-flow iteration)

Phương pháp lặp luồng dữ liệu cũng là một kiến thức ít gặp trong OI, ở đây xin giới thiệu sơ lược trước.

Phân tích luồng dữ liệu (Data-flow analysis) là một khái niệm trong nguyên lý trình biên dịch, dùng để phân tích cách dữ liệu luân chuyển trên các đường thực thi của chương trình; còn phương pháp lặp luồng dữ liệu là phương pháp lập phương trình trên các nút của lưu đồ chương trình và lặp liên tục để giải, qua đó tìm được giá trị luồng dữ liệu tại một số điểm của chương trình. Ở đây ta coi đồ thị có hướng như một lưu đồ chương trình.

Trong bài toán này, phương trình là:

$$
dom(u)=\{u\} \cup \left(\bigcap_{v\in pre(u)}{dom(v)}\right)
$$

Trong đó $pre(u)$ được định nghĩa là tập hợp các đỉnh tiền nhiệm (có cạnh nối trực tiếp tới $u$) của $u$. Phương trình này có thể suy ra từ Bổ đề 3.

Nói một cách dễ hiểu là tập các đỉnh chi phối của một đỉnh bằng giao của tập các đỉnh chi phối của tất cả các đỉnh tiền nhiệm của nó, rồi hợp với chính nó. Dựa theo phương trình này, ta lặp liên tục cập nhật tập đỉnh chi phối trên mỗi đỉnh cho đến khi đáp án không đổi nữa.

Để tăng hiệu quả, ta mong muốn ở mỗi vòng lặp, tất cả các đỉnh tiền nhiệm của đỉnh đang xét càng nhiều càng tốt đều đã thực hiện xong vòng lặp lần này, vì vậy ta cần dùng sắp xếp theo chiều sâu để thu được thứ tự hậu tố ngược (reverse post-order) của đồ thị và lặp theo thứ tự đó.

Dưới đây là cài đặt tham khảo phần code cốt lõi. Ở đây cần tiền xử lý tập đỉnh tiền nhiệm của mỗi đỉnh và thứ tự hậu tố ngược của đồ thị, nhưng vì đây không phải nội dung chính của bài viết nên không cung cấp cài đặt phần này.

```cpp
std::vector<int> pre[N];  // Các đỉnh tiền nhiệm của mỗi đỉnh
std::vector<int> ord;     // Thứ tự hậu tố ngược của đồ thị
std::bitset<N> dom[N];
std::vector<int> Dom[N];

void getdom() {
  std::bitset<N> universe;
  for (int i = 1; i <= n; ++i) {
    universe.set(i);
  }
  dom[1][1] = true;
  for (int i = 2; i <= n; ++i) {
    dom[i] = universe;
  }
  flag = true;
  while (flag) {
    flag = false;
    for (int u : ord) {
      if (u == 1) {
        continue;
      }
      std::bitset<N> tmp = universe;
      for (int v : pre[u]) {
        tmp &= dom[v];
      }
      tmp[u] = true;
      if (tmp != dom[u]) {
        dom[u] = tmp;
        flag = true;
      }
    }
  }
  for (int i = 2; i <= n; ++i) {
    for (int j = 1; j <= n; ++j) {
      if (dom[i][j]) {
        Dom[i].push_back(j);
      }
    }
  }
}
```

Không khó để thấy độ phức tạp của thuật toán trên là $O(n^2)$.

## Cây chi phối

Ở mục trước ta thấy rằng, ngoại trừ $s$, một đỉnh có ít nhất hai đỉnh chi phối là $s$ và chính nó.

Trong số các đỉnh chi phối của một đỉnh $u$ bất kỳ (trừ chính nó), ta gọi đỉnh $v$ gần $u$ nhất là **đỉnh chi phối trực tiếp** (immediate dominator) của $u$, ký hiệu là $idom(u) = v$. Rõ ràng ngoại trừ $s$ không có đỉnh chi phối trực tiếp, mỗi đỉnh đều có duy nhất một đỉnh chi phối trực tiếp.

Ta xét với mỗi đỉnh $u$ (trừ $s$), nối một cạnh có hướng từ $idom(u)$ tới $u$, khi đó tạo thành một đồ thị có hướng gồm $n$ đỉnh và $n - 1$ cạnh. Theo Bổ đề 3 và Bổ đề 4, quan hệ chi phối giữa các đỉnh khác nhau không thể tạo thành chu trình, nên các cạnh này không tạo thành chu trình, đồ thị thu được là một cây. Ta gọi cây này là **cây chi phối** (Dominator Tree) của đồ thị ban đầu.

## Xây dựng cây chi phối

### Tìm dựa vào tập dom

Hãy xét tập đỉnh chi phối của một đỉnh nào đó là $\{s_1, s_2, \dots, s_k\}$, khi đó chắc chắn tồn tại một đường đi $s \rightarrow \dots \rightarrow s_1 \rightarrow \dots \rightarrow s_2 \rightarrow \dots \rightarrow \dots \rightarrow s_k \rightarrow\dots \rightarrow u$. Rõ ràng đỉnh chi phối trực tiếp của $u$ là $s_k$. Do đó định nghĩa đỉnh chi phối trực tiếp tương đương với:

Đối với tập đỉnh chi phối $S$ của đỉnh $u$, nếu $v \in S$ thỏa mãn $\forall w \in S\setminus\{u,v\}, w\ dom \ v$, thì $idom(u)=v$.

Vì vậy, sau khi dùng các thuật toán nêu trên để thu được tập đỉnh chi phối của mỗi đỉnh, dựa vào định nghĩa trên ta có thể dễ dàng tìm được đỉnh chi phối trực tiếp của mỗi đỉnh, từ đó dựng được cây chi phối. Dưới đây là code tham khảo.

```cpp
std::bitset<N> dom[N];
std::vector<int> Dom[N];
int idom[N];

void getidom() {
  for (int u = 2; u <= n; ++u) {
    for (int v : Dom[u]) {
      std::bitset<N> tmp = (dom[v] & dom[u]) ^ dom[u];
      if (tmp.count() == 1 and tmp[u]) {
        idom[u] = v;
        break;
      }
    }
  }
  for (int u = 2; u <= n; ++u) {
    e[idom[u]].push_back(u);
  }
}
```

### Trường hợp đặc biệt trên cây

Rõ ràng cây chi phối của một đồ thị dạng cây chính là bản thân nó.

### Trường hợp đặc biệt trên DAG

DAG có một tính chất: khi giải theo thứ tự Topo, lời giải tìm được trước sẽ không bị ảnh hưởng bởi các lời giải sau. Lợi dụng điều này, ta có thể tìm nhanh cây chi phối của DAG.

???+ warning "Lưu ý"
    Điều đáng lưu ý là DAG ở đây chỉ được có một đỉnh bắt đầu; nếu có nhiều đỉnh bắt đầu, các đỉnh bị chi phối bởi các đỉnh bắt đầu sẽ xuất hiện tình trạng có nhiều cha trên cây chi phối, dẫn đến quan hệ chi phối không thể biểu diễn đơn giản bằng cây chi phối được.

**Bổ đề 6:** Trên đồ thị có hướng, $v\ dom\ u$ khi và chỉ khi $\forall w \in pre(u), v\ dom \ w$.

**Chứng minh:** Trước hết chứng minh điều kiện đủ. Xét bất kỳ đường đi nào từ $s$ đến $u$, nó chắc chắn phải đi qua một đỉnh $w \in pre(u)$, mà $v$ chi phối đỉnh này, nên bất kỳ đường đi nào từ $s$ đến $u$ cũng chắc chắn đi qua $v$, do đó ta có $v \ dom \ u$.

Tiếp theo là điều kiện cần. Nếu $\exists w\in pre(u)$ sao cho $v$ không chi phối $w$, thì chắc chắn có một đường đi không qua $v$ dạng $s \rightarrow \cdots \rightarrow w \rightarrow \cdots \rightarrow u$, do đó $v$ không chi phối $u$.

Ta nhận thấy đỉnh chi phối của $u$ chắc chắn là tổ tiên chung của tất cả các đỉnh tiền nhiệm của nó trên cây chi phối, vậy rõ ràng đỉnh chi phối trực tiếp của $u$ chính là LCA của tất cả các đỉnh tiền nhiệm trên cây chi phối. Xét việc dùng Binary Lifting để tìm LCA có thể hỗ trợ thêm từng đỉnh một, thuật toán trên rõ ràng là khả thi.

Dưới đây là cài đặt tham khảo:

```cpp
std::stack<int> sta;
std::vector<int> e[N], g[N],
    tree[N];  // g là đồ thị đảo của đồ thị gốc, tree là cây chi phối
int n, s, in[N], tpn[N], dep[N],
    idom[N];  // n là tổng số đỉnh, s là đỉnh bắt đầu, in là bậc vào
int fth[N][17];

void topo(int s) {
  sta.push(s);
  while (!sta.empty()) {
    int u = sta.top();
    sta.pop();
    tpn[++tot] = u;
    for (int v : e[u]) {
      --in[v];
      if (!in[v]) {
        sta.push(v);
      }
    }
  }
}

int lca(int u, int v) {
  if (dep[u] < dep[v]) {
    std::swap(u, v);
  }
  for (int i = 15; i >= 0; --i) {
    if (dep[fth[u][i]] >= dep[v]) {
      u = fth[u][i];
    }
  }
  if (u == v) {
    return u;
  }
  for (int i = 15; i >= 0; --i) {
    if (fth[u][i] != fth[v][i]) {
      u = fth[u][i];
      v = fth[v][i];
    }
  }
  return fth[u][0];
}

void build() {
  topo(s);
  for (int i = 1; i <= n; ++i)
    for (int j = 0; j <= 15; ++j) fth[i][j] = s;
  for (int i = 1; i <= n; ++i) {
    int u = tpn[i];
    if (g[u].size()) {
      int v = g[u][0];
      for (int j = 1, q = g[u].size(); j < q; ++j) {
        v = lca(v, g[u][j]);
      }
      tree[v].push_back(u);
      fth[u][0] = v;
      dep[u] = dep[v] + 1;
      for (int i = 1; i <= 15; ++i) {
        fth[u][i] = fth[fth[u][i - 1]][i - 1];
      }
    }
  }
}

```

### Thuật toán Lengauer–Tarjan

Thuật toán Lengauer–Tarjan là một trong những thuật toán nổi tiếng nhất để tìm cây chi phối, có thể tìm được cây chi phối của một đồ thị có hướng trong độ phức tạp thời gian $O(m\alpha(m, n))$. Thuật toán này đưa ra khái niệm **đỉnh bán chi phối** (semi-dominator), và thông qua đỉnh bán chi phối để hỗ trợ tìm ra đỉnh chi phối trực tiếp.

#### Quy ước

Trước hết, ta xuất phát từ $s$ thực hiện DFS trên đồ thị có hướng này, các đỉnh và cạnh đi qua tạo thành một cây $T$. Ta gọi các cạnh đã đi qua là cạnh cây, phần còn lại là cạnh ngoài cây; gọi $dfn(u)$ là thứ tự duyệt của đỉnh $u$ (duyệt tới thứ mấy); định nghĩa $u<v$ khi và chỉ khi $dfn(u) < dfn(v)$.

#### Đỉnh bán chi phối

Đỉnh bán chi phối của một đỉnh $u$ là đỉnh nhỏ nhất trong số các đỉnh $v$ thỏa mãn có một đường đi xuất phát từ $v$ tới $u$ mà trên đường đi đó mọi đỉnh (trừ $u, v$) đều lớn hơn $u$. Phát biểu một cách hình thức, đỉnh bán chi phối $sdom(u)$ của $u$ được định nghĩa là:

$sdom(u) = \min(v|\exists v=v_0 \rightarrow v_1 \rightarrow\dots \rightarrow v_k = u, \forall 1\le i\le k - 1, v_i > u)$

Ta nhận thấy đỉnh bán chi phối có một số tính chất hữu ích:

**Bổ đề 7:** Với mọi đỉnh $u$, $sdom(u) < u$.

**Chứng minh:** Theo định nghĩa không khó để thấy rằng cha của $u$ trên $T$ là $fa(u)$ cũng thỏa mãn điều kiện trở thành đỉnh bán chi phối, và $fa(u) < u$, do đó bất kỳ đỉnh nào lớn hơn $u$ đều không thể trở thành đỉnh bán chi phối của nó.

**Bổ đề 8:** Với mọi đỉnh $u$, $idom(u)$ là tổ tiên của $u$ trên $T$.

**Chứng minh:** Đường đi từ $s$ đến $u$ trên $T$ tương ứng với một đường đi trên đồ thị gốc, nên $idom(u)$ chắc chắn phải nằm trên đường đi này.

**Bổ đề 9:** Với mọi đỉnh $u$, $sdom(u)$ là tổ tiên của $u$ trên $T$.

**Chứng minh:** Giả sử $sdom(u)$ không phải tổ tiên của $u$, khi đó $sdom(u)$ không thể nối tới bất kỳ đỉnh nào có thứ tự $\mathrm{dfs}$ lớn hơn hoặc bằng $u$ (nếu không đỉnh đó phải nằm trong cây con của $sdom(u)$ chứ không phải cây con khác), mâu thuẫn.

**Bổ đề 10:** Với mọi đỉnh $u$, $idom(u)$ là tổ tiên của $sdom(u)$.

**Chứng minh:** Xét rằng ta có thể đi từ $s$ đến $sdom(u)$ rồi đi theo đường đi trong định nghĩa tới $u$. Theo định nghĩa, các đỉnh trên đường đi từ $sdom(u)$ đến $u$ đều không chi phối $u$, do đó $idom(u)$ chắc chắn là tổ tiên của $sdom(u)$.

**Bổ đề 11:** Với mọi đỉnh $u \ne v$ thỏa mãn $v$ là tổ tiên của $u$, thì hoặc $v$ là tổ tiên của $idom(u)$, hoặc $idom(u)$ là tổ tiên của $idom(v)$.

**Chứng minh:** Đối với bất kỳ đỉnh $w$ nào nằm giữa $v$ và $idom(v)$, theo định nghĩa đỉnh chi phối trực tiếp, chắc chắn tồn tại một đường đi từ $s$ đến $idom(v)$ rồi đến $v$ mà không đi qua $w$. Vì vậy các đỉnh $w$ này chắc chắn không phải là $idom(u)$, do đó $idom(u)$ hoặc là hậu duệ của $v$, hoặc là tổ tiên của $idom(v)$.

Dựa vào các bổ đề trên, ta có thể rút ra định lý sau:

**Định lý 1:** Đỉnh bán chi phối của một đỉnh $u$ là đỉnh nhỏ nhất trong số các đỉnh tiền nhiệm của $u$ và các đỉnh bán chi phối của mọi tổ tiên (lớn hơn $u$) trên $T$ của các đỉnh tiền nhiệm của $u$. Phát biểu một cách hình thức, $sdom(u)=\min(\{v|\exists v \rightarrow u, v < u \} \cup \{sdom(w) | w > u\ and\ \exists w \rightarrow \dots \rightarrow v \rightarrow u \})$.

**Chứng minh:** Đặt $x$ bằng vế phải của biểu thức trên.

Trước hết ta chứng minh $sdom(u) \le x$. Theo Bổ đề 7, ta biết mệnh đề này tương đương với việc chứng minh cả hai trường hợp trên đều thỏa mãn điều kiện trở thành đỉnh bán chi phối. Trường hợp $x$ là đỉnh tiền nhiệm của $u$ là hiển nhiên; đối với phần sau, ta xét việc ghép đường đi $x=v_0\rightarrow\dots\rightarrow v_j=w$ trong định nghĩa đỉnh bán chi phối với đường đi $w=v_j \rightarrow\dots\rightarrow v_k=v$ trên $T$ thỏa mãn $\forall i\in[j, k-1], v_i\ge w > u$ và cạnh $v \rightarrow u$, qua đó ta dựng được một đường đi thỏa mãn định nghĩa đỉnh bán chi phối.

Tiếp theo ta chứng minh $sdom(u)\ge x$. Xét đường đi $sdom(u)=v_0\rightarrow v_1 \rightarrow\dots\rightarrow v_k=u$ trong định nghĩa đỉnh bán chi phối của $u$. Không khó để thấy $k=1$ và $k > 1$ tương ứng với hai cách chọn trong định nghĩa. Nếu $k = 1$, thì tồn tại cạnh có hướng $sdom(u) \rightarrow u$, theo Bổ đề 7 là suy ra được; nếu $k>1$, gọi $j$ là số nhỏ nhất thỏa mãn $j \ge 1$ và $v_j$ là tổ tiên của $v_{k-1}$ trên $T$. Xét thấy $k$ thỏa mãn điều kiện trên nên một giá trị $j$ như vậy chắc chắn tồn tại.

Xét việc chứng minh $v_0 \rightarrow \dots \rightarrow v_j$ là một đường đi thỏa mãn điều kiện trở thành đỉnh bán chi phối của $v_j$, tức là chứng minh $\forall i \in [1, j), v_i>v_j$. Nếu không phải, gọi $i$ là số làm cho $v_i$ nhỏ nhất trong các số thỏa mãn $v_i < v_j$. Khi đó mọi đỉnh trên đường đi $v_i\rightarrow\dots\rightarrow v_j$ đều không nhỏ hơn $v_i$; theo tính chất của cây DFS, $v_i$ chắc chắn là tổ tiên của $v_j$, từ đó cũng là tổ tiên của $v_{k-1}$, điều này mâu thuẫn với tính nhỏ nhất của $j$. Do đó $sdom(v_j)\le sdom(u)$. Lại vì $x\le sdom(v_j)$, nên $sdom(u)\ge x$. Kết hợp với $sdom(u) \le x$ đã chứng minh trước đó, suy ra $x=sdom(u)$.

Dựa vào Định lý 1, ta có thể tìm được đỉnh bán chi phối của mỗi đỉnh. Không khó để nhận thấy nút thắt độ phức tạp khi tính đỉnh bán chi phối nằm ở trường hợp thứ hai, ta có thể tối ưu bằng DSU có trọng số, mỗi lần nén đường đi thì cập nhật giá trị nhỏ nhất là được.

```cpp
void dfs(int u) {
  dfn[u] = ++dfc;
  pos[dfc] = u;
  for (int i = h[0][u]; i; i = e[i].x) {
    int v = e[i].v;
    if (!dfn[v]) {
      dfs(v);
      fth[v] = u;
    }
  }
}

int find(int x) {
  if (fa[x] == x) {
    return x;
  }
  int tmp = fa[x];
  fa[x] = find(fa[x]);
  if (dfn[sdm[mn[tmp]]] < dfn[sdm[mn[x]]]) {
    mn[x] = mn[tmp];
  }
  return fa[x];
}

void getsdom() {
  dfs(1);
  for (int i = 1; i <= n; ++i) {
    mn[i] = fa[i] = sdm[i] = i;
  }
  for (int i = dfc; i >= 2; --i) {
    int u = pos[i], res = INF;
    for (int j = h[1][u]; j; j = e[j].x) {
      int v = e[j].v;
      if (!dfn[v]) {
        continue;
      }
      find(v);
      if (dfn[v] < dfn[u]) {
        res = std::min(res, dfn[v]);
      } else {
        res = std::min(res, dfn[sdm[mn[v]]]);
      }
    }
    sdm[u] = pos[res];
    fa[u] = fth[u];
  }
}

```

#### Tìm đỉnh chi phối trực tiếp

##### Chuyển thành DAG

Nhưng tôi vẫn không biết đỉnh bán chi phối có ích gì!

Ta xét việc thêm các cạnh có hướng $sdom(u) \rightarrow u$ với mỗi $u$ vào $T$. Theo Bổ đề 9, đồ thị mới $G$ thu được chắc chắn là một đồ thị có hướng không chu trình (DAG); lại theo Bổ đề 10, ta thấy việc thêm cạnh như vậy không làm thay đổi quan hệ chi phối, do đó ta đã chuyển đồ thị gốc thành một DAG, có thể dùng thuật toán ở phần trên để giải.

##### Giải thông qua đỉnh bán chi phối

Dựng thêm một đống đồ thị thì thiếu tinh tế quá!

**Định lý 2:** Với mọi đỉnh $u$, nếu mọi đỉnh $v$ trên đường đi từ $sdom(u)$ đến $u$ trên $T$ (không tính $sdom(u)$) đều thỏa mãn $sdom(v)\ge sdom(u)$, thì $idom(u) =sdom(u)$.

**Chứng minh:** Theo Bổ đề 10 ta biết $idom(u)$ là $sdom(u)$ hoặc tổ tiên của nó, do đó chỉ cần chứng minh $sdom(u) \ dom \ u$.

Xét một đường đi bất kỳ $P$ từ $s$ đến $u$, ta cần chứng minh $sdom(u)$ chắc chắn nằm trong $P$. Gọi $v$ là đỉnh cuối cùng trong $P$ thỏa mãn $v<sdom(u)$. Nếu $v$ không tồn tại thì tất yếu có $sdom(u)=idom(u) =s$; ngược lại gọi $w$ là đỉnh đầu tiên trong $P$ sau $v$ nằm trên đường đi từ $sdom(u)$ đến $u$ trong cây DFS.

Tiếp theo ta chứng minh $sdom(w)\le v <sdom(u)$. Xét đoạn đường đi $v = v_0 \rightarrow \dots v_k = w$ từ $v$ đến $w$ trên $P$, nếu không thỏa mãn, tức tồn tại $i\in[1, k- 1], v_i < w$. Khi đó chắc chắn tồn tại một chỉ số $j\in [i, k - 1]$ thỏa mãn $v_j$ là tổ tiên của $w$. Từ cách chọn $v$ ta biết $sdom(u)\le v_j$, suy ra $v_j$ cũng nằm trên đường đi từ $sdom(u)$ đến $u$ trong cây DFS, mâu thuẫn với định nghĩa của $w$. Do đó $sdom(w)\le v < sdom(u)$, kết hợp với điều kiện của định lý suy ra $w=sdom(u)$, tức là đường đi $P$ có chứa $sdom(u)$.

**Định lý 3:** Với mọi đỉnh $u$, trong tất cả các đỉnh trên đường đi từ $sdom(u)$ đến $u$ trên $T$ (không tính $sdom(u)$), đỉnh $v$ có đỉnh bán chi phối nhỏ nhất chắc chắn thỏa mãn $sdom(v)\le sdom(u)$ và $idom(v) = idom(u)$.

**Chứng minh:** Xét bản thân $u$ cũng thỏa mãn điều kiện của $v$, do đó $sdom(v)\le sdom(u)$.

Vì $idom(u)$ là tổ tiên của $v$ trên $T$, theo Bổ đề 11 suy ra $idom(u)$ cũng là tổ tiên của $idom(v)$, do đó chỉ cần chứng minh $idom(v)$ chi phối $u$.

Xét một đường đi bất kỳ $P$ từ $s$ đến $u$, ta cần chứng minh $idom(v)$ chắc chắn nằm trong $P$. Gọi $x$ là đỉnh cuối cùng trong $P$ thỏa mãn $x<idom(v)$. Nếu $x$ không tồn tại thì tất yếu có $idom(v)=s$; ngược lại gọi $y$ là đỉnh đầu tiên trong $P$ sau $x$ nằm trên đường đi từ $idom(v)$ đến $u$ trong cây DFS.

Tương tự cách chứng minh Định lý 2, ta có được $sdom(y) \le x$. Theo Bổ đề 10 có $sdom(y)\le x<idom(v) \le sdom(v)$. Đến đây, theo định nghĩa của $v$, ta thấy $y$ không thể là hậu duệ của $sdom(u)$; mặt khác, $y$ không thể vừa là hậu duệ của $idom(v)$ vừa là tổ tiên của $v$, nếu không đường đi dọc theo cây DFS từ $s$ đến $sdom(y)$, rồi đi theo $P$ đến $y$, cuối cùng đi theo cây DFS đến $v$ sẽ không đi qua $idom(v)$, mâu thuẫn với định nghĩa đỉnh chi phối. Do đó $y=idom(v)$, tức là $P$ có chứa $idom(v)$.

Từ hai định lý trên ta thu được mối quan hệ giữa $sdom(u)$ và $idom(u)$.

Gọi $v$ là đỉnh có $sdom(v)$ nhỏ nhất trong tất cả các đỉnh trên đường đi từ $sdom(u)$ đến $u$ trên $T$ (không tính $sdom(u)$), khi đó:

$$
idom(u) =
\left\{ 
\begin{aligned} 
& sdom(u), &\text{if}\ sdom(u) = sdom(v)
\\
&idom(v), &\text{otherwise}
\end{aligned}
\right.
$$

Chỉ cần chỉnh sửa nhẹ phần code tìm đỉnh bán chi phối ở trên là được.

```cpp
struct E {
  int v, x;
} e[MAX * 4];

int h[3][MAX * 2];

int dfc, tot, n, m, u, v;
int fa[MAX], fth[MAX], pos[MAX], mn[MAX], idm[MAX], sdm[MAX], dfn[MAX],
    ans[MAX];

void add(int x, int u, int v) {
  e[++tot] = {v, h[x][u]};
  h[x][u] = tot;
}

void dfs(int u) {
  dfn[u] = ++dfc;
  pos[dfc] = u;
  for (int i = h[0][u]; i; i = e[i].x) {
    int v = e[i].v;
    if (!dfn[v]) {
      dfs(v);
      fth[v] = u;
    }
  }
}

int find(int x) {
  if (fa[x] == x) {
    return x;
  }
  int tmp = fa[x];
  fa[x] = find(fa[x]);
  if (dfn[sdm[mn[tmp]]] < dfn[sdm[mn[x]]]) {
    mn[x] = mn[tmp];
  }
  return fa[x];
}

void tar(int st) {
  dfs(st);
  for (int i = 1; i <= n; ++i) {
    fa[i] = sdm[i] = mn[i] = i;
  }
  for (int i = dfc; i >= 2; --i) {
    int u = pos[i], res = INF;
    for (int j = h[1][u]; j; j = e[j].x) {
      int v = e[j].v;
      if (!dfn[v]) {
        continue;
      }
      find(v);
      if (dfn[v] < dfn[u]) {
        res = std::min(res, dfn[v]);
      } else {
        res = std::min(res, dfn[sdm[mn[v]]]);
      }
    }
    sdm[u] = pos[res];
    fa[u] = fth[u];
    add(2, sdm[u], u);
    u = fth[u];
    for (int j = h[2][u]; j; j = e[j].x) {
      int v = e[j].v;
      find(v);
      if (sdm[mn[v]] == u) {
        idm[v] = u;
      } else {
        idm[v] = mn[v];
      }
    }
    h[2][u] = 0;
  }
  for (int i = 2; i <= dfc; ++i) {
    int u = pos[i];
    if (idm[u] != sdm[u]) {
      idm[u] = idm[idm[u]];
    }
  }
}

```

## Bài tập ví dụ

### [Luogu P5180【Mẫu】Cây chi phối](https://www.luogu.com.cn/problem/P5180)

Có thể chỉ giải quan hệ chi phối và trong quá trình giải ghi lại mỗi đỉnh chi phối bao nhiêu đỉnh, hoặc cũng có thể dựng cây chi phối rồi tính `size` của từng nút.

Ở đây cung cấp code của cách giải sau.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/dom-tree/dom-tree_1.cpp"
    ```

### [ZJOI2012 灾难 (Thảm họa)](https://www.luogu.com.cn/problem/P2597)

Chỉ cần dựng cây chi phối trên DAG rồi tính `size` của từng nút là được.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/dom-tree/dom-tree_2.cpp"
    ```
