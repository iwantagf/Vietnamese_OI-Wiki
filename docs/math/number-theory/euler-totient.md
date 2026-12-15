author: iamtwz, Chrogeek, Enter-tainer, StudyingFather, aofall, CCXXXI, CoelacanthusHex, frank-xjh, Great-designer, greyqz, guodong2005, henrytbtrue, Ir1d, kZime, lihaoyu1234, Marcythm, MegaOwIer, Menci, nalemy, orzAtalod, ouuan, Persdre, segment-tree, ShaoChenHeng, shuzhouliu, sshwy, Struggler-q, Tiphereth-A, TrisolarisHD, Xeonacid, yuhuoji

## Định nghĩa

Hàm phi Euler (Euler's totient function), ký hiệu là $\varphi(n)$, biểu thị số lượng các số nguyên dương nhỏ hơn hoặc bằng $n$ và nguyên tố cùng nhau với $n$.

Ví dụ $\varphi(1) = 1$.

Khi $n$ là số nguyên tố, hiển nhiên ta có $\varphi(n) = n - 1$.

## Tính chất

-   Hàm phi Euler là [hàm nhân tính](./basic.md#hàm-nhân-tính).

    Tức là với mọi số nguyên $a, b$ thỏa mãn $\gcd(a, b) = 1$, ta có $\varphi(ab) = \varphi(a)\varphi(b)$.

    Đặc biệt, khi $n$ là số lẻ thì $\varphi(2n) = \varphi(n)$.

    Phần chứng minh xem tại [Phép hợp của hệ thặng dư](./basic.md#hợp-thành-của-hệ-thặng-dư).

-   $n = \sum_{d \mid n}{\varphi(d)}$.

    ???+ note "Chứng minh"
        Có thể suy ra bằng kiến thức liên quan đến [Nghịch đảo Möbius](./mobius.md).
        
        Cũng có thể xét như sau: nếu $\gcd(k, n) = d$, thì $\gcd(\dfrac{k}{d},\dfrac{n}{d}) = 1, ( k \le n )$.
        
        Nếu ta đặt $f(x)$ là số lượng các số có $\gcd(k, n) = x$, thì $n = \sum_{i = 1}^n{f(i)}$.
        
        Theo chứng minh trên, ta nhận thấy $f(x) = \varphi(\dfrac{n}{x})$, từ đó $n = \sum_{d \mid n}\varphi(\dfrac{n}{d})$. Nhận thấy ước số $d$ và $\dfrac{n}{d}$ có tính đối xứng, nên biểu thức trên trở thành $n = \sum_{d \mid n}\varphi(d)$.

-   Nếu $n = p^k$, trong đó $p$ là số nguyên tố, thì $\varphi(n) = p^k - p^{k - 1}$.
    (Suy ra trực tiếp từ định nghĩa)

-   Theo định lý cơ bản của số học (phân tích thừa số nguyên tố duy nhất), đặt $n = \prod_{i=1}^{s}p_i^{k_i}$, trong đó $p_i$ là các số nguyên tố, ta có $\varphi(n) = n \times \prod_{i = 1}^s{\dfrac{p_i - 1}{p_i}}$.

    ???+ note "Chứng minh"
        -   Bổ đề: Cho $p$ là một số nguyên tố bất kỳ, khi đó $\varphi(p^k)=p^{k-1}\times(p-1)$.
        
            Chứng minh: Hiển nhiên trong tất cả các số từ $1$ đến $p^k$, ngoại trừ $p^{k-1}$ bội của $p$ ra thì các số còn lại đều nguyên tố cùng nhau với $p^k$, do đó $\varphi(p^k)=p^k-p^{k-1}=p^{k-1}\times(p-1)$, điều phải chứng minh.
        
        Tiếp theo ta chứng minh $\varphi(n) = n \times \prod_{i = 1}^s{\dfrac{p_i - 1}{p_i}}$. Từ định lý phân tích thừa số nguyên tố duy nhất và tính nhân tính của hàm $\varphi(x)$, ta có
        
        $$
        \begin{aligned}
            \varphi(n) &= \prod_{i=1}^{s} \varphi(p_i^{k_i}) \\
            &= \prod_{i=1}^{s} (p_i-1)\times {p_i}^{k_i-1}\\
            &=\prod_{i=1}^{s} {p_i}^{k_i} \times(1 - \frac{1}{p_i})\\
            &=n~ \prod_{i=1}^{s} (1- \frac{1}{p_i})
            &\square
        \end{aligned}
        $$

-   Với mọi số nguyên dương $m, n$, $\varphi(mn)\varphi(\gcd(m,n))=\varphi(m)\varphi(n)\gcd(m,n)$.

    Có thể tính trực tiếp từ tính chất ngay phía trên.

## Cài đặt

Nếu chỉ cần tính giá trị hàm phi Euler của một số, ta có thể tính trực tiếp theo định nghĩa ngay trong lúc phân tích thừa số nguyên tố. Quá trình này có thể tối ưu bằng thuật toán [Pollard Rho](./pollard-rho.md).

???+ note "Cài đặt tham khảo"
    === "C++"
        ```cpp
        #include <cmath>
        
        int euler_phi(int n) {
          int ans = n;
          for (int i = 2; i * i <= n; i++)
            if (n % i == 0) {
              ans = ans / i * (i - 1);
              while (n % i == 0) n /= i;
            }
          if (n > 1) ans = ans / n * (n - 1);
          return ans;
        }
        ```
    
    === "Python"
        ```python
        import math
        
        
        def euler_phi(n):
            ans = n
            for i in range(2, math.isqrt(n) + 1):
                if n % i == 0:
                    ans = ans // i * (i - 1)
                    while n % i == 0:
                        n = n // i
            if n > 1:
                ans = ans // n * (n - 1)
            return ans
        ```

Nếu cần tính giá trị hàm phi Euler của nhiều số, ta có thể dùng sàng nguyên tố tuyến tính sẽ được đề cập ở phần sau.

Xem chi tiết: [Tính hàm phi Euler bằng sàng nguyên tố](./sieve.md#sàng-hàm-phi-euler)

## Ứng dụng

Hàm phi Euler thường được dùng để rút gọn tổng của một dãy ước chung lớn nhất. Một số bài viết trong nước (Trung Quốc) gọi kỹ thuật này là **Nghịch đảo Euler** (Euler Inversion)[^1].

Thay $n=\gcd(a,b)$ vào kết luận

$$
n=\sum_{d \mid n}\varphi(d)
$$

ta có

$$
\gcd(a,b) = \sum_{d \mid \gcd(a,b)}\varphi(d) = \sum_d [d \mid a][d \mid b]\varphi(d),
$$

trong đó $[\cdot]$ là dấu ngoặc Iverson. Lấy tổng biểu thức trên, ta thu được

$$
\sum_{i=1}^n\gcd(i,n)=\sum_{d}\sum_{i=1}^n[d \mid i][d \mid n]\varphi(d)=\sum_d\left\lfloor\frac{n}{d}\right\rfloor[d \mid n]\varphi(d)=\sum_{d \mid n}\left\lfloor\frac{n}{d}\right\rfloor\varphi(d).
$$

Nhận xét mấu chốt ở đây là $\sum_{i=1}^n[d \mid i]=\lfloor\frac{n}{d}\rfloor$, tức là số lượng các số $i$ trong đoạn từ $1$ đến $n$ chia hết cho $d$ là $\lfloor\frac{n}{d}\rfloor$.

Sử dụng công thức này, ta có thể duyệt qua các ước số để tính tổng. Khi có nhiều truy vấn, có thể tiền xử lý mảng cộng dồn (Prefix Sum) của hàm phi Euler rồi dùng chia khối số học (Number Theory Blocking) để truy vấn.

???+ note "[GCD SUM](https://www.luogu.com.cn/problem/P2398)"
    Cho $n\le 100000$, tính
    
    $$
    \sum_{i=1}^n\sum_{j=1}^n\gcd(i,j).
    $$
    
    ??? note "Ý tưởng"
        Làm tương tự như phép biến đổi ở trên, ta suy ra được
        
        $$
        \sum_{i=1}^n\sum_{j=1}^n\gcd(i,j) = \sum_{d=1}^n\left\lfloor\frac{n}{d}\right\rfloor^2\varphi(d).
        $$
        
        Lúc này ta cần duyệt từ $1$ đến $n$ để tính hàm phi Euler; sử dụng sàng tuyến tính là có thể thu được đáp án trong $O(n)$.

## Định lý Euler

Một định lý gắn liền với hàm phi Euler chính là định lý Euler. Nội dung phát biểu như sau:

Nếu $\gcd(a, m) = 1$, thì $a^{\varphi(m)} \equiv 1 \pmod{m}$.

### Định lý Euler mở rộng

Ngoài ra còn có định lý Euler mở rộng, dùng để xử lý trường hợp $a$ và $m$ tổng quát.

$$
a^b\equiv
\begin{cases}
a^{b\bmod\varphi(m)},\,&\gcd(a,\,m)=1\\
a^b,&\gcd(a,\,m)\ne1,\,b<\varphi(m)\\
a^{b\bmod\varphi(m)+\varphi(m)},&\gcd(a,\,m)\ne1,\,b\ge\varphi(m)
\end{cases}
\pmod m
$$

Phần chứng minh và bài tập xem chi tiết tại [Định lý Euler](./fermat.md).

## Bài tập

-   [SPOJ ETF. Euler Totient Function](http://www.spoj.com/problems/ETF/)
-   [UVa 10179. Irreducible Basic Fractions](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1120)
-   [UVa 10299. Relatives](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1240)
-   [UVa 11327. Enumerating Rational Numbers](http://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=2302)
-   [TIMUS 1673. Admission to Exam](http://acm.timus.ru/problem.aspx?space=1&num=1673)
-   [Luogu P1390 Tổng ước chung lớn nhất (公约数的和)](https://www.luogu.com.cn/problem/P1390)
-   [Luogu P2155 \[SDOI2008\] Nỗi trăn trở của công chúa Salad (沙拉公主的困惑)](https://www.luogu.com.cn/problem/P2155)
-   [Luogu P2568 GCD](https://www.luogu.com.cn/problem/P2568)

## Tài liệu tham khảo và chú thích

[^1]: Cách gọi này không xuất hiện trong các tạp chí học thuật hay diễn đàn quốc tế, cần lưu ý khi sử dụng.
