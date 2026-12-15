author: ouuan, Backl1ght, billchenchina, CCXXXI, ChickenHu, ChungZH, cjsoft, countercurrent-time, diauweb, Early0v0, Enter-tainer, EtaoinWu, H-J-Granger, H-Shen, Henry-ZHR, HeRaNO, hsfzLZH1, huaruoji, iamtwz, imp2002, Ir1d, kenlig, Konano, Lyccrius, Marcythm, Menci, NachtgeistW, PeterlitsZo, psz2007, shuzhouliu, SkqLiao, sshwy, SukkaW, therehello, TrisolarisHD, ttzztztz, vincent-163, WAAutoMaton, Hunter19019

## Định nghĩa

Tổ tiên chung gần nhất (Lowest Common Ancestor, viết tắt là LCA) của hai đỉnh là đỉnh nằm xa gốc nhất trong số các tổ tiên chung của hai đỉnh đó.
Để thuận tiện, ta ký hiệu tổ tiên chung gần nhất của một tập đỉnh $S=\{v_1,v_2,\ldots,v_n\}$ là $\text{LCA}(v_1,v_2,\ldots,v_n)$ hoặc $\text{LCA}(S)$.

## Tính chất

> Phần **Tính chất** trong mục này được dịch từ [wcipeg](http://wcipeg.com/wiki/Lowest_common_ancestor) và có chỉnh sửa.

1.  $\text{LCA}(\{u\})=u$;
2.  $u$ là tổ tiên của $v$ khi và chỉ khi $\text{LCA}(u,v)=u$;
3.  Nếu $u$ không phải tổ tiên của $v$ và $v$ cũng không phải tổ tiên của $u$, thì $u,v$ lần lượt nằm trong hai cây con khác nhau của $\text{LCA}(u,v)$;
4.  Trong thứ tự duyệt tiền thứ tự (pre-order), $\text{LCA}(S)$ xuất hiện trước tất cả các phần tử trong $S$; trong thứ tự duyệt hậu thứ tự (post-order), $\text{LCA}(S)$ xuất hiện sau tất cả các phần tử trong $S$;
5.  Tổ tiên chung gần nhất của hợp hai tập đỉnh là tổ tiên chung gần nhất của hai tổ tiên chung gần nhất tương ứng của hai tập đỉnh đó, tức là $\text{LCA}(A\cup B)=\text{LCA}(\text{LCA}(A), \text{LCA}(B))$;
6.  Tổ tiên chung gần nhất của hai đỉnh chắc chắn nằm trên đường đi ngắn nhất giữa hai đỉnh đó trên cây;
7.  $d(u,v)=h(u)+h(v)-2h(\text{LCA}(u,v))$, trong đó $d$ là khoảng cách giữa hai đỉnh trên cây, $h$ là khoảng cách từ một đỉnh đến gốc cây.

## Phương pháp tìm

### Thuật toán cơ bản

#### Quá trình

Mỗi lần ta có thể chọn đỉnh có độ sâu lớn hơn và cho nó nhảy lên trên. Hiển nhiên trên cây, hai đỉnh này cuối cùng chắc chắn sẽ gặp nhau, và vị trí gặp nhau chính là LCA cần tìm.
Hoặc trước tiên điều chỉnh đỉnh có độ sâu lớn hơn nhảy lên cho đến khi hai đỉnh có cùng độ sâu, sau đó cùng nhảy lên trên, cuối cùng cũng chắc chắn sẽ gặp nhau.

#### Tính chất

Thuật toán cơ bản cần DFS toàn bộ cây khi tiền xử lý với độ phức tạp thời gian là $O(n)$, độ phức tạp thời gian cho mỗi truy vấn là $\Theta(n)$. Nếu cây thỏa mãn tính chất ngẫu nhiên, độ phức tạp thời gian sẽ liên quan đến chiều cao kỳ vọng của cây ngẫu nhiên đó.

### Thuật toán Binary Lifting { #thuật-toán-nâng-nhị-phân-binary-lifting }

#### Quá trình

Thuật toán Binary Lifting là cách tìm LCA kinh điển nhất, là phiên bản cải tiến của thuật toán cơ bản. Bằng cách tiền xử lý mảng $\text{fa}_{x,i}$, con trỏ có thể di chuyển nhanh chóng, giảm đáng kể số lần nhảy. $\text{fa}_{x,i}$ biểu thị tổ tiên thứ $2^i$ của đỉnh $x$. Mảng $\text{fa}_{x,i}$ có thể được tiền xử lý thông qua DFS.

Bây giờ hãy xem cách tối ưu các bước nhảy này:
Ở giai đoạn đầu tiên khi điều chỉnh con trỏ, cần đưa hai đỉnh $u,v$ nhảy về cùng một độ sâu. Tính hiệu độ sâu của hai đỉnh $u,v$, gọi là $y$. Phân tích $y$ theo hệ nhị phân, ta có thể tối ưu $y$ lần nhảy thành "số lượng bit `1` trong biểu diễn nhị phân của $y$" lần nhảy.
Ở giai đoạn thứ hai, ta thử lặp từ $i$ lớn nhất giảm dần về $0$ (bao gồm cả $0$), nếu $\text{fa}_{u,i}\not=\text{fa}_{v,i}$, thì $u\gets\text{fa}_{u,i},v\gets\text{fa}_{v,i}$, khi đó LCA cuối cùng sẽ là $\text{fa}_{u,0}$.

#### Tính chất

Độ phức tạp thời gian tiền xử lý của thuật toán Binary Lifting là $O(n \log n)$, độ phức tạp thời gian cho mỗi truy vấn là $O(\log n)$.
Ngoài ra, thuật toán Binary Lifting có thể hoán đổi hai chiều của mảng `fa` để đặt chiều nhỏ hơn lên trước. Làm vậy giúp giảm số lần cache miss và tăng hiệu năng chương trình.

??? note "Bài tập ví dụ"
    [HDU 2586 How far away?](https://acm.hdu.edu.cn/showproblem.php?pid=2586) Truy vấn đường đi ngắn nhất trên cây.

Có thể tìm LCA trước, rồi kết hợp với tính chất $7$ để giải. Cũng có thể tính trực tiếp kết quả ngay trong lúc tìm LCA.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/graph/code/lca/lca_1.cpp"
    ```

### Thuật toán Tarjan

#### Quá trình

Thuật toán Tarjan là một **thuật toán ngoại tuyến (offline)**, cần sử dụng [DSU](../ds/dsu.md) để lưu đỉnh tổ tiên của một đỉnh nào đó. Cách làm như sau:

1.  Trước tiên nhận các cạnh đầu vào (danh sách kề) và các cạnh truy vấn (lưu trong một danh sách kề khác). Cạnh truy vấn thực chất là cạnh ảo được thêm vào; để thuận tiện, mỗi khi nhập một cạnh truy vấn, ta thêm cả cạnh đó lẫn cạnh ngược của nó vào mảng `queryEdge`.
2.  Sau đó thực hiện một lần DFS, đồng thời dùng mảng `visited` để ghi nhận một đỉnh đã được thăm hay chưa.
3.  Quá trình này có sử dụng **tư tưởng quay lui (backtracking)**: mỗi khi duyệt tới một đỉnh nào đó, ta tạo cho nó một tập hợp mới chỉ chứa chính nó. Sau khi DFS tại cây con gốc là một đỉnh con của nó đã duyệt xong hoàn toàn, ta gộp tập hợp chứa đỉnh con đó vào tập hợp chứa đỉnh hiện tại, và dùng `ancestor` để lưu đỉnh có độ sâu nhỏ nhất trong tập hợp sau khi gộp, tức là đỉnh hiện tại.
4.  Khi quay lui, nếu với đỉnh hiện tại làm điểm đầu, đỉnh còn lại của cạnh truy vấn trong `queryEdge` cũng vừa khéo đã được thăm, thì `ancestor` của tập hợp chứa đỉnh còn lại đó chính là LCA của hai đỉnh, ta cập nhật trực tiếp kết quả LCA cho cạnh truy vấn.
5.  Cuối cùng xuất kết quả.

#### Tính chất

Thuật toán Tarjan cần khởi tạo DSU, nên độ phức tạp thời gian tiền xử lý là $O(n)$.

Thuật toán Tarjan cơ bản xử lý toàn bộ $m$ truy vấn có độ phức tạp thời gian là $O(m \alpha(m+n, n) + n)$, tuy nhiên hằng số của thuật toán Tarjan lớn hơn so với thuật toán Binary Lifting. Tồn tại cách cài đặt $O(m + n)$.

???+ warning "Lưu ý"
    Không tồn tại chuyện "DSU sử dụng trong thuật toán Tarjan LCA cơ bản có tính chất đặc biệt khiến độ phức tạp thời gian cho mỗi lần gọi hàm `find()` là $O(1)$ khấu hao".
    
    Cách cài đặt Tarjan cơ bản dưới đây có độ phức tạp là $O(m \alpha(m+n, n) + n)$. Nếu cần đạt độ phức tạp tuyến tính chặt, có thể tham khảo [bài báo năm 1983 của Gabow và Tarjan](https://dl.acm.org/doi/pdf/10.1145/800061.808753), trong đó trình bày một phương pháp có độ phức tạp $O(m + n)$.

#### Cài đặt

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/graph/code/lca/lca_tarjan.cpp"
    ```

### Chuyển về bài toán RMQ bằng dãy Euler

#### Định nghĩa

Khi thực hiện DFS trên một cây, bất kể là lần đầu ghé thăm hay khi quay lui, mỗi lần đi tới một đỉnh ta đều ghi lại chỉ số của nó, ta sẽ thu được một dãy có độ dài $2n-1$. Dãy này được gọi là dãy Euler của cây.

Trong phần dưới đây, ta ký hiệu vị trí xuất hiện đầu tiên của đỉnh $u$ trong dãy Euler là $pos(u)$ (còn gọi là thứ tự Euler của đỉnh $u$), và ký hiệu bản thân dãy Euler là $E[1..2n-1]$.

#### Quá trình

Khi đã có dãy Euler, bài toán LCA có thể được chuyển về bài toán RMQ trong thời gian tuyến tính, tức là $pos(LCA(u, v))=\min\{pos(k)|k\in E[pos(u)..pos(v)]\}$.

Đẳng thức này không khó để hiểu: trong quá trình đi từ $u$ tới $v$ chắc chắn sẽ đi qua $LCA(u,v)$, nhưng sẽ không đi qua tổ tiên của $LCA(u,v)$. Do đó, đỉnh có thứ tự Euler nhỏ nhất đi qua trên đường đi từ $u$ tới $v$ chính là $LCA(u, v)$.

Độ phức tạp thời gian để tính dãy Euler bằng DFS là $O(n)$, và độ dài của dãy Euler cũng là $O(n)$, nên bài toán LCA có thể chuyển thành bài toán RMQ cùng kích thước trong thời gian $O(n)$.

#### Cài đặt

???+ note "Mã tham khảo"
    ```cpp
    int dfn[N << 1], pos[N], tot, st[30][(N << 1) + 2],
        rev[30][(N << 1) + 2];  // rev biểu thị chỉ số đỉnh ứng với độ sâu nhỏ nhất
    
    void dfs(int cur, int dep) {
      dfn[++tot] = cur;
      depth[tot] = dep;
      pos[cur] = tot;
      for (int i = head[t]; i; i = side[i].next) {
        int v = side[i].to;
        if (!pos[v]) {
          dfs(v, dep + 1);
          dfn[++tot] = cur, depth[tot] = dep;
        }
      }
    }
    
    void init() {
      for (int i = 2; i <= tot + 1; ++i)
        lg[i] = lg[i >> 1] +
                1;  // Tiền xử lý lg thay cho hàm thư viện log2 để tối ưu hằng số
      for (int i = 1; i <= tot; i++) st[0][i] = depth[i], rev[0][i] = dfn[i];
      for (int i = 1; i <= lg[tot]; i++)
        for (int j = 1; j + (1 << i) - 1 <= tot; j++)
          if (st[i - 1][j] < st[i - 1][j + (1 << i - 1)])
            st[i][j] = st[i - 1][j], rev[i][j] = rev[i - 1][j];
          else
            st[i][j] = st[i - 1][j + (1 << i - 1)],
            rev[i][j] = rev[i - 1][j + (1 << i - 1)];
    }
    
    int query(int l, int r) {
      int k = lg[r - l + 1];
      return st[k][l] < st[k][r + 1 - (1 << k)] ? rev[k][l]
                                                : rev[k][r + 1 - (1 << k)];
    }
    ```

Khi cần truy vấn LCA của cặp đỉnh $(u, v)$, ta chỉ cần truy vấn đỉnh đại diện cho giá trị nhỏ nhất trên đoạn $[\min\{pos[u], pos[v]\}, \max\{pos[u], pos[v]\}]$ là được.

Nếu dùng Sparse Table để giải quyết bài toán RMQ, thuật toán này không hỗ trợ cập nhật trực tuyến (online), độ phức tạp thời gian tiền xử lý là $O(n\log n)$, và độ phức tạp thời gian cho mỗi truy vấn LCA là $O(1)$.

### Chuyển về bài toán RMQ bằng thứ tự DFS

Độ dài của dãy Euler là $2n-1$, nên hằng số thời gian và không gian hơi lớn. Thực tế, có thể tận dụng trực tiếp dấu thời gian DFS $\operatorname{dfn}$ để tìm LCA.

Xét LCA của cặp đỉnh $(u,v)$, đặt $d=\operatorname{LCA}(u,v)$. Nếu $u=v$ thì $d=u$, cần xử lý riêng trường hợp này. Ngược lại, không mất tính tổng quát, giả sử $\operatorname{dfn}(u) < \operatorname{dfn}(v)$; khi đó, $v$ chắc chắn không phải là tổ tiên của $u$. Khác với dãy Euler, trong thứ tự DFS, trên đoạn $(\operatorname{dfn}(u), \operatorname{dfn}(v)]$ sẽ không xuất hiện $d$. Tuy nhiên, nó chắc chắn chứa đỉnh con của $d$ nằm trên đường đi từ $d$ đến $v$. Bất kể $u$ có phải là tổ tiên của $v$ hay không, điều này luôn đúng. Vì vậy, chỉ cần tìm đỉnh có độ sâu nhỏ nhất trong đoạn $[\operatorname{dfn}(u) + 1, \operatorname{dfn}(v)]$ (không nhất thiết duy nhất), thì đỉnh cha của nó chắc chắn là LCA. Trong đó, lý do đoạn bắt đầu từ $\operatorname{dfn}(u) + 1$ là: nếu $u$ là tổ tiên của $v$, khi đoạn chứa $u$ thì đỉnh có độ sâu nhỏ nhất sẽ là chính $u$, mà cha của $u$ lại không phải LCA.

Do đó, việc tìm LCA lại trở thành một bài toán RMQ.

Nếu không muốn lưu thêm thông tin độ sâu và đỉnh cha, có thể lưu trực tiếp $\operatorname{fa}(u)$ tại vị trí $\operatorname{dfn}(u)$ trong thứ tự DFS. Sau đó, trên dãy này, sử dụng dấu thời gian để so sánh hai giá trị. Khi đó, giá trị có dấu thời gian nhỏ nhất trong đoạn $[\operatorname{dfn}(u) + 1, \operatorname{dfn}(v)]$ của dãy này chính là $\operatorname{LCA}(u,v)$. Nguyên nhân là vì các đỉnh trong đoạn $[\operatorname{dfn}(u) + 1, \operatorname{dfn}(v)]$ chắc chắn là hậu duệ thực sự của $d$, nên dấu thời gian DFS của cha các đỉnh này không thể nhỏ hơn $\operatorname{dfn}(d)$; còn tại vị trí đỉnh con của $d$ trong đoạn này thì đạt đúng giá trị nhỏ nhất $\operatorname{dfn}(d)$, và theo lập luận ở trên, đỉnh con như vậy chắc chắn tồn tại.

Quá trình chuyển bài toán LCA sang RMQ bằng thứ tự DFS tốn $O(n)$, tổng độ phức tạp phụ thuộc vào phương pháp RMQ được sử dụng. Dưới đây là cài đặt tham khảo sử dụng Sparse Table với tiền xử lý $O(n\log n)$ và truy vấn $O(1)$:

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/lca/lca-dfs.cpp:lca"
    ```

### Heavy-Light Decomposition (HLD)

LCA chính là đỉnh được trỏ bởi con trỏ có độ sâu nhỏ hơn khi hai con trỏ nhảy lên cùng một chuỗi nặng (heavy chain).

Độ phức tạp thời gian tiền xử lý của Heavy-Light Decomposition là $O(n)$, độ phức tạp thời gian cho mỗi truy vấn là $O(\log n)$, và hằng số tương đối nhỏ.

### Link Cut Tree

Trong [Link Cut Tree](../ds/lct.md), giả sử hai đỉnh thực hiện thao tác [access](../ds/lct.md#access) liên tiếp lần lượt là `u` và `v`, thì đỉnh được trả về bởi thao tác [access](../ds/lct.md#access) thứ hai chính là LCA của `u` và `v`.

Khi không có các thao tác link và cut, độ phức tạp thời gian cho mỗi truy vấn khi dùng Link Cut Tree là $O(\log n)$.

### RMQ chuẩn

Ở trên đã đề cập đến việc chuyển bài toán LCA sang bài toán RMQ nhờ thứ tự Euler, với điểm nghẽn nằm ở RMQ. Nếu có thể giải RMQ trong $O(n) \sim O(1)$, thì cũng có thể tìm LCA trong $O(n) \sim O(1)$.

Nhận thấy thứ tự Euler thỏa mãn hiệu giữa hai số liền kề là 1 hoặc -1, nên có thể sử dụng [±1 RMQ](../topic/rmq.md#1-rmq) với độ phức tạp $O(n) \sim O(1)$.

Độ phức tạp thời gian $O(n) \sim O(1)$, độ phức tạp không gian $O(n)$, hỗ trợ truy vấn trực tuyến (online), hằng số lớn.

#### Bài tập ví dụ [Luogu P3379【Mẫu】Tổ tiên chung gần nhất (LCA)](https://www.luogu.com.cn/problem/P3379)

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/graph/code/lca/lca_2.cpp"
    ```

## Bài tập

-   [祖孙询问 (Truy vấn tổ tiên - hậu duệ)](https://loj.ac/problem/10135)
-   [货车运输 (Vận chuyển xe tải)](https://loj.ac/problem/2610)
-   [点的距离 (Khoảng cách giữa hai đỉnh)](https://loj.ac/problem/10130)

## Tài liệu tham khảo

-   [冷门科技——DFS 序求 LCA by Alex\_Wei - 洛谷](https://www.luogu.com.cn/article/pu52m9ue)
