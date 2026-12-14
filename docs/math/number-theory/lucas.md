Kiến thức tiên quyết: [Giai thừa modulo](./factorial.md)

## Giới thiệu

Bài viết này thảo luận về bài toán tính hệ số tổ hợp lớn theo modulo. Số tổ hợp, hay còn gọi là hệ số nhị thức, là biểu thức:

$$
\binom{n}{k} = \dfrac{n!}{k!(n-k)!}.
$$

Khi quy mô bài toán không lớn, số tổ hợp có thể được tính thông qua [công thức truy hồi](../combinatorics/combination.md#tính-chất-số-tổ-hợp--hệ-quả-nhị-thức) với độ phức tạp thời gian $O(nk)$; hoặc dưới modulo là số nguyên tố lớn $p>n$, ta có thể tính giai thừa của tử số và mẫu số để giải trong thời gian $O(n)$. Tuy nhiên, khi quy mô bài toán rất lớn ($n\sim 10^{18}$), các phương pháp này không còn phù hợp.

Dựa trên định lý Lucas và phần mở rộng của nó, bài viết này trình bày một phương pháp tính số tổ hợp khi modulo không quá lớn ($m \sim 10^6$). Chính xác hơn, chỉ cần tổng các lũy thừa số nguyên tố trong phân tích thừa số nguyên tố duy nhất $m=\prod p_i^{e_i}$ (tức $\sum p_i^{e_i}$) nằm ở ngưỡng $10^6$ là có thể áp dụng phương pháp này, vì bước tiền xử lý của thuật toán có quy mô xấp xỉ giá trị đó.

## Định lý Lucas

Trước tiên, xét trường hợp modulo là số nguyên tố $p$. Khi đó, ta có định lý Lucas:

???+ note "Định lý Lucas"
    Với số nguyên tố $p$, ta có
    
    $$
    \binom{n}{k}\equiv \binom{\lfloor n/p\rfloor}{\lfloor k/p\rfloor}\binom{n\bmod p}{k\bmod p}\pmod p.
    $$
    
    Trong đó, khi $n<k$, hệ số nhị thức $\dbinom{n}{k}$ được quy ước bằng $0$.

??? note "Chứng minh bằng hàm sinh"
    Xét giá trị của $\displaystyle\binom{p}{n} \bmod p$. Vì
    
    $$
    \binom{p}{n} = \frac{p!}{n!(p-n)!},
    $$
    
    nên khi $n\neq 0,p$, ở mẫu số không có thừa số $p$ nào, còn ở tử số có thừa số $p$, do đó phân thức chắc chắn là bội của $p$, tức số dư khi chia cho $p$ bằng $0$; khi $n=0,p$, phân thức bằng $1$. Vì vậy,
    
    $$
    \binom{p}{n} \equiv [n=0\lor n=p] \pmod p.
    $$
    
    Đặt $f(x) = ax^n + bx^m$. Tổng quát, theo [khai triển nhị thức](../combinatorics/combination.md#định-lý-nhị-thức) và [định lý Fermat nhỏ](./fermat.md#định-lý-nhỏ-fermat), ta có
    
    $$
    \begin{aligned}
    (f(x))^p 
    &= \left(ax^n + bx^m\right)^p \\
    &= \sum_{k=0}^p\binom{p}{k}(ax^n)^k(bx^m)^{p-k}\\
    &\equiv a^px^{pn} + b^px^{pm} \\
    &\equiv a(x^p)^n+b(x^p)^m\\
    &= f(x^p) \pmod p.
    \end{aligned}
    $$
    
    Trong đó, phép đồng dư ở dòng thứ ba sử dụng kết luận đã nêu ở trên, tức chỉ khi $k=0,p$ thì số tổ hợp mới không phải là bội của $p$.
    
    Sử dụng kết luận này, xét khai triển nhị thức:
    
    $$
    \begin{aligned}
    (1+x)^n &= (1+x)^{p\lfloor n/p\rfloor}(1+x)^{n\bmod p} \\
    &\equiv (1+x^p)^{\lfloor n/p\rfloor}(1+x)^{n\bmod p} \pmod p.
    \end{aligned}
    $$
    
    Ở vế trái của đẳng thức, hệ số của hạng tử $x^k$ là
    
    $$
    \binom{n}{k}\bmod p.
    $$
    
    Chuyển sang tính hệ số của hạng tử $x^k$ ở vế phải. Số mũ của các hạng tử trong thừa số thứ nhất bắt buộc phải là bội của $p$, số mũ của các hạng tử trong thừa số thứ hai bắt buộc phải nhỏ hơn $p$, mà cách phân tích $k$ thành tổng của hai phần như vậy là duy nhất theo phép chia có dư: $k=p\lfloor k/p\rfloor +(k\bmod p)$. Do đó, thừa số thứ nhất chỉ có thể đóng góp hạng tử bậc $p\lfloor k/p\rfloor$, còn thừa số thứ hai chỉ có thể đóng góp hạng tử bậc $k\bmod p$. Vì vậy, hệ số của $x^k$ ở vế phải bằng tích hệ số của hai hạng tử tương ứng được đóng góp bởi hai thừa số:
    
    $$
    \binom{\lfloor n/p\rfloor}{\lfloor k/p\rfloor}\binom{n\bmod p}{k\bmod p}\bmod p.
    $$
    
    Cho hệ số hai vế bằng nhau, ta thu được định lý Lucas.

??? note "Chứng minh bằng kết quả giai thừa modulo"
    Phần này trình bày một cách chứng minh dựa trên các kết quả liên quan đến [giai thừa modulo](./factorial.md#trường-hợp-modulo-là-số-nguyên-tố), nhằm tạo sự liên hệ thuận tiện với phần exLucas ở sau. Ta đã biết hệ số nhị thức
    
    $$
    \binom{n}{k} = \dfrac{n!}{k!(n-k)!}.
    $$
    
    Tách lũy thừa của $p$ và các thừa số khác trong giai thừa $n!$, ta thu được phân tích:
    
    $$
    n! = p^{\nu_p(n!)}(n!)_p.
    $$
    
    Từ đó thu được biểu thức của hệ số nhị thức:
    
    $$
    \binom{n}{k} = p^{\nu_p(n!)-\nu_p(k!)-\nu_p((n-k)!)}\dfrac{(n!)_p}{(k!)_p((n-k)!)_p}.
    $$
    
    Cả số mũ $\nu_p(n!)$ và phần dư giai thừa $(n!)_p\bmod p$ đều có công thức truy hồi:
    
    $$
    \begin{aligned}
    \nu_p(n!) &= \lfloor n/p\rfloor+\nu_p( \lfloor n/p\rfloor!),\\
    (n!)_p &\equiv (-1)^{\lfloor n/p\rfloor}\cdot (n\bmod p)!\cdot (\lfloor n/p\rfloor!)_p\pmod p.
    \end{aligned}
    $$
    
    Công thức thứ nhất là hệ quả của công thức Legendre, công thức thứ hai là hệ quả của định lý Wilson.
    
    Thay các công thức truy hồi vào biểu thức của hệ số nhị thức và rút gọn, ta được:
    
    $$
    \begin{aligned}
    \binom{n}{k} &\equiv (-p)^{\lfloor n/p\rfloor-\lfloor k/p\rfloor-\lfloor(n-k)/p\rfloor}\cdot\dfrac{(n\bmod p)!}{(k\bmod p)!((n-k)\bmod p)!} \\
    &\quad \cdot p^{\nu_p(\lfloor n/p\rfloor!)-\nu_p(\lfloor k/p\rfloor!)-\nu_p(\lfloor(n-k)/p\rfloor!)}\dfrac{(\lfloor n/p\rfloor!)_p}{(\lfloor k/p\rfloor!)_p(\lfloor(n-k)/p\rfloor!)_p} \pmod p.
    \end{aligned}
    $$
    
    Bây giờ xét giá trị của $\lfloor n/p\rfloor-\lfloor k/p\rfloor-\lfloor(n-k)/p\rfloor$. Vì ta có
    
    $$
    \begin{aligned}
    n &= \lfloor n/p\rfloor p + (n\bmod p),\\
    k &= \lfloor k/p\rfloor p + (k\bmod p),\\
    n-k &= \lfloor (n-k)/p\rfloor p + ((n-k)\bmod p),\\
    \end{aligned}
    $$
    
    nên lấy phương trình thứ nhất trừ đi hai phương trình sau, ta thu được
    
    $$
    (\lfloor n/p\rfloor-\lfloor k/p\rfloor-\lfloor(n-k)/p\rfloor)p = (k\bmod p)+((n-k)\bmod p)-(n\bmod p).
    $$
    
    Ở vế phải, tổng hai số hạng đầu nhỏ hơn hẳn $2p$, còn số hạng thứ ba $n\bmod p$ chính là phần dư của tổng hai số hạng đầu khi chia cho $p$, nên vế phải chắc chắn không âm nhưng nhỏ hơn $2p$, lại phải là bội của $p$, suy ra nó chỉ có thể bằng $0$ hoặc $p$. Điều này cho thấy $\lfloor n/p\rfloor-\lfloor k/p\rfloor-\lfloor(n-k)/p\rfloor$ chỉ có thể bằng $0$ hoặc $1$:
    
    -   Nếu giá trị này bằng $0$, khi đó ta cũng có $(n\bmod p) = (k\bmod p)+((n-k)\bmod p)$. Do đó, số mũ của thừa số thứ nhất trong biểu thức trên bằng $0$, tức thừa số đó bằng $1$; thừa số thứ hai chính là $\dbinom{n\bmod p}{k\bmod p}$; còn thừa số thứ ba theo khai triển ở trên (lưu ý lúc này $\lfloor(n-k)/p\rfloor=\lfloor n/p\rfloor-\lfloor k/p\rfloor$) chính bằng $\dbinom{\lfloor n/p\rfloor}{\lfloor k/p\rfloor}$. Khi đó, định lý Lucas đúng;
    -   Nếu giá trị này bằng $1$, số mũ của thừa số thứ nhất bằng $1$, nên thừa số đó bằng $0$ (modulo $p$), suy ra phần dư của hệ số nhị thức bằng $0$. Đồng thời, $\dbinom{n\bmod p}{k\bmod p}$ ở vế phải của đẳng thức cần chứng minh trong định lý Lucas cũng chắc chắn bằng $0$, vì khi đó bắt buộc phải có $(n\bmod p)<(k\bmod p)$; nếu không, ta sẽ có
    
        $$
        ((n-k)\bmod p) = p + (n\bmod p) - (k\bmod p) \ge p.
        $$
    
        Điều này rõ ràng mâu thuẫn với định nghĩa của phép chia lấy dư.
    
    Tổng hợp cả hai trường hợp, ta chứng minh được định lý Lucas. Cách chứng minh này cho thấy khi tính số tổ hợp theo modulo nguyên tố, kết quả thu được từ định lý Lucas và từ thuật toán exLucas là tương đương nhau.

Định lý Lucas chỉ ra rằng khi modulo là số nguyên tố $p$, việc tính hệ số tổ hợp lớn có thể quy về việc tính các hệ số tổ hợp có kích thước nhỏ hơn. Ở vế phải, số tổ hợp thứ nhất có thể tiếp tục đệ quy cho đến khi $k=0$; số tổ hợp thứ hai có thể tính trực tiếp hoặc tiền xử lý trước. Viết dưới dạng mã nguồn sẽ như sau:

???+ example "Minh họa"
    ```cpp
    long long Lucas(long long n, long long k, long long p) {
      if (k == 0) return 1;
      return (C(n % p, k % p, p) * Lucas(n / p, k / p, p)) % p;
    }
    ```

Trong đó, `C(n, k, p)` dùng để tính hệ số tổ hợp kích thước nhỏ.

Quá trình đệ quy thực hiện tối đa $O(\log_p n)$ lần, do đó độ phức tạp của thuật toán là $O(f(p)+g(p)\log_p n)$, trong đó $f(p)$ là độ phức tạp tiền xử lý số tổ hợp, và $g(p)$ là độ phức tạp cho một lần tính số tổ hợp.

### Cài đặt tham khảo

Cài đặt tham khảo dưới đây tiền xử lý giai thừa và nghịch đảo modulo của chúng trong phạm vi $p$ với thời gian $O(p)$, sau đó có thể tính một số tổ hợp bất kỳ trong thời gian $O(1)$:

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/lucas/lucas.cpp"
    ```

Độ phức tạp thời gian của cài đặt này là $O(p+T\log_p n)$, trong đó $T$ là số lượng truy vấn.

## Thuật toán exLucas

Định lý Lucas yêu cầu modulo $p$ phải là số nguyên tố; khi modulo không phải số nguyên tố, ta cần sử dụng thuật toán exLucas. Tuy mang tên như vậy, quá trình thực hiện của thuật toán này thực tế không dùng đến định lý Lucas. Bước mấu chốt của nó là [tính giai thừa modulo lũy thừa số nguyên tố](./factorial.md). Chứng minh thứ hai ở phần trên đã chỉ ra mối liên hệ giữa nó và định lý Lucas.

### Trường hợp modulo là lũy thừa số nguyên tố

Trước hết xét trường hợp modulo là lũy thừa của số nguyên tố $p^\alpha$. Tách lũy thừa của $p$ và các thừa số khác trong giai thừa $n!$, ta thu được phân tích:

$$
n! = p^{\nu_p(n!)}(n!)_p.
$$

Trong đó, $\nu_p(n!)$ là số mũ của $p$ trong phân tích thừa số nguyên tố của $n!$, còn $(n!)_p$ hiển nhiên nguyên tố cùng nhau với $p$. Do đó, số tổ hợp có thể viết thành:

$$
\binom{n}{k} = p^{\nu_p(n!)-\nu_p(k!)-\nu_p((n-k)!)}\dfrac{(n!)_p}{(k!)_p((n-k)!)_p}.
$$

Các đại lượng như $\nu_p(n!)$ trong biểu thức có thể tính qua [công thức Legendre](./factorial.md#công-thức-legendre), còn các đại lượng như $(n!)_p$ có thể tính qua [quan hệ truy hồi](./factorial.md#trường-hợp-modulo-là-lũy-thừa-của-số-nguyên-tố). Vì thành phần sau nguyên tố cùng nhau với $p^\alpha$, nghịch đảo modulo của tích ở mẫu số có thể tính bằng [thuật toán Euclid mở rộng](./inverse.md#thuật-toán-euclid-mở-rộng). Bài toán được giải quyết.

Lưu ý rằng nếu số mũ $\nu_p(n!)-\nu_p(k!)-\nu_p((n-k)!)\ge\alpha$, số dư chắc chắn bằng $0$, không cần tính toán thêm.

### Trường hợp modulo tổng quát

Đối với trường hợp $m$ là hợp số tổng quát, trước tiên ta chỉ cần [phân tích thừa số nguyên tố](./pollard-rho.md) của nó:

$$
m = p_1^{\alpha_1}p_2^{\alpha_2}\cdots p_s^{\alpha_s}.
$$

Sau đó, tính riêng số dư của hệ số tổ hợp $\dbinom{n}{k}$ theo modulo $p_i^{\alpha_i}$, ta thu được $s$ phương trình đồng dư:

$$
\begin{cases}
\dbinom{n}{k} \equiv r_1 &\pmod{p_1^{\alpha_1}}, \\
\dbinom{n}{k} \equiv r_2 &\pmod{p_2^{\alpha_2}}, \\
\quad\quad\cdots\\
\dbinom{n}{k} \equiv r_s &\pmod{p_s^{\alpha_s}}.
\end{cases}
$$

Cuối cùng, sử dụng [Định lý thặng dư Trung Hoa](./crt.md) để tìm số dư theo modulo $m$.

### Cài đặt tham khảo

Cuối cùng, dưới đây là cài đặt tham khảo cho bài tập mẫu [Hệ số nhị thức](https://loj.ac/p/181).

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/lucas/exlucas.cpp"
    ```

Khi tiền xử lý, thuật toán này phân tích modulo $m$ thành các lũy thừa số nguyên tố, sau đó với mọi $p^\alpha$ tiến hành tiền xử lý tích của tất cả các số tự nhiên từ $1$ đến $p^\alpha$ không phải bội của $p$, cùng với hệ số tương ứng của nó khi gộp đáp án bằng Định lý thặng dư Trung Hoa. Độ phức tạp thời gian tiền xử lý là $O(\sqrt{m}+\sum_ip_i^{\alpha_i})$. Với mỗi truy vấn, độ phức tạp là $O(\log m+\sum_i\log_{p_i}n)$, trong đó hai số hạng lần lượt là độ phức tạp tính nghịch đảo modulo và độ phức tạp tính số mũ, phần dư giai thừa.

## Bài tập

-   [Luogu3807【Mẫu】Định lý Lucas](https://www.luogu.com.cn/problem/P3807)
-   [SDOI2010 古代猪文 Định lý Lucas](https://loj.ac/problem/10229)
-   [Luogu4720【Mẫu】exLucas](https://www.luogu.com.cn/problem/P4720)
-   [Ceizenpok’s formula](http://codeforces.com/gym/100633/problem/J)
