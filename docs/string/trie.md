## Định nghĩa

Cây từ điển, tên tiếng Anh là trie. Đúng như tên gọi, đây là một cái cây giống như một cuốn từ điển.

## Giới thiệu

Trước tiên hãy xem một hình minh họa:

![](./images/trie1.svg)

Cây từ điển này sử dụng các cạnh để đại diện cho các chữ cái, đường đi từ nút gốc đến một nút nào đó đại diện cho một string. Ví dụ, $1\to4\to 8\to 12$ biểu diễn string `caa`.

Cấu trúc của trie rất dễ hiểu, ta dùng $\delta(u,c)$ để biểu thị nút tiếp theo mà ký tự $c$ từ nút $u$ trỏ tới, hay nói cách khác là nút của string được tạo thành bằng cách thêm ký tự $c$ vào sau string do nút $u$ đại diện. (Phạm vi giá trị của $c$ phụ thuộc vào kích thước bảng chữ cái, không nhất thiết là $0\sim 26$.)

Đôi khi cần đánh dấu những string nào đã được chèn vào trie, khi kết thúc mỗi lần chèn chỉ cần đánh dấu tại nút đại diện cho string đó là được.

## Cài đặt

Dưới đây là mẫu code đóng gói bằng struct:

=== "C++"
    ```cpp
    struct trie {
      int nex[100000][26], cnt;
      bool exist[100000];  // Xâu ký tự kết thúc tại nút này có tồn tại hay không
    
      void insert(char *s, int l) {  // Chèn xâu ký tự
        int p = 0;
        for (int i = 0; i < l; i++) {
          int c = s[i] - 'a';
          if (!nex[p][c]) nex[p][c] = ++cnt;  // Nếu chưa có thì thêm nút mới
          p = nex[p][c];
        }
        exist[p] = true;
      }
    
      bool find(char *s, int l) {  // Tìm kiếm xâu ký tự
        int p = 0;
        for (int i = 0; i < l; i++) {
          int c = s[i] - 'a';
          if (!nex[p][c]) return 0;
          p = nex[p][c];
        }
        return exist[p];
      }
    };
    ```

=== "Python"
    ```python
    class trie:
        def __init__(self):
            self.nex = [[0 for i in range(26)] for j in range(100000)]
            self.cnt = 0
            self.exist = [
                False
            ] * 100000  # Xâu ký tự kết thúc tại nút này có tồn tại hay không
    
        def insert(self, s):  # Chèn xâu ký tự
            p = 0
            for i in s:
                c = ord(i) - ord("a")
                if not self.nex[p][c]:
                    self.cnt += 1
                    self.nex[p][c] = self.cnt  # Nếu chưa có thì thêm nút mới
                p = self.nex[p][c]
            self.exist[p] = True
    
        def find(self, s):  # Tìm kiếm xâu ký tự
            p = 0
            for i in s:
                c = ord(i) - ord("a")
                if not self.nex[p][c]:
                    return False
                p = self.nex[p][c]
            return self.exist[p]
    ```

=== "Java"
    ```java
    public class Trie {
        int[][] tree = new int[10000][26];
        int cnt = 0;
        boolean[] end = new boolean[10000];
        
        public void insert(String word) {
            int p = 0;
            char[] chars = word.toCharArray();
            for (int i = 0; i < chars.length; i++) {
                int c = chars[i] - 'a';
                if (tree[p][c] == 0) {
                    tree[p][c] = ++cnt;
                }
                p = tree[p][c];
            }
            end[p] = true;
        }
        
        public boolean find(String word) {
            int p = 0;
            char[] chars = word.toCharArray();
            for (int i = 0; i < chars.length; i++) {
                int c = chars[i] - 'a';
                if (tree[p][c] == 0) {
                    return false;
                }
                p = tree[p][c];
            }
            return end[p];
        }
    }
    ```

## Ứng dụng

### Truy vấn string { #truy-vấn-xâu-ký-tự }

Ứng dụng cơ bản nhất của Trie — tìm xem một string có xuất hiện trong "từ điển" hay không.

