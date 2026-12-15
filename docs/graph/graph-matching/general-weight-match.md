author: accelsao, Henry-ZHR, yuhuoji

Trang này giới thiệu từ bài toán cặp ghép hoàn hảo trọng số cực đại trên đồ thị tổng quát đến bài toán cặp ghép trọng số cực đại trên đồ thị tổng quát (cặp ghép trọng số cực đại có thể chuyển thành cặp ghép hoàn hảo trọng số cực đại bằng cách thêm các cạnh có trọng số $0$).

## Kiến thức chuẩn bị

### Hoa (blossom)

Điểm khác biệt giữa cặp ghép trên đồ thị tổng quát và cặp ghép trên đồ thị hai phía là đồ thị tổng quát có thể tồn tại chu trình lẻ. Ta có thể xem chu trình chẵn như đồ thị hai phía.

Cách xử lý của thuật toán cây nở hoa (Blossom Algorithm) là khi gặp một chu trình lẻ thì co nó lại thành một **hoa (Blossom)**, và đặt tất cả các đỉnh trong hoa thành đỉnh chẵn. Vì mọi đỉnh trên hoa đều có thể trở thành đỉnh chẵn, nên ta có thể co trực tiếp toàn bộ hoa thành một đỉnh chẵn. Lưu ý rằng một hoa có thể chứa các hoa khác.

Điều này cũng có thể được chuyển thành quy hoạch tuyến tính và bài toán đối ngẫu, nhưng cần có một số xử lý đối với hoa.

### Nhãn đỉnh (vertex labeling) và cạnh bằng (Equality Edge)

Định nghĩa $z_u$ là nhãn đỉnh (vertex labeling) của đỉnh $u$, mang ý nghĩa tương tự như nhãn đỉnh được định nghĩa trong thuật toán $KM$. Định nghĩa cạnh $e(u,v)$ là "cạnh bằng" khi và chỉ khi tổng nhãn của đỉnh $u$ và đỉnh $v$ bằng trọng số của cạnh $e$ ($z_u + z_v = w(e)$), khi đó nhãn của cạnh là $z_e = z_u + z_v − w(e) = 0$.

## Quy hoạch tuyến tính của cặp ghép hoàn hảo trọng số cực đại trên đồ thị tổng quát

### Định nghĩa

Vì một hoa có ít nhất ba đỉnh và sau khi co hoa sẽ trở thành một đỉnh. Gọi $O$ là tập hợp các tập con có kích thước lẻ $\geq 3$ (bao gồm tất cả các hoa), $\gamma(S)$ biểu thị các cạnh nằm bên trong tập $S$.

$$
\begin{aligned}
& \text{Đặt } S\subseteq V \\
& \gamma(S)=\{(u,v)\in E:u\in S,v\in S\} \\
& O=\{B\subseteq V:|B|\text{ là số lẻ và }|B|\geq3\} \\
\end{aligned}
$$

### Bài toán đối ngẫu

???+ note "Bài toán gốc"
    $$
    \begin{aligned}
    & \max\sum_{e\in E}w(e)x_e \\
    & \text{Ràng buộc:} \\
    & x(\delta(u))=1:\forall u\in V \\
    & x(\gamma(B))\leq\lfloor\frac{|B|}{2}\rfloor:\forall B\in O \\
    & x_e\geq0:\forall e\in E \\
    \end{aligned}
    $$

Sau đó thông qua phương pháp nguyên thủy - đối ngẫu (Primal-Dual) chuyển bài toán thành bài toán đối ngẫu.

???+ note "Bài toán đối ngẫu"
    $$
    \begin{aligned}
    & \min\sum_{u\in V}z_u+\sum_{B\in O}\left\lfloor\frac{|B|}{2}\right\rfloor z_B \\
    & \text{Ràng buộc:} \\
    & z_B\geq0:\forall B\in O \\
    & z_e\geq0:\forall e\in E \\
    & \text{Đặt } e=(u,v)\text{, ở đây} \\
    & \begin{array}{lll}
    z_e & = & z_u + z_v - w(e) + \sum_{\substack{B \in O \\ u,v \in \gamma(B)}} z_B
    \end{array}
    \end{aligned}
    $$

