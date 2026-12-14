Trong toán học tổ hợp, đếm đồ thị (Graph Enumeration) là một nhánh nghiên cứu các bài toán đếm số lượng đồ thị thỏa mãn những tính chất nhất định. [Hàm sinh](../poly/intro.md), [Định lý đếm Pólya](./polya.md), [Phương pháp ký hiệu](../poly/symbolic-method.md#%E9%9B%86%E5%90%88%E7%9A%84-cycle-%E6%9E%84%E9%80%A0) và [OEIS](https://oeis.org/) là những công cụ toán học quan trọng nhất khi giải quyết lớp bài toán này. Đếm đồ thị có thể được chia thành hai nhóm bài toán lớn: đồ thị có nhãn và đồ thị không nhãn. Trong đa số trường hợp[^1], phiên bản có nhãn đơn giản hơn phiên bản không nhãn tương ứng, vì vậy chúng ta sẽ khảo sát bài toán đếm có nhãn trước.

[^1]: Có lẽ cây nhị phân không nhãn là một phản ví dụ; trong trường hợp cấu trúc đơn giản, nhóm hoán vị tương ứng là nhóm đơn vị (Identity Group), khi đó phiên bản có nhãn có thể thu được trực tiếp bằng cách nhân thêm $n!$.

## Cây có nhãn

Đó chính là công thức Cayley, xem bài viết [Dãy Prüfer](../../graph/prufer.md); chúng ta cũng có thể sử dụng [Định lý ma trận cây Kirchhoff](../../graph/matrix-tree.md) hoặc [Hàm sinh](../poly/intro.md#生成函数) và [Định lý Lagrange](https://codeforces.com/blog/entry/104184) để thu được kết quả này.

### Bài tập

-   [Hihocoder 1047. Random Tree](https://vjudge.net/problem/HihoCoder-1047)

## Đồ thị liên thông có nhãn

### Bài tập ví dụ「POJ 1737」Connected Graph

???+ note "Bài tập ví dụ [「POJ 1737」Connected Graph](http://poj.org/problem?id=1737)"
    Tóm tắt đề bài: Tính số lượng đồ thị liên thông có nhãn gồm $n$ đỉnh ($n \leq 50$).

Dạng bài toán này xuất hiện sớm nhất trong chuỗi "8 bài toán của Lâu giáo chủ" (男人八题). Đặt $g_n$ là số lượng đồ thị có nhãn gồm $n$ đỉnh, và $c_n$ là dãy cần tìm. Một đồ thị $n$ đỉnh có tối đa $\binom{n}{2}$ cạnh, mỗi cạnh có hai trạng thái là xuất hiện hoặc không xuất hiện, các trạng thái này độc lập với nhau, do đó $g_n = 2^{\binom{n}{2}}$. Ta cố định một đỉnh trong số đó, duyệt kích thước thành phần liên thông chứa nó; khi đó cần chọn thêm $i-1$ đỉnh từ $n-1$ đỉnh còn lại để tạo thành một thành phần liên thông. Các đỉnh ngoài thành phần liên thông này có thể nối cạnh tùy ý, từ đó có hệ thức truy hồi sau:

$$
\begin{align}
\sum_{i=1}^{n} \binom{n-1}{i-1} c_i g_{n-i} &= g_n \\
c_n &= g_n - \sum_{i=1}^{n-1} \binom{n-1}{i-1} c_i g_{n-i} 
\end{align}
$$

Chuyển vế ta thu được công thức truy hồi $O(n^2)$ cho dãy $c_n$, đủ để vượt qua bài toán này.

### Bài tập ví dụ「Bài tập đội tuyển 2013」Quy hoạch đô thị

???+ note "Bài tập ví dụ [「集训队作业 2013」城市规划](https://www.luogu.com.cn/problem/P4841)"
    Tóm tắt đề bài: Tính số lượng đồ thị liên thông có nhãn gồm $n$ đỉnh ($n \leq 130000$).

Đối với các bài toán dãy số có giới hạn dữ liệu lớn hơn, ta thường cần xây dựng hàm sinh của các dãy này để áp dụng các thuật toán đa thức hiệu quả.

#### Phương pháp 1: Chia để trị FFT

Hệ thức truy hồi trên có thể xem như phép tự tích chập (self-convolution), do đó có thể tính bằng Chia để trị FFT với độ phức tạp $O(n\log^2n)$.

#### Phương pháp 2: Nghịch đảo đa thức

Khai triển số tổ hợp trong hệ thức truy hồi trên và biến đổi:

$$
\begin{align}
\sum_{i=1}^{n} \binom{n-1}{i-1} c_i g_{n-i} &= g_n \\
\sum_{i=1}^{n} \frac{c_i}{(i-1)!} \frac{g_{n-i}}{(n-i)!} &= \frac{g_n}{(n-1)!}
\end{align}
$$

Xây dựng các đa thức:

$$
\begin{align}
C(x) &= \sum_{n=1} \frac{c_n}{(n-1)!} x^n \\
G(x) &= \sum_{n=0} \frac{g_n}{n!} x^n \\
H(x) &= \sum_{n=1} \frac{g_n}{(n-1)!} x^n
\end{align}
$$

Thay vào đẳng thức trên ta được $CG = H$, sử dụng [Nghịch đảo đa thức](../poly/elementary-func.md#%E5%A4%9A%E9%A1%B9%E5%BC%8F%E6%B1%82%E9%80%86) rồi nhân chập để giải ra $C(x)$.

#### Phương pháp 3: Đa thức exp

Một cách làm khác là sử dụng [ý nghĩa tổ hợp của đa thức exp trong EGF](../poly/egf.md#egf-%E4%B8%AD%E5%A4%9A%E9%A1%B9%E5%BC%8F-exp-%E7%9A%84%E7%BB%84%E5%90%88%E6%84%8F%E4%B9%89). Gọi EGF của dãy đồ thị liên thông có nhãn và đồ thị đơn lần lượt là $C(x)$ và $G(x)$, khi đó chúng có quan hệ sau:

$$
\begin{align}
\exp(C(x)) &= G(x) \\
C(x) &= \ln(G(x))
\end{align}
$$

Sử dụng [Logarit đa thức](../poly/elementary-func.md#多项式对数函数--指数函数) để giải ra $C(x)$.

## Đồ thị Euler và đồ thị hai phía có nhãn

### Bài tập ví dụ「SPOJ KPGRAPHS」Counting Graphs

???+ note "Bài tập ví dụ [「SPOJ KPGRAPHS」Counting Graphs](http://www.spoj.com/problems/KPGRAPHS/)"
    Tóm tắt đề bài: Tính số lượng đồ thị có nhãn gồm $n$ đỉnh thỏa mãn lần lượt các tính chất sau ($n \leq 1000$).
    
    -   Đồ thị liên thông [A001187](https://oeis.org/A001187).
    -   Đồ thị Euler [A033678](https://oeis.org/A033678).
    -   Đồ thị hai phía [A047864](https://oeis.org/A047864).

Bài này giới hạn độ dài mã nguồn nên không thể dùng trực tiếp template đa thức, nhưng hàm sinh vẫn có thể giúp ta phân tích.

Các ví dụ trước đã giải quyết bài toán đồ thị liên thông, dưới đây ta xét đồ thị Euler. Nhận thấy rằng các phương pháp đếm đồ thị liên thông nêu trên đều có thể tổng quát hóa cho đồ thị liên thông có nhãn thỏa mãn một tính chất bất kỳ. Chẳng hạn, ta có thể thay thế $g_n$ trong công thức truy hồi đồ thị liên thông từ đồ thị tùy ý sang đồ thị thỏa mãn bậc mọi đỉnh đều chẵn; khi đó $c_n$ thu được chính là số đồ thị Euler.

Ta đóng gói quá trình truy hồi của POJ 1737 thành hàm liên thông hóa:

```cpp
void ln(Int C[], Int G[]) {
  for (int i = 1; i <= n; ++i) {
    C[i] = G[i];
    for (int j = 1; j <= i - 1; ++j)
      C[i] -= binom[i - 1][j - 1] * C[j] * G[i - j];
  }
}
```

Hai câu hỏi đầu tiên có thể giải quyết dễ dàng:

```cpp
for (int i = 1; i <= n; ++i) G[i] = pow(2, binom[i][2]);
ln(C, G);
for (int i = 1; i <= n; ++i) G[i] = pow(2, binom[i - 1][2]);
ln(E, G);
```

Lưu ý rằng quá trình truy hồi liên thông hóa ở đây thực chất tương đương với việc lấy đa thức $\ln$ của EGF; tương tự ta cũng có thể viết hàm nghịch đảo liên thông hóa, tương đương với việc lấy đa thức $\exp$ của EGF.

```cpp
void exp(Int G[], Int C[]) {
  for (int i = 1; i <= n; ++i) {
    G[i] = C[i];
    for (int j = 1; j <= i - 1; ++j)
      G[i] += binom[i - 1][j - 1] * C[j] * G[i - j];
  }
}
```

Dưới đây ta thảo luận về việc đếm đồ thị hai phía có nhãn.

Đặt $b_n$ là số lượng đồ thị hai phía gồm $n$ đỉnh, $g_n$ là số cách tô $2$ màu cho $n$ đỉnh sao cho không có cạnh nào nối giữa hai đỉnh cùng màu. Duyệt số lượng đỉnh của một trong hai màu, ta có[^2]:

$$
g_n = \sum_{i=0}^{n} \binom{n}{i}2^{i(n-i)}
$$

[^2]: [Blog của PinkRabbit](https://www.luogu.com.cn/blog/PinkRabbit/solution-sp4420) cho chúng ta biết dãy này cũng có thể tối ưu bằng [Chirp Z-Transform](../poly/czt.md).

Tiếp theo ta dùng hai phương pháp khác nhau để thiết lập mối liên hệ giữa $g_n$ và $b_n$.

#### Phương pháp 1: Đếm bằng hai cách

Đặt $c_{n, k}$ là số lượng đồ thị hai phía có $k$ thành phần liên thông, khi đó không khó để thu được quan hệ sau:

$$
\begin{align}
b_n &= \sum_{i=1}^{n} c_{n, i} \\
g_n &= \sum_{i=1}^{n} c_{n, i} 2^i 
\end{align}
$$

So sánh hai biểu thức của $g_n$ và khai triển ra ta được:

$$
\begin{align}
\sum_{i=0}^{n} \binom{n}{i}2^{i(n-i)} &= \sum_{i=1}^{n} c_{n, i} 2^i \\
c_{n, k} &= \sum_{i=1}^{n-1} \binom{n-1}{i-1} c_{i, 1}c_{n-i,k-1}
\end{align}
$$

Không khó để thu được hệ thức truy hồi của $b_n$ với độ phức tạp $O(n^3)$; áp dụng thêm nguyên lý bao hàm - loại trừ có thể tối ưu xuống $O(n^2)$ để vượt qua bài toán này.

#### Phương pháp 2: Truy hồi liên thông hóa

Cả phương pháp 2 và phương pháp 3 đều sử dụng số lượng đồ thị hai phía liên thông $b1_n$ ([A001832](https://oeis.org/A001832)) làm cầu nối giữa $g_n$ và $b_n$.

Nhận thấy với mỗi đồ thị hai phía liên thông, ta có đúng hai cách tô màu khác nhau, tương ứng với hai bộ đồ thị tô $2$ màu liên thông khác nhau.
Do đó, khi liên thông hóa $g_n$, dãy thu được đúng bằng hai lần $b1_n$, còn $b_n$ thu được bằng cách nghịch đảo liên thông hóa từ $b1_n$.

Vì vậy:

```cpp
for (int i = 1; i <= n; ++i) {
  G[i] = 0;
  for (int j = 0; j < i + 1; ++j) G[i] += binom[i][j] * pow(2, j * (i - j));
}
ln(B1, G);
for (int i = 1; i <= n; ++i) B1[i] /= 2;
exp(B, B1);
```

Cả hai bước truy hồi đều có độ phức tạp $O(n^2)$, đủ để vượt qua bài toán này.

#### Phương pháp 3: Đa thức exp

Ta nhận thấy cũng có thể dùng EGF để hiểu quá trình truy hồi trên.

Đặt $G(x)$ là EGF của $g_n$, $B1(x)$ là EGF của $b1_n$, $B(x)$ là EGF của $b_n$. Áp dụng cách làm của phương pháp 2, ta có:

$$
\begin{align}
G(x) &= \exp(2B1(x)) \\
B(x) &= \exp(B1(x))  \\
     &= \exp(\frac{\ln{G(x)}}{2}) \\
     &= \sqrt{G}
\end{align}
$$

Lấy đạo hàm hai vế của đẳng thức rồi so sánh hệ số, ta thu được công thức truy hồi dễ cài đặt để vượt qua bài toán này.
Lưu ý rằng phương pháp 2 và phương pháp 3 về bản chất là giống nhau, và thông thường phương pháp 3 cho độ phức tạp thời gian tốt hơn.

$$
\begin{align}
B_n^2 &= G  \\
2B_nB_n' &= G' 
\end{align}
$$

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/combinatorics/graph-enumeration/graph-enumeration_1.cpp"
    ```

### Bài tập

-   [UOJ Goodbye Jihai D. 新年的追逐战](https://uoj.ac/contest/50/problem/498)
-   [BZOJ 3864. 大朋友和多叉树](https://hydro.ac/p/bzoj-P3864)
-   [BZOJ 2863. 愤怒的元首](https://hydro.ac/p/bzoj-P2863)
-   [Luogu P6295. 有标号 DAG 计数](https://www.luogu.com.cn/problem/P6295)
-   [LOJ 6569. 仙人掌计数](https://loj.ac/p/6569)
-   [LOJ 6570. 毛毛虫计数](https://loj.ac/p/6570)
-   [Luogu P5434. 有标号荒漠计数](https://www.luogu.com.cn/problem/P5434)
-   [Luogu P3343. \[ZJOI2015\] 地震后的幻想乡](https://www.luogu.com.cn/problem/P3343)
-   [HDU 5279. YJC plays Minecraft](https://acm.hdu.edu.cn/showproblem.php?pid=5279)
-   [Luogu P7364. 有标号二分图计数](https://www.luogu.com.cn/problem/P7364)
-   [Luogu P5827. 点双连通图计数](https://www.luogu.com.cn/problem/P5827)
-   [Luogu P5828. 边双连通图计数](https://www.luogu.com.cn/problem/P5828)
-   [Luogu P6596. How Many of Them](https://www.luogu.com.cn/problem/P6596)
-   [Luogu U152448. 有标号强连通图计数](https://www.luogu.com.cn/problem/U152448)
-   [Project Euler 434. Rigid graphs](https://projecteuler.net/problem=434)

## Công thức Riddell

Cách dùng $\exp$ trên EGF như trên đôi khi được gọi là công thức Riddell cho đồ thị có nhãn (Riddell's formula for labeled graphs), còn [biến đổi Euler](../poly/symbolic-method.md#%E9%9B%86%E5%90%88%E7%9A%84-multiset-%E6%9E%84%E9%80%A0) của hàm sinh đôi khi được gọi là công thức Riddell cho đồ thị không nhãn (Riddell's formula for unlabeled graphs). Khái niệm sau xuất hiện sớm nhất trong nghiên cứu của Euler về số phân hoạch; ngoài việc giải quyết các bài toán đếm đồ thị, nó còn xuất hiện trong bài toán cái túi không giới hạn (Unbounded Knapsack).

Với dãy số $a_i$ cho trước và OGF tương ứng $A(x)$, định nghĩa biến đổi Euler của $A(x)$ là:

$$
\begin{align}
\mathcal{E}(A(x)) &= \prod_{i} (1-x^i)^{-a_i}  \\
                  &= \exp (\sum_{i} \frac{A(x^i)}{i})  
\end{align}
$$

Đặt các hệ số của $\mathcal{E}(A(x))$ là $b_i$, định nghĩa mảng phụ trợ $c_i = \sum_{d|i} d a_d$, khi đó ta có công thức truy hồi:

$$
n b_n = c_n + \sum_{i=1}^{n-1} c_i b_{n-i}
$$

## Cây không nhãn

### Bài tập ví dụ「SPOJ PT07D」Let us count 1 2 3

???+ note "Bài tập ví dụ [「SPOJ PT07D」Let us count 1 2 3](https://www.spoj.com/problems/PT07D/)"
    Tóm tắt đề bài: Tính số lượng cây gồm $n$ đỉnh thỏa mãn lần lượt các tính chất sau.
    
    -   Cây có gốc có nhãn [A000169](https://oeis.org/A000169).
    -   Cây không gốc có nhãn [A000272](https://oeis.org/A000272).
    -   Cây có gốc không nhãn [A000081](https://oeis.org/A000081).
    -   Cây không gốc không nhãn [A000055](https://oeis.org/A000055).

#### Cây có gốc

Trường hợp có nhãn đã được giải quyết ở phần trước. Dưới đây ta xét cây có gốc không nhãn; gọi OGF của nó là $F(x)$, áp dụng biến đổi Euler ta thu được:

$$
F(x) = x\mathcal{E}(F(x))
$$

Lấy hệ số là xong.

#### Cây không gốc

Xét bao hàm - loại trừ: ta lấy số phương án cây có gốc trừ đi các phương án mà gốc không phải là trọng tâm (centroid), và biện luận theo tính chẵn lẻ của $n$.

Khi $n$ lẻ:

Chắc chắn tồn tại một cây con có kích thước $\geq \left\lceil \frac{n}{2}\right\rceil$. Duyệt kích thước của cây con này ta có:

$$
g_n = f_n - \sum_{i=\left\lceil\frac{n}{2}\right\rceil}^{n-1} f_i f_{n-i}
$$

Khi $n$ chẵn:

Lưu ý rằng khi có hai trọng tâm, quá trình trên chỉ trừ đi một lần, do đó cần trừ thêm:

$$
g_n = f_n - \sum_{i=\frac{n}{2}+1}^{n-1} f_i f_{n-i} - \binom{f_{\frac{n}{2}}}{2}
$$

### Bài tập ví dụ「Luogu P5900」Đếm cây không gốc không nhãn

???+ note "Bài tập ví dụ [「Luogu P5900」无标号无根树计数](https://www.luogu.com.cn/problem/P5900)"
    Tóm tắt đề bài: Tính số lượng cây không gốc không nhãn gồm $n$ đỉnh ($n \leq 200000$).

Đối với trường hợp giới hạn dữ liệu lớn hơn, cách làm tương tự: sau khi biến đổi Euler thì sử dụng template đa thức.

## Đồ thị đơn không nhãn

### Bài tập ví dụ「SGU 282. Isomorphism」Isomorphism

???+ note "Bài tập ví dụ [「SGU 282. Isomorphism」Isomorphism](https://codeforces.com/problemsets/acmsguru/problem/99999/282)"
    Tóm tắt đề bài: Tính số cách tô $m$ màu cho các cạnh của đồ thị đầy đủ không nhãn gồm $n$ đỉnh.

Nhận thấy khi $m = 2$, đối tượng cần tìm chính là đồ thị đơn không nhãn ([A000088](https://oeis.org/A000088)). Xét định lý đếm Pólya:

$$
\frac{1}{|G|}\sum_{g\in G} m^{c(g)}
$$

Trong bài toán này, nhóm hoán vị $G$ là nhóm hoán vị trên tập cạnh được sinh bởi nhóm đối xứng bậc $n$ trên tập đỉnh, nhưng cách làm vét cạn có số lượng phép duyệt là $O(n!)$, không thể vượt qua bài toán này.

Xét cách phân loại theo cấu trúc chu trình của hoán vị: mỗi cấu trúc chu trình tương ứng với một phân hoạch của số $n$. Ta dùng `dfs()` để sinh các phân hoạch; khi đó bài toán quy về tìm số lượng hoán vị $w(p)$ tương ứng với mỗi phân hoạch $p$ và số lượng chu trình $c(p)$ trong mỗi lớp hoán vị đó. Đáp án là:

$$
\frac{1}{|G|} \sum_{p \in P} w(p) m^{c(p)}
$$

Xét $w(p)$: mỗi phần tử của phân hoạch tương ứng với một hoán vị vòng tròn, đồng thời thứ tự giữa các phần bằng nhau trong phân hoạch không ảnh hưởng, do đó ta có:

$$
w(p) = \frac{n!}{\prod_{i}(p_i)\prod_{i}(q_i!)} 
$$

Ở đây $q_i$ biểu thị số lần phần kích thước $i$ xuất hiện trong phân hoạch $p$.

Xét $c(p)$: số chu trình trên tập đỉnh bị tác động bởi $p$ chính là $|p|$, nhưng đề bài xét tô màu cạnh, nên ta cần khảo sát hoán vị cạnh được sinh bởi hoán vị đỉnh.

Nếu hai đầu mút của một cạnh nằm trong cùng một chu trình, gọi kích thước chu trình đó là $p_i$, thì số chu trình do cạnh đó sinh ra đúng bằng $\left\lfloor \frac{p_i}{2} \right\rfloor$.

Nếu hai đầu mút của một cạnh nằm trong hai chu trình khác nhau, gọi kích thước lần lượt là $p_i, p_j$, độ dài mỗi chu trình đều bằng $\operatorname{lcm}(p_i, p_j)$, do đó số chu trình do cạnh đó sinh ra đúng bằng $\frac{p_i p_j}{\operatorname{lcm}(p_i, p_j)} = \gcd(p_i, p_j)$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/combinatorics/graph-enumeration/graph-enumeration_2.cpp"
    ```

## Bài tập

-   [CodeForces 438 E. The Child and Binary Tree](https://codeforces.com/problemset/problem/438/E)
-   [Luogu P5448. \[THUPC2018\] 好图计数](https://www.luogu.com.cn/problem/P5448)
-   [Luogu P5818. \[JSOI2011\] 同分异构体计数](https://www.luogu.com.cn/problem/P5818)
-   [Luogu P6597. 烯烃计数](https://www.luogu.com.cn/problem/P6597)
-   [Luogu P6598. 烷烃计数](https://www.luogu.com.cn/problem/P6598)
-   [Luogu P4128. \[SHOI2006\] 有色图](https://www.luogu.com.cn/problem/P4128)
-   [Luogu P4727. \[HNOI2009\] 图的同构计数](https://www.luogu.com.cn/problem/P4727)
-   [AtCoder Beginner Contest 222 H. Binary Tree](https://atcoder.jp/contests/abc222/tasks/abc222_h)
-   [AtCoder Beginner Contest 284 Ex. Count Unlabeled Graphs](https://atcoder.jp/contests/abc284/tasks/abc284_h)
-   [Luogu P4708. 画画](https://www.luogu.com.cn/problem/P4708)
-   [Luogu P7592. 数树（2021 CoE-II E）](https://www.luogu.com.cn/problem/P7592)
-   [Luogu P5206. \[WC2019\] 数树](https://www.luogu.com.cn/problem/P5206)

## Tài liệu tham khảo và chú thích

1.  [WC2015, Tài liệu giao lưu trại viên Cố Dục Châu (顾昱洲): Graphical Enumeration](https://github.com/lychees/ACM-Training/blob/master/Note/%E5%86%AC%E4%BB%A4%E8%90%A5/2015/%E9%A1%BE%E6%98%B1%E6%B4%B2%E8%90%A5%E5%91%98%E4%BA%A4%E6%B5%81%E8%B5%84%E6%96%99%20Graphical%20Enumeration.pdf)
2.  [WC2019, Hàm sinh, thuật toán đa thức và đếm đồ thị](https://github.com/lychees/ACM-Training/tree/master/Note/%E5%86%AC%E4%BB%A4%E8%90%A5/2019/d4)
3.  [Counting labeled graphs - Algorithms for Competitive Programming](https://cp-algorithms.com/combinatorics/counting_labeled_graphs.html)
4.  [Graphical Enumeration Paperback, Frank Harary, Edgar M. Palmer](https://github.com/lychees/ACM-Training/blob/master/Note/Book/)
5.  [The encyclopedia of integer sequences, N. J. A. Sloane, Simon Plouffe](https://github.com/lychees/ACM-Training/blob/master/Note/Book/The%20encyclopedia%20of%20integer%20sequences%20\(N.%20J.A.%20Sloane%2C%20Simon%20Plouffe\).pdf)
6.  [Combinatorial Problems and Exercises, László Lovász](https://github.com/lychees/ACM-Training/blob/master/Note/Book/Combinatorial%20Problems%20and%20Exercises_L%C3%A1szl%C3%B3%20Lov%C3%A1sz.pdf)
7.  [Graph Theory and Additive Combinatorics](https://yufeizhao.com/gtacbook/)
