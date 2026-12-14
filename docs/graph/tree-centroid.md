author: Ir1d, Marcythm, LucienShui, Anguei, H-J-Granger, CornWorld, ttzc

Bài viết này giới thiệu khái niệm và các tính chất cơ bản của trọng tâm của cây.

## Định nghĩa

Trong một cây $T$, nếu sau khi xóa một đỉnh $v$ nào đó, kích thước của mỗi thành phần liên thông trong đồ thị thu được $T\setminus\{v\}$ đều không vượt quá một nửa số đỉnh của cây ban đầu, thì đỉnh $v$ được gọi là **trọng tâm** (centroid) của cả cây. Kích thước của thành phần liên thông lớn nhất thu được sau khi xóa một đỉnh cũng được gọi là **trọng lượng** (weight) của đỉnh đó. Sử dụng khái niệm này, định nghĩa của trọng tâm có thể được phát biểu là đỉnh có trọng lượng không vượt quá một nửa số đỉnh của cây.

???+ info "«Cây con»"
    Bài viết này có thể đồng thời đề cập đến cây không gốc, cây có gốc, cũng như cây thu được khi đổi gốc của một cây có gốc sang một đỉnh không phải gốc. Để tránh nhầm lẫn, bài viết này sẽ dùng $T$ để biểu thị cây không gốc, và dùng $T^{(v)}$ để biểu thị cây có gốc với gốc là đỉnh $v$. «Cây con» được nhắc đến trong bài viết này đều chỉ cây trong **cây có gốc** được tạo thành bởi một đỉnh và tất cả các đỉnh hậu duệ của nó. Trong cây có gốc $T^{(v)}$, cây con tương ứng với đỉnh $u$ được ký hiệu là $T^{(v)}_u$. Cây con được định nghĩa như vậy đương nhiên bao gồm cả chính toàn bộ cây. Nếu muốn nói rõ là không bao gồm chính toàn bộ cây, nó sẽ được gọi là «cây con thực sự».
    
    «Cây con» trong cây không gốc thường chỉ một đồ thị con liên thông của nó. Khi thảo luận về trọng tâm, một số tác giả dùng từ «cây con» để chỉ riêng đồ thị con liên thông cực đại không chứa một đỉnh nào đó, hoặc chỉ một trong hai thành phần liên thông thu được sau khi xóa một cạnh nào đó. Dễ dàng kiểm chứng rằng tập hợp các «cây con» được định nghĩa theo hai cách này là giống nhau, và không bao gồm chính toàn bộ cây. Do nó không khớp với tập hợp cây con của cây có gốc, bài viết này sẽ tránh sử dụng khái niệm «cây con» cho cây không gốc.
    
    Khi tìm trọng tâm hoặc giải quyết một số bài toán trong thực tế, thường có một gốc cây mặc định. Lúc này, trong các thành phần liên thông thu được khi xóa đỉnh không phải gốc $v$, ngoài các cây con tương ứng với các đỉnh con của đỉnh đó, còn có một cây con «hướng lên trên». Giả sử đỉnh cha của đỉnh $v$ là $u$, cây con «hướng lên trên» này chính là $T_u^{(v)}$. Khi đề cập đến loại đồ thị con này, bài viết sẽ gọi rõ ràng nó là cây con «hướng lên trên». Nếu không có giải thích đặc biệt, các cây con được nhắc đến trong bài viết đều không bao gồm loại cây con «hướng lên trên» này.

