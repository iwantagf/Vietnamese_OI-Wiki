## Tô màu đỉnh

(Nội dung dưới đây thảo luận về đồ thị vô hướng không có khuyên)

Tô màu các đỉnh của một đồ thị vô hướng sao cho hai đỉnh kề nhau không được cùng màu. Nếu G có thể tô bằng $k$ màu ($k$-tô màu được), nhưng không thể tô bằng $(k-1)$ màu, thì $k$ được gọi là sắc số của G, ký hiệu là $\chi(G)$.

Với mọi đồ thị G, ta có $\chi(G) \leq \Delta(G) + 1$, trong đó $\Delta(G)$ là bậc lớn nhất.

### Định lý Brooks

Giả sử đồ thị liên thông không phải là đồ thị đầy đủ và cũng không phải là chu trình lẻ, khi đó $\chi(G) \leq \Delta(G)$.

#### Chứng minh

???+ note "Chứng minh"
    Đặt $|V(G)|=n$, xét phương pháp quy nạp toán học.
    
    Trước hết, khi $n\leq 3$, mệnh đề hiển nhiên đúng.
    
    Tiếp theo, giả sử mệnh đề đúng với $n-1$, dưới đây chúng ta sẽ từng bước làm mạnh hơn mệnh đề.
    
    Không mất tính tổng quát, ta chỉ cần xét đồ thị $\Delta(G)$-chính quy, vì đối với đồ thị không chính quy, có thể xem như được tạo thành bằng cách xóa đi một số cạnh trong đồ thị chính quy, và quá trình này không làm ảnh hưởng đến kết luận.
    
    Với mọi đồ thị chính quy G không phải đồ thị đầy đủ cũng không phải chu trình lẻ, lấy bất kỳ một đỉnh v trong đó, xét đồ thị con $H:=G-v$. Theo giả thiết quy nạp ta biết $\chi(H)\leq\Delta(H)=\Delta(G)$, tiếp theo ta chỉ cần chứng minh việc thêm v vào H không ảnh hưởng đến kết luận là được.
    
    Đặt $\Delta:=\Delta(G)$, giả sử $\Delta$ màu dùng để tô H lần lượt là $c_1,c_2,\dots,c_{\Delta}$, và $\Delta$ đỉnh kề của v là $v_1,v_2,\dots,v_{\Delta}$. Không mất tính tổng quát, giả sử các đỉnh kề này của v có màu đôi một khác nhau, nếu không thì mệnh đề đã được chứng minh.
    
    Tiếp theo, ta gọi tất cả các đỉnh trong H được tô màu $c_i$ hoặc $c_j$ cùng với tất cả các cạnh nối giữa chúng tạo thành đồ thị con $H_{i,j}$. Không mất tính tổng quát, giả sử mọi cặp 2 đỉnh khác nhau $v_i$, $v_j$ nhất định nằm trong cùng một thành phần liên thông của $H_{i,j}$, nếu không, tức là nằm trong hai thành phần liên thông khác nhau, ta có thể hoán đổi màu của tất cả các đỉnh trong một thành phần liên thông, nhờ đó $v_i$ và $v_j$ sẽ có cùng màu.
    
    > Việc hoán đổi màu ở đây có nghĩa là nếu trong đồ thị chỉ có hai màu a và b, thì đổi toàn bộ các đỉnh ban đầu được tô màu a thành màu b, và đổi toàn bộ các đỉnh ban đầu được tô màu b thành màu a.
    
    Ta đặt thành phần liên thông nói trên là $C_{i,j}$, khi đó $C_{i,j}$ nhất định chỉ có thể là một đường đi từ $v_i$ đến $v_j$. Vì bậc của $v_i$ trong H là $\Delta-1$, nên các đỉnh kề của $v_i$ trong H nhất định có màu đôi một khác nhau, nếu không ta có thể tô cho $v_i$ một màu khác, từ đó trùng màu với đỉnh kề khác của v; vì vậy số đỉnh kề của $v_i$ trong $C_{i,j}$ là 1, và tương tự đối với $v_j$. Sau đó, trong $C_{i,j}$ ta lấy một đường đi từ $v_i$ đến $v_j$, gọi là P. Nếu $C_{i,j}\ne P$, ta lần lượt tô lại màu cho các đỉnh dọc theo P, gọi đỉnh đầu tiên gặp phải có bậc lớn hơn 2 là u. Nhận thấy các đỉnh kề của u dùng tối đa chỉ $\Delta-2$ màu, nên u có thể được tô lại màu khác, qua đó làm cho $v_i$ và $v_j$ không còn liên thông.
    
    Sau đó ta dễ dàng nhận thấy, với mọi 3 đỉnh khác nhau $v_i$, $v_j$, $v_k$, ta có $V(C_{i,j})\cap V(C_{j,k})=\{v_j\}$.
    
    Đến đây công việc làm mạnh mệnh đề của chúng ta đã hoàn tất.
    
    Tiếp theo sẽ rất đơn giản. Trước hết, nếu các đỉnh kề của v đôi một kề nhau, thì mệnh đề được chứng minh. Không mất tính tổng quát, giả sử $v_1$ và $v_2$ không kề nhau, trong $C_{1,2}$ lấy đỉnh kề w của $v_1$, hoán đổi màu trong $C_{1,3}$. Trong đồ thị mới thu được, $w\in V(C_{1,2})\cap V(C_{2,3})$, mâu thuẫn.
    
    Đến đây mệnh đề đã được chứng minh hoàn tất.