???+ note "[于是他错误的点名开始了](https://www.luogu.com.cn/problem/P2580)"
    Cho $n$ string tên, sau đó thực hiện $m$ lần điểm danh. Mỗi lần bạn cần trả lời một trong các kết quả: "tên không tồn tại", "lần đầu tiên điểm danh trúng tên này", "đã điểm danh tên này rồi".
    
    $1\le n\le 10^4$, $1\le m\le 10^5$, độ dài tất cả các string không vượt quá $50$.
    
    ??? note "Lời giải"
        Xây dựng trie cho tất cả các tên, sau đó truy vấn trên trie xem string có tồn tại hay không và đã được điểm danh hay chưa; khi điểm danh lần đầu thì đánh dấu là đã điểm danh.
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/string/code/trie/trie_1.cpp"
        ```

### AC Automaton

Trie là một phần của [AC Automaton](./ac-automaton.md).

### Duy trì cực trị XOR

Coi biểu diễn nhị phân của một số như một string, ta có thể dựng được một cây trie với bảng chữ cái là $\{0,1\}$.

???+ note "[BZOJ1954 Đường đi XOR dài nhất](https://hydro.ac/p/bzoj-P1954)"
    Cho một cây có trọng số cạnh, tìm cặp $(u, v)$ sao cho tổng XOR trọng số các cạnh trên đường đi từ $u$ đến $v$ là lớn nhất, in ra giá trị lớn nhất này. Tổng XOR ở đây là phép XOR của tất cả các trọng số cạnh.
    
    Số đỉnh không quá $10^5$, trọng số cạnh nằm trong $[0,2^{31})$.
    
    ??? note "Lời giải"
        Chọn tùy ý một gốc $root$, gọi $T(u, v)$ là tổng XOR trọng số các cạnh trên đường đi giữa $u$ và $v$, khi đó $T(u,v)=T(root, u)\oplus T(root,v)$, vì phần từ [LCA](../graph/lca.md) trở lên được XOR hai lần nên triệt tiêu nhau.
        
        Như vậy, nếu chèn tất cả các $T(root, u)$ vào một cây trie, ta có thể nhanh chóng tìm được $T(root, v)$ có tổng XOR với $T(root, u)$ lớn nhất cho mỗi $T(root, u)$:
        
        Bắt đầu từ gốc của trie, nếu có thể đi sang cây con khác với bit hiện tại của $T(root, u)$ thì đi sang bên đó, nếu không thì không còn lựa chọn nào khác.
        
        Tính đúng đắn của tham lam: nếu đi như vậy, bit này sẽ là $1$; nếu không đi như vậy, bit này sẽ là $0$. Mà các bit cao cần được ưu tiên lớn nhất có thể.
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/string/code/trie/trie_2.cpp"
        ```

### Duy trì tổng XOR

01-trie là chỉ trie có bảng chữ cái là $\{0,1\}$. 01-trie có thể dùng để duy trì tổng XOR của một tập hợp các số, hỗ trợ sửa đổi (xóa + chèn lại) và cộng thêm 1 cho toàn bộ tập hợp (tức là làm cho tất cả các giá trị đang được duy trì tăng thêm `1`, về bản chất là một thao tác sửa đổi đặc biệt).

Nếu muốn duy trì tổng XOR, cần xây dựng trie theo thứ tự từ bit thấp đến bit cao của giá trị.

**Một quy ước**: Trong bài viết, nói từ nút hiện tại **đi lên** chỉ đường đi từ nút hiện tại đến gốc, còn từ nút hiện tại **đi xuống** chỉ cây con của nút hiện tại.

#### Chèn & Xóa

Nếu muốn duy trì tổng XOR, chúng ta **chỉ cần** biết **tính chẵn lẻ** của số lượng `0` và `1` ở một bit nào đó là được, tức là đối với bit `1`, khi và chỉ khi số lượng chữ số `1` tại bit này là số lẻ thì chữ số tại bit này mới là `1`. Hãy luôn ghi nhớ đoạn này: nếu chỉ duy trì tổng XOR, chúng ta chỉ cần biết số lượng chữ số `1` tại một bit nào đó, mà không cần biết rốt cuộc trie đang duy trì những số nào.

Với mỗi nút, chúng ta cần lưu ba đại lượng sau:

-   `ch[o][0/1]` chỉ hai con của nút `o`, `ch[o][0]` chỉ bit tiếp theo là `0`, tương tự `ch[o][1]` chỉ bit tiếp theo là `1`.
-   `w[o]` chỉ số lượng giá trị (trọng số) trên cạnh nối từ nút `o` đến nút cha của nó. Mỗi khi chèn một số `x`, trọng số trên đường đi của `x` sau khi phân tích nhị phân trên trie đều sẽ `+1`.
-   `xorv[o]` chỉ tổng XOR được duy trì bởi cây con gốc `o`.

Code cụ thể để duy trì nút được thể hiện như sau.