Các cạnh có $x_e=1$ là cạnh ghép, các cạnh có $x_e=0$ là cạnh không ghép. Tương tự như đồ thị hai phía, ta phải thỏa mãn $x_e\in\{0,1\}:\forall e\in E$. Do đó, khi đạt được cặp ghép hoàn hảo trọng số cực đại, tất cả các cạnh ghép phải là **cạnh bằng**.

Khác với đồ thị hai phía, đồ thị tổng quát có thêm $z_B$ cần xử lý. Dưới đây ta sẽ xem xét khi nào thì $z_B$ lớn hơn $0$.

Có thể thấy, cố gắng giữ cho $z_B=0$ là cách làm tốt nhất, nhưng khi bất đắc dĩ vẫn phải để $z_B>0$. Khi $x(\gamma(B)) = \left\lfloor \dfrac{|B|}2 \right\rfloor \text{ và } x(\delta(B)) = 1$, ta chỉ cần cho $z_B>0$. Bởi vì ngoài trường hợp này ra, việc $z_B>0$ là vô nghĩa.

Theo điều kiện bù lỏng, ta có mối quan hệ tương ứng sau:

-   Đối với cạnh $e$ được chọn, bắt buộc có $z_e=0$.

    $$
    x_e>0 \longrightarrow z_e=0,\quad \forall e\in E
    $$

-   Đối với tập *B* được chọn, $z_B>0 \longrightarrow x(\gamma(B))= \left\lfloor \dfrac{|B|}2 \right\rfloor$, tức là mọi tập $B$ có $z_B>0$ đều được chọn một nửa số cạnh theo kích thước tập hợp, nghĩa là tập $B$ là một hoa, và chọn một cạnh trong hoa để tăng cặp ghép. Đồng thời, ta thêm một điều kiện: $x(\delta(B))=1$, tức là chỉ khi hoa $B$ nối ra ngoài đúng một cạnh thì $z_B>0$ mới có ý nghĩa.

    $$
    z_B>0 \longrightarrow x(\gamma(B))=\left\lfloor\frac{|B|}2\right\rfloor, x(\delta(B))=1\quad \forall B\in O
    $$

Với khái niệm "**cạnh bằng**", kết hợp với thuật toán cây nở hoa trước đó: liên tục mở rộng bằng đường tăng tạo thành từ "cạnh bằng", do các cạnh dùng để mở rộng đều là "cạnh bằng", nên cặp ghép hoàn hảo trọng số cực đại thu được cuối cùng vẫn hoàn toàn là "cạnh bằng".

### Xử lý vấn đề về hoa

Khi gặp hoa, cần co nó thành một đỉnh chẵn. Đặt tất cả các đỉnh trong hoa thành đỉnh chẵn và cho $z_B=0$.

Do sau khi co hoa sẽ lưu hoa lại và chỉ bung ra khi thỏa mãn một số điều kiện nhất định, nên không thể dùng cách trước đây để ghi lại hoa.

Nếu không có giải thích đặc biệt, các đỉnh được đề cập trước đó đều bao gồm các đỉnh chẵn được tạo thành do co hoa.

Do hoa cũng có thể được co thành đỉnh và đưa vào hàng đợi, và số lượng hoa là không cố định, nên không thể duyệt từng đỉnh để kiểm tra xem có đường tăng hay không như trước đây. Do đó, khi tìm kiếm theo chiều rộng (BFS), bắt buộc phải đưa tất cả các đỉnh chưa ghép vào hàng đợi.

Điều này sẽ tạo ra nhiều cây xen kẽ cùng một lúc.

### Bốn bước của thuật toán

Thuật toán này có thể chia thành bốn bước.

1.  GROW (cạnh bằng): Dùng "cạnh bằng" để xây dựng cây xen kẽ.
2.  AUGMENT (tăng cặp ghép): Tìm đường tăng và mở rộng cặp ghép.
3.  SHRINK (co hoa): Co hoa thành một đỉnh.
4.  EXPAND (mở hoa): Bung hoa ra.

