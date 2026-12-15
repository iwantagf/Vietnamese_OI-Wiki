## Đa thức và Hàm sinh

Việc thao tác với đa thức hữu hạn hạng / vô hạn hạng là một nội dung quan trọng trong toán học OI, đặc biệt là trong hàm sinh.

Các thuật toán đa thức dựa trên nền tảng [Biến đổi Fourier nhanh (FFT)](./fft.md) đã mang lại cho thí sinh lập trình thi đấu khả năng thao tác trực tiếp với hàm sinh.

## Khái niệm cơ bản

Đối với tổng $\sum a_nx^n$, nếu là tổng của hữu hạn số hạng thì được gọi là đa thức, ký hiệu là $f(x)=\sum_{n=0}^m a_nx^n$.

Tổng của một dãy đếm được các số hạng được gọi là chuỗi. Trong tổng $\sum_{n=0}^\infty a_nx^n$, mỗi số hạng đều là hàm lũy thừa với số mũ nguyên không âm nhân với hệ số hằng số; chuỗi có dạng này được gọi là chuỗi lũy thừa.

Khi nghiên cứu số học đa thức, ta xét các đa thức đơn giản hơn trước, còn khái niệm chuỗi lũy thừa chỉ dùng để thuận tiện cho việc hiểu. Trong giải tích toán học sẽ nghiên cứu sâu hơn về tính hội tụ và phân kỳ của chuỗi lũy thừa.

Định nghĩa tổng quát về vành, trường và các cấu trúc dẫn xuất xem chi tiết tại [Khái niệm cơ bản về Đại số trừu tượng](../algebra/basic.md).

Đối với vành tổng quát $R$, định nghĩa **vành đa thức** (polynomial ring) trên $R$ là $R[x]$.

Mỗi phần tử $f$ được gọi là một **đa thức** (polynomial) trên $R$, có thể biểu diễn dưới dạng

$$
f=\left<f_0,f_1,f_2,\cdots,f_n\right>\quad(f_0,f_1,f_2,\cdots,f_n\in R)
$$

Nói cách khác, ta định nghĩa trực tiếp đa thức là một dãy hệ số. Cũng có thể biểu diễn là

$$
f(x)=f_0+f_1x+f_2x^2+\cdots+f_nx^n
$$

Ở đây ta coi $x$ chỉ là một **ký hiệu hình thức**, một định danh cho vị trí của hệ số.

Nếu ta cho phép sự tồn tại của vô hạn số hạng, tức là

$$
f(x)=f_0+f_1x+f_2x^2+\cdots
$$

thì thu được **vành chuỗi lũy thừa hình thức** (formal power series ring) $R[[x]]$, trong đó mỗi phần tử $f$ được gọi là một **chuỗi lũy thừa hình thức** (formal power series), sau đây gọi tắt là chuỗi lũy thừa.

### Bậc của đa thức

Đối với một đa thức $f(x)$, bậc của số hạng có bậc cao nhất được gọi là **bậc (degree)** của đa thức đó, ký hiệu là $\operatorname{deg}{f}$.

### Phép nhân đa thức

Thao tác cốt lõi nhất là phép nhân hai đa thức, tức là cho hai đa thức $f(x)$ và $g(x)$:

$$
\begin{alignedat}{3}
f(x)&=a_0+a_1x+\dots+a_nx^n\quad \quad &(1)\\
g(x)&=b_0+b_1x+\dots+b_mx^m\quad \quad &(2)
\end{alignedat}
$$

Cần tính đa thức $Q(x)=f(x)\cdot g(x)$:

$$
\boxed {Q(x) = \sum \limits_ {i = 0} ^ n \sum \limits_ {j = 0 } ^ m a_i b_j x ^ {i + j}} = c_0 + c_1 x + \dots + c_ {n + m} x ^ {n + m}
$$

Phép nhân đa thức hoặc chuỗi lũy thừa thỏa mãn tính kết hợp và tính phân phối đối với phép cộng. Nếu $R$ là vành giao hoán hoặc vành có đơn vị, phép nhân tương ứng có tính giao hoán và phần tử đơn vị.

