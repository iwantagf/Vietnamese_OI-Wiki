author: GitPinkRabbit, Early0v0, Backl1ght, mcendu, ksyx, iamtwz, Xeonacid, kenlig, Menci, Enter-tainer, CCXXXI, hcx2012Git

Trước khi đọc các nội dung sau, bạn nhất định phải nắm rõ phần [Các khái niệm liên quan đến Lý thuyết đồ thị](./concept.md).

Đọc thêm: [Khớp và Cầu](./cut.md).

## Giới thiệu

Như chúng ta đều biết, cây (hoặc rừng) có những tính chất rất tốt và dễ dàng được duy trì bằng nhiều cấu trúc dữ liệu phổ biến.

Trong khi đó, đồ thị tổng quát lại không có những tính chất tốt như vậy; may mắn thay, đôi khi chúng ta có thể chuyển một số bài toán trên đồ thị tổng quát về xét trên cây.

Và cây tròn-vuông (Block forest hoặc Round-square tree)[^ref1] chính là một phương pháp biến đồ thị thành cây. Bài viết này sẽ giới thiệu cách xây dựng, các tính chất và một số ứng dụng của cây tròn-vuông.

Do giới hạn độ dài, một số kết luận trong bài viết này không đi kèm chứng minh; bạn đọc có thể tự tìm hiểu hoặc tự chứng minh.

## Định nghĩa

Cây tròn-vuông ban đầu là một công cụ dùng để xử lý «đồ thị xương rồng» (đồ thị vô hướng mà mỗi cạnh nằm trong không quá một chu trình đơn), tuy nhiên khi khai thác thêm nhiều tính chất của nó, đôi khi chúng ta có thể sử dụng nó trên đồ thị vô hướng tổng quát.

Để giới thiệu cây tròn-vuông, trước tiên cần giới thiệu **thành phần song liên thông đỉnh**.

Một định nghĩa của **đồ thị song liên thông đỉnh** là: giữa hai đỉnh phân biệt bất kỳ trong đồ thị luôn có ít nhất hai đường đi không trùng đỉnh.  
Không trùng đỉnh vừa chỉ trên mỗi đường đi các đỉnh không lặp lại (đường đi đơn), vừa chỉ tập giao của hai đường đi là rỗng (tất nhiên, các đường đi bắt buộc đều đi qua đỉnh xuất phát và đỉnh đích, điều này không nằm trong phạm vi xét).

Có thể thấy với đồ thị chỉ có một đỉnh thì khá khó định nghĩa xem nó có phải là một thành phần song liên thông đỉnh hay không; ở đây ta tạm thời không xét đồ thị có số đỉnh là $1$.

Một định nghĩa gần như tương đương là: đồ thị không tồn tại khớp.  
Định nghĩa này chỉ mất hiệu lực khi trong đồ thị chỉ có hai đỉnh và một cạnh nối giữa chúng. Nó không có khớp, nhưng không thể tìm được hai đường đi không giao nhau, vì chỉ có một đường đi.  
(Cũng có thể hiểu là đường đi đó có thể tính hai lần, thực sự không giao nhau, vì không đi qua đỉnh nào khác.)

Mặc dù định nghĩa nguyên thủy đúng là định nghĩa trước, nhưng để thuận tiện, ta quy ước định nghĩa đồ thị song liên thông đỉnh sử dụng định nghĩa sau.

Còn **thành phần song liên thông đỉnh** của một đồ thị là một **đồ thị con song liên thông đỉnh cực đại**.  
Khác với thành phần liên thông mạnh, v.v., một đỉnh có thể thuộc nhiều thành phần song liên thông đỉnh, nhưng một cạnh chỉ thuộc đúng một thành phần song liên thông đỉnh (nếu dùng định nghĩa trước thì có thể không thuộc bất kỳ thành phần song liên thông đỉnh nào).

Trong cây tròn-vuông, mỗi đỉnh ban đầu tương ứng với một **đỉnh tròn**, mỗi thành phần song liên thông đỉnh tương ứng với một **đỉnh vuông**.  
Do đó có tổng cộng $n+c$ đỉnh, trong đó $n$ là số đỉnh của đồ thị ban đầu, $c$ là số thành phần song liên thông đỉnh của đồ thị ban đầu.

