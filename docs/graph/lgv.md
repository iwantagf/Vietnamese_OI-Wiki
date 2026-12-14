## Giới thiệu

Bổ đề Lindström–Gessel–Viennot, gọi tắt là bổ đề LGV, có thể được dùng để xử lý các bài toán như đếm số bộ đường đi không giao nhau trên đồ thị có hướng không chu trình (DAG).

Kiến thức tiên quyết: phần cơ bản trong [Khái niệm liên quan đến lý thuyết đồ thị](./concept.md), [Ma trận](../math/linear-algebra/matrix.md), [Khử Gauss tìm định thức](../math/numerical/gauss.md).

Bổ đề LGV chỉ áp dụng cho **đồ thị có hướng không chu trình**.

## Định nghĩa

$\omega(P)$ biểu thị tích trọng số của tất cả các cạnh trên đường đi $P$. (Khi đếm số đường đi, có thể đặt tất cả trọng số cạnh bằng $1$) (trên thực tế, trọng số cạnh có thể là hàm sinh).

$e(u, v)$ biểu thị tổng $\omega(P)$ của **mọi** đường đi $P$ từ $u$ đến $v$, tức là $e(u, v)=\sum\limits_{P:u\rightarrow v}\omega(P)$.

Tập đỉnh xuất phát $A$ là một tập con của tập đỉnh của đồ thị có hướng không chu trình, có kích thước $n$.

Tập đỉnh đích $B$ cũng là một tập con của tập đỉnh của đồ thị có hướng không chu trình, cũng có kích thước $n$.

Một bộ đường đi không giao nhau $S$ từ $A\rightarrow B$: $S_i$ là một đường đi từ $A_i$ đến $B_{\sigma(S)_i}$ ($\sigma(S)$ là một hoán vị), với mọi $i\ne j$, $S_i$ và $S_j$ không có đỉnh chung.

$t(\sigma)$ biểu thị số cặp nghịch thế của hoán vị $\sigma$.

## Bổ đề

$$
M = \begin{bmatrix}e(A_1,B_1)&e(A_1,B_2)&\cdots&e(A_1,B_n)\\
e(A_2,B_1)&e(A_2,B_2)&\cdots&e(A_2,B_n)\\
\vdots&\vdots&\ddots&\vdots\\
e(A_n,B_1)&e(A_n,B_2)&\cdots&e(A_n,B_n)\end{bmatrix}
$$

$$
\det(M)=\sum\limits_{S:A\rightarrow B}(-1)^{t(\sigma(S))}\prod\limits_{i=1}^n \omega(S_i)
$$

Trong đó $\sum\limits_{S:A\rightarrow B}$ biểu thị tổng trên mọi bộ đường đi không giao nhau $S$ từ $A\rightarrow B$ thỏa mãn các yêu cầu nêu trên.

### Chứng minh

Theo định nghĩa định thức, ta có

$$
\begin{align}
\det(M)&=\sum_{\sigma}(-1)^{t(\sigma)}\prod_{i=1}^n e(A_i,B_{\sigma(i)})\\
&=\sum_{\sigma}(-1)^{t(\sigma)}\prod_{i=1}^n \sum_{P:A_i\to B_{\sigma(i)}} \omega(P)
\end{align}
$$

Nhận thấy $\prod\limits_{i=1}^n \sum\limits_{P:A_i\to B_{\sigma(i)}} \omega(P)$ thực chất là tổng $\omega(P)$ của tất cả các bộ đường đi $P$ từ $A$ đến $B$ có hoán vị là $\sigma$.

$$
\begin{align}
&\sum_{\sigma}(-1)^{t(\sigma)}\prod_{i=1}^n \sum_{P:A_i\to B_{\sigma(i)}} \omega(P)\\
=&\sum_{\sigma}(-1)^{t(\sigma)}\sum_{P=\sigma}\omega(P)\\
=&\sum_{P:A\to B}(-1)^{t(\sigma)}\prod_{i=1}^n \omega(P_i)
\end{align}
$$

Ở đây $P$ là một bộ đường đi bất kỳ.

Gọi $U$ là bộ đường đi không giao nhau, $V$ là bộ đường đi giao nhau,

$$
\begin{align}
&\sum_{P:A\to B}(-1)^{t(\sigma)}\prod_{i=1}^n \omega(P_i)\\
=&\sum_{U:A\to B}(-1)^{t(U)}\prod_{i=1}^n \omega(U_i)+\sum_{V:A\to B}(-1)^{t(V)}\prod_{i=1}^n \omega(V_i)
\end{align}
$$

