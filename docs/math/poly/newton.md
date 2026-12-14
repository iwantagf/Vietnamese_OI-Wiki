## Mô tả

Cho đa thức $G\left(x, y\right)$, biết đa thức $f\left(x\right)$ thỏa mãn:

$$
G\left(x, f\left(x\right)\right)\equiv 0\pmod{x^{n}}
$$

và tồn tại giá trị $f_1$ sao cho $G\left(x, y\right)$ thỏa mãn các điều kiện sau:

-   $G(0, f_1) = 0$;
-   $\dfrac{\partial G}{\partial y}(0, f_1) \neq 0$.

Tìm $f\left(x\right)$ theo modulo $x^{n}$.

## Newton's Method

Ta sử dụng phương pháp nhân đôi.

Trước hết khi $n=1$, nghiệm của $\left[x^{0}\right]G\left(x, f\left(x\right)\right)=0$ cần được tìm riêng, giá trị $f_1$ trong giả thiết chính là một nghiệm.

Giả sử hiện tại đã thu được nghiệm $f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)$ theo modulo $x^{\left\lceil\frac{n}{2}\right\rceil}$, cần tìm nghiệm $f\left(x\right) = f_n\left(x\right)$ theo modulo $x^{n}$.

Thực hiện khai triển Taylor của $G\left(x, f(x)\right)$ theo $f(x)$ tại $f(x)=f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)$, ta có:

$$
\sum_{i=0}^{+\infty}\frac{\frac{\partial^i G}{\partial y^i}\left(x, f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)}{i!}\left(f\left(x\right)-f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)^{i}\equiv 0\pmod{x^{n}}
$$

Vì hạng tử khác $0$ có bậc thấp nhất của $f\left(x\right)-f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)$ có bậc ít nhất là $\left\lceil\frac{n}{2}\right\rceil$, nên ta có:

$$
\forall 2\leqslant i:\left(f\left(x\right)-f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)^{i}\equiv 0\pmod{x^{n}}
$$

Suy ra:

$$
\begin{aligned}
\sum_{i=0}^{+\infty}\frac{\frac{\partial^i G}{\partial y^i}\left(x, f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)}{i!}\left(f\left(x\right)-f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)^{i}&\equiv G\left(x, f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)+\frac{\partial G}{\partial y}\left(x, f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)\left[f\left(x\right)-f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right]\\
&\equiv 0\pmod{x^{n}}
\end{aligned}
$$

$$
f_n\left(x\right)\equiv f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)-\frac{G\left(x, f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)}{\frac{\partial G}{\partial y}\left(x, f_{\left\lceil\frac{n}{2}\right\rceil}\left(x\right)\right)}\pmod{x^{n}}
$$

Hoặc:

$$
f_{2n}\left(x\right)\equiv f_n\left(x\right)-\frac{G\left(x, f_n\left(x\right)\right)}{\frac{\partial G}{\partial y}\left(x, f_n\left(x\right)\right)}\pmod{x^{2n}}
$$

## Ví dụ

### [Nghịch đảo đa thức](./elementary-func.md#nghịch-đảo-đa-thức)

Đặt hàm đã cho là $h\left(x\right)$, ta có:

$$
G\left(x, y\right)=\frac{1}{y}-h\left(x\right)
$$

Áp dụng Newton's Method ta thu được:

$$
\begin{aligned}
    f_{2n}\left(x\right)&\equiv f_{n}\left(x\right)-\frac{1/f_{n}\left(x\right)-h\left(x\right)}{-1/f_{n}^{2}\left(x\right)}&\pmod{x^{2n}}\\
    &\equiv 2f_{n}\left(x\right)-f_{n}^{2}\left(x\right)h\left(x\right)&\pmod{x^{2n}}
\end{aligned}
$$

Độ phức tạp thời gian:

$$
T\left(n\right)=T\left(\frac{n}{2}\right)+O\left(n\log{n}\right)=O\left(n\log{n}\right)
$$

### [Căn bậc hai đa thức](./elementary-func.md#khai-căn-đa-thức)

