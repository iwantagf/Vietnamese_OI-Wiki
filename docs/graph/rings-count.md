## Đếm chu trình thông thường

???+ note "[Ví dụ 1: Codeforces Beta Round 11 D. A Simple Task](https://codeforces.com/problemset/problem/11/D)"
    Cho một đồ thị đơn, hãy tìm số lượng chu trình đơn trong đồ thị. Chu trình đơn là chu trình không có đỉnh hay cạnh nào bị lặp lại.
    
    Số lượng đỉnh $1\leq n\leq 19$.

??? note "Ý tưởng giải"
    Xét quy hoạch động trạng thái (DP bitmask). Gọi $f(s,i)$ là số đường đi thỏa mãn tập hợp các đỉnh đã đi qua hiện tại là $s$, hiện đang đứng ở đỉnh $i$, và đỉnh đầu tiên là đỉnh **có chỉ số nhỏ nhất** trong tập hợp đỉnh $s$.
    
    Với trạng thái $f(s,i)$, duyệt đỉnh tiếp theo $u$. Nếu $u$ nằm trong tập $s$ và là đỉnh có chỉ số nhỏ nhất (tức điểm xuất phát), cộng $f(s,i)$ vào đáp án $A$. Nếu $u$ không nằm trong $s$, cộng $f(s,i)$ vào $f(s\cup\{u\},u)$.
    
    Cách làm này sẽ tính cả chu trình 2 đỉnh (tức cạnh bội), đồng thời mỗi chu trình có từ 3 đỉnh trở lên sẽ bị tính hai lần (vì từ điểm xuất phát cố định có thể đi theo hai hướng), do đó đáp án là $\dfrac{A-m}2$, trong đó $m$ là số cạnh. Độ phức tạp thời gian là $O(2^nm)$.

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/graph/code/rings-count/rings-count_1.cpp"
    ```

## Đếm chu trình 3 đỉnh

**Chu trình 3 đỉnh** là một bộ ba không có thứ tự $(u,\ v,\ w)$ trong đồ thị đơn $G$ thỏa mãn tồn tại ba cạnh lần lượt nối $(u,\ v)$, $(v,\ w)$ và $(w,\ u)$. Bài toán **đếm chu trình 3 đỉnh** yêu cầu tính số lượng tất cả các chu trình 3 đỉnh trong đồ thị.

Trước hết, định hướng tất cả các cạnh. Ta quy ước cạnh hướng từ đỉnh có bậc nhỏ hơn sang đỉnh có bậc lớn hơn; nếu hai đỉnh có cùng bậc thì hướng từ đỉnh có chỉ số nhỏ hơn sang đỉnh có chỉ số lớn hơn. Khi đó, đồ thị thu được là một đồ thị có hướng không chu trình (DAG).

??? note "Chứng minh đồ thị không có chu trình"
    Chứng minh bằng phản chứng: giả sử tồn tại một chu trình, khi đó bậc của các đỉnh trong chu trình phải tăng dần theo chiều cạnh. Để khép thành chu trình, bậc của tất cả các đỉnh phải bằng nhau, nhưng chỉ số của các đỉnh chắc chắn khác nhau, dẫn đến mâu thuẫn.
    
    Do đó sau khi định hướng, đồ thị chắc chắn không tồn tại chu trình.
    
    Thực chất, ta có thể xây dựng một [thứ tự bộ phận](../math/order-theory.md#quan-hệ-hai-ngôi) dựa trên quy tắc định hướng trên, nên đồ thị được xây dựng theo quy tắc này (tức [biểu đồ Hasse](../math/order-theory.md#biểu-diễn-trực-quan-của-tập-sắp-thứ-tự-bộ-phận-biểu-đồ-hasse) của tập thứ tự bộ phận đó) chắc chắn là một DAG.

Duyệt $u$ và các đỉnh $v$ mà $u$ hướng tới, sau đó duyệt các đỉnh $w$ mà $v$ hướng tới, rồi kiểm tra xem $u$ có nối với $w$ hay không.

Độ phức tạp thời gian của thuật toán này là $O(m\sqrt m)$.

???+ note "Chứng minh độ phức tạp thời gian"
    Đối với bước định hướng, ta duyệt qua tất cả các cạnh, độ phức tạp thời gian là $O(n+m)$.
    
    Với mỗi cặp $(v,\ w)$, số lượng $u$ không vượt quá bậc vào $d^-(v)$ của $v$.
    
    Nếu $d^-(v)\leq\sqrt m$, vì có tối đa $m$ cặp $(v,\ w)$ như vậy nên độ phức tạp thời gian cho phần này là $O(m\sqrt m)$.
    
    Nếu $d^-(v) > \sqrt m$, vì $v$ hướng tới $w$ nên $d(v) \leq d(w)$, suy ra $d(w) > \sqrt m$. Tuy nhiên tổng số cạnh chỉ là $m$, nên số lượng đỉnh $w$ như vậy tối đa là $2\sqrt m$, do đó độ phức tạp thời gian cũng là $O(m\sqrt m)$.
    
    Tổng độ phức tạp thời gian là $O(n+m+m\sqrt m)=O(m\sqrt m)$.
    
    Thực tế, nếu khi định hướng ta cho cạnh đi từ đỉnh có bậc lớn hơn sang đỉnh có bậc nhỏ hơn thì độ phức tạp vẫn đúng; chỉ cần đổi vai trò hai đỉnh $u,\ w$, chứng minh trên vẫn hoàn toàn đúng.

???+ note "Mã nguồn mẫu ([Luogu P1989 Đếm chu trình 3 đỉnh trên đồ thị vô hướng](https://www.luogu.com.cn/problem/P1989))"
    ```cpp
    --8<-- "docs/graph/code/rings-count/rings-count_2.cpp"
    ```

### Ví dụ 2

???+ note "[HDU 6184 Counting Stars](https://acm.hdu.edu.cn/showproblem.php?pid=6184)"
    Cho một đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh, hãy tìm số lần xuất hiện của hình dưới đây.
    
    ![](./images/rings-count1.svg)
    
    $2\leq n\leq 10^5$, $1\leq m\leq\min\left\{2\times 10^5,\ \dfrac{n(n-1)}2\right\}$.

??? note "Ý tưởng giải"
    Hình này được tạo thành bởi hai chu trình 3 đỉnh dùng chung một cạnh. Vì vậy trước hết ta chạy thuật toán đếm chu trình 3 đỉnh để thống kê số lượng chu trình 3 đỉnh đi qua mỗi cạnh. Sau đó duyệt cạnh dùng chung; giả sử có $x$ chu trình 3 đỉnh chứa cạnh này, khi đó đóng góp vào đáp án là $\dbinom x2$.
    
    Độ phức tạp thời gian là $O(m\sqrt m)$.

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/graph/code/rings-count/rings-count_3.cpp"
    ```