### Thuật toán Welsh–Powell

Thuật toán Welsh–Powell là một thuật toán tham lam để tìm phương án tô màu khi **không giới hạn số màu tối đa**.

Đối với đồ thị vô hướng không khuyên G, đặt $V(G):=\{v_1,v_2,\dots,v_n\}$ thỏa mãn:

$\deg(v_i)\geq\deg(v_{i+1}),~\forall 1\leq i\leq n-1$

Số màu sau khi tô theo thuật toán Welsh–Powell nhiều nhất là $\max_{i=1}^n\min\{\deg(v_i)+1,i\}$, độ phức tạp thời gian của thuật toán là $O\left(n\max_{i=1}^n\min\{\deg(v_i)+1,i\}\right)=O(n^2)$.

#### Quy trình

1.  Sắp xếp các đỉnh chưa được tô màu hiện tại theo thứ tự bậc giảm dần.
2.  Tô đỉnh đầu tiên bằng một màu chưa được sử dụng.
3.  Lần lượt duyệt các đỉnh tiếp theo, nếu đỉnh đang xét **không kề** với tất cả các đỉnh có **cùng màu** với đỉnh đầu tiên, thì tô đỉnh đó cùng màu với đỉnh đầu tiên.
4.  Nếu vẫn còn đỉnh chưa được tô màu thì quay lại bước 1, ngược lại kết thúc.

Ví dụ minh họa như sau:

![Original](images/color-1.svg)

Trước tiên ta sắp xếp các đỉnh theo thứ tự bậc giảm dần, thu được:

| Thứ tự                  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9  | 10 | 11 | 12 | 13 |
| ----------------------- | - | - | - | - | - | - | - | - | -- | -- | -- | -- | -- |
| Số hiệu đỉnh            | 4 | 5 | 0 | 2 | 9 | 1 | 3 | 6 | 10 | 12 | 7  | 8  | 11 |
| Bậc                     | 5 | 5 | 4 | 4 | 4 | 3 | 3 | 3 | 3  | 3  | 2  | 2  | 1  |
| $\min\{\deg(v_i)+1,i\}$ | 1 | 2 | 3 | 4 | 5 | 4 | 4 | 4 | 4  | 4  | 3  | 3  | 2  |

Do đó số màu sau khi tô bằng thuật toán Welsh–Powell nhiều nhất là 5.

Ngoài ra, vì đồ thị này có đồ thị con $C_3$, nên sắc số chắc chắn lớn hơn hoặc bằng 3.

-   Lần tô màu thứ nhất:

    ![Colored 1](images/color-2.svg)

    Tô các đỉnh số `4 9 3 11`.
-   Lần tô màu thứ hai:

    ![Colored 2](images/color-3.svg)

    Tô các đỉnh số `5 2 6 7 8`.
-   Lần tô màu thứ ba:

    ![Colored 3](images/color-4.svg)

    Tô các đỉnh số `0 1 10 12`.

