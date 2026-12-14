author: haloneko

## Giới thiệu

Trước khi đọc nội dung dưới đây, hãy chắc chắn rằng bạn đã nắm vững phần cơ bản trong [Các khái niệm liên quan đến Lý thuyết đồ thị](./concept.md).

Đối với đồ thị có hướng $G$, nếu hai đỉnh bất kỳ trong $G$ đều liên thông với nhau thì $G$ được gọi là đồ thị liên thông mạnh. Đồ thị con liên thông mạnh cực đại trong đồ thị có hướng $G$ được gọi là **Thành phần liên thông mạnh** (Strongly Connected Components, SCC).

Bài viết này sẽ giới thiệu cách tìm thành phần liên thông mạnh.

## Thuật toán Tarjan

### Mở đầu

Robert E. Tarjan (1948\~), sinh tại Pomona, California, Hoa Kỳ, là một nhà khoa học máy tính.

Tarjan đã phát minh ra rất nhiều thuật toán và cấu trúc dữ liệu. Không ít thuật toán do ông phát minh được đặt theo tên ông, đến mức đôi khi dễ gây nhầm lẫn giữa các thuật toán khác nhau. Ví dụ như thuật toán Tarjan tìm các loại thành phần liên thông, hay thuật toán Tarjan tìm LCA (Lowest Common Ancestor, Tổ tiên chung gần nhất). DSU (Disjoint Set Union), Splay, và Toptree cũng đều do Tarjan phát minh.

Ở đây chúng ta sẽ giới thiệu thuật toán Tarjan để tìm thành phần liên thông mạnh trong đồ thị có hướng.

### Cây khung DFS

Trước khi giới thiệu thuật toán này, hãy tìm hiểu **Cây khung DFS** với đồ thị có hướng làm ví dụ dưới đây:

![Cây khung DFS](./images/dfs-tree.svg)

Khi chạy thuật toán DFS trên đồ thị có hướng $G$, do các cạnh có tính định hướng nên xuất phát từ một đỉnh đơn lẻ có thể không thăm được toàn bộ các đỉnh trong đồ thị. Vì vậy, chúng ta cần duyệt qua toàn bộ tập đỉnh: đối với mỗi đỉnh chưa được thăm, lại bắt đầu một lần DFS mới. Trong mỗi lần DFS xuất phát từ một đỉnh nào đó và hoàn thành, các cạnh cây (xem bên dưới) mà nó đi qua sẽ tạo thành một cây, gọi là **Cây khung DFS**. Sau khi đã thăm hết tất cả các đỉnh, tập hợp toàn bộ các cây khung DFS thu được tạo thành **Rừng khung DFS** của đồ thị có hướng đó.

Lưu ý rằng cấu trúc cụ thể của cây khung (cũng như rừng khung) và phân loại cạnh bên dưới đều phụ thuộc vào việc chọn đỉnh bắt đầu DFS và thứ tự duyệt các đỉnh kề.

Các cạnh của đồ thị có hướng $G$ có thể chia làm bốn loại:

1.  Cạnh cây (tree edge): được biểu diễn bằng cạnh màu đen trong hình minh họa; mỗi khi tìm kiếm gặp một đỉnh chưa được thăm thì hình thành một cạnh cây. Tất cả các cạnh cây kề nhau tạo thành cây khung DFS.
2.  Cạnh ngược (back edge): còn gọi là cạnh hồi, được biểu diễn bằng cạnh màu đỏ trong hình minh họa (tức $7 \rightarrow 1$), chỉ cạnh không thuộc cây đi từ một đỉnh đến đỉnh tổ tiên của nó trong quá trình tìm kiếm.
3.  Cạnh xuôi (forward edge): được biểu diễn bằng cạnh màu xanh lục trong hình minh họa (tức $3 \rightarrow 6$), chỉ cạnh không thuộc cây đi từ một đỉnh đến đỉnh hậu duệ trong cây con của nó trong quá trình tìm kiếm.
4.  Cạnh chéo (cross edge): được biểu diễn bằng cạnh màu xanh lam trong hình minh họa (tức $9 \rightarrow 7$), chỉ cạnh đi từ một đỉnh đến một đỉnh đã được thăm nhưng không phải tổ tiên cũng không phải hậu duệ của nó trong quá trình tìm kiếm, tức là cạnh không thuộc ba loại trên.

