author: billchenchina, c-forrest, CCXXXI, danielqfmai, Enter-tainer, Great-designer, HeRaNO, lychees, Menci, Nanarikom, ouuan, shuzhouliu, sshwy, Tiphereth-A

Bài viết này giới thiệu về tích chập Dirichlet và hàm sinh Dirichlet.

## Tích chập Dirichlet

**Tích chập Dirichlet** (Dirichlet convolution) của hai hàm số học $f(n)$ và $g(n)$, ký hiệu là $f \ast g$, được định nghĩa là hàm số học

$$
(f \ast g)(n) = \sum_{k\mid n}f(k)g\left(\dfrac{n}{k}\right) = \sum_{k\ell=n}f(k)g(\ell).
$$

Tích chập Dirichlet là một phép toán quan trọng của hàm số học. Nhiều tính chất của hàm số học được khai thác thông qua phép toán này.

???+ example "Ví dụ"
    1.  Hàm đơn vị $\varepsilon$ là tích chập Dirichlet của hàm Möbius $\mu$ và hàm hằng $1$:
    
        $$
        \varepsilon=\mu \ast 1 \iff\varepsilon(n)=\sum_{d\mid n}\mu(d).
        $$
    
    2.  Hàm đếm ước $\tau$ là tích chập Dirichlet của hàm hằng $1$ với chính nó:
    
        $$
        \tau=1 \ast 1 \iff \tau(n)=\sum_{d\mid n}1.
        $$
    
    3.  Hàm tổng ước $\sigma$ là tích chập Dirichlet của hàm đồng nhất $\mathrm{id}$ và hàm hằng $1$:
    
        $$
        \sigma=\mathrm{id} \ast 1 \iff\sigma(n)=\sum_{d\mid n}d.
        $$
    
    4.  Hàm Euler $\varphi$ là tích chập Dirichlet của hàm đồng nhất $\mathrm{id}$ và hàm Möbius $\mu$:
    
        $$
        \varphi=\mathrm{id}\ast \mu \iff\varphi(n)=\sum_{d\mid n}d\cdot\mu\left(\frac{n}{d}\right).
        $$

[Nghịch đảo Möbius](./mobius.md) chính là việc sử dụng $\varepsilon=\mu \ast 1$ để biến đổi các đồng nhất thức của hàm số học.

### Tính chất

Tích chập Dirichlet có một loạt các tính chất đại số.

???+ note "Định lý"
    Cho $f,g,h$ đều là các hàm số học. Khi đó, ta có:
    
    1.  **Tính giao hoán**: $f\ast g=g\ast f$.
    2.  **Tính kết hợp**: $(f\ast g)\ast h=f\ast(g\ast h)$.
    3.  **Tính phân phối**: $(f+g)\ast h = f\ast h + g\ast h$.
    4.  **Phần tử đơn vị**: $f\ast\varepsilon = \varepsilon \ast f = f$, trong đó $\varepsilon(n) = [n=1]$ là phần tử đơn vị của phép tích chập, và $[\cdot]$ là dấu ngoặc Iverson.
    5.  **Phần tử nghịch đảo**: Tồn tại $g$ sao cho $f\ast g=g\ast f=\varepsilon$ khi và chỉ khi $f(1)\neq 0$, và $g$ được gọi là **nghịch đảo Dirichlet** (Dirichlet inverse) của $f$, có thể ký hiệu là $f^{-1}$. Hơn nữa, nghịch đảo $g$ thỏa mãn công thức truy hồi
    
        $$
        g(n) = \dfrac{\varepsilon(n) - \sum_{k\ell = n,~k\neq 1}f(k)g(\ell)}{f(1)}.
        $$