![general-weight-match-1](images/general-weight-match-1.svg)

Trong giai đoạn AUGMENT, vì tất cả các đỉnh chưa ghép đều nằm trên các cây xen kẽ khác nhau, nên khi mở rộng mà hai đỉnh chẵn của hai cây xen kẽ nối với nhau, điều đó biểu thị đã tìm thấy một đường tăng.

### Không tìm thấy cạnh bằng để mở rộng

Tương tự như đồ thị hai phía, cũng sẽ gặp vấn đề không tìm thấy "cạnh bằng" để mở rộng. Lúc này cần phải điều chỉnh nhãn đỉnh (vertex labeling).

### Điều chỉnh VERTEX LABELING

Nhãn đỉnh vẫn phải duy trì tính chất lớn hơn hoặc bằng, đồng thời không được làm thay đổi các "cạnh bằng" hiện có, và phải giữ cho $z_B$ nhỏ nhất có thể.

???+ note "Định nghĩa ký hiệu đỉnh chẵn, lẻ"
    Dùng $u^−$ để biểu thị $u$ là đỉnh lẻ trên cây xen kẽ.  
    Dùng $u^+$ để biểu thị $u$ là đỉnh chẵn trên cây xen kẽ.  
    Dùng $u^\varnothing$ để biểu thị $u$ không nằm trên bất kỳ cây xen kẽ nào.  
    Tất cả các $B$ được nhắc đến sau đây mặc định là hoa, đồng thời đại diện cho đỉnh sau khi co hoa.  
    Hoa cũng có thể phân thành hoa lẻ và hoa chẵn, do đó cũng áp dụng các ký hiệu $B^+$, $B^−$, $B^\varnothing$, v.v.

Giả sử hiện tại có r cây xen kẽ $T_i=(U_{t_i},V_{t_i}):1\leq i\leq r$, đặt

$$
\begin{aligned}
d1 &= \min(\{z_e : e = (u^+,v^\varnothing)\}) \\
d2 &= \min(\{z_e : e = (u^+,v^+), ~ u^+ \in T_i, ~ v^+ \in T_j, ~ i \neq j\}) / 2 \\
d3 &= \min(\{z_{B^-} : B^- \in O\}) / 2
\end{aligned}
$$

Lưu ý ở đây *B* là đỉnh sau khi co hoa, nên có thể có tính chẵn lẻ.

Đặt $d=min(d1,d2,d3)$, thực hiện

$$
\begin{aligned}
z_{u^+} - &= d \\
z_{v^-} + &= d \\
z_{B^+} + &= 2d \\
z_{B^-} - &= 2d \\
\end{aligned}
$$

Nếu xuất hiện $z_B=0(d=d3)$, để tránh trường hợp $z_B<0$, cần phải bung hoa này ra (EXPAND).
Sau khi bung hoa chỉ giữ lại đường đi xen kẽ trong hoa, và đặt các đỉnh trong hoa không nằm trên đường đi xen kẽ thành chưa thăm ($\varnothing$).

Như vậy đã tạo ra được một (hoặc nhiều) cạnh bằng, các cạnh bằng hiện có vẫn giữ nguyên, duy trì được tính chất $z_e\geq0:\forall e\in E$, và tăng $z_B$ ở mức tối thiểu, có thể tiếp tục tìm đường tăng.

## Cặp ghép trọng số cực đại trên đồ thị tổng quát

Phần trên tìm cặp ghép hoàn hảo trọng số cực đại; để tìm cặp ghép trọng số cực đại cần thêm một ràng buộc cho nhãn đỉnh (vertex labeling): đối với tất cả các đỉnh đã ghép $u$, $z_u>0$.

Khi bắt đầu đặt tất cả $z_u=max(\{w(e):e\in E\})/2$.

Các đỉnh có nhãn đỉnh bằng $0$ cuối cùng sẽ trở thành các đỉnh chưa ghép.

### Mã nguồn tham khảo

