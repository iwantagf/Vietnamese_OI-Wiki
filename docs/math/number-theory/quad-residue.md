author: hly1204, ShaoChenHeng, Chrogeek, Enter-tainer, Great-designer, iamtwz, monkeysui, nanmenyangde, rgw2010, sshwy, StudyingFather, TachikakaMin, Tiphereth-A, Xeonacid, xyf007, marscheng1, aberter0x3f

## Giới thiệu

Thặng dư bậc hai có thể được hiểu là việc xem xét tính khả thi của phép toán **khai căn bậc hai** theo modulo. Đối với việc khai căn bậc cao hơn, có thể tham khảo [Thặng dư bậc k](./residue.md).

## Định nghĩa

???+ abstract "Thặng dư bậc hai"
    Cho các số nguyên $a$, $p$ thỏa mãn $(a,p)=1$. Nếu tồn tại số nguyên $x$ sao cho
    
    $$
    x^2\equiv a\pmod p,
    $$
    
    thì $a$ được gọi là thặng dư bậc hai modulo $p$, ngược lại $a$ được gọi là phi thặng dư bậc hai modulo $p$. Trong phần sau, khi modulo $p$ đã rõ ràng, có thể gọi tắt là (phi) thặng dư bậc hai.

## Tiêu chuẩn Euler

Khi modulo là số nguyên tố lẻ, ta có định lý sau:

???+ abstract "Tiêu chuẩn Euler"
    Với số nguyên tố lẻ $p$ và số nguyên $a$ thỏa mãn $(a,p)=1$, ta có
    
    $$
    a^{\frac{p-1}{2}}\equiv\begin{cases}
        1 \pmod p,  & (\exists x\in\mathbf{Z}),~~a\equiv x^2\pmod p,\\
        -1 \pmod p, & \text{otherwise}.\\
    \end{cases}
    $$
    
    Tức là đối với $p$ và $a$ nêu trên,
    
    1.  $a$ là thặng dư bậc hai của $p$ khi và chỉ khi $a^{\frac{p-1}{2}}\equiv 1 \pmod p$.
    2.  $a$ là phi thặng dư bậc hai của $p$ khi và chỉ khi $a^{\frac{p-1}{2}}\equiv -1 \pmod p$.