??? note "Chứng minh"
    Để kiểm chứng tính giao hoán, tính trực tiếp ta có
    
    $$
    (f\ast g)(n) = \sum_{k\ell=n}f(k)g(\ell) = (g\ast f)(n).
    $$
    
    Để kiểm chứng tính kết hợp, tính trực tiếp ta có
    
    $$
    ((f\ast g)\ast h)(n) = \sum_{k\ell m = n}f(k)g(\ell)h(m) = (f\ast (g\ast h))(n).
    $$
    
    Để kiểm chứng tính phân phối, tính trực tiếp ta có
    
    $$
    \begin{aligned}
    ((f+g)\ast h)(n) &= \sum_{k\ell = n}(f(k) + g(k))h(\ell) \\
    &= \sum_{k\ell=n}f(k)h(\ell) + \sum_{k\ell=n}g(k)h(\ell) = (f\ast h+g\ast h)(n).
    \end{aligned}
    $$
    
    Để kiểm chứng $\varepsilon(n)$ là phần tử đơn vị, tính trực tiếp ta có
    
    $$
    (f\ast\varepsilon)(n) = \sum_{k\ell = n}f(k)\varepsilon(\ell) = f(n).
    $$
    
    Dấu bằng thứ hai có được là vì $\varepsilon(\ell)$ chỉ nhận giá trị khác không tại $\ell=1$, tức là $k=n$.
    
    Cuối cùng, ta cần chứng minh $f^{-1}$ tồn tại khi và chỉ khi $f(1)\neq 0$. Với $f$ bất kỳ, giả sử tồn tại $g$ sao cho $f\ast g=\varepsilon$. Điều này có nghĩa là
    
    $$
    (f\ast g)(n) = \sum_{k\ell = n}f(k)g(\ell) = \varepsilon(n).
    $$
    
    Thực chất đây là một hệ phương trình đối với các giá trị $g(n)$, từ đó có thể tìm trực tiếp $g(n)$. Đặc biệt, khi $n=1$, đẳng thức trở thành $f(1)g(1)=1$, nên để $g$ tồn tại thì ít nhất phải có $f(1)\neq 0$. Ngược lại, chỉ cần $f(1)\neq 0$, ta có thể giải trực tiếp ra
    
    $$
    g(n) = \dfrac{\varepsilon(n) - \sum_{k\ell = n,~k\neq 1}f(k)g(\ell)}{f(1)}.
    $$
    
    Công thức này có thể dùng để tính đệ quy giá trị của $g(n)$. Do đó, nghịch đảo $g$ tồn tại khi và chỉ khi $f(1)\neq 0$.