## Đếm chu trình 4 đỉnh

Tương tự, **chu trình 4 đỉnh** là bốn đỉnh $a,\ b,\ c,\ d$ thỏa mãn $(a,\ b)$, $(b,\ c)$, $(c,\ d)$ và $(d,\ a)$ đều có cạnh nối.

Ta sắp xếp các đỉnh trước: đỉnh có bậc nhỏ hơn đứng trước, đỉnh có bậc lớn hơn đứng sau.

Duyệt đỉnh đứng sau cùng là $a$. Khi đó, với mỗi đỉnh $c$ có thứ hạng đứng trước $a$, ta chỉ cần đếm xem có bao nhiêu đỉnh $b$ có thứ hạng đứng trước $a$ thỏa mãn $(a,\ b)$ và $(b,\ c)$ đều có cạnh nối. Sau đó, chỉ cần chọn bất kỳ hai đỉnh $b$ trong số đó là sẽ tạo thành một chu trình 4 đỉnh. Để tính số lượng $b$, ta chỉ cần duyệt qua các $b$ và $c$ một lượt.

Nhận thấy độ phức tạp của việc duyệt về bản chất tương đương với thuật toán đếm chu trình 3 đỉnh, nên độ phức tạp thời gian cũng là $O(m\sqrt m)$ (giả sử $n,\ m$ cùng bậc).

Đáng chú ý là $(a,\ b,\ c,\ d)$ và $(a,\ c,\ b,\ d)$ có thể là hai chu trình 4 đỉnh khác nhau.

Ngoài ra, thứ hạng của các đỉnh có cùng bậc phải khác nhau, và cần lưu ý kiểm tra điều kiện $a\neq c$.