Giả sử trong $P$ tồn tại một cặp đường đi giao nhau $P_i:a_1 \to u \to b_1,P_j:a_2 \to u \to b_2$, khi đó tất yếu tồn tại một bộ đường đi giao nhau tương ứng với nó là $P_i'=a_1\to u\to b_2,P_j'=a_2\to u\to b_1$, các đường đi khác của $P'$ giống với $P$. Ta thu được $\omega(P)=\omega(P'),t(P)=t(P')\pm 1$.

Do đó ta có $\sum\limits_{V:A\to B}(-1)^{t(\sigma)}\prod\limits_{i=1}^n \omega(V_i)=0$.

Suy ra $\det(M)=\sum\limits_{U:A\to B}(-1)^{t(U)}\prod\limits_{i=1}^n \omega(U_i)$.

Điều phải chứng minh[^1].

## Bài tập ví dụ

???+ note "Ví dụ 1 [CF348D Turtles](https://codeforces.com/contest/348/problem/D)"
    Đề bài: Cho một bảng ô vuông kích thước $n\times m$, trong đó một số ô có thể đi qua và một số ô không thể đi qua. Một chú rùa từ $(x, y)$ chỉ có thể đi tới vị trí $(x+1, y)$ và $(x, y+1)$. Hãy tìm số cặp đường đi không giao nhau của chú rùa từ $(1, 1)$ đến $(n, m)$ sau khi lấy modulo $10^9+7$. $2\le n,m\le3000$.

Đây là một ứng dụng khá trực tiếp của bổ đề LGV. Xét tất cả các đường đi hợp lệ, ta thấy xuất phát từ $(1,1)$ nhất định phải đi qua $A=\{(1,2), (2,1)\}$, và để tới đích nhất định phải đi qua $B=\{(n-1, m), (n, m-1)\}$, do đó có thể chọn ngay $A, B$. Áp dụng bổ đề LGV, ta thu được đáp án là:

$$
\begin{vmatrix}
f(a_1, b_1) & f(a_1, b_2) \\
f(a_2, b_1) & f(a_2, b_2)
\end{vmatrix} = f(a_1, b_1)\times f(a_2, b_2) - f(a_1, b_2)\times f(a_2, b_1)
$$

Trong đó $f(a, b)$ là số đường đi từ $a\rightarrow b$ trên đồ thị. Bài toán đếm đường đi trên lưới có ô chướng ngại vật có thể giải trực tiếp bằng quy hoạch động (DP) trong $O(nm)$, nên $f$ dễ dàng tính được. Độ phức tạp cuối cùng là $O(nm)$.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/graph/code/lgv/lgv_2.cpp"
    ```

???+ note "Ví dụ 2 [HDU 5852 Intersection is not allowed!](https://acm.hdu.edu.cn/showproblem.php?pid=5852)"
    Đề bài: Cho một bàn cờ kích thước $n\times n$, một quân cờ từ $(x, y)$ chỉ có thể đi tới $(x, y+1)$ hoặc $(x + 1, y)$. Có $k$ quân cờ, ban đầu quân cờ thứ $i$ đặt tại $(1, a_i)$, cuối cùng cần đi tới $(n, b_i)$, các đường đi phải đôi một không giao nhau. Hãy tìm số cách đi sau khi lấy modulo $10^9+7$. $1\le n\le 10^5$, $1\le k\le 100$, đảm bảo $1\le a_1<a_2<\dots<a_k\le n$, $1\le b_1<b_2<\dots<b_k\le n$.

Nhận thấy rằng nếu các đường đi không giao nhau thì chắc chắn phải đi từ $a_i$ đến $b_i$, do đó trong bổ đề LGV nhất định có $\sigma(S)_i=i$, không cần xét đến vấn đề dấu. Đặt trọng số cạnh bằng $1$, áp dụng trực tiếp bổ đề là được.

Số đường đi từ $(1, a_i)$ đến $(n, b_j)$ tương đương với việc chọn $n-1$ bước đi xuống trong tổng số $n-1+b_j-a_i$ bước, vì vậy $e(A_i, B_j)=\binom{n-1+b_j-a_i}{n-1}$.

Định thức có thể tính bằng phép khử Gauss.

Độ phức tạp là $O(n+k(k^2 + \log p))$, trong đó $\log p$ là độ phức tạp tính nghịch đảo modulo.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/graph/code/lgv/lgv_1.cpp"
    ```

## Tài liệu tham khảo

[^1]: Chứng minh được lấy từ [Zhihu - Chứng minh bổ đề LGV](https://zhuanlan.zhihu.com/p/517819133)