Đặt hàm đã cho là $h\left(x\right)$, ta có:

$$
G\left(x, y\right)=y^{2}-h\left(x\right)\equiv 0
$$

Áp dụng Newton's Method ta thu được:

$$
\begin{aligned}
    f_{2n}\left(x\right)&\equiv f_{n}\left(x\right)-\frac{f_{n}^{2}\left(x\right)-h\left(x\right)}{2f_{n}\left(x\right)}&\pmod{x^{2n}}\\
    &\equiv\frac{f_{n}^{2}\left(x\right)+h\left(x\right)}{2f_{n}\left(x\right)}&\pmod{x^{2n}}
\end{aligned}
$$

Độ phức tạp thời gian:

$$
T\left(n\right)=T\left(\frac{n}{2}\right)+O\left(n\log{n}\right)=O\left(n\log{n}\right)
$$

### [Hàm mũ đa thức](./elementary-func.md#hàm-logarit--hàm-mũ-đa-thức)

Đặt hàm đã cho là $h\left(x\right)$, ta có:

$$
G\left(x, y\right)=\ln{y}-h\left(x\right)
$$

Áp dụng Newton's Method ta thu được:

$$
\begin{aligned}
    f_{2n}\left(x\right)&\equiv f_{n}\left(x\right)-\frac{\ln{f_{n}\left(x\right)}-h\left(x\right)}{1/f_{n}\left(x\right)}&\pmod{x^{2n}}\\
    &\equiv f_{n}\left(x\right)\left(1-\ln{f_{n}\left(x\right)+h\left(x\right)}\right)&\pmod{x^{2n}}
\end{aligned}
$$

Độ phức tạp thời gian:

$$
T\left(n\right)=T\left(\frac{n}{2}\right)+O\left(n\log{n}\right)=O\left(n\log{n}\right)
$$

## Minh họa tính tay

Để thuận tiện cho việc hiểu rõ hơn, dưới đây là một vài ví dụ minh họa quy trình của thuật toán.

### Căn bậc hai của đa thức phức theo modulo đa thức

Giả sử $h$ là một đa thức phức không chia hết cho $x$ (có hạng tử hằng số), tìm căn bậc hai của nó theo modulo $x^n$.

Ta có phương trình:

$$
G\left(f(x)\right) = f^2(x)-h(x) \equiv 0\pmod{x^{n}}
$$

Khai triển Taylor cho $G$ ta được biểu thức dưới đây. Lưu ý ở đây là khai triển theo $f$, nên các đạo hàm đều là đạo hàm riêng theo $f$, còn $x$ ở đây được coi như hằng số.

$$
G(f(x)) = \sum_{i=0}^{+\infty}\frac{G^{\left(i\right)}\left(f_{0}(x)\right)}{i!}\left(f(x)-f_{0}(x)\right)^{i}
= G(f_0(x)) + 2f_0(x)(f(x)-f_0(x)) + (f(x)-f_0(x))^2
$$

Tính bằng phương pháp nhân đôi. Giả sử các kết quả trung gian trong quá trình nhân đôi là $f_0(x), f_1(x), \ldots, f_j(x)$, hay nói một cách chặt chẽ về mặt toán học thì $f_j(x)$ là một đa thức phức thỏa mãn $G(f_j(x))\equiv 0\pmod{x^{2^j}}$, và để đảm bảo tính duy nhất nó đồng thời thỏa mãn hai điều kiện sau:

-   bậc của $f_{j}(x)$ nhỏ hơn $x^{2^j}$ (tức nhỏ hơn $2^j$);
-   $f_{j+k}(x)-f_j(x)\equiv 0\pmod{x^{2^j}}$, với mọi $k$.

Thay $f_{j+1}(x)$ và $f_j(x)$ vào biểu thức trên ta có:

$$
G(f_{j+1}(x)) = G(f_j(x)) + 2f_j(f_{j+1}(x)-f_j(x)) + (f_{j+1}(x)-f_{j}(x))^2  \equiv 0 \pmod{x^{2^{j+1}}}
$$

