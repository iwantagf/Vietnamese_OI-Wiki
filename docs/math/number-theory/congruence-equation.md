author: iamtwz, aofall, CCXXXI, CoelacanthusHex, Great-designer, Marcythm, Persdre, shuzhouliu, Tiphereth-A, Xeonacid

## Định nghĩa

???+ abstract "Phương trình đồng dư"
    Với số nguyên dương $m$ và đa thức một biến hệ số nguyên $f(x)=\sum_{i=0}^n a_ix^i$, trong đó ẩn số $x\in\mathbf{Z}_m$, phương trình có dạng
    
    $$
    f(x)\equiv 0\pmod m\tag{1}
    $$
    
    được gọi là **phương trình đồng dư** (Congruence Equation) một ẩn $x$ modulo $m$.
    
    Nếu $a_n\not\equiv 0\pmod m$, thì phương trình trên được gọi là phương trình đồng dư bậc $n$.
    
    Tương tự có thể định nghĩa hệ phương trình đồng dư.

Về nội dung liên quan đến phương trình và hệ phương trình đồng dư bậc nhất, vui lòng xem [Phương trình đồng dư tuyến tính](./linear-equation.md) và [Định lý thặng dư Trung Hoa](./crt.md).

Bài viết này trước tiên nghiên cứu tính giải được và cấu trúc tập nghiệm của phương trình đồng dư, sau đó sẽ giới thiệu sơ lược cách giải phương trình đồng dư bậc cao.

Theo [Định lý thặng dư Trung Hoa](./crt.md), việc giải phương trình đồng dư theo modulo hợp số $m$ có thể quy về việc giải theo modulo lũy thừa số nguyên tố. Do đó dưới đây chỉ giới thiệu lý thuyết liên quan đến phương trình đồng dư modulo lũy thừa số nguyên tố và phương trình đồng dư modulo số nguyên tố.

## Phương trình đồng dư modulo lũy thừa số nguyên tố

Dưới đây giả sử modulo $m=p^e~(p\in\mathbf{P},~e\in\mathbf{Z}_{>1})$.

Nhận thấy rằng, nếu $x_0$ là nghiệm của phương trình

$$
f(x)\equiv 0\pmod{p^e}
$$

thì $x_0$ là nghiệm của phương trình

$$
f(x)\equiv 0\pmod{p^{e-1}}
$$

Điều này gợi ý chúng ta thử xây dựng nghiệm của lũy thừa modulo cao hơn thông qua nghiệm của lũy thừa modulo thấp hơn. Ta có định lý sau:

???+ note "Định lý 1 (Bổ đề Hensel)"
    Với số nguyên tố $p$ và số nguyên $e>1$, lấy đa thức hệ số nguyên $f(x)=\sum_{i=0}^na_ix^i~(p^e\nmid a_n)$, đặt $f'(x)=\sum_{i=1}^nia_ix^{i-1}$ là đạo hàm của nó. Giả sử $x_0$ là nghiệm của phương trình
    
    $$
    f(x)\equiv 0\pmod{p^{e-1}}\tag{2}
    $$
    
    khi đó:
    
    1.  Nếu $f'(x_0)\not\equiv 0\pmod p$, thì tồn tại số nguyên $t$ sao cho
    
        $$
        x=x_0+p^{e-1}t \tag{3}
        $$
    
        là nghiệm của phương trình
    
        $$
        f(x)\equiv 0\pmod{p^e} \tag{4}
        $$
    
        .
    2.  Nếu $f'(x_0)\equiv 0\pmod p$ và $f(x_0)\equiv 0\pmod{p^e}$, thì với $t=0,1,\dots,p-1$, các giá trị $x$ xác định bởi công thức $(3)$ đều là nghiệm của phương trình $(4)$.
    3.  Nếu $f'(x_0)\equiv 0\pmod p$ và $f(x_0)\not\equiv 0\pmod{p^e}$, thì không thể xây dựng nghiệm của phương trình $(4)$ từ công thức $(3)$.