#### Chứng minh

???+ note "Chứng minh"
    Đối với đồ thị vô hướng không khuyên G, đặt $V(G):=\{v_1,v_2,\dots,v_n\}$ thỏa mãn
    
    $\deg(v_i)\geq\deg(v_{i+1}),~\forall 1\leq i\leq n-1$
    
    Đặt $V_0=\varnothing$, ta lấy tập con $V_m$ trong $V(G)\setminus\bigcup_{i=0}^{m-1} V_i$, với các phần tử thỏa mãn
    
    1.  $v_{k_m}\in V_m$, trong đó $k_m=\min\{k:v_k\notin\bigcup_{i=0}^{m-1} V_i\}$
    2.  Nếu
    
        $\{v_{i_{m,1}},v_{i_{m,2}},\dots,v_{i_{m,l_m}}\}\subset V_m,~i_{m,1}<i_{m,2}<\dots<i_{m,l_m}$
    
        thì $v_j\in V_m$ khi và chỉ khi
    
        1.  $j>i_{m,l_m}$
        2.  $v_j$ đều không kề với $v_{i_{m,1}},v_{i_{m,2}},\dots,v_{i_{m,l_m}}$
    
    Hiển nhiên nếu tô các đỉnh trong $V_i$ bằng màu thứ i, thì phương án tô màu đó chính là phương án do thuật toán Welsh–Powell đưa ra, hiển nhiên ta có
    
    -   $V_1\neq\varnothing$
    -   $V_i\cap V_j=\varnothing\iff i\neq j$
    -   $\exists \alpha(G)\in\Bbb{N}^*,\forall i>\alpha(G),~s.t.~ V_i=\varnothing$
    
    Chúng ta chỉ cần chứng minh:
    
    $\bigcup_{i=1}^{\alpha(G)} V_i=V(G)$
    
    trong đó
    
    $\chi(G)\leq\alpha(G)\leq\max_{i=1}^n\min\{\deg(v_i)+1,i\}$
    
    Dấu bất đẳng thức bên trái của biểu thức trên hiển nhiên đúng, ta xét vế bên phải.
    
    Trước hết ta dễ dàng suy ra:
    
    Nếu $v\notin\bigcup_{i=1}^mV_i$, thì v kề với ít nhất một đỉnh trong mỗi tập $V_1,V_2,\dots,V_m$, từ đó suy ra $\deg(v)\geq m$
    
    Hơn nữa
    
    $v_j\in\bigcup_{i=1}^{\deg(v_j)+1}V_i$
    
    Mặt khác, dựa trên cách xây dựng dãy $\{V_i\}$, ta dễ dàng nhận thấy
    
    $v_j\in\bigcup_{i=1}^j V_i$
    
    Kết hợp hai biểu thức trên ta có điều phải chứng minh.

## Tô màu cạnh

Tô màu các cạnh của đồ thị vô hướng, yêu cầu các cạnh kề nhau phải tô các màu khác nhau. Nếu G có thể $k$-tô màu cạnh được, nhưng không thể $(k-1)$-tô màu cạnh được, thì $k$ được gọi là sắc số cạnh của G, ký hiệu là $\chi'(G)$.

### Định lý Vizing

Giả sử G là đơn đồ thị, khi đó $\Delta(G) \leq \chi'(G) \leq \Delta(G) + 1$

Nếu G là đồ thị hai phía, thì $\chi'(G)=\Delta(G)$

Khi $n$ là số lẻ ($n \neq 1$), $\chi'(K_n)=n$; khi $n$ là số chẵn, $\chi'(K_n)=n-1$

### Chứng minh kiến thiết cho định lý Vizing trên đồ thị hai phía

