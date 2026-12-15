author: accelsao, Enter-tainer, guodong2005, StudyingFather, Backl1ght, Chrogeek, H-J-Granger, Henry-ZHR

Cặp ghép trọng số cực đại của đồ thị hai phía là cặp ghép có tổng trọng số các cạnh lớn nhất trong đồ thị hai phía.

## Hungarian Algorithm (Kuhn–Munkres Algorithm)

Thuật toán Hungary, còn được gọi là thuật toán **KM**, có thể tìm ra **cặp ghép trọng số cực đại** của đồ thị hai phía trong thời gian $O(n^3)$.

Xét thấy số lượng đỉnh trong hai tập hợp của đồ thị hai phía không phải lúc nào cũng bằng nhau, để có thể áp dụng thuật toán KM giải quyết bài toán cặp ghép trọng số cực đại của đồ thị hai phía, trước tiên cần xử lý như sau: thêm các đỉnh bù vào tập có ít đỉnh hơn sao cho số đỉnh hai bên bằng nhau, sau đó đặt trọng số của các cạnh không tồn tại bằng $0$. Trong trường hợp này, bài toán được chuyển về việc tìm **cặp ghép hoàn hảo trọng số cực đại**, từ đó có thể áp dụng thuật toán KM để giải.

???+ note "Nhãn đỉnh khả thi"
    Gán cho mỗi đỉnh $i$ một giá trị trọng số $l(i)$, sao cho với mọi cạnh $(u,v)$ đều thỏa mãn $w(u,v) \leq l(u) + l(v)$.

???+ note "Đồ thị con đẳng thức"
    Đồ thị con bao trùm của đồ thị ban đầu dưới một bộ nhãn đỉnh khả thi, bao gồm tất cả các đỉnh nhưng chỉ chứa các cạnh $(u,v)$ thỏa mãn $w(u,v) = l(u) + l(v)$.