Nếu trên $R$ tồn tại căn đơn vị bậc $2^n$, [Biến đổi Fourier nhanh (FFT)](./fft.md) cho phép ta tính tích của hai đa thức bậc $2^n$ trong thời gian $O(n2^n)$ thay vì $O(2^{2n})$.

### Phép hợp

Định nghĩa lũy thừa của phần tử $f$ trong $R[[x]]$ là

$$
f^1=f,f^k=f^{k-1}\times f
$$

Trên cơ sở đó, định nghĩa phép hợp của hai phần tử $f,g$ trong $R[[x]]$ là

$$
(f\circ g)(x)=f(g(x))=f_0+\sum_{k=1}^{+\infty}f_kg^k(x)
$$

Ta quy ước $f\circ g$ tồn tại khi và chỉ khi $f$ có hữu hạn số hạng hoặc $g_0=0$, như vậy sẽ không liên quan đến giới hạn trên $R$.

Phép toán $\circ$ thỏa mãn tính kết hợp (khi cả $(f\circ g)\circ h$ và $f\circ (g\circ h)$ đều tồn tại), không thỏa mãn tính giao hoán. Khi $R$ là vành có đơn vị, $\circ$ có phần tử đơn vị là $1\times x$.

Phép hợp đa thức (và nghịch đảo hợp) có cách làm trong $\Theta(n\log^2 n)$, được đề xuất bởi Yasunori Kinoshita và Lý Bạch Thiên (Baitian Li) vào năm 2024, xem chi tiết tại [Hợp và nghịch đảo hợp của chuỗi lũy thừa hình thức](./comp-rev.md).

### Đạo hàm

Mặc dù vành tổng quát thậm chí chưa chắc tồn tại giới hạn,  
ta vẫn có thể định nghĩa **đạo hàm hình thức** (formal derivative) của chuỗi lũy thừa hình thức là

$$
\left(\sum_{k=0}^{+\infty}f_kx^k\right)'=\sum_{k=1}^{+\infty}kf_kx^{k-1}
$$

trong đó

$$
kf_k=\underbrace{f_k+f_k+\cdots+f_k}_{k \text{ số hạng } f_k}
$$

Các quy tắc đạo hàm cơ bản — quy tắc cộng, quy tắc nhân, quy tắc dây chuyền (trong trường hợp phép hợp cho phép) — vẫn đúng.

Nếu trên $R$ cho phép thực hiện phép chia, ta cũng có thể định nghĩa tương tự **nguyên hàm hình thức** (formal indefinite integral) của chuỗi lũy thừa hình thức.

### Nghịch đảo nhân

Theo ví dụ

$$
\dfrac{1}{1-x}=1+x+x^2+\cdots
$$

có thể thấy rằng nghịch đảo của đa thức có thể khai triển thành chuỗi vô hạn. Nghịch đảo tồn tại khi và chỉ khi hệ số tự do khác $0$, và nghịch đảo cũng thỏa mãn hệ số tự do khác $0$.

Do đó ta định nghĩa: đối với chuỗi lũy thừa hình thức $f$, nếu $f_0\not=0$, **nghịch đảo nhân** (multiplicative inversion) $f^{-1}$ của nó là một chuỗi lũy thừa hình thức khác thỏa mãn

$$
f\times f^{-1}=f^{-1}\times f=1
$$

Khai triển đẳng thức này theo định nghĩa phép nhân chuỗi lũy thừa hình thức, ta thu được công thức truy hồi của các hệ số $f^{-1}$:

$$
f^{-1}_0=\dfrac{1}{f_0},f^{-1}_n=\dfrac{-1}{f_0}\sum_{k=0}^{n-1}f^{-1}_kf_{n-k}
$$

