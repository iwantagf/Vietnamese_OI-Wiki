Suffix Tree là một cấu trúc dữ liệu dùng để quản lý tất cả các hậu tố của một string.

## Một số ký hiệu

Gọi string gốc dùng để dựng Suffix Tree là $S$, có độ dài $n$ và bảng chữ cái $\Sigma$.

Đặt $S[i]$ là ký tự thứ $i$ trong $S$, với $1 \le i \le n$.

Đặt $S [l, r]$ là string gồm các ký tự từ vị trí thứ $l$ đến vị trí thứ $r$ trong $S$, gọi là một substring của $S$.

Ký hiệu $S [i, n]$ là hậu tố của $S$ bắt đầu tại $i$, và $S [1, i]$ là tiền tố của $S$ kết thúc tại $i$.

## Định nghĩa

Định nghĩa **Trie hậu tố** của string $S$ là cây Trie thu được bằng cách chèn tất cả các hậu tố của S vào một cây Trie. Trong Trie hậu tố, string tương ứng với nút x là string được tạo thành bằng cách ghép các ký tự đi qua trên đường đi từ nút gốc đến x. Gọi tất cả các nút tương ứng với một hậu tố nào đó của $S$ trong Trie hậu tố là nút hậu tố.

Dễ thấy tính chất ưu việt của Trie hậu tố: các nút khác gốc của nó chấp nhận chính xác tất cả các substring khác rỗng phân biệt của $S$. Tuy nhiên, độ phức tạp thời gian và không gian để dựng Trie hậu tố đều là $O(n^2)$, điều này không thể chấp nhận được trong nhiều trường hợp, vì vậy ta giới thiệu khái niệm Suffix Tree.

Nếu coi tất cả các nút có nhiều hơn một nút con và các nút hậu tố trong Trie hậu tố là các nút then chốt, ta định nghĩa cây Trie nén chỉ giữ lại các nút then chốt, nén các chuỗi nút không then chốt thành một cạnh duy nhất là **Suffix Tree**. Nếu chỉ coi các nút có nhiều hơn một nút con và các nút lá trong Trie hậu tố là các nút then chốt, thì cây Trie nén chỉ giữ lại các nút then chốt đó được định nghĩa là **Suffix Tree ẩn (Implicit Suffix Tree)**. Dễ thấy Suffix Tree ẩn là kết quả của việc nén thêm một bước từ Suffix Tree.

Trong Suffix Tree và Suffix Tree ẩn, mỗi cạnh tương ứng với một string; mỗi nút khác gốc $x$ tương ứng với một tập hợp các string, gồm string đi qua từ nút gốc đến nút cha $fa_x$ của $x$ ghép với một tiền tố khác rỗng bất kỳ của string tương ứng trên cạnh từ $fa_x$ đến $x$, gọi là $str_x$. Đồng thời, trong Suffix Tree ẩn, một hậu tố không tương ứng với nút nào được gọi là **hậu tố ẩn**.

Hình dưới đây từ trái sang phải lần lượt là Trie hậu tố, Suffix Tree và Suffix Tree ẩn được dựng với string gốc $\texttt{cabab}$.

![](./images/suffix-tree1.svg)

Xét việc chèn lần lượt từng hậu tố của $S$ vào Trie hậu tố. Bắt đầu từ lần chèn thứ hai, mỗi lần thêm tối đa một nút có nhiều hơn một nút con và một nút hậu tố, do đó số lượng nút trong Suffix Tree tối đa là $2n$, rất hiệu quả.

## Xây dựng Suffix Tree { #xây-dựng-cây-hậu-tố }

### Thuật toán hỗ trợ thêm ký tự động vào đầu string { #thuật-toán-hỗ-trợ-thêm-ký-tự-động-vào-đầu-xâu }

Cây parent được dựng từ SAM của string đảo ngược chính là Suffix Tree của string này, vì vậy ta chỉ cần thêm lần lượt các ký tự của string đảo ngược vào SAM.

