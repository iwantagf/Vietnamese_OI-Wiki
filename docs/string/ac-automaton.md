author: Ir1d, Tiphereth-A, sshwy, ksyx, Marcythm, orzAtalod, Xeonacid, Enter-tainer, GavinZhengOI, Henry-ZHR, iamtwz, 383494, abc1763613206, aofall, Chrogeek, CoelacanthusHex, Dafenghh, DanJoshua, Gesrua, kenlig, lyccrius, Menci, opsiff, ouuan, partychicken, Persdre, Ruakker, shuzhouliu, StudyingFather, szdytom, XuYueming520, ZXyaang, alphagocc, c-forrest, Early0v0, GoodCoder666, HeRaNO, liangbob2023, qq2964, r-value, rickyxrc, Rickyxrc, shawlleyw, Unnamed2964, zica87, ZnPdCo, sun2snow

## Tổng quan

AC (Aho–Corasick) Automaton là một otomat được xây dựng **dựa trên cấu trúc của Trie**, kết hợp với **tư tưởng của KMP**, dùng để giải quyết các bài toán như khớp nhiều string mẫu (multi-pattern matching).

Về bản chất, AC Automaton là một otomat trên Trie.

Trước khi đọc bài viết này, vui lòng đọc trước [KMP](./kmp.md) và [Trie](./trie.md).

## Giải thích

Nói một cách đơn giản, việc xây dựng một AC Automaton gồm hai bước:

1.  Cấu trúc Trie cơ bản: đưa tất cả các string mẫu vào một cây Trie;
2.  Tư tưởng KMP: xây dựng con trỏ fail cho tất cả các nút trên cây Trie.

Sau khi xây dựng xong, ta có thể sử dụng nó để thực hiện khớp nhiều string mẫu.

## Xây dựng Trie

Ban đầu, AC Automaton sẽ chèn một số string mẫu vào một Trie, sau đó xây dựng AC Automaton trên Trie đó. Trie này chỉ là Trie thông thường, cứ dựng cây theo phương pháp dựng Trie ban đầu là được.

Cần lưu ý rằng các nút trong Trie biểu diễn tiền tố của một string mẫu nào đó. Trong phần sau, chúng ta cũng sẽ gọi chúng là trạng thái. Một nút biểu diễn một trạng thái, còn các cạnh của Trie chính là các phép chuyển trạng thái.

Một cách hình thức, dùng các string mẫu $s_1,s_2,\cdots,s_n$ để xây dựng Trie, ký hiệu tập hợp tất cả các trạng thái của nó là $Q$.

## Con trỏ fail

AC Automaton sử dụng một con trỏ fail để hỗ trợ việc khớp nhiều string mẫu.

Con trỏ fail của trạng thái $u$ trỏ tới một trạng thái khác $v$, trong đó $v\in Q$, và $v$ là hậu tố dài nhất của $u$ (tức là trong số các trạng thái hậu tố thì chọn trạng thái dài nhất làm con trỏ fail).

So sánh con trỏ fail với con trỏ next trong [KMP](./kmp.md):

1.  Điểm giống nhau: cả hai đều là con trỏ dùng để nhảy khi xảy ra không khớp (mismatch).
2.  Điểm khác nhau: con trỏ next tìm Border dài nhất (tức tiền tố và hậu tố giống nhau dài nhất), còn con trỏ fail trỏ tới hậu tố dài nhất khớp với trạng thái hiện tại trong số tiền tố của tất cả các string mẫu.

Bởi vì KMP chỉ khớp với một string mẫu, còn AC Automaton phải khớp với nhiều string mẫu. Có khả năng nút mà con trỏ fail trỏ tới tương ứng với một string mẫu khác, tiền tố của hai string không giống nhau.

Tóm lại, con trỏ fail của AC Automaton trỏ tới trạng thái hậu tố dài nhất của trạng thái hiện tại.

Lưu ý: Khi AC Automaton thực hiện khớp, tại cùng một vị trí có thể khớp được nhiều string mẫu.