Tính trực tiếp $n$ số hạng đầu bằng công thức truy hồi mất $O(n^2)$; [Áp dụng FFT](./elementary-func.md#nghịch-đảo-đa-thức) có thể thu được thuật toán $O(n\log n)$.

???+ note "Ghi chú"
    Dễ thấy rằng nghịch đảo của $f(x)$ chính là khai triển Maclaurin vô hạn hạng của $\frac{1}{f(x)}$ (khai triển Taylor vô hạn hạng tại $x=0$).

### Các khai triển chuỗi lũy thừa thường gặp

Trong giải tích toán học, một hàm một biến khả vi đến một cấp nào đó tại một điểm hoặc trên một khoảng có thể được khai triển thành đa thức trong phạm vi tương ứng, thường gọi chung là khai triển Taylor; nếu khai triển tại $0$ thì còn gọi là khai triển Maclaurin.

Nếu khả vi vô hạn cấp, có thể thực hiện khai triển chuỗi lũy thừa. Phổ biến nhất vẫn là khai triển tại $0$.

Trong hàm biến phức, một số hàm tuy không thể khai triển Taylor tại điểm kỳ dị, nhưng có thể khai triển Laurent.

Các đẳng thức dưới đây chỉ đúng khi chuỗi lũy thừa hội tụ, và không đúng khi không hội tụ. Ở đây chỉ viết ra công thức khai triển, không bàn về miền hội tụ.

Hai khai triển cơ bản là hàm mũ và hàm lũy thừa:

$$
\mathrm{e}^x=1+x+\frac{1}{2!}x^2+\ldots+\frac{1}{n!}x^n+\ldots
$$

$$
(1+x)^a=1+ax+\frac{a(a-1)}{2!}x^2+\ldots+\frac{a(a-1)\ldots(a-n+1)}{n!}x^n+\ldots
$$

Nhiều khai triển khác thường thu được từ hai biến đổi trên. Chẳng hạn, hàm sin và cos thu được bằng cách thay số phức vào hàm mũ:

$$
\cos x=1-\frac{1}{2!}x^2+\frac{1}{4!}x^4+\ldots+\frac{(-1)^n}{(2n)!}x^{2n}+\ldots
$$

$$
\sin x=x-\frac{1}{3!}x^3+\frac{1}{5!}x^5+\ldots+\frac{(-1)^n}{(2n+1)!}x^{2n+1}+\ldots
$$

Các hàm logarit, arctan và arcsin thu được bằng cách lấy tích phân:

$$
\frac{1}{1+x}=1-x+x^2+\ldots+{(-1)}^n x^n+\ldots
$$

$$
\ln(1+x)=x-\frac{1}{2}x^2+\frac{1}{3}x^3+\ldots+\frac{{(-1)}^{n-1}}{n}x^n+\ldots
$$

$$
\frac{1}{1+x^2}=1-x^2+x^4+\ldots+{(-1)}^n x^{2n}+\ldots
$$

$$
\arctan x=x-\frac{1}{3}x^3+\frac{1}{5}x^5+\ldots+\frac{{(-1)}^{n}}{2n+1}x^{2n+1}+\ldots
$$

$$
\frac{1}{\sqrt{1+x}}=1-\frac{1}{2}x+\frac{3}{8}x^2+\ldots+{(-1)}^n\frac{(2n)!}{{(n!)}^2 4^n} x^{n}+\ldots
$$

$$
\frac{1}{\sqrt{1-x^2}}=1+\frac{1}{2}x^2+\frac{3}{8}x^4+\ldots+\frac{(2n)!}{{(n!)}^2 4^n} x^{2n}+\ldots
$$

$$
\arcsin x=x+\frac{1}{6}x^3+\frac{3}{40}x^5+\ldots+\frac{(2n)!}{{(n!)}^2(2n+1)4^n} x^{2n+1}+\ldots
$$

### Nghịch đảo hợp

**Nghịch đảo hợp** (compound inversion) là sự mở rộng của khái niệm hàm ngược trên vành chuỗi lũy thừa hình thức.

Đối với chuỗi lũy thừa hình thức $f$ thỏa mãn $f_0=0$ và $f_1\not=0$, nghịch đảo hợp của nó là chuỗi lũy thừa hình thức $g$ thỏa mãn $g(f(x))=f(g(x))=x$. Theo định lý đảo ngược Lagrange, với mọi số nguyên $n,k$ ta có

$$
n[x^n]f^k=k[x^{n-k}]\left(\dfrac{x}{g}\right)^n
$$

trong đó $[x^k]f(x)$ biểu thị hệ số của $x^k$ trong $f(x)$.

### Phép chia hết đa thức

Đối với đa thức $f(x)$ và đa thức $g(x)$, nếu tồn tại một đa thức $h(x)$ sao cho:

$$
f(x)=g(x)h(x)
$$

thì đa thức $g(x)$ chia hết đa thức $f(x)$.

Hiển nhiên, đa thức $g(x)$ chia hết đa thức $f(x)$ khi và chỉ khi toàn bộ nghiệm của $g(x)$ đều là nghiệm của $f(x)$, và bội của mỗi nghiệm trong $g(x)$ không vượt quá bội tương ứng trong $f(x)$.

### Thương và số dư của đa thức

Đối với các đa thức $f(x), g(x)$, tồn tại **duy nhất** $Q(x), R(x)$ thỏa mãn:

$$
\begin{aligned}
    f(x) &= Q(x) g(x) + R(x) \\
    \operatorname{deg}{R} &< \operatorname{deg}{g}
\end{aligned}
$$

Khi $\operatorname{deg}{f} \ge \operatorname{deg}{g}$ thì $\operatorname{deg}{Q} = \operatorname{deg}{f} - \operatorname{deg}{g}$, ngược lại thì $Q(x) = 0$. Ta gọi $Q(x)$ là **thương (quotient)** khi chia $f(x)$ cho $g(x)$, và $R(x)$ là **số dư (remainder)** khi chia $f(x)$ cho $g(x)$.

## Modulo đa thức

Modulo đa thức là vành thương của vành đa thức, thu được bằng cách chia vành đa thức cho quan hệ tương đương đồng dư.

Trong phép chia có dư được đề cập ở trên, đa thức $f(x)$ đồng dư với đa thức dư $R(x)$ của nó theo modulo đa thức $g(x)$.

$$
f(x) \equiv R(x) \pmod{g(x)}
$$

Đẳng thức đồng dư này cũng có nghĩa là đối với bất kỳ nghiệm $x_0$ nào của đa thức $g(x)$, khi thay vào $f(x)$ và $R(x)$ sẽ thu được giá trị điểm giống nhau. Tức là:

$$
f(x_0)=R(x_0)
$$

Hơn nữa, nếu nghiệm $x_0$ trong đa thức $g(x)$ có bội là $k$, tức là $(x-x_0)^k$ chia hết $g(x)$, thì với mọi số nguyên $t$ lớn hơn hoặc bằng $0$ và nhỏ hơn $k$, ta có:

$$
f^{t}(x_0)=R^{t}(x_0)
$$

Ký hiệu ở đây biểu thị đạo hàm cấp $t$.

Đồng dư modulo đa thức có thể áp dụng cho chuỗi lũy thừa. Một chuỗi lũy thừa vô hạn hạng có thể đồng dư với một đa thức hữu hạn hạng trong trường hợp modulo một đa thức cụ thể. Ví dụ:

$$
1+x+x^2+x^3+\ldots \equiv 1+x+\ldots+x^{n-1} \pmod{x^n}
$$

Hiển nhiên tất cả các số hạng còn lại đều chia hết cho $x^n$, do đó phép toán modulo $x^n$ tương đương với "cắt cụt" (truncation), cắt chuỗi lũy thừa vô hạn hạng về $n$ số hạng đầu tiên và loại bỏ trực tiếp thông tin ở các bậc cao hơn.

Trong một số trường hợp, cũng có thể modulo các đa thức khác, sẽ được giải thích bên dưới.

### Tính giá trị đa điểm và nội suy đa thức

**Tính giá trị đa điểm của đa thức (multi-point evaluation)** tức là cho một đa thức $f(x)$ và $n$ điểm $x_{1}, x_{2}, \dots, x_{n}$, tính

$$
f(x_{1}), f(x_{2}), \dots, f(x_{n})
$$

**Nội suy đa thức (interpolation)** tức là cho $n+1$ điểm

$$
(x_{0}, y_{0}), (x_{1}, y_{1}), \dots, (x_{n}, y_{n})
$$

tìm một đa thức $f(x)$ bậc $n$ sao cho $n+1$ điểm này đều nằm trên $f(x)$.

Bản chất của hai thao tác này là chuyển đổi đa thức giữa **biểu diễn hệ số** và **biểu diễn giá trị điểm**. Tính giá trị đa điểm chuyển biểu diễn hệ số của đa thức sang biểu diễn giá trị điểm, còn nội suy chuyển biểu diễn giá trị điểm của đa thức sang biểu diễn hệ số.

???+ note "Ghi chú"
    Xét theo quan điểm chuỗi lũy thừa, tính giá trị đa điểm tương đương với việc "nén" thông tin của vô hạn số hạng vào biểu diễn gồm hữu hạn giá trị điểm, do đó làm mất một số thông tin, còn nội suy tương đương với việc khôi phục về biểu diễn hệ số có bậc tương ứng.
    
    Các phép tính giá trị và nội suy thường gặp trong lập trình, chẳng hạn như Biến đổi Fourier rời rạc (và biến đổi ngược của nó), chọn $n+1$ điểm đều có bội là $1$, tức là đôi một khác nhau, để tránh phiền phức của việc lấy đạo hàm.
    
    Việc "nén" này chỉ đảm bảo sự trùng khớp tại $n+1$ điểm. Theo giải thích về đồng dư modulo đa thức ở trên, nếu chuỗi lũy thừa $f(x)$ sau khi tính giá trị tại các điểm từ $x_0$ đến $x_n$ rồi nội suy lại được đa thức $R(x)$, thì xét đa thức:
    
    $$
    g(x)=(x-x_0)\ldots(x-x_n)
    $$
    
    ta có:
    
    $$
    f(x) \equiv R(x) \pmod{g(x)}
    $$
    
    Vì bậc của $R(x)$ nhỏ hơn hẳn bậc của $g(x)$, nên $R(x)$ tìm được bằng tính giá trị và nội suy chính là đa thức dư. Do đó trong trường hợp này, nếu chuỗi lũy thừa có thể tính giá trị tại các nghiệm thì có thể lấy modulo đa thức. Một phản ví dụ là:
    
    $$
    \frac{1}{1-x}=1+x+x^2+x^3+\ldots
    $$
    
    không thể tính giá trị tại $x=1$, vì vậy chuỗi $1+x+x^2+x^3+\ldots$ không thể lấy modulo đa thức $x-1$.
    
    Vì đạo hàm mọi cấp của chuỗi lũy thừa luôn tồn tại giá trị tại $0$, nên luôn có thể tính modulo $x^n$, khớp với ý nghĩa "cắt cụt" ở trên. Biến đổi Fourier rời rạc (và biến đổi ngược của nó) tương đương với modulo đa thức $x^n-1$.

### Phân tích nhân tử và thuật toán Euclid

Nhiều kết luận trong số học sơ cấp có thể mở rộng sang đa thức.

Trên trường số phức, theo Định lý cơ bản của đại số, đối với đa thức $f$ bậc $n$, phương trình

$$
f(x)=0
$$

có đúng $n$ nghiệm (nghiệm bội tính theo số bội).

Khi đó $f(x)$ trong trường số phức có thể phân tích nhân tử duy nhất dưới dạng sau

$$
a(x-x_1)^{c_1}(x-x_2)^{c_2}\cdots(x-x_m)^{c_m}
$$

$$
c_1+c_2+\cdots+c_m=n,x_1,x_2,\cdots,x_m \text{ đôi một khác nhau}
$$

Lúc này, tương tự như ước chung lớn nhất của số nguyên dương, ta có [**Ước chung lớn nhất**](../number-theory/gcd.md)  
(greatest common divisor, gcd) của đa thức. Có thể giải bằng thuật toán Euclid

$$
\gcd(f,0)=f,\gcd(f,g)=\gcd(g,f\bmod g)
$$

Tính chất này có thể mở rộng ra trường hợp tổng quát hơn:

> Đối với vành đa thức $P[x]$ trên bất kỳ trường $P$ nào,  
> đa thức đều có thể phân tích nhân tử duy nhất và có thể dùng thuật toán Euclid để tính ước chung lớn nhất.
> Cần lưu ý rằng, đối với đa thức trên vành tổng quát, kết luận này chưa chắc đã đúng.

Khi thuật toán Euclid đúng, có thể dùng thuật toán Euclid mở rộng để đưa ra một nghiệm riêng $(P(x),Q(x))$ của phương trình vô định

$$
f(x)P(x)+g(x)Q(x)=\gcd(f(x),g(x))
$$

và dùng [Định lý Bézout](../number-theory/bezouts.md) để xét tính giải được của phương trình vô định

$$
f(x)P(x)+g(x)Q(x)=h(x)
$$

.

[HALF-GCD](https://loj.ac/p/172) cho phép chúng ta tính thuật toán Euclid cho đa thức trong thời gian $O(n\log^2 n)$.

### Nghịch đảo nhân theo modulo đa thức

Theo nghĩa modulo đa thức $h(x)$, chuỗi lũy thừa $f(x)$ đôi khi tồn tại nghịch đảo. Nghịch đảo chính là đa thức dư thu được khi lấy nghịch đảo của chuỗi lũy thừa $f(x)$ modulo đa thức $h(x)$.

Định nghĩa này cũng tương đương với: đối với đa thức $f(x)$, nếu tồn tại $g(x)$ thỏa mãn:

$$
\begin{aligned}
    f(x) g(x) & \equiv 1 \pmod{h(x)}
\end{aligned}
$$

thì $g(x)$ được gọi là **nghịch đảo (inverse element)** của $f(x)$ theo modulo $h(x)$. Khi thuật toán Euclid cho đa thức áp dụng được, nghịch đảo tồn tại khi và chỉ khi $\gcd(f,h)=1$.

Nghịch đảo theo modulo đa thức $h(x)$ luôn là duy nhất. Nếu bậc của đa thức $f(x)$ cũng nhỏ hơn $h(x)$, thì $g(x)$ thu được và $f(x)$ là nghịch đảo của nhau.

Xét khái niệm "cắt cụt", người ta thường ký hiệu nghịch đảo theo modulo $x^n$ là $f^{-1}(x)$, đây cũng là khái niệm nghịch đảo được mặc định sử dụng ở phần sau. Nếu không nói gì thêm, modulo của nghịch đảo chính là $x^n$.

???+ note "Ghi chú"
    Một câu hỏi đặt ra là liệu có thể dùng các phép biến đổi nội suy để giải trực tiếp "nghịch đảo" hay không, chẳng hạn như tính:
    
    $$
    IDFT\left(\frac{DFT(1)}{DFT(f(x))}\right)
    $$
    
    Câu trả lời là không, không thể làm như vậy. Theo giải thích ở trên, nghịch đảo tính trực tiếp bằng Biến đổi Fourier rời rạc (và biến đổi ngược của nó) ở đây là nghịch đảo theo modulo đa thức $x^n-1$, không phải nghịch đảo theo modulo đa thức $x^n$ thông thường. Hơn nữa, vì đa thức ban đầu có thể bằng $0$ tại các điểm giá trị, nên việc giải này chưa chắc đã thực hiện được.

## Hàm sinh

Hàm sinh (generating function), còn gọi là hàm mẹ, là một loại chuỗi lũy thừa hình thức mà hệ số của mỗi số hạng cung cấp thông tin về dãy số tương ứng.

Có nhiều loại hàm sinh khác nhau, nhưng phần lớn đều có thể biểu diễn dưới một dạng duy nhất:

$$
F(x)=\sum_n a_nk_n(x)
$$

trong đó $k_n(x)$ được gọi là hàm nhân (kernel function). Các hàm nhân khác nhau sẽ dẫn đến các hàm sinh khác nhau và có các tính chất khác nhau. Ví dụ:

1.  Hàm sinh thường: $k_n(x)=x^n$.
2.  Hàm sinh mũ: $k_n(x)=\dfrac{x^n}{n!}$.
3.  [Hàm sinh Dirichlet](../number-theory/dirichlet.md#hàm-sinh-dirichlet): $k_n(x)=\dfrac{1}{n^x}$.

## Tài liệu tham khảo và đọc thêm

-   [**Picks's Blog**](https://picks.logdown.com)
-   [**Miskcoo's Space**](https://blog.miskcoo.com)
-   [**Polynomial ring - Wikipedia**](https://en.wikipedia.org/wiki/Polynomial_ring)
-   [**Formal power series - Wikipedia**](https://en.wikipedia.org/wiki/Formal_power_series#The_ring_of_formal_power_series)
-   《信息学竞赛中的生成函数计算理论框架》 (Khung lý thuyết tính toán hàm sinh trong các kỳ thi Tin học)