```cpp
void maintain(int o) {
  w[o] = xorv[o] = 0;
  if (ch[o][0]) {
    w[o] += w[ch[o][0]];
    xorv[o] ^= xorv[ch[o][0]] << 1;
  }
  if (ch[o][1]) {
    w[o] += w[ch[o][1]];
    xorv[o] ^= (xorv[ch[o][1]] << 1) | (w[ch[o][1]] & 1);
  }
  // w[o] = w[o] & 1;
  // Chỉ cần biết tính chẵn lẻ là được, không cần giá trị cụ thể. Tất nhiên câu
  // lệnh này xóa đi cũng được, vì ở trên cũng chỉ dùng tính chẵn lẻ của nó.
}
```

Code chèn và xóa rất giống nhau.

Những điểm cần lưu ý là:

-   `MAXH` ở đây chỉ độ sâu của trie, tức là ép khoảng cách từ mỗi nút lá đến gốc phải bằng `MAXH`. Đối với một số giá trị khá nhỏ, đôi khi có thể không cần dựng sâu đến thế (ví dụ: nếu chèn số `4`, phân tích thành nhị phân là `100`, chỉ cần chèn 3 bit `001` từ gốc là đủ), nhưng chúng ta vẫn ép chèn đủ `MAXH` bit. Mục đích của việc này là để thuận tiện xử lý nhớ (carry) khi cộng `1` toàn cục. Ví dụ: nếu số ban đầu là `3` (`11`), sau khi tăng lên thành `4` (`100`), nếu lúc đầu chèn `3` chỉ chèn `2` bit thì ở đây sẽ không còn chỗ cho bit nhớ nữa.

-   Khi chèn và xóa, chỉ cần sửa đổi `w[]` của nút lá là được, trong quá trình quay lui sẽ duy trì lại toàn bộ dọc đường đi.

???+ note "Cài đặt"
    ```cpp
    namespace trie {
    constexpr int MAXH = 21;
    int ch[_ * (MAXH + 1)][2], w[_ * (MAXH + 1)], xorv[_ * (MAXH + 1)];
    int tot = 0;
    
    int mknode() {
      ++tot;
      ch[tot][1] = ch[tot][0] = w[tot] = xorv[tot] = 0;
      return tot;
    }
    
    void maintain(int o) {
      w[o] = xorv[o] = 0;
      if (ch[o][0]) {
        w[o] += w[ch[o][0]];
        xorv[o] ^= xorv[ch[o][0]] << 1;
      }
      if (ch[o][1]) {
        w[o] += w[ch[o][1]];
        xorv[o] ^= (xorv[ch[o][1]] << 1) | (w[ch[o][1]] & 1);
      }
      w[o] = w[o] & 1;
    }
    
    void insert(int &o, int x, int dp) {
      if (!o) o = mknode();
      if (dp > MAXH) return (void)(w[o]++);
      insert(ch[o][x & 1], x >> 1, dp + 1);
      maintain(o);
    }
    
    void erase(int o, int x, int dp) {
      if (dp > 20) return (void)(w[o]--);
      erase(ch[o][x & 1], x >> 1, dp + 1);
      maintain(o);
    }
    }  // namespace trie
    ```

#### Cộng 1 toàn cục

Cộng 1 toàn cục nghĩa là làm cho tất cả các giá trị trong cây trie này `+1`.

Phát biểu một cách hình thức, giả sử các giá trị được duy trì trong trie là $V_1, V_2, V_3 \dots V_n$, sau khi cộng 1 toàn cục thì các giá trị được duy trì bên trong phải trở thành $V_1+1, V_2+1, V_3+1 \dots V_n+1$.

```cpp
void addall(int o) {
  swap(ch[o][0], ch[o][1]);
  if (ch[o][0]) addall(ch[o][0]);
  maintain(o);
}
```

##### Quá trình

Hãy suy nghĩ xem phép `+1` trong hệ nhị phân được thực hiện như thế nào.

Chúng ta chỉ cần tìm chữ số `0` xuất hiện đầu tiên từ bit thấp đến bit cao, biến nó thành `1`, sau đó tất cả các chữ số `1` đứng trước vị trí này (tức các bit thấp hơn) đều biến thành `0` là được.

Dưới đây là một vài ví dụ để cảm nhận: (số trong ngoặc biểu thị số thập phân tương ứng)

    1000(8)  + 1 = 1001(9)  ;
    10011(19) + 1 = 10100(20) ;
    11111(31) + 1 = 100000(32);
    10101(21) + 1 = 10110(22) ;
    100000000111111(16447) + 1 = 100000001000000(16448);