??? note "Chứng minh"
    Trước hết, theo [Định lý nhỏ Fermat](./fermat.md#định-lý-nhỏ-fermat), ta có $a^{p-1}\equiv 1\pmod p$, do đó
    
    $$
    \left(a^{\frac{p-1}{2}}+1\right)\left(a^{\frac{p-1}{2}}-1\right)\equiv 0\pmod p,
    $$
    
    suy ra với mọi $a$ thỏa mãn $(a,p)=1$ đều có $a^{(p-1)/2}\equiv \pm 1\pmod p.$
    
    Ngoài ra, vì $p$ là số nguyên tố lẻ, ta có:
    
    $$
    x^{p-1}-a^{\frac{p-1}{2}}={\left(x^2\right)}^{\frac{p-1}{2}}-a^{\frac{p-1}{2}}=(x^2-a)P(x),
    $$
    
    trong đó $P(x)$ là một đa thức hệ số nguyên nào đó, suy ra:
    
    $$
    \begin{aligned}
        x^p-x&=x\left(x^{p-1}-a^{\frac{p-1}{2}}\right)+x\left(a^{\frac{p-1}{2}}-1\right)\\
        &=(x^2-a)xP(x)+\left(a^{\frac{p-1}{2}}-1\right)x.\\
    \end{aligned}
    $$
    
    Theo [Định lý 5 về phương trình đồng dư](./congruence-equation.md#phương-trình-đồng-dư-modulo-số-nguyên-tố), $a$ là thặng dư bậc hai modulo $p$ khi và chỉ khi $a^{(p-1)/2}\equiv 1\pmod p$. Suy ra $a$ là phi thặng dư bậc hai modulo $p$ khi và chỉ khi $a^{(p-1)/2}\equiv -1\pmod p$.

Dựa trên Tiêu chuẩn Euler, ta có thể rút ra hệ quả sau:

???+ note "Số lượng thặng dư bậc hai"
    Với số nguyên tố lẻ $p$, theo modulo $p$ có đúng $\dfrac{p-1}{2}$ thặng dư bậc hai và $\dfrac{p-1}{2}$ phi thặng dư bậc hai.

??? note "Chứng minh"
    Theo Tiêu chuẩn Euler, xét $a^{\frac{p-1}{2}}\equiv 1\pmod p.$
    
    Lưu ý rằng $\dfrac{p-1}{2}\mid (p-1)$, theo [Định lý 6 về phương trình đồng dư](./congruence-equation.md#phương-trình-đồng-dư-modulo-số-nguyên-tố), phương trình $a^{\frac{p-1}{2}}\equiv 1\pmod p$ có $\dfrac{p-1}{2}$ nghiệm. Do đó theo modulo $p$, số lượng thặng dư bậc hai và phi thặng dư bậc hai đều bằng $\dfrac{p-1}{2}$.

## Ký hiệu Legendre

Để thuận tiện cho các thảo luận tiếp theo, ta đưa ra ký hiệu sau:

???+ abstract "Ký hiệu Legendre"
    Với **số nguyên tố lẻ** $p$ và số nguyên $a$, ký hiệu Legendre được định nghĩa như sau:
    
    $$
    \left(\frac{a}{p}\right)=\begin{cases}
        0,  & p\mid a,\\
        1,  & (p\nmid a) \land ((\exists x\in\mathbf{Z}),~~a\equiv x^2\pmod p),\\
        -1, & \text{otherwise}.\\
    \end{cases}
    $$

Tức là với $a$ thỏa mãn $(a,p)=1$,

-   $a$ là thặng dư bậc hai modulo $p$ khi và chỉ khi $\left(\dfrac{a}{p}\right)=1.$
-   $a$ là phi thặng dư bậc hai modulo $p$ khi và chỉ khi $\left(\dfrac{a}{p}\right)=-1.$

Bảng dưới đây là giá trị của một số ký hiệu Legendre

![](./images/quad_residue.svg)

### Tính chất

1.  Với mọi số nguyên $a$,

    $$
    a^{\frac{p-1}{2}}\equiv \left(\frac{a}{p}\right)\pmod p.
    $$

    Hơn nữa, ta có hệ quả:

    -   $$
        \left(\dfrac{1}{p}\right)=1.
        $$
    -   $$
        \left(\dfrac{-1}{p}\right)=(-1)^{\frac{p-1}{2}}=\begin{cases}
            1,  & p\equiv 1\pmod 4,\\
            -1, & p\equiv 3\pmod 4.
            \end{cases}
        $$

2.  $a_1\equiv a_2\pmod p\implies \left(\dfrac{a_1}{p}\right)=\left(\dfrac{a_2}{p}\right).$

3.  ([Tính nhân tính hoàn toàn](./basic.md#hàm-nhân-tính)) Với mọi số nguyên $a_1,a_2$,

    $$
    \left(\frac{a_1a_2}{p}\right)=\left(\frac{a_1}{p}\right)\left(\frac{a_2}{p}\right).
    $$

    Ta có hệ quả: với các số nguyên $a,b$ và $p\nmid b$, ta có

    $$
    \left(\frac{ab^2}{p}\right)=\left(\frac{a}{p}\right).
    $$

4.  $$
    \left(\frac{2}{p}\right)=(-1)^{\frac{p^2-1}{8}}=\begin{cases}
            1,  & p\equiv \pm 1\pmod 8, \\
            -1, & p\equiv \pm 3\pmod 8. \\
        \end{cases}
    $$

??? note "Chứng minh"
    1.  Dễ dàng suy ra từ [Định nghĩa ký hiệu Legendre](#ký-hiệu-legendre) và [Tiêu chuẩn Euler](#tiêu-chuẩn-euler).
    2.  Lưu ý rằng
    
        $$
        a_1\equiv a_2\pmod p\implies \left(\frac{a_1}{p}\right)\equiv\left(\frac{a_2}{p}\right)\pmod p,
        $$
    
        mà $\left|\left(\dfrac{a_1}{p}\right)-\left(\dfrac{a_2}{p}\right)\right|\leq 2$ và $p>2$, nên:
    
        $$
        a_1\equiv a_2\pmod p\implies \left(\frac{a_1}{p}\right)=\left(\frac{a_2}{p}\right).
        $$
    3.  Từ tính chất 1 ta có
    
        $$
        \left(\frac{a_1a_2}{p}\right)\equiv a_1^{\frac{p-1}{2}}a_2^{\frac{p-1}{2}}\equiv\left(\frac{a_1}{p}\right)\left(\frac{a_2}{p}\right)\pmod p.
        $$
    
        mà $\left|\left(\dfrac{a_1a_2}{p}\right)-\left(\dfrac{a_1}{p}\right)\left(\dfrac{a_2}{p}\right)\right|\leq 2$ và $p>2$, nên
    
        $$
        \left(\frac{a_1a_2}{p}\right)=\left(\frac{a_1}{p}\right)\left(\frac{a_2}{p}\right).
        $$
    4.  Xem [Luật tương hỗ bậc hai](#luật-tương-hỗ-bậc-hai).

Dựa trên các tính chất trên, nếu với mọi số nguyên tố lẻ $p$ và $q$, giá trị của $\left(\dfrac{p}{q}\right)$ đều có thể tính được, thì ta có thể tính được giá trị của ký hiệu Legendre trong mọi trường hợp hợp lệ. Tiếp theo, ta có một định lý tuyệt đẹp, thiết lập mối liên hệ khéo léo giữa $\left(\dfrac{p}{q}\right)$ và $\left(\dfrac{q}{p}\right)$, giúp ta hoàn thành việc tính toán theo ý tưởng tương tự như [Thuật toán Euclid](./gcd.md#thuật-toán-euclid).

### Luật tương hỗ bậc hai

???+ note "Luật tương hỗ bậc hai"
    Cho $p$, $q$ là hai số nguyên tố lẻ phân biệt, khi đó
    
    $$
    \left(\frac{p}{q}\right)\left(\frac{q}{p}\right)=(-1)^{\frac{p-1}{2}\frac{q-1}{2}}.
    $$

Có rất nhiều cách chứng minh[^ref5]. Một cách chứng minh dựa trên bổ đề sau[^ref6]:

???+ note "Bổ đề Gauss"
    Cho $p$ là số nguyên tố lẻ, $(n,p)=1$. Với số nguyên $k~\left(1\leq k\leq (p-1)/2\right)$, đặt $r_k=nk\bmod p$, gọi $A=\{r_k:r_k < p/2\}$, $B=\{r_k:r_k > p/2\}$, khi đó
    
    $$
    \left(\frac{n}{p}\right)=(-1)^{|B|}.
    $$

??? note "Chứng minh"
    Đặt $\lambda=|A|$, $\mu=|B|$, hiển nhiên $\lambda+\mu=(p-1)/2$, khi đó
    
    $$
    n^{\frac{p-1}{2}}\left(\frac{p-1}{2}\right)!=\prod_{k=1}^{\frac{p-1}{2}} nk\equiv\prod_{a\in A}a\prod_{b\in B}b\pmod{p}.
    $$
    
    Ta biết với mọi phần tử $b$ trong $B$, có $\dfrac{p}{2} < b < p$, nên $0 < p-b < \dfrac{p}{2}$. Hơn nữa, với mọi phần tử $b$ trong $B$, ta có $p-b\notin A$; nếu không, giả sử tồn tại các phần tử $a\in A, b\in B$ sao cho $a=p-b$, thì tồn tại các số nguyên $1\leq k_1,k_2\leq (p-1)/2$ sao cho $a\equiv nk_1\pmod p$, $b\equiv nk_2\pmod p$ và $p\mid n(k_1+k_2)$. Do $(n,p)=1$, ta suy ra $p\mid (k_1+k_2)$. Lưu ý rằng $0 < k_1+k_2 < p$, nên dẫn đến mâu thuẫn. Do đó
    
    $$
    n^{\frac{p-1}{2}}\left(\frac{p-1}{2}\right)!\equiv(-1)^{\mu}\prod_{a\in A}a\prod_{b\in B}(p-b)=(-1)^{\mu}\left(\frac{p-1}{2}\right)!\pmod{p},
    $$
    
    tức là
    
    $$
    n^{\frac{p-1}{2}}\equiv(-1)^{\mu}\pmod{p}.
    $$
    
    Từ đó, theo [Tính chất 1](#tính-chất) của ký hiệu Legendre ta có điều phải chứng minh.

??? tip "Mở rộng"
    Bổ đề Gauss có thể được mở rộng như sau[^ref7]:
    
    Cho $p$ là số nguyên tố lẻ, gọi $I\subset\mathbf{Z}_p^*$ thỏa mãn $I\cup -I=\mathbf{Z}_p^*$ và $I\cap -I=\varnothing$, trong đó $-I:=\{-i:i\in I\}$. Khi đó, với mọi số nguyên $n$ nguyên tố cùng nhau với $p$,
    
    $$
    \left(\frac{n}{p}\right)=(-1)^{|J|},
    $$
    
    trong đó $J=\{j\in I:nj\in -I\}$.
    
    Không khó để thấy rằng chọn $I=\{1,2,\dots,(p-1)/2\}$ sẽ thu được ngay Bổ đề Gauss. Phương pháp chứng minh về cơ bản giống với chứng minh Bổ đề Gauss, nên xin được lược bỏ.

Dễ dàng thu được hệ quả sau:

???+ note "Hệ quả"
    Với số nguyên tố lẻ $p$, ta có
    
    $$
    \left(\frac{2}{p}\right)=(-1)^{\frac{p^2-1}{8}}=\begin{cases}
            1,  & p\equiv \pm 1\pmod 8, \\
            -1, & p\equiv \pm 3\pmod 8. \\
        \end{cases}
    $$
    
    Với số nguyên tố lẻ $p$ và số lẻ $n$ thỏa mãn $(n,p)=1$, ta có
    
    $$
    \left(\frac{n}{p}\right)=(-1)^{\sum_{i=1}^{(p-1)/2}\lfloor ni/p \rfloor}.
    $$

??? note "Chứng minh"
    Với $n,k,r_k,A,B,\lambda,\mu$ trong Bổ đề Gauss, ta có $nk=p\left\lfloor\dfrac{nk}{p}\right\rfloor+r_k$, suy ra
    
    $$
    \begin{aligned}
        n\cdot\frac{p^2-1}{8}=\sum_{k=1}^{\frac{p-1}{2}}nk&=p\sum_{k=1}^{\frac{p-1}{2}}\left\lfloor\dfrac{nk}{p}\right\rfloor+\sum_{a\in A}a+\sum_{b\in B}b\\
        &=p\sum_{k=1}^{\frac{p-1}{2}}\left\lfloor\dfrac{nk}{p}\right\rfloor+\sum_{a\in A}a+\sum_{b\in B}(p-b)+2\sum_{b\in B}b-p\mu\\
        &=p\sum_{k=1}^{\frac{p-1}{2}}\left\lfloor\dfrac{nk}{p}\right\rfloor+\sum_{k=1}^{\frac{p-1}{2}}k+2\sum_{b\in B}b-p\mu\\
        &=p\sum_{k=1}^{\frac{p-1}{2}}\left\lfloor\dfrac{nk}{p}\right\rfloor+\frac{p^2-1}{8}+2\sum_{b\in B}b-p\mu,
    \end{aligned}
    $$
    
    do đó
    
    $$
    (n-1)\frac{p^2-1}{8}=p\sum_{k=1}^{\frac{p-1}{2}}\left\lfloor\dfrac{nk}{p}\right\rfloor+2\sum_{b\in B}b-p\mu.
    $$
    
    Nếu $n=2$, thì $0 < \dfrac{nk}{p}\leq\dfrac{p-1}{p} < 1$, từ đó có
    
    $$
    \frac{p^2-1}{8}\equiv\mu\pmod{2}.
    $$
    
    Nếu $2\nmid n$, thì có
    
    $$
    \sum_{k=1}^{\frac{p-1}{2}}\left\lfloor\dfrac{nk}{p}\right\rfloor\equiv\mu\pmod{2}.
    $$

Theo hệ quả trên, để chứng minh luật tương hỗ bậc hai chỉ cần kiểm chứng

$$
\frac{p-1}{2}\frac{q-1}{2}=\sum_{k=1}^{\frac{p-1}{2}}\left\lfloor\dfrac{qk}{p}\right\rfloor+\sum_{k=1}^{\frac{q-1}{2}}\left\lfloor\dfrac{pk}{q}\right\rfloor.
$$

Xét tập hợp $S$ gồm các điểm $(px,qy)$ với $1\leq x\leq \dfrac{q-1}{2},1\leq y\leq \dfrac{p-1}{2}$, chia $S$ thành hai phần dựa theo quan hệ lớn nhỏ giữa $px$ và $qy$ (hiển nhiên $px\neq qy$), rồi kiểm chứng kích thước của ba tập hợp tương ứng là xong.

Luật tương hỗ bậc hai không chỉ dùng để kiểm tra xem số $n$ có phải là thặng dư bậc hai modulo $p$ hay không, mà còn dùng để xác định cấu trúc của modulo sao cho số $n$ là thặng dư bậc hai.

???+ example "Ví dụ"
    -   Số nguyên tố lẻ $p$ để $5$ là thặng dư bậc hai thỏa mãn $p\equiv \pm 1\pmod 5.$
    -   Số nguyên tố lẻ $p$ để $-3$ là thặng dư bậc hai thỏa mãn $p\equiv 1\pmod 3.$
    -   Số nguyên tố lẻ $p$ để $-2$ và $3$ đồng thời là thặng dư bậc hai thỏa mãn $p\equiv 1\pmod{24}$ hoặc $p\equiv 11\pmod{24}.$

Ngoài ra, ta còn có thể chứng minh những kết luận như "có vô hạn số nguyên tố dạng $4k+1$"; loại kết luận này thực chất là một hệ quả đơn giản của [Định lý Dirichlet](https://en.wikipedia.org/wiki/Dirichlet%27s_theorem_on_arithmetic_progressions).

## Ký hiệu Jacobi

Từ luật tương hỗ bậc hai, ta có thể nghĩ ra một cách rất tự nhiên để tổng quát hóa ký hiệu Legendre:

???+ abstract "Ký hiệu Jacobi"
    Với **số nguyên dương lẻ** $m=p_1^{\alpha_1}\dots p_k^{\alpha_k}$ và số nguyên $a$, trong đó $p_1,\dots,p_k$ là các số nguyên tố và $\alpha_1,\dots,\alpha_k$ là các số nguyên dương, ký hiệu Jacobi được định nghĩa như sau:
    
    $$
    \left(\frac{a}{m}\right):=\prod_{i=1}^k\left(\frac{a}{p_i}\right)^{\alpha_i}.
    $$
    
    Trong đó $\left(\frac{a}{p_i}\right)$ ở vế phải là [Ký hiệu Legendre](#ký-hiệu-legendre). Ngoài ra, với mọi số nguyên $a$, ta có $\left(\dfrac{a}{1}\right)=1.$

???+ warning "Cảnh báo"
    Ta thường không phân biệt ký hiệu Legendre và ký hiệu Jacobi, vì nhờ tính nhân tính hoàn toàn nên ký hiệu Jacobi có các tính chất giống hệt ký hiệu Legendre, do đó cách tính hai ký hiệu này là nhất quán với nhau. Tuy nhiên có một điểm cần lưu ý: khi $m$ **không phải là số nguyên tố lẻ**, giá trị của $\left(\dfrac{a}{m}\right)$ **không liên quan** đến việc $a$ có phải là thặng dư bậc hai modulo $m$ hay không; nhưng nếu $\left(\dfrac{a}{m}\right)=-1$, điều đó có nghĩa là $m$ có ít nhất một (thực tế là số lẻ) ước nguyên tố $p$ sao cho $a$ là phi thặng dư bậc hai modulo $p$, do đó lúc này $a$ chắc chắn là phi thặng dư bậc hai modulo $m$.

Ta còn có thể mở rộng modulo thành **số nguyên** bất kỳ (chỉ cần bổ sung định nghĩa cho $\left(\dfrac{a}{-1}\right)$, $\left(\dfrac{a}{0}\right)$ và $\left(\dfrac{a}{2}\right)$), khi đó ta thu được [Ký hiệu Kronecker](https://en.wikipedia.org/wiki/Kronecker_symbol).

## Khai căn bậc hai theo modulo

Mục này trình bày các thuật toán khai căn bậc hai theo modulo. Đặc biệt, mục này chủ yếu giới thiệu trường hợp modulo nguyên tố. Đối với trường hợp modulo tổng quát, có thể tham khảo thảo luận tại [Khai căn bậc cao theo modulo](./residue.md#khai-căn-theo-modulo).

### Thuật toán cho các trường hợp đặc biệt

Đối với phương trình đồng dư $x^2\equiv a\pmod p$, trong đó $p$ là số nguyên tố lẻ và $a$ là thặng dư bậc hai, khi $p\bmod 4=3$ sẽ có cách giải đơn giản hơn, xét

$$
\begin{aligned}
\left(a^{(p+1)/4}\right)^2&\equiv a^{(p+1)/2}&\pmod p\\
&\equiv x^{p+1}&\pmod p\\
&\equiv \left(x^2\right)\left(x^{p-1}\right)&\pmod p\\
&\equiv x^2&\pmod p&\quad (\because{\text{Fermat's little theorem}})
\end{aligned}
$$

Khi đó $a^{(p+1)/4}\bmod p$ là một nghiệm.

#### Thuật toán Atkin

Vẫn xét phương trình đồng dư trên, nhưng lúc này $p\bmod 8=5$. Khi đó đặt $b\equiv (2a)^{(p-5)/8}\pmod p$ và $\mathrm{i}\equiv 2ab^2\pmod p$, lúc này $\mathrm{i}^2\equiv -1\pmod p$ và $ab(\mathrm{i}-1)\bmod p$ là một nghiệm.

???+ note "Chứng minh"
    $$
    \begin{aligned}
    \mathrm{i}^2&\equiv\left(2ab^2\right)^2&\pmod p\\
    &\equiv \left(2a\cdot \left(2a\right)^{(p-5)/4}\right)^2&\pmod p\\
    &\equiv \left(\left(2a\right)^{(p-1)/4}\right)^2&\pmod p\\
    &\equiv \left(2a\right)^{\frac{p-1}{2}}&\pmod p\\
    &\equiv -1&\pmod p
    \end{aligned}
    $$
    
    Khi đó
    
    $$
    \begin{aligned}
    \left(ab(\mathrm{i}-1)\right)^2&\equiv a^2\cdot \left(2a\right)^{(p-5)/4}\cdot (-2\mathrm{i})&\pmod p\\
    &\equiv a\cdot (-\mathrm{i})\cdot \left(2a\right)^{(p-1)/4}&\pmod p\\
    &\equiv a&\pmod p
    \end{aligned}
    $$

### Thuật toán Cipolla

Thuật toán Cipolla dùng để giải phương trình đồng dư $y^2\equiv a\pmod p$, trong đó $p$ là số nguyên tố lẻ và $a$ là thặng dư bậc hai.

Mục này xét các phép toán trong $\mathbf{F}_p\lbrack x\rbrack /(x^2-g)$, với $g \in \mathbf{F}_p$.

??? note "Phương pháp tính toán"
    Độc giả chưa quen với [Vành đa thức](../algebra/ring-theory.md#vành-đa-thức) có thể hiểu đơn giản rằng các phần tử của tập hợp này đều có dạng $a_0+a_1x$ với $a_0,a_1\in\mathbf F_p$, và tuân theo các quy tắc phép toán sau:
    
    $$
    \begin{aligned}
    (a_0+a_1x)+(b_0+b_1x) &\equiv (a_0+b_0)+(a_1+b_1)x &\pmod{(x^2-g)}\\
    (a_0+a_1x)(b_0+b_1x) &\equiv (a_0b_0+a_1b_1g)+(a_1b_0+a_0b_1)x &\pmod{(x^2-g)}
    \end{aligned}
    $$
    
    Lưu ý rằng $x$ ở đây không phải là một con số cụ thể, mà là ký hiệu hình thức trong đa thức. Điểm mấu chốt trong phép toán là sử dụng $x^2 \equiv g \pmod{(x^2-g)}$ để chuyển số hạng bậc hai về số hạng bậc nhất và hằng số. Ngoài ra, mọi phép toán số nguyên đều cần lấy modulo $p$.
    
    Để biết thêm về cấu trúc này, vui lòng xem các trang [Đa thức](../poly/intro.md) và [Lý thuyết trường](../algebra/field-theory.md).

Bước đầu tiên của thuật toán là tìm một số $r$ sao cho $r^2-a$ là phi thặng dư bậc hai. Tất nhiên với $a \equiv 0 \pmod p$ không thể tìm được $r$ như vậy nên cần xử lý trường hợp đặc biệt riêng. Phần sau chỉ xét trường hợp $a \not\equiv 0 \pmod p$. Lúc này có thể chọn ngẫu nhiên một $r$ rồi kiểm tra, kỳ vọng có thể tìm thấy sau $2$ bước. Khi đó, $(r-x)^{\frac{p+1}{2}}\bmod (x^2-(r^2-a))$ là một nghiệm, có thể tính giá trị bằng lũy thừa nhanh.

??? note "Tại sao kỳ vọng chỉ cần hai bước"
    Xét trường hợp $r^2-a$ là thặng dư bậc hai, khi đó tồn tại $x$ sao cho $r^2-a \equiv x^2 \pmod p$. Chuyển vế ta được $(r+x)(r-x) \equiv a \pmod p$. Không khó để nhận thấy mỗi $(r+x) \in [1, p-1]$ đều tương ứng một-một với một cặp nghiệm $(r,x)$, nên có tổng cộng $p-1$ bộ nghiệm làm phương trình ban đầu thỏa mãn. Ta xét hai trường hợp $x \equiv 0$ và $x \not\equiv 0$. Với $x \equiv 0$, do $a$ là thặng dư bậc hai nên tương ứng với $2$ giá trị của $r$; với $x \not\equiv 0$, có $p-1-2$ trường hợp, mỗi giá trị $r$ tương ứng với hai trường hợp trong đó, nên có tổng cộng $\dfrac{p-3}{2}$ giá trị của $r$. Tóm lại, có tổng cộng $2+\dfrac{p-3}{2}=\dfrac{p+1}{2}$ trường hợp khiến $r^2-a$ là thặng dư bậc hai, nên xác suất mỗi lần chọn ngẫu nhiên thu được phi thặng dư bậc hai là $\dfrac{p-1}{2p}$, số bước kỳ vọng là $\dfrac{2p}{p-1} \approx 2$.

???+ note "Chứng minh"
    Để thuận tiện, trước hết đặt $f(x)=x^2-(r^2-a)\in\mathbf{F}_p\lbrack x\rbrack$.
    
    Cần chứng minh rằng $(r-x)^{\frac{p+1}{2}} \bmod f(x)$ là nghiệm của biểu thức ban đầu, và nó thuộc $\mathbf{F}_p$. Trước hết xét việc chứng minh ý đầu, tức là chứng minh $(r-x)^{p+1}\equiv a\pmod {f(x)}$. Để làm điều đó, ta cần chứng minh hai bổ đề trước:
    
    **Bổ đề 1:** $x^p \equiv -x \pmod {f(x)}$
    
    Chứng minh:
    
    $$
    \begin{aligned}
    x^p&= x(x^2)^{\frac{p-1}{2}}\\
    &\equiv x(r^2-a)^{\frac{p-1}{2}}&\pmod{f(x)}&\quad (\because{x^2\equiv r^2-a\pmod{f(x)}})\\
    &\equiv -x&\pmod{f(x)}&\quad (\because{r^2-a}\text{ is quadratic non-residue})
    \end{aligned}
    $$
    
    **Bổ đề 2:** $(a+b)^p \equiv a^p+b^p \pmod p$
    
    Sử dụng định lý nhị thức, dễ thấy rằng ngoại trừ số hạng đầu tiên và số hạng cuối cùng, thừa số $p$ trên tử số không thể triệt tiêu, nên chỉ còn lại $a^p+b^p$.
    
    $$
    \begin{aligned}
    (a+b)^p&=\sum_{i=0}^p\binom{p}{i}a^ib^{p-i}\\
    &=\sum_{i=0}^p\frac{p!}{i!(p-i)!}a^ib^{p-i}\\
    &\equiv a^p+b^p\pmod p
    \end{aligned}
    $$
    
    Với hai bổ đề này, ta quay lại chứng minh biểu thức ban đầu:
    
    $$
    \begin{aligned}
    (r-x)^{p+1}
    &= (r-x)^p(r-x)\\
    &\equiv (r^p-x^p)(r-x)&\pmod{f(x)}\\
    &\equiv (r+x)(r-x)&\pmod{f(x)}\\
    &= r^2-x^2\\
    &\equiv r^2-(r^2-a)&\pmod{f(x)}\\
    &= a\\
    \end{aligned}
    $$
    
    Dưới đây ta dùng chứng minh phản chứng để chứng minh nghiệm tìm được thuộc $\mathbf{F}_p$, tức là hệ số của $x$ bằng $0$.
    
    Giả sử tồn tại một $(a_0+a_1x)^2 \equiv a \pmod {f(x)}$ thỏa mãn $a_1 \not\equiv 0 \pmod p$, tức là $a_0^2+2a_0a_1x+a_1^2x^2 \equiv a \pmod {f(x)}$. Chuyển vế và rút gọn ta được:
    
    $$
    a_0^2+a_1^2(r^2-a)-a \equiv -2a_0a_1x \pmod {f(x)}
    $$
    
    Hệ số của $x$ ở vế trái là $0$, nên hệ số của $x$ ở vế phải cũng là $0$, tức là $a_0a_1 \equiv 0 \pmod p$. Do ta giả sử $a_1 \not\equiv 0 \pmod p$, nên chắc chắn $a_0 \equiv 0 \pmod p$, suy ra $(a_1x)^2 \equiv a \pmod {f(x)}$, tức là $r^2-a \equiv aa_1^{-2} \pmod p$.
    
    Vì $a$ và $a_1^{-2}$ đều là thặng dư bậc hai, theo tính nhân tính của ký hiệu Legendre, $aa_1^{-2}$ cũng là thặng dư bậc hai, điều này mâu thuẫn với việc $r^2-a$ là phi thặng dư bậc hai. Vậy biểu thức ban đầu không tồn tại nghiệm có hệ số của $x$ khác $0$, nên hệ số của $x$ trong nghiệm mà ta tìm được chắc chắn phải bằng $0$.

??? example "Bài tập mẫu [Luogu P5491【Mẫu】Thặng dư bậc hai](https://www.luogu.com.cn/problem/P5491)"
    ```cpp
    --8<-- "docs/math/code/quad-residue/quad-residue_1.cpp"
    ```

### Thuật toán Bostan–Mori

Thuật toán này dựa trên thuật toán Cipolla; ta chuyển bài toán về [Truy hồi tuyến tính thuần nhất hệ số hằng](../poly/linear-recurrence.md) rồi áp dụng thuật toán Bostan–Mori. Xét một cách phát biểu phổ biến khác của thuật toán Cipolla: $b=x^{\left(p+1\right)/2}\bmod{\left(x^2-tx+a\right)}$ là một nghiệm thỏa mãn $b^2\equiv a\pmod{p}$[^ref3], trong đó $x^2-tx+a\in \mathbf{F}_p\lbrack x\rbrack$ là đa thức bất khả quy. Việc chọn hệ số $t$ cũng sử dụng phương pháp ngẫu nhiên. Quá trình chứng minh xin lược bỏ. Tham khảo thuật toán trong bài báo của Bostan và Mori[^ref4], ta có thể đưa bài toán về việc tìm một hệ số nào đó của nghịch đảo phép nhân chuỗi lũy thừa hình thức:

$$
b=\left\lbrack x^{(p+1)/2}\right\rbrack\dfrac{1}{1-tx+ax^2}
$$

và

$$
\left\lbrack x^n\right\rbrack\dfrac{k_0+k_1x}{1+k_2x+k_3x^2}=
\begin{cases}
\left\lbrack x^{(n-1)/2}\right\rbrack\dfrac{k_1-k_0k_2+k_1k_3x}{1+(2k_3-k_2^2)x+k_3^2x^2},&\text{if }n\bmod 2=1\\
\left\lbrack x^{n/2}\right\rbrack\dfrac{k_0+(k_0k_3-k_1k_2)x}{1+(2k_3-k_2^2)x+k_3^2x^2},&\text{else if }n\neq 0
\end{cases}
$$

Còn khi $n=0$, hiển nhiên có $\left\lbrack x^0\right\rbrack\dfrac{k_0+k_1x}{1+k_2x+k_3x^2}=k_0$. Thuật toán này có số lần nhân ít hơn so với thuật toán Cipolla. Các thuật toán khác liên quan có ít phép nhân hơn có thể xem trong bài viết của Müller[^ref2].

### Thuật toán Legendre

Đối với phương trình đồng dư $x^2\equiv a\pmod p$, trong đó $p$ là số nguyên tố lẻ và $a$ là thặng dư bậc hai. Thuật toán Legendre có thể được mô tả như sau: tìm $r$ thỏa mãn $r^2-a$ là phi thặng dư bậc hai, đặt $a_0+a_1x=(r-x)^{\frac{p-1}{2}}\bmod (x^2-a)$, khi đó $a_0\equiv 0\pmod p$ và $a_1^{-2}\equiv a\pmod p$.

???+ note "Chứng minh"
    Xét việc chọn một $b$ thỏa mãn $b^2\equiv a\pmod p$, khi đó $(r-b)(r+b)=r^2-a$ là phi thặng dư bậc hai, nên
    
    $$
    (r-b)^{\frac{p-1}{2}}(r+b)^{\frac{p-1}{2}}\equiv -1\pmod p
    $$
    
    Tồn tại đồng cấu vành
    
    $$
    \begin{aligned}
    \phi:\mathbf{F}_p\lbrack x\rbrack/(x^2-a)&\to \mathbf{F}_p\times \mathbf{F}_p\\
    x&\mapsto (b,-b)
    \end{aligned}
    $$
    
    Khi đó
    
    $$
    \begin{aligned}
    (a_0+a_1b,a_0-a_1b)&=\phi(a_0+a_1x)\\
    &=\phi(r-x)^{\frac{p-1}{2}}\\
    &=((r-b)^{\frac{p-1}{2}},(r+b)^{\frac{p-1}{2}})\\
    &=(\pm 1,\mp 1)
    \end{aligned}
    $$
    
    Do đó $2a_0=(\pm 1)+(\mp 1)=0$ còn $2a_1b=(\pm 1)-(\mp 1)=\pm 2$.

### Thuật toán Tonelli–Shanks

Thuật toán Tonelli–Shanks là thuật toán giải phương trình đồng dư $x^2\equiv a\pmod p$ dựa trên logarit rời rạc[^ref1], trong đó $p$ là số nguyên tố lẻ và $a$ là thặng dư bậc hai modulo $p$.

Đặt $p-1=m2^n$, trong đó $m$ là số lẻ. Vẫn dùng phương pháp ngẫu nhiên để tìm $r\in\mathbf{F}_p$ thỏa mãn $r$ là phi thặng dư bậc hai. Đặt $g\equiv r^m\pmod p$ và $b\equiv a^{(m-1)/2}\pmod p$, khi đó tồn tại số nguyên $e\in\lbrace 0,1,2,\dots ,2^n-1\rbrace$ thỏa mãn $ab^2\equiv g^e\pmod p$. Nếu $a$ là thặng dư bậc hai, thì $e$ là số chẵn và $\left(abg^{-e/2}\right)^2\equiv a\pmod p$.

???+ note "Chứng minh"
    Theo định lý nhỏ Fermat, ta có
    
    $$
    g^{2^n} \equiv r^{m2^n} = r^{p-1} \equiv 1 \pmod p.
    $$
    
    Lại do $r$ là phi thặng dư bậc hai, ta có
    
    $$
    g^{2^{n-1}} \equiv r^{m2^{n-1}} = r^{\frac{p-1}{2}} \equiv -1 \pmod p.  
    $$
    
    Do đó, cấp của $g$ modulo $p$ là $2^n$. Lại vì $ab^2\equiv a^m\pmod p$ là nghiệm của $x^{2^n}\equiv 1\pmod p$, nên $a^m$ là một lũy thừa của $g$. Ký hiệu $a^m\equiv g^e\pmod p$.
    
    Vì $a$ là thặng dư bậc hai, nên
    
    $$
    g^{e2^{n-1}} \equiv a^{m2^{n-1}} = a^{\frac{p-1}{2}} \equiv 1 \pmod p.
    $$
    
    Theo tính chất của cấp, ta có $2^n\mid e2^{n-1}$, suy ra $e$ là số chẵn. Vì vậy, $abg^{-e/2}\bmod p$ được định nghĩa tốt, và
    
    $$
    \left(abg^{-e/2}\right)^2 = a^2b^2g^{-e} \equiv a^{m+1}g^{-e} \equiv a \pmod p.
    $$

Vấn đề còn lại là làm sao tính $e$. Tonelli và Shanks đề xuất xác định từng bit nhị phân của $e$ một lần. Biểu diễn $e$ dưới dạng nhị phân là $e=e_0+2e_1+4e_2+\cdots$, trong đó $e_k\in\lbrace 0,1\rbrace$. Vì $a$ là thặng dư bậc hai nên ban đầu $e_0=0$, sau đó sử dụng tính chất sau để xác định lần lượt giá trị của từng $e_k$:

$$
\left(g^eg^{-(e\bmod 2^k)}\right)^{2^{n-1-k}}\equiv g^{2^{n-1}\cdot e_k}\equiv 
\begin{cases}
1\pmod p,&\text{if }e_k=0\\
-1\pmod p,&\text{if }e_k=1
\end{cases}
$$

Trong đó, $g^e\equiv ab^2\pmod p$ đã biết, còn giá trị của $e\bmod 2^k$ có thể tính được từ các bit trước đó $e_0,e_1,\cdots,e_{k-1}$. Tất nhiên, khi cài đặt thuật toán, chỉ cần duy trì trực tiếp tích $g^eg^{-(e\bmod 2^k)}\bmod p$ là được.

## Bài tập

-   [Luogu P5491【Mẫu】Thặng dư bậc hai](https://www.luogu.com.cn/problem/P5491)
-   [「Timus 1132」Square Root](https://acm.timus.ru/problem.aspx?space=1&num=1132)

## Tài liệu tham khảo và chú thích

1.  [Quadratic residue - Wikipedia](https://en.wikipedia.org/wiki/Quadratic_residue)
2.  [Euler's criterion - Wikipedia](https://en.wikipedia.org/wiki/Euler%27s_criterion)

[^ref1]: Daniel. J. Bernstein. Faster Square Roots in Annoying Finite Fields.

[^ref2]: S. Müller, On the computation of square roots in finite fields, Design, Codes and Cryptography, Vol.31, pp. 301-312, 2004.

[^ref3]: A. Menezes, P. van Oorschot and S. Vanstone. Handbook of Applied Cryptography, 1996.

[^ref4]: Alin Bostan, Ryuhei Mori. A Simple and Fast Algorithm for Computing the N-th Term of a Linearly Recurrent Sequence. Available at <https://arxiv.org/abs/2008.08822>.

[^ref5]: [Proofs of quadratic reciprocity - Wikipedia](https://en.wikipedia.org/wiki/Proofs_of_quadratic_reciprocity)

[^ref6]: Carl Friedrich Gauss. Untersuchungen über höhere Arithmetik, 1965. Page 458-462.

[^ref7]: Kobi Kremnizer.[Lectures in number theory 2022](https://courses.maths.ox.ac.uk/pluginfile.php/29788/mod_resource/content/1/numbertheory-2022.pdf). Proposition 4.3.