### Xây dựng con trỏ

Dưới đây giới thiệu **tư tưởng cơ bản** để xây dựng con trỏ fail:

Để xây dựng con trỏ fail, có thể tham khảo tư tưởng xây dựng con trỏ next trong KMP.

Xét nút hiện tại $u$ trong Trie, nút cha của $u$ là $p$, $p$ trỏ tới $u$ qua cạnh mang ký tự $c$, tức $\operatorname{trie}(p, c)=u$. Giả sử con trỏ fail của tất cả các nút có độ sâu nhỏ hơn $u$ đều đã được tính.

1.  Nếu $\operatorname{trie}(\operatorname{fail}(p), c)$ tồn tại: thì cho con trỏ fail của $u$ trỏ tới $\operatorname{trie}(\operatorname{fail}(p), c)$. Tương đương với việc thêm một ký tự $c$ vào sau $p$ và $\operatorname{fail}(p)$, tương ứng lần lượt với $u$ và $\operatorname{fail}(u)$;
2.  Nếu $\operatorname{trie}(\operatorname{fail}(p), c)$ không tồn tại: thì ta tiếp tục tìm $\operatorname{trie}(\operatorname{fail}(\operatorname{fail}(p)), c)$. Lặp lại quá trình kiểm tra, nhảy con trỏ fail liên tục cho đến khi tới nút gốc;
3.  Nếu vẫn không tồn tại, thì cho con trỏ fail trỏ tới nút gốc.

Như vậy là hoàn thành việc xây dựng $\operatorname{fail}(u)$.

### Ví dụ

Dưới đây sử dụng hoạt ảnh để minh họa quá trình xây dựng con trỏ fail cho Trie gồm các string $\mathtt{i}$, $\mathtt{he}$, $\mathtt{his}$, $\mathtt{she}$, $\mathtt{hers}$:

1.  Nút màu vàng: nút hiện tại $u$.
2.  Nút màu xanh lục: biểu thị các nút đã duyệt BFS xong.
3.  Cạnh màu cam: con trỏ fail.
4.  Cạnh màu đỏ: con trỏ fail vừa được tính hiện tại.

![](./images/ac-automaton-build-fail.svg)

Chúng ta tập trung phân tích việc xây dựng con trỏ fail của nút $6$:

![](./images/ac-automaton1.svg)

Tìm nút cha của $6$ là $5$, $\operatorname{fail}(5)=10$. Tuy nhiên nút $10$ không có cạnh nối ra ứng với chữ cái $\mathtt{s}$; tiếp tục nhảy tới con trỏ fail của $10$, $\operatorname{fail}(10)=0$. Phát hiện nút $0$ có cạnh nối ra ứng với chữ cái $\mathtt{s}$, trỏ tới nút $7$; do đó $\operatorname{fail}(6)=7$.

Hình dưới đây minh họa trạng thái sau khi xây dựng xong:

![](./images/ac-automaton4.svg)

## Trie và Đồ thị Trie

Hãy chú ý tới hàm xây dựng `build`, mục tiêu của hàm này có hai điều: một là xây dựng con trỏ fail, hai là xây dựng otomat. Các biến liên quan được định nghĩa như sau:

1.  `tr[u].son[c]`: có hai cách hiểu. Ta có thể hiểu đơn giản là một cạnh trên Trie, tức $\operatorname{trie}(u, c)$; cũng có thể hiểu là trạng thái (nút) đạt tới khi thêm một ký tự $c$ vào sau trạng thái (nút) $u$, tức một hàm chuyển trạng thái $\operatorname{trans}(u, c)$. Để thuận tiện, ở phần sau chúng ta sẽ dùng cách hiểu thứ hai.
2.  Hàng đợi `q`: dùng để duyệt BFS cây Trie.
3.  `tr[u].fail`: con trỏ fail của nút $u$.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void build() {
          queue<int> q;
          for (int i = 0; i < 26; i++)
            if (tr[0].son[i]) q.push(tr[0].son[i]);
          while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = 0; i < 26; i++) {
              if (tr[u].son[i]) {
                tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
                q.push(tr[u].son[i]);
              } else
                tr[u].son[i] = tr[tr[u].fail].son[i];
            }
          }
        }
        ```
    
    === "Python"
        ```python
        from collections import deque
        
        
        def build():
            q = deque()
            for i in range(0, 26):
                if tr[0][i] != 0:
                    q.append(tr[0][i])
            while q:
                u = q.popleft()
                for i in range(0, 26):
                    if tr[u][i] != 0:
                        fail[tr[u][i]] = tr[fail[u]][i]
                        q.append(tr[u][i])
                    else:
                        tr[u][i] = tr[fail[u]][i]
        ```

### Giải thích

Hàm `build` đưa các nút vào hàng đợi theo thứ tự BFS để lần lượt tính con trỏ fail. Ở đây nút gốc của Trie là $0$, chúng ta đưa lần lượt các nút con của nút gốc vào hàng đợi. Nếu đưa nút gốc vào hàng đợi, thì trong lần BFS đầu tiên, con trỏ fail của các nút con của nút gốc sẽ bị gán thành chính nó. Vì vậy ta đưa các con của nút gốc vào hàng đợi chứ không đưa nút gốc vào hàng đợi.

Sau đó bắt đầu BFS: mỗi lần lấy nút $u$ ở đầu hàng đợi ($\operatorname{fail}(u)$ đã được tính trong quá trình BFS trước đó), rồi duyệt qua bảng chữ cái (ở đây là $0 \sim 25$, tương ứng $\mathtt{a} \sim \mathtt{z}$, tức các nút con của $u$):

1.  Nếu $\operatorname{trans}(u, c)$ tồn tại, ta gán con trỏ fail của $\operatorname{trans}(u, c)$ bằng $\operatorname{trans}(\operatorname{fail}(u), c)$. Theo mô tả trước đó, lẽ ra ta phải dùng vòng lặp `while` để liên tục nhảy con trỏ fail, kiểm tra xem có tồn tại nút ứng với ký tự $c$ hay không rồi mới gán, nhưng ở đây nhờ xử lý đặc biệt đã đơn giản hóa phần code này, sẽ được giải thích ở bên dưới;
2.  Ngược lại, cho $\operatorname{trans}(u, c)$ trỏ tới trạng thái $\operatorname{trans}(\operatorname{fail}(u), c)$.

Cách xử lý ở đây là thông qua câu lệnh `else` để sửa đổi cấu trúc của Trie, liên kết trạng thái không tồn tại trong Trie tới trạng thái tương ứng của con trỏ fail. Trong Trie ban đầu, mỗi nút đại diện cho một string $S$, là tiền tố của một string mẫu nào đó. Còn sau khi sửa đổi cấu trúc Trie, mặc dù đã thêm nhiều quan hệ chuyển trạng thái, nhưng string mà nút (trạng thái) đại diện là không đổi.

Còn $\operatorname{trans}(S, c)$ tương đương với việc thêm một ký tự $c$ vào sau $S$ để trở thành một trạng thái khác $S'$. Nếu $S'$ tồn tại, điều đó có nghĩa tồn tại một string mẫu có tiền tố là $S'$, ngược lại ta cho $\operatorname{trans}(S, c)$ trỏ tới $\operatorname{trans}(\operatorname{fail}(S), c)$. Do string tương ứng với $\operatorname{fail}(S)$ là hậu tố của $S$, nên string tương ứng với $\operatorname{trans}(\operatorname{fail}(S), c)$ cũng là hậu tố của $S'$.

Nói cách khác, khi nhảy trên Trie, ta chỉ nhảy từ $S$ sang $S'$, tương đương với việc khớp được một $S'$; nhưng khi nhảy trên AC Automaton, ta sẽ nhảy từ $S$ sang hậu tố của $S'$, tức là ta khớp một ký tự $c$, sau đó bỏ đi một phần tiền tố của $S$. Việc bỏ đi tiền tố hiển nhiên là có thể khớp được. Đồng thời nếu string văn bản có thể khớp với $S$, hiển nhiên nó cũng có thể khớp với hậu tố của $S$, nên con trỏ fail cũng đang làm nhiệm vụ bỏ đi phần tiền tố. Cái gọi là con trỏ fail thực chất chính là một tập hợp hậu tố của $S$.

Mảng con `son` của nút trên Trie còn có một cách hiểu khác khá đơn giản: nếu bị không khớp tại vị trí $u$, ta sẽ nhảy tới vị trí $\operatorname{fail}(u)$. Lưu ý rằng điều này có thể khiến ta phải nhảy nhiều lần dọc theo mảng fail mới tới được vị trí tiếp theo có thể khớp. Vì vậy ta có thể dùng `son` để lưu trực tiếp vị trí tiếp theo có thể khớp, như vậy đảm bảo được độ phức tạp thời gian của chương trình.

Việc sửa đổi cấu trúc Trie tại đây giúp cho phép chuyển trạng thái khi khớp trở nên hoàn thiện hơn. Đồng thời nó cũng nén đường đi nhảy con trỏ fail, biến việc vốn dĩ phải nhảy con trỏ fail nhiều lần thành chỉ nhảy một lần.

### Quá trình

Dưới đây sử dụng hoạt ảnh để minh họa quá trình xây dựng:

![](./images/ac-automaton-build-transitions.svg)

1.  Nút màu xanh lam: nút $u$ đang được duyệt BFS.
2.  Cạnh màu xanh lam: cạnh được AC Automaton nối ra khi sửa đổi cấu trúc Trie tại nút hiện tại.
3.  Cạnh màu đen: cạnh được AC Automaton nối ra khi sửa đổi cấu trúc Trie.
4.  Cạnh màu đỏ: con trỏ fail vừa được tính tại nút hiện tại.
5.  Cạnh màu vàng: con trỏ fail.
6.  Cạnh màu xám: cạnh của Trie.

Có thể thấy, rất nhiều cạnh màu đen đan xen đã biến Trie thành **Đồ thị Trie**. Trong hình đã lược bỏ các cạnh màu đen nối về nút gốc (nếu không sẽ rối hơn). Ta tập trung phân tích trường hợp khi duyệt tới nút $5$. Ta tính con trỏ fail của $\operatorname{trans}(5, \mathtt{s})=6$:

![](./images/ac-automaton2.svg)

Chiến lược ban đầu là tìm con trỏ fail, nên ta nhảy tới $\operatorname{fail}(5)=10$ thấy không có cạnh Trie nối ra ứng với $\mathtt{s}$, bèn nhảy tới $\operatorname{fail}(10)=0$, thấy có $\operatorname{trie}(0, \mathtt{s})=7$, nên $\operatorname{fail}(6)=7$; nhưng khi có cạnh đen và cạnh xanh lam, sau khi nhảy tới $\operatorname{fail}(5)=10$ ta đi thẳng theo $\operatorname{trans}(10, \mathtt{s})=7$ là tới ngay nút số $7$.

Đó chính là hai việc mà `build` hoàn thành: xây dựng con trỏ fail và dựng đồ thị Trie. Đồ thị Trie cũng đóng vai trò then chốt khi truy vấn.

## Khớp nhiều string mẫu { #khớp-nhiều-xâu-mẫu }

Tiếp theo phân tích hàm khớp `query`:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        int query(const char t[]) {
          int u = 0, res = 0;
          for (int i = 1; t[i]; i++) {
            u = tr[u].son[t[i] - 'a'];
            for (int j = u; j && tr[j].cnt != -1; j = tr[j].fail) {
              res += tr[j].cnt, tr[j].cnt = -1;
            }
          }
          return res;
        }
        ```
    
    === "Python"
        ```python
        def query(t: str) -> int:
            u, res = 0, 0
            for c in t:
                u = tr[u][ord(c) - ord("a")]
                j = u
                while j and e[j] != -1:
                    res += e[j]
                    e[j] = -1
                    j = fail[j]
            return res
        ```

