Đường đi đơn dài nhất giữa hai nút bất kỳ trên cây được gọi là «đường kính» của cây.

Kiến thức tiền đề: [Cơ bản về cây](./tree-basic.md).

## Giới thiệu

Hiển nhiên, một cây có thể có nhiều đường kính, và độ dài của chúng bằng nhau.

Ta có thể dùng hai lần DFS hoặc Quy hoạch động trên cây để tìm đường kính của cây trong thời gian $O(n)$.

## Hai lần DFS

Đầu tiên, bắt đầu từ một nút $y$ bất kỳ để thực hiện lần DFS thứ nhất, đi tới nút xa nó nhất, ký hiệu là $z$. Sau đó bắt đầu từ $z$ thực hiện lần DFS thứ hai, đi tới nút xa $z$ nhất, ký hiệu là $z'$. Khi đó $\delta(z,z')$ chính là đường kính của cây.

Hiển nhiên, nếu nút $z$ đạt được ở lần DFS thứ nhất là một đầu mút của đường kính, thì nút $z'$ đạt được ở lần DFS thứ hai chắc chắn là đầu mút còn lại của đường kính. Ta chỉ cần chứng minh rằng trong mọi trường hợp, $z$ bắt buộc phải là một đầu mút của đường kính.

Định lý: Trên một cây, bắt đầu từ một nút $y$ bất kỳ thực hiện một lần DFS, nút $z$ xa nó nhất đạt được bắt buộc phải là một đầu mút của đường kính.

???+ note "Chứng minh"
    Sử dụng phương pháp phản chứng. Ký hiệu nút xuất phát là $y$. Giả sử đường kính thực sự là $\delta(s,t)$, còn nút $z$ xa $y$ nhất đạt được từ lần DFS thứ nhất bắt đầu từ $y$ không phải là $t$ hay $s$. Có ba trường hợp:
    
    -   Nếu $y$ nằm trên $\delta(s,t)$:
    
    ![y nằm trên s-t](./images/tree-diameter1.svg)
    
    Ta có $\delta(y,z) > \delta(y,t) \Longrightarrow \delta(x,z) > \delta(x,t) \Longrightarrow \delta(s,z) > \delta(s,t)$, mâu thuẫn với việc $\delta(s,t)$ là đường đi đơn dài nhất giữa hai nút bất kỳ trên cây.
    
    -   Nếu $y$ không nằm trên $\delta(s,t)$, và $\delta(y,z)$ có đoạn đường trùng với $\delta(s,t)$:
    
    ![y không nằm trên s-t, y-z và s-t có đoạn đường trùng nhau](./images/tree-diameter2.svg)
    
    Ta có $\delta(y,z) > \delta(y,t) \Longrightarrow \delta(x,z) > \delta(x,t) \Longrightarrow \delta(s,z) > \delta(s,t)$, mâu thuẫn với việc $\delta(s,t)$ là đường đi đơn dài nhất giữa hai nút bất kỳ trên cây.
    
    -   Nếu $y$ không nằm trên $\delta(s,t)$, và $\delta(y,z)$ không có đoạn đường trùng với $\delta(s,t)$:
    
    ![y không nằm trên s-t, y-z và s-t không có đoạn đường trùng nhau](./images/tree-diameter3.svg)
    
    Ta có $\delta(y,z) > \delta(y,t) \Longrightarrow \delta(x',z) > \delta(x',t) \Longrightarrow \delta(x,z) > \delta(x,t) \Longrightarrow \delta(s,z) > \delta(s,t)$, mâu thuẫn với việc $\delta(s,t)$ là đường đi đơn dài nhất giữa hai nút bất kỳ trên cây.
    
    Tóm lại, trong cả ba trường hợp giả thiết đều dẫn đến mâu thuẫn, do đó định lý ban đầu được chứng minh.

???+ warning "Cạnh có trọng số âm"
    Quá trình chứng minh trên dựa trên tiền đề tất cả các đường đi đều không âm. Nếu trên cây tồn tại cạnh có trọng số âm, chứng minh trên sẽ không còn đúng nữa. Do đó, nếu tồn tại cạnh trọng số âm, ta không thể dùng hai lần DFS để tìm đường kính.

Nếu cần tìm tất cả các nút trên một đường kính, trong quá trình DFS lần thứ hai, ta có thể ghi lại nút liền trước của mỗi điểm, từ đó có thể đi ngược từ một đầu mút của đường kính để duyệt qua tất cả các nút trên đường kính.

## Quy hoạch động trên cây

### Cách 1

Ta ghi nhận khi chọn $1$ làm gốc của cây, với mỗi nút đóng vai trò là gốc của cây con hướng xuống dưới, độ dài đường đi dài nhất có thể kéo dài $d_1$ và độ dài đường đi dài nhì (không có cạnh chung với đường đi dài nhất) $d_2$. Khi đó, đường kính chính là giá trị lớn nhất của $d_1 + d_2$ xét trên mọi nút.