Nhận thấy rằng các thành phần liên thông thu được này cũng đều là cây không gốc. Bằng cách xóa đi trọng tâm của cây, một cây sẽ trở thành nhiều cây có kích thước tối đa bằng một nửa cây ban đầu. Đặc tính này của trọng tâm giúp việc áp dụng tư tưởng chia để trị trên cây để giải quyết bài toán trở nên khả thi. Đây chính là [Phân rã trọng tâm](./tree-divide.md#phân-rã-trọng-tâm-centroid-decomposition) (Centroid Decomposition).

## Tính chất

Phần này thảo luận về các tính chất của trọng tâm. Trước hết, trọng tâm của cây có các định nghĩa tương đương sau đây:

???+ note "Định nghĩa tương đương"
    Đỉnh $v$ trong cây $T$ là trọng tâm của nó khi và chỉ khi bất kỳ điều kiện nào sau đây thỏa mãn:
    
    === "Phiên bản cây không gốc"
        1.  Sau khi xóa đỉnh $v$ trong cây, kích thước của mỗi thành phần liên thông trong đồ thị thu được $T\setminus\{v\}$ đều không vượt quá một nửa số đỉnh của cây ban đầu.
        2.  Trong tất cả các kích thước thành phần liên thông lớn nhất thu được sau khi xóa một đỉnh nào đó, giá trị thu được khi xóa đỉnh $v$ là nhỏ nhất.
        3.  Trong tổng khoảng cách từ tất cả các đỉnh trong cây đến một đỉnh nào đó, tổng khoảng cách đến đỉnh $v$ là nhỏ nhất.
    
    === "Phiên bản cây có gốc"
        1.  Khi cây lấy đỉnh $v$ làm gốc, kích thước của bất kỳ cây con thực sự nào đều không vượt quá một nửa số đỉnh của cây ban đầu.
        2.  Trong tất cả các kích thước cây con thực sự lớn nhất khi lấy một đỉnh nào đó làm gốc, giá trị thu được khi lấy đỉnh $v$ làm gốc là nhỏ nhất.
        3.  Trong tổng độ sâu của tất cả các đỉnh khi lấy một đỉnh nào đó làm gốc, tổng độ sâu khi lấy đỉnh $v$ làm gốc là nhỏ nhất.

??? note "Chứng minh"
    Trước hết, đưa ra một số ký hiệu. Hai phiên bản phát biểu cho cây có gốc và cây không gốc hiển nhiên là tương đương. Định nghĩa $W(x)=\max_{u\sim x}|T_u^{(x)}|$, trong đó $u\sim x$ biểu thị $u$ và $x$ kề nhau. Định nghĩa $S(x)=\sum_{u\in T}d(u,x)$, trong đó $d(u,x)$ biểu thị khoảng cách giữa đỉnh $u$ và $x$. Khi đó, định nghĩa 1 tương đương với yêu cầu $W(v)\le |T|/2$, định nghĩa 2 tương đương với yêu cầu $v\in\arg\min_{x\in T}W(x)$, định nghĩa 3 tương đương với yêu cầu $v\in\arg\min_{x\in T}S(x)$. Cần chứng minh rằng ba điều kiện này là tương đương.
    
    Hiểu $S(x)$ là tổng độ sâu các đỉnh khi lấy $x$ làm gốc, xét sự thay đổi của nó khi đổi gốc cây từ đỉnh $v$ sang đỉnh kề $u$. Nhận thấy rằng sau khi xóa cạnh $(v,u)$ trong cây, hai thành phần liên thông thu được lần lượt là cây con $T_v^{(u)}$ và $T_u^{(v)}$. Trước và sau khi đổi gốc, độ sâu của mỗi đỉnh trong cây con $T_v^{(u)}$ đều tăng thêm $1$, độ sâu của mỗi đỉnh trong cây con $T_u^{(v)}$ đều giảm đi $1$, do đó sự thay đổi của tổng độ sâu là
    
    $$
    \Delta S_{v\to u} = S(u) - S(v) = |T_v^{(u)}| - |T_u^{(v)}| = |T| - 2|T_u^{(v)}|.
    $$
    
    Vì vậy, điều kiện của định nghĩa 1 tương đương với yêu cầu $\Delta S_{v\to u}\ge 0$ đúng với mọi đỉnh kề $u$ của $v$, tức là $v$ là điểm cực tiểu địa phương của $S(\cdot)$.
    
    Chuyển sang giả sử $v$ là (một) điểm giá trị nhỏ nhất của $S(\cdot)$ (tức định nghĩa 3), nó chắc chắn tồn tại, và nhất định là điểm cực tiểu địa phương. Xét cây có gốc $T^{(v)}$ lấy $v$ làm gốc. Giả sử $u\neq v$ là một đỉnh không phải gốc, và trên đường đi có hướng từ $v$ đến $u$, đỉnh ngay sau $v$ là $y$ (có thể chính là $u$), đỉnh ngay trước $u$ là $x$ (có thể chính là $v$). Khi đó, vì $T_u^{(x)}\subseteq T_y^{(v)}$, nên ta có
    
    $$
    2|T_x^{(u)}| = 2|T| - 2|T_u^{(x)}| \ge 2|T| - 2|T_y^{(v)}| \ge |T|.
    $$
    
    Trong đó, bước cuối cùng sử dụng sự kiện $v$ là điểm cực tiểu địa phương của $S(\cdot)$. Lúc này, có hai trường hợp:
    
    -   Tồn tại đỉnh $u$ sao cho $2|T_x^{(u)}|=|T|$ đúng. Lúc này, theo bất đẳng thức trên, tất yếu phải có $(x,u)=(v,y)$, và $|T_v^{(u)}|=|T_{u}^{(v)}| = |T|/2$. Nói cách khác, đỉnh $u$ làm cho đẳng thức xảy ra tất yếu kề với $v$; lại vì tổng kích thước của các cây con tương ứng với tất cả các đỉnh kề của $v$ là $|T|-1<|T|$, nên chỉ có thể có duy nhất một đỉnh $u$ như vậy. Lúc này, đối với mọi đỉnh khác $u'\neq u,v$, tất yếu tồn tại $x'\sim u'$ sao cho $|T_{x'}^{(u')}| > |T|/2$. Tập hợp các đỉnh thỏa mãn điều kiện 1 là $\{v,u\}$.
    
        Nhận thấy rằng khi xóa bất kỳ đỉnh nào, tổng kích thước các thành phần liên thông thu được luôn là $|T|-1$, vì vậy chỉ cần có một thành phần liên thông có kích thước không nhỏ hơn $|T|/2$, nó tất yếu là thành phần liên thông lớn nhất. Do đó, trong trường hợp này, $W(v)=W(u)=|T|/2$, và với mọi $u'\neq u,v$ đều có $W(u') > |T|/2$. Vì vậy, tập hợp các đỉnh thỏa mãn điều kiện 2 là $\arg\min W(\cdot) = \{v,u\}$.
    
        Lại vì $\Delta S_{v\to u} = 0$, nên $S(v)=S(u)$. Vì $v$ là điểm giá trị nhỏ nhất, $u$ cũng nhất định là điểm giá trị nhỏ nhất. Còn đối với mọi $u'\neq u,v$ đều tồn tại $x'\sim u'$ sao cho $|T_{x'}^{(u')}| > |T|/2$, điều này vi phạm điều kiện mà điểm cực tiểu địa phương cần thỏa mãn, nên $u'$ nhất định cũng không phải là điểm giá trị nhỏ nhất. Vì vậy, tập hợp các đỉnh thỏa mãn điều kiện 3 là $\arg\min S(\cdot) = \{v,u\}$.
    -   Không tồn tại đỉnh $u$ nào sao cho $2|T_x^{(u)}|=|T|$ đúng. Lúc này, đối với mọi đỉnh $u\neq v$, đều tồn tại đỉnh $x\sim u$ sao cho $|T_x^{(u)}| > |T|/2$. Lặp lại phân tích ở trên, ta thấy đối với mọi đỉnh $u\neq v$, đều có $W(u) > |T|/2$, và $u$ không phải là điểm cực tiểu địa phương của $S(\cdot)$. Do đó, đỉnh thỏa mãn điều kiện 1 chỉ có $v$, và $\arg\min W(\cdot)=\arg\min S(\cdot) = \{v\}$.
    
    Dù trong trường hợp nào, tập hợp thỏa mãn ba điều kiện đều giống nhau. Điều này đã chứng minh ba định nghĩa là tương đương.

Ngoài những định nghĩa tương đương này, trọng tâm của cây còn có các tính chất phổ biến sau đây:

???+ note "Tính chất"
    1.  Nếu trọng tâm của cây không duy nhất, thì có đúng hai trọng tâm. Hai trọng tâm này kề nhau. Hơn nữa, sau khi xóa cạnh nối giữa chúng, cây sẽ trở thành hai thành phần liên thông có kích thước bằng nhau.
    2.  Khi thêm hoặc xóa một lá trên một cây, trọng tâm của nó di chuyển tối đa khoảng cách một cạnh.
    3.  Khi nối hai cây bằng một cạnh để tạo thành một cây mới, trọng tâm của cây mới nằm trên đường đi nối trọng tâm của hai cây ban đầu.
    4.  Trọng tâm của một cây có gốc nhất định nằm trên chuỗi nặng (heavy chain) chứa đỉnh gốc. Trọng tâm của một cây nhất định là tổ tiên của trọng tâm của cây con tương ứng với đỉnh con nặng (heavy child) của đỉnh gốc cây đó.

??? note "Chứng minh"
    Tính chất 1 có thể suy ra từ chứng minh các định nghĩa tương đương của trọng tâm.
    
    Tính chất 2 chỉ cần xét trường hợp thêm một đỉnh lá. Điều này tiếp tục chia thành hai trường hợp:
    
    -   Cây $T$ chỉ có một trọng tâm $v$. Giả sử $x$ là đỉnh lá mới thêm, và trong đồ thị $T\cup\{x\}\setminus\{v\}$ thu được khi xóa đỉnh $v$ trong cây mới, thành phần liên thông chứa $x$ là $B\cup\{x\}$. Vì $v$ là trọng tâm duy nhất của cây $T$, nên $2|B| < |T|$, tức là $2|B|+1\le |T|$. Từ đó suy ra,
    
        $$
        2|B\cup\{x\}| = 2(|B|+1) \le |T| + 1 = |T\cup\{x\}|.
        $$
    
        Do đó, $v$ vẫn là trọng tâm của cây mới $T\cup\{x\}$. Ngay cả khi trọng tâm của cây mới không duy nhất, nó cũng tất yếu là đỉnh kề của $v$. Vì vậy, trọng tâm di chuyển tối đa một cạnh.
    -   Cây $T$ có hai trọng tâm $u,v$. Lúc này, hai thành phần liên thông $T_u^{(v)}$ và $T_v^{(u)}$ thu được khi xóa $(u,v)$ có kích thước bằng nhau, đều bằng $|T|/2$. Không mất tính tổng quát, giả sử đỉnh lá mới thêm $x$ được nối vào thành phần liên thông $T_v^{(u)}$ chứa $v$. Khi đó, vì
    
        $$
        |T_v^{(u)}\cup\{x\}| = |T|/2 + 1 > (|T|+1)/2 = |T\cup\{x\}|/2,
        $$
    
        nên $u$ không còn là trọng tâm của cây mới nữa. Ngược lại, vì sau khi xóa $v$, vẫn còn thành phần liên thông $T_u^{(v)}$ có kích thước $|T|/2$, còn tổng kích thước của các thành phần liên thông khác là
    
        $$
        |T\cup\{x\}| - 1 - |T_u^{(v)}| = |T|/2 \le |T_u^{(v)}|,
        $$
    
        nên $v$ vẫn là trọng tâm của cây mới. Vì số đỉnh của cây mới là số lẻ, trọng tâm tất yếu là duy nhất. Vì vậy, trọng tâm cũng di chuyển tối đa một cạnh.
    
    Tổng hợp phân tích của hai trường hợp, có thể thấy trọng tâm của cây mới nhất định nằm trên đường đi giữa trọng tâm của cây cũ và đỉnh lá mới thêm.
    
    Tính chất 3 có thể được giải thích bằng phương pháp quy nạp. Giả sử khi nối $T$ và $T'$, cạnh mới thêm là $(x,y)$, với $x\in T,y\in T'$. Không mất tính tổng quát, giả sử (một) trọng tâm của cây mới nằm trong $T$. Xét quá trình bắt đầu từ cây $T$, thêm lần lượt từng đỉnh trong cây $T'$ vào làm đỉnh lá của nó. Chọn cố định một trọng tâm $c$ của cây $T$. Có thể chứng minh bằng quy nạp rằng (một) trọng tâm của cây luôn nằm trên đường đi nối $c$ và đỉnh $x$. Bước cơ sở của quy nạp hiển nhiên đúng. Giả sử cho đến một thời điểm nào đó, mệnh đề vẫn đúng. Giả sử trọng tâm lúc này là $v$. Từ phân tích của tính chất 2, trọng tâm của cây mới tất yếu nằm trên đường đi nối đỉnh mới thêm và trọng tâm hiện tại $v$, lại vì nó không di chuyển ra ngoài cây $T$, nên chỉ cần xét phần chung của đường đi với cây $T$, tức là nằm trên đường đi nối trọng tâm hiện tại $v$ và đỉnh $x$. Theo giả thiết quy nạp, $v$ nằm trên đường đi nối $c$ và đỉnh $x$, nên trọng tâm của cây mới cũng tất yếu nằm trên đường đi nối $c$ và đỉnh $x$. Theo phương pháp quy nạp, mệnh đề được chứng minh.
    
    Tính chất 4 chỉ cần kết hợp với [Tính chất của Heavy-Light Decomposition](./hld.md#tính-chất-của-heavy-light-decomposition) là có thể giải thích được. Giả sử (một) trọng tâm của cây $T$ là $v$. Khi đỉnh $v$ là đỉnh gốc, mệnh đề hiển nhiên đúng. Dưới đây giả sử $v$ là đỉnh không phải gốc, và $u$ là đỉnh cha của nó. Vì $|T_u^{(v)}| \le |T|/2$, nên kích thước cây con chứa $v$ ít nhất là $|T|/2$. Tuy nhiên, chỉ cần đường đi từ nó đến đỉnh gốc đi qua một cạnh nhẹ (light edge), kích thước cây con chứa nó sẽ nhỏ hơn hẳn $|T|/2$, mâu thuẫn. Vì vậy, nó tất yếu nằm trên chuỗi nặng chứa đỉnh gốc. Hơn nữa, theo định nghĩa của chuỗi nặng, chuỗi nặng chứa đỉnh gốc trong cây con tương ứng với đỉnh con nặng của đỉnh gốc chính là một phần của chuỗi nặng chứa đỉnh gốc trong cây ban đầu; hơn thế nữa, theo tính chất 3, sau khi thêm đỉnh gốc và các cây con tương ứng với tất cả các đỉnh con nhẹ của nó vào cây con tương ứng với đỉnh con nặng, vị trí trọng tâm sẽ di chuyển dọc theo đường đi giữa trọng tâm hiện tại và đỉnh gốc, do đó trọng tâm mới tất yếu là tổ tiên của trọng tâm cũ (bao gồm cả chính nó).

## Cách tìm

Dựa theo các định nghĩa tương đương của trọng tâm, có hai phương pháp để tìm tất cả các trọng tâm của cây trong thời gian $O(n)$, trong đó $n$ là kích thước của cây.

### DFS thống kê kích thước cây con

Tính kích thước của mỗi cây con thông qua DFS. Với mỗi đỉnh, ghi nhận kích thước của các cây con tương ứng với tất cả các đỉnh con của nó, và lấy tổng số đỉnh trừ đi kích thước cây con hiện tại để thu được kích thước của cây con «hướng lên trên», sau đó có thể tìm được trọng tâm dựa theo định nghĩa.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-centroid/tree-centroid-2.cpp:core"
    ```

### Quy hoạch động đổi gốc (Rerooting DP) thống kê tổng độ sâu

Cũng có thể tính tổng độ sâu của tất cả các đỉnh (tức tổng khoảng cách đến đỉnh gốc hiện tại) khi lấy các đỉnh khác nhau làm gốc thông qua Quy hoạch động đổi gốc (Rerooting DP). Theo định nghĩa, chỉ cần tìm đỉnh làm cho tổng độ sâu này nhỏ nhất là được.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-centroid/tree-centroid-3.cpp:core"
    ```

## Bài tập ví dụ

???+ example "[Codeforces Round 359 (Div. 1) B. Kay and Snowflake](https://codeforces.com/problemset/problem/685/B)"
    Cho một cây có gốc, hãy tìm trọng tâm của mỗi cây con.

??? note "Ý tưởng giải"
    Theo tính chất 4, đối với một cây con lấy đỉnh $u$ làm gốc, trọng tâm của nó nhất định nằm trên đường đi từ trọng tâm của cây con lấy đỉnh con nặng của $u$ làm gốc đến đỉnh $u$.
    
    Tương tự như phương pháp dùng DFS tìm trọng tâm đã đề cập ở trên, đối với mỗi cây con lấy đỉnh $u$ làm gốc, trước tiên tìm trọng tâm của cây con tương ứng với đỉnh con nặng của nó (trọng tâm của đỉnh lá là chính nó), sau đó xuất phát từ trọng tâm đó đi ngược lên trên để kiểm tra xem các đỉnh trên đường đi có phải là trọng tâm hay không; nếu không có đỉnh nào trên đường đi là trọng tâm, thì chính $u$ là trọng tâm.
    
    Do trọng tâm của các cây con trên cùng một chuỗi nặng chỉ di chuyển lên trên dọc theo chuỗi nặng đó, tổng số lần kiểm tra hướng lên trên trên mỗi chuỗi nặng cùng bậc với độ dài của chuỗi nặng, nên có thể tìm được trọng tâm của tất cả các cây con trong thời gian $O(n)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/graph/code/tree-centroid/tree-centroid-1.cpp"
    ```

## Bài tập luyện tập

-   [Gym 101649G Godfather](https://codeforces.com/gym/101649/problem/G)
-   [POJ 1655 Balancing Act](http://poj.org/problem?id=1655)
-   [Luogu P1364 Thiết lập bệnh viện](https://www.luogu.com.cn/problem/P1364)
-   [Codeforces 1406C Link Cut Centroids](https://codeforces.com/contest/1406/problem/C)
-   [Codeforces 708C Centroids](https://codeforces.com/problemset/problem/708/C)

## Tài liệu tham khảo

-   [Một số tính chất và duy trì động "trọng tâm" của cây - fanhq666](https://web.archive.org/web/20181122041458/http://fanhq666.blog.163.com/blog/static/81943426201172472943638)（[Bản đăng lại trên Cnblogs](https://www.cnblogs.com/qlky/p/5781081.html)）
-   [Đường kính của cây, trọng tâm của cây và phân rã trọng tâm - cyendra](https://www.cnblogs.com/zinthos/p/3899075.html)
-   [Tính chất và chứng minh trọng tâm của cây - suxxsfe](https://www.cnblogs.com/suxxsfe/p/13543253.html)
-   «Từ điển Olympic Tin học» Chương 2.4.7.11 1. Trọng tâm của cây