???+ note "Cài đặt tham khảo"
    ```cpp
    struct SuffixAutomaton {
      int tot, lst;
      int siz[N << 1];
      int buc[N], id[N << 1];
    
      struct Node {
        int len, link;
        int ch[26];
      } st[N << 1];
    
      SuffixAutomaton() : tot(1), lst(1) {}
    
      void extend(int ch) {
        int cur = ++tot, p = lst;
        lst = cur;
        siz[cur] = 1, st[cur].len = st[p].len + 1;
        for (; p && !st[p].ch[ch]; p = st[p].link) st[p].ch[ch] = cur;
        if (!p)
          st[cur].link = 1;
        else {
          int q = st[p].ch[ch];
          if (st[q].len == st[p].len + 1)
            st[cur].link = q;
          else {
            int pp = ++tot;
            st[pp] = st[q];
            st[pp].len = st[p].len + 1;
            st[cur].link = st[q].link = pp;
            for (; p && st[p].ch[ch] == q; p = st[p].link) st[p].ch[ch] = pp;
          }
        }
      }
    } SAM;
    ```

### Thuật toán hỗ trợ thêm ký tự động vào cuối string { #thuật-toán-hỗ-trợ-thêm-ký-tự-động-vào-cuối-xâu }

Thuật toán Ukkonen là một thuật toán xây dựng tăng dần (incremental). Ta lần lượt chèn từng ký tự của string $S$ vào cây và duy trì chính xác Suffix Tree hiện tại sau mỗi lần chèn.

#### Thuật toán naive { #thuật-toán-ngây-thơ }

Trước tiên, ta giới thiệu một phương pháp xây dựng khá thô (vét cạn), sử dụng string $\texttt {abbbc}$ để minh họa quá trình này.

Ban đầu tạo một nút gốc, gọi là nút số $0$. Đồng thời trên mỗi cạnh ta duy trì một đoạn $[l,r]$ biểu thị string trên cạnh này là $S[l,r]$. Ngoài ra, duy trì số lượng ký tự đã chèn là $m$, ban đầu bằng $0$.

Đầu tiên chèn ký tự $\texttt a$, kéo thẳng một cạnh từ nút số $0$, đánh dấu là $[1,\infty]$, trỏ tới một nút mới tạo. Ở đây $\infty$ là một giá trị rất lớn, có thể hiểu là vị trí kết thúc của string, nhờ vậy khi chèn ký tự mới, cạnh này sẽ tự động bao gồm cả ký tự mới.

![](./images/suffix-tree2.svg)

Tiếp theo ta chèn ký tự $\texttt b$, tương tự kéo từ $0$ một cạnh, đánh dấu là $[2,\infty]$. Lưu ý rằng ý nghĩa của cạnh $[1,\infty]$ kéo ra trước đó đã tự động thay đổi theo sự thay đổi của điểm kết thúc string, string mà nó biểu diễn biến đổi từ $\texttt a$ thành $\texttt {ab}$. Điều này là chính xác, bởi vì tất cả các hậu tố trước đó đều đã xuất hiện trong cây dưới dạng một nút lá, ta chỉ cần chèn thêm ký tự hiện tại vào cuối tất cả các nút lá là được.

![](./images/suffix-tree3.svg)

Tiếp theo, ta cần chèn lại một ký tự $\texttt b$, nhưng $\texttt b$ là một substring của string đã chèn trước đó, do vậy cây ban đầu đã chứa $\texttt b$. Lúc này, ta không làm gì cả, ghi nhận một giá trị $k$ biểu thị $S[k,m]$ là hậu tố ẩn dài nhất hiện tại.

![](./images/suffix-tree4.svg)

Tiếp theo ta chèn một ký tự $\texttt b$ khác. Vì ký tự $\texttt b$ trước đó chưa được chèn thành công, lúc này $k=3$, đại diện cho hậu tố cần chèn là $\texttt {bb}$. Ta bắt đầu tìm từ gốc xuống dưới string $\texttt {bb}$, phát hiện nó cũng nằm trong cây ban đầu. Tương tự, ta vẫn không làm gì cả.

![](./images/suffix-tree5.svg)

Lưu ý rằng ta không quan tâm đến các hậu tố sau $k$. Bởi vì nếu $S[k,m]$ là một hậu tố ẩn, thì với mọi $l>k$, $S[l,m]$ đều là hậu tố ẩn. Do $S[k,m]$ là hậu tố ẩn nên tồn tại ký tự $c$ sao cho $S[k, m] + c$ là substring của $S$, suy ra $S [ l, m] + c$ cũng là substring của $S$; theo định nghĩa của Suffix Tree ẩn thì $S[ l, m]$ cũng không xuất hiện dưới dạng nút lá.