Tương ứng với thao tác trên trie, thực chất là hoán đổi hai con trái phải của nó, rồi đệ quy đi xuống dọc theo cạnh `0` **sau khi hoán đổi** là được.

Hãy xem lại định nghĩa của `w[o]`: `w[o]` chỉ số lượng giá trị (trọng số) trên cạnh nối từ nút `o` đến nút cha của nó.

Có cảm thấy định nghĩa này hơi kỳ lạ không? Nếu lưu trọng số của hai cạnh nối tới hai con ở nút cha thì có lẽ sẽ gần với thói quen hơn. Nhưng ở đây, khi hoán đổi hai con trái phải, việc lưu trọng số của cạnh nối lên cha ở nút con rõ ràng là thuận tiện hơn nhiều.

### Hợp nhất 01-trie

Là việc hợp nhất hai 01-trie nói trên lại với nhau, đồng thời hợp nhất các thông tin được duy trì.

Có thể bài viết về hợp nhất trie khá ít, thực ra ý tưởng hợp nhất trie và hợp nhất Segment Tree rất giống nhau, bạn có thể tìm kiếm "hợp nhất Segment Tree" để học cách hợp nhất trie.

Thực ra hợp nhất trie rất đơn giản, chỉ cần xét việc chúng ta có một hàm `int merge(int a, int b)`, hàm này truyền vào chỉ số của hai nút nằm ở cùng vị trí tương đối trên hai cây trie, sau khi hợp nhất xong thì trả về chỉ số của nút sau khi hợp nhất.

#### Quá trình

Xét xem cài đặt như thế nào?

Chia làm ba trường hợp:

-   Nếu `a` không có nút ở vị trí này, nút mới sau khi hợp nhất chính là `b`
-   Nếu `b` không có nút ở vị trí này, nút mới sau khi hợp nhất chính là `a`
-   Nếu cả `a`, `b` đều tồn tại, thì gộp thông tin của `b` vào `a`, nút mới sau khi hợp nhất chính là `a`, sau đó đệ quy xử lý hai con trái phải của `a`.

    **Gợi ý**: Nếu việc hợp nhất yêu cầu gộp `a`, `b` thành một cây mới, ở đây có thể tạo nút mới rồi gộp vào nút mới đó; phần cài đặt ở đây chỉ đơn thuần là gộp thông tin của `b` vào `a`.

#### Cài đặt

```cpp
int merge(int a, int b) {
  if (!a) return b;  // Nếu a không có nút ở vị trí này, trả về b
  if (!b) return a;  // Nếu b không có nút ở vị trí này, trả về a
  /*
    Nếu cả `a`, `b` đều tồn tại,
    thì gộp thông tin của `b` vào `a`.
  */
  w[a] = w[a] + w[b];
  xorv[a] ^= xorv[b];
  /* Không được dùng maintain(),
    maintain() là gộp thông tin hai con của a,
    còn ở đây cần hợp nhất thông tin của hai nút a và b
   */
  ch[a][0] = merge(ch[a][0], ch[b][0]);
  ch[a][1] = merge(ch[a][1], ch[b][1]);
  return a;
}
```

Thực ra mọi trie đều có thể hợp nhất, nói cách khác, hợp nhất trie không chỉ giới hạn ở 01-trie.