Chúng ta xét mối quan hệ giữa cây khung DFS và thành phần liên thông mạnh.

Nếu đỉnh $u$ là đỉnh đầu tiên của một thành phần liên thông mạnh được gặp trong cây tìm kiếm, thì các đỉnh còn lại của thành phần liên thông mạnh này chắc chắn nằm trong cây con gốc $u$ của cây tìm kiếm. Đỉnh $u$ được gọi là gốc của thành phần liên thông mạnh này.

Chứng minh phản chứng: Giả sử có một đỉnh $v$ nằm trong thành phần liên thông mạnh đó nhưng không nằm trong cây con gốc $u$, thì trên đường đi từ $u$ đến $v$ chắc chắn phải có một cạnh đi ra khỏi cây con. Tuy nhiên, cạnh như vậy chỉ có thể là cạnh chéo hoặc cạnh ngược, mà cả hai loại cạnh này đều yêu cầu đỉnh đích phải là đỉnh đã được thăm trước đó, điều này mâu thuẫn với việc $v$ không nằm trong cây con gốc $u$. Điều phải chứng minh.

### Thuật toán Tarjan tìm thành phần liên thông mạnh

Thuật toán Tarjan dựa trên việc thực hiện [Tìm kiếm theo chiều sâu (DFS)](./dfs.md) trên đồ thị. Chúng ta coi mỗi thành phần liên thông như một cây con trong cây tìm kiếm; trong quá trình tìm kiếm, duy trì một ngăn xếp (stack), mỗi lần đưa các đỉnh chưa được xử lý trong cây tìm kiếm vào ngăn xếp, và lấy ra khỏi ngăn xếp những đỉnh đã xác định xong kết quả.

Trong thuật toán Tarjan, với mỗi đỉnh $u$, các biến sau được duy trì:

1.  $\textit{dfn}_u$: thứ tự duyệt đỉnh $u$ khi thực hiện tìm kiếm theo chiều sâu.
2.  $\textit{low}_u$: đỉnh sớm nhất còn nằm trong ngăn xếp mà cây con của $u$ có thể đi ngược tới. Đặt cây con gốc $u$ trong cây tìm kiếm là $\textit{Subtree}_u$. $\textit{low}_u$ được định nghĩa là giá trị $\textit{dfn}$ nhỏ nhất trong số các đỉnh còn nằm trong ngăn xếp mà có thể đi tới được từ $\textit{Subtree}_u$ thông qua một cạnh không nằm trên cây tìm kiếm.

Giá trị dfn của các đỉnh trong cây con của một đỉnh đều lớn hơn dfn của đỉnh đó.

Trên một đường đi bắt đầu từ gốc, giá trị dfn tăng nghiêm ngặt, còn giá trị low không giảm nghiêm ngặt.

Tìm kiếm tất cả các đỉnh trong đồ thị theo thứ tự ưu tiên chiều sâu, duy trì biến `dfn` và `low` của mỗi đỉnh, đồng thời đẩy các đỉnh đã duyệt vào ngăn xếp. Mỗi khi tìm thấy một thành phần liên thông mạnh, ta lấy số phần tử tương ứng với số đỉnh thuộc thành phần đó ra khỏi ngăn xếp. Trong quá trình tìm kiếm, với mỗi cạnh ra $(u,v)$ của đỉnh $u$, xét 3 trường hợp:

1.  $v$ chưa được thăm: tiếp tục tìm kiếm theo chiều sâu đối với $v$. Trong quá trình quay lui, dùng $\textit{low}_v$ để cập nhật $\textit{low}_u$. Vì tồn tại đường đi trực tiếp từ $u$ đến $v$, nên những đỉnh còn trong ngăn xếp mà $v$ có thể đi ngược tới thì $u$ cũng chắc chắn đi ngược tới được.
2.  $v$ đã được thăm và đang nằm trong ngăn xếp: theo định nghĩa của giá trị low, dùng $\textit{dfn}_v$ để cập nhật $\textit{low}_u$.
3.  $v$ đã được thăm và không còn trong ngăn xếp: điều này chứng tỏ $v$ đã được tìm kiếm xong, thành phần liên thông chứa nó đã được xử lý xong, nên không cần thao tác gì với nó.

