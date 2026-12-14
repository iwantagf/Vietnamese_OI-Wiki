## Phân rã trọng tâm (Centroid Decomposition)

Phân rã trọng tâm phù hợp để xử lý các bài toán quy mô lớn về thông tin đường đi trên cây.

??? note "Bài tập ví dụ 1 [Luogu P3806【Mẫu】Phân rã trọng tâm 1](https://www.luogu.com.cn/problem/P3806)"
    Cho một cây có $n$ đỉnh với trọng số trên các cạnh và $m$ truy vấn. Mỗi truy vấn cho một giá trị $k$, hỏi trên cây có tồn tại cặp đỉnh nào có khoảng cách đúng bằng $k$ hay không.
    
    $n\le 10000,m\le 100,k\le 10000000$

Đầu tiên, ta chọn tùy ý một nút làm nút gốc $\mathit{rt}$. Tất cả các đường đi nằm hoàn toàn trong cây con của nó có thể chia thành hai loại: loại đi qua nút gốc hiện tại và loại không đi qua nút gốc hiện tại. Đối với loại đường đi đi qua nút gốc hiện tại, lại có thể chia tiếp thành hai loại: loại có một đầu mút là nút gốc, và loại có cả hai đầu mút đều không phải nút gốc. Trong đó, loại thứ hai có thể được ghép lại từ hai đường đi thuộc loại thứ nhất. Vì vậy, đối với nút gốc $rt$ đang xét, trước tiên ta tính đóng góp vào đáp án của các đường đi nằm trong cây con của nó và đi qua nút này, sau đó đệ quy xử lý các cây con của nó để tính đóng góp của các đường đi không đi qua nút này.

Trong bài toán này, đối với các đường đi đi qua nút gốc $\mathit{rt}$, trước tiên ta duyệt qua tất cả các nút con $\mathit{ch}$ của nó, lấy $\mathit{ch}$ làm gốc để tính khoảng cách từ mọi nút trong cây con $\mathit{ch}$ đến $\mathit{rt}$. Ký hiệu khoảng cách từ nút $i$ đến nút gốc hiện tại $rt$ là $\mathit{dist}_i$, và $\mathit{tf}_{d}$ cho biết trong các cây con đã xử lý trước đó có tồn tại nút $v$ nào thỏa mãn $\mathit{dist}_v=d$ hay không. Nếu một truy vấn $k$ thỏa mãn $tf_{k-\mathit{dist}_i}=true$, thì tồn tại một đường đi có độ dài $k$. Sau khi tính xong khả năng tạo thành đáp án của các cạnh nối trong cây con $\mathit{ch}$, ta thêm các khoảng cách mới này vào mảng $\mathit{tf}$.

Lưu ý rằng khi xóa mảng $\mathit{tf}$, ta không thể dùng trực tiếp `memset`, mà phải đưa các vị trí $\mathit{tf}$ đã dùng trước đó vào một hàng đợi để xóa dần, như vậy mới đảm bảo được độ phức tạp thời gian.

Trong quá trình phân rã trọng tâm, tổng hợp tất cả các lời gọi đệ quy ở mỗi tầng sẽ xử lý mỗi đỉnh đúng một lần. Giả sử đệ quy tổng cộng $h$ tầng, thì tổng độ phức tạp thời gian là $O(hn)$.

Nếu mỗi lần ta chọn [trọng tâm](./tree-centroid.md) của cây con làm nút gốc, có thể đảm bảo số tầng đệ quy là ít nhất, độ phức tạp thời gian là $O(n\log n)$. Do đó, thuật toán này trong giới lập trình thi đấu quốc tế còn thường được gọi là **phân rã trọng tâm** (centroid decomposition) của cây.

Xin lưu ý rằng sau khi chọn lại nút gốc nhất định phải tính lại kích thước cây con, nếu không chỉ một thay đổi tưởng chừng rất nhỏ cũng có thể làm sai độ phức tạp thời gian hoặc khó đảm bảo tính đúng đắn.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-divide/tree-divide_1.cpp"
    ```

??? note "Bài tập ví dụ 2 [Luogu P4178 Tree](https://www.luogu.com.cn/problem/P4178)"
    Cho một cây có trọng số gồm $n$ đỉnh và một số $k$, hỏi số lượng cặp đỉnh trên cây có khoảng cách nhỏ hơn hoặc bằng $k$.
    
    $n\le 40000,k\le 20000,w_i\le 1000$

Do ở đây cần truy vấn số lượng cặp đỉnh trên cây có khoảng cách nằm trong đoạn $[0,k]$, nên ta sử dụng Cây phân đoạn (Segment Tree) để hỗ trợ duy trì và truy vấn.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-divide/tree-divide_2.cpp"
    ```