Ở đây để thuận tiện cho việc cài đặt, ta nhân trọng số cạnh với $2$ để tính giá trị $z_e$, như vậy sẽ không xuất hiện sai số dấu phẩy động.

???+ note "Lưu trữ"
    ```cpp
    constexpr int INF = INT_MAX;
    constexpr int MAXN = 400;
    
    struct edge {
      int u, v, w;
    
      // Biểu thị (u,v) là một cạnh có trọng số là w
      edge() {}
    
      edge(int u, int v, int w) : u(u), v(v), w(w) {}
    };
    
    int n, n_x;
    // Có n đỉnh, đánh số từ 1 ~ n
    // n_x biểu thị số lượng đỉnh hiện tại cộng với số lượng hoa, đánh số từ n+1 đến
    // n_x là các nút hoa
    edge g[MAXN * 2 + 1][MAXN * 2 + 1];
    // Đồ thị được lưu bằng ma trận kề, vì có tối đa n-1 hoa nên kích thước là
    // MAXN*2+1
    vector<int> flower[MAXN * 2 + 1];
    // flower[b] ghi lại các đỉnh có trong hoa b
    // Cách ta ghi lại các đỉnh trong hoa là chỉ ghi lại hoa lớp ngoài cùng bên
    // trong hoa đó
    ```

Dưới đây là ví dụ về hoa lồng nhau.

![general-weight-match-2](images/general-weight-match-2.svg)

Trong đó $\{ 6, 5, 8\} \in b1,\{ b1, 4, 3, 2, 11, 10, 9\} \in b2$. Lưu trữ là:

```text
flower[b2] = {b1, 4, 3, 2, 11, 10, 9} 
flower[b1] = {6, 5, 8}
```

![general-weight-match-3](images/general-weight-match-3.svg)

```text
flower[b2] = {9, b1, 4, 3, 2, 11, 10} 
flower[b1] = {5, 8, 6}
```

```cpp
int lab[MAXN * 2 + 1];
// lab[u] dùng để ghi lại z_u, lab[b] dùng để ghi lại z_B
int match[MAXN * 2 + 1], slack[MAXN * 2 + 1], st[MAXN * 2 + 1],
    pa[MAXN * 2 + 1];
// match[x]=y biểu thị (x,y) là cạnh ghép, ở đây x, y có thể là hoa
// slack[x]=u biểu thị z(x,u) là cạnh nhỏ nhất trong tất cả các cạnh kề với x
// st[x]=b biểu thị hoa chứa nút x là b. Nếu x=b và b<=n thì biểu thị x
// là một nút bình thường (không thuộc bất kỳ hoa nào). pa[v]=u biểu thị trong
// cây xen kẽ, nút cha của nút v là u
int flower_from[MAXN * 2 + 1][MAXN + 1], S[MAXN * 2 + 1], vis[MAXN * 2 + 1];
/*
flower_from[b][x]=xs biểu thị hoa con lớn nhất của b chứa x là xs
x là một đỉnh bên trong b, xs là một hoa hoặc một đỉnh bên trong b, đồng thời
x=xs hoặc x là một trong các đỉnh của xs
*/
// S[u]={-1:chưa thăm 0:đỉnh chẵn 1:đỉnh lẻ}
// vis chỉ dùng để kiểm tra đã đi qua chưa khi tìm lca
queue<int> q;
// queue dùng để BFS tìm đường tăng
```

![general-weight-match-4](images/general-weight-match-4.svg)

```text
flower_from[b2][6] = b1 
flower_from[b2][5] = b1 
flower_from[b2][9] = 9 
flower_from[b1][6] = 6 
v.v.
```