Đối với một đồ thị thành phần liên thông, ta dễ thấy rằng trong thành phần liên thông đó có duy nhất một đỉnh $u$ thỏa mãn $\textit{dfn}_u=\textit{low}_u$. Đỉnh này chắc chắn là đỉnh đầu tiên được thăm trong thành phần liên thông đó trong quá trình duyệt theo chiều sâu, vì giá trị dfn và low của nó nhỏ nhất, không bị ảnh hưởng bởi các đỉnh khác trong cùng thành phần liên thông.

Do đó, trong quá trình quay lui, kiểm tra xem $\textit{dfn}_u=\textit{low}_u$ có thỏa mãn hay không; nếu có, thì $u$ và các đỉnh nằm phía trên nó trong ngăn xếp tạo thành một SCC.

Viết thuật toán trên dưới dạng giả mã:

???+ note "Cài đặt"
    ```text
    TARJAN_SEARCH(int u)
        vis[u]=true
        low[u]=dfn[u]=++dfncnt
        push u to the stack
        for each (u,v) then do
            if v hasn't been searched then
                TARJAN_SEARCH(v) // Tìm kiếm
                low[u]=min(low[u],low[v]) // Quay lui
            else if v has been in the stack then
                low[u]=min(low[u],dfn[v])
        if dfn[u] equal to low[u] then
            ++scccnt
            while top of stack not equal to u then
                scc[top of stack] = scccnt
                pop stack
            scc[u] = scccnt
            pop stack // Xử lý và xóa phần tử u còn lại
    ```

### Cài đặt

=== "C++"
    ```cpp
    int dfn[N], low[N], dfncnt, s[N], in_stack[N], tp;
    int scc[N], sc;  // Chỉ số SCC chứa đỉnh i
    int sz[N];       // Kích thước của SCC thứ i
    
    void tarjan(int u) {
      low[u] = dfn[u] = ++dfncnt, s[++tp] = u, in_stack[u] = 1;
      for (int i = h[u]; i; i = e[i].nex) {
        const int &v = e[i].t;
        if (!dfn[v]) {
          tarjan(v);
          low[u] = min(low[u], low[v]);
        } else if (in_stack[v]) {
          low[u] = min(low[u], dfn[v]);
        }
      }
      if (dfn[u] == low[u]) {
        ++sc;
        do {
          scc[s[tp]] = sc;
          sz[sc]++;
          in_stack[s[tp]] = 0;
        } while (s[tp--] != u);
      }
    }
    ```

=== "Python"
    ```python
    N = 100005
    dfn = [0] * N
    low = [0] * N
    dfncnt = 0
    s = [0] * N
    in_stack = [False] * N
    tp = 0
    scc = [0] * N
    sc = 0  # Chỉ số SCC chứa đỉnh i
    sz = [0] * N  # Kích thước của SCC thứ i
    
    
    def tarjan(u):
        global dfncnt, tp, sc
        dfncnt = dfncnt + 1
        low[u] = dfn[u] = dfncnt
        tp = tp + 1
        s[tp] = u
        in_stack[u] = True
        i = h[u]
        while i:
            v = e[i].t
            if dfn[v] == 0:
                tarjan(v)
                low[u] = min(low[u], low[v])
            elif in_stack[v]:
                low[u] = min(low[u], dfn[v])
            i = e[i].nex
        if dfn[u] == low[u]:
            sc = sc + 1
            while True:
                x = s[tp]
                scc[x] = sc
                sz[sc] = sz[sc] + 1
                in_stack[x] = False
                tp = tp - 1
                if x == u:
                    break
    ```

Độ phức tạp thời gian $O(n + m)$.

### Mối quan hệ giữa chỉ số thành phần và thứ tự Topo

Trong quá trình xử lý, thuật toán Tarjan thực chất phát hiện các thành phần liên thông mạnh theo một dạng **thứ tự Topo ngược**, điều này là do trong quá trình tìm kiếm theo chiều sâu, thuật toán sẽ thăm xong trước những đỉnh không có cạnh ra, vốn ngược lại với quá trình sắp xếp Topo.