Quy hoạch động trên cây có thể tìm được đường kính của cây ngay cả khi tồn tại cạnh có trọng số âm.

Nếu cần tìm tất cả các nút trên một đường kính, trong quá trình quy hoạch động, ta có thể ghi lại nút con tương ứng với đường đi dài nhất và đường đi dài nhì hướng xuống dưới của mỗi nút (định nghĩa như trên), đồng thời khi tìm $d$ thì ghi lại nút $u$ tương ứng sao cho $d = d_1[u] + d_2[u]$. Khi đó, ta có thể lần lượt đi theo các nút con tương ứng với đường đi dài nhất và đường đi dài nhì xuất phát từ $u$ theo một hướng nhất định (đối với cây không gốc, tuy ở đây chỉ định $1$ làm gốc của cây nhưng vẫn cần ghi lại hướng chuyển tiếp tại mỗi điểm; đối với cây có gốc, chỉ cần nhảy thẳng xuống dưới là được) để duyệt qua toàn bộ các nút trên đường kính.

### Cách 2

Ở đây cung cấp một phương pháp quy hoạch động trên cây chỉ sử dụng một mảng.

Ta định nghĩa $dp[u]$ là đường đi dài nhất xuất phát từ $u$ trong cây con gốc $u$. Khi đó dễ dàng suy ra công thức chuyển trạng thái: $dp[u] = \max(dp[u], dp[v] + w(u, v))$, trong đó $v$ là nút con của $u$, và $w(u, v)$ biểu thị trọng số của cạnh đi qua.

Đối với đường kính của cây, thực chất có thể tính bằng giá trị lớn nhất của tổng hai đường đi khác nhau xuất phát từ một nút nào đó. Vì vậy, trong quy hoạch động, trước khi cập nhật $dp[u]$, ta chỉ cần tính $d = \max(d, dp[u] + dp[v] + w(u, v))$ là có thể tính ra đường kính $d$.

## Bài tập ví dụ

???+ example "[Luogu B4016 Đường kính của cây](https://www.luogu.com.cn/problem/B4016)"
    Cho một cây có $n$ nút, hãy tìm độ dài đường kính của nó. $1\leq n\leq 10^5$.

??? note "Cài đặt tham khảo bằng hai lần DFS"
    ```cpp
    --8<-- "docs/graph/code/tree-diameter/tree-diameter_1.cpp"
    ```

??? note "Cài đặt tham khảo quy hoạch động trên cây dùng hai mảng"
    ```cpp
    --8<-- "docs/graph/code/tree-diameter/tree-diameter_2.cpp"
    ```

??? note "Cài đặt tham khảo quy hoạch động trên cây dùng một mảng"
    ```cpp
    --8<-- "docs/graph/code/tree-diameter/tree-diameter_3.cpp"
    ```

## Tính chất

Đường kính của cây có tính chất sau: Nếu mọi cạnh trên cây đều có trọng số dương, thì trung điểm của tất cả các đường kính trên cây đều trùng nhau.

???+ note "Chứng minh"
    Chứng minh: Sử dụng phương pháp phản chứng. Giả sử có hai đường kính có trung điểm không trùng nhau lần lượt là $\delta(s,t)$ và $\delta(s',t')$, với trung điểm tương ứng là $x$ và $x'$. Hiển nhiên, $\delta(s,x) = \delta(x,t) = \delta(s',x') = \delta(x',t')$.
    
    ![Trung điểm của mọi đường kính trên cây không có cạnh trọng số âm đều trùng nhau](./images/tree-diameter4.svg)
    
    Ta có $\delta(s,t') = \delta(s,x) + \delta(x,x') + \delta(x',t') > \delta(s,x) + \delta(x,t) = \delta(s,t)$, mâu thuẫn với việc $\delta(s,t)$ là đường đi đơn dài nhất giữa hai nút bất kỳ trên cây, do đó tính chất được chứng minh.

## Bài tập luyện tập

-   [CodeChef, Diameter of Tree](https://www.codechef.com/problems/DTREE)
-   [Educational Codeforces Round 35, Problem F, Tree Destruction](https://codeforces.com/contest/911/problem/F)
-   [ZOJ 3820 Building Fire Stations](https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?problemSetProblemId=91827369872&page=28)
-   [CEOI2019/CodeForces 1192B. Dynamic Diameter](https://codeforces.com/contest/1192/problem/B)
-   [ICPC 2019 Vòng loại trực tuyến khu vực Thượng Hải - Lightning Routing I](https://vjudge.net/problem/%E8%AE%A1%E8%92%9C%E5%AE%A2-A2290)
-   [NOIP2007 Khối nâng cao - Hạt nhân mạng cây](https://www.luogu.com.cn/problem/P1099)
-   [SDOI2011 - Cứu hỏa](https://www.luogu.com.cn/problem/P2491)
-   [APIO2010 - Tuần tra](https://www.luogu.com.cn/problem/P3629)