```cpp
int e_delta(const edge &e) {
  // Tính ze, để thuận tiện trước tiên nhân đôi trọng số của tất cả các cạnh
  // Tính trực tiếp giá trị e_delta bên trong hoa sẽ dẫn đến sai sót
  return lab[e.u] + lab[e.v] - g[e.u][e.v].w * 2;
}

void update_slack(int u, int x) {
  // Dùng u để cập nhật giá trị của slack[x]
  if (!slack[x] || e_delta(g[u][x]) < e_delta(g[slack[x]][x])) {
    slack[x] = u;
  }
}

void set_slack(int x) {
  // Tính giá trị của slack[x], slack[x]=0 biểu thị x là nút trong cây xen kẽ
  slack[x] = 0;
  for (int u = 1; u <= n; ++u) {
    if (g[u][x].w > 0 && st[u] != x && S[st[u]] == 0) {
      update_slack(u, x);
    }
  }
}
```

```cpp
void q_push(int x) {
  // Đẩy x vào queue, ta quy định queue không thể push trực tiếp một hoa
  if (x <= n)
    q.push(x);
  else {
    // Nếu muốn push hoa thì phải thêm tất cả các đỉnh đồ thị gốc bên trong hoa
    // vào queue
    for (size_t i = 0; i < flower[x].size(); i++) {
      q_push(flower[x][i]);
    }
  }
}

void set_st(int x, int b) {
  // Đặt hoa chứa x là b
  st[x] = b;
  if (x > n) {
    // Nếu x cũng là hoa thì phải đặt hoa chứa các đỉnh bên trong x thành b
    for (size_t i = 0; i < flower[x].size(); ++i) {
      set_st(flower[x][i], b);
    }
  }
}
```

```cpp
int get_pr(int b, int xr) {
  // xr là một đỉnh trong flower[b], giá trị trả về pr là vị trí của nó
  // Để thuận tiện cho chương trình chạy, ta cho flower[b][0]~flower[b][pr] là
  // đường đi xen kẽ trong hoa
  int pr = find(flower[b].begin(), flower[b].end(), xr) - flower[b].begin();
  if (pr % 2 == 1) {
    // Kiểm tra vị trí của nó trong hoa, nếu flower[b][0]~flower[b][pr] không
    // phải đường đi xen kẽ thì đảo ngược toàn bộ hoa, tính lại pr để
    // flower[b][0]~flower[b][pr] là đường đi xen kẽ trong hoa
    reverse(flower[b].begin() + 1, flower[b].end());
    return (int)flower[b].size() - pr;
  } else
    return pr;
}
```

![general-weight-match-5](images/general-weight-match-5.svg)

Nếu dùng `get_pr(b2,11)`, `flower[b2]` sẽ trở thành `{9,10,11,2,3,4,b1}`, và trả về 2.

Nếu dùng `get_pr(b2,2)`, `flower[b2]` sẽ trở thành `{9,b1,4,3,2,11,10}`, và trả về 4.

```cpp
void set_match(int u, int v) {
  // Đặt u và v làm cạnh ghép, u và v có thể là hoa
  match[u] = g[u][v].v;
  if (u > n) {
    // Nếu u là hoa
    edge e = g[u][v];
    int xr =
        flower_from[u][e.u];  // Tìm xem e.u nằm trên hoa nào trong flower[u]
    int pr = get_pr(
        u, xr);  // Tìm vị trí của xr và cho 0~pr làm đường đi xen kẽ trong hoa
    for (int i = 0; i < pr; ++i) {  // Đảo ngược cạnh ghép và cạnh không ghép
                                    // trên đường đi xen kẽ trong hoa
      set_match(flower[u][i], flower[u][i ^ 1]);
    }
    set_match(xr, v);  // Đặt (xr,v) làm cạnh ghép
    rotate(flower[u].begin(), flower[u].begin() + pr, flower[u].end());
    // Cuối cùng đặt pr làm đế hoa, vì cách lưu hoa là flower[u][0] sẽ là đế hoa
    // của u nên cần rotate flower[u][pr] lên đầu tiên
  }
}

void augment(int u, int v) {
  // Tăng cặp ghép cho toàn bộ u và tổ tiên của u, đồng thời đặt (u,v) làm cạnh
  // ghép
  for (;;) {
    int xnv = st[match[u]];
    set_match(u, v);
    if (!xnv) return;
    set_match(xnv, st[pa[xnv]]);
    u = st[pa[xnv]];
    v = xnv;
  }
}

int get_lca(int u, int v) {
  // Tìm lca của u, v trên cây xen kẽ
  static int t = 0;
  for (++t; u || v; swap(u, v)) {
    if (u == 0) continue;
    if (vis[u] == t) return u;
    vis[u] = t;  // Cách này giúp không cần xóa mảng vis
    u = st[match[u]];
    if (u) u = st[pa[u]];
  }
  return 0;
}
```