???+ note "Chứng minh"
    Ta giả sử công thức $(3)$ là nghiệm của phương trình $(4)$, tức là
    
    $$
    f(x_0+p^{e-1}t)\equiv 0\pmod{p^e}
    $$
    
    Sau khi rút gọn ta thu được
    
    $$
    f(x_0)+p^{e-1}tf'(x_0)\equiv 0\pmod{p^e}
    $$
    
    Do đó
    
    $$
    tf'(x_0)\equiv -\frac{f(x_0)}{p^{e-1}}\pmod p\tag{5}
    $$
    
    1.  Nếu $f'(x_0)\not\equiv 0\pmod p$, thì phương trình $(5)$ theo $t$ có nghiệm duy nhất $t_0$, thay vào công thức $(3)$ có thể kiểm chứng đó là nghiệm của phương trình $(4)$.
    2.  Nếu $f'(x_0)\equiv 0\pmod p$ và $f(x_0)\equiv 0\pmod{p^e}$, thì mọi $t$ đều làm cho phương trình $(5)$ thỏa mãn, thay vào công thức $(3)$ có thể kiểm chứng chúng đều là nghiệm của phương trình $(4)$.
    3.  Nếu $f'(x_0)\equiv 0\pmod p$ và $f(x_0)\not\equiv 0\pmod{p^e}$, thì phương trình $(5)$ vô nghiệm, từ đó không thể xây dựng nghiệm của phương trình $(4)$ từ công thức $(3)$.

Từ đó ta có hệ quả:

???+ note "Hệ quả 1"
    Với $p$, $e$, $f(x)$, $x_0$ trong Định lý 1,
    
    1.  Nếu $s$ là nghiệm của phương trình $f(x)\equiv 0\pmod p$, và $f'(s)\not\equiv 0\pmod p$, thì tồn tại $x_s\in\mathbf{Z}_{p^e}$, $x_s\equiv s\pmod p$ sao cho $x_s$ là nghiệm của phương trình $(4)$.
    2.  Nếu phương trình $f(x)\equiv 0\pmod p$ và $f'(x)\equiv 0\pmod p$ không có nghiệm chung, thì số nghiệm của phương trình $(4)$ và phương trình $f(x)\equiv 0\pmod p$ là bằng nhau.

Như vậy chúng ta có thể quy phương trình đồng dư modulo lũy thừa số nguyên tố về trường hợp phương trình đồng dư modulo số nguyên tố.

## Phương trình đồng dư modulo số nguyên tố

Dưới đây đặt $p\in\mathbf{P}$, đa thức hệ số nguyên $f(x)=\sum_{i=0}^na_ix^i$, trong đó $p\nmid a_n$, $x\in\mathbf{Z}_p$.

???+ note "Định lý 2"
    Nếu phương trình
    
    $$
    f(x)\equiv 0\pmod p\tag{6}
    $$
    
    có $k$ nghiệm phân biệt $x_1,x_2,\dots,x_k~(k\leq n)$, thì
    
    $$
    f(x)\equiv g(x)\prod_{i=1}^k(x-x_i)\pmod p,
    $$
    
    trong đó $\deg g=n-k$ và $[x^{n-k}]g(x)=a_n$.

???+ note "Chứng minh"
    Áp dụng quy nạp toán học theo $k$.
    
    -   Khi $k=1$, thực hiện phép chia có dư đa thức, ta có $f(x)=(x-x_1)g(x)+r$, trong đó $r\in\mathbf{Z}$.
    
        Từ $f(x_1)\equiv 0\pmod p$ suy ra $r\equiv 0\pmod p$, do đó $f(x)\equiv(x-x_1)g(x)\pmod p$.
    -   Giả sử mệnh đề đúng với trường hợp $k-1$ ($k>1$), nay giả sử $f(x)$ có $k$ nghiệm phân biệt $x_1,x_2,\dots,x_k$, thì $f(x)\equiv(x-x_1)h(x)\pmod p$, suy ra
    
        $$
        (\forall i=2,3,\dots,k),~~0\equiv f(x_i)\equiv (x_i-x_1)h(x_i)\pmod p
        $$
    
        Từ đó $h(x)$ có $k-1$ nghiệm phân biệt $x_2,x_3,\dots,x_k$, theo giả thiết quy nạp ta có
    
        $$
        h(x)\equiv g(x)\prod_{i=2}^k(x-x_i)\pmod p
        $$
    
        trong đó $\deg g=n-k$ và $[x^{n-k}]g(x)=a_n$.
    
        Vậy mệnh đề được chứng minh.