???+ note "Mã nguồn mẫu ([LibreOJ P191 Đếm chu trình 4 đỉnh trên đồ thị vô hướng](https://loj.ac/p/191))"
    ```cpp
    --8<-- "docs/graph/code/rings-count/rings-count_4.cpp"
    ```

### Ví dụ 3

???+ note "[Gym 102028L Connected Subgraphs](https://codeforces.com/gym/102028/problem/L)"
    Cho một đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh, hãy tìm số lượng đồ thị con cảm sinh liên thông gồm đúng 4 cạnh.
    
    $4\leq n\leq 10^5$, $4\leq m\leq 2\times 10^5$.

??? note "Ý tưởng giải"
    Có thể dễ dàng chia thành năm trường hợp: đồ thị hình sao, chu trình 4 đỉnh, chu trình 3 đỉnh có một đỉnh nối thêm một cạnh ra ngoài, dây chuyền 4 đỉnh có một đỉnh ở giữa nối thêm một cạnh, và dây chuyền 5 đỉnh.
    
    Với đồ thị hình sao, chỉ cần duyệt bậc của từng đỉnh và dùng tổ hợp để giải. Chu trình 4 đỉnh có thể tính trực tiếp bằng thuật toán ở trên. Với trường hợp chu trình 3 đỉnh nối thêm cạnh, chỉ cần duyệt từng chu trình 3 đỉnh $(u,\ v,\ w)$, khi đó đóng góp vào đáp án là $[d(u)-2]+[d(v)-2]+[d(w)-2]$.
    
    Tiếp theo xét trường hợp thứ tư. Duyệt đỉnh có bậc $2$ là $x$, rồi duyệt một đỉnh kề $y$ với nó làm đỉnh có bậc $3$. Khi đó đóng góp vào đáp án là $[d(x)-1]\cdot\dbinom{d(y)-1}2$. Tuy nhiên lưu ý rằng đỉnh kề của $y$ có thể trùng với đỉnh kề của $x$, khi đó đồ thị thu được tương đương với trường hợp thứ ba. Nhưng mỗi cấu hình thuộc trường hợp thứ ba đều bị tính thừa hai lần (vì có hai đỉnh bậc $3$), nên cần trừ đi hai lần số lượng của trường hợp thứ ba.
    
    Đối với trường hợp cuối cùng, trước hết duyệt đỉnh ở giữa $x$, khi đó dễ thấy đóng góp vào đáp án là
    
    $$
    \sum_{y\in son_x}\sum_{z\in son_x}[d(y)-1]\cdot[d(z)-1].
    $$
    
    Tương tự, trong đó có phần bị tính thừa. Gọi đỉnh kề của $y$ là $s$, đỉnh kề của $z$ là $t$, khi đó sau khi suy xét ta thấy các trường hợp bị tính thừa gồm:
    
    1.  $y$ trùng với $t$, nhưng $s$ không trùng với $z$: tương đương với trường hợp thứ ba;
    2.  $s$ trùng với $z$, nhưng $y$ không trùng với $t$: cũng tương đương với trường hợp thứ ba;
    3.  $y$ trùng với $t$ và $s$ trùng với $z$: tương đương với một chu trình 3 đỉnh;
    4.  $s$ trùng với $t$: tương đương với một chu trình 4 đỉnh (trường hợp thứ hai).
    
    Nhận thấy khi hai đỉnh bậc $2$ trong trường hợp thứ ba đóng vai $x$ thì tương ứng đúng với trường hợp tính thừa 1 và 2 ở trên, do đó cần trừ thêm hai lần số lượng của trường hợp thứ ba. Với một chu trình 3 đỉnh, cả ba đỉnh đều có thể đóng vai $x$, nên bị tính thừa $3$ lần. Tương tự, trường hợp chu trình 4 đỉnh bị tính thừa $4$ lần.
    
    Như vậy ta đã có thuật toán cho tất cả các trường hợp, độ phức tạp thời gian là $O(n+m\sqrt m)$.

??? note "Mã nguồn mẫu"
    ```cpp
    --8<-- "docs/graph/code/rings-count/rings-count_5.cpp"
    ```

## Bài tập

[Luogu P3547 \[POI2013\] CEN-Price List](https://www.luogu.com.cn/problem/P3547)

[CodeForces 985G Team Players](https://codeforces.com/contest/985/problem/G) (Nguyên lý bù trừ)