???+ note "Thêm một hoa lẻ"
    ```cpp
    void add_blossom(int u, int lca, int v) {
      // Co hoa gồm u, v, lca thành một đỉnh b
      // lca của u, v trên cây xen kẽ chính là đế hoa
      int b = n + 1;
      while (b <= n_x && st[b]) ++b;
      if (b > n_x) ++n_x;
      // Tìm chỉ số của hoa chưa được sử dụng hiện tại
      lab[b] = 0;             // Đặt zB=0
      S[b] = 0;               // Toàn bộ hoa là một đỉnh chẵn
      match[b] = match[lca];  // Đặt cạnh ghép của hoa là cạnh ghép của đế hoa
      flower[b].clear();
      flower[b].push_back(lca);
      for (int x = u, y; x != lca; x = st[pa[y]]) {
        flower[b].push_back(x);
        y = st[match[x]];
        flower[b].push_back(y);
        q_push(y);
      }
      reverse(flower[b].begin() + 1, flower[b].end());
      for (int x = v, y; x != lca; x = st[pa[y]]) {
        flower[b].push_back(x);
        y = st[match[x]];
        flower[b].push_back(y);
        q_push(y);
      }
      // Tất cả các đỉnh trong b được thêm vào flower[b] theo vòng tròn, và đặt đế
      // hoa làm phần tử đầu tiên
      set_st(b, b);  // Đặt hoa chứa tất cả các phần tử trong toàn bộ hoa là b
      for (int x = 1; x <= n_x; ++x) {
        g[b][x].w = 0;
        g[x][b].w = 0;
      }
      for (int x = 1; x <= n; ++x) {
        flower_from[b][x] = 0;
      }
      for (size_t i = 0; i < flower[b].size(); ++i) {
        int xs = flower[b][i];
        for (int x = 1; x <= n_x; ++x) {
          // Đặt cạnh kề giữa b và x là cạnh có e_delta nhỏ nhất trong các cạnh nối
          // giữa bên trong b và x
          if (g[b][x].w == 0 || e_delta(g[xs][x]) < e_delta(g[b][x])) {
            g[b][x] = g[xs][x];
            g[x][b] = g[x][xs];
          }
        }
        for (int x = 1; x <= n; ++x) {
          if (flower_from[xs][x]) {
            // Nếu đỉnh xs bên trong b có chứa x
            // thì flower_from[b][x] sẽ là xs
            flower_from[b][x] = xs;
          }
        }
      }
      set_slack(b);
      // Cuối cùng bắt buộc phải thiết lập giá trị slack của b
    }
    ```

???+ note "Bung hoa"
    ```cpp
    void expand_blossom(int b) {
      // Khi b là hoa lẻ và zB=0, bắt buộc phải bung b ra
      // Vì chỉ bung b thôi nên nếu bên trong b có chứa các hoa khác
      // thì không cần phải bung chúng ra
      for (size_t i = 0; i < flower[b].size(); ++i) {
        set_st(flower[b][i], flower[b][i]);
        // Trước tiên đặt hoa chứa mỗi phần tử trong flower[b] thành chính nó
      }
      int xr = flower_from[b][g[b][pa[b]].u];
      // xr biểu thị nút cha mẹ của b trên đường đi xen kẽ nằm trên hoa nào trong
      // flower[b]
      int pr = get_pr(
          b, xr);  // Tìm vị trí của xr và cho 0~pr làm đường đi xen kẽ trong hoa
      for (int i = 0; i < pr; i += 2) {
        // Tách đường đi xen kẽ ra vào cây xen kẽ
        // và đẩy các đỉnh chẵn trên đường đi xen kẽ vào queue
        int xs = flower[b][i];
        int xns = flower[b][i + 1];
        pa[xs] = g[xns][xs].u;
        S[xs] = 1;
        S[xns] = 0;
        slack[xs] = 0;
        set_slack(xns);
        q_push(xns);
      }
      S[xr] = 1;  // Lúc này xr sẽ là đỉnh lẻ hoặc hoa lẻ
      pa[xr] = pa[b];
      for (size_t i = pr + 1; i < flower[b].size(); ++i) {
        // Đặt tất cả các đỉnh trong hoa không còn trên đường đi xen kẽ thành chưa
        // thăm
        int xs = flower[b][i];
        S[xs] = -1;
        set_slack(xs);
      }
      st[b] = 0;
    }
    ```