### Giải thích

Ở đây $u$ đóng vai trò là nút đang khớp hiện tại trên Trie, `res` là đáp án trả về. Vòng lặp duyệt qua string cần khớp, $u$ theo dõi ký tự hiện tại trên Trie. Sử dụng con trỏ fail để tìm ra tất cả các string mẫu khớp được và cộng dồn vào đáp án. Sau đó xóa số lần xuất hiện của string đã khớp về 0 (đánh dấu `-1`), như vậy sẽ không đếm trùng cùng một string. Ở trên chúng ta đã phân tích rằng cấu trúc Trie thực chất là một hàm trans, và sau khi xây dựng xong hàm này, khi khớp string, ta sẽ bỏ đi một phần tiền tố để đạt được sự khớp ở mức tối thiểu. Con trỏ fail lại trỏ tới nhiều trạng thái khớp hơn. Cuối cùng xem một hình minh họa. Đối với otomat vừa rồi:

![](./images/ac-automaton3.svg)

Ta bắt đầu từ nút gốc thử khớp $\mathtt{ushersheishis}$, khi đó sự thay đổi của $p$ sẽ là:

![](./images/ac-automaton-match.svg)

1.  Nút màu đỏ: nút $p$.
2.  Mũi tên màu hồng: bước nhảy của $p$ trên otomat.
3.  Cạnh màu xanh lam: string mẫu khớp thành công.
4.  Nút màu xanh lam: biểu thị nút (trạng thái) khi nhảy con trỏ fail.