???+ note "Chứng minh"
    Lần lượt thêm từng cạnh vào đồ thị hai phía.
    
    Khi thử thêm cạnh $(x,y)$, lần lượt tìm màu có chỉ số nhỏ nhất chưa được sử dụng ở $x$ và $y$, đặt là $l_x$ và $l_y$.
    
    Nếu $l_x=l_y$, lúc này ta có thể đặt trực tiếp màu của cạnh này là $l_x$.
    
    Ngược lại, giả sử $l_x<l_y$, ta có thể thử đổi màu cạnh nối từ đỉnh $y$ đang có màu $l_x$ thành màu $l_y$.
    
    Quá trình chỉnh sửa có thể xem gần đúng như một đường tăng hữu hạn duy nhất xuất phát từ $y$, lần lượt đi qua các cạnh có màu $l_x,l_y,\cdots$.
    
    Vì đường tăng là hữu hạn nên ta có thể đảo màu tất cả các cạnh trên đường tăng, tức là cạnh ban đầu có màu $l_x$ đổi thành $l_y$, cạnh ban đầu có màu $l_y$ đổi thành $l_x$.
    
    Theo tính chất của đồ thị hai phía, đỉnh $x$ không thể là đỉnh thuộc đường tăng, nếu không sẽ mâu thuẫn với việc màu nhỏ nhất chưa sử dụng là $l_x$.
    
    Vì vậy sau khi tăng đường, ta có thể trực tiếp gán màu của cạnh nối $x$ và $y$ là $l_x$.
    
    Tổng độ phức tạp thời gian kiến thiết là $O(nm)$.

???+ note "Mã nguồn minh họa [UVa10615 Rooks](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=18&page=show_problem&problem=1556)"
    ```cpp
    --8<-- "docs/graph/code/color/color_1.cpp"
    ```

??? note "Một bài tập ví dụ không hề đơn giản [uoj 444 Đồ thị hai phía](https://uoj.ac/problem/444)"
    Bài này là bài tập vòng 1 đội tuyển quốc gia do tác giả ra đề vào năm 2018.
    
    Trước hết ta có thể nhận thấy cận dưới của đáp án là số lượng đỉnh có bậc không phải bội của k.
    
    Bằng cách tách đỉnh trên đồ thị hai phía, ta có thể kiến thiết được phương án đạt cận dưới.
    
    Nếu $degree \bmod k \neq 0$, ta tách đỉnh đó thành $degree/k$ đỉnh có bậc k và một đỉnh có bậc $degree \bmod k$.
    
    Nếu $degree \bmod k = 0$, ta tách đỉnh đó thành $degree/k$ đỉnh có bậc k.
    
    Các đỉnh được tách ra có ý nghĩa giống nhau trong đồ thị ban đầu, tức là khi thỏa mãn ràng buộc về bậc, đầu mút của một cạnh có thể nối vào bất kỳ đỉnh nào được tách ra.
    
    Theo định lý Vizing, hiển nhiên ta có thể kiến thiết được một phương án tô k màu cạnh cho đồ thị này.
    
    Phần xóa cạnh do không liên quan nhiều đến định lý Vizing nên không trình bày thêm ở đây.
    
    Bạn đọc có hứng thú có thể tự tìm đọc lời giải mà tác giả đã viết khi đó.

## Đa thức sắc số

$P(G,k)$ biểu thị tổng số cách tô $k$ màu khác nhau của G.

$P(K_n, k) = k(k-1)\cdots(k-n+1)$

$P(N_n, k) = k^n$

Trong đồ thị vô hướng không khuyên G,

1.  $e=(v_i, v_j) \notin E(G)$, thì $P(G, k) = P(G \cup e, k)+P(G\setminus e, k)$
2.  $e=(v_i, v_j) \in E(G)$, thì $P(G,k)=P(G-e,k)-P(G\setminus e,k)$

Định lý: Giả sử $V_1$ là tập cắt đỉnh của G, và $G[V_1]$ là đồ thị con đầy đủ cấp $|V_1|$ của G, $G-V_1$ có $p(p \geq 2)$ thành phần liên thông, khi đó:

$P(G,k)=\frac{\Pi_{i=1}^{p}{(P(H_i, k))}}{P(G[V_1], k)^{p-1}}$

trong đó $H_i=G[V_1 \cup V(G_i)]$

## Tài liệu tham khảo

1.  [Graph coloring - Wikipedia](https://en.wikipedia.org/wiki/Graph_coloring)
2.  Welsh, D. J. A.; Powell, M. B. (1967), "[An upper bound for the chromatic number of a graph and its application to timetabling problems](https://doi.org/10.1093%2Fcomjnl%2F10.1.85)", The Computer Journal, 10 (1): 85–86