Với mỗi thành phần song liên thông đỉnh, đỉnh vuông tương ứng của nó nối cạnh tới từng đỉnh trong thành phần song liên thông đỉnh này.  
Mỗi thành phần song liên thông đỉnh tạo thành một «đồ thị hình sao», nhiều «đồ thị hình sao» được nối với nhau thông qua các khớp trong đồ thị ban đầu (vì điểm ngăn cách giữa các thành phần song liên thông đỉnh là khớp).

Rõ ràng, mỗi cạnh trong cây tròn-vuông nối một đỉnh tròn và một đỉnh vuông.

Hình dưới đây minh họa một đồ thị cùng các thành phần song liên thông đỉnh và hình thái cây tròn-vuông tương ứng.[^ref2]

![](./images/block-forest1.svg)![](./images/block-forest2.svg)![](./images/block-forest3.svg)

Số đỉnh của cây tròn-vuông nhỏ hơn $2n$, điều này là do số lượng khớp nhỏ hơn $n$, vì vậy hãy chú ý khai báo kích thước các mảng gấp đôi.

Thực ra, nếu đồ thị ban đầu liên thông thì «cây tròn-vuông» mới là một cây; nếu đồ thị ban đầu có $k$ thành phần liên thông thì cây tròn-vuông của nó cũng sẽ tạo thành một rừng gồm $k$ cây.

Nếu một thành phần liên thông nào đó trong đồ thị ban đầu chỉ có một đỉnh thì cần phân tích tùy trường hợp cụ thể; trong các thảo luận sau đây ta không xét các đỉnh cô lập.

## Quá trình xây dựng

Với một đồ thị, làm thế nào để dựng cây tròn-vuông của nó? Nếu đồ thị không liên thông, có thể xét riêng từng đồ thị con liên thông, do đó phần dưới đây chỉ xét đồ thị liên thông.

Vì cây tròn-vuông dựa trên thành phần song liên thông đỉnh, mà thành phần song liên thông đỉnh lại dựa trên khớp, nên chỉ cần dùng phương pháp tương tự tìm khớp là được.

Thuật toán phổ biến để tìm khớp là thuật toán Tarjan; nếu bạn đã biết rồi thì việc hiểu nội dung bên dưới sẽ rất đơn giản, còn nếu chưa biết cũng không sao.

Ta bỏ qua phần Tarjan tìm khớp, giới thiệu trực tiếp thuật toán dùng cho cây tròn-vuông (thực chất là một biến thể của Tarjan):

Thực hiện DFS trên đồ thị, sử dụng hai mảng then chốt là `dfn` và `low` (tương tự Tarjan).

`dfn[u]` lưu thứ tự DFS của đỉnh $u$, tức là khi lần đầu tiên thăm tới $u$ thì nó là đỉnh thứ mấy được thăm.  
`low[u]` lưu thứ tự DFS **nhỏ nhất** của đỉnh mà một đỉnh $v$ nào đó trong cây con của $u$ trên cây DFS có thể đi tới thông qua **tối đa một cạnh ngược hoặc cạnh cây hướng về cha**.  
Nếu chưa từng nghe đến thuật toán Tarjan có thể sẽ hơi khó hiểu, hãy cùng xem một ví dụ:

![](./images/block-forest4.svg)

(Có thể thấy đồ thị này thực ra tương đương với đồ thị trong hình ở trên.)  
Ở đây cạnh cây được vẽ bằng đường thẳng từ trên xuống dưới, cạnh ngược được vẽ bằng đường cong từ dưới lên trên. Số hiệu của đỉnh chính là thứ tự DFS của nó.

Khi đó mảng `low` như sau:

|        $i$        | $1$ | $2$ | $3$ | $4$ | $5$ | $6$ | $7$ | $8$ | $9$ |
| :---------------: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: | :-: |
| $\mathrm{low}[i]$ | $1$ | $1$ | $1$ | $3$ | $3$ | $4$ | $3$ | $3$ | $7$ |