Nếu chúng ta nén mỗi thành phần liên thông mạnh trong đồ thị thành một đỉnh duy nhất, sau đó thực hiện sắp xếp Topo trên đồ thị DAG thu được từ các đỉnh đã nén này, thì thứ tự thu được sẽ ngược lại với thứ tự đánh số các thành phần liên thông mạnh do thuật toán Tarjan đưa ra.

Vì vậy, có thể nói rằng trong đồ thị DAG sau khi nén đỉnh, **thứ tự đánh số của các thành phần liên thông mạnh (sau khi nén đỉnh) là thứ tự ngược của thứ tự Topo**. Tuy nhiên cần lưu ý rằng nhận định này chỉ đúng khi xét mối quan hệ phụ thuộc giữa các thành phần liên thông mạnh với nhau (tức cạnh có hướng từ thành phần liên thông mạnh này sang thành phần liên thông mạnh khác). Các đỉnh bên trong một thành phần liên thông mạnh đơn lẻ có chứa chu trình, nên bên trong nó không thỏa mãn định nghĩa của thứ tự Topo.

## Thuật toán Kosaraju

### Mở đầu

Thuật toán Kosaraju được S. Rao Kosaraju đề xuất lần đầu tiên vào năm 1978 trong một bài báo chưa xuất bản, nhưng Micha Sharir là người đầu tiên công bố nó.

### Quy trình

Thuật toán này dựa vào hai lần DFS đơn giản để thực hiện:

Lần DFS thứ nhất, chọn một đỉnh bất kỳ làm điểm xuất phát, duyệt tất cả các đỉnh chưa được thăm, và đánh số các đỉnh trước khi quay lui, tức là duyệt hậu thứ tự (post-order).

Lần DFS thứ hai, trên đồ thị đảo, bắt đầu từ đỉnh có chỉ số lớn nhất, tập hợp các đỉnh duyệt tới được chính là một thành phần liên thông mạnh. Tiếp tục chọn đỉnh có chỉ số lớn nhất trong số các đỉnh chưa được thăm và lặp lại quá trình trên.

Sau khi kết thúc hai lần DFS, các thành phần liên thông mạnh đã được tìm ra; độ phức tạp thời gian của thuật toán Kosaraju là $O(n+m)$.

### Cài đặt

=== "C++"
    ```cpp
    // g là đồ thị gốc, g2 là đồ thị đảo
    
    void dfs1(int u) {
      vis[u] = true;
      for (int v : g[u])
        if (!vis[v]) dfs1(v);
      s.push_back(u);
    }
    
    void dfs2(int u) {
      color[u] = sccCnt;
      for (int v : g2[u])
        if (!color[v]) dfs2(v);
    }
    
    void kosaraju() {
      sccCnt = 0;
      for (int i = 1; i <= n; ++i)
        if (!vis[i]) dfs1(i);
      for (int i = n - 1; i >= 0; --i)
        if (!color[s[i]]) {
          ++sccCnt;
          dfs2(s[i]);
        }
    }
    ```

=== "Python"
    ```python
    # g là đồ thị gốc, g2 là đồ thị đảo
    N = 100005
    vis = [False] * N
    color = [0] * N
    s = []  # Duyệt hậu thứ tự (post-order)
    sccCnt = 0
    
    
    def dfs1(u):
        vis[u] = True
        for v in g[u]:
            if not vis[v]:
                dfs1(v)
        s.append(u)
    
    
    def dfs2(u):
        color[u] = sccCnt
        for v in g2[u]:
            if color[v] == 0:
                dfs2(v)
    
    
    def kosaraju():
        global sccCnt
        sccCnt = 0
        for i in range(1, n + 1):
            if not vis[i]:
                dfs1(i)
        for i in range(len(s) - 1, -1, -1):
            if color[s[i]] == 0:
                sccCnt = sccCnt + 1
                dfs2(s[i])
    ```

## Thuật toán Gabow

### Quy trình

