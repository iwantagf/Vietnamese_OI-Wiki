Kiến thức tiên quyết: [Logarit rời rạc](./discrete-logarithm.md)

Bài viết này thảo luận về thặng dư bậc cao và căn đơn vị theo modulo, đồng thời giới thiệu các thuật toán thực hiện phép khai căn theo modulo.

## Thặng dư bậc cao

Thặng dư bậc cao trong phép toán modulo có thể được hiểu là việc xét tính khả thi của phép khai căn bậc cao theo modulo. Đây là sự tổng quát hóa của [Thặng dư bậc hai](./quad-residue.md).

???+ abstract "Thặng dư bậc $k$"
    Cho số nguyên $k\geq 2$, số nguyên $a$ và số nguyên dương $m$ nguyên tố cùng nhau. Nếu tồn tại số nguyên $x$ sao cho
    
    $$
    x^k\equiv a\pmod m,
    $$
    
    thì $a$ được gọi là **thặng dư bậc $k$** ($k$-th residue) modulo $m$, và $x$ được gọi là **căn bậc $k$** ($k$-th root) của $a$ modulo $m$; ngược lại, $a$ được gọi là **phi thặng dư bậc $k$** ($k$-th nonresidue) modulo $m$.

Nói cách khác, căn bậc $k$ của $a$ modulo $m$ tồn tại khi và chỉ khi $a$ là thặng dư bậc $k$ modulo $m$.

### Tính chất

Tương tự thặng dư bậc hai, ta có thể xét bài toán kiểm tra thặng dư bậc $k$, số lượng căn bậc $k$ cũng như số lượng lớp thặng dư bậc $k$. Giống như các bài toán [phương trình đồng dư](./congruence-equation.md) khác, ta có thể thông qua [Định lý thặng dư Trung Hoa](./crt.md) để quy về trường hợp modulo là lũy thừa số nguyên tố. Dựa vào việc căn nguyên thủy có tồn tại hay không, trường hợp này được chia tiếp thành modulo lũy thừa số nguyên tố lẻ và modulo là lũy thừa của $2$.

Trường hợp modulo lũy thừa số nguyên tố lẻ tương đối đơn giản. Thực tế, đối với mọi trường hợp tồn tại căn nguyên thủy, đều có kết luận sau:

???+ note "Định lý"
    Cho số nguyên $k\geq 2$, số nguyên $a$ và số nguyên dương $m$ nguyên tố cùng nhau. Giả sử tồn tại căn nguyên thủy modulo $m$, và $g$ là một căn nguyên thủy modulo $m$. Ký hiệu $d=\gcd(k,\varphi(m))$ và $d'=\dfrac{\varphi(m)}{d}$, trong đó $\varphi(m)$ là [hàm Euler](./euler-totient.md). Khi đó, ta có:
    
    1.  $a$ là thặng dư bậc $k$ modulo $m$ khi và chỉ khi
    
        $$
        a^{d'} \equiv 1 \pmod m.
        $$
    2.  Khi $a$ là thặng dư bậc $k$ modulo $m$, theo nghĩa đồng dư, $a$ có đúng $d$ căn bậc $k$ phân biệt modulo $m$, và chúng có dạng
    
        $$
        x \equiv g^{y_0+id'}\pmod m,~0\le y_0 < d',~i=0,1,\cdots,d-1.
        $$
    3.  Số lượng lớp thặng dư bậc $k$ modulo $m$ là $d'$, và tập hợp tất cả chúng chính là
    
        $$
        \{g^{di}\bmod m : 0 \le i < d'\}.
        $$

??? note "Chứng minh"
    Vì $a\perp m$ nên $x\perp m$. Vì $g$ là căn nguyên thủy modulo $m$, cả $x$ và $a$ đều đồng dư với một lũy thừa nào đó của $g$. Đặt $x\equiv g^y\pmod m$, phương trình $x^k\equiv a\pmod m$ tương đương với
    
    $$
    g^{ky} \equiv g^{\operatorname{ind}_g a}\pmod m.
    $$
    
    Trong đó, $\operatorname{ind}_g a$ là logarit rời rạc. Theo [tính chất của cấp](./primitive-root.md#cấu-trúc-tuần-hoàn-của-lũy-thừa) và $\delta_m(g)=\varphi(m)$, điều này tương đương với phương trình đồng dư
    
    $$
    ky \equiv \operatorname{ind}_g a \pmod{\varphi(m)}.
    $$
    
    Đây là một [phương trình đồng dư tuyến tính](./linear-equation.md) ẩn $y$. Áp dụng phân tích về cấu trúc nghiệm tại trang đó, ta biết rằng phương trình có nghiệm khi và chỉ khi $d\mid\operatorname{ind}_g a$, và nghiệm tổng quát có dạng
    
    $$
    y \equiv y_0 + id' \pmod{\varphi(m)},~0\le y_0 < d',~i=0,1,\cdots,d-1.
    $$
    
    Từ đó, ta gần như thu được toàn bộ nội dung của định lý; điều duy nhất cần giải thích thêm là điều kiện kiểm tra $a^{d'} \equiv 1 \pmod m$. Theo [tính chất 3 của cấp](./primitive-root.md#cấu-trúc-tuần-hoàn-của-lũy-thừa), ta có
    
    $$
    \delta_m(a) = \delta_m(g^{\operatorname{ind}_g a}) = \dfrac{\varphi(m)}{\gcd(\varphi(m),\operatorname{ind}_g a)}.
    $$
    
    Mặt khác, phương trình có nghiệm khi và chỉ khi $d\mid \operatorname{ind}_g a$, tức là $\delta_m(a)\mid d'$. Theo [tính chất 2 của cấp](./primitive-root.md#cấu-trúc-tuần-hoàn-của-lũy-thừa), điều này tương đương với điều kiện kiểm tra nói trên.

Trường hợp modulo là lũy thừa của $2$ khá đặc biệt. Để xử lý trường hợp này, cần dùng đến một [kết luận](./primitive-root.md#công-thức-truy-hồi) về cấu trúc hệ thặng dư thu gọn modulo $2^e$: mọi số lẻ $a$ đều đồng dư duy nhất với một số nguyên có dạng $(-1)^s5^r\bmod 2^e$, trong đó $s\in\{0,1\}$ và $0\le r < 2^{e-2}$. Nhờ kết quả này, ta thu được định lý sau:

???+ note "Định lý"
    Cho số nguyên $k\ge 2$, số lẻ $a$ và số nguyên dương $m=2^e$ với $e \ge 2$. Khi đó, nếu $k$ lẻ, ta có:
    
    1.  $a$ luôn là thặng dư bậc $k$ modulo $m$.
    2.  $a$ có duy nhất một căn bậc $k$ modulo $m$.
    3.  Số lượng lớp thặng dư bậc $k$ modulo $m$ là $2^{e-1}$, và chúng chính là toàn bộ hệ thặng dư thu gọn.
    
    Nếu $k$ chẵn, ký hiệu $d=\gcd(k,2^{e-2})$ và $d'=\dfrac{2^{e-2}}{d}$, ta có:
    
    1.  $a$ là thặng dư bậc $k$ modulo $m$ khi và chỉ khi $a\equiv 1\pmod 4$ và $a^{d'}\equiv 1\pmod m$.
    2.  Khi $a$ là thặng dư bậc $k$ modulo $m$, theo nghĩa đồng dư, $a$ có đúng $2d$ căn bậc $k$ phân biệt modulo $m$, và chúng có dạng
    
        $$
        x \equiv \pm 5^{y_0 + id'} \pmod{2^e},~ 0 \le y_0 < d',~i = 0, 1,\cdots,d-1. 
        $$
    3.  Số lượng lớp thặng dư bậc $k$ modulo $m$ là $d'$, và tập hợp tất cả chúng chính là
    
        $$
        \{5^{di}\bmod m : 0 \le i < d'\}.
        $$

??? note "Chứng minh"
    Vì $a\perp m$ nên $x\perp m$. Vì cả $x$ và $a$ đều là số lẻ, theo kết luận đã nêu ở trên, có thể đặt $a\equiv (-1)^s5^r\pmod{2^e}$ và $x\equiv(-1)^z5^{y}\pmod{2^e}$. Vì cách biểu diễn là duy nhất, phương trình đồng dư $x^k\equiv a\pmod{2^e}$ tương đương với hệ [phương trình đồng dư tuyến tính](./linear-equation.md)
    
    $$
    \begin{aligned}
    kz &\equiv s \pmod{2},\\
    ky &\equiv r \pmod{2^{e-2}}.
    \end{aligned}
    $$
    
    Kết hợp với phân tích nghiệm của phương trình đồng dư tuyến tính tại trang đó, ta thu được cấu trúc nghiệm của phương trình đồng dư $x^k\equiv a\pmod{2^e}$. Tùy theo tính chẵn lẻ của $k$, ta chia thành hai trường hợp:
    
    -   Khi $k$ lẻ, vì $\gcd(k,2)=\gcd(k,2^{e-2})=1$ nên cả hai phương trình đồng dư tuyến tính đều có nghiệm với mọi $s,r$, do đó phương trình đồng dư ban đầu luôn có nghiệm với mọi số lẻ $a$.
    -   Khi $k$ chẵn, phương trình thứ nhất có nghiệm khi và chỉ khi $2\mid s$, phương trình thứ hai có nghiệm khi và chỉ khi $d=\gcd(k,2^{e-2})\mid r$. Kết hợp cả hai ta thu được dạng đầy đủ của các lớp thặng dư bậc $k$. Tính toán trực tiếp cho thấy điều kiện thứ nhất tương đương với $a\equiv 1\pmod 4$; lặp lại phân tích như trường hợp lũy thừa số nguyên tố lẻ cho thấy điều kiện thứ hai tương đương với $a^{d'}\equiv 1\pmod m$. Kết hợp hai điểm này lại ta thu được phương pháp kiểm tra trong định lý. Nghiệm tổng quát của hai phương trình đồng dư tuyến tính cũng đã biết:
    
        $$
        \begin{aligned}
        z &\equiv0,1\pmod 2, \\
        y &\equiv y_0 + id' \pmod{2^{e-2}},~ 0\le y_0 < d',~i=0,1,\cdots,d-1.
        \end{aligned}
        $$
    
        Kết hợp cả hai ta thu được nghiệm tổng quát của phương trình ban đầu.

Như vậy bài toán kiểm tra thặng dư bậc $k$ dưới các modulo khác nhau đã được giải quyết hoàn toàn. Các nội dung như ký hiệu Legendre và luật thuận nghịch bậc hai trong thặng dư bậc hai cũng có thể được tổng quát hóa lên trường hợp thặng dư bậc cao, nhưng điều này không dễ dàng và cần sử dụng đến các khái niệm như [trường chia đường tròn](../algebra/field-theory.md#trường-chia-đường-tròn). Trong lý thuyết số đại số, luật thuận nghịch bậc hai cuối cùng có thể được tổng quát hóa thành [luật thuận nghịch Artin](https://en.wikipedia.org/wiki/Artin_reciprocity).

## Căn đơn vị

Là một trường hợp đặc biệt của căn bậc $k$, mục này thảo luận về khái niệm căn đơn vị bậc $k$ (và căn đơn vị nguyên thủy bậc $k$). Có thể xem nó như sự tương ứng trong hệ thặng dư thu gọn $\mathbf Z_m^*$ modulo $m$ của khái niệm [căn đơn vị](../complex.md#căn-đơn-vị) bậc $k$ trên trường số phức $\mathbf C$. Khi modulo $m$ phù hợp, việc dùng căn đơn vị nguyên thủy bậc $k$ modulo $m$ thay cho nghiệm phức $\omega_k$ có thể tăng tốc tính toán.

Tương tự trường hợp trường số phức, ta có định nghĩa sau:

???+ abstract "Căn đơn vị bậc $k$ modulo $m$"
    Đối với modulo $m$, căn bậc $k$ của phần tử $1$ được gọi là **căn đơn vị bậc $k$ modulo $m$** ($k$-th root of unity modulo $m$). Đặc biệt, nếu $x$ là một căn đơn vị bậc $k$ modulo $m$ và nó không phải là căn đơn vị bậc $k' < k$ nào modulo $m$, thì $x$ còn được gọi là **căn đơn vị nguyên thủy bậc $k$ modulo $m$** ($k$-th primitive root of unity modulo $m$).

So sánh với [định nghĩa căn nguyên thủy](./primitive-root.md#căn-nguyên-thủy), ta thấy căn nguyên thủy $g$ chính là căn đơn vị nguyên thủy bậc $\varphi(m)$ modulo $m$, trong đó $\varphi(m)$ là [hàm Euler](./euler-totient.md).

Khi căn đơn vị nguyên thủy bậc $k$ modulo $m$ tồn tại, tính chất đại số của nó giống với căn đơn vị nguyên thủy phức bậc $k$ là $\omega_k$, nên có thể thay thế $\omega_k$ để thực hiện nhiều phép tính khác nhau. Ví dụ, áp dụng nó vào [Biến đổi Fourier nhanh (FFT)](../poly/fft.md) sẽ thu được [Biến đổi số học nhanh (NTT)](../poly/ntt.md) trên trường hữu hạn[^fnnt].

### Tính chất

Trong trường số phức, căn đơn vị (nguyên thủy) bậc bất kỳ đều tồn tại. Tuy nhiên, căn đơn vị (nguyên thủy) trong lý thuyết số thì không phải lúc nào cũng như vậy.

???+ note "Tính chất"
    Đối với modulo $m$, gọi $\lambda(m)$ là [hàm Carmichael](./primitive-root.md#hàm-carmichael) của nó, ta có:
    
    1.  Mọi số nguyên $a$ nguyên tố cùng nhau với $m$ đều là căn đơn vị nguyên thủy bậc $\delta_m(a)$ modulo $m$, trong đó $\delta_m(a)$ là [cấp](./primitive-root.md#bậc) của $a$ modulo $m$.
    2.  Phần tử $a$ là căn đơn vị bậc $k$ modulo $m$, và $k'$ là bội bất kỳ của $k$, thì $a$ cũng là căn đơn vị bậc $k'$ modulo $m$.
    3.  Phần tử $a$ là căn đơn vị (nguyên thủy) bậc $k$ modulo $m$, thì phần tử $a^{\ell}$ là căn đơn vị (tương ứng, nguyên thủy) bậc $\dfrac{k}{\gcd(k,\ell)}$ modulo $m$.
    4.  Khi $k'$ duyệt qua các ước của $k$, tất cả các căn đơn vị nguyên thủy bậc $k'$ modulo $m$ tạo thành một phân hoạch của tập các căn đơn vị bậc $k$ modulo $m$. Hơn nữa, với $\ell\perp k$, ánh xạ $x\mapsto x^\ell$ tạo ra một song ánh giữa các căn đơn vị bậc $k$, đồng thời bảo toàn phân hoạch nói trên: nó ánh xạ căn đơn vị nguyên thủy bậc $k'\mid k$ thành căn đơn vị nguyên thủy bậc $k'$.
    5.  Căn đơn vị nguyên thủy bậc $k$ modulo $m$ tồn tại khi và chỉ khi $k\mid\lambda(m)$. Đặc biệt, căn đơn vị nguyên thủy bậc $\lambda(m)$ modulo $m$ luôn tồn tại, được gọi là **$\lambda$-căn nguyên thủy modulo $m$**.
    6.  Phần tử $a$ là căn đơn vị nguyên thủy bậc $k$ modulo $m$ khi và chỉ khi $a^k\equiv 1\pmod{m}$ và với mọi ước nguyên tố $p\mid k$ đều có $a^{k/p}\not\equiv 1\pmod{m}$.

??? note "Chứng minh"
    Theo định nghĩa của cấp, mọi số nguyên $a$ nguyên tố cùng nhau với $m$ đều là căn đơn vị nguyên thủy bậc $\delta_m(a)$ modulo $m$, trong đó $\delta_m(a)$ là cấp của $a$ modulo $m$. Ngược lại, nếu $a$ là căn đơn vị bậc $k$ modulo $m$, thì $\gcd(a^k,m)=1$, suy ra $\gcd(a,m)=1$. Do đó, $a$ là căn đơn vị (nguyên thủy) modulo $m$ khi và chỉ khi $a$ nguyên tố cùng nhau với $m$. Đây chính là tính chất 1.
    
    Kiểm tra trực tiếp theo định nghĩa thấy rằng miễn là $k\mid k'$, từ $a^k\equiv 1\pmod m$ có thể suy ra $a^{k'}\equiv 1\pmod m$, đây chính là tính chất 2. Theo [tính chất của cấp](./primitive-root.md#cấu-trúc-tuần-hoàn-của-lũy-thừa), ta có
    
    $$
    \delta_m(a^\ell) = \dfrac{\delta_m(a)}{\gcd(\delta_m(a),\ell)}.
    $$
    
    Nếu $a$ là căn đơn vị nguyên thủy bậc $k$ modulo $m$, thì $\delta_m(a)=k$, thay trực tiếp vào công thức trên ta được $a^\ell$ là căn đơn vị nguyên thủy bậc $\dfrac{k}{\gcd(k,\ell)}$ modulo $m$. Nếu $a$ chỉ là căn đơn vị bậc $k$ modulo $m$, đặt nó là căn đơn vị nguyên thủy bậc $k'\mid k$, suy ra $a^\ell$ là căn đơn vị nguyên thủy bậc $\dfrac{k'}{\gcd(k',\ell)}$ modulo $m$. Do $k'\mid k$, ta có
    
    $$
    \dfrac{k'}{\gcd(k',\ell)} \mid \dfrac{k}{\gcd(k,\ell)},
    $$
    
    lại theo tính chất 2, suy ra $a^\ell$ là căn đơn vị bậc $\dfrac{k}{\gcd(k,\ell)}$ modulo $m$. Đây chính là tính chất 3.
    
    Với $k'\mid k$, theo tính chất 2, căn đơn vị nguyên thủy bậc $k'$ modulo $m$ chắc chắn là căn đơn vị bậc $k$ modulo $m$; ngược lại, mỗi căn đơn vị bậc $k$ modulo $m$ là $a$ đều là căn đơn vị nguyên thủy bậc $\delta_m(a)$, và $\delta_m(a)\mid k$. Các tập hợp này đôi một rời nhau, nên tạo thành một phân hoạch. Còn với $\ell\perp k$, luôn có $\ell\perp k'$, do đó với căn đơn vị nguyên thủy bậc $k'$ modulo $m$ là $a$, luôn có $a^\ell$ là căn đơn vị nguyên thủy bậc $k'$ modulo $m$. Lấy $\ell'=\ell^{-1}\bmod k$, có thể kiểm chứng $x\mapsto x^\ell$ và $x\mapsto x^{\ell'}$ là hai ánh xạ ngược nhau, do đó $x\mapsto x^\ell$ là song ánh. Đây chính là tính chất 4.
    
    Theo tính chất của hàm Carmichael, căn đơn vị nguyên thủy bậc $\lambda(m)$ modulo $m$ luôn tồn tại, gọi nó là $a$, với $\delta_m(a)=\lambda(m)$. Với $k\mid\lambda(m)$, đặt $k'=\dfrac{\lambda(m)}{k}$, luôn có
    
    $$
    \delta_m(a^{k'}) = \dfrac{\lambda(m)}{\gcd(\lambda(m),k')} = \dfrac{\lambda(m)}{k'} = k.
    $$
    
    Do đó, $a^{k'}$ là căn đơn vị nguyên thủy bậc $k$. Mặt khác, theo định nghĩa của hàm Carmichael, cấp của mọi $x\perp m$ đều là ước của $\lambda(m)$. Từ đó thu được tính chất 5.
    
    Gần như lặp lại chứng minh của [định lý kiểm tra căn nguyên thủy](./primitive-root.md#định-lý-kiểm-tra-căn-nguyên-thủy), ta có thể thu được tính chất 6. Phương pháp kiểm tra này thực chất là đang kiểm chứng $\delta_m(a)=k$.

Từ các tính chất này có thể thấy, so với trường hợp tồn tại căn nguyên thủy, $\lambda$-căn nguyên thủy modulo $m$ đóng vai trò nền tảng tương tự. Điểm khác với căn nguyên thủy là các lũy thừa của $\lambda$-căn nguyên thủy không thể dùng để sinh ra toàn bộ căn đơn vị modulo $m$. Dù vậy, vì mật độ của $\lambda$-căn nguyên thủy không hề thấp[^lambda-density], nếu thực sự cần tìm một căn đơn vị nguyên thủy bậc $k$, ta có thể tìm ngẫu nhiên một $\lambda$-căn nguyên thủy trước, rồi thông qua phép tính lũy thừa để thu được một căn đơn vị nguyên thủy bậc $k$.

Nếu đã biết một căn bậc $k$ của $a$ modulo $m$, ta có thể thông qua toàn bộ căn đơn vị bậc $k$ modulo $m$ để sinh ra toàn bộ các căn bậc $k$ của $a$ modulo $m$.

???+ note "Định lý"
    Cho $x$ là một căn bậc $k$ của $a$ modulo $m$. Khi $r$ duyệt qua toàn bộ các căn đơn vị bậc $k$ modulo $m$, thì $xr$ duyệt qua toàn bộ các căn bậc $k$ của $a$ modulo $m$.

??? note "Chứng minh"
    Với hai căn bậc $k$ của $a$ modulo $m$ là $x,y$, đặt $r=x^{-1}y\bmod m$, khi đó $r$ thỏa mãn $r^k\equiv 1\pmod m$, là căn đơn vị bậc $k$ modulo $m$. Ngược lại, miễn là $r$ là căn đơn vị bậc $k$ modulo $m$, thì $(xr)^{k}= x^kr^k\equiv a\pmod m$, nói cách khác, $xr$ là căn bậc $k$ của $a$ modulo $m$.

Việc dùng căn đơn vị bậc $k$ để sinh ra toàn bộ các căn bậc $k$ cũng tương tự như việc dùng nghiệm của hệ phương trình tuyến tính thuần nhất để sinh ra nghiệm tổng quát của hệ phương trình tuyến tính không thuần nhất.

Ở trên đã xét trường hợp tổng quát. Riêng đối với trường hợp tồn tại căn nguyên thủy, cấu trúc của căn đơn vị còn đơn giản hơn:

???+ note "Định lý"
    Đối với modulo $m$, giả sử căn nguyên thủy modulo $m$ tồn tại, và $a$ là căn đơn vị nguyên thủy bậc $k$ modulo $m$. Khi đó, $b$ là căn đơn vị bậc $k$ modulo $m$ khi và chỉ khi nó có thể biểu diễn dưới dạng lũy thừa của $a$.

??? note "Chứng minh"
    Gọi $g$ là căn nguyên thủy modulo $m$, khi đó mọi phần tử nguyên tố cùng nhau với $m$ đều có thể biểu diễn dưới dạng lũy thừa của $g$. Vậy $a$ là căn đơn vị nguyên thủy bậc $k$ modulo $m$ khi và chỉ khi
    
    $$
    \delta_m(a) = \delta_m(g^{\operatorname{ind}_ga}) = \dfrac{\varphi(m)}{\gcd(\varphi(m),\operatorname{ind}_ga)} = k.
    $$
    
    Tương tự, $b$ là căn đơn vị bậc $k$ modulo $m$ khi và chỉ khi
    
    $$
    \delta_m(b) = \delta_m(g^{\operatorname{ind}_gb}) = \dfrac{\varphi(m)}{\gcd(\varphi(m),\operatorname{ind}_gb)} = k' \mid k.
    $$
    
    Suy ra, ta có
    
    $$
    \gcd(\varphi(m),\operatorname{ind}_ga) \mid \gcd(\varphi(m),\operatorname{ind}_gb)\mid \operatorname{ind}_gb.
    $$
    
    Theo [phân tích](./linear-equation.md) về phương trình đồng dư tuyến tính, điều kiện này tương đương với phương trình
    
    $$
    (\operatorname{ind}_ga) x \equiv \operatorname{ind}_gb \pmod{\varphi(m)}
    $$
    
    có nghiệm. Lấy lũy thừa cơ số $g$ cho điều kiện này, ta được $a^x\equiv b\pmod{m}$, tức là $b$ có thể biểu diễn dưới dạng lũy thừa của $a$.

Định lý này chỉ ra rằng khi căn nguyên thủy tồn tại, tập hợp tất cả căn đơn vị bậc $k$ thể hiện cấu trúc của một [nhóm cyclic](../algebra/group-theory.md#nhóm-cyclic), và căn đơn vị nguyên thủy bậc $k$ chính là phần tử sinh của nhóm cyclic đó. Phần sau sẽ cho thấy thuật toán Tonelli–Shanks đã tận dụng chính điểm này để tăng tốc phần tính logarit rời rạc trong phép khai căn.

## Khai căn theo modulo

Cuối cùng, bài viết này thảo luận về cách tìm căn bậc $k$. Với trường hợp $k=2$, có [rất nhiều thuật toán hiệu quả](./quad-residue.md#khai-căn-bậc-hai-theo-modulo) để thực hiện phép khai căn bậc hai theo modulo. Tuy nhiên, với $k$ tổng quát, chưa có thuật toán thời gian đa thức nào được biết đến. Mục này sẽ giới thiệu hai thuật toán phổ biến, lần lượt có thể tìm một căn bậc $k$ trong thời gian $O(m^{1/2})$ và $O(m^{1/4+\varepsilon})$. Nhờ Định lý thặng dư Trung Hoa luôn có thể quy bài toán về trường hợp modulo lũy thừa số nguyên tố, do đó mục này chủ yếu thảo luận cách giải cho trường hợp modulo lũy thừa số nguyên tố.

### Thuật toán naive { #thuật-toán-ngây-thơ }

[Phân tích](#tính-chất) về tính chất của thặng dư bậc $k$ ở phần trước thực chất đã chỉ ra một phương pháp giải căn bậc $k$ dưới modulo lũy thừa số nguyên tố. Nói chính xác, phần trước giải quyết trường hợp số bị khai căn $a$ và modulo $m$ nguyên tố cùng nhau. Quy trình thuật toán được tóm tắt như sau:

-   Khi $m=p^e$ là lũy thừa số nguyên tố lẻ, gọi $g$ là một căn nguyên thủy modulo $m$. Khi đó, phương trình $x^k\equiv a\pmod m$ có thể chuyển về phương trình đồng dư tuyến tính

    $$
    ky \equiv \operatorname{ind}_g a \pmod{\varphi(m)}.
    $$

    Trong đó, $\operatorname{ind}_g a$ có thể tìm bằng [thuật toán BSGS](./discrete-logarithm.md#thuật-toán-bước-lớn-bước-nhỏ-baby-step-giant-step), còn toàn bộ nghiệm của [phương trình đồng dư tuyến tính](./linear-equation.md) có thể tìm dễ dàng. Từ đó thu được tất cả các căn bậc $k$ của $a$ là $x\equiv g^y\pmod m$.

    Ngoài ra, còn có một hướng tiếp cận tương tự khác. Cũng đặt $x\equiv g^y\pmod m$, ta có thể biến đổi thành

    $$
    x^k \equiv (g^k)^y \equiv a \pmod m
    $$

    để chuyển về việc tìm logarit rời rạc của $a$ với cơ số $g^k$. Điều này cũng có thể dùng thuật toán BSGS để tìm một nghiệm riêng. Nghiệm tổng quát có thể tìm qua biểu thức nghiệm ở phần trước, tức là lấy nghiệm riêng nhân lần lượt với tất cả các căn đơn vị bậc $k$.

    Dù dùng hướng nào, khi đã biết căn nguyên thủy, độ phức tạp để thuật toán tìm ra một nghiệm đơn lẻ đều là $O(m^{1/2})$. Vì có thể tìm một căn nguyên thủy trong thời gian $o(m^{1/2})$, nên tổng độ phức tạp thời gian vẫn là $O(m^{1/2})$.

-   Khi $m=2^e$ và $e\in\mathbf N_+$, trước tiên có thể tìm $s,r$ trong biểu diễn $a\equiv (-1)^s5^r\pmod m$. Trong hai số mũ này, $s$ có thể xác định trong thời gian $O(1)$:

    $$
    s = \begin{cases}0, & a\equiv 1\pmod 4, \\ 1, & a\equiv 3\pmod 4.\end{cases}
    $$

    Còn $r=\operatorname{ind}_5((-1)^sa)$ có thể tìm bằng thuật toán BSGS trong thời gian $O(m^{1/2})$. Tiếp theo, chỉ cần giải hệ phương trình đồng dư tuyến tính:

    $$
    \begin{aligned}
    kz &\equiv s \pmod{2},\\
    ky &\equiv r \pmod{2^{e-2}}.
    \end{aligned}
    $$

    Nghiệm tổng quát $(z,y)$ của hệ phương trình đồng dư tuyến tính này dễ dàng tìm được, và $x=(-1)^z5^y$ chính là căn cần tìm. Độ phức tạp tìm một nghiệm đơn lẻ của thuật toán này vẫn là $O(m^{1/2})$.

Tất nhiên, đối với trường hợp vô nghiệm, thực ra ta có thể kiểm tra nhanh trong thời gian $O(\log m)$ bằng phương pháp kiểm tra đã trình bày ở phần trước mà không cần phải kiểm tra trong quá trình giải.

Cài đặt tham khảo tìm căn bậc $k$ theo modulo nguyên tố như sau: (mã nguồn chỉ mang tính minh họa, do độ phức tạp thời gian quá cao nên không thể vượt qua bài này)

??? example "Cài đặt tham khảo bài toán mẫu [Library Checker - Kth Root (Mod)](https://judge.yosupo.jp/problem/kth_root_mod)"
    ```cpp
    --8<-- "docs/math/code/residue/bsgs-mod-p.cpp"
    ```

### Thuật toán Tonelli–Shanks cải tiến

Bằng cách tổng quát hóa phù hợp [thuật toán Tonelli–Shanks](./quad-residue.md#thuật-toán-tonellishanks) dùng cho khai căn bậc hai theo modulo, ta có thể giải quyết phép khai căn dưới modulo lũy thừa số nguyên tố. Một cách tổng quát hóa khá trực tiếp là thuật toán Adleman–Manders–Miller[^amm], nhưng độ phức tạp của nó vẫn chưa đủ tốt[^amm-comp]. Mục này giới thiệu thuật toán Tonelli–Shanks cải tiến do sugarknri, Min\_25, 37zigen và những người khác đề xuất. Nó có thể tìm một căn bậc $k$ trong thời gian $O(m^{1/4+\varepsilon})$.

Ý tưởng cốt lõi của thuật toán Tonelli–Shanks là đưa việc giải logarit rời rạc vào trong nhóm có cấp $2^e$, từ đó giảm độ phức tạp thời gian. Tương tự, đối với logarit rời rạc trong nhóm có cấp lũy thừa số nguyên tố $p^e$ bất kỳ, ta cũng có thể giải khá hiệu quả, nhưng độ phức tạp của thuật toán là $\Omega\left(\sqrt{p}\right)$. Thuật toán Adleman–Manders–Miller tách việc giải căn bậc $k$ thành nhiều bài toán tính logarit rời rạc trong các nhóm cấp lũy thừa số nguyên tố, nhưng bị giới hạn bởi kích thước ước nguyên tố lớn nhất $p_\text{max}(k)$ của $k$, nên độ phức tạp thuật toán vẫn là $\Omega\left(\sqrt{p_\text{max}(k)}\right)$. Thuật toán trong mục này cải tiến thêm quy trình đó, tránh việc phải tính logarit rời rạc đối với các ước nguyên tố lớn, từ đó khống chế được độ phức tạp tổng thể xuống còn $O(m^{1/4+\varepsilon})$.

#### Quy trình

Xét bài toán tính căn bậc $k$ của $a$ dưới modulo lũy thừa số nguyên tố $m$, tức là giải phương trình đồng dư:

$$
x^k \equiv a \pmod m.
$$

Đặc biệt, đối với trường hợp $m=2^e$, còn cần đảm bảo $a\equiv 1\pmod{4}$, để $a$ có thể viết dưới dạng lũy thừa của $g=5$. Tương tự thảo luận ở phần trước, việc tính căn bậc $k$ modulo $2^e$ luôn có thể chuyển về trường hợp như vậy. Khi xử lý trường hợp modulo $2^e$, mọi $\varphi(m)$ được nhắc đến trong mục này đều phải đổi thành $\delta_m(5)=2^{e-2}$.

Trước tiên, bài toán có thể chuyển về trường hợp bậc khai căn chia hết $\varphi(m)$. Đặt $d=\gcd(k,\varphi(m))$. Khi đó, theo tính chất của thặng dư bậc $k$, khi $a$ là thặng dư bậc $k$ modulo $m$, $a$ luôn là căn đơn vị bậc $\dfrac{\varphi(m)}{d}$ modulo $m$. Theo tính chất của căn đơn vị, với mọi $\ell\perp\dfrac{\varphi(m)}{d}$, ánh xạ $x\mapsto x^{\ell}$ đều là song ánh giữa các căn đơn vị bậc $\dfrac{\varphi(m)}{d}$. Do đó, có thể chọn

$$
\ell = \left(\dfrac{k}{d}\right)^{-1}\bmod\dfrac{\varphi(m)}{d}.
$$

Lấy lũy thừa bậc $\ell$ ở cả hai vế của phương trình đồng dư ban đầu, ta được

$$
x^d\equiv x^{k\ell} \equiv a^{\ell} =: b \pmod{m}.
$$

Dấu đồng dư ngoài cùng bên trái sử dụng [Định lý Euler](./fermat.md#định-lý-euler) và quan hệ đồng dư sau: ($c\in\mathbf Z$)

$$
k\ell = d\left(\frac{k}{d}\ell\right) = d\left(c\dfrac{\varphi(m)}{d}+1\right) \equiv d \pmod{\varphi(m)}.
$$

Đối với bài toán sau khi chuyển đổi, xét phân tích thừa số nguyên tố của $d$:

$$
d = \prod_{p\in\mathbf P}p^e.
$$

Ta có thể bắt đầu từ $b=a^\ell$, đối với mỗi $p^e\neq 1$, lần lượt khai căn bậc $p^e$, cuối cùng sẽ thu được căn bậc $d$ của $b$, cũng chính là căn bậc $k$ của $a$.

Cuối cùng, bài toán quy về cách tìm nghiệm của phương trình sau:

$$
x^{p^e} \equiv b \pmod m.
$$

Không mất tính tổng quát, đặt $\varphi(m)=p^sr$ với $p\perp r$. Gọi $q\in\mathbf N_+$ là nghiệm của phương trình $qr\equiv -1\pmod{p^e}$. Khi đó, vì $b$ là căn đơn vị bậc $rp^{s-e}$ nên $b^{qr}$ chắc chắn là căn đơn vị bậc $p^{s-e}$. Lại gọi $\zeta$ là căn đơn vị nguyên thủy bậc $p^s$ modulo $m$. Khi đó, $\zeta^{p^e}$ là căn đơn vị nguyên thủy bậc $p^{s-e}$, suy ra tồn tại $h\in\mathbf N$ sao cho $b^{qr}\equiv \zeta^{hp^{e}}\pmod{m}$. Do đó, kiểm tra trực tiếp ta thấy

$$
x\equiv b^{(qr+1)/p^e}\zeta^{-h} \pmod{m}
$$

là một căn bậc $p^e$ của $b$ modulo $m$.

Để tính $x$, cần tìm một phi thặng dư bậc $p$ modulo $m$ là $\eta$. Để làm được điều đó, theo tính chất ở phần trước, chỉ cần chọn ngẫu nhiên $\eta\perp m$ và kiểm tra $\eta^{\varphi(m)/p}\bmod{m}\neq 1$ là được. Mật độ của các số như vậy là

$$
\dfrac{\varphi(m)}{m}\left(1-\dfrac{1}{p}\right) \ge \dfrac{1}{4}.
$$

Do đó, kỳ vọng chọn ngẫu nhiên không quá $4$ số nguyên là có thể tìm thấy nó. Chú ý rằng $\eta^{rp^{s-1}}\not\equiv 1\pmod m$ và $\eta^{rp^s}\equiv 1\pmod m$, vì vậy nếu đặt $\zeta=\eta^r\bmod m$ và $\xi=\eta^{rp^{s-1}}\bmod m$, thì chúng lần lượt là căn đơn vị nguyên thủy bậc $p^s$ và bậc $p$.

Cuối cùng, cần tính $h\in\mathbf N$. Hiển nhiên có thể chọn $h < p^{s-e}$. Xét biểu diễn cơ số $p$ của $h$:

$$
h = \sum_{j=0}^{s-e-1}h_jp^j = h_0 + h_1p + h_2p^2 +\cdots.
$$

Tính lần lượt từng chữ số này. Khi $j$ chữ số đầu tiên đều đã tính xong, chắc chắn có

$$
\left(b^{qr}\zeta^{-p^e(h_0+h_1p+\cdots + h_{j-1}p^{j-1})}\right)^{p^{s-e-j-1}} \equiv \zeta^{h_jp^{s-1}} \equiv \xi^{h_j} \pmod{m}.
$$

Do đó, $h_j$ có thể tìm được thông qua việc tính logarit rời rạc theo cơ số $\xi$. Để đạt độ phức tạp thời gian tốt hơn, cần sử dụng thuật toán BSGS. Tổng cộng cần tính $(s-e)$ lần logarit rời rạc; giả sử tiền xử lý $B$ lũy thừa của $\xi$, thì độ phức tạp thời gian cho một lần giải logarit rời rạc là $O(p/B)$, tổng độ phức tạp thời gian là

$$
O\left(B+(s-e)\dfrac{p}{B}\right).
$$

Khi $B=\sqrt{(s-e)p}$, tổng độ phức tạp thời gian đạt cực tiểu là $O\left(\sqrt{(s-e)p}\right)$. Sau khi có được $h$, thay vào biểu thức của $x$ ở trên là có thể tìm thấy một nghiệm riêng.

#### Độ phức tạp thời gian

Độ phức tạp thời gian của thuật toán này là $O(m^{1/4+\varepsilon})$. Khi phân tích độ phức tạp trong mục này, luôn giả sử một phép nhân mất thời gian $O(1)$, và khi tính lũy thừa luôn áp dụng Định lý Euler để hạ bậc số mũ, thì việc tính một lũy thừa đơn lẻ liên quan luôn có thể hoàn thành trong thời gian $O(\log m)$.

Trước tiên xét việc tính một căn bậc $p^e$ đơn lẻ. Tìm phi thặng dư bậc $p$ chỉ cần kiểm tra kỳ vọng $O(1)$ số, tổng độ phức tạp thời gian là $O(\log m)$. Tính các giá trị $s,r,\zeta,\eta,b^{qr}$ mỗi thứ chỉ cần thời gian $O(\log m)$. Khi tính $h$, mỗi chữ số cần tính lũy thừa trong thời gian $O(\log m)$, tổng cộng có $(s-e)$ chữ số, do đó tổng độ phức tạp thời gian là $O((s-e)\log m)$. Phần trước đã chỉ ra rằng tổng thời gian cho phần tiền xử lý và $(s-e)$ lần truy vấn logarit rời rạc là $O\left(\sqrt{(s-e)p}\right)$. Vì $s-e\in O(\log m)$ nên độ phức tạp thời gian để tính một căn bậc $p^e$ đơn lẻ là $O(p^{1/2+\varepsilon})$. Đặc biệt, khi $s=e$, độ phức tạp thời gian có thể giảm tiếp xuống còn $O(\log m)$.

Tiếp theo, có thể xét tổng độ phức tạp thời gian của thuật toán. Độ phức tạp thời gian tính $\varphi(m),d,\ell$ đều là $O(\log m)$. Ngay sau đó cần phân tích thừa số nguyên tố $d=\prod_p{p^e}$; bước này sử dụng [thuật toán Pollard Rho](./pollard-rho.md#thuật-toán-pollard-rho) có thể hoàn thành trong thời gian $O(m^{1/4})$. Cuối cùng, tổng độ phức tạp thời gian khi lần lượt tìm căn bậc $p^e$ là

$$
O\left(\sum_{e < s}p^{1/2+\varepsilon}\right).
$$

Do ước nguyên tố $p$ thỏa mãn $e < s$ xuất hiện ít nhất $2$ lần trong $\varphi(m)$, chắc chắn có $p < m^{1/2}$. Do đó, tổng độ phức tạp thời gian là $O(m^{1/4+\varepsilon})$.

Thực tế, trong bối cảnh này, không cần dùng thuật toán Pollard Rho để phân tích thừa số nguyên tố vẫn có thể đạt được độ phức tạp thời gian $O(m^{1/4+\varepsilon})$. Cụ thể, chỉ cần chia thử vét cạn để phân tích $d$, và chỉ duyệt đến các ước nguyên tố không vượt quá $m^{1/4}$. Gọi số nguyên thu được sau khi loại bỏ các ước nguyên tố nhỏ này là $z$. Khi đó, với ước nguyên tố $p > m^{1/4}$ của $z$, chắc chắn có $\nu_p(\varphi(m)) < 4$, trong đó $\nu_p(n)$ biểu thị số mũ của $p$ trong phân tích thừa số nguyên tố của $n$. Vì chỉ cần xét trường hợp

$$
1 \le e = \nu_p(d) < s = \nu_p(\varphi(m)) < 4
$$

nên ước nguyên tố $p$ thỏa mãn điều kiện này có nhiều nhất một ước; nếu không, số mũ của chúng trong $\varphi(m)$ đều không nhỏ hơn $2$, và tích tổng cộng chắc chắn sẽ vượt quá $m$. Để tách ra ước nguyên tố lớn duy nhất (nếu tồn tại) này, chỉ cần tính

$$
p^\star=\gcd\left(z,\dfrac{\varphi(m)}{z}\right) = \prod_{p\mid z,~\nu_p(d) < \nu_p(\varphi(m))}p^{\min\{\nu_p(d),\nu_p(\varphi(m))-\nu_p(d)\}}.
$$

Duyệt qua mọi khả năng của $\nu_p(d),\nu_p(\varphi(m))$ thấy rằng số mũ của $p$ trong tích chắc chắn là $1$, do đó giá trị tính ra như vậy chính là ước nguyên tố lớn duy nhất $p^\star$ (nếu có). Đối với phần còn lại $z/p^\star$, vì trong đó chỉ có thể chứa các ước nguyên tố thỏa mãn $e=s$ nên không cần tiếp tục phân tích nữa.

Cài đặt tham khảo tìm căn bậc $k$ theo modulo nguyên tố như sau:

??? example "Cài đặt tham khảo bài toán mẫu [Library Checker - Kth Root (Mod)](https://judge.yosupo.jp/problem/kth_root_mod)"
    ```cpp
    --8<-- "docs/math/code/residue/tonelli-shanks-mod-p.cpp"
    ```

### Xử lý trường hợp tổng quát

Xét trường hợp tổng quát, vẫn đặt modulo $m$ là lũy thừa số nguyên tố $p^e$, nhưng $\gcd(a,m)>1$. Nếu $a\equiv 0\pmod{m}$, thì

$$
x \equiv p^{\lceil e/k \rceil}\ell\pmod{p^e},~\ell=0,1,\cdots,p^{e-\lceil e/k\rceil}-1
$$

đều là nghiệm của phương trình ban đầu. Tiếp theo, xét trường hợp $a\not\equiv 0\pmod{m}$. Đặt $a = p^sa'$ với $p\perp a'$. Khi đó, đặt $x=p^zx'$ với $p\perp x'$, ta có

$$
x^k = p^{kz}(x')^k\equiv p^sa'\pmod{p^e}.
$$

Do $(x')^k\perp p$, đẳng thức này đúng khi và chỉ khi $kz = s$ và $(x')^k\equiv a'\pmod{p^{e-s}}$. Phương trình thứ nhất có nghiệm $z=\dfrac{s}{k}$ khi và chỉ khi $k\mid s$; còn việc giải phương trình thứ hai đã được giải quyết. Chú ý rằng vì modulo của nghiệm tổng quát ở phương trình thứ hai khác với modulo của nghiệm tổng quát ở phương trình ban đầu, nên mỗi nghiệm $x'$ của phương trình thứ hai đều tương ứng với nhiều nghiệm của phương trình ban đầu:

$$
x \equiv p^{s/k}(x' + \ell p^{e-s})\pmod{p^e},~\ell = 0,1,\cdots, p^{s-s/k}-1.
$$

Cài đặt tham khảo tìm toàn bộ căn bậc $k$ dưới một modulo bất kỳ như sau:

??? example "Mã nguồn tham khảo bài toán mẫu [Luogu P5668【模板】N 次剩余](https://www.luogu.com.cn/problem/P5668)"
    === "Thuật toán naive"
        ```cpp
        --8<-- "docs/math/code/residue/bsgs.cpp"
        ```
    
    === "Thuật toán Tonelli–Shanks cải tiến"
        ```cpp
        --8<-- "docs/math/code/residue/tonelli-shanks.cpp"
        ```

## Tài liệu tham khảo và chú thích

-   Phùng Khắc Cần (冯克勤). Lý thuyết số sơ cấp và ứng dụng (初等数论及其应用).
-   [Root of unity modulo n - Wikipedia](https://en.wikipedia.org/wiki/Root_of_unity_modulo_n)
-   [No.981 一般冪乗根 解説 by 37zigen](https://yukicoder.me/problems/no/981/editorial)

[^fnnt]: Thực ra, modulo $m$ không nhất thiết phải là số nguyên tố. Miễn là $a$ là căn đơn vị nguyên thủy bậc $k=2^e$ modulo $m$, nó có thể dùng cho biến đổi số học nhanh modulo $m$. Tuy nhiên, do giá trị $2^e$ cần xử lý thường khá lớn, điều này có nghĩa là mọi ước nguyên tố trong $m$ đều có dạng $c2^e+1$. Vì vậy, bản thân từng ước nguyên tố đã rất lớn, còn modulo $m$ thường sẽ lớn hơn nữa, do đó trường hợp modulo tổng quát không phổ biến bằng trường hợp modulo nguyên tố.

[^lambda-density]: Theo [các kết luận liên quan đến số lượng căn nguyên thủy](./primitive-root.md#số-lượng-căn-nguyên-thủy), số lượng $\lambda$-căn nguyên thủy đúng bằng $\varphi(\lambda(m))$, trong đó $\varphi(\cdot)$ và $\lambda(\cdot)$ lần lượt là hàm Euler và hàm Carmichael. Vì đối với hầu hết mọi số nguyên $m$, đều có $\lambda(m)/m = \exp(-(1+o(1))\log\log m\log\log\log m)$, và tồn tại $C > 0$ sao cho với mọi số nguyên $m > 2$, đều có $\varphi(m)/m \ge C / \log\log m$, nên đối với hầu hết mọi số nguyên $m$, đều có $\varphi(\lambda(m))/m = \exp(-(1+o(1))\log\log m\log\log\log m)$. Trong đó, $o(1)$ ở hệ số phần mũ đã hấp thụ đóng góp của thừa số $\varphi(\lambda(m))/\lambda(m)$. Do đó, $\lambda$-căn nguyên thủy có thể được tìm thấy trong kỳ vọng $\exp((1+o(1))\log\log m\log\log\log m)$ lần thử. Về ước lượng của hàm Euler, có thể tham khảo bài báo Rosser, J. Barkley, and Lowell Schoenfeld. "Approximate formulas for some functions of prime numbers." Illinois Journal of Mathematics 6, no. 1 (1962): 64-94. Về ước lượng của hàm Carmichael, có thể tham khảo bài báo Erdos, Paul, Carl Pomerance, and Eric Schmutz. "Carmichael’s lambda function." Acta Arith 58, no. 4 (1991): 363-385.

[^amm]: Bài báo gốc xem tại Adleman, Leonard, Kenneth Manders, and Gary Miller. "On taking roots in finite fields." In 18th Annual Symposium on Foundations of Computer Science (sfcs 1977), pp. 175-178. IEEE Computer Society, 1977. Một phần giới thiệu dễ đọc hơn có thể xem tại Cao, Zhengjun, Qian Sha, and Xiao Fan. "Adleman-Manders-Miller root extraction method revisited." In International Conference on Information Security and Cryptology, pp. 77-85. Berlin, Heidelberg: Springer Berlin Heidelberg, 2011.

[^amm-comp]: Do thuật toán này yêu cầu $k$ là số nguyên tố, nên trong trường hợp xấu nhất, nó cần tìm căn bậc $p$ của $a$ modulo $m$ với $p$ là ước nguyên tố lớn nhất của $\varphi(m)$. Trong quá trình này, cần tính logarit rời rạc của $a$ modulo $m$ theo căn đơn vị nguyên thủy bậc $p$. Ngay cả khi áp dụng thuật toán BSGS, quá trình này vẫn cần thời gian $O(\sqrt{p})$. Tuy nhiên, bài báo Fouvry, Étienne. "Theoreme de Brun-Titchmarsh; application au theoreme de Fermat." Inventiones mathematicae 79, no. 2 (1985): 383-407 chỉ ra rằng tồn tại tập số nguyên tố $m$ có mật độ dương sao cho ước nguyên tố lớn nhất $p$ của $\varphi(m)=m-1$ thỏa mãn $p=\Omega(m^{2/3})$. Điều này có nghĩa là độ phức tạp của thuật toán này ít nhất là $\Omega(m^{1/3})$, kém hơn so với thuật toán Tonelli–Shanks cải tiến được giới thiệu trong bài.