## Tối ưu hóa hiệu năng

Bài tập tham khảo trên Luogu [P5357【模板】AC 自动机](https://www.luogu.com.cn/problem/P5357).

Bởi vì trong AC Automaton của chúng ta, mỗi lần khớp đều phải nhảy liên tục theo cạnh fail để tìm tất cả các lần khớp, nhưng làm như vậy hiệu năng khá thấp và sẽ bị quá thời gian (TLE) ở một số bài toán.

Vậy cần tối ưu như thế nào? Trước hết cần biết một tính chất của con trỏ fail: trong một AC Automaton, nếu chỉ giữ lại các cạnh fail, thì đồ thị còn lại chắc chắn là một cái cây.

Điều này là hiển nhiên, vì fail không tạo thành chu trình, và độ sâu chắc chắn nhỏ hơn hiện tại, nên suy ra điều phải chứng minh.

Như vậy việc khớp trên AC Automaton có thể được chuyển thành bài toán tính tổng trên đường đi (xâu chuỗi) của cây fail, chỉ cần tối ưu phần này là được.

Ở đây cung cấp hai hướng tiếp cận.

### Tối ưu bằng sắp xếp Topo

Quan sát thấy thời gian chủ yếu bị lãng phí ở việc lần nào cũng phải nhảy fail. Nếu ta có thể ghi nhận trước, rồi cuối cùng cộng dồn một lượt, thì hiệu năng sẽ được tối ưu.

Do đó ta dựa theo cây fail để thực hiện một lần sắp xếp Topo trên cây hướng vào gốc (in-tree), là có thể tính ra số lần xuất hiện của tất cả các string mẫu trong một lần.

Hàm `build` dựa trên nền tảng ban đầu, bổ sung thêm phần thống kê bậc vào để chuẩn bị cho sắp xếp Topo.

???+ note "Xây dựng"
    ```cpp
    void build() {
      queue<int> q;
      for (int i = 0; i < 26; i++)
        if (tr[0].son[i]) q.push(tr[0].son[i]);
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = 0; i < 26; i++) {
          if (tr[u].son[i]) {
            tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
            tr[tr[tr[u].fail].son[i]].du++;  // Đếm bậc vào
            q.push(tr[u].son[i]);
          } else
            tr[u].son[i] = tr[tr[u].fail].son[i];
        }
      }
    }
    ```

Khi truy vấn chỉ cần đánh dấu vào `ans` của nút tìm được, cuối cùng dùng sắp xếp Topo để tính đáp án.

???+ note "Truy vấn"
    ```cpp
    void query(const char t[]) {
      int u = 0;
      for (int i = 1; t[i]; i++) {
        u = tr[u].son[t[i] - 'a'];
        tr[u].ans++;
      }
    }
    
    void topu() {
      queue<int> q;
      for (int i = 0; i <= tot; i++)
        if (tr[i].du == 0) q.push(i);
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        ans[tr[u].idx] = tr[u].ans;
        int v = tr[u].fail;
        tr[v].ans += tr[u].ans;
        if (!--tr[v].du) q.push(v);
      }
    }
    ```

Cuối cùng là hàm main:

???+ note "Hàm main"
    ```cpp
    int main() {
      // do_something();
      AC::build();
      scanf("%s", s + 1);
      AC::query(s);
      AC::topu();
      for (int i = 1; i <= n; i++) printf("%d\n", AC::ans[idx[i]]);
      // do_another_thing();
    }
    ```

??? note "Code tham khảo tối ưu bằng sắp xếp Topo cho bài mẫu [Luogu P5357「模板」AC 自动机](https://www.luogu.com.cn/problem/P5357)"
    ```cpp
    --8<-- "docs/string/code/ac-automaton/ac-automaton_topu.cpp"
    ```

### Tối ưu bằng DFS

Ý tưởng gần giống với sắp xếp Topo, nhưng chúng ta dùng DFS để thay thế sắp xếp Topo. Thực chất hai phương pháp này về bản chất là giống nhau, đều là tính tổng cây con trên cây fail.

Code đầy đủ vui lòng xem ở mẫu tổng kết 3.

## Quy hoạch động (DP) trên AC Automaton

Phần này sẽ lấy bài [P2292 \[HNOI2004\] L 语言](https://www.luogu.com.cn/problem/P2292) làm ví dụ minh họa.

Không khó để nghĩ ra một ý tưởng ngây thơ: xây dựng AC Automaton, trên AC Automaton chuyển trạng thái qua tất cả các substring của con trỏ fail, cuối cùng lấy giá trị lớn nhất để thu được đáp án.

Code chính như sau. Nếu chưa quen với các định nghĩa kiểu dữ liệu trong code, có thể xem code đầy đủ ở cuối phần này trước:

???+ note "Code chính phần truy vấn"
    ```cpp
    int query(const char t[]) {
      int u = 0, len = strlen(t + 1);
      for (int i = 1; i <= len; i++) dp[i] = 0;
      for (int i = 1; i <= len; i++) {
        u = tr[u].son[t[i] - 'a'];
        for (int j = u; j; j = tr[j].fail) {
          if (tr[j].idx && (dp[i - tr[j].depth] || i - tr[j].depth == 0)) {
            dp[i] = dp[i - tr[j].depth] + tr[j].depth;
          }
        }
      }
      int ans = 0;
      for (int i = 1; i <= len; i++) ans = std::max(ans, dp[i]);
      return ans;
    }
    ```

Nhưng độ phức tạp của ý tưởng này không phải tuyến tính (vì phải nhảy fail của mỗi nút), sẽ bị quá thời gian ở subtask thứ hai, nên cần tối ưu.

Độ dài của tất cả các từ chỉ có $20$, có thể lợi dụng tính chất này để tối ưu bằng nén trạng thái.

Nút thắt cổ chai về thời gian hiện tại chủ yếu nằm ở bước nhảy fail, nếu có thể tối ưu nó xuống $O(1)$, thì có thể đảm bảo giải quyết toàn bộ bài toán trong thời gian tuyến tính chặt chẽ.

Ta có thể lưu lại các độ dài substring có thể có trong $20$ chữ cái trước đó, nén vào trong trạng thái và lưu ở mỗi nút con.

Do đó `build` có thể viết như sau:

???+ note "Xây dựng con trỏ fail"
    ```cpp
    void build() {
      queue<int> q;
      for (int i = 0; i < 26; i++)
        if (tr[0].son[i]) {
          q.push(tr[0].son[i]);
          tr[tr[0].son[i]].depth = 1;
        }
      while (!q.empty()) {
        int u = q.front();
        q.pop();
        int v = tr[u].fail;
        // Cập nhật trạng thái ở đây
        tr[u].stat = tr[v].stat;
        if (tr[u].idx) tr[u].stat |= 1 << tr[u].depth;
        for (int i = 0; i < 26; i++) {
          if (tr[u].son[i]) {
            tr[tr[u].son[i]].fail = tr[tr[u].fail].son[i];
            tr[tr[u].son[i]].depth = tr[u].depth + 1;  // Lưu độ sâu
            q.push(tr[u].son[i]);
          } else
            tr[u].son[i] = tr[tr[u].fail].son[i];
        }
      }
    }
    ```

Sau đó khi truy vấn có thể bỏ đi vòng lặp nhảy fail, đơn giản hóa code như sau:

???+ note "Truy vấn"
    ```cpp
    int query(const char t[]) {
      int u = 0, mx = 0;
      unsigned st = 1;
      for (int i = 1; t[i]; i++) {
        u = tr[u].son[t[i] - 'a'];
        st <<= 1;  // Dịch xuống một vị trí nên độ dài ở mỗi bit đều +1
        if (tr[u].stat & st) st |= 1, mx = i;
      }
      return mx;
    }
    ```

Biến `tr[u].stat` của chúng ta duy trì tập hợp độ dài trên toàn bộ chuỗi fail bắt đầu từ nút $u$ (vì tập độ dài nhỏ hơn $32$ nên không bị ảnh hưởng), còn `st` thì duy trì tập hợp độ dài của $32$ vị trí trước đó (do nén trạng thái tràn số tự nhiên) khi string truy vấn đi tới hiện tại.

Sau phép toán `&`, nếu kết quả khác $0$, điều đó đại diện cho giao của hai tập hợp độ dài là khác rỗng, lúc này ta đã tìm thấy một lần khớp.

??? note "Code đầy đủ cho [P2292 \[HNOI2004\] L 语言](https://www.luogu.com.cn/problem/P2292)"
    ```cpp
    --8<-- "docs/string/code/ac-automaton/ac_automaton_luoguP2292.cpp"
    ```

## Tổng kết

Độ phức tạp thời gian: định nghĩa $|s_i|$ là độ dài của string mẫu, $|S|$ là độ dài của string văn bản, $|\Sigma|$ là kích thước của bảng chữ cái (hằng số, thường là $26$). Nếu có nối đồ thị Trie, độ phức tạp thời gian là $O(\sum|s_i|+n|\Sigma|+|S|)$, trong đó $n$ là số lượng nút trong AC Automaton, và tối đa có thể đạt tới $O(\sum|s_i|)$. Nếu không nối đồ thị Trie, và tránh duyệt các con rỗng khi xây dựng con trỏ fail, độ phức tạp thời gian là $O(\sum|s_i|+|S|)$.

??? note "Code tham khảo cho bài mẫu [Luogu P3808 AC 自动机（简单版）](https://www.luogu.com.cn/problem/P3808)"
    ```cpp
    --8<-- "docs/string/code/ac-automaton/ac-automaton_1.cpp"
    ```

??? note "Code tham khảo cho bài mẫu [Luogu P3796 AC 自动机（简单版 II）](https://www.luogu.com.cn/problem/P3796)"
    ```cpp
    --8<-- "docs/string/code/ac-automaton/ac-automaton_2.cpp"
    ```

??? note "Code tham khảo tối ưu bằng DFS cho bài mẫu [Luogu P5357「模板」AC 自动机](https://www.luogu.com.cn/problem/P5357)"
    ```cpp
    --8<-- "docs/string/code/ac-automaton/ac-automaton_3.cpp"
    ```
