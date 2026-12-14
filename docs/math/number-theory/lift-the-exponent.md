## Nội dung

Bổ đề nâng số mũ (Lift the Exponent, LTE) là một định lý khá thường dùng trong số học sơ cấp.

Định nghĩa $\nu_p(n)$ là số mũ của thừa số nguyên tố $p$ trong phân tích tiêu chuẩn của số nguyên $n$, tức là $\nu_p(n)$ thỏa mãn $p^{\nu_p(n)}\mid n$ và $p^{\nu_p(n)+1}\nmid n$.

Do nội dung của bổ đề nâng số mũ khá dài, chúng ta chia nó thành ba phần để giới thiệu:

Trong các phần dưới đây, giả sử $p$ là số nguyên tố, $x,y$ là các số nguyên thỏa mãn $p\nmid x$ và $p\nmid y$, và $n$ là số nguyên dương.

### Phần thứ nhất

Với mọi số nguyên tố $p$ và số nguyên $n$ thỏa mãn $(n,p)=1$,

1.  Nếu $p\mid x-y$, thì:

    $$
    \nu_p\left(x^n-y^n\right)=\nu_p(x-y)
    $$

2.  Nếu $p\mid x+y$, thì với $n$ lẻ ta có:

    $$
    \nu_p\left(x^n+y^n\right)=\nu_p(x+y)
    $$

???+ note "Chứng minh"
    Nếu $p\mid x-y$, thì không khó để nhận thấy $p\mid x-y\iff x\equiv y\pmod p$, khi đó hiển nhiên có:
    
    $$
    \sum_{i=0}^{n-1}x^iy^{n-1-i}\equiv nx^{n-1}\not\equiv 0\pmod p
    $$
    
    Từ đó kết hợp với $x^n-y^n=(x-y)\sum_{i=0}^{n-1}x^iy^{n-1-i}$ suy ra mệnh đề được chứng minh.
    
    Trường hợp $p\mid x+y$ được chứng minh tương tự.

### Phần thứ hai

Nếu $p$ là số nguyên tố lẻ,

1.  Nếu $p\mid x-y$, thì:

    $$
    \nu_p\left(x^n-y^n\right)=\nu_p(x-y)+\nu_p(n)
    $$

2.  Nếu $p\mid x+y$, thì với $n$ lẻ ta có:

    $$
    \nu_p\left(x^n+y^n\right)=\nu_p(x+y)+\nu_p(n)
    $$

???+ note "Chứng minh"
    Nếu $p\mid x-y$, đặt $y=x+kp$, ta chỉ cần chứng minh cho trường hợp $p\mid n$.
    
    -   Nếu $n=p$, theo định lý nhị thức:
    
        $$
        \begin{aligned}
            \sum_{i=0}^{p-1}x^{p-1-i}y^i&=\sum_{i=0}^{p-1}x^{p-1-i}\sum_{j=0}^i\binom{i}{j}x^j(kp)^{i-j}\\
            &\equiv px^{p-1} \pmod{p^2}\\
        \end{aligned}
        $$
    
        Do đó
    
        $$
        \nu_p\left(x^n-y^n\right)=\nu_p(x-y)+1
        $$
    -   Nếu $n=p^a$, theo quy nạp toán học ta thu được
    
        $$
        \nu_p\left(x^n-y^n\right)=\nu_p(x-y)+a
        $$
    
    Vì vậy mệnh đề được chứng minh.
    
    Trường hợp $p\mid x+y$ được chứng minh tương tự.

### Phần thứ ba

Nếu $p=2$ và $p\mid x-y$,

1.  Với $n$ lẻ ta có (giống mục 1 của phần thứ nhất):

    $$
    \nu_p\left(x^n-y^n\right)=\nu_p(x-y)
    $$

2.  Với $n$ chẵn ta có:

    $$
    \nu_p\left(x^n-y^n\right)=\nu_p(x-y)+\nu_p(x+y)+\nu_p(n)-1
    $$

Ngoài ra, với các $x,y,n$ nêu trên, ta có:

Nếu $4\mid x-y$, thì:

-   $\nu_2(x+y)=1$
-   $\nu_2\left(x^n-y^n\right)=\nu_2(x-y)+\nu_2(n)$

???+ note "Chứng minh"
    Ta chỉ cần chứng minh trường hợp $n$ chẵn. Do lúc này $p\nmid \dbinom{p}{2}$, nên ta không thể dùng phương pháp ở phần thứ hai để chứng minh.
    
    Đặt $n=2^a b$, trong đó $a=\nu_p(n)$, $2\nmid b$, khi đó
    
    $$
    \begin{aligned}
        \nu_p\left(x^n-y^n\right)&=\nu_p\left(x^{2^a}-y^{2^a}\right)\\
        &=\nu_p\left((x-y)(x+y)\prod_{i=1}^{a-1}\left(x^{2^i}+y^{2^i}\right)\right)
    \end{aligned}
    $$
    
    Chú ý rằng $2\mid x-y\implies 4\mid x^2-y^2$, do đó $(\forall i\geq 1),~~x^{2^i}+y^{2^i}\equiv 2\pmod 4$, từ đó biểu thức trên trở thành:
    
    $$
    \nu_p\left(x^n-y^n\right)=\nu_p(x-y)+\nu_p(x+y)+\nu_p(n)-1
    $$
    
    Vì vậy mệnh đề được chứng minh.

## Tài liệu tham khảo

1.  [Lifting-the-exponent lemma - Wikipedia](https://en.wikipedia.org/wiki/Lifting-the-exponent_lemma)