???+ note "Thử tăng cặp ghép qua một cạnh bằng"
    ```cpp
    bool on_found_edge(const edge &e) {
      // Khi BFS tìm thấy một cạnh bằng e
      // cần xử lý nó như sau
      // Ở đây u chắc chắn là đỉnh chẵn
      int u = st[e.u], v = st[e.v];
      if (S[v] == -1) {
        // v là nút chưa thăm
        pa[v] = e.u;
        S[v] = 1;
        int nu = st[match[v]];
        slack[v] = 0;
        slack[nu] = 0;
        S[nu] = 0;
        q_push(nu);
      } else if (S[v] == 0) {
        // v là đỉnh chẵn
        int lca = get_lca(u, v);
        if (!lca) {  // lca=0 biểu thị u, v nằm trên các cây xen kẽ khác nhau, có
                     // đường tăng
          augment(u, v);
          augment(v, u);
          return true;  // Tìm thấy đường tăng
        } else
          add_blossom(u, lca, v);
        // Nếu không u, v nằm trên cùng một cây thì sẽ là một hoa, cần co hoa
      }
      return false;
    }
    ```

???+ note "Tăng cặp ghép"
    ```cpp
    bool matching() {
      memset(S + 1, -1, sizeof(int) * n_x);
      memset(slack + 1, 0, sizeof(int) * n_x);
      q = queue<int>();  // Làm rỗng queue
      for (int x = 1; x <= n_x; ++x) {
        if (st[x] == x && !match[x]) {
          // Thêm tất cả các đỉnh chưa ghép vào queue, và đặt làm đỉnh chẵn
          pa[x] = 0;
          S[x] = 0;
          q_push(x);
        }
      }
      if (q.empty()) return false;  // Tất cả các đỉnh đều đã có cặp ghép
      for (;;) {
        while (q.size()) {
          // BFS
          int u = q.front();
          q.pop();
          if (S[st[u]] == 1) continue;
          for (int v = 1; v <= n; ++v) {
            if (g[u][v].w > 0 && st[u] != st[v]) {
              if (e_delta(g[u][v]) == 0) {
                if (on_found_edge(g[u][v])) return true;
              } else
                update_slack(u, st[v]);
            }
          }
        }
        // Sửa đổi giá trị lab
        int d = INF;
        for (int u = 1; u <= n; ++u) {
          // Điều này để ngăn chặn trường hợp lab<0 xảy ra
          // Chỉ cần có bất kỳ lab[u]=0 nào thì kết thúc chương trình
          if (S[st[u]] == 0) d = min(d, lab[u]);
        }
        for (int b = n + 1; b <= n_x; ++b) {
          if (st[b] == b && S[b] == 1) d = min(d, lab[b] / 2);
        }
        for (int x = 1; x <= n_x; ++x)
          if (st[x] == x && slack[x]) {
            if (S[x] == -1)
              d = min(d, e_delta(g[slack[x]][x]));
            else if (S[x] == 0)
              d = min(d, e_delta(g[slack[x]][x]) / 2);
          }
        for (int u = 1; u <= n; ++u) {
          if (S[st[u]] == 0) {
            if (lab[u] == d) return false;
            // Nếu lab[u]=0 thì kết thúc trực tiếp chương trình
            lab[u] -= d;
          } else if (S[st[u]] == 1)
            lab[u] += d;
        }
        for (int b = n + 1; b <= n_x; ++b) {
          if (st[b] == b) {
            if (S[st[b]] == 0)
              lab[b] += d * 2;
            else if (S[st[b]] == 1)
              lab[b] -= d * 2;
          }
        }
        q = queue<int>();  // Làm rỗng queue
        for (int x = 1; x <= n_x; ++x) {
          // Kiểm tra xem có đường tăng nào được tạo ra không
          if (st[x] == x && slack[x] && st[slack[x]] != x &&
              e_delta(g[slack[x]][x]) == 0)
            if (on_found_edge(g[slack[x]][x])) return true;
        }
        for (int b = n + 1; b <= n_x; ++b) {
          // Thao tác EXPAND, bung tất cả các hoa lẻ có lab[b]=0
          if (st[b] == b && S[b] == 1 && lab[b] == 0) expand_blossom(b);
        }
      }
      return false;
    }
    ```