???+ note "[【luogu-P6018】【Ynoi2010】Fusion tree](https://www.luogu.com.cn/problem/P6018)"
    Cho một cây gồm $n$ nút, mỗi nút có một trọng số. Có $m$ thao tác.
    Cần hỗ trợ các thao tác sau:
    
    -   Cộng $+1$ vào trọng số của các nút trên cây có khoảng cách bằng $1$ tới một nút $x$. Khoảng cách giữa hai điểm trên cây được định nghĩa là số cạnh trên đường đi ngắn nhất từ điểm này đến điểm kia.
    
    -   Trừ đi $v$ vào trọng số của một nút $x$.
    
    -   Truy vấn tổng XOR trọng số của tất cả các nút trên cây có khoảng cách bằng $1$ tới một nút $x$.
        Với $100\%$ dữ liệu, thỏa mãn $1\le n \le 5\times 10^5$, $1\le m \le 5\times 10^5$, $0\le a_i \le 10^5$, $1 \le x \le n$, $opt\in\{1,2,3\}$.
        Đảm bảo tại mọi thời điểm, trọng số của mỗi nút đều không âm.
    
    ??? note "Lời giải"
        Mỗi nút dựng một cây trie để duy trì trọng số của các con của nó, trie cần hỗ trợ cộng 1 toàn cục.
        Có thể đặt lazy tag trên mỗi nút để đánh dấu lượng tăng thêm của trọng số các con.
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/string/code/trie/trie_3.cpp"
        ```

???+ note "[【luogu-P6623】【省选联考 2020 A 卷】树](https://www.luogu.com.cn/problem/P6623)"
    Cho một cây có gốc $T$ gồm $n$ nút, các nút được đánh số từ $1$, nút gốc là nút $1$, mỗi nút có một trọng số nguyên dương $v_i$.
    Giả sử tất cả các nút nằm trong cây con của nút $x$ (bao gồm cả chính $x$) được đánh số là $c_1,c_2,\dots,c_k$, định nghĩa giá trị của $x$ là:  
    $val(x)=(v_{c_1}+d(c_1,x)) \oplus (v_{c_2}+d(c_2,x)) \oplus \cdots \oplus (v_{c_k}+d(c_k, x))$ trong đó $d(x,y)$  
    biểu thị số cạnh trên đường đi đơn duy nhất giữa nút $x$ và nút $y$ trên cây, $d(x,x) = 0$. $\oplus$ biểu thị phép toán XOR.
    Hãy tính kết quả của $\sum\limits_{i=1}^n val(i)$.
    
    ??? note "Lời giải"
        Xét đóng góp của mỗi nút đối với tất cả các tổ tiên của nó.
        Mỗi nút dựng một trie, ban đầu chỉ lưu trọng số của chính nút đó, sau đó hợp nhất từ dưới lên trên trie của từng nút con, rồi cộng 1 toàn cục, sau khi hoàn tất thì thống kê đáp án.
    
    ??? note "Code tham khảo"
        ```cpp
        constexpr int _ = 526010;
        int n;
        int V[_];
        int debug = 0;
        
        namespace trie {
        constexpr int MAXH = 21;
        int ch[_ * (MAXH + 1)][2], w[_ * (MAXH + 1)], xorv[_ * (MAXH + 1)];
        int tot = 0;
        
        int mknode() {
          ++tot;
          ch[tot][1] = ch[tot][0] = w[tot] = xorv[tot] = 0;
          return tot;
        }
        
        void maintain(int o) {
          w[o] = xorv[o] = 0;
          if (ch[o][0]) {
            w[o] += w[ch[o][0]];
            xorv[o] ^= xorv[ch[o][0]] << 1;
          }
          if (ch[o][1]) {
            w[o] += w[ch[o][1]];
            xorv[o] ^= (xorv[ch[o][1]] << 1) | (w[ch[o][1]] & 1);
          }
          w[o] = w[o] & 1;
        }
        
        void insert(int &o, int x, int dp) {
          if (!o) o = mknode();
          if (dp > MAXH) return (void)(w[o]++);
          insert(ch[o][x & 1], x >> 1, dp + 1);
          maintain(o);
        }
        
        int merge(int a, int b) {
          if (!a) return b;
          if (!b) return a;
          w[a] = w[a] + w[b];
          xorv[a] ^= xorv[b];
          ch[a][0] = merge(ch[a][0], ch[b][0]);
          ch[a][1] = merge(ch[a][1], ch[b][1]);
          return a;
        }
        
        void addall(int o) {
          swap(ch[o][0], ch[o][1]);
          if (ch[o][0]) addall(ch[o][0]);
          maintain(o);
        }
        }  // namespace trie
        
        int rt[_];
        long long Ans = 0;
        vector<int> E[_];
        
        void dfs0(int o) {
          for (int i = 0; i < E[o].size(); i++) {
            int node = E[o][i];
            dfs0(node);
            rt[o] = trie::merge(rt[o], rt[node]);
          }
          trie::addall(rt[o]);
          trie::insert(rt[o], V[o], 0);
          Ans += trie::xorv[rt[o]];
        }
        
        int main() {
          n = read();
          for (int i = 1; i <= n; i++) V[i] = read();
          for (int i = 2; i <= n; i++) E[read()].push_back(i);
          dfs0(1);
          printf("%lld", Ans);
          return 0;
        }
        ```

### Persistent Trie { #cây-từ-điển-bền-bỉ-persistent-trie }

Xem thêm tại [Persistent Trie](../ds/persistent-trie.md).
