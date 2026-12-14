## Khái niệm

### Lát cắt

Đối với một mạng luồng $G=(V,E)$, lát cắt được định nghĩa là một **cách phân hoạch tập đỉnh**: chia toàn bộ các đỉnh thành hai tập $S$ và $T=V-S$, trong đó đỉnh nguồn $s\in S$ và đỉnh đích $t\in T$.

### Dung lượng của lát cắt

Ta định nghĩa dung lượng $c(S,T)$ của lát cắt $(S,T)$ là tổng dung lượng của tất cả các cạnh đi từ $S$ sang $T$, tức là $c(S,T)=\sum_{u\in S,v\in T}c(u,v)$. Tất nhiên, ta cũng có thể ký hiệu $c(S,T)$ là $c(s,t)$.

### Lát cắt cực tiểu

Lát cắt cực tiểu là việc tìm một lát cắt $(S,T)$ sao cho dung lượng $c(S,T)$ của lát cắt là nhỏ nhất.

## Chứng minh

### Định lý luồng cực đại - lát cắt cực tiểu

Xem mục Định lý luồng cực đại - lát cắt cực tiểu ở trang [Luồng cực đại](max-flow.md).

## Mã nguồn

### Lát cắt cực tiểu

Thông qua **Định lý luồng cực đại - lát cắt cực tiểu**, ta có thể trực tiếp thu được đoạn mã sau:

??? note "Mã tham khảo"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <cstring>
    #include <queue>
    
    constexpr int N = 1e4 + 5, M = 2e5 + 5;
    int n, m, s, t, tot = 1, lnk[N], ter[M], nxt[M], val[M], dep[N], cur[N];
    
    void add(int u, int v, int w) {
      ter[++tot] = v, nxt[tot] = lnk[u], lnk[u] = tot, val[tot] = w;
    }
    
    void addedge(int u, int v, int w) { add(u, v, w), add(v, u, 0); }
    
    int bfs(int s, int t) {
      memset(dep, 0, sizeof(dep));
      memcpy(cur, lnk, sizeof(lnk));
      std::queue<int> q;
      q.push(s), dep[s] = 1;
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = lnk[u]; i; i = nxt[i]) {
          int v = ter[i];
          if (val[i] && !dep[v]) q.push(v), dep[v] = dep[u] + 1;
        }
      }
      return dep[t];
    }
    
    int dfs(int u, int t, int flow) {
      if (u == t) return flow;
      int ans = 0;
      for (int &i = cur[u]; i && ans < flow; i = nxt[i]) {
        int v = ter[i];
        if (val[i] && dep[v] == dep[u] + 1) {
          int x = dfs(v, t, std::min(val[i], flow - ans));
          if (x) val[i] -= x, val[i ^ 1] += x, ans += x;
        }
      }
      if (ans < flow) dep[u] = -1;
      return ans;
    }
    
    int dinic(int s, int t) {
      int ans = 0;
      while (bfs(s, t)) {
        int x;
        while ((x = dfs(s, t, 1 << 30))) ans += x;
      }
      return ans;
    }
    
    int main() {
      scanf("%d%d%d%d", &n, &m, &s, &t);
      while (m--) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        addedge(u, v, w);
      }
      printf("%d\n", dinic(s, t));
      return 0;
    }
    ```

### Phương án

Bắt đầu DFS từ đỉnh nguồn $s$, mỗi lần chỉ đi qua các cạnh có dung lượng dư lớn hơn $0$, ta sẽ tìm được toàn bộ các đỉnh thuộc tập $S$.

```cpp
void dfs(int u) {
  vis[u] = 1;
  for (int i = lnk[u]; i; i = nxt[i]) {
    int v = ter[i];
    if (!vis[v] && val[i]) dfs(v);
  }
}
```

### Số cạnh cắt

Nếu cần tìm lát cắt có số lượng cạnh cắt nhỏ nhất, chỉ cần đặt dung lượng của tất cả các cạnh thành $1$ rồi tìm lát cắt cực tiểu một lần là được. Nếu cần tìm lát cắt cực tiểu có số lượng cạnh cắt nhỏ nhất, thì có hai cách làm:

1.  Cập nhật dung lượng $c(u,v)$ của mọi cạnh thành $c(u,v)(|E| + 1) + 1$, tìm lát cắt cực tiểu trên đồ thị mới, ta sẽ thu được lát cắt cực tiểu có ít cạnh cắt nhất của đồ thị ban đầu. Lấy dung lượng lát cắt cực tiểu của đồ thị mới chia lấy phần nguyên cho $|E| + 1$ sẽ được lát cắt cực tiểu của đồ thị ban đầu, còn phần dư chính là số lượng cạnh cắt.

    Cách này tương đương với việc tìm lát cắt nhỏ nhất theo thứ tự từ điển với khóa thứ nhất là kích thước lát cắt và khóa thứ hai là số lượng cạnh cắt. Do hệ số $|E| + 1$ lớn hơn hẳn tổng số cạnh, mà số lượng cạnh cắt không vượt quá tổng số cạnh, nên dù số lượng cạnh cắt là bao nhiêu cũng không thể làm thay đổi ảnh hưởng của kích thước lát cắt, do đó kết quả tìm được chắc chắn là lát cắt cực tiểu của đồ thị ban đầu; trong số các lát cắt cực tiểu của đồ thị ban đầu, lát cắt có số cạnh cắt nhỏ nhất sẽ trở thành lát cắt cực tiểu của đồ thị mới.

    Lưu ý rằng tính đúng đắn của cách làm này dựa trên giả thiết dung lượng của mọi cạnh đều là số nguyên: chỉ khi đó mới đảm bảo số cạnh cắt $k\le|E|<|E|+1$ không bị nhớ sang hàng cao hơn. Nếu dung lượng là số hữu tỉ, có thể nhân với mẫu số chung để đưa về số nguyên; nếu dung lượng là số thực bất kỳ, hoặc kiểu số nguyên bị tràn, thì chỉ cần lấy dung lượng là cặp giá trị $(c(u,v),1)$, phép cộng thực hiện theo từng thành phần và phép so sánh theo thứ tự từ điển, khi đó các thuật toán tăng luồng chỉ phụ thuộc vào phép cộng, trừ và so sánh dung lượng (như thuật toán Dinic, v.v.) đều có thể chạy nguyên vẹn.

2.  Trước tiên tìm luồng cực đại của đồ thị, sau đó dựng đồ thị mới: với mỗi cung trong **đồ thị thặng dư** (tức là cung thuận của cạnh chưa bão hòa và cung nghịch của cạnh có luồng đi qua) nối một cạnh có dung lượng là $\infty$, với mỗi cạnh đã bão hòa nối một cạnh có dung lượng là $1$, rồi chạy lại lát cắt cực tiểu một lần nữa sẽ thu được số lượng cạnh cắt nhỏ nhất.

    Các cạnh cắt của lát cắt cực tiểu trên đồ thị mới chắc chắn không chứa cạnh dung lượng $\infty$, tức là không có cung thặng dư nào đi từ $S$ sang $T$. Do đó, trong lát cắt cực tiểu của đồ thị mới, các cạnh xuôi của đồ thị ban đầu đều bão hòa và các cạnh ngược đều không có luồng, điều này chứng tỏ dung lượng của nó bằng luồng cực đại và cũng chắc chắn là lát cắt cực tiểu của đồ thị ban đầu. Ngược lại, mọi lát cắt cực tiểu của đồ thị ban đầu đều có các cạnh xuôi bão hòa, nên dung lượng của nó trong đồ thị mới chính là số lượng cạnh cắt của nó. Vì vậy, lát cắt cực tiểu của đồ thị mới chính là lát cắt cực tiểu có ít cạnh cắt nhất của đồ thị ban đầu.

    ??? warning "Sai lầm thường gặp: \"Chỉ đặt dung lượng cạnh chưa bão hòa thành $\infty$\""
        Cách làm này có một phiên bản sai rất hay gặp: sau khi tìm luồng cực đại, đặt dung lượng cạnh đã bão hòa thành $1$ và cạnh chưa bão hòa thành $\infty$, rồi chạy thẳng lát cắt cực tiểu. Cách làm này có vẻ hợp trực giác nhưng thực ra là sai. Phản ví dụ như hình dưới đây.
        
        ![](images/min-cut-1.svg)
        
        Như trong hình, luồng cực đại là $16$ (tức mọi cạnh xuất phát từ $s$ đều bão hòa), và luồng cực đại là duy nhất, chỉ có cạnh $A\to B$ là chưa bão hòa. Mọi lát cắt cực tiểu của đồ thị ban đầu đều có số cạnh cắt là $3$, nhưng sau khi đặt lại dung lượng theo phiên bản sai, lát cắt cực tiểu trên đồ thị mới là $2$, đạt được tại $S = \{s,x,y,B\}$. Lát cắt này có dung lượng là $20$, không phải lát cắt cực tiểu của đồ thị ban đầu: các cạnh xuôi $s\to A$ và $B\to t$ của nó tuy đều bão hòa, nhưng cạnh có luồng $A\to B$ lại đi ngược từ phía $T$ về phía $S$, mà phiên bản sai đã không loại trừ trường hợp này. Trong cách làm đúng, $A\to B$ có luồng nên sẽ nối thêm cạnh ngược $B\to A$ có dung lượng $\infty$, ngăn chặn việc xuất hiện lát cắt cực tiểu sai này.

## Mô hình bài toán 1

Có $n$ món đồ và hai tập hợp $A,B$. Nếu một món đồ không được đặt vào tập $A$ sẽ tốn chi phí $a_i$, không được đặt vào tập $B$ sẽ tốn chi phí $b_i$; ngoài ra còn có một số điều kiện ràng buộc dạng $u_i,v_i,w_i$, biểu thị nếu $u_i$ và $v_i$ không nằm trong cùng một tập hợp sẽ tốn chi phí $w_i$. Mỗi món đồ bắt buộc và chỉ được thuộc về đúng một tập hợp, hãy tìm tổng chi phí nhỏ nhất.

Đây là một bài toán lát cắt cực tiểu kinh điển dạng **chọn một trong hai**. Ta thiết lập đỉnh nguồn $s$ và đỉnh đích $t$ tương ứng cho hai tập hợp; với đỉnh thứ $i$, nối một cạnh từ $s$ đến nó có dung lượng $a_i$, và một cạnh từ nó đến $t$ có dung lượng $b_i$. Với điều kiện ràng buộc $u,v,w$, ta nối cạnh hai chiều giữa $u$ và $v$ có dung lượng $w$.

Nhận thấy rằng khi đỉnh nguồn và đỉnh đích không còn liên thông với nhau, điều đó đại diện cho việc các đỉnh đều đã chọn một trong hai tập hợp. Nếu cắt cạnh nối với $s$ hoặc $t$, nghĩa là không đặt vào tập $A$ hoặc $B$; nếu cắt cạnh nối giữa hai món đồ, nghĩa là hai món đồ này không đặt vào cùng một tập hợp.

Lát cắt cực tiểu chính là chi phí nhỏ nhất.

## Mô hình bài toán 2

Đồ thị con đóng có trọng số lớn nhất: tức là cho một đồ thị có hướng, mỗi đỉnh đều có một trọng số (có thể dương, âm hoặc bằng $0$), bạn cần chọn một đồ thị con có tổng trọng số lớn nhất sao cho mọi đỉnh kế sau của mỗi đỉnh trong đồ thị con cũng đều nằm trong đồ thị con đó.

Cách làm: Tạo siêu đỉnh nguồn $s$ và siêu đỉnh đích $t$. Nếu đỉnh $u$ có trọng số dương, nối một cạnh có hướng từ $s$ đến $u$ với trọng số cạnh chính bằng trọng số đỉnh đó; nếu đỉnh $u$ có trọng số âm, nối một cạnh có hướng từ $u$ đến $t$ với trọng số cạnh bằng số đối của trọng số đỉnh đó. Tất cả các cạnh trên đồ thị ban đầu đổi trọng số thành $\infty$. Chạy thuật toán luồng cực đại trên mạng, lấy tổng tất cả các trọng số dương trừ đi luồng cực đại sẽ ra đáp án.

Chứng minh qua một vài nhận xét nhỏ:

1.  Mỗi đồ thị con thỏa mãn điều kiện đều tương ứng với một lát cắt trong mạng luồng. Vì mỗi lát cắt chia mạng thành hai phần, phần liên thông với $s$ thỏa mãn không có cạnh nào hướng sang phần còn lại, nên thỏa mãn điều kiện trên. Mệnh đề này là điều kiện cần và đủ.
2.  Các cạnh bị loại bỏ trong lát cắt cực tiểu bắt buộc phải nối với một trong hai đỉnh $s$ hoặc $t$. Vì nếu không thì trọng số cạnh là $\infty$, không thể trở thành lát cắt cực tiểu.
3.  Phần đồ thị con mà ta chọn có tổng trọng số $=$ tổng mọi trọng số dương $-$ tổng trọng số các đỉnh trọng số dương không được chọn $+$ tổng trọng số các đỉnh trọng số âm được chọn. Khi ta không chọn một đỉnh có trọng số dương, cạnh nối của nó với $s$ sẽ bị cắt đứt; khi ta chọn một đỉnh có trọng số âm, cạnh nối của nó với $t$ sẽ bị cắt đứt. Tổng trọng số của các cạnh bị cắt đứt chính là dung lượng của lát cắt. Do đó công thức trên trở thành: tổng trọng số $=$ tổng mọi trọng số dương $-$ dung lượng của lát cắt.
4.  Từ đó suy ra kết luận: tổng trọng số lớn nhất $=$ tổng mọi trọng số dương $-$ lát cắt cực tiểu $=$ tổng mọi trọng số dương $-$ luồng cực đại.

## Bài tập

-   [「USACO 4.4」Pollutant Control](https://www.luogu.com.cn/problem/P1344)
-   [「USACO 5.4」Telecowmunication](https://www.luogu.com.cn/problem/P1345)
-   [「Luogu 1361」Cây trồng của tiểu M](https://www.luogu.com.cn/problem/P1361)
-   [「SHOI 2007」Lá phiếu thiện chí](https://www.luogu.com.cn/problem/P2057)
-   [Bài toán kế hoạch bay vào vũ trụ](https://www.luogu.com.cn/problem/P2762)