Hiển nhiên $f_{j+1}(x)-f_j(x)$ chắc chắn là bội của $x^{2^j}$. Do đó thu được:

$$
f_{j+1}(x) \equiv f_j(x) - \frac{f_j^2(x)-h(x)}{2f_j(x)} \equiv \frac{f_j(x)^2 + h(x)}{2f_j(x)} \pmod{x^{2^{j+1}}}
$$

Nếu $f_j(x)$ tồn tại, thì $2f_j(x)$ không chia hết cho $x$ (có hạng tử hằng số), nên chắc chắn có nghịch đảo theo modulo $x^{2^{j+1}}$. Do đó dãy $f_0,f_1\ldots,f_j$ tồn tại khi và chỉ khi $f_0$ tồn tại. Đa thức phức $h(x)$ không chia hết cho $x$ chắc chắn tồn tại căn bậc hai theo modulo $x$, vì $h(x)$ lấy modulo $x$ chỉ là một số phức khác không thông thường, chắc chắn có hai căn bậc hai. Vì vậy có thể áp dụng thuật toán này cho mọi $h(x)$ có hạng tử hằng số.

Chọn $h(x)=x+1$ làm ví dụ tính toán như sau:

-   $f_0(x)=1$, $f_1(x)=\dfrac{1^2+x+1}{2\times 1}\mod x^2 = \dfrac{1}{2}x+1$, $f_2(x)=\dfrac{\left(\dfrac{1}{2}x+1\right)^2+x+1}{2\times \left(\dfrac{1}{2}x+1\right)}\mod x^4 = \dfrac{1}{16}x^3-\dfrac{1}{8}x^2+\dfrac{1}{2}x+1$, $\ldots$
-   $f_0(x)=-1$, $f_1(x)=\dfrac{(-1)^2+x+1}{2\times (-1)}\mod x^2 = -\dfrac{1}{2}x-1$, $\ldots$ (bằng số đối của dãy trước)

Có thể kiểm chứng cả hai đều là các dãy đa thức căn bậc hai modulo đúng.

### Căn bậc hai của số nguyên theo modulo lũy thừa số nguyên tố

Thuật toán lặp Newton cũng có thể mở rộng sang trường hợp số nguyên theo modulo lũy thừa của số nguyên tố.
Giả sử $h$ là một số nguyên "thuận tiện" không chia hết cho $3$ ("thuận tiện" nghĩa là "chắc chắn có nghiệm", điều kiện cụ thể sẽ nói ở phần sau). Giả sử cần tính căn bậc hai $f$ của $h$ theo modulo $3^n$. Ta có phương trình:

$$
G\left(f\right) = f^2-h \equiv 0\pmod{3^{n}}
$$

Khai triển Taylor cho $G$ ta được:

$$
G(f) = \sum_{i=0}^{+\infty}\frac{G^{\left(i\right)}\left(f_{0}\right)}{i!}\left(f-f_{0}\right)^{i}
= G(f_0) + 2f_0(f-f_0) + (f-f_0)^2
$$

Tính bằng phương pháp nhân đôi. Giả sử các kết quả trung gian thu được trong quá trình nhân đôi là $f_0, f_1, \ldots, f_j$, hay nói một cách chặt chẽ thì $f_j$ là một số nguyên thỏa mãn $G(f_j)\equiv 0\pmod{3^{2^j}}$, và để đảm bảo tính duy nhất nó đồng thời thỏa mãn hai điều kiện sau:

-   $0 < f_{j} < 3^{2^j}$;
-   $f_{j+k}-f_j\equiv 0\pmod{3^{2^j}}$, với mọi $k$.

Thay $f_{j+1}$ và $f_j$ vào biểu thức trên ta có:

$$
G(f_{j+1}) = G(f_j) + 2f_j(f_{j+1}-f_j) + (f_{j+1}-f_{j})^2  \equiv 0 \pmod{3^{2^{j+1}}}
$$

Hiển nhiên $f_{j+1}-f_j$ chắc chắn là bội của $3^{2^j}$. Do đó thu được:

$$
f_{j+1} \equiv f_j - \frac{f_j^2-h}{2f_j} \equiv \frac{f_j^2 + h}{2f_j} \pmod{3^{2^{j+1}}}
$$

Nếu $f_j$ tồn tại, thì $2f_j$ không chia hết cho $3$, nên chắc chắn có nghịch đảo theo modulo $3^{2^{j+1}}$. Do đó dãy $f_0,f_1\ldots,f_j$ tồn tại khi và chỉ khi $f_0$ tồn tại. Số nguyên $h$ không chia hết cho $3$ hoặc không có căn bậc hai theo modulo $3$, hoặc có hai căn bậc hai. Vì vậy việc $h$ có căn bậc hai theo modulo $3$ là điều kiện duy nhất để toàn bộ thuật toán có thể chạy được.

Ở đây chọn $h=46$ để tính toán minh họa thực tế:

-   $f_0=1$, $f_1=\dfrac{1^2+46}{2\times 1}\mod 9 = 1$, $f_2=\dfrac{1^2+46}{2\times 1}\mod 81 = 64$, $f_3=\dfrac{64^2+46}{2\times 64}\mod 6561 = 955$, $\ldots$
-   $f_0=2$, $f_1=\dfrac{2^2+46}{2\times 2}\mod 9 = 8$, $f_2=\dfrac{8^2+46}{2\times 8}\mod 81 = 17$, $f_3=\dfrac{17^2+46}{2\times 17}\mod 6561 = 5606$, $\ldots$ (bằng số đối của dãy trước)

Có thể kiểm chứng cả hai đều là các dãy căn bậc hai modulo đúng.

## Chứng minh đại số

Mục này mở rộng phần trước, dùng ngôn ngữ đại số trừu tượng để chứng minh rằng chỉ cần $f$ thỏa mãn điều kiện nghiệm ban đầu, phương pháp Newton có thể cho ra nghiệm với mọi $n$, và có thể thu được toàn bộ các nghiệm.

### Chứng minh sự tồn tại nghiệm

???+ note "Bổ đề 1"
    Cho [miền nguyên](../algebra/ring-theory.md#miền-nguyên) $R$ có đa thức hoặc [chuỗi lũy thừa hình thức](../algebra/ring-theory.md#vành-chuỗi-lũy-thừa-hình-thức) $f(X) = \sum_{i\geq 0}a_iX^i$ và $r,p\in R$ sao cho $f(r)\in Rp$ (tức $r$ là nghiệm của $f(X)$ theo modulo $p$) và $f'(r)\in R$ khả nghịch theo modulo $p$. Ở đây $f'(X) := \sum_{i\geq 0}(i+1)a_{i+1}X^i$ là **đạo hàm hình thức** của $f(X)$. Khi đó $f\left(r-\dfrac{f(r)}{f'(r)}\right) \equiv 0\pmod {p^2}$.

??? note "Chứng minh"
    Với mọi $s\in R$,
    
    $$
    \begin{aligned}
    f(r+sp) &= \sum_{i\geq 0}a_i(r+sp)^i \\
    &= \sum_{i\geq 0}a_ir^i + sp\sum_{i\geq 1}ia_ir^{i-1} + s^2p^2\left(\ldots\right) \\
    &= f(r) + spf'(r) + s^2p^2\left(\frac{f''(r)}{2!} + \cdots\right),
    \end{aligned}
    $$
    
    nên
    
    $$
    f(r+sp) \in Rp^2 \iff f(r)+f'(r)sp \in Rp^2
    $$
    
    Vì $f(r)\in Rp$, và $f'(r)$ khả nghịch, nên chỉ cần chọn $sp = -\dfrac{f(r)}{f'(r)}$, ở đây $\dfrac{1}{f'(r)}$ là nghịch đảo theo modulo $p^2$. Vì $f'(r)$ khả nghịch theo modulo $p$, nên nó cũng chắc chắn tồn tại nghịch đảo theo modulo $p^2$: giả sử có $a,b,c\in R$ sao cho $af'(r) = bp+1$ và $f(r)=cp$, thì $\left(a^2f'(r)-2a\right)f'(r) = b^2p^2-1$, do đó có thể chọn $s=c(a^2f'(r)-2a)$.

