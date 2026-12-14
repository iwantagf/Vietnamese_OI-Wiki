???+ note "Ghi chú"
    Bài viết này được dịch từ [e-maxx Prüfer Code](https://github.com/e-maxx-eng/e-maxx-eng/blob/master/src/graph/pruefer_code.md). Ngoài ra xin giải thích thêm, các đỉnh trong bài gốc được đánh số bắt đầu từ $0$, bài viết này theo thói quen của đa số mọi người đã đổi thành đánh số từ $1$.

Bài viết này giới thiệu về dãy Prüfer (Prüfer code), một phương pháp biểu diễn một cây có nhãn bằng một dãy số nguyên duy nhất.

Sử dụng dãy Prüfer có thể chứng minh [Công thức Cayley](#cong-thuc-cayley-cayleys-formula) (Cayley's formula). Đồng thời chúng ta cũng sẽ trình bày cách tính số phương án thêm cạnh vào một đồ thị để đồ thị trở nên liên thông.

**Lưu ý**: Chúng ta không xét cây chỉ có $1$ đỉnh.

## Dãy Prüfer

### Giới thiệu

Dãy Prüfer có thể biểu diễn một cây có nhãn gồm $n$ đỉnh bằng $n-2$ số nguyên trong đoạn $[1,n]$. Bạn cũng có thể hiểu nó như một song ánh giữa tập các cây khung của đồ thị đầy đủ và tập các dãy số. Nó thường được sử dụng trong các bài toán đếm tổ hợp.

Heinz Prüfer đã phát minh ra dãy này vào năm 1918 để chứng minh [Công thức Cayley](#cong-thuc-cayley-cayleys-formula).

### Xây dựng dãy Prüfer cho cây

Dãy Prüfer được xây dựng như sau: mỗi lần chọn một nút lá có chỉ số nhỏ nhất và xóa nó đi, sau đó ghi lại đỉnh mà nó nối tới vào trong dãy. Lặp lại $n-2$ lần thì chỉ còn lại hai đỉnh, thuật toán kết thúc.

Hiển nhiên sử dụng heap có thể đạt được độ phức tạp $O(n\log n)$.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        // Mã nguồn trích từ bài gốc, các đỉnh được đánh số từ 0
        vector<vector<int>> adj;
        
        vector<int> pruefer_code() {
          int n = adj.size();
          set<int> leafs;
          vector<int> degree(n);
          vector<bool> killed(n);
          for (int i = 0; i < n; i++) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) leafs.insert(i);
          }
        
          vector<int> code(n - 2);
          for (int i = 0; i < n - 2; i++) {
            int leaf = *leafs.begin();
            leafs.erase(leafs.begin());
            killed[leaf] = true;
            int v;
            for (int u : adj[leaf])
              if (!killed[u]) v = u;
            code[i] = v;
            if (--degree[v] == 1) leafs.insert(v);
          }
          return code;
        }
        ```
    
    === "Python"
        ```python
        import heapq
        
        # Các đỉnh được đánh số từ 0
        adj = [[]]
        
        
        def pruefer_code():
            n = len(adj)
            leafs = []  # Min-heap, đỉnh heap là nút lá có chỉ số nhỏ nhất
            degree = [0] * n
            killed = [False] * n
            for i in range(n):
                degree[i] = len(adj[i])
                if degree[i] == 1:
                    heapq.heappush(leafs, i)
            code = [0] * (n - 2)
            for i in range(n - 2):
                leaf = heapq.heappop(leafs)
                killed[leaf] = True
                for u in adj[leaf]:
                    if not killed[u]:
                        v = u
                code[i] = v
                degree[v] -= 1
                if degree[v] == 1:
                    heapq.heappush(leafs, v)
            return code
        ```

Ví dụ, đây là quá trình xây dựng dãy Prüfer của một cây gồm 7 đỉnh:

![Prüfer](./images/prufer-1.svg)

Dãy cuối cùng thu được chính là $2,2,3,3,2$.

Tất nhiên, cũng có một thuật toán xây dựng tuyến tính.

### Thuật toán xây dựng dãy Prüfer tuyến tính

Bản chất của cách xây dựng tuyến tính là duy trì một con trỏ trỏ tới đỉnh mà chúng ta sắp xóa. Trước tiên nhận thấy rằng, số lượng nút lá giảm đơn điệu không nghiêm ngặt; khi xóa đi một nút lá, tổng số nút lá hoặc giữ nguyên hoặc giảm đi 1.

Vì vậy, ta duy trì một con trỏ $p$, ban đầu $p$ trỏ tới nút lá có chỉ số nhỏ nhất. Đồng thời duy trì bậc của mỗi đỉnh để kiểm tra xem khi xóa đỉnh có sinh ra nút lá mới hay không. Thao tác như sau:

1.  Xóa đỉnh mà $p$ trỏ tới, và kiểm tra xem có sinh ra nút lá mới không.
2.  Nếu sinh ra nút lá mới, giả sử chỉ số là $x$, ta so sánh quan hệ lớn nhỏ giữa $p$ và $x$. Nếu $x>p$ thì không làm gì thêm; ngược lại thì lập tức xóa $x$, rồi kiểm tra xem sau khi xóa $x$ có sinh ra nút lá mới không, lặp lại bước $2$ cho đến khi không sinh ra nút mới hoặc chỉ số của nút mới $>p$.
3.  Tăng dần con trỏ $p$ cho đến khi gặp một nút lá chưa bị xóa.

#### Tính đúng đắn

Lặp lại thao tác trên $n-2$ lần là hoàn thành việc xây dựng dãy. Tiếp theo ta xét tính đúng đắn của thuật toán.

$p$ là nút lá có chỉ số nhỏ nhất hiện tại. Nếu sau khi xóa $p$ không sinh ra nút lá mới, ta chỉ có thể đi tìm nút lá tiếp theo; nếu sinh ra nút lá $x$:

-   Nếu $x>p$, thì đằng nào khi $p$ quét về phía sau cũng sẽ quét tới nó, nên không cần làm gì;
-   Nếu $x<p$, vì $p$ vốn đã là nhỏ nhất, mà $x$ còn nhỏ hơn $p$, nên $x$ chính là nút lá có chỉ số nhỏ nhất hiện tại, cần ưu tiên xóa. Xóa $x$ và tiếp tục xét như vậy cho đến khi không còn nút lá nào nhỏ hơn nữa.

Phân tích độ phức tạp thuật toán: nhận thấy mỗi cạnh được thăm tối đa một lần (khi giảm bậc), còn con trỏ duyệt qua mỗi đỉnh tối đa một lần, do đó độ phức tạp là $O(n)$.

#### Cài đặt

=== "C++"
    ```cpp
    // Mã nguồn trích từ bài gốc, cũng bắt đầu đánh số từ 0
    vector<vector<int>> adj;
    vector<int> parent;
    
    void dfs(int v) {
      for (int u : adj[v]) {
        if (u != parent[v]) parent[u] = v, dfs(u);
      }
    }
    
    vector<int> pruefer_code() {
      int n = adj.size();
      parent.resize(n), parent[n - 1] = -1;
      dfs(n - 1);
    
      int ptr = -1;
      vector<int> degree(n);
      for (int i = 0; i < n; i++) {
        degree[i] = adj[i].size();
        if (degree[i] == 1 && ptr == -1) ptr = i;
      }
    
      vector<int> code(n - 2);
      int leaf = ptr;
      for (int i = 0; i < n - 2; i++) {
        int next = parent[leaf];
        code[i] = next;
        if (--degree[next] == 1 && next < ptr) {
          leaf = next;
        } else {
          ptr++;
          while (degree[ptr] != 1) ptr++;
          leaf = ptr;
        }
      }
      return code;
    }
    ```

=== "Python"
    ```python
    # Cũng bắt đầu đánh số từ 0
    adj = [[]]
    parent = []
    
    
    def dfs(v):
        for u in adj[v]:
            if u != parent[v]:
                parent[u] = v
                dfs(u)
    
    
    def pruefer_code():
        n = len(adj)
        parent[:] = [0] * n
        parent[n - 1] = -1
        dfs(n - 1)
    
        ptr = -1
        degree = [0] * n
        for i in range(0, n):
            degree[i] = len(adj[i])
            if degree[i] == 1 and ptr == -1:
                ptr = i
    
        code = [0] * (n - 2)
        leaf = ptr
        for i in range(0, n - 2):
            next = parent[leaf]
            code[i] = next
            degree[next] -= 1
            if degree[next] == 1 and next < ptr:
                leaf = next
            else:
                ptr = ptr + 1
                while degree[ptr] != 1:
                    ptr = ptr + 1
                leaf = ptr
        return code
    ```

### Tính chất của dãy Prüfer

1.  Sau khi xây dựng xong dãy Prüfer, trong cây ban đầu sẽ còn lại hai đỉnh, một trong số đó chắc chắn là đỉnh có chỉ số lớn nhất $n$.
2.  Số lần xuất hiện của mỗi đỉnh trong dãy bằng bậc của nó trừ $1$. (Những đỉnh không xuất hiện chính là các nút lá)

### Khôi phục cây từ dãy Prüfer

Phương pháp khôi phục cây cũng tương tự. Dựa vào tính chất của dãy Prüfer, ta có thể suy ra bậc của mỗi đỉnh trên cây ban đầu, từ đó tìm được nút lá có chỉ số nhỏ nhất. Đỉnh này chắc chắn được nối với đỉnh tương ứng với phần tử đầu tiên của dãy Prüfer. Sau đó đồng thời giảm bậc của hai đỉnh này đi một.

Đến đây có lẽ bạn đã biết phải làm thế nào rồi. Mỗi lần ta chọn một đỉnh có bậc bằng $1$ với chỉ số nhỏ nhất, nối nó với đỉnh đang xét hiện tại trong dãy Prüfer, rồi đồng thời giảm bậc của hai đỉnh đi. Cuối cùng ta còn lại hai đỉnh có bậc bằng $1$, một trong số đó là đỉnh $n$. Ta nối chúng lại với nhau. Sử dụng heap để duy trì quá trình này, trong lúc giảm bậc của đỉnh nếu thấy bậc giảm xuống còn $1$ thì thêm đỉnh đó vào heap, độ phức tạp của cách làm này là $O(n\log n)$.

???+ note "Cài đặt"
    ```cpp
    // Mã nguồn trích từ bài gốc
    vector<pair<int, int>> pruefer_decode(vector<int> const& code) {
      int n = code.size() + 2;
      vector<int> degree(n, 1);
      for (int i : code) degree[i]++;
    
      set<int> leaves;
      for (int i = 0; i < n; i++)
        if (degree[i] == 1) leaves.insert(i);
    
      vector<pair<int, int>> edges;
      for (int v : code) {
        int leaf = *leaves.begin();
        leaves.erase(leaves.begin());
    
        edges.emplace_back(leaf, v);
        if (--degree[v] == 1) leaves.insert(v);
      }
      edges.emplace_back(*leaves.begin(), n - 1);
      return edges;
    }
    ```

### Khôi phục cây trong thời gian tuyến tính

Tương tự phương pháp xây dựng dãy Prüfer tuyến tính. Khi giảm bậc sẽ sinh ra nút lá mới, lúc này ta xét quan hệ lớn nhỏ giữa nút lá đó với con trỏ $p$, nếu nhỏ hơn thì ưu tiên xử lý nó trước.

#### Cài đặt

```cpp
// Mã nguồn trích từ bài gốc
vector<pair<int, int>> pruefer_decode(vector<int> const& code) {
  int n = code.size() + 2;
  vector<int> degree(n, 1);
  for (int i : code) degree[i]++;

  int ptr = 0;
  while (degree[ptr] != 1) ptr++;
  int leaf = ptr;

  vector<pair<int, int>> edges;
  for (int v : code) {
    edges.emplace_back(leaf, v);
    if (--degree[v] == 1 && v < ptr) {
      leaf = v;
    } else {
      ptr++;
      while (degree[ptr] != 1) ptr++;
      leaf = ptr;
    }
  }
  edges.emplace_back(leaf, n - 1);
  return edges;
}
```

Từ quá trình trên có thể thấy, tồn tại một song ánh giữa dãy Prüfer và cây không gốc có nhãn.

## Công thức Cayley (Cayley's formula)

Đồ thị đầy đủ $K_n$ có $n^{n-2}$ cây khung.

Chứng minh như thế nào? Có rất nhiều cách, nhưng chứng minh bằng dãy Prüfer là rất đơn giản. Bất kỳ một dãy số nguyên nào có độ dài $n-2$ với miền giá trị $[1,n]$ đều có thể tương ứng qua song ánh dãy Prüfer với một cây khung, do đó số phương án chính là $n^{n-2}$.

## Số phương án làm đồ thị liên thông

Dãy Prüfer có thể mạnh mẽ hơn bạn nghĩ. Nó có thể tạo ra những công thức tổng quát hơn cả [Công thức Cayley](#cong-thuc-cayley-cayleys-formula). Ví dụ bài toán sau:

> Một đồ thị vô hướng có nhãn gồm $n$ đỉnh và $m$ cạnh có $k$ thành phần liên thông. Chúng ta muốn thêm $k-1$ cạnh để cả đồ thị trở nên liên thông. Hãy tính số phương án.

### Chứng minh

Gọi $s_i$ là số lượng đỉnh trong thành phần liên thông thứ $i$. Ta xét việc xây dựng dãy Prüfer cho $k$ thành phần liên thông này. Do có nhiều cách nối giữa hai thành phần liên thông, nên đây không phải là dãy Prüfer thông thường. Vì vậy ta đặt $d_i$ là bậc của thành phần liên thông thứ $i$. Do tổng bậc bằng hai lần số cạnh, nên $\sum_{i=1}^kd_i=2k-2$. Khi đó, với dãy $d$ cho trước, số cách xây dựng dãy Prüfer là:

$$
\binom{k-2}{d_1-1,d_2-1,\cdots,d_k-1}=\frac{(k-2)!}{(d_1-1)!(d_2-1)!\cdots(d_k-1)!}
$$

Đối với thành phần liên thông thứ $i$, số cách nối của nó là ${s_i}^{d_i}$, do đó với dãy $d$ cho trước, số phương án làm đồ thị liên thông là:

$$
\binom{k-2}{d_1-1,d_2-1,\cdots,d_k-1}\cdot \prod_{i=1}^k{s_i}^{d_i}
$$

Bây giờ ta cần duyệt tất cả các dãy $d$, biểu thức trở thành:

$$
\sum_{d_i\ge 1，\sum_{i=1}^kd_i=2k-2}\binom{k-2}{d_1-1,d_2-1,\cdots,d_k-1}\cdot \prod_{i=1}^k{s_i}^{d_i}
$$

Được rồi, đây là một biểu thức trông khá khó chịu. Nhưng đừng hoảng! Chúng ta có định lý đa thức (multinomial theorem):

$$
(x_1 + \dots + x_m)^p = \sum_{\substack{c_i \ge 0 ,\  \sum_{i=1}^m c_i = p}} \binom{p}{c_1, c_2, \cdots ,c_m}\cdot \prod_{i=1}^m{x_i}^{c_i}
$$

Vậy ta thực hiện đổi biến trên biểu thức ban đầu, đặt $e_i=d_i-1$, hiển nhiên $\sum_{i=1}^ke_i=k-2$, khi đó biểu thức ban đầu trở thành:

$$
\sum_{e_i\ge 0，\sum_{i=1}^ke_i=k-2}\binom{k-2}{e_1,e_2,\cdots,e_k}\cdot \prod_{i=1}^k{s_i}^{e_i+1}
$$

Rút gọn ta thu được:

$$
(s_1+s_2+\cdots+s_k)^{k-2}\cdot \prod_{i=1}^ks_i
$$

Tức là:

$$
n^{k-2}\cdot\prod_{i=1}^ks_i
$$

là đáp án.

## Bài tập

-   [Luogu P6086【Mẫu】Dãy Prüfer](https://www.luogu.com.cn/problem/P6086) (Bài mẫu)
-   [Luogu P11039【MX-X3-T6】「RiOI-4」TECHNOPOLIS 2085](https://www.luogu.com.cn/problem/P11039)
-   [UVa #10843 - Anne's game](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=20&page=show_problem&problem=1784)
-   [Timus #1069 - Prufer Code](http://acm.timus.ru/problem.aspx?space=1&num=1069)
-   [Codeforces - Clues](http://codeforces.com/contest/156/problem/D)
-   [Topcoder - TheCitiesAndRoadsDivTwo](https://archive.topcoder.com/ProblemStatement/pm/10774)