???+ note "Định lý 1: Đối với một bộ nhãn đỉnh khả thi bất kỳ, nếu đồ thị con đẳng thức của nó tồn tại cặp ghép hoàn hảo, thì cặp ghép đó chính là cặp ghép hoàn hảo trọng số cực đại của đồ thị hai phía ban đầu."
    Chứng minh 1.
    
    Xét một cặp ghép hoàn hảo bất kỳ $M$ của đồ thị hai phía ban đầu, tổng trọng số các cạnh của nó là
    
    $val(M) = \sum_{(u,v)\in M} {w(u,v)} \leq \sum_{(u,v)\in M} {l(u) + l(v)} \leq \sum_{i=1}^{n} l(i)$
    
    Tổng trọng số các cạnh của cặp ghép hoàn hảo $M'$ trong đồ thị con đẳng thức ứng với bộ nhãn đỉnh khả thi bất kỳ là
    
    $val(M') = \sum_{(u,v)\in M} {l(u) + l(v)} = \sum_{i=1}^{n} l(i)$
    
    Tức là tổng trọng số cạnh của bất kỳ cặp ghép hoàn hảo nào cũng không lớn hơn $val(M')$, do đó $M'$ chính là cặp ghép trọng số cực đại.

Với Định lý 1, mục tiêu của chúng ta là liên tục điều chỉnh các nhãn đỉnh khả thi sao cho đồ thị con đẳng thức có cặp ghép hoàn hảo.

Vì số đỉnh hai bên bằng nhau, giả sử số đỉnh mỗi bên là $n$, $lx(i)$ biểu thị nhãn đỉnh của đỉnh thứ $i$ bên trái, $ly(i)$ biểu thị nhãn đỉnh của đỉnh thứ $i$ bên phải, $w(u,v)$ biểu thị trọng số giữa đỉnh thứ $u$ bên trái và đỉnh thứ $v$ bên phải.

Đầu tiên, khởi tạo một bộ nhãn đỉnh khả thi, ví dụ

$lx(i) = \max_{1\leq j\leq n} \{ w(i, j)\},\, ly(i) = 0$

Sau đó chọn một đỉnh chưa ghép, tìm đường tăng giống như trong bài toán cặp ghép cực đại. Nếu tìm thấy đường tăng thì thực hiện tăng cặp ghép, nếu không sẽ thu được một cây xen kẽ.

Gọi $S$, $T$ lần lượt là tập các đỉnh bên trái và bên phải của đồ thị hai phía nằm trong cây xen kẽ, $S'$, $T'$ là tập các đỉnh không nằm trong cây xen kẽ.

![bigraph-weight-match-1](./images/bigraph-weight-match-1.svg)

Trong đồ thị con đẳng thức:

-   Không tồn tại cạnh $S-T'$, nếu không cây xen kẽ sẽ mở rộng thêm.
-   Các cạnh $S'-T$ chắc chắn là cạnh không ghép, nếu không đỉnh đó sẽ thuộc $S$.

Giả sử trừ $a$ vào nhãn đỉnh trong $S$ và cộng $a$ vào nhãn đỉnh trong $T$, ta có thể nhận thấy:

-   Các cạnh $S-T$ vẫn tiếp tục tồn tại trong đồ thị con đẳng thức.
-   Các cạnh $S'-T'$ không thay đổi.
-   Giá trị $lx + ly$ trong $S-T'$ giảm đi, nên có thể được thêm vào đồ thị con đẳng thức.
-   Giá trị $lx + ly$ trong $S'-T$ tăng lên, nên không thể được thêm vào đồ thị con đẳng thức.

Do đó, giá trị $a$ được chọn hiển nhiên phải là độ lệch nhỏ nhất trong các cạnh $S-T'$:

$a = \min \{ lx(u) + ly(v) - w(u,v) | u\in{S} , v\in{T'} \}$.

Khi một cạnh mới $(u,v)$ được thêm vào đồ thị con đẳng thức, có hai trường hợp xảy ra:

-   $v$ là đỉnh chưa ghép, khi đó đã tìm thấy đường tăng.
-   $v$ đã được ghép với một đỉnh trong $S'$.

Như vậy, sau tối đa $n$ lần sửa đổi nhãn đỉnh, ta có thể tìm thấy đường tăng.

Mỗi lần sửa đổi nhãn đỉnh, các cạnh trong cây xen kẽ không rời khỏi đồ thị con đẳng thức, vì vậy ta duy trì trực tiếp cây này.

Đối với mỗi đỉnh $v$ trong $T$ (chính xác là $T'$), ta duy trì

$slack(v) = \min \{ lx(u) + ly(v) - w(u,v) | u\in{S} \}$.

Do đó có thể tính giá trị điều chỉnh nhãn đỉnh $a$ trong $O(n)$:

$a = \min \{ slack(v) | v\in{T'} \}$

Khi cây xen kẽ thêm một đỉnh mới vào $S$, cần thời gian $O(n)$ để cập nhật $slack(v)$. Sửa đổi nhãn đỉnh cần $O(n)$ để trừ $a$ khỏi mỗi $slack(v)$. Chỉ cần cây xen kẽ tìm thấy một đỉnh chưa ghép là tìm được đường tăng.

Ban đầu duyệt $n$ đỉnh để tìm đường tăng; để tìm đường tăng cần mở rộng cây xen kẽ $n$ lần, mỗi lần mở rộng cần $n$ bước duy trì, tổng độ phức tạp là $O(n^3)$.

??? note "Mã nguồn tham khảo"
    ```cpp
    template <typename T>
    struct hungarian {  // km
      int n;
      vector<int> matchx;  // Đỉnh ghép tương ứng của tập trái
      vector<int> matchy;  // Đỉnh ghép tương ứng của tập phải
      vector<int> pre;     // Đỉnh trái nối với tập phải
      vector<bool> visx;   // Mảng đánh dấu đã thăm bên trái
      vector<bool> visy;   // Mảng đánh dấu đã thăm bên phải
      vector<T> lx;
      vector<T> ly;
      vector<vector<T>> g;
      vector<T> slack;
      T inf;
      T res;
      queue<int> q;
      int org_n;
      int org_m;
    
      hungarian(int _n, int _m) {
        org_n = _n;
        org_m = _m;
        n = max(_n, _m);
        inf = numeric_limits<T>::max();
        res = 0;
        g = vector<vector<T>>(n, vector<T>(n));
        matchx = vector<int>(n, -1);
        matchy = vector<int>(n, -1);
        pre = vector<int>(n);
        visx = vector<bool>(n);
        visy = vector<bool>(n);
        lx = vector<T>(n, -inf);
        ly = vector<T>(n);
        slack = vector<T>(n);
      }
    
      void addEdge(int u, int v, int w) {
        g[u][v] = max(w, 0);  // Giá trị âm thà không ghép còn hơn, nên đặt bằng 0
                              // không ảnh hưởng
      }
    
      bool check(int v) {
        visy[v] = true;
        if (matchy[v] != -1) {
          q.push(matchy[v]);
          visx[matchy[v]] = true;  // in S
          return false;
        }
        // Tìm thấy đỉnh chưa ghép mới, cập nhật điểm ghép; mảng pre lưu đỉnh kề với
        // nó trên "cạnh không ghép"
        while (v != -1) {
          matchy[v] = pre[v];
          swap(v, matchx[pre[v]]);
        }
        return true;
      }
    
      void bfs(int i) {
        while (!q.empty()) {
          q.pop();
        }
        q.push(i);
        visx[i] = true;
        while (true) {
          while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v = 0; v < n; v++) {
              if (!visy[v]) {
                T delta = lx[u] + ly[v] - g[u][v];
                if (slack[v] >= delta) {
                  pre[v] = u;
                  if (delta) {
                    slack[v] = delta;
                  } else if (check(
                                 v)) {  // delta=0 nghĩa là có cơ hội thêm vào đồ
                                        // thị con đẳng thức để tìm đường tăng Tìm
                                        // thấy thì return, xây dựng lại cây xen kẽ
                    return;
                  }
                }
              }
            }
          }
          // Không có đường tăng, sửa nhãn đỉnh
          T a = inf;
          for (int j = 0; j < n; j++) {
            if (!visy[j]) {
              a = min(a, slack[j]);
            }
          }
          for (int j = 0; j < n; j++) {
            if (visx[j]) {  // S
              lx[j] -= a;
            }
            if (visy[j]) {  // T
              ly[j] += a;
            } else {  // T'
              slack[j] -= a;
            }
          }
          for (int j = 0; j < n; j++) {
            if (!visy[j] && slack[j] == 0 && check(j)) {
              return;
            }
          }
        }
      }
    
      void solve() {
        // Khởi tạo nhãn đỉnh
        for (int i = 0; i < n; i++) {
          for (int j = 0; j < n; j++) {
            lx[i] = max(lx[i], g[i][j]);
          }
        }
    
        for (int i = 0; i < n; i++) {
          fill(slack.begin(), slack.end(), inf);
          fill(visx.begin(), visx.end(), false);
          fill(visy.begin(), visy.end(), false);
          bfs(i);
        }
    
        // custom
        for (int i = 0; i < n; i++) {
          if (g[i][matchx[i]] > 0) {
            res += g[i][matchx[i]];
          } else {
            matchx[i] = -1;
          }
        }
        cout << res << "\n";
        for (int i = 0; i < org_n; i++) {
          cout << matchx[i] + 1 << " ";
        }
        cout << "\n";
      }
    };
    ```

## Dynamic Hungarian Algorithm

Bài báo gốc [The Dynamic Hungarian Algorithm for the Assignment Problem with Changing Costs](https://www.ri.cmu.edu/publications/the-dynamic-hungarian-algorithm-for-the-assignment-problem-with-changing-costs/)

Bài báo có mã giả rõ ràng hơn [A Fast Dynamic Assignment Algorithm for Solving Resource Allocation Problems](https://www.researchgate.net/publication/352490780_A_Fast_Dynamic_Assignment_Algorithm_for_Solving_Resource_Allocation_Problems)

Bài tập OJ liên quan [DAP](https://www.spoj.com/problems/DAP/)

???+ note "Ý tưởng thuật toán"
    1.  Sửa đổi trọng số giữa một đỉnh $u_i$ và tất cả các đỉnh $v_j$, tức là một hàng trong ma trận trọng số
        -   Sửa đổi nhãn đỉnh $lx(u_i) = max(w_{ij} - v_{j}), \forall j$
        -   Xóa cặp ghép liên quan đến $u_i$
    2.  Sửa đổi trọng số giữa tất cả các đỉnh $u_i$ và một đỉnh $v_j$, tức là một cột trong ma trận trọng số
        -   Sửa đổi nhãn đỉnh $ly(v_j) = max(w_{ij} - u_{i}), \forall i$
        -   Xóa cặp ghép liên quan đến $v_j$
    3.  Sửa đổi trọng số giữa một đỉnh $u_i$ và một đỉnh $v_j$, tức là một phần tử đơn lẻ trong ma trận trọng số
        -   Thực hiện một trong hai thao tác 1 hoặc 2 là được
    4.  Thêm một đỉnh $u_i$ hoặc một đỉnh $v_j$, tức là thêm hoặc xóa một hàng hoặc một cột trong ma trận trọng số
        -   Thực hiện tương ứng theo 1 hoặc 2 là được. Lưu ý thao tác thêm đỉnh ở đây chỉ là thêm đỉnh, không đặt thêm giá trị trọng số riêng, trọng số giữa đỉnh mới thêm và các đỉnh khác là 0.

???+ note "Chứng minh thuật toán"
    -   Giả sử đồ thị ban đầu là $G$, nhãn đỉnh hai bên trái phải là $\alpha^{i}$ và $\beta^{j}$, nhãn đỉnh khả thi là $l$, khi đó $G_l$ là một đồ thị con của $G$, chứa các đỉnh và cạnh trong đồ thị $G$ thỏa mãn $w_{ij} = alpha_{i}+beta_{j}$.
    -   Trong phần thuật toán Hungary ở trên, Định lý 1 đã chứng minh: đối với một bộ nhãn đỉnh khả thi bất kỳ, nếu đồ thị con đẳng thức của nó tồn tại cặp ghép hoàn hảo, thì cặp ghép đó chính là cặp ghép hoàn hảo trọng số cực đại của đồ thị hai phía ban đầu.
    -   Giả sử cặp ghép tối ưu ban đầu là $M^*$. Khi có sự thay đổi, ta sẽ cập nhật nhãn đỉnh khả thi theo quy tắc, đặt nhãn đỉnh sau khi cập nhật là $\alpha^{i^*}$ hoặc $\beta^{j^*}$, sẽ xuất hiện các trường hợp sau:
        1.  Cả một hàng của ma trận trọng số bị sửa đổi. Giả sử hàng bị sửa đổi là hàng $i^*$, tức là tất cả các cạnh của $v_{i^*}$ đều bị sửa đổi, do đó nhãn đỉnh ban đầu của $v_{i^*}$ có thể không còn thỏa mãn điều kiện, vì ta cần $w_{i^{*}j} \leq alpha_{i^*}+beta_{j}$. Nhưng đối với các $u_j$ khác, ngoại trừ các cạnh liên quan đến $i^*$, trọng số cạnh của chúng không đổi, nên nhãn đỉnh của chúng đều hợp lệ. Vì vậy thuật toán sửa đổi nhãn đỉnh liên quan đến $v_{i^*}$ để bộ nhãn này trở thành một bộ nhãn đỉnh khả thi.
        2.  Cả một cột của ma trận trọng số bị sửa đổi. Tương tự, thuật toán sửa đổi nhãn đỉnh để bộ nhãn này trở thành một bộ nhãn đỉnh khả thi.
        3.  Sửa đổi một phần tử trong ma trận trọng số. Sửa đổi tùy ý một trong hai nhãn đỉnh là có thể thỏa mãn điều kiện nhãn đỉnh.
    -   Mỗi lần sửa đổi ma trận trọng số đều liên quan đến một đỉnh cụ thể; đỉnh này có thể ở bên trái hoặc bên phải, nên ta ký hiệu trực tiếp là $x$. Đỉnh này đã được ghép với một đỉnh $y$ nào đó trong cặp ghép tối ưu ban đầu. Mỗi thao tác sửa đổi nhiều nhất chỉ làm cho cặp đỉnh này bị tách ghép (unpair), do đó chỉ cần thực hiện một lượt tìm kiếm trong thuật toán Hungary là có thể thu được một cặp ghép mới, và theo Định lý 1, cặp ghép mới chạy ra là tối ưu.

Đoạn mã dưới đây là mã nguồn do tác giả của bài báo thứ 2 nộp (mã dưới đây là phiên bản tối đa hóa trọng số, trong bài báo gốc là tối thiểu hóa chi phí)

??? note "Mã nguồn tham khảo thuật toán Hungary động"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-weight-match/bigraph-weight-match_1.cpp"
    ```

## Chuyển về mô hình luồng chi phí

Tương tự như [Cặp ghép cực đại trên đồ thị hai phía](./bigraph-match.md), cặp ghép trọng số cực đại trên đồ thị hai phía cũng có thể chuyển về bài toán luồng trên mạng để giải.

Đầu tiên, thêm vào đồ thị một đỉnh nguồn và một đỉnh thu.

Từ đỉnh nguồn nối một cạnh có lưu lượng bằng $1$, chi phí bằng $0$ đến mỗi đỉnh phía trái của đồ thị hai phía; từ mỗi đỉnh phía phải của đồ thị hai phía nối một cạnh có lưu lượng bằng $1$, chi phí bằng $0$ đến đỉnh thu.

Tiếp theo, đối với mỗi cạnh nối đỉnh phía trái $u$ và đỉnh phía phải $v$ có trọng số $w$ trong đồ thị hai phía, nối một cạnh từ $u$ đến $v$ có lưu lượng bằng $1$, chi phí bằng $w$.

Ngoài ra, xét thấy trong cặp ghép trọng số cực đại, số lượng cạnh ghép không nhất thiết phải bằng số lượng cạnh ghép trong cặp ghép cực đại (số lượng cạnh), do đó đối với mỗi đỉnh phía trái, cần nối thêm một cạnh có lưu lượng bằng $1$, chi phí bằng $0$ tới đỉnh thu.

Tìm [Luồng cực đại chi phí cực đại](../flow/min-cost.md) của mạng này sẽ thu được đáp án. Lúc này, lưu lượng cực đại của mạng chắc chắn bằng số lượng đỉnh phía trái, và chi phí cực đại ứng với lưu lượng cực đại đó chính là một phương án cặp ghép trọng số cực đại.

## Bài tập

??? note "[UOJ #80. Cặp ghép trọng số cực đại trên đồ thị hai phía](https://uoj.ac/problem/80)"
    Bài tập mẫu
    
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-weight-match/bigraph-weight-match_2.cpp"
    ```
