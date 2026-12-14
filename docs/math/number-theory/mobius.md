author: hydingsy, hyp1231, ranwen, 383494

Kiến thức tiên quyết: [Chia khối số học](./sqrt-decomposition.md), [Tích chập Dirichlet](./dirichlet.md#tích-chập-dirichlet)

Nghịch đảo Möbius là một nội dung quan trọng trong lý thuyết số. Đối với một số hàm $f(n)$, nếu khó tính trực tiếp giá trị của nó, nhưng lại dễ tính tổng theo bội hoặc tổng theo ước $g(n)$, thì có thể thông qua nghịch đảo Möbius để đơn giản hóa phép tính và tìm được giá trị của $f(n)$.

## Hàm Möbius

Hàm Möbius (Möbius function) được định nghĩa là

$$
\mu(n)=
\begin{cases}
1,&n=1,\\
0,&n\text{ is divisible by a square }>1,\\
(-1)^k,&n\text{ is the product of }k\text{ distinct primes}.\\
\end{cases}
$$

Cụ thể, giả sử số nguyên dương $n$ có phân tích thừa số nguyên tố là $n=\prod_{i=1}^kp_i^{e_i}$, trong đó $p_i$ là các số nguyên tố, $e_i$ là các số nguyên dương. Khi đó, ba trường hợp tương ứng với:

1.  $\mu(1) = 1$;
2.  Khi tồn tại $i$ sao cho $e_i > 1$, tức là tồn tại bất kỳ thừa số nguyên tố nào xuất hiện nhiều hơn một lần, thì $\mu(n)=0$;
3.  Ngược lại, với mọi $i$ đều có $e_i = 1$, tức là mọi thừa số nguyên tố đều chỉ xuất hiện đúng một lần, thì $\mu(n)=(-1)^k$, trong đó $k$ chính là số lượng ước nguyên tố phân biệt.

### Tính chất

Theo định nghĩa, dễ dàng kiểm chứng rằng hàm Möbius $\mu(n)$ là hàm nhân tính, nhưng không phải là hàm hoàn toàn nhân tính. Ngoài ra, tính chất quan trọng nhất là đẳng thức sau:

???+ note "Tính chất"
    Với số nguyên dương $n$, ta có
    
    $$
    \sum_{d\mid n}\mu(d) = [n = 1] =
    \begin{cases}
    1,&n=1,\\
    0,&n\neq 1.\\
    \end{cases}
    $$
    
    trong đó $[\cdot]$ là dấu ngoặc Iverson.

??? note "Chứng minh"
    Đặt $n=\prod_{i=1}^kp_i^{e_i}$, gọi $n' = \prod_{i=1}^kp_i$. Theo [Định lý nhị thức](../combinatorics/combination.md#định-lý-nhị-thức), ta có
    
    $$
    \sum_{d\mid n}\mu(d) = \sum_{d\mid n'}\mu(d) = \sum_{i=0}^k\binom{k}{i}(-1)^i = (1 + (-1))^k = [k = 0] = [n = 1].
    $$

Sử dụng tích chập Dirichlet, biểu thức này có thể viết thành $\varepsilon = 1 * \mu$. Nói cách khác, hàm Möbius là nghịch đảo Dirichlet của hàm hằng $1$.

Tính chất này có một ứng dụng rất phổ biến:

$$
[i\perp j] = [\gcd(i,j) = 1] = \sum_{d\mid\gcd(i,j)} \mu(d) = \sum_{d}[d\mid i][d\mid j]\mu(d).
$$

Nó chuyển điều kiện nguyên tố cùng nhau thành tổng liên quan đến hàm Möbius, thuận tiện cho việc biến đổi tiếp theo.

### Cách tính

Nếu cần tính giá trị của hàm Möbius $\mu(n)$ cho một giá trị $n$ đơn lẻ, có thể sử dụng [phân tích thừa số nguyên tố](./pollard-rho.md) của nó. Ví dụ, khi $n$ không quá lớn, có thể tính giá trị $\mu(n)$ trong thời gian $O(\sqrt{n})$.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/mobius/mobius-func-1.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/mobius/mobius-func-1.py:core"
        ```

Nếu cần tiền xử lý giá trị $\mu(n)$ cho $n$ số nguyên dương đầu tiên, có thể tận dụng tính chất hàm nhân tính của nó để tính trong thời gian $O(n)$ thông qua [sàng tuyến tính](./sieve.md#sàng-hàm-möbius).

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/mobius/mobius-func-2.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/mobius/mobius-func-2.py:core"
        ```

## Nghịch đảo Möbius

Ứng dụng quan trọng nhất của hàm Möbius chính là nghịch đảo Möbius.

???+ note "Nghịch đảo Möbius"
    Cho $f(n),g(n)$ là hai hàm số học. Khi đó, ta có
    
    $$
    f(n) = \sum_{d\mid n}g(d) \iff g(n) = \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)f(d).
    $$

??? note "Chứng minh 1"
    Kiểm chứng trực tiếp, ta có:
    
    $$
    \begin{aligned}
    \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)f(d)
    &= \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)\sum_{k\mid d}g(k)\\
    &= \sum_{k\mid n}g(k)\sum_d[k\mid d\mid n]\mu\left(\dfrac{n}{d}\right)\\
    &= \sum_{k\mid n}g(k)\sum_{d\mid n}\left[\frac{n}{d}\mid\frac{n}{k}\right]\mu\left(\dfrac{n}{d}\right)\\
    &= \sum_{k\mid n}g(k)\left[\frac{n}{k} = 1\right] \\
    &= g(n).
    \end{aligned}
    $$
    
    Mấu chốt của việc biến đổi biểu thức là hoán đổi thứ tự lấy tổng, và nhận thấy rằng $k\mid d\mid n$ tương đương với $\dfrac{n}{d}\mid\dfrac{n}{k}$. Dấu bằng áp chót tương ứng với việc lấy tổng hàm Möbius tại các ước $\dfrac{n}{d}$ của $\dfrac{n}{k}$, nên sẽ bằng $\left[\dfrac{n}{k} = 1\right]$. Biểu thức này chỉ khác $0$ tại $n=k$, cuối cùng sẽ thu được $g(n)$.

??? note "Chứng minh 2"
    Sử dụng tích chập Dirichlet, mệnh đề tương đương với
    
    $$
    f = 1 * g \iff g = \mu * f.
    $$
    
    Sử dụng $1 * \mu = \varepsilon$, thực hiện tích chập hai vế của đẳng thức bên trái với $\mu$, ta thu được
    
    $$
    f * \mu = (1 * g) * \mu = (1 * \mu) * g = \varepsilon * g = g.
    $$

Trong các bài toán tính tổng hàm số học liên quan đến nhiều quan hệ chia hết, nghịch đảo Möbius là một công cụ biến đổi đắc lực.