Tiếp theo ta chèn $\texttt c$, lúc này $k=3$, do đó ta cần đi từ gốc xuống dưới tìm $\texttt {bbc}$, phát hiện nó không có trong cây ban đầu. Ta cần kéo ra một cạnh đi ra là $[5,\infty]$ từ nút đại diện cho $\texttt {bb}$. Nhưng phát hiện nút này thực ra không tồn tại, mà nằm bên trong một cạnh, vì vậy ta cần tách cạnh này ra, tạo một nút mới, rồi từ nút mới tạo đó kéo ra cạnh mà ta cần tạo. Lúc này chèn thành công, cho $k\to k+1$, vì $S[k,m]$ không còn là hậu tố ẩn nữa.

![](./images/suffix-tree6.svg)

Tiếp theo, vì $k$ đã thay đổi, ta lặp lại quá trình này cho đến khi xuất hiện lại hậu tố ẩn, hoặc $k>m$ (trong ví dụ này là trường hợp sau).

![](./images/suffix-tree7.svg)

Quá trình xây dựng kết thúc.

Thuật toán này mỗi lần vét cạn tìm từ gốc xuống dưới và chèn có độ phức tạp tệ nhất là $O(n)$, nên tổng độ phức tạp là $O(n^2)$.

#### Liên kết hậu tố (Suffix Link)

Thuật toán naive chậm chủ yếu là do mỗi lần extend đều phải tìm từ gốc đến vị trí chèn của hậu tố ẩn dài nhất. Vì vậy ta nghĩ đến việc lưu lại vị trí này. Đầu tiên, ta sử dụng một cặp $(now,rem)$ để mô tả hậu tố dài nhất đang bị ẩn $S[k,m]$ hiện tại. Vị trí đạt được khi đi dọc theo cạnh xuất phát từ nút $now$ có ký tự đầu là $S[m-rem+1]$ với độ dài $rem$ sẽ biểu diễn duy nhất một string; mỗi lần chèn ký tự mới, ta chỉ cần tìm kiếm từ vị trí được mô tả bởi $now$ và $rem$.

Bây giờ, ta chỉ cần cập nhật $(now,rem)$ khi $k\to k + 1$. Lúc này nếu $now=0$, chỉ cần cho $rem \to rem-1$, vì hậu tố tiếp theo cần chèn có độ dài bằng độ dài vừa chèn trừ $1$. Ngược lại, giả sử substring tương ứng với $str_{now}$ là $S[l,r]$, ta cần tìm một nút $now'$ tương ứng với $S[l+1,r]$, rồi cho $now\to now'$ là được.

Trước hết có bổ đề: Với mọi nút $x$ không phải nút lá và không phải nút gốc trong Suffix Tree ẩn, tồn tại một nút không phải nút lá khác $y$ trong cây sao cho $str_y$ là substring tương ứng với $str_x$ sau khi xóa đi ký tự đầu tiên.

Chứng minh. Gọi $s$ là string thu được khi xóa ký tự đầu tiên của $str_x$. Theo định nghĩa Suffix Tree ẩn, tồn tại hai ký tự khác nhau $c_1,c_2$ thỏa mãn $str_x + c_1$ và $str_x + c_2$ đều là substring của $S$. Do đó, $s + c_1$ và $s + c_2$ cũng là substring của $S$, nên $s$ trong Trie hậu tố cũng tương ứng với một điểm then chốt có phân nhánh, tức là trong Suffix Tree ẩn tồn tại $y$ sao cho $str_y=s$. Điều phải chứng minh.

Từ bổ đề này, ta định nghĩa $\operatorname{Link}(x)=y$, gọi là **liên kết hậu tố (Suffix Link)** của x. Khi đó $now'=\operatorname{Link}(now)$ chắc chắn tồn tại. Bây giờ ta chỉ cần tìm được $\operatorname{Link}$ của tất cả các nút không phải gốc và không phải lá trong Suffix Tree ẩn là được.

#### Thuật toán Ukkonen

Quy trình tổng thể của thuật toán Ukkonen như sau:

Để xây dựng Suffix Tree ẩn, ta thêm các ký tự của $S$ từ trước ra sau. Giả sử nút gốc là $0$, và hiện tại đã dựng xong Suffix Tree ẩn của $S[1, m]$ cùng với các liên kết hậu tố được duy trì đầy đủ. Hậu tố ẩn dài nhất của $S [1, m]$ là $S [k, m]$, có vị trí trong cây là $(now, rem)$. Đặt $S [m + 1] = x$, bây giờ ta cần thêm ký tự $x$. Lúc này, mỗi hậu tố của $S [1, m]$ đều cần thêm ký tự $x$ vào cuối. Do tất cả các hậu tố hiện đều tương ứng với một nút lá nào đó trong cây và đầu mút phải của cạnh cha chúng là $\infty$, nên không cần duy trì. Vì vậy, bây giờ ta chỉ cần xét ảnh hưởng của việc thêm x vào cuối các hậu tố ẩn lên hình dạng của cây. Trước tiên xét $S [k, m]$, có hai trường hợp:

1.  Tại vị trí $(now, rem)$ đã tồn tại phép chuyển ứng với $x$. Lúc này hình dạng Suffix Tree sẽ không thay đổi. Do $S [k, m+1]$ đã xuất hiện trong Suffix Tree, nên với mọi $l > k$, $S [ l, m + 1]$ cũng sẽ xuất hiện trong Suffix Tree; lúc này chỉ cần cho $rem\to rem + 1$, không cần thực hiện bất kỳ chỉnh sửa nào.
2.  Tại $(now, rem)$ không tồn tại phép chuyển ứng với $x$. Nếu $(now, rem)$ trùng đúng vào một nút trong cây, thì nút này thêm một cạnh đi ra ứng với $x$; ngược lại cần tách cạnh tại vị trí này để tạo một nút mới, rồi thêm cạnh đi ra ứng với $x$ tại nút mới tạo đó. Lúc này với $l > k$, ta chưa biết $S [ l, m]$ sẽ gây ra ảnh hưởng gì lên hình dạng Suffix Tree, nên ta vẫn cần tiếp tục xét $S [k + 1, m]$. Xét cách tìm vị trí của $S [k + 1, m]$ trong Suffix Tree: nếu $now$ khác $0$, có thể sử dụng liên kết hậu tố, cho $now = \operatorname{Link}(now)$; ngược lại, cho $rem\to rem − 1$. Cuối cùng cho $k\to k + 1$, rồi lặp lại quá trình này.

Mỗi bước chỉ tiêu tốn thời gian hằng số, và thuật toán dừng lại sau khi chèn toàn bộ các ký tự, nên độ phức tạp thời gian là $O(n)$.

Do thuật toán Ukkonen chỉ tạo ra được Suffix Tree ẩn của $S$, mà Suffix Tree ẩn trong một số bài toán có thể không mạnh mẽ bằng Suffix Tree, nên khi cần thiết, có thể thêm một ký tự chưa từng xuất hiện vào cuối $S$; khi đó tất cả các hậu tố của S sẽ tương ứng một-một với tất cả các nút lá của cây.

???+ note "Cài đặt tham khảo"
    ```cpp
    struct SuffixTree {
      int ch[M + 5][RNG + 1], st[M + 5], len[M + 5], link[M + 5];
      int s[N + 5];
      int now{1}, rem{0}, n{0}, tot{1};
    
      SuffixTree() { len[0] = inf; }
    
      int new_node(int s, int le) {
        ++tot;
        st[tot] = s;
        len[tot] = le;
        return tot;
      }
    
      void extend(int x) {
        s[++n] = x;
        ++rem;
        for (int lst{1}; rem;) {
          while (rem > len[ch[now][s[n - rem + 1]]])
            rem -= len[now = ch[now][s[n - rem + 1]]];
          int &v{ch[now][s[n - rem + 1]]}, c{s[st[v] + rem - 1]};
          if (!v || x == c) {
            lst = link[lst] = now;
            if (!v)
              v = new_node(n, inf);
            else
              break;
          } else {
            int u{new_node(st[v], rem - 1)};
            ch[u][c] = v;
            ch[u][x] = new_node(n, inf);
            st[v] += rem - 1;
            len[v] -= rem - 1;
            lst = link[lst] = v = u;
          }
          if (now == 1)
            --rem;
          else
            now = link[now];
        }
      }
    } Tree;
    ```