Đối với vành đa thức $k[X]$ trên trường $k$, giả sử có $G(X, Y)\in k[X, Y]$ và $f_n\in k[X]$ sao cho $G(X, f_n(X))\in k[X]X^n$, khi đó áp dụng Bổ đề 1 sẽ thu được:

$$
G\left(X, f_n(X) - \frac{G(X, f_n(X))}{\frac{\partial G}{\partial Y}(X, f_n(X))} \right)\equiv 0 \pmod {X^{2n}}
$$

Còn điều kiện ban đầu của phương pháp nhân đôi chỉ cần có $f_1\in k$ sao cho $G(X, f_1)\equiv 0\pmod X$ và $\dfrac{\partial G}{\partial Y}(X, f_1)\not\equiv 0\pmod X$. Điều kiện sau đảm bảo $\dfrac{\partial G}{\partial Y}$ có hạng tử hằng số khác không, đồng thời vì $X\left| \dfrac{G(X, f_n(X))}{\frac{\partial G}{\partial Y}(X, f_n(X))} \right.$, nên với mọi $n$, $\dfrac{\partial G}{\partial Y}(X, f_n)$ luôn khả nghịch theo modulo $X^n$, tức là cũng thỏa mãn điều kiện cho lần lặp tiếp theo.

### Chứng minh thu được toàn bộ nghiệm

???+ note "Bổ đề 2"
    Nếu $R$ là [UFD](../algebra/ring-theory.md#miền-phân-tích-duy-nhất), $f,r,p$ định nghĩa như Bổ đề 1. Khi đó giá trị $r-\dfrac{f(r)}{f'(r)}$ do Bổ đề 1 đưa ra là giá trị $x$ duy nhất theo modulo $p^{2}$ thỏa mãn hai điều kiện sau:
    
    -   $f(x)\in Rp^{2}$
    -   $x-r\in Rp$
    
    tức là
    
    $$
    \forall x\in R,\qquad p^2\mid f(x)\wedge p\mid (x-r) \implies x\equiv r-\dfrac{f(r)}{f'(r)} \pmod {p^2}
    $$

??? note "Chứng minh"
    Đặt $s = -\dfrac{f(r)}{f'(r)p}$ và $u = r+sp$, Bổ đề 1 đảm bảo $u$ thỏa mãn hai điều kiện trên, và $f(r) + f'(r)sp \in Rp^{2}$.
    Giả sử $v$ là một giá trị thỏa mãn điều kiện trên, thì có $v = r+tp$ và $f(r) + f'(r)tp \in Rp^{2}$.
    Từ đó suy ra $f'(r)(t-s)p\in Rp^{2}$ và $v-u\in Rp^{2}$.

Phương pháp Newton có thể đảm bảo thu được toàn bộ nghiệm theo modulo $X^{2^n}$. Giả sử $G(X, h)\equiv 0\pmod {X^{2^n}}$, khi đó đặt $h_{2^i} := h\pmod {X^{2^i}}$, rồi chọn $f_1 = h_1$ và dùng phương pháp Newton, theo Bổ đề 2 ta có $f_{2^i} \equiv h_{2^i}\pmod {X^{2^i}}$, nên chắc chắn có $f_{2^n} = h$.

Lập luận trên cũng cho thấy rằng, khi $\dfrac{\partial G}{\partial y}(0, y)$ luôn khả nghịch, số lượng nghiệm của $G(X, f)\equiv 0\pmod {X^n}$ bằng số lượng nghiệm của $G(0, f)\equiv 0\pmod X$. Kết luận này không hề tầm thường. Hãy xem ví dụ dưới đây.

??? example "Ví dụ về số lượng nghiệm tăng theo bậc khi phương pháp Newton không áp dụng được"
    Theo modulo $X$, căn bậc hai của $X^2$ chỉ có $0$, nhưng theo modulo $X^4$, căn bậc hai của $X^2$ có $X, -X, X^3+X, \ldots$.