??? note "Bài tập ví dụ 3 [Luogu P2664 Trò chơi trên cây](https://www.luogu.com.cn/problem/P2664)"
    Cho một cây mà mỗi nút được gán một màu, định nghĩa $s(i,j)$ là số lượng màu trên đường đi từ $\mathit{i}$ đến $\mathit{j}$, $\mathit{sum_{i}}=\sum_{j=1}^n s(i,j)$. Với mọi $1\leq i\leq n$, hãy tìm $sum_i$. ($1 \le n, c_i \le 10^5$)

Bài toán này kiểm tra rất sâu khả năng hiểu và vận dụng tư tưởng phân rã trọng tâm, phù hợp làm bài tập ví dụ và bài luyện tập có độ khó cao về phân rã trọng tâm.

Trước tiên, chúng ta cần hiểu rõ một phép biến đổi. Đề bài định nghĩa $\mathit{sum_i}$ là tổng số lượng màu trên các đường đi từ $i$ đến mọi nút, nhưng nếu dùng cách tiếp cận trực tiếp này thì rất khó thống kê đáp án trong phân rã trọng tâm, vì rất khó gộp thông tin từ hai cây con xuất phát từ gốc hiện tại. Vì vậy ta nghĩ đến việc chuyển đổi ý nghĩa của $\mathit{sum_i}$. Với mỗi màu $j$, gọi $\mathit{cnt_j}$ là số lượng đường đi có một đầu mút là $i$ và có chứa màu $j$, khi đó $\mathit{sum_i}$ thực chất chính là $\sum \mathit{cnt_j}$. Bước biến đổi này thực chất là đổi đối tượng quan sát, xét đóng góp của từng màu vào $\mathit{sum_i}$. Mà $\mathit{cnt_j}$ lại rất dễ xử lý: chỉ cần mỗi khi gặp một màu mới, ta thực hiện $\mathit{cnt_{col_u}}+=\mathit{size_u}$, trong đó $\mathit{size_u}$ là kích thước cây con của $u$, nghĩa là mọi nút trong cây con này đều đóng góp một lần cho màu này vào đáp án của $u$.

Xét trong quá trình phân rã trọng tâm, ta chỉ cần xét và thống kê riêng biệt:

1.  Đóng góp của các đường đi trong cây con có một đầu mút là nút gốc hiện tại vào đáp án của nút gốc.
2.  Đóng góp của các đường đi có LCA là nút gốc hiện tại vào mỗi nút bên trong cây con.

Phần 1 khá dễ xử lý. Do số tầng đệ quy của phân rã trọng tâm không vượt quá $\log{n}$, ở mỗi tầng đều có thể duyệt toàn bộ cây con, và khi duyệt thì tiện thể thống kê đáp án theo đúng công thức định nghĩa của $\mathit{sum_i}$.

Còn đối với phần 2, giả sử một nút con của nút gốc hiện tại $u$ là $d$, lấy một nút bất kỳ trong cây con của $d$ là $v$, khi đó đáp án của $v$ có thể chia làm hai phần:

1.  Các màu đã xuất hiện trên đường đi $(u, v)$, gọi số lượng là $\mathit{num}$, tổng kích thước của tất cả các cây con khác của $u$ ngoài $d$ là $\mathit{siz1}$, khi đó đóng góp của các màu đã xuất hiện này vào đáp án của $v$ là $\mathit{num}\times \mathit{siz1}$.
2.  Các màu $j$ chưa xuất hiện trên đường đi $(u, v)$, đóng góp của chúng đến từ $\mathit{cnt_j}$ của tất cả các cây con khác của $u$ ngoài $d$, đáp án phần này là $\sum_{j \notin (u, v)} \mathit{cnt_j}$.