## Ứng dụng

Đường đi từ mọi nút trên Suffix Tree đến gốc đều là một substring khác rỗng của $S$, điều này rất hữu ích khi xử lý nhiều bài toán về string.

Thứ tự DFS của Suffix Tree chính là Suffix Array. Một cây con của Suffix Tree cũng tương ứng với một đoạn trên Suffix Array. Tiền tố chung dài nhất của hai hậu tố trên Suffix Tree chính là LCA của hai nút lá tương ứng với chúng; do đó, tính chất của mảng height trong Suffix Array có thể được hiểu là LCA của một số nút trên cây bằng LCA của nút có thứ tự DFS nhỏ nhất và nút có thứ tự DFS lớn nhất.

## Bài tập ví dụ

### [Luogu P3804 \[Mẫu\] Suffix Automaton (SAM)](https://www.luogu.com.cn/problem/P3804)

Đề bài:

Cho một string $S$ chỉ gồm các chữ cái thường.

Hãy tìm giá trị lớn nhất của tích giữa số lần xuất hiện và độ dài của substring đó, xét trên tất cả các substring của $S$ có số lần xuất hiện khác $1$.

??? note "Lời giải"
    Dựng Suffix Tree ẩn có chèn thêm một ký tự kết thúc. Mọi đường đi xuất phát từ gốc trên cây đều tạo thành một substring. Số lần xuất hiện của một hậu tố hiện chính là số lượng nút lá trong cây con của nút tương ứng; không cần xét hậu tố ẩn, vì số lần xuất hiện của một hậu tố ẩn bằng số lần xuất hiện của hậu tố hiện tương ứng với nút đầu tiên gặp được khi đi xuống, và chắc chắn nó không dài bằng hậu tố hiện đó. Vì vậy ta duyệt toàn bộ cây, tính số lượng nút lá trong cây con của mỗi nút và độ dài đường đi từ mỗi nút đến gốc. Nếu số lượng nút lá $>1$ thì cập nhật đáp án. Độ phức tạp $O(|S||\Sigma|)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/suffix-tree/suffix-tree_1.cpp"
    ```

### [CF235C Cyclical Quest](https://codeforces.com/problemset/problem/235/C)

Đề bài: Cho một string gốc $S$ gồm các chữ cái thường và $n$ string truy vấn, hãy tính tổng số lần xuất hiện trong string gốc của tất cả các string xoay vòng (cyclic shift) của mỗi string truy vấn $x_i$.

??? note "Lời giải"
    Dựng Suffix Tree ẩn có chèn thêm ký tự kết thúc.
    
    Duyệt xem hiện tại đang ở vị trí xoay vòng nào, ghi nhận độ dài tiền tố có thể tìm thấy trên cây.
    
    Lặp lại quá trình tương tự thuật toán Ukkonen, ghi nhận vị trí đang khớp hiện tại $(now,rem)$. Mỗi lần thử khớp tiếp ký tự kế tiếp, nếu thành công thì tiếp tục, ngược lại thoát khỏi vòng lặp.
    
    Nếu một lần nào đó khớp thành công string xoay vòng hiện tại, và string xoay vòng này chưa từng xuất hiện trước đó, thì cập nhật đáp án.
    
    Sau đó khi chuyển sang string xoay vòng tiếp theo, ta cần xóa bỏ ký tự đầu tiên của substring đang khớp hiện tại: điều này tương đương với việc gán $now \to \operatorname{Link}(now)$. Tất nhiên, nếu $now=1$ thì chỉ cần cho $rem\to rem-1$ là được.
    
    Độ phức tạp $O(|S||\Sigma|+\sum|x_i|)$

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/string/code/suffix-tree/suffix-tree_2.cpp"
    ```

## Tài liệu tham khảo

1.  2021 Bài báo Đội tuyển Quốc gia 《后缀树的构建》 (Xây dựng Suffix Tree) — Đại Thần Hân (代晨昕)
2.  [炫酷后缀树魔术 - Blog của EternalAlexander](https://www.luogu.com.cn/blog/EternalAlexander/xuan-ku-hou-zhui-shu-mo-shu)