Thuật toán Gabow là một cách cài đặt khác của thuật toán Tarjan. Thuật toán Tarjan dùng `dfn` và `low` để tính gốc của thành phần liên thông mạnh, còn Gabow duy trì một ngăn xếp các đỉnh và dùng ngăn xếp thứ hai để xác định khi nào cần lấy các đỉnh thuộc cùng một thành phần liên thông mạnh ra khỏi ngăn xếp thứ nhất. Trong quá trình DFS bắt đầu từ đỉnh $w$, khi một đường đi cho thấy nhóm đỉnh này đều thuộc cùng một thành phần liên thông mạnh, chỉ cần thời gian thăm của đỉnh trên đỉnh ngăn xếp lớn hơn thời gian thăm của đỉnh gốc $w$, ta lấy đỉnh đó ra khỏi ngăn xếp thứ hai, để cuối cùng chỉ còn lại đỉnh gốc $w$. Trong quá trình này, mỗi đỉnh được lấy ra đều thuộc cùng một thành phần liên thông mạnh.

Khi quay lui về một đỉnh $w$ nào đó, nếu đỉnh này nằm ở đỉnh của ngăn xếp thứ hai, điều đó chứng tỏ đỉnh này là đỉnh bắt đầu của một thành phần liên thông mạnh; những đỉnh được tìm kiếm sau đỉnh này đều thuộc cùng một thành phần liên thông mạnh, do đó ta lấy các đỉnh đó ra khỏi ngăn xếp thứ nhất để tạo thành thành phần liên thông mạnh.

### Cài đặt

=== "C++"
    ```cpp
    int gabow(int u) {
      stack1[++p1] = u;
      stack2[++p2] = u;
      low[u] = ++dfs_clock;
      for (int i = head[u]; i; i = e[i].next) {
        int v = e[i].to;
        if (!low[v])
          gabow(v);
        else if (!sccno[v])
          while (low[stack2[p2]] > low[v]) p2--;
      }
      if (stack2[p2] == u) {
        p2--;
        scc_cnt++;
        do {
          sccno[stack1[p1]] = scc_cnt;
          // all_scc[scc_cnt] ++;
        } while (stack1[p1--] != u);
      }
      return 0;
    }
    
    void find_scc(int n) {
      dfs_clock = scc_cnt = 0;
      p1 = p2 = 0;
      memset(sccno, 0, sizeof(sccno));
      memset(low, 0, sizeof(low));
      for (int i = 1; i <= n; i++)
        if (!low[i]) gabow(i);
    }
    ```

=== "Python"
    ```python
    def gabow(u):
        global p1, p2, dfs_clock, scc_cnt
        p1 = p1 + 1
        stack1[p1] = u
        p2 = p2 + 1
        stack2[p2] = u
        dfs_clock = dfs_clock + 1
        low[u] = dfs_clock
        i = head[u]
        while i:
            v = e[i].to
            if low[v] == False:
                gabow(v)
            elif sccno[v] == False:
                while low[stack2[p2]] > low[v]:
                    p2 = p2 - 1
            i = e[i].next
        if stack2[p2] == u:
            p2 = p2 - 1
            scc_cnt = scc_cnt + 1
            while True:
                x = stack1[p1]
                sccno[x] = scc_cnt
                p1 = p1 - 1
                if x == u:
                    break
    
    
    def find_scc(n):
        global p1, p2, dfs_clock, scc_cnt
        dfs_clock = scc_cnt = 0
        p1 = p2 = 0
        sccno[:] = [0] * len(sccno)
        low[:] = [0] * len(low)
        for i in range(1, n + 1):
            if low[i] == False:
                gabow(i)
    ```

## Ứng dụng

Chúng ta có thể nén mỗi thành phần liên thông mạnh của một đồ thị thành một đỉnh.

Như vậy sẽ thu được một đồ thị DAG, có thể thực hiện các thao tác như sắp xếp Topo.

Một ví dụ đơn giản: tìm một đường đi có thể đi qua các đỉnh lặp lại, sao cho số lượng đỉnh khác nhau đi qua là nhiều nhất.

## Bài tập

[USACO Fall/HAOI 2006 Những chú bò được yêu thích](https://loj.ac/problem/10091)

[POJ1236 Network of Schools](http://poj.org/problem?id=1236)