???+ note "Hàm chính"
    ```cpp
    pair<long long, int> weight_blossom() {
      // Hàm chính, ban đầu khởi tạo trước
      memset(match + 1, 0, sizeof(int) * n);
      n_x = n;  // Ban đầu chưa có hoa nào
      int n_matches = 0;
      long long tot_weight = 0;
      for (int u = 0; u <= n; ++u) {
        // Trước tiên đặt hoa chứa chính mình là chính mình
        st[u] = u;
        flower[u].clear();
      }
      int w_max = 0;
      for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v) {
          // Khi u là một đỉnh, đỉnh được chứa bên trong chỉ có chính nó
          flower_from[u][v] = (u == v ? u : 0);
          w_max = max(w_max, g[u][v].w);
          // Tìm trọng số cạnh lớn nhất
        }
      for (int u = 1; u <= n; ++u) lab[u] = w_max;
      // Cho tất cả lab = trọng số cạnh lớn nhất
      // Vì cài đặt ở đây dùng trọng số cạnh nhân đôi để tính giá trị ze nên không
      // cần chia đôi
      while (matching()) ++n_matches;
      for (int u = 1; u <= n; ++u)
        if (match[u] && match[u] < u) tot_weight += g[u][match[u]].w;
      return make_pair(tot_weight, n_matches);
    }
    ```

???+ note "Khởi tạo"
    Rất quan trọng, nhất định phải khởi tạo trước khi sử dụng
    
    ```cpp
    void init_weight_graph() {
      // Trước khi nhập các cạnh vào đồ thị bắt buộc phải khởi tạo
      // Vì là cặp ghép trọng số cực đại nên đặt các cạnh không tồn tại bằng 0
      for (int u = 1; u <= n; ++u)
        for (int v = 1; v <= n; ++v) g[u][v] = edge(u, v, 0);
    }
    ```

## Phân tích độ phức tạp

Mỗi hoa trong một lần BFS chỉ bị co hoa hoặc bung hoa một lần. Độ phức tạp thời gian của mỗi lần co hoa hoặc bung hoa là $O(|V|)$. Tổng cộng có tối đa $O(|V|)$ hoa, nên việc xử lý hoa tốn thời gian $O(|V|^2)$. Còn BFS tốn độ phức tạp thời gian $O(|V| + |E|)$. Do đó, tìm đường tăng tốn độ phức tạp thời gian $O(|V| + |E|) + O(|V|^2) = O(|V|^2)$.

Thực hiện tối đa $|V|$ lần BFS. Vì vậy, tổng độ phức tạp thời gian là $O(|V|^3)$.

## Bài tập

-   [UOJ #81. 一般图最大权匹配](https://uoj.ac/problem/81)

## Tài liệu tham khảo

1.  [Kolmogorov, Vladimir (2009), "Blossom V: A new implementation of a minimum cost perfect matching algorithm"](http://pub.ist.ac.at/~vnk/papers/BLOSSOM5.html)
2.  [从匈牙利算法到带权带花树——详解对偶问题在图匹配上的应用](https://www.luogu.com.cn/blog/potassium/solution-p6699)