???+ example "Ví dụ"
    1.  [Hàm phi Euler](./euler-totient.md) $\varphi(n)$ thỏa mãn hệ thức $n = \sum_{d\mid n}\varphi(d)$, tức là $\mathrm{id}=1*\varphi$. Thực hiện nghịch đảo lên nó, ta thu được $\varphi = \mu * \mathrm{id}$, tức là
    
        $$
        \varphi(n) = \sum_{d\mid n}d\mu\left(\dfrac{n}{d}\right).
        $$
    2.  Hàm ước số $\sigma_k(n) = \sum_{d\mid n}d^k$, tức là $\sigma_k = 1 * \mathrm{id}_k$. Thực hiện nghịch đảo lên nó, ta thu được $\mathrm{id}_k = \mu * \sigma_k$, tức là
    
        $$
        n^k = \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)\sigma_k(d).
        $$
    3.  Hàm đếm số ước nguyên tố phân biệt $\omega(n)=\sum_{d\mid n}[d\in\mathbf P]$, tức là $\omega = 1* \mathbf{1}_{\mathbf P}$, trong đó $\mathbf{1}_{\mathbf P}$ là hàm chỉ thị của tập hợp số nguyên tố $\mathbf P$. Thực hiện nghịch đảo lên nó, ta thu được $\mathbf{1}_{\mathbf P} = \mu * \omega$, tức là
    
        $$
        [n\in\mathbf P] = \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)\omega(d).
        $$
    4.  Xét hàm số học $\Lambda(n)$ thỏa mãn $\log n = \sum_{d\mid n}\Lambda(d)$. Nó chính là nghịch đảo Möbius của hàm logarit, còn được gọi là hàm von Mangoldt:
    
        $$
        \Lambda(n) = \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)\log d = 
        \begin{cases}
        \log p, & n = p^e,~p\in\mathbf P,~e\in\mathbf N_+, \\
        0, &\text{otherwise}.
        \end{cases}
        $$

??? note "Phụ lục: Chứng minh biểu thức của $\Lambda(n)$"
    Với lũy thừa nguyên tố $n=p^e~(e\in\mathbf N_+)$, ta có
    
    $$
    \Lambda(n) = \sum_{i=0}^e\mu(p^{e-i})\log p^i = \log p^{e} - \log p^{e-1} = \log p.
    $$
    
    Với $n=1$, hiển nhiên có $\Lambda(n)=\log 1=0$. Với các hợp số $n$ khác, ta có
    
    $$
    \Lambda(n) = \sum_{d\mid n}\mu(d)(\log n-\log d) = \left(\sum_{d\mid n}\mu(d)\right)\log n-\sum_{d\mid n}\mu(d)\log d.
    $$
    
    Theo tính chất của hàm Möbius, hệ số của số hạng $\log n$ là $[n=1]=0$. Đối với số hạng phía sau, có thể phân tích tiếp $d$ thành tích các thừa số nguyên tố. Với bất kỳ số nguyên tố $p\mid n$, đặt $n=p^em$ với $p\perp m$ (do $n$ không phải lũy thừa nguyên tố nên $m>1$), xét hệ số của $\log p$ (chỉ những $d$ không chứa thừa số chính phương mới có đóng góp), ta đều có:
    
    $$
    -\sum_{p\mid d\mid n}\mu(d) = -\sum_{d'\mid m}\mu(pd') = \sum_{d'\mid m}\mu(d') = [m=1]=0.
    $$
    
    Từ đó, với các hợp số $n$ có nhiều hơn một ước nguyên tố, ta đều có $\Lambda(n)=0$.

### Các dạng mở rộng

Ngoài dạng cơ bản nêu trên, nghịch đảo Möbius còn có một số dạng mở rộng thường gặp. Trước hết, ta có thể xét dạng tổng theo bội của nó.

???+ note "Mở rộng 1"
    Cho $f(n),g(n)$ là hai hàm số học. Khi đó, ta có
    
    $$
    f(n) = \sum_{n\mid d}g(d) \iff g(n) = \sum_{n\mid d}\mu\left(\dfrac{d}{n}\right)f(d).
    $$

??? note "Chứng minh"
    Kiểm chứng trực tiếp, ta có:
    
    $$
    \begin{aligned}
    \sum_{n\mid d}\mu\left(\dfrac{d}{n}\right)f(d)
    &= \sum_{n\mid d}\mu\left(\dfrac{d}{n}\right)\sum_{d\mid k}g(k)\\
    &= \sum_{n\mid k}g(k)\sum_{d}[n\mid d\mid k]\mu\left(\dfrac{d}{n}\right)\\
    &= \sum_{n\mid k}g(k)\sum_{n\mid d}\left[\dfrac{d}{n}\mid\dfrac{k}{n}\right]\mu\left(\dfrac{d}{n}\right)\\
    &= \sum_{n\mid k}g(k)\left[\dfrac{k}{n}=1\right]\\
    &= g(n).
    \end{aligned}
    $$
    
    Cách biến đổi này hoàn toàn đối ngẫu với dạng cơ bản.