Trên đây là toàn bộ ý tưởng thống kê, chi tiết cài đặt xem thêm ở code tham khảo.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-divide/tree-divide_3.cpp"
    ```

## Chia để trị theo cạnh

Tương tự như phân rã trọng tâm ở trên, ta chọn một cạnh để chia cây thành hai phần đều nhau nhất có thể (sao cho $\mathit{size}$ của hai cây con nối bởi cạnh đó gần bằng nhau nhất). Sau đó đệ quy xử lý cây con trái và phải rồi thống kê thông tin.

Tuy nhiên cách này sẽ không ổn nếu xét một đồ thị hình sao:

![Đồ thị hình sao](./images/tree-divide1.svg)

Ta thấy rằng khi một đỉnh có nhiều nút con với $\mathit{size}$ gần bằng nhau, độ phức tạp thời gian khi áp dụng chia để trị theo cạnh là không thể chấp nhận được.

Nếu đồ thị này là một cây nhị phân, ta có thể tránh được nhược điểm khi áp dụng chia để trị theo cạnh trên đồ thị hình sao ở trên. Vì vậy ta nghĩ đến việc chuyển một cây nhiều nhánh thành cây nhị phân.

Hiển nhiên, ta chỉ cần dựng cây giống như cách dựng cây phân đoạn (Segment Tree) là được. Như thế này:

![Dựng cây](./images/tree-divide2.svg)

Các nút mới tạo ra sẽ được gán thông tin phù hợp tùy theo yêu cầu đề bài. Ví dụ: khi thống kê độ dài đường đi, ta gán trọng số cho các cạnh ban đầu là $1$, và gán trọng số cho các cạnh mới tạo là $0$.

Phân tích độ phức tạp, ta thấy sẽ tăng thêm tối đa $O(n)$ đỉnh, do đó tổng độ phức tạp là $O(n\log n)$.

Hầu hết mọi bài toán phân rã trọng tâm đều có thể làm bằng chia để trị theo cạnh (có chênh lệch về hằng số, nhưng không bị ép thời gian), nên ta sẽ không đưa thêm bài tập ví dụ nữa.

## Cây trọng tâm (Centroid Tree)

Cây trọng tâm là một dạng cây tái cấu trúc bằng cách thay đổi hình dạng cây ban đầu sao cho số tầng của cây luôn ổn định ở mức $\log n$.

Thường dùng để giải quyết các bài toán có thao tác sửa đổi không phụ thuộc vào hình dạng ban đầu của cây.

### Phân tích thuật toán

Ta dùng phân rã trọng tâm để tái cấu trúc cây ban đầu, mỗi lần chọn trọng tâm làm tâm chia để trị.

Nối quan hệ cha-con giữa trọng tâm tìm được mỗi lần với trọng tâm ở tầng trước đó, như vậy có thể tạo thành một cây có $\log n$ tầng.

Do cây có $\log n$ tầng, nhiều cách làm vét cạn vốn không đạt độ phức tạp tốt trên cây ban đầu đều có được độ phức tạp đúng trên cây trọng tâm.

### Cài đặt

Có một mẹo nhỏ: mỗi lần lấy tổng kích thước $\mathit{tot}$ ở tầng đệ quy trước trừ đi kích thước cây con lớn nhất của nút ở tầng trước, kết quả thu được chính là tổng kích thước của tầng này. Như vậy việc tìm trọng tâm chỉ cần một lần DFS là đủ.

???+ note "Code tham khảo"
    ```cpp
    #include <algorithm>
    #include <iostream>
    #include <vector>
    using namespace std;
    
    using IT = vector<int>::iterator;
    
    struct Edge {
      int to, nxt, val;
    
      Edge() {}
    
      Edge(int to, int nxt, int val) : to(to), nxt(nxt), val(val) {}
    } e[300010];
    
    int head[150010], cnt;
    
    void addedge(int u, int v, int val) {
      e[++cnt] = Edge(v, head[u], val);
      head[u] = cnt;
    }
    
    int siz[150010], son[150010];
    bool vis[150010];
    
    int tot, lasttot;
    int maxp, root;
    
    void getG(int now, int fa) {
      siz[now] = 1;
      son[now] = 0;
      for (int i = head[now]; i; i = e[i].nxt) {
        int vs = e[i].to;
        if (vs == fa || vis[vs]) continue;
        getG(vs, now);
        siz[now] += siz[vs];
        son[now] = max(son[now], siz[vs]);
      }
      son[now] = max(son[now], tot - siz[now]);
      if (son[now] < maxp) {
        maxp = son[now];
        root = now;
      }
    }
    
    struct Node {
      int fa;
      vector<int> anc;
      vector<int> child;
    } nd[150010];
    
    int build(int now, int ntot) {
      tot = ntot;
      maxp = 0x7f7f7f7f;
      getG(now, 0);
      int g = root;
      vis[g] = true;
      for (int i = head[g]; i; i = e[i].nxt) {
        int vs = e[i].to;
        if (vis[vs]) continue;
        int tmp = build(vs, ntot - son[vs]);
        nd[tmp].fa = now;
        nd[now].child.push_back(tmp);
      }
      return g;
    }
    
    int virtroot;
    
    int main() {
      int n;
      cin >> n;
      for (int i = 1; i < n; i++) {
        int u, v, val;
        cin >> u >> v >> val;
        addedge(u, v, val);
        addedge(v, u, val);
      }
      virtroot = build(1, n);
    }
    ```