???+ note "Hệ quả 2"
    Với số nguyên tố $p$,
    
    -   $(\forall x\in\mathbf{Z}),~~x^{p-1}-1 \equiv \prod_{i=1}^{p-1}(x-i)\pmod p$.
    -   ([Định lý Wilson](./factorial.md#định-lý-wilson)) $(p-1)! \equiv -1 \pmod p$.

???+ note "Định lý 3 (Định lý Lagrange)"
    Phương trình $(6)$ có tối đa $n$ nghiệm phân biệt.

???+ note "Chứng minh"
    Giả sử $f(x)$ có $n+1$ nghiệm phân biệt $x_1,x_2,\dots,x_{n+1}$, thì theo Định lý 2, đối với $x_1,x_2,\dots,x_n$ ta có
    
    $$
    f(x)\equiv a_n\prod_{i=1}^n(x-x_i)\pmod p
    $$
    
    Thay $x=x_{n+1}$, ta có
    
    $$
    0\equiv f(x_{n+1})\equiv a_n\prod_{i=1}^n(x_{n+1}-x_i)\pmod p
    $$
    
    Mà vế phải hiển nhiên không phải là bội của $p$, do đó giả sử mâu thuẫn.

???+ note "Hệ quả 3"
    Nếu số nghiệm của phương trình đồng dư $\sum_{i=0}^nb_ix^i\equiv 0\pmod p$ lớn hơn $n$, thì
    
    $$
    (\forall i=0,1,\dots,n),~~p\mid b_i.
    $$

???+ note "Định lý 4"
    Nếu số nghiệm của phương trình $(6)$ khác $p$, thì chắc chắn tồn tại đa thức hệ số nguyên $r(x)$ thỏa mãn $\deg r<p$ sao cho $f(x)\equiv 0\pmod p$ và $r(x)\equiv 0\pmod p$ có cùng tập nghiệm.

???+ note "Chứng minh"
    Không mất tính tổng quát giả sử $n\geq p$, thực hiện phép chia có dư đa thức đối với $f(x)$
    
    $$
    f(x)=g(x)\left(x^p-x\right)+r(x)
    $$
    
    trong đó $\deg r<p$.
    
    Theo [Định lý nhỏ Fermat](./fermat.md) ta biết với mọi số nguyên $x$ đều có $x^p\equiv x\pmod p$, do đó
    
    -   Nếu $r(x)\equiv 0\pmod p$, thì theo Hệ quả 2 ta biết $f(x)$ có $p$ nghiệm phân biệt.
    -   Nếu $r(x)\not\equiv 0\pmod p$, thì từ $f(x)\equiv r(x)\pmod p$ ta biết $f(x)$ và $r(x)$ có cùng tập nghiệm.

Sử dụng định lý này có thể hạ bậc phương trình đồng dư.

???+ note "Định lý 5"
    Giả sử $n\leq p$, khi đó phương trình
    
    $$
    x^n+\sum_{i=0}^{n-1}a_ix^i\equiv 0\pmod p\tag{7}
    $$
    
    có $n$ nghiệm khi và chỉ khi tồn tại đa thức hệ số nguyên $q(x)$, $r(x)~(\deg r < n)$ sao cho
    
    $$
    x^p-x=f(x)q(x)+pr(x). \tag{8}
    $$

???+ note "Chứng minh"
    -   Điều kiện cần: Theo phép chia đa thức ta biết tồn tại đa thức hệ số nguyên $q(x)$, $r_1(x)~(\deg r_1 < n)$ sao cho
    
        $$
        x^p-x=f(x)q(x)+r_1(x).
        $$
    
        Nếu phương trình $(7)$ có $n$ nghiệm, thì $r_1\equiv 0\pmod p$ cũng có $n$ nghiệm giống như vậy, suy ra theo Hệ quả 3 tồn tại đa thức hệ số nguyên $r(x)$ thỏa mãn $r_1(x)=pr(x)$, từ đó mệnh đề được chứng minh.
    -   Điều kiện đủ: Nếu công thức $(8)$ đúng, thì theo [Định lý nhỏ Fermat](./fermat.md) ta biết, với mọi số nguyên $x$,
    
        $$
        0\equiv x^p-x\equiv f(x)q(x)\pmod p.
        $$
    
        Tức là phương trình $f(x)q(x)\equiv 0\pmod p$ có $p$ nghiệm.
    
        Gọi số nghiệm của phương trình $(7)$ là $s$, thì theo Định lý Lagrange ta biết $s\leq n$.
    
        Lại do $\deg q=p-n$, theo Định lý Lagrange ta biết số nghiệm của $q(x)\equiv 0\pmod p$ không vượt quá $p-n$, mà tập nghiệm của phương trình $f(x)q(x)\equiv 0\pmod p$ là hợp của tập nghiệm của $f(x)\equiv 0\pmod p$ và tập nghiệm của $q(x)\equiv 0\pmod p$, nên $s+(p-n)\geq p$, suy ra $s\geq n$.
    
        Do đó $s=n$.

Đối với đa thức không monic, vì $\mathbf{Z}_p$ là một trường, nên có thể đưa nó về đa thức monic, từ đó áp dụng định lý này.

???+ note "Định lý 6"
    Giả sử $n\mid p-1$, $p\nmid a$, khi đó phương trình
    
    $$
    x^n\equiv a\pmod p\tag{9}
    $$
    
    có nghiệm khi và chỉ khi
    
    $$
    a^{\frac{p-1}{n}}\equiv 1\pmod p.
    $$
    
    Hơn nữa, nếu $(9)$ có nghiệm, thì số nghiệm là $n$.

???+ note "Note"
    Cấu trúc cụ thể của tập nghiệm phương trình $(9)$ có thể xem tại [Thặng dư bậc k](./residue.md).

???+ note "Chứng minh"
    -   Điều kiện cần: Nếu phương trình $(9)$ có nghiệm $x_0$, thì
    
        $$
        a^{\frac{p-1}{n}}\equiv {\left(x_0^n\right)}^{\frac{p-1}{n}}\equiv 1\pmod p
        $$
    -   Điều kiện đủ: Nếu $a^{\frac{p-1}{n}}\equiv 1\pmod p$, thì
    
        $$
        \begin{aligned}
            x^p-x&=x\left(x^{p-1}-1\right)\\
            &=x\left(\left(x^n\right)^{\frac{p-1}{n}}-a^{\frac{p-1}{n}}+a^{\frac{p-1}{n}}-1\right)\\
            &=\left(x^n-a\right)P(x)+x\left(a^{\frac{p-1}{n}}-1\right)\\
        \end{aligned}
        $$
    
        trong đó $P(x)$ là một đa thức hệ số nguyên nào đó, do đó theo Định lý 5 ta biết phương trình $(9)$ có $n$ nghiệm.

## Phương pháp giải phương trình (hệ phương trình) đồng dư bậc cao

Trước hết chúng ta có thể nhờ [Định lý thặng dư Trung Hoa](./crt.md) để chuyển việc giải **hệ phương trình đồng dư** về giải **phương trình đồng dư**, cũng như chuyển việc giải phương trình đồng dư modulo **hợp số** $m$ về giải phương trình đồng dư modulo **lũy thừa số nguyên tố**. Sau đó chúng ta nhờ [Định lý 1](#phương-trình-đồng-dư-modulo-lũy-thừa-số-nguyên-tố) để chuyển việc giải phương trình đồng dư modulo **lũy thừa số nguyên tố** về giải phương trình đồng dư modulo **số nguyên tố**.

Kết hợp một số định lý về phương trình đồng dư modulo số nguyên tố, ta chỉ cần xét cách giải phương trình

$$
x^n+\sum_{i=0}^{n-1}a_ix^i\equiv 0\pmod p
$$

trong đó $p$ là số nguyên tố, $n<p$.

Thay $x$ bằng $x-\dfrac{a_{n-1}}{n}$ có thể khử được số hạng $x^{n-1}$, từ đó chỉ cần xét cách giải phương trình

$$
x^n+\sum_{i=0}^{n-2}a_ix^i\equiv 0\pmod p\tag{10}
$$

trong đó $p$ là số nguyên tố, $n<p$.

-   Nếu $n=1$, cách giải xem tại [Phương trình đồng dư tuyến tính](./linear-equation.md).
-   Nếu $n=2$, cách giải xem tại [Thặng dư bậc hai](./quad-residue.md).
-   Nếu phương trình $(10)$ có thể đưa về dạng

    $$
    x^n\equiv a\pmod p,
    $$

    thì cách giải xem tại [Thặng dư bậc k](./residue.md).

## Tài liệu tham khảo

1.  [Congruence Equation -- from Wolfram MathWorld](https://mathworld.wolfram.com/CongruenceEquation.html)
2.  [Lagrange's theorem (number theory) - Wikipedia](https://en.wikipedia.org/wiki/Lagrange%27s_theorem_%28number_theory%29)
3.  Phan Thừa Động, Phan Thừa Bưu. Sơ đẳng số luận (初等数论).
4.  Phùng Khắc Cần. Sơ đẳng số luận và ứng dụng (初等数论及其应用).
5.  Mẫn Tự Hạc, Nghiêm Sĩ Kiện. Sơ đẳng số luận (初等数论).