Thứ hai, nghịch đảo Möbius không chỉ giới hạn ở phép cộng, trên thực tế nó đúng với phép toán trong bất kỳ [nhóm Abel](../algebra/basic.md#nhóm) nào. Ví dụ, nó có dạng phép nhân như sau:

???+ note "Mở rộng 2"
    Cho $f(n),g(n)$ là hai hàm số học. Khi đó, ta có
    
    $$
    f(n) = \prod_{d\mid n}g(d) \iff g(n) = \prod_{d\mid n}f(d)^{\mu(n/d)}.
    $$

??? note "Chứng minh"
    Kiểm chứng trực tiếp, ta có:
    
    $$
    \begin{aligned}
    \prod_{d\mid n}f(d)^{\mu(n/d)}
    &= \prod_{d\mid n}\left(\prod_{k\mid d}g(k)\right)^{\mu(n/d)}\\
    &= \prod_{k\mid n}g(k)\uparrow\left(\sum_d[k\mid d\mid n]\mu\left(\dfrac{n}{d}\right)\right)\\
    &= \prod_{k\mid n}g(k)\uparrow\left(\sum_{d\mid n}\left[\frac{n}{d}\mid\frac{n}{k}\right]\mu\left(\dfrac{n}{d}\right)\right)\\
    &= \prod_{k\mid n}g(k)\uparrow\left[\frac{n}{k} = 1\right] \\
    &= g(n).
    \end{aligned}
    $$
    
    Trong đó, $a\uparrow b = a^b$ là ký hiệu mũi tên Knuth. Đối chiếu với chứng minh dạng cơ bản, có thể thấy điểm khác biệt duy nhất là phép cộng được thay bằng phép nhân, và phép nhân được thay bằng phép lũy thừa.

Nhìn từ góc độ tích chập Dirichlet, nghịch đảo Möbius chỉ sử dụng tính chất "hàm Möbius là nghịch đảo Dirichlet của hàm hằng". Dễ hình dung rằng quan hệ tương tự như nghịch đảo Möbius cũng đúng với [nghịch đảo Dirichlet](./dirichlet.md#tích-chập-dirichlet) tổng quát.

???+ note "Mở rộng 3"
    Cho $f(n),g(n),\alpha(n)$ đều là các hàm số học, và $\alpha^{-1}(n)$ là nghịch đảo Dirichlet của $\alpha(n)$, tức là
    
    $$
    [n=1] = \sum_{d\mid n}\alpha\left(\dfrac{n}{d}\right)\alpha^{-1}(d).
    $$
    
    Khi đó, ta có
    
    $$
    f(n) = \sum_{d\mid n}\alpha\left(\dfrac{n}{d}\right)g(d) \iff g(n) = \sum_{d\mid n}\alpha^{-1}\left(\dfrac{n}{d}\right)f(d).
    $$

??? note "Chứng minh"
    Kiểm chứng trực tiếp, ta có:
    
    $$
    \begin{aligned}
    \sum_{d\mid n}\alpha^{-1}\left(\dfrac{n}{d}\right)f(d)
    &= \sum_{d\mid n}\alpha^{-1}\left(\dfrac{n}{d}\right)\sum_{k\mid d}\alpha\left(\dfrac{d}{k}\right)g(k)\\
    &= \sum_{k\mid n}g(k)\sum_d[k\mid d\mid n]\alpha\left(\dfrac{d}{k}\right)\alpha^{-1}\left(\dfrac{n}{d}\right)\\
    &= \sum_{k\mid n}g(k)\sum_{d\mid n}\left[\frac{n}{d}\mid\frac{n}{k}\right]\alpha\left(\dfrac{d}{k}\right)\alpha^{-1}\left(\dfrac{n/k}{d/k}\right)\\
    &= \sum_{k\mid n}g(k)\left[\frac{n}{k} = 1\right] \\
    &= g(n).
    \end{aligned}
    $$
    
    So với chứng minh dạng cơ bản, chỉ cần thay dấu bằng áp chót bằng định nghĩa của nghịch đảo Dirichlet.

???+ note "Hệ quả"
    Cho $f(n),g(n)$ là các hàm số học, và $t(n)$ là hàm hoàn toàn nhân tính. Khi đó, ta có
    
    $$
    f(n) = \sum_{d\mid n}t\left(\dfrac{n}{d}\right)g(d) \iff g(n) = \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)t\left(\dfrac{n}{d}\right)f(d).
    $$

??? note "Chứng minh"
    Từ [tính chất](./dirichlet.md#tính-chất) của tích chập Dirichlet, ta biết rằng với hàm hoàn toàn nhân tính $t(n)$, nghịch đảo Dirichlet của nó chính là $\mu(n)t(n)$.

Cuối cùng, nghịch đảo Möbius còn có thể mở rộng ra các hàm nhận giá trị phức trên $[1,+\infty)$, chứ không chỉ giới hạn ở hàm số học. Nghịch đảo Möbius dạng cơ bản có thể xem là trường hợp đặc biệt khi hàm nhận giá trị phức lấy giá trị $0$ tại mọi điểm không phải số nguyên.

???+ note "Mở rộng 4"
    Cho $F(x)$ và $G(x)$ đều là các hàm nhận giá trị phức trên $[1,+\infty)$. Khi đó, ta có
    
    $$
    F(x) = \sum_{n = 1}^{\lfloor x\rfloor}G\left(\dfrac{x}{n}\right) \iff G(x) = \sum_{n = 1}^{\lfloor x\rfloor}\mu(n)F\left(\dfrac{x}{n}\right).
    $$

??? note "Chứng minh"
    Không mất tính tổng quát, ta định nghĩa bổ sung cho $F$ và $G$ rằng khi $x < 1$, luôn có $F(x)=G(x)=0$. Khi đó, mệnh đề tương đương với:
    
    $$
    F(x) = \sum_n G\left(\dfrac{x}{n}\right) \iff G(x) = \sum_n \mu(n)F\left(\dfrac{x}{n}\right).
    $$
    
    Các tổng này đều lấy theo $n\in\mathbf N_+$.
    
    Kiểm chứng trực tiếp, ta có:
    
    $$
    \begin{aligned}
    \sum_n \mu(n)F\left(\dfrac{x}{n}\right)
    &= \sum_n\mu(n)\sum_d G\left(\dfrac{x/n}{d}\right)\\
    &= \sum_k G\left(\dfrac{x}{k}\right)\sum_{n\mid k}\mu(n)\\
    &= \sum_k G\left(\dfrac{x}{k}\right)[k=1]\\
    &= G(x).
    \end{aligned}
    $$
    
    Trong đó, để có dấu bằng thứ hai, cần đặt $k = nd$.

???+ note "Hệ quả"
    Cho $f(n),g(n)$ là các hàm số học. Khi đó, ta có
    
    $$
    f(n) = \sum_{k=1}^ng\left(\left\lfloor\dfrac{n}{k}\right\rfloor\right) \iff g(n)=\sum_{k=1}^n\mu(k)f\left(\left\lfloor\dfrac{n}{k}\right\rfloor\right).
    $$

??? note "Chứng minh"
    Chỉ cần chọn $F(x)=f(\lfloor x\rfloor)$ và $G(x)=g(\lfloor x\rfloor)$ là được.

Các dạng mở rộng này có thể kết hợp với nhau để thu được những quan hệ nghịch đảo phức tạp hơn.

### Tổng tiền tố Dirichlet

Kiến thức tiên quyết: [Mảng cộng dồn (Prefix Sum) và Mảng hiệu (Difference Array)](../../basic/prefix-sum.md)

Xét quan hệ nghịch đảo Möbius dạng cơ bản:

$$
f(n) = \sum_{d\mid n}g(d) \iff g(n) = \sum_{d\mid n}\mu\left(\dfrac{n}{d}\right)f(d).
$$

Ở vế trái, giá trị của $f(n)$ là tổng giá trị của $g$ tại tất cả các ước của $n$. Nếu hiểu $a\mid b$ như việc $a$ đứng trước $b$, thì $f(n)$ có thể được hiểu là mảng cộng dồn (tổng tiền tố) của $g(n)$ theo một nghĩa nào đó. Do đó, trong giới lập trình thi đấu Trung Quốc, quá trình tính $\{f(k)\}_{k=1}^n$ từ $\{g(k)\}_{k=1}^n$ còn được gọi là **Tổng tiền tố Dirichlet** (Dirichlet Prefix Sum), và quá trình ngược lại tương ứng được gọi là Sai phân Dirichlet (Dirichlet Difference). Các phương pháp này thường xuất hiện trong các tình huống cần tiền xử lý giá trị của một hàm số học tại $N$ điểm đầu tiên.

Tiếp theo, ta bàn về cách tính tổng tiền tố Dirichlet. Nếu coi mỗi số nguyên tố là một chiều, thì đây là một dạng tổng tiền tố nhiều chiều. Nhớ lại [thuật toán tổng tiền tố theo từng chiều](../../basic/prefix-sum.md#mảng-cộng-dồn-theo-từng-chiều) cho tổng tiền tố nhiều chiều: duyệt lần lượt qua tất cả các chiều, và cộng dồn giá trị của mỗi vị trí vào vị trí kế tiếp của nó trên chiều đó. Đối với hàm số học, điều này tương đương với việc duyệt tất cả các số nguyên tố $p$ từ nhỏ đến lớn, và cộng dồn giá trị hàm tại $n$ vào $np$. Thứ tự duyệt này nhất quán với [Sàng Eratosthenes](./sieve.md#sàng-eratosthenes). Vì vậy, thuật toán này có thể tính tổng tiền tố Dirichlet của dãy độ dài $n$ trong thời gian $O(n\log\log n)$. Tương tự, sử dụng sai phân theo từng chiều có thể tính sai phân Dirichlet của dãy trong cùng độ phức tạp thời gian.

???+ example "Cài đặt tham khảo"
    === "Tổng tiền tố Dirichlet"
        ```cpp
        --8<-- "docs/math/code/mobius/mobius-func-3.cpp:presum"
        ```
    
    === "Sai phân Dirichlet"
        ```cpp
        --8<-- "docs/math/code/mobius/mobius-func-3.cpp:diff"
        ```

Phương pháp tính này có thể mở rộng sang các dạng như tổng theo bội (Mở rộng 1), dạng tích (Mở rộng 2), thay hàm hằng bằng hàm hoàn toàn nhân tính (Hệ quả của Mở rộng 3), v.v.

## Bài tập ví dụ

Phần này thông qua các bài tập ví dụ để minh họa phương pháp ứng dụng nghịch đảo Möbius cũng như một số kỹ thuật biến đổi thường gặp. Trước tiên, qua một ví dụ để làm quen với kỹ thuật cơ bản xử lý điều kiện ước chung lớn nhất trong biểu thức tổng.

???+ example "[Luogu P2522 \[HAOI 2011\] Problem b](https://www.luogu.com.cn/problem/P2522)"
    Có $T$ bộ test. Với mỗi bộ test, tính giá trị:
    
    $$
    \sum_{i=x}^{n}\sum_{j=y}^{m}[\gcd(i,j)=k].
    $$
    
    Giới hạn dữ liệu: $1\le T,x,y,n,m,k\le 5\times 10^4$.

??? note "Lời giải"
    Theo nguyên lý bao hàm - loại trừ, biểu thức ban đầu có thể tách thành $4$ phần để xử lý, và biểu thức của mỗi phần đều có dạng
    
    $$
    f(n,m,k)=\sum_{i=1}^{n}\sum_{j=1}^{m}[\gcd(i,j)=k].
    $$
    
    Đối với loại biểu thức này, sau đây là một quy trình biến đổi chuẩn: đưa thừa số chung ra ngoài, áp dụng tính chất hàm Möbius, hoán đổi thứ tự lấy tổng.
    
    Trước tiên, do $i,j$ đều chỉ có thể nhận bội của $k$, ta có thể đưa thừa số này ra trước — điều này tương đương với việc thay $i=ki'$ và $j=kj'$, thu được:
    
    $$
    f(n,m,k)=\sum_{i=1}^{\lfloor n/k\rfloor}\sum_{j=1}^{\lfloor m/k\rfloor}[\gcd(i,j)=1].
    $$
    
    Lại sử dụng tính chất của hàm Möbius, ta có:
    
    $$
    [\gcd(i,j)=1] = \sum_{d\mid\gcd(i,j)}\mu(d) = \sum_d[d\mid i][d\mid j]\mu(d).
    $$
    
    Thay vào biểu thức và hoán đổi thứ tự lấy tổng, ta thu được:
    
    $$
    f(n,m,k)=\sum_d\mu(d)\left(\sum_{i=1}^{\lfloor n/k\rfloor}[d\mid i]\right)\left(\sum_{j=1}^{\lfloor m/k\rfloor}[d\mid j]\right).
    $$
    
    Điểm lợi của chuỗi thao tác này là khi cố định $d$, các số hạng liên quan đến $i$ và $j$ trong tổng được tách rời nhau, có thể tính tổng riêng biệt. Tiếp theo, vì
    
    $$
    \sum_{i=1}^{\lfloor n/k\rfloor}[d\mid i] = \left\lfloor\dfrac{\lfloor n/k\rfloor}{d}\right\rfloor,~\sum_{j=1}^{\lfloor m/k\rfloor}[d\mid j]=\left\lfloor\dfrac{\lfloor m/k\rfloor}{d}\right\rfloor,
    $$
    
    nên ta có
    
    $$
    f(n,m,k)=\sum_d\mu(d)\left\lfloor\dfrac{\lfloor n/k\rfloor}{d}\right\rfloor\left\lfloor\dfrac{\lfloor m/k\rfloor}{d}\right\rfloor.
    $$
    
    Sau khi tiền xử lý $\mu(d)$ bằng sàng tuyến tính và tiền xử lý mảng cộng dồn của nó, ta có thể giải bằng chia khối số học. Tổng độ phức tạp thời gian là $O(N + T\sqrt{N})$, trong đó $N$ là cận trên của $n,m$, và $T$ là số bộ test.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/mobius/mobius_1.cpp"
    ```

Hai bài tập ví dụ tiếp theo minh họa phương pháp xử lý bằng cách duyệt ước chung, đồng thời sử dụng [sàng](./sieve.md#hàm-nhân-tính-tổng-quát) để tính giá trị của hàm nhân tính tổng quát.

???+ example "[SPOJ LCMSUM](https://www.spoj.com/problems/LCMSUM/)"
    Có $T$ bộ test. Với mỗi bộ test, tính giá trị:
    
    $$
    \sum_{i=1}^n \operatorname{lcm}(i,n).
    $$
    
    Giới hạn dữ liệu: $1\le T\le 3\times 10^5,~1\le n\le 10^6$.

??? note "Lời giải 1"
    Đề bài cho bội chung nhỏ nhất, nhưng thông thường ước chung lớn nhất dễ xử lý hơn. Vì vậy, trước tiên ta biến đổi:
    
    $$
    f(n)=\sum_{i=1}^n \operatorname{lcm}(i,n) = \sum_{i=1}^n \frac{i\cdot n}{\gcd(i,n)}.
    $$
    
    Đưa $n$ ra ngoài, và duyệt ước chung lớn nhất $k$:
    
    $$
    f(n)=n\sum_{k\mid n}\sum_{i=1}^n\dfrac{i}{k}[\gcd(i,n)=k].
    $$
    
    Đối với tổng bên trong, đây là trường hợp thường gặp nhất có chứa ước chung lớn nhất; lặp lại quy trình xử lý chuẩn, ta có:
    
    $$
    \begin{aligned}
    f(n) &= n\sum_{k\mid n}\sum_{i=1}^{n/k}i\left[\gcd\left(i,\dfrac{n}{k}\right)=1\right]\\
    &= n\sum_{k\mid n}\sum_{i=1}^{n/k}i\sum_d\mu(d)[d\mid i]\left[d\mid \dfrac{n}{k}\right]\\
    &= n\sum_{k\mid n}\sum_d\mu(d)\left[d\mid \dfrac{n}{k}\right]\left(\sum_{i=1}^{n/k}i[d\mid i]\right).
    \end{aligned}
    $$
    
    Một lần nữa, tổng theo $i$ được tách rời khỏi các phần khác và có thể xử lý riêng. Tổng cuối cùng thực chất là tổng cấp số cộng (đặt $i=di'$):
    
    $$
    \sum_{i=1}^{n/k}i[d\mid i] = d\frac{1}{2}\left(\dfrac{n}{kd}+1\right)\dfrac{n}{kd}=:dG\left(\dfrac{n}{kd}\right).
    $$
    
    Từ đó, thu được biểu thức sau:
    
    $$
    f(n) = n\sum_{k\mid n}\sum_d\mu(d)\left[d\mid \dfrac{n}{k}\right]dG\left(\dfrac{n}{kd}\right).
    $$
    
    Sau khi duyệt ước chung, tổng hai lớp dạng này rất phổ biến. Đối với nó, cũng có một phương pháp xử lý cố định: đặt tích làm biến mới $\ell=kd$, rồi lại hoán đổi thứ tự lấy tổng. Vì $d\mid(n/k)$ tương đương với $d\mid\ell\mid n$, biểu thức ban đầu biến đổi thành:
    
    $$
    f(n) = n\sum_{\ell\mid n}G\left(\dfrac{n}{\ell}\right)\sum_{d\mid\ell}\mu(d)d.
    $$
    
    Đặt $F(\ell)=\sum_{d\mid\ell}\mu(d)d$, thì biểu thức ban đầu có dạng:
    
    $$
    f(n) = n\sum_{\ell\mid n}G\left(\dfrac{n}{\ell}\right)F(\ell).
    $$
    
    Vì $\mu(d)d$ là hàm nhân tính, nên tích chập $F(n)$ của nó với hàm hằng $1$ cũng là hàm nhân tính. Mặc dù trong biểu thức trên, tổng mang hình thức tích chập Dirichlet, nhưng $G(n)$ không phải hàm nhân tính, nên toàn bộ tổng này không phải hàm nhân tính. Tuy nhiên, $G(n)$ là đa thức, nên nó thực chất là tổ hợp tuyến tính của một số hàm hoàn toàn nhân tính. Do đó, ta có
    
    $$
    f(n) = \dfrac{1}{2}n\left(\sum_{\ell\mid n}\left(\dfrac{n}{\ell}\right)^2F(\ell) + \sum_{\ell\mid n}\dfrac{n}{\ell}F(\ell)\right).
    $$
    
    Cả hai số hạng này (không tính hệ số) đều là hàm nhân tính, có thể tiền xử lý trực tiếp bằng sàng tuyến tính (hoặc cũng có thể dùng sàng tuyến tính tìm hàm bên trong trước, rồi dùng tổng tiền tố Dirichlet để tiền xử lý trong thời gian $O(N\log\log N)$). Cụ thể, đặt
    
    $$
    H_s(n) = \sum_{\ell\mid n}\left(\dfrac{n}{\ell}\right)^sF(\ell),~s=1,2.
    $$
    
    Để suy ra biểu thức của chúng, chỉ cần xác định giá trị của chúng tại các lũy thừa nguyên tố. Do đó, với số nguyên tố $p$ và số mũ dương $e$, ta có
    
    $$
    \begin{aligned}
    F(p^e) &= \mu(1) + \mu(p)p + \sum_{j=2}^e\mu(p^j)p^j = 1-p,\\
    H_s(p^e) &= (p^e)^{s}F(1) + \sum_{j=1}^e(p^{e-j})^sF(p^j) = p^{es} + (1-p)\dfrac{1-p^{es}}{1-p^s},~s=1,2.
    \end{aligned}
    $$
    
    Đặc biệt, $H_1(p^e)=1$ là hàm hằng, còn
    
    $$
    H_2(p^e) = p^{2e} + (1-p)\dfrac{1-p^{2e}}{1-p^2} = H_2(p^{e-1}) + p^{2e} - p^{2e-1}.
    $$
    
    Điều này rất dễ giải bằng sàng tuyến tính. Sau khi tiền xử lý $H_2(n)$ bằng sàng tuyến tính, mỗi truy vấn đơn lẻ có thể được giải trong thời gian $O(1)$ thông qua biểu thức $f(n)=(n/2)(H_2(n)+1)$. Tổng độ phức tạp thời gian là $O(N+T)$, trong đó $N$ là cận trên của $n$, và $T$ là số bộ test.
    
    Trong cài đặt tham khảo, phần sàng tuyến tính đã được biến đổi sâu hơn nhờ tính chất đặc biệt của biểu thức bài toán, điều này không bắt buộc. Chỉ cần sử dụng giá trị tại các lũy thừa nguyên tố, ta vẫn có thể hoàn thành tiền xử lý trong thời gian $O(N)$. Chi tiết các biến đổi này xem ở Lời giải 2.

??? note "Lời giải 2"
    Riêng với bài toán này, có một cách xử lý linh hoạt hơn. Từ Lời giải 1 có thể thấy
    
    $$
    f(n) = n\sum_{k\mid n}\sum_{i=1}^{n/k}i\left[\gcd\left(i,\dfrac{n}{k}\right)=1\right] = n\sum_{k\mid n}F\left(\dfrac{n}{k}\right).
    $$
    
    Nếu ở bước này không tiếp tục nghịch đảo Möbius, mà quan sát rằng tổng phía sau thực chất là tổng các số nguyên không vượt quá $d=n/k$ và nguyên tố cùng nhau với nó. Với $d>1$, vì các số nguyên nguyên tố cùng nhau với $d$ xuất hiện theo cặp, tức là $i$ và $d-i$ chắc chắn đồng thời nguyên tố cùng nhau với $d$, nên ta có
    
    $$
    F(d)=\sum_{i=1}^{d}i[i\perp d] = \sum_{i=1}^{d}(d-i)[i\perp d] = \dfrac{1}{2}d\sum_{i=1}^{d}[i\perp d] = \dfrac{1}{2}d\varphi(d).
    $$
    
    Với $d=1$, ta có
    
    $$
    F(d)=1=\dfrac{1}{2}+\dfrac{1}{2}d\varphi(d).
    $$
    
    Suy ra, biểu thức ban đầu có thể biểu diễn thành
    
    $$
    f(n) = \dfrac{1}{2}n\left(\sum_{d\mid n}d\varphi(d) + 1\right).
    $$
    
    Do $G(n)=\sum_{d\mid n}d\varphi(d)$ là tích chập Dirichlet của hàm nhân tính $n\varphi(n)$ và hàm hằng $1$, nên nó cũng là hàm nhân tính, có thể tiền xử lý bằng sàng tuyến tính. Để làm vậy, chỉ cần xác định giá trị của nó tại các lũy thừa nguyên tố. Với số nguyên tố $p$ và số mũ dương $e$, ta có
    
    $$
    G(p^e) = 1 + \sum_{i=1}^ep^i\cdot p^{i-1}(p-1) = G(p^{e-1}) + p^{2e} - p^{2e-1}.
    $$
    
    Có thể thấy biểu thức này nhất quán với kết quả suy ra ở Lời giải 1. Tổng độ phức tạp thời gian của phương pháp này vẫn là $O(N+T)$.
    
    Cuối cùng, tận dụng biểu thức của hàm nhân tính trong bài này, có thể tối ưu hóa thêm quá trình tính của sàng tuyến tính. Với số nguyên tố $p$, ta có
    
    $$
    G(p) = 1 - p + p^2.
    $$
    
    Điểm mấu chốt của sàng tuyến tính là với $n$ tổng quát, cần tính giá trị của $G(pn)$. Điều này chia tiếp thành hai trường hợp. Khi $p\perp n$, vì $G$ là hàm nhân tính nên
    
    $$
    G(pn) = G(p)G(n).
    $$
    
    Ngược lại, khi $p\mid n$, đặt $n=p^em$ với $p\perp m$, ta có
    
    $$
    \begin{aligned}
    G(pn) &= G(p^{e+1})G(m)\\
    &= G(p^e)G(m) + (p^{2e+2} - p^{2e+1})G(m)\\
    &= G(n) + (p^{2e+2} - p^{2e+1})G(m).
    \end{aligned}
    $$
    
    Kiểm chứng trực tiếp cho thấy biểu thức này cũng đúng với trường hợp $p\perp n$ (tức $e=0$). Còn khi $p\mid n$, ta còn có
    
    $$
    G(n) - G\left(\dfrac{n}{p}\right) = (p^{2e}-p^{2e-1})G(m).
    $$
    
    Thay vào biểu thức trên, thu được
    
    $$
    G(pn) = G(n) + p^2\left(G(n) - G\left(\dfrac{n}{p}\right)\right).
    $$
    
    Điều này làm đơn giản hóa phép tính trong phần sàng tuyến tính. Tất nhiên, phép biến đổi này không bắt buộc; đối với các hàm nhân tính không có tính chất đặc biệt, chỉ cần sử dụng trực tiếp $G(pn)=G(p^{e+1})G(m)$ là có thể hoàn thành việc tính toán bằng sàng tuyến tính.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/mobius/mobius_2.cpp"
    ```

???+ example "[BZOJ 2154 \[Đội tuyển quốc gia\] Bảng số của Crash](https://hydro.ac/p/bzoj-P2154)"
    Tính giá trị:
    
    $$
    \sum_{i=1}^n\sum_{j=1}^m\operatorname{lcm}(i,j)\mod{20101009}.
    $$
    
    Giới hạn dữ liệu: $1\le n,m\le 10^7$.

??? note "Lời giải"
    Trong quá trình biến đổi tạm bỏ qua modulo. Đặt
    
    $$
    f(n,m) = \sum_{i=1}^n\sum_{j=1}^m\operatorname{lcm}(i,j).
    $$
    
    Vẫn chuyển bội chung nhỏ nhất thành ước chung lớn nhất, duyệt ước chung và áp dụng quy trình xử lý chuẩn, ta thu được
    
    $$
    \begin{aligned}
    f(n,m)
    &= \sum_k\sum_{i=1}^n\sum_{j=1}^m\dfrac{ij}{k}[\gcd(i,j)=k] \\
    &= \sum_k\sum_{i=1}^{\lfloor n/k\rfloor}\sum_{j=1}^{\lfloor m/k\rfloor} kij[\gcd(i,j)=1]\\
    &= \sum_k\sum_{i=1}^{\lfloor n/k\rfloor}\sum_{j=1}^{\lfloor m/k\rfloor} kij\sum_d\mu(d)[d\mid i][d\mid j]\\
    &= \sum_kk\sum_d\mu(d)\left(\sum_{i=1}^{\lfloor n/k\rfloor}i[d\mid i]\right)\left(\sum_{j=1}^{\lfloor m/k\rfloor}j[d\mid j]\right).
    \end{aligned}
    $$
    
    Một lần nữa, tổng được tách rời đối với $i$ và $j$. Trước tiên tính các tổng bên trong này, đưa ước ra ngoài (tức đặt $i=di'$), ta có
    
    $$
    \sum_{i=1}^{\lfloor n/k\rfloor}i[d\mid i] = d\sum_{i=1}^{\lfloor\lfloor n/k\rfloor/d\rfloor}i = dG\left(\left\lfloor\dfrac{\lfloor n/k\rfloor}{d}\right\rfloor\right) = dG\left(\left\lfloor\dfrac{n}{kd}\right\rfloor\right).
    $$
    
    Trong đó, $G(n)=\dfrac{1}{2}n(n+1)$ là tổng cấp số cộng, dấu bằng cuối cùng sử dụng tính chất của [hàm phần nguyên dưới](./basic.md#hàm-làm-tròn). Tương tự một cách đối xứng cho tổng còn lại. Thay ngược lại vào biểu thức trước đó, ta có
    
    $$
    f(n,m) = \sum_k k\sum_{d}\mu(d)d^2G\left(\left\lfloor\dfrac{n}{kd}\right\rfloor\right)G\left(\left\lfloor\dfrac{m}{kd}\right\rfloor\right).
    $$
    
    Giống như trường hợp trước, đối với dạng biểu thức duyệt ước chung như vậy, thường đều cần duyệt tích $\ell = kd$, rồi lại hoán đổi thứ tự lấy tổng:
    
    $$
    f(n,m) = \sum_{\ell}\left(\sum_{d\mid\ell}\mu(d)d\ell\right)G\left(\left\lfloor\dfrac{n}{\ell}\right\rfloor\right)G\left(\left\lfloor\dfrac{m}{\ell}\right\rfloor\right).
    $$
    
    Đặt
    
    $$
    F(\ell) = \sum_{d\mid\ell}\mu(d)d\ell.
    $$
    
    Đây là tích của hàm nhân tính $\ell$ và hàm nhân tính $\sum_{d\mid\ell}\mu(d)d$, nên cũng là hàm nhân tính, có thể tiền xử lý trực tiếp bằng sàng tuyến tính và tiền xử lý mảng cộng dồn của nó. Sau đó, có thể dùng chia khối số học để tính giá trị của $f(n,m)$. Tổng độ phức tạp thời gian là $O(\min\{n,m\})$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/mobius/mobius_3.cpp"
    ```

Bài tập ví dụ tiếp theo khá đặc biệt, cần chuyển đổi hàm số lượng ước của một tích.

???+ example "[LOJ 2185. \[SDOI2015\] Tổng số lượng ước](https://loj.ac/problem/2185)"
    Có $T$ bộ test. Với mỗi bộ test, tính giá trị:
    
    $$
    \sum_{i=1}^n\sum_{j=1}^m\sigma_0(ij).
    $$
    
    Trong đó, $\sigma_0(n)=\sum_{d \mid n}1$ biểu thị số lượng ước của $n$.
    
    Giới hạn dữ liệu: $1\le n,m,T\le 5\times 10^4$.

??? note "Lời giải"
    Điểm khó của bài toán này nằm ở việc chuyển đổi $\sigma_0(ij)$ sang biểu thức liên quan đến ước chung lớn nhất. Vì $\sigma_0$ là hàm nhân tính, trước tiên có thể xét trường hợp lũy thừa nguyên tố. Với số nguyên tố $p$ và các số mũ không âm $e_1,e_2$, đặt $i=p^{e_1},~j=p^{e_2}$, ta có
    
    $$
    \sigma_0(ij) = 1 + e_1 + e_2 = \sum_{x\mid i}\sum_{y\mid j}[x\perp y].
    $$
    
    Đối với trường hợp tổng quát, đặt $i=\prod_p i_p$ và $j=\prod_p j_p$, trong đó $i_p,j_p$ lần lượt là các thừa số lũy thừa nguyên tố ứng với $p$ trong phân tích thừa số nguyên tố của $i,j$. Suy ra, ta có
    
    $$
    \sigma_0(ij) = \prod_p\sigma_0(i_pj_p)= \prod_p\sum_{x_p\mid i_p}\sum_{y_p\mid j_p}[x_p\perp y_p].
    $$
    
    Nhận thấy rằng, việc duyệt các ước $x_p$ của mỗi thừa số lũy thừa nguyên tố $i_p$ của $i$ tương đương với việc duyệt ước $x$ của $i$ rồi phân tích ra tất cả các thừa số lũy thừa nguyên tố $x_p$; tương tự cho $j$. Do đó, sử dụng tính chất phân phối của phép nhân, biểu thức này trở thành
    
    $$
    \sigma_0(ij) = \sum_{x\mid i}\sum_{y\mid j}\prod_p[x_p\perp y_p] = \sum_{x\mid i}\sum_{y\mid j}[x\perp y].
    $$
    
    Bước cuối cùng sử dụng kết luận: $x\perp y$ khi và chỉ khi với mọi ước nguyên tố $p$, đều có $x_p\perp y_p$.
    
    Sau khi thu được biểu thức này, có thể áp dụng quy trình xử lý chuẩn:
    
    $$
    \begin{aligned}
    \sigma_0(ij) 
    &= \sum_{x\mid i}\sum_{y\mid j}[x\perp y]\\
    &= \sum_{x\mid i}\sum_{y\mid j}\sum_d\mu(d)[d\mid x][d\mid y]\\
    &= \sum_d\mu(d)\left(\sum_{x}[d\mid x\mid i]\right)\left(\sum_{y}[d\mid y\mid j]\right)\\
    &= \sum_d\mu(d)[d\mid i][d\mid j]\sigma_0\left(\dfrac{i}{d}\right)\sigma_0\left(\dfrac{j}{d}\right).
    \end{aligned}
    $$
    
    Ý nghĩa của bước suy ra cuối cùng là: hàm chỉ nhận giá trị khác không khi $d\mid i$ và $d\mid j$, và khi đó, việc duyệt $x$ thỏa mãn $d\mid x\mid i$ tương đương với việc duyệt ước $\dfrac{x}{d}$ của $\dfrac{i}{d}$, tương tự cho việc duyệt $y$ thỏa mãn $d\mid y\mid j$.
    
    Thay biểu thức này ngược lại vào biểu thức ban đầu và hoán đổi thứ tự lấy tổng:
    
    $$
    \begin{aligned}
    f(n,m)
    &= \sum_{i=1}^n\sum_{j=1}^m\sigma_0(ij)\\
    &= \sum_{i=1}^n\sum_{j=1}^m\sum_d\mu(d)[d\mid i][d\mid j]\sigma_0\left(\dfrac{i}{d}\right)\sigma_0\left(\dfrac{j}{d}\right)\\
    &= \sum_d\mu(d)\left(\sum_{i=1}^n[d\mid i]\sigma_0\left(\dfrac{i}{d}\right)\right)\left(\sum_{j=1}^m[d\mid j]\sigma_0\left(\dfrac{j}{d}\right)\right)\\
    &= \sum_d\mu(d)\left(\sum_{i=1}^{\lfloor n/d\rfloor}\sigma_0(i)\right)\left(\sum_{j=1}^{\lfloor m/d\rfloor}\sigma_0(j)\right).
    \end{aligned}
    $$
    
    Đặt $G(n)=\sum_{i=1}^n\sigma_0(i)$, ta có
    
    $$
    f(n,m)=\sum_{d}\mu(d)G\left(\left\lfloor\dfrac{n}{d}\right\rfloor\right)G\left(\left\lfloor\dfrac{m}{d}\right\rfloor\right).
    $$
    
    Biểu thức này có thể giải bằng chia khối số học. Chỉ cần tiền xử lý mảng cộng dồn của $\mu(n)$ và $\sigma_0(n)$ là được. Tổng độ phức tạp thời gian là $O(N+T\sqrt{N})$, trong đó $N$ là cận trên của $n,m$, và $T$ là số bộ test.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/mobius/mobius_4.cpp"
    ```

Bài tập ví dụ cuối cùng minh họa cách áp dụng phiên bản phép nhân của nghịch đảo Möbius.

???+ example "[Luogu P5221 Product](https://www.luogu.com.cn/problem/P5221)"
    Tính giá trị:
    
    $$
    \prod_{i=1}^n\prod_{j=1}^n\dfrac{\operatorname{lcm}(i,j)}{\gcd(i,j)}\pmod{104857601}.
    $$
    
    Giới hạn dữ liệu: $1\le n\le 1\times 10^6$.

??? note "Lời giải 1"
    Trong quá trình biến đổi tạm bỏ qua modulo. Đặt
    
    $$
    f(n) = \prod_{i=1}^n\prod_{j=1}^n\dfrac{\operatorname{lcm}(i,j)}{\gcd(i,j)}.
    $$
    
    Vẫn chuyển bội chung nhỏ nhất thành ước chung lớn nhất:
    
    $$
    f(n) = \prod_{i=1}^n\prod_{j=1}^n\dfrac{ij}{(\gcd(i,j))^2}.
    $$
    
    Chú ý rằng tích của các thừa số này độc lập với nhau, có thể tính riêng biệt. Đặt
    
    $$
    g(n) = \prod_{i=1}^n\prod_{j=1}^n\gcd(i,j).
    $$
    
    Biểu thức ban đầu bằng:
    
    $$
    f(n) = \dfrac{(n!)^{2n}}{g(n)^2}.
    $$
    
    Trọng tâm là giải quyết bài toán tính $g(n)$. Quy trình xử lý đối với nó tương tự như mô tả ở trên, nhưng cần chuyển sang phiên bản phép nhân tương ứng. Trước tiên, duyệt và đưa ước chung ra ngoài:
    
    $$
    \begin{aligned}
    g(n) &= \prod_k\prod_{i=1}^n\prod_{j=1}^nk\uparrow[\gcd(i,j)=k]\\
    &= \prod_k\prod_{i=1}^{\lfloor n/k\rfloor}\prod_{j=1}^{\lfloor n/k\rfloor}k\uparrow[\gcd(i,j)=1].
    \end{aligned}
    $$
    
    Trong đó, $a\uparrow b=a^b$ là ký hiệu mũi tên Knuth. Sau đó, thay $[\gcd(i,j)=1]=\sum_d\mu(d)[d\mid i][d\mid j]$, và chuyển tổng trên số mũ thành tích của các lũy thừa, thu được:
    
    $$
    g(n) = \prod_k\prod_d\prod_{i=1}^{\lfloor n/k\rfloor}\prod_{j=1}^{\lfloor n/k\rfloor}k\uparrow(\mu(d)[d\mid i][d\mid j]).
    $$
    
    Tiếp tục đưa thừa số ra ngoài (tức đặt $i=di'$, $j=dj'$), và áp dụng tính chất của [hàm phần nguyên dưới](./basic.md#hàm-làm-tròn), ta thu được:
    
    $$
    g(n) = \prod_k\prod_d\prod_{i=1}^{\lfloor n/(kd)\rfloor}\prod_{j=1}^{\lfloor n/(kd)\rfloor}k\uparrow\mu(d).
    $$
    
    Sau đó tách tích liên quan đến $i,j$, nhận thấy trong biểu thức nhân không chứa $i,j$, do đó nó tương đương với việc lấy lũy thừa của biểu thức nhân:
    
    $$
    g(n) = \prod_k\prod_d k\uparrow\left(\mu(d)\left\lfloor\dfrac{n}{kd}\right\rfloor^2\right).
    $$
    
    Vì trước đó đã duyệt ước chung, nên đối với biểu thức này cần hoán đổi thứ tự lấy tích một lần nữa. Đặt $\ell = kd$, ta có:
    
    $$
    \begin{aligned}
    g(n) &= \prod_{\ell}\prod_{d\mid\ell}\left(\dfrac{\ell}{d}\right)\uparrow\left(\mu(d)\left\lfloor\dfrac{n}{\ell}\right\rfloor^2\right)\\
    &= \prod_\ell\left(\prod_{d\mid\ell}\left(\dfrac{\ell}{d}\right)\uparrow\mu(d)\right)\uparrow\left\lfloor\dfrac{n}{\ell}\right\rfloor^2.
    \end{aligned}
    $$
    
    Đặt
    
    $$
    F(n) = \prod_{d\mid n}\left(\dfrac{n}{d}\right)\uparrow\mu(d).
    $$
    
    Dễ thấy đây là nghịch đảo Möbius dạng tích của $\tilde F(n)=n$. Ngay cả khi không biết biểu thức của nó, cũng có thể áp dụng phương pháp [Sai phân Dirichlet](#tổng-tiền-tố-dirichlet) để tiền xử lý trong thời gian $O(n\log\log n)$. Tất nhiên, do dạng của $\tilde F(n)$ rất đơn giản, biểu thức của $F(n)$ có thể tính trực tiếp:
    
    $$
    F(n) = 
    \begin{cases}
    p, & n = p^e,~p\in\mathbf P,~e\in\mathbf N_+, \\
    1, &\text{otherwise}.
    \end{cases}
    $$
    
    [Hàm von Mangoldt](#nghịch-đảo-möbius) chính là logarit tự nhiên của nó. Sau khi có giá trị của $F(n)$, áp dụng trực tiếp chia khối số học phiên bản phép nhân là có thể tính được giá trị của $g(n)$ trong thời gian $O(\sqrt{n})$, từ đó tính được giá trị của $f(n)$. Tổng độ phức tạp thời gian là $O(n)$.
    
    Điều đáng chú ý là khi tính toán liên quan đến phép nhân, thường cần dùng đến [Định lý Euler](./fermat.md), do đó modulo dùng để lấy dư ở phần số mũ không giống với modulo mà đề bài cho.

??? note "Lời giải 2"
    Điểm khó trong việc biến đổi phiên bản phép nhân nằm ở sự kém quen thuộc với việc xử lý tích và lũy thừa, vì vậy, đối với loại bài toán này, cũng có thể lấy logarit trước rồi mới biến đổi. Với bài toán này, chỉ xét phép biến đổi của $g(n)$. Sau khi lấy logarit nó, ta có:
    
    $$
    \log g(n) = \sum_{i=1}^n\sum_{j=1}^n\log\gcd(i,j).
    $$
    
    Đối với loại biểu thức có chứa ước chung lớn nhất này, áp dụng trực tiếp quy trình biến đổi chuẩn, ta thu được:
    
    $$
    \begin{aligned}
    \log g(n) 
    &= \sum_k\log k\sum_{i=1}^n\sum_{j=1}^n[\gcd(i,j)=k]\\
    &= \sum_k\log k\sum_{i=1}^{\lfloor n/k\rfloor}\sum_{j=1}^{\lfloor n/k\rfloor}[\gcd(i,j)=1]\\
    &= \sum_k\log k\sum_d\mu(d)\left(\sum_{i=1}^{\lfloor n/k\rfloor}[d\mid i]\right)\left(\sum_{j=1}^{\lfloor n/k\rfloor}[d\mid j]\right)\\
    &= \sum_k\log k\sum_d\mu(d)\left\lfloor\dfrac{n}{kd}\right\rfloor^2\\
    &= \sum_{\ell}\left(\sum_{d\mid\ell}\mu(d)\log\dfrac{\ell}{d}\right)\left\lfloor\dfrac{n}{\ell}\right\rfloor^2\\
    &= \sum_{\ell}\Lambda(\ell)\left\lfloor\dfrac{n}{\ell}\right\rfloor^2.
    \end{aligned}
    $$
    
    Trong đó, $\Lambda(n)$ là [hàm von Mangoldt](#nghịch-đảo-möbius). Lấy lũy thừa kết quả biến đổi này, ta thu được kết quả của Lời giải 1.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/mobius/mobius_5.cpp"
    ```

## Bài tập luyện tập

-   [Luogu P3312 \[SDOI2014\] 数表](https://www.luogu.com.cn/problem/P3312)
-   [Luogu P3700 \[CQOI2017\] 小 Q 的表格](https://www.luogu.com.cn/problem/P3700)
-   [Luogu P3704 \[SDOI2017\] 数字表格](https://www.luogu.com.cn/problem/P3704)
-   [Luogu P3768 简单的数学题](https://www.luogu.com.cn/problem/P3768)
-   [Luogu P4464 \[国家集训队\] JZPKIL](https://www.luogu.com.cn/problem/P4464)
-   [Luogu P4619 \[SDOI2018\] 旧试题](https://www.luogu.com.cn/problem/P4619)
-   [Luogu P5518 \[MtOI2019\] 幽灵乐团](https://www.luogu.com.cn/problem/P5518)
-   [Luogu P6222 简单题 加强版](https://www.luogu.com.cn/problem/P6222)
-   [Luogu P6825「EZEC-4」求和](https://www.luogu.com.cn/problem/P6825)
-   [Luogu P7486「Stoi2031」彩虹](https://www.luogu.com.cn/problem/P7486)
-   [AtCoder Grand Contest 038 C - LCMs](https://atcoder.jp/contests/agc038/tasks/agc038_c)
-   [Codeforces 1139 D. Steps to One](https://codeforces.com/problemset/problem/1139/D)

## Tài liệu tham khảo

-   [Möbius function - Wikipedia](https://en.wikipedia.org/wiki/M%C3%B6bius_function)
-   [Möbius inversion formula - Wikipedia](https://en.wikipedia.org/wiki/M%C3%B6bius_inversion_formula)
-   [Von Mangoldt function - Wikipedia](https://en.wikipedia.org/wiki/Von_Mangoldt_function)
-   [algocode 算法博客](https://web.archive.org/web/20190523150159/https://algocode.net/2018/04/18/20180418-KB-Mobius-Inversion-Formula/)