Nói theo ngôn ngữ của đại số trừu tượng, các tính chất đại số này cho thấy tập hợp tất cả các hàm số học dưới phép cộng (từng điểm) và phép tích chập Dirichlet tạo thành một [vành giao hoán](../algebra/basic.md#vành), và tập hợp tất cả các phần tử khả nghịch của nó chính là những hàm nhận giá trị khác không tại $n=1$. Vành này được gọi là **vành Dirichlet** (Dirichlet ring).

Hàm nhân tính là một lớp hàm số học đặc biệt. Nó đóng đối với cả phép tích chập Dirichlet và nghịch đảo Dirichlet.

???+ note "Định lý"
    Cho $f,g$ là các hàm nhân tính, khi đó $f\ast g$ cũng là hàm nhân tính. Hơn nữa, nghịch đảo $f^{-1}$ chắc chắn tồn tại và nó cũng là hàm nhân tính.

??? note "Chứng minh"
    Đối với ý thứ nhất, đặt $h=f\ast g$, kiểm chứng trực tiếp ta thấy với mọi $n_1\perp n_2$, đều có
    
    $$
    \begin{aligned}
    h(n_1)h(n_2) &= \left(\sum_{k_1\ell_1=n_1}f(k_1)g(\ell_1)\right)\left(\sum_{k_2\ell_2=n_2}f(k_2)g(\ell_2)\right)\\
    &= \sum_{k_1\ell_1=n_1,~k_2\ell_2=n_2}f(k_1)f(k_2)g(\ell_1)g(\ell_2)\\
    &= \sum_{k\ell = n_1n_2}f(k)g(\ell) \\
    &= h(n_1n_2).
    \end{aligned}
    $$
    
    Trong đó, dấu bằng thứ ba sử dụng tính chất nhân tính của $f,g$, và logic đổi thứ tự lấy tổng là: khi $k$ duyệt qua các ước của $n_1n_2$, các thừa số nguyên tố của $k$ có thể chia làm hai loại tùy theo nó là thừa số nguyên tố của $n_1$ hay $n_2$; nhân các thừa số nguyên tố trong mỗi loại (tính cả bội) lại thu được $k_1$ và $k_2$, chúng sẽ lần lượt duyệt qua các ước của $n_1$ và $n_2$; ngược lại, từ các ước $k_1$ của $n_1$ và $k_2$ của $n_2$, ta luôn thu được ước $k=k_1k_2$ của $n_1n_2$.
    
    Đối với ý thứ hai, đặt $g=f^{-1}$, xét việc áp dụng quy nạp toán học. Trước hết, $g(1)=1/f(1)=1$. Lúc này, công thức truy hồi của nghịch đảo có thể viết thành
    
    $$
    g(n) = \varepsilon(n) - \sum_{k\ell = n,~k\neq 1} f(k)g(\ell).
    $$
    
    Do đó, với $n_1\perp n_2$ và $n_1n_2 > 1$, ta có
    
    $$
    \begin{aligned}
    g(n_1n_2) &= -\sum_{k\ell=n_1n_2,~k\neq 1}f(k)g(\ell) \\
    &= -\sum_{k_1\ell_1=n_1,~k_2\ell_2=n_2,~k_1k_2\neq 1}f(k_1)f(k_2)g(\ell_1)g(\ell_2)\\
    &= f(1)f(1)g(n_1)g(n_2) - \sum_{k_1\ell_1=n_1,~k_2\ell_2=n_2}f(k_1)f(k_2)g(\ell_1)g(\ell_2)\\
    &= g(n_1)g(n_2) - \left(\sum_{k_1\ell_1=n_1}f(k_1)g(\ell_1)\right)\left(\sum_{k_2\ell_2=n_2}f(k_2)g(\ell_2)\right) \\
    &= g(n_1)g(n_2) - \varepsilon(n_1)\varepsilon(n_2)\\
    &= g(n_1)g(n_2).
    \end{aligned}
    $$
    
    Trong đó, dấu bằng thứ hai đã sử dụng giả thiết quy nạp, tức là với $\ell_1\ell_2 < n_1n_2$ và $\ell_1\perp\ell_2$, điều kiện $g(\ell_1\ell_2)=g(\ell_1)g(\ell_2)$ đúng.

Nói theo ngôn ngữ của đại số trừu tượng, tập hợp tất cả các hàm nhân tính dưới phép tích chập Dirichlet tạo thành một [nhóm con](../algebra/group-theory.md#nhóm-con) của nhóm nhân của vành Dirichlet.

Đặc biệt hơn nữa là hàm nhân tính hoàn toàn.

???+ note "Định lý"
    Cho $\alpha$ là hàm nhân tính hoàn toàn, $f,g$ là các hàm số học. Khi đó, ta có:
    
    1.  Tính phân phối: $(\alpha f)\ast(\alpha g) = \alpha\cdot(f\ast g)$.
    2.  Nghịch đảo: $(\alpha f)^{-1}=\alpha f^{-1}$, miễn là $f^{-1}$ tồn tại.
    3.  Hàm nhân tính $f$ là hàm nhân tính hoàn toàn khi và chỉ khi $f^{-1}=\mu f$, trong đó $\mu$ là [hàm Möbius](./mobius.md#hàm-möbius).

??? note "Chứng minh"
    Đối với ý thứ nhất, kiểm chứng trực tiếp ta có
    
    $$
    \begin{aligned}
    ((\alpha f)\ast(\alpha g))(n) &= \sum_{k\ell = n}(\alpha f)(k)(\alpha g)(\ell) \\
    &= \sum_{k\ell = n}\alpha(k)f(k)\alpha(\ell)g(\ell) \\
    &= \sum_{k\ell = n}\alpha(n)f(k)g(\ell) \\
    &= \alpha(n)(f\ast g)(n).
    \end{aligned}
    $$
    
    Trong đó, dấu bằng thứ ba sử dụng tính chất của hàm nhân tính hoàn toàn: $\alpha(n)=\alpha(k)\alpha(\ell)$ đúng với mọi $n=k\ell$.
    
    Đối với ý thứ hai, sử dụng ý thứ nhất ta có ngay
    
    $$
    (\alpha f)\ast(\alpha f^{-1}) = \alpha(f\ast f^{-1}) = \alpha\varepsilon = \varepsilon.
    $$
    
    Trong đó, dấu bằng cuối cùng chỉ sử dụng $\alpha(1)=1$. Theo định nghĩa nghịch đảo, $(\alpha f)^{-1}=\alpha f^{-1}$.
    
    Đối với ý thứ ba, sử dụng ý thứ hai và $1^{-1}=\mu$ ta thấy, nếu $f$ là hàm nhân tính hoàn toàn thì
    
    $$
    f^{-1} = (1f)^{-1} = 1^{-1}\cdot f = \mu f.
    $$
    
    Trong đó, $1$ là hàm hằng. Ngược lại, nếu $f$ là hàm nhân tính và $f^{-1}=\mu f$, thì ta chỉ cần chứng minh với mọi số nguyên tố $p$ và $e\in\mathbf N_+$, đều có $f(p^e)=f(p)^e$ là đủ để chứng minh $f$ là hàm nhân tính hoàn toàn. Để làm vậy, áp dụng quy nạp toán học theo $e\in\mathbf N_+$. Tại bước cơ sở $e=1$, mệnh đề hiển nhiên đúng. Với $e > 1$ bất kỳ, áp dụng công thức truy hồi của nghịch đảo, ta đều có
    
    $$
    \begin{aligned}
    f^{-1}(p^e) &= -\sum_{i=1}^{e}f(p^i)f^{-1}(p^{e-i}) \\
    &= -\sum_{i=1}^{e}f(p^i)\mu(p^{e-i})f(p^{e-i})\\
    &= -f(p^e)f(1)\mu(1) - f(p^{e-1})\mu(p)f(p)\\
    &= -f(p^e) + f(p)^e.
    \end{aligned}
    $$
    
    Trong đó, dấu bằng cuối cùng sử dụng giả thiết quy nạp $f(p^{e-1})=f(p)^{e-1}$. Áp dụng $f^{-1}=\mu f$, ta thu được
    
    $$
    f^{-1}(p^e) = \mu(p^e)f(p^e) = 0.
    $$
    
    Thay vào biểu thức trước, ta thu được
    
    $$
    f(p^e) = f(p)^e.
    $$
    
    Vậy bước quy nạp đúng. Mệnh đề ban đầu được chứng minh.

Nói theo ngôn ngữ của đại số trừu tượng, nếu $\alpha$ là hàm nhân tính hoàn toàn, ánh xạ $f\mapsto \alpha f$ là một [tự đồng cấu](../algebra/ring-theory.md#i-đê-an) của vành Dirichlet.

## Hàm sinh Dirichlet

Liên quan mật thiết đến tích chập Dirichlet là hàm sinh Dirichlet.

**Hàm sinh Dirichlet** (Dirichlet series generating function, DGF) tương ứng với hàm số học $f(n)$——tức dãy số $\{f(n)\}$——được định nghĩa là chuỗi Dirichlet hình thức (formal Dirichlet series):

$$
F(s) = \sum_{n=1}^{\infty}\dfrac{f(n)}{n^s}.
$$

Biến $s$ trong chuỗi là biến hình thức. Trong các hàm sinh Dirichlet thông thường, $s$ thường có thể được xem là biến phức, từ đó thảo luận về tính chất giải tích của chuỗi Dirichlet, nhưng điều này nằm ngoài phạm vi của lập trình thi đấu.

Tích của các hàm sinh Dirichlet tương ứng với tích chập Dirichlet của các hàm số học tương ứng:

???+ note "Định lý"
    Đối với các hàm số học $f,g$ và hàm sinh Dirichlet tương ứng $F,G$ của chúng, hàm sinh của tích chập Dirichlet $f\ast g$ bằng $F\cdot G$.

??? note "Chứng minh"
    Kiểm chứng trực tiếp:
    
    $$
    \begin{aligned}
    F(s)G(s) &= \left(\sum_{k=1}^\infty\dfrac{f(k)}{k^s}\right)\left(\sum_{\ell=1}^\infty\dfrac{g(\ell)}{\ell^s}\right)= \sum_{k=1}^\infty\sum_{\ell=1}^\infty\dfrac{f(k)g(\ell)}{(k\ell)^s}\\
    &= \sum_{n=1}^{\infty}\dfrac{\sum_{k\ell = n}f(k)g(\ell)}{n^s} = \sum_{n=1}^\infty\dfrac{(f\ast g)(n)}{n^s}.
    \end{aligned}
    $$

Sử dụng sự tương ứng giữa tích chập Dirichlet và phép nhân hàm sinh Dirichlet, ta có thể hiểu các tính chất của tích chập Dirichlet từ góc độ hàm sinh Dirichlet. Vì phép nhân chuỗi Dirichlet hình thức thỏa mãn tính giao hoán, tính kết hợp và tính phân phối đối với phép cộng, nên phép tích chập Dirichlet của các hàm số học cũng thỏa mãn các tính chất đại số tương tự.

### Tích Euler

Tính chất đặc biệt của hàm nhân tính cũng được thể hiện trên hàm sinh Dirichlet. Do số nguyên có [định lý phân tích duy nhất](./basic.md#định-lý-cơ-bản-của-số-học), hàm sinh $F(s)$ của hàm nhân tính $f(n)$ có thể viết dưới dạng sau:

$$
\begin{aligned}
F(s) &= \sum_{n=1}^{\infty}\dfrac{f(n)}{n^s} = \sum_{n=1}^{\infty}\prod_{p\in\mathbf P}\dfrac{f(p^{\nu_p(n)})}{p^{\nu_p(n)s}} = \prod_{p\in\mathbf P}\sum_{e=0}^{\infty}\dfrac{f(p^e)}{p^{es}}\\
&= \prod_{p\in\mathbf P}\left(1 + \dfrac{f(p)}{p^s} + \dfrac{f(p^2)}{p^{2s}} + \dfrac{f(p^3)}{p^{3s}} + \cdots\right).
\end{aligned}
$$

Trong đó, $\nu_p(n)$ biểu thị số mũ của $p$ trong phân tích thừa số nguyên tố của $n$. Điều này có nghĩa là $F(s)$ có thể phân tích thành tích của các $F_p(s)=\sum_{e=0}^{\infty}f(p^e)p^{-es}$, và hàm số học tương ứng với mỗi $F_p(s)$ đều chỉ có thể nhận giá trị khác không tại các lũy thừa của $p$. Tích vô hạn này còn được gọi là **tích Euler** (Euler product). Nếu $F(s)$ và $G(s)$ đều có thể phân tích thành dạng tương tự, thì tích của chúng cũng vậy; khi quy chiếu nhận xét này sang hàm số học, ta thấy tích chập Dirichlet của các hàm nhân tính vẫn là hàm nhân tính.

Hơn nữa, nếu $f(n)$ là hàm nhân tính hoàn toàn, thì $f(p^e)=f(p)^e$, biểu thức trên có thể rút gọn thêm nữa:

$$
F(s) = \prod_{p\in\mathbf P}\sum_{e=0}^{\infty}\dfrac{f(p)^e}{p^{es}} = \prod_{p\in\mathbf P}\left(1-\dfrac{f(p)}{p^s}\right)^{-1}.
$$

Khác với hàm nhân tính, dạng hàm sinh Dirichlet của hàm nhân tính hoàn toàn không có tính đóng dưới phép nhân; do đó, tích chập Dirichlet và nghịch đảo Dirichlet của hàm nhân tính hoàn toàn chưa chắc là hàm nhân tính hoàn toàn, nhưng chắc chắn là hàm nhân tính.

???+ example "Ví dụ"
    1.  Hàm đơn vị $\varepsilon(n)$ là hàm nhân tính hoàn toàn. Hàm sinh Dirichlet của nó là hàm hằng đối với biến hình thức $s$:
    
        $$
        E(s) = \sum_{n=1}^{\infty}\dfrac{\varepsilon(n)}{n^s} = 1.
        $$
    
    2.  Hàm hằng $1(n)$ là hàm nhân tính hoàn toàn. Hàm sinh Dirichlet của nó là hàm Riemann $\zeta$:
    
        $$
        I(s) = \sum_{n=1}^{\infty}\dfrac{1}{n^s} = \prod_{p\in\mathbf P}\dfrac{1}{1-p^{-s}} = \zeta(s).
        $$
    
    3.  Hàm Möbius $\mu(n)$ là nghịch đảo Dirichlet của hàm hằng. Hàm sinh Dirichlet của nó là nghịch đảo của $\zeta(s)$:
    
        $$
        M(s) = \sum_{n=1}^{\infty}\dfrac{\mu(n)}{n^s} = \prod_{p\in\mathbf P}(1-p^{-s}) = \dfrac{1}{\zeta(s)}.
        $$
    
    4.  Hàm lũy thừa $\operatorname{id}_k(n)=n^k$ là hàm nhân tính hoàn toàn. Đặc biệt, khi $k=0$, nó chính là hàm hằng; khi $k=1$, nó chính là hàm đồng nhất. Hàm sinh Dirichlet của nó là
    
        $$
        I_k(s) = \sum_{n=1}^{\infty}\dfrac{n^k}{n^s} = \prod_{p\in\mathbf P}\dfrac{1}{1-p^{k-s}} = \zeta(s-k).
        $$
    
    5.  Hàm Euler $\varphi(n)$ là hàm nhân tính. Hàm sinh Dirichlet của nó là
    
        $$
        \begin{aligned}
        \Phi(s) &= \prod_{p\in\mathbf P}\left(1+\dfrac{p-1}{p^s} + \dfrac{p(p-1)}{p^{2s}} + \dfrac{p^2(p-1)}{p^{3s}}+\cdots\right)\\
        &= \prod_{p\in\mathbf P}\left(\dfrac{1}{1-p^{1-s}}-\dfrac{1}{p^s}\dfrac{1}{1-p^{1-s}}\right) = \prod_{p\in\mathbf P}\dfrac{1-p^{-s}}{1-p^{1-s}} = \dfrac{\zeta(s-1)}{\zeta(s)}.
        \end{aligned}
        $$
    
        Kết hợp với biểu thức hàm sinh Dirichlet của hàm lũy thừa, ta thu được $\mathrm{id} = \varphi\ast 1$.
    
    6.  Hàm ước $\sigma_k(n)=\sum_{d\mid n}d^k$ là hàm nhân tính. Hàm sinh Dirichlet của nó là
    
        $$
        \begin{aligned}
        \Sigma_k(s) &= \prod_{p\in\mathbf P}\left(1+\dfrac{1+p^k}{p^s}+\dfrac{1+p^k+p^{2k}}{p^{2s}}+\dfrac{1+p^k+p^{2k}+p^{3k}}{p^{3s}}+\cdots\right) \\
        &= \prod_{p\in\mathbf P}\dfrac{1}{1-p^k}\left((1-p^k)+\dfrac{1-p^{2k}}{p^s}+\dfrac{1-p^{3k}}{p^{2s}}+\dfrac{1-p^{4k}}{p^{3s}}+\cdots\right)\\
        &= \prod_{p\in\mathbf P}\dfrac{1}{1-p^k}\left(\dfrac{1}{1-p^{-s}} - \dfrac{p^k}{1-p^{k-s}}\right)\\
        &= \prod_{p\in\mathbf P}\dfrac{1}{(1-p^{-s})(1-p^{k-s})} = \zeta(s-k)\zeta(s).
        \end{aligned}
        $$
    
        Kết hợp với biểu thức hàm sinh Dirichlet của hàm lũy thừa, ta thu được $\sigma_k = \mathrm{id}_k\ast 1$. Đây chính là công thức định nghĩa của $\sigma_k$.
    
    7.  Hàm chỉ thị của số không chứa ước chính phương $u(n)=|\mu(n)|=\mu^2(n)$ là hàm nhân tính. Hàm sinh Dirichlet của nó là
    
        $$
        U(s) = \prod_{p\in\mathbf P}(1+p^{-s}) = \prod_{p\in\mathbf P}\dfrac{1-p^{-2s}}{1-p^{-s}} = \dfrac{\zeta(s)}{\zeta(2s)}.
        $$

### Chuỗi Bell

Tích Euler cho thấy hàm sinh Dirichlet của hàm nhân tính có thể phân tích thành tích của các nhân tử cục bộ $F_p(s)$. Nếu chỉ quan tâm đến thông tin tại một số nguyên tố đơn lẻ, ta có thể xem cả cụm $p^{-s}$ như một biến hình thức, từ đó thu được chuỗi Bell.

Với hàm nhân tính $f$ và số nguyên tố $p$, định nghĩa **chuỗi Bell** (Bell series) của $f$ theo $p$ là chuỗi lũy thừa hình thức

$$
f_p(x) = \sum_{e=0}^{\infty} f(p^e)x^e = 1 + f(p)x + f(p^2)x^2 + \cdots.
$$

Đối chiếu với biểu thức của tích Euler ta thấy, $f_p(x)$ chính là kết quả của việc thay $p^{-s}$ trong $F_p(s)$ bằng $x$, tức $F_p(s) = f_p(p^{-s})$, do đó

$$
F(s) = \prod_{p\in\mathbf P}f_p(p^{-s}).
$$

Sau khi đưa ký hiệu này vào có thể thấy, tích chập Dirichlet sau khi cục bộ hóa chính là phép nhân chuỗi lũy thừa thông thường.

Chuyển các kết quả của hàm sinh Dirichlet sang chuỗi Bell, ta thu được các tính chất sau:

1.  Với các hàm nhân tính $f,g$ và số nguyên tố $p$ bất kỳ, ta có $(f\ast g)_p(x) = f_p(x)g_p(x)$.
2.  Hàm nhân tính $f$ là hàm nhân tính hoàn toàn khi và chỉ khi với mỗi số nguyên tố $p$ đều có $f_p(x) = \dfrac{1}{1-f(p)x}$.
3.  Nghịch đảo Dirichlet của hàm nhân tính luôn tồn tại, và $(f^{-1})_p(x) = \dfrac{1}{f_p(x)}$.

Vì hàm nhân tính được xác định duy nhất bởi các giá trị của nó tại các lũy thừa của số nguyên tố, nên có một tương ứng một-một giữa hàm nhân tính và toàn bộ các chuỗi Bell $\{f_p\}_{p\in\mathbf P}$ của nó. Do đó, nhiều bài toán liên quan đến tích chập Dirichlet của hàm nhân tính có thể được chuyển đổi từng số nguyên tố một thành bài toán về chuỗi lũy thừa hình thức để thảo luận. So với việc dùng trực tiếp hàm sinh Dirichlet, hình thức của nó gọn gàng hơn một chút. Chẳng hạn, tính chất thứ ba cho thấy muốn tìm nghịch đảo Dirichlet chỉ cần tìm nghịch đảo chuỗi lũy thừa hình thức cho từng số nguyên tố; trong tính toán thực tế, vì chỉ cần phần $p^e\le n$, mỗi số nguyên tố tối đa chỉ cần cắt cụt đến số hạng $x^{\lfloor\log_p n\rfloor}$.

???+ example "Ví dụ"
    Các hàm nhân tính trong ví dụ trước có chuỗi Bell tương ứng như sau:
    
    |    $f$   | $\varepsilon$ |        $1$       | $\mu$ | $\operatorname{id}_k$ |      $\varphi$      |         $\sigma_k$         | $\lvert\mu\rvert=\mu^2$ |
    | :------: | :-----------: | :--------------: | :---: | :-------------------: | :-----------------: | :------------------------: | :---------------------: |
    | $f_p(x)$ |      $1$      | $\dfrac{1}{1-x}$ | $1-x$ |  $\dfrac{1}{1-p^kx}$  | $\dfrac{1-x}{1-px}$ | $\dfrac{1}{(1-x)(1-p^kx)}$ |          $1+x$          |
    
    Sử dụng bảng trên, các quan hệ tích chập Dirichlet quen thuộc đều có thể kiểm chứng trực tiếp. Ví dụ $\mu\ast 1=\varepsilon$ tương ứng với
    
    $$
    (1-x)\cdot\dfrac{1}{1-x} = 1,
    $$
    
    còn $\varphi\ast 1=\operatorname{id}$ tương ứng với
    
    $$
    \dfrac{1-x}{1-px}\cdot\dfrac{1}{1-x} = \dfrac{1}{1-px}.
    $$

### Ứng dụng

Hàm sinh Dirichlet có thể dùng để biểu diễn hàm số học dưới dạng tích chập Dirichlet.

Chẳng hạn trong quá trình Sàng Đỗ Giáo (Du Jiao Sieve), để tính tổng tiền tố (Prefix Sum) của hàm số học $f$, ta cần tìm một hàm số học $g$ khác sao cho cả $f\ast g$ và $g$ đều có thể tính tổng tiền tố một cách nhanh chóng. Ta có thể dùng hàm sinh Dirichlet để suy ra quá trình này.

Lấy bài tập ví dụ trong mục Sàng Đỗ Giáo [Luogu P3768 简单的数学题](../number-theory/hyperbola.md#bài-tập-ví-dụ) làm ví dụ, ta cần xây dựng hàm số học $g(n)$ thỏa mãn điều kiện trên cho $f(n)=n^2\varphi(n)$. Vì $f$ là hàm nhân tính, hàm sinh Dirichlet của nó là

$$
F(s) = \prod_{p\in\mathbf P}\left(1 + \sum_{k=1}^{\infty}\dfrac{p^{3k-1}(p-1)}{p^{ks}}\right) = \prod_{p\in\mathbf P}\dfrac{1-p^{2-s}}{1-p^{3-s}} = \dfrac{\zeta(s-3)}{\zeta(s-2)}.
$$

Đối chiếu với hàm sinh Dirichlet của hàm lũy thừa, chỉ cần chọn $g = \mathrm{id}_2$ thì sẽ có $f \ast g = \mathrm{id}_3$. Cả hai đều có thể tính tổng tiền tố một cách nhanh chóng.

Vì các hàm số học trong các bài toán thường gặp đều là hàm nhân tính, trong thực tế sử dụng chuỗi Bell thường thuận tiện hơn. Chẳng hạn, trong ví dụ vừa rồi, chuỗi Bell của $f(n)$ có thể suy ra trực tiếp từ $f(p^e)=p^{3e-1}(p-1)$ thành

$$
f_p(x) = 1 + \dfrac{p-1}{p}\sum_{e=1}^{\infty}(p^3x)^e = 1 + \dfrac{(p-1)p^2x}{1-p^3x} = \dfrac{1-p^2x}{1-p^3x}.
$$

Đối chiếu với chuỗi Bell của hàm lũy thừa ta thu được ngay $f \ast \mathrm{id}_2 = \mathrm{id}_3$.

## Tính toán tích chập Dirichlet

Phần này thảo luận về bài toán tính tích chập Dirichlet, tức là cho trước hai dãy $\{f(k)\}_{k=1}^n$ và $\{g(k)\}_{k=1}^n$, tìm các số hạng đầu $\{h(k)\}_{k=1}^n$ của tích chập Dirichlet $h=f\ast g$. Tùy vào tính chất của các hàm liên quan mà độ phức tạp của thuật toán cũng có phần khác nhau.

### Trường hợp tổng quát

Nếu $f,g,h$ đều không có tính chất đặc biệt nào, thì việc tính tích chập Dirichlet chỉ có thể dùng định nghĩa của nó:

$$
h(n) = \sum_{k\ell = n}f(k)g(\ell).
$$

Duyệt $k$ và $\ell$, cộng dồn đóng góp $f(k)g(\ell)$ vào $h(k\ell)$ là được. Độ phức tạp của việc duyệt là

$$
O\left(\sum_{k=1}^{n}\dfrac{n}{k}\right) = O(n\log n).
$$

Cài đặt tham khảo như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/dirichlet/dirichlet-1.cpp:core"
    ```

### Trường hợp tích chập với hàm nhân tính

Nếu $g$ là hàm nhân tính, thì có thể tận dụng tích Euler để tăng tốc việc tính tích chập Dirichlet. Tính $h$ tương đương với tính các hệ số trong hàm sinh Dirichlet $H$ của nó. Do

$$
H(s) = F(s)G(s) = F(s)\prod_{p\in\mathbf P}G_p(s).
$$

Trong đó, $G_p(s)$ là nhân tử trong phân tích tích Euler của $G(s)$, nó chỉ chứa các hệ số tại lũy thừa của $p$:

$$
G_p(s) = \sum_{p^k\le n}\dfrac{g(p^k)}{p^{ks}} = 1 + \dfrac{g(p)}{p^s} + \dfrac{g(p^2)}{p^{2s}} + \cdots.
$$

Khi đó, bắt đầu từ $F(s)$, duyệt qua tất cả các số nguyên tố $p$ không vượt quá $n$, nhân lần lượt $G_p(s)$ vào, ta cũng thu được kết quả cuối cùng $H(s)$. Khi nhân $G_p(s)$ vào, chỉ cần áp dụng trực tiếp thuật toán vét cạn trong trường hợp tổng quát. Tổng số lần duyệt là

$$
\sum_{p\in\mathbf P,~p\le n}\sum_{k=1}^{\infty}\left\lfloor\dfrac{n}{p^k}\right\rfloor \le \sum_{p\in\mathbf P,~p\le n}\dfrac{n}{p-1} \le \sum_{p\in\mathbf P,~p\le n}\dfrac{2n}{p} \in O(n\log\log n).
$$

Việc đánh giá độ phức tạp ở bước cuối cùng giống với chứng minh độ phức tạp của [Sàng Eratosthenes](./sieve.md#sàng-eratosthenes). Do đó, độ phức tạp thời gian của thuật toán này là $O(n\log\log n)$.

Cài đặt tham khảo như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/dirichlet/dirichlet-2.cpp:core"
    ```

Đặc biệt, khi hàm nhân tính $g$ là hàm nhân tính hoàn toàn hoặc nghịch đảo Dirichlet của nó, ví dụ khi $g = 1$ hoặc $g = \mu$, thuật toán có thể được đơn giản hóa hơn nữa. Lúc này, việc tính tích chập Dirichlet $h = f\ast g$ có thể áp dụng thuật toán [tổng tiền tố / mảng hiệu Dirichlet (Dirichlet Prefix Sum / Difference)](./mobius.md#tổng-tiền-tố-dirichlet) với hằng số nhỏ hơn, nhưng độ phức tạp thời gian của thuật toán vẫn là $O(n\log\log n)$.

### Trường hợp kết quả là hàm nhân tính

Cuối cùng, xét trường hợp $h$ là hàm nhân tính. Đặc biệt, khi $f,g$ đều là hàm nhân tính thì $h=f \ast g$ là hàm nhân tính. Để tính $h$, ta chỉ cần xác định giá trị của nó tại các lũy thừa của số nguyên tố, sau đó có thể tính trong thời gian $O(n)$ thông qua [Sàng tuyến tính](./sieve.md#sàng-tuyến-tính). Còn đối với giá trị $h(p^e)$ tại lũy thừa số nguyên tố $p^e$, chỉ cần tính trực tiếp bằng vét cạn:

$$
h(p^e) = \sum_{i=0}^e f(p^i)g(p^{e-i}).
$$

Số lần duyệt cần thiết cho các phép tính vét cạn này là

$$
\begin{aligned}
\sum_{p\in\mathbf P,~p\le n}\sum_{e=1}^{\lfloor\log_p n\rfloor}(e+1) &\le \sum_{p\in\mathbf P,~p\le\sqrt{n}}2\lfloor\log_p n\rfloor^2 + \sum_{p\in\mathbf P,~\sqrt{n} < p\le n}2 \\
&\le 2\sqrt{n}(\log_2 n)^2 + 2n \in O(n).
\end{aligned}
$$

Do đó, tổng độ phức tạp thời gian của thuật toán này là $O(n)$.

Cài đặt tham khảo như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/dirichlet/dirichlet-3.cpp:core"
    ```

## Tài liệu tham khảo và chú thích

-   [Dirichlet convolution - Wikipedia](https://en.wikipedia.org/wiki/Dirichlet_convolution)
-   [Dirichlet series - Wikipedia](https://en.wikipedia.org/wiki/Dirichlet_series)
-   [Euler product - Wikipedia](https://en.wikipedia.org/wiki/Euler_product)
-   [Bell series - Wikipedia](https://en.wikipedia.org/wiki/Bell_series)
-   [Dirichlet 積と、数論関数の累積和 by maspy](https://maspypy.com/dirichlet-%e7%a9%8d%e3%81%a8%e3%80%81%e6%95%b0%e8%ab%96%e9%96%a2%e6%95%b0%e3%81%ae%e7%b4%af%e7%a9%8d%e5%92%8c)
-   [杜教筛（+ 贝尔级数 + powerful number）by command\_block - 洛谷](https://www.luogu.com.cn/article/ygfzawod)