Không quá khó hiểu phải không; chú ý ở đây `low` của $9$ là $7$, có khác biệt với một số cách cài đặt tìm khớp, vì để thuận tiện ta quy định có thể đi lên qua cạnh cha, nhưng tư tưởng chính là giống nhau.

Hàm dùng DFS để tính `dfn` và `low` như sau (ban đầu mảng `dfn` được gán bằng $0$):

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void Tarjan(int u) {
          low[u] = dfn[u] = ++dfc;                // Khởi tạo low bằng dfn của đỉnh hiện tại
          for (int v : G[u]) {                    // Duyệt các đỉnh kề của u
            if (!dfn[v]) {                        // Nếu chưa được thăm
              Tarjan(v);                          // Đệ quy
              low[u] = std::min(low[u], low[v]);  // Đỉnh chưa thăm thì lấy min với low
            } else
              low[u] = std::min(low[u], dfn[v]);  // Đỉnh đã thăm thì lấy min với dfn
          }
        }
        ```
    
    === "Python"
        ```python
        def Tarjan(u):
            global dfc
            dfc = dfc + 1
            low[u] = dfn[u] = dfc  # Khởi tạo low bằng dfn của đỉnh hiện tại
            for v in G[u]:  # Duyệt các đỉnh kề của u
                if dfn[v] == False:  # Nếu chưa được thăm
                    Tarjan(v)  # Đệ quy
                    low[u] = min(low[u], low[v])  # Đỉnh chưa thăm thì lấy min với low
                else:
                    low[u] = min(low[u], dfn[v])  # Đỉnh đã thăm thì lấy min với dfn
        ```

Tiếp theo, ta xét mối liên hệ giữa thành phần song liên thông đỉnh với cây DFS và hai mảng này.

Có thể thấy, mỗi thành phần song liên thông đỉnh trên cây DFS là một cây con liên thông và chứa ít nhất hai đỉnh; đặc biệt, đỉnh cao nhất chỉ nối xuống một đỉnh.

Đồng thời cũng có thể thấy mỗi cạnh cây nằm trong đúng một thành phần song liên thông đỉnh.

Ta xét đỉnh cao nhất $u$ của một thành phần song liên thông đỉnh trên cây DFS, xác định thành phần song liên thông đỉnh này tại $u$, vì cây con của $u$ chứa thông tin của toàn bộ thành phần song liên thông đỉnh đó.

Vì có ít nhất hai đỉnh, xét đỉnh tiếp theo $v$ của thành phần song liên thông đỉnh này, khi đó giữa $u$ và $v$ tồn tại một cạnh cây.

Không khó để nhận ra lúc này chắc chắn có $\mathrm{low}[v]=\mathrm{dfn}[u]$.  
Chính xác hơn, đối với một cạnh cây $u\to v$, $u,v$ nằm trong cùng một thành phần song liên thông đỉnh và $u$ là đỉnh có độ sâu nông nhất trong thành phần song liên thông đỉnh này **khi và chỉ khi** $\mathrm{low}[v]=\mathrm{dfn}[u]$.

Như vậy ta có thể xác định trong quá trình DFS những chỗ nào tồn tại thành phần song liên thông đỉnh, nhưng vẫn chưa thể xác định chính xác tập đỉnh mà thành phần song liên thông đỉnh chứa.

Ta có thể duy trì một ngăn xếp (stack) trong quá trình DFS để lưu các đỉnh chưa xác định xong các thành phần song liên thông đỉnh mà nó thuộc về (có thể có nhiều).

Khi tìm thấy một thành phần song liên thông đỉnh, các đỉnh khác ngoài $u$ trong thành phần song liên thông đỉnh đều tập trung ở đỉnh ngăn xếp, chỉ cần liên tục pop ra khỏi ngăn xếp cho đến khi pop được $v$ là xong.

Tất nhiên, ta có thể đồng thời xử lý các đỉnh được pop ra, chỉ cần nối cạnh giữa chúng với đỉnh vuông mới tạo. Cuối cùng còn phải nối cạnh giữa $u$ và đỉnh vuông đó.

Như vậy đã hoàn thành việc xây dựng cây tròn-vuông; có thể đánh số các đỉnh vuông bắt đầu từ $n+1$ trở đi để phân biệt đỉnh tròn và đỉnh vuông.

Phần này có thể trình bày chưa đủ rõ ràng, dưới đây đính kèm một đoạn code với chú thích chi tiết cùng các câu lệnh xuất giúp dễ hiểu và một bộ test mẫu; khuyên bạn đọc sao chép code về tự chạy thử để hiểu sâu hơn, suy cho cùng code vẫn là thứ giúp hiểu bài tốt nhất (đừng quên bật `c++11`).

???+ note "Cài đặt"
    ```cpp
    #include <algorithm>
    #include <cstdio>
    #include <vector>
    
    constexpr int MN = 100005;
    
    int N, M, cnt;
    std::vector<int> G[MN], T[MN * 2];
    
    int dfn[MN], low[MN], dfc;
    int stk[MN], tp;
    
    void Tarjan(int u) {
      printf("  Enter : #%d\n", u);
      low[u] = dfn[u] = ++dfc;                // Khởi tạo low bằng dfn của đỉnh hiện tại
      stk[++tp] = u;                          // Đưa vào ngăn xếp
      for (int v : G[u]) {                    // Duyệt các đỉnh kề của u
        if (!dfn[v]) {                        // Nếu chưa được thăm
          Tarjan(v);                          // Đệ quy
          low[u] = std::min(low[u], low[v]);  // Đỉnh chưa thăm thì lấy min với low
          if (low[v] == dfn[u]) {  // Đánh dấu đã tìm thấy một thành phần song liên thông đỉnh gốc u
            ++cnt;                 // Tăng số lượng đỉnh vuông
            printf("  Found a New BCC #%d.\n", cnt - N);
            // Pop các đỉnh trong thành phần song liên thông đỉnh (trừ u) ra khỏi stack và nối cạnh trong cây tròn-vuông
            for (int x = 0; x != v; --tp) {
              x = stk[tp];
              T[cnt].push_back(x);
              T[x].push_back(cnt);
              printf("    BCC #%d has vertex #%d\n", cnt - N, x);
            }
            // Chú ý bản thân u cũng phải nối cạnh (nhưng không pop khỏi stack)
            T[cnt].push_back(u);
            T[u].push_back(cnt);
            printf("    BCC #%d has vertex #%d\n", cnt - N, u);
          }
        } else
          low[u] = std::min(low[u], dfn[v]);  // Đỉnh đã thăm thì lấy min với dfn
      }
      printf("  Exit : #%d : low = %d\n", u, low[u]);
      printf("  Stack:\n    ");
      for (int i = 1; i <= tp; ++i) printf("%d, ", stk[i]);
      puts("");
    }
    
    int main() {
      scanf("%d%d", &N, &M);
      cnt = N;  // Số hiệu thành phần song liên thông đỉnh / đỉnh vuông bắt đầu từ N
      for (int i = 1; i <= M; ++i) {
        int u, v;
        scanf("%d%d", &u, &v);
        G[u].push_back(v);  // Thêm cạnh hai chiều
        G[v].push_back(u);
      }
      // Xử lý đồ thị không liên thông
      for (int u = 1; u <= N; ++u)
        if (!dfn[u]) Tarjan(u), --tp;
      // Chú ý khi thoát Tarjan trong stack vẫn còn 1 phần tử là gốc, cần pop nó ra
      return 0;
    }
    ```

Cung cấp một bộ test ví dụ:

```text
13 15
1 2
2 3
1 3
3 4
3 5
4 5
5 6
4 6
3 7
3 8
7 8
7 9
10 11
11 10
11 12
```

Đồ thị tương ứng với ví dụ này (bao gồm cả trường hợp cạnh bội và đỉnh cô lập):

![](./images/block-forest5.svg)

## Bài tập ví dụ

Chúng ta sẽ nói về một số bài tập ví dụ có thể giải bằng cây tròn-vuông.

???+ note "[「APIO2018」铁人两项 (Duathlon)](https://loj.ac/p/2587)"
    ??? note "Tóm tắt đề bài"
        Cho một đơn đồ thị vô hướng, hỏi có bao nhiêu bộ ba $\langle s, c, f \rangle$ ($s, c, f$ đôi một khác nhau) sao cho tồn tại một đường đi đơn xuất phát từ $s$, đi qua $c$ rồi đến $f$.
    
    ??? note "Lời giải"
        Nhắc đến đường đi đơn, nhất định phải kể đến một tính chất rất hay về thành phần song liên thông đỉnh: đối với hai đỉnh trong một thành phần song liên thông đỉnh, hợp của các đường đi đơn giữa chúng bằng đúng chính thành phần song liên thông đỉnh đó.  
        Tức là giữa hai đỉnh phân biệt $u,v$ trong cùng một thành phần song liên thông đỉnh chắc chắn tồn tại một đường đi đơn đi qua một đỉnh $w$ khác cho trước nằm trong cùng thành phần song liên thông đỉnh đó.
        
        Chứng minh tính chất này:
        
        -   Rõ ràng nếu đường đi đơn đã ra khỏi thành phần song liên thông đỉnh thì không thể quay trở lại thành phần song liên thông đỉnh này nữa, nếu không sẽ mâu thuẫn với định nghĩa thành phần song liên thông đỉnh.
        -   Do đó ta chỉ cần xét chứng minh rằng trong một đồ thị song liên thông đỉnh, với ba đỉnh phân biệt bất kỳ $u,v,c$, chắc chắn tồn tại một đường đi đơn từ $u$ đến $v$ đi qua $c$.
        -   Trước tiên loại trừ trường hợp số đỉnh là $2$: nó thỏa mãn tính chất này nhưng không thể chọn ra $3$ đỉnh phân biệt.
        -   Với các trường hợp còn lại, xét xây dựng mô hình luồng trên mạng: đỉnh nguồn nối tới $c$ cạnh có khả năng thông qua là $2$, $u$ và $v$ nối tới đỉnh đích cạnh có khả năng thông qua là $1$.
        -   Cạnh hai chiều $\langle x,y\rangle$ trong đồ thị ban đầu biến thành $x$ nối tới $y$ một cạnh có khả năng thông qua $1$, và $y$ cũng nối tới $x$ một cạnh có khả năng thông qua $1$.
        -   Cuối cùng, gán cho mỗi đỉnh (ngoại trừ đỉnh nguồn, đỉnh đích và $c$) khả năng thông qua bằng $1$; điều này có thể thực hiện bằng cách tách đỉnh.
        -   Vì cạnh từ đỉnh nguồn đến $c$ có khả năng thông qua là $2$, nên nếu luồng cực đại của mạng này bằng $2$ thì chứng tỏ chắc chắn có đường đi đi qua $c$.
        -   Xét định lý Luồng cực đại - Lát cắt cực tiểu, rõ ràng lát cắt cực tiểu nhỏ hơn hoặc bằng $2$, tiếp theo chỉ cần chứng minh lát cắt cực tiểu lớn hơn $1$.
        -   Điều này tương đương với chứng minh việc cắt bỏ bất kỳ cạnh nào có khả năng thông qua bằng $1$ đều không thể làm đỉnh nguồn và đỉnh đích mất liên thông.
        -   Xét cắt cạnh nối $u$ hoặc $v$ với đỉnh đích: theo định nghĩa thứ nhất của thành phần song liên thông đỉnh, tất yếu tồn tại đường đi đơn từ $c$ đến đỉnh còn lại chưa bị cắt.
        -   Xét cắt cạnh sinh ra từ việc tách một đỉnh: điều này tương đương với xóa một đỉnh; theo định nghĩa thứ hai của thành phần song liên thông đỉnh, đồ thị còn lại vẫn liên thông.
        -   Xét cắt một cạnh được dựng từ cạnh ban đầu: điều này tương đương với xóa một cạnh, điều kiện này yếu hơn xóa một đỉnh, rõ ràng vẫn tồn tại đường đi.
        -   Vậy ta đã chứng minh được lát cắt cực tiểu lớn hơn $1$, tức là luồng cực đại bằng $2$. Điều phải chứng minh.
        
        Kết luận này cho chúng ta biết điều gì? Nó cho chúng ta biết rằng: xét đường đi giữa hai đỉnh tròn trên cây tròn-vuông, tập hợp các đỉnh tròn kề với các đỉnh vuông đi qua trên đường đi đó chính bằng tập đỉnh nằm trên các đường đi đơn giữa hai đỉnh trong đồ thị ban đầu.
        
        Quay lại bài toán, xét khi cố định $s$ và $f$, tìm số lượng $c$ hợp lệ: rõ ràng số lượng $c$ hợp lệ bằng số đỉnh trong hợp các đường đi đơn giữa $s,f$ trừ đi $2$ (bỏ chính $s,f$).
        
        Khi đó, sau khi dựng cây tròn-vuông cho đồ thị ban đầu, số đỉnh trên các đường đi đơn giữa hai đỉnh sẽ liên quan đến số lượng đỉnh vuông (thành phần song liên thông đỉnh) và đỉnh tròn đi qua trên đường đi giữa chúng trên cây tròn-vuông.
        
        Tiếp theo là một kỹ thuật thường dùng của cây tròn-vuông: khi thống kê theo đường đi, gán cho các đỉnh những trọng số thích hợp.  
        Trong bài này, trọng số của mỗi đỉnh vuông bằng kích thước của thành phần song liên thông đỉnh tương ứng, còn trọng số của mỗi đỉnh tròn bằng $-1$.
        
        Sau khi gán trọng số như vậy thì tổng trọng số đỉnh trên đường đi giữa hai đỉnh tròn trên cây tròn-vuông bằng đúng kích thước hợp các đường đi đơn trong đồ thị ban đầu trừ đi $2$.
        
        Bài toán quy về thống kê $\sum$ tổng trọng số đường đi giữa hai đỉnh tròn trên cây tròn-vuông.
        
        Đổi góc nhìn, chuyển sang thống kê đóng góp của từng đỉnh vào đáp án, tức là trọng số nhân với số đường đi đi qua nó; điều này có thể tính bằng quy hoạch động trên cây (DP trên cây) đơn giản.
        
        Cuối cùng, đừng quên xử lý trường hợp đồ thị không liên thông. Dưới đây là code tương ứng:
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/graph/code/block-forest/block-forest_1.cpp"
        ```
    
    Nhân tiện nói thêm, bộ test ví dụ vừa rồi có đáp án cho bài này là $212$.

???+ note "[Codeforces #487 E. Tourists](https://codeforces.com/contest/487/problem/E)"
    ??? note "Tóm tắt đề bài"
        Cho một đơn đồ thị vô hướng liên thông, yêu cầu hỗ trợ hai loại thao tác:
        
        1.  Sửa trọng số của một đỉnh.
        
        2.  Truy vấn giá trị nhỏ nhất của trọng số đỉnh trên tất cả các đường đi đơn giữa hai đỉnh.
    
    ??? note "Lời giải"
        Tương tự, ta dựng cây tròn-vuông của đồ thị ban đầu, gán trọng số của đỉnh vuông bằng giá trị nhỏ nhất trong các trọng số của các đỉnh tròn kề với nó; bài toán quy về tìm giá trị nhỏ nhất trên đường đi.
        
        Giá trị nhỏ nhất trên đường đi có thể dùng Heavy-Light Decomposition (HLD) và Cây phân đoạn (Segment Tree) để duy trì, nhưng còn thao tác sửa đổi thì sao?
        
        Một lần sửa trọng số của một đỉnh tròn cần phải sửa tất cả các đỉnh vuông kề với nó, như vậy rất dễ bị đánh kẹt lên tới $O(n)$ lần sửa.
        
        Tận dụng cấu trúc cây của cây tròn-vuông, gán trọng số của đỉnh vuông bằng trọng số nhỏ nhất trong các đỉnh tròn con của nó; khi sửa đổi thì chỉ cần sửa đỉnh vuông cha.
        
        Để duy trì đỉnh vuông, chỉ cần mở cho mỗi đỉnh vuông một `multiset` lưu tập hợp trọng số là được.
        
        Chú ý, khi truy vấn nếu LCA là đỉnh vuông thì còn cần kiểm tra thêm trọng số của đỉnh tròn cha của LCA đó.
        
        Chú ý: số đỉnh của cây tròn-vuông phải khai báo gấp đôi đồ thị ban đầu, nếu không sẽ bị tràn mảng.
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/graph/code/block-forest/block-forest_2.cpp"
        ```

???+ note "[「SDOI2018」战略游戏 (Trò chơi chiến lược)](https://loj.ac/p/2562)"
    ??? note "Tóm tắt đề bài"
        Cho một đơn đồ thị vô hướng liên thông. Có $q$ truy vấn:
        
        Mỗi lần cho một tập đỉnh $S$ ($2 \le |S| \le n$), hỏi có bao nhiêu đỉnh $u$ thỏa mãn $u \notin S$ và sau khi xóa $u$ thì các đỉnh trong $S$ không còn nằm hết trong cùng một thành phần liên thông.
        
        Mỗi bộ test có nhiều bộ dữ liệu.
    
    ??? note "Lời giải"
        Trước tiên dựng cây tròn-vuông, khi đó bài toán trở thành hỏi số lượng đỉnh tròn trong đồ thị con liên thông tương ứng của $S$ trên cây tròn-vuông trừ đi $|S|$.
        
        Làm thế nào để tính số lượng đỉnh tròn trong đồ thị con liên thông đó? Có một cách:
        
        Đưa trọng số của đỉnh tròn lên cạnh nối giữa nó và đỉnh vuông cha của nó, bài toán quy về tìm tổng trọng số cạnh; bài toán này có thể tham khảo một cách giải của [「SDOI2015」寻宝游戏 (Trò chơi tìm kho báu)](https://loj.ac/p/2182).  
        Tức là sắp xếp các đỉnh trong $S$ theo thứ tự DFS, tính tổng khoảng cách giữa hai đỉnh liên tiếp sau khi sắp xếp (bao gồm cả khoảng cách giữa đỉnh đầu và đỉnh cuối), đáp án chính là một nửa tổng khoảng cách đó, vì mỗi cạnh chỉ đi qua đúng hai lần.
        
        Cuối cùng, nếu đỉnh có độ sâu nông nhất trong đồ thị con là đỉnh tròn thì đáp án còn phải cộng thêm $1$, vì chúng ta chưa thống kê đến nó.
        
        Vì có nhiều bộ dữ liệu, cần chú ý khởi tạo lại các mảng.
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/graph/code/block-forest/block-forest_3.cpp"
        ```

## Bài tập luyện thêm

-   [UVa 1464 Traffic Real Time Query](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=447&page=show_problem&problem=4210)
-   [Luogu P4320 道路相遇 (Gặp gỡ trên đường)](https://www.luogu.com.cn/problem/P4320)
-   [Luogu P10517 国土规划 (Quy hoạch lãnh thổ)](https://www.luogu.com.cn/problem/P10517)

## Liên kết ngoài

immortalCO, [圆方树——处理仙人掌的利器 (Cây tròn-vuông — Công cụ sắc bén xử lý đồ thị xương rồng)](https://immortalco.blog.uoj.ac/blog/1955), Universal OJ.

## Tài liệu tham khảo và chú thích

[^ref1]: Năm 2017, bạn Trần Tuấn Côn (陈俊锟) trong bài báo đội tuyển quốc gia Trung Quốc IOI2017 *《〈神奇的子图〉命题报告及其拓展》* đã định nghĩa và đặt tên cho cấu trúc cây tròn-vuông này.

[^ref2]: Trần Tuấn Côn (陈俊锟), *《平凡的圆方树和神奇的（~~动态~~）动态规划》*, Trại đông NOI2018, trang 4.
