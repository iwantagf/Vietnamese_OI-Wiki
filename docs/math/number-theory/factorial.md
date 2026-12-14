author: aofall, c-forrest, CoelacanthusHex, Early0v0, Enter-tainer, Great-designer, iamtwz, Marcythm, Persdre, shuzhouliu, Tiphereth-A, wsyhb, Xeonacid

## Giới thiệu

Bài viết này trình bày các kết luận liên quan đến việc tính giai thừa theo một modulo nào đó, đồng thời cung cấp một phương pháp tính có độ phức tạp thời gian tỉ lệ tuyến tính với độ lớn của modulo, do đó phương pháp này chủ yếu phù hợp với trường hợp modulo không quá lớn ($\sim 10^6$). Ngoài phương pháp được giới thiệu ở đây, tùy thuộc vào từng ngữ cảnh, ta còn có thể áp dụng [kỹ thuật đa thức](../poly/shift.md#giai-thừa-theo-modulo-số-nguyên-tố) để tính nhanh.

Theo [Định lý Thặng dư Trung Hoa](./crt.md), bài toán tính giai thừa theo modulo có thể được quy về trường hợp modulo là lũy thừa của số nguyên tố $p^\alpha$. Khi xử lý loại bài toán này, đối với số nguyên tố $p$ và số nguyên dương $n$, ta thường cần tách toàn bộ thừa số $p$ ra khỏi giai thừa $n!$, từ đó thu được phân tích:

$$
n! = p^{\nu_p(n!)}(n!)_p.
$$

Trong đó, $\nu_p(n!)$ biểu thị số mũ của $p$ trong phân tích thừa số nguyên tố của $n!$, còn $(n!)_p$ biểu thị số nguyên thu được sau khi loại bỏ tất cả các lũy thừa của $p$ khỏi $n!$. Bài viết này sẽ thảo luận về số dư của $(n!)_p$ theo modulo số nguyên tố (hoặc lũy thừa của số nguyên tố) cũng như phương pháp cụ thể để tính số mũ $\nu_p(n!)$.

Phân tích này đặc biệt hữu ích khi giải quyết các bài toán mà giai thừa xuất hiện đồng thời ở cả tử số và mẫu số của biểu thức cần tìm, chẳng hạn như [tính hệ số nhị thức theo một modulo](./lucas.md). Đối với các bài toán dạng này, số mũ của $p$ ở tử số và mẫu số có thể trừ trực tiếp cho nhau, còn phần nguyên tố cùng nhau với $p$ là $(n!)_p$ thì có thể tính bằng [nghịch đảo nhân modulo](./inverse.md).

Bài viết này cũng giới thiệu các nội dung liên quan đến bài toán trên như Định lý Wilson và phần mở rộng của nó, Công thức Legendre và Định lý Kummer.

## Định lý Wilson

Định lý Wilson đưa ra điều kiện cần và đủ để kiểm tra một số tự nhiên có phải là số nguyên tố hay không.

???+ note "Định lý Wilson"
    Với số tự nhiên $n>1$, $n$ là số nguyên tố khi và chỉ khi $(n-1)!\equiv -1\pmod n$.

??? note "Chứng minh"
    Trước hết, chứng minh rằng với số nguyên tố $p$ thì $(p-1)!\equiv -1\pmod{p}$. Đối với điều này, có thể sử dụng [phương trình đồng dư](./congruence-equation.md#phương-trình-đồng-dư-modulo-số-nguyên-tố) hoặc [căn nguyên thủy](./primitive-root.md) để thu được hai cách chứng minh ngắn gọn, ở đây xin lược bỏ. Dưới đây trình bày một cách chứng minh ít đòi hỏi kiến thức nền hơn:
    
    Khi $p=2$, mệnh đề hiển nhiên đúng. Tiếp theo xét $p\geq 3$, khi đó ta cần chứng minh tích của tất cả các phần tử khác không (tức các lớp đồng dư) trong $\mathbf{Z}_p$ bằng $\overline{-1}$. Vì mọi phần tử khác không $\overline{a}$ trong $\mathbf{Z}_p$ đều có phần tử nghịch đảo $\overline{a}^{-1}$, nên tích của các cặp phần tử nghịch đảo lẫn nhau trong $\mathbf{Z}_p$ bằng $\overline{1}$. Tuy nhiên cần lưu ý rằng $\overline{a}$ và $\overline{a}^{-1}$ có thể bằng nhau: $\overline{a}=\overline{a}^{-1}$ khi và chỉ khi $a^2\equiv 1\pmod p$, tức là
    
    $$
    0\equiv a^2-1\equiv (a+1)(a-1)\pmod p,
    $$
    
    suy ra $a\equiv 1\pmod p$ hoặc $a\equiv -1\pmod p$. Điều này cho thấy tích của tất cả các phần tử trong $\mathbf{Z}_p\setminus\{\overline{0},\overline{1},\overline{-1}\}$ bằng $\overline{1}$, từ đó tích của mọi phần tử khác không trong $\mathbf{Z}_p$ bằng $\overline{-1}$.
    
    Ngược lại, đối với trường hợp hợp số $n$, cần chứng minh $(n-1)!\not\equiv-1\pmod{n}$. Sử dụng phương pháp phản chứng, giả sử $(n-1)!\equiv -1\pmod{n}$, tức là tồn tại số nguyên $k$ sao cho $(n-1)!=kn-1$. Vì $n$ là hợp số, tất yếu tồn tại số nguyên tố $p<n$ sao cho $n=pm$, do đó $(n-1)!=kpm-1\equiv -1\pmod{p}$. Tuy nhiên, trong tích $(n-1)!$ chắc chắn đã xuất hiện $p$, nên nhất định phải có $(n-1)!\equiv 0\pmod{p}$. Mâu thuẫn này chứng tỏ $(n-1)!\not\equiv-1\pmod{n}$.

Sử dụng ký hiệu của bài viết này, Định lý Wilson có thể được viết là $(p!)_p\equiv -1\pmod{p}$.

### Mở rộng

Định lý Wilson có thể được mở rộng ra trường hợp modulo tổng quát.

???+ note "Định lý (Gauss)"
    Với số tự nhiên $m>1$, ta có
    
    $$
    \prod_{1\le k<m,\ k\perp m} k \equiv \pm 1 \pmod{m}.
    $$
    
    Hơn nữa, giá trị $\pm 1$ trong số dư nhận giá trị $-1$ khi và chỉ khi [căn nguyên thủy tồn tại](./primitive-root.md#định-lý-tồn-tại-căn-nguyên-thủy) theo modulo $m$, tức là khi $m=2,4,p^\alpha,2p^\alpha$, trong đó $p$ là số nguyên tố lẻ và $\alpha$ là số nguyên dương.

??? note "Chứng minh"
    Định lý này có thể được chứng minh dễ dàng thông qua cấu trúc của [nhóm nhân các số nguyên modulo $m$](../algebra/ring-theory.md#ứng-dụng-nhóm-nhân-các-lớp-đồng-dư-số-nguyên). Dưới đây trình bày một chứng minh có ý tưởng tương tự nhưng sơ cấp hơn.
    
    Với trường hợp $m=2$, ta có $1!=1\equiv -1\pmod{2}$. Với các trường hợp khác có tồn tại căn nguyên thủy, gọi căn nguyên thủy là $g$, khi đó mọi số nguyên dương $k$ thỏa mãn nhỏ hơn $m$ và nguyên tố cùng nhau với $m$ đều có thể biểu diễn duy nhất dưới dạng $g^i\bmod m$, với $0\le i<\varphi(m)$ và $\varphi(m)$ là [hàm Euler](./euler-totient.md). Kiểm tra trực tiếp có thể thấy $\varphi(m)$ chắc chắn là số chẵn. Vì $g^i$ và $g^{\varphi(m)-i}$ là nghịch đảo nhân của nhau, nên khi ghép cặp từng đôi một trong tích, ta có
    
    $$
    \prod_{1\le k<m,\ k\perp m} k \equiv \prod_{i=0}^{\varphi(m)-1}g^i = g^{\varphi(m)/2}\prod_{i=1}^{\varphi(m)/2-1}g^{i}g^{\varphi(m)-i} \equiv g^{\varphi(m)/2} \pmod{m}.
    $$
    
    Vì $g^{\varphi(m)/2}\bmod m$ là phần tử duy nhất khác $1\bmod{m}$ mà có nghịch đảo nhân là chính nó, nên nó phải bằng $-1\bmod{m}$. Điều này chứng tỏ số dư trong trường hợp này bằng $-1$.
    
    Đối với trường hợp modulo $m$ không tồn tại căn nguyên thủy, ta cần chứng minh số dư bằng $1$. Để làm vậy, trước tiên phân tích thừa số nguyên tố $m=p_1^{e_1}p_2^{e_2}\cdots p_s^{e_s}$, sau đó áp dụng [Định lý Thặng dư Trung Hoa](./crt.md) để thấy rằng ta chỉ cần chứng minh
    
    $$
    \prod_{1\le k<m,\ k\perp m} k\equiv 1\pmod{p_j^{e_j}}
    $$
    
    đúng với mọi nhân tử $p_j^{e_j}$. Định lý Thặng dư Trung Hoa chỉ ra rằng mỗi bộ số dư khả dĩ $(r_1,r_2,\cdots,r_s)$, trong đó $1\le r_j<p_j^{e_j}$ và $p_j\perp r_j$, đều tương ứng duy nhất với một số $1\le k<m$ và $k\perp m$ sao cho $k\equiv r_j\pmod{p_j^{e_j}}$. Vì vậy, với mỗi số dư $r_j$, có đúng ${\varphi(m)}/{\varphi(p_j^{e_j})}$ giá trị $k$ thỏa mãn $k\equiv r_j\pmod{p_j^{e_j}}$. Lợi dụng điều này, ta có thể nhóm các phần tử trong tích lại, thu được
    
    $$
    \prod_{1\le k<m,\ k\perp m} k\equiv\left(\prod_{1\le r_j<p_j^{e_j},\ r_j\perp p_j} r_j\right)^{{\varphi(m)}/{\varphi(p_j^{e_j})}}\pmod{p_j^{e_j}}.
    $$
    
    Số mũ ở đây là ${\varphi(m)}/{\varphi(p_j^{e_j})}=\varphi(m/p_j^{e_j})$; để nó là số lẻ, tất yếu phải có $m/p_j^{e_j}=1,2$, bởi vì hàm Euler $\varphi(n)$ luôn chẵn với mọi $n\ge 3$. Nếu $p_j$ là số nguyên tố lẻ, do modulo $m$ không tồn tại căn nguyên thủy, tất yếu $m/p_j^{e_j}\neq 1,2$; nếu $p_j^{e_j}=2,4$, do modulo $m$ không tồn tại căn nguyên thủy, tất yếu $m/p_j^{e_j}$ phải chứa một ước nguyên tố lẻ nào đó, nên lớn hơn $2$: trong cả hai trường hợp này số mũ ${\varphi(m)}/{\varphi(p_j^{e_j})}$ đều là số chẵn. Mà biểu thức trong ngoặc ở công thức trên đã được chứng minh là đồng dư $-1$ theo modulo $p_j^{e_j}$, nên lũy thừa này chia cho $p_j^{e_j}$ chắc chắn dư $1$. Trường hợp còn lại duy nhất là khi $p_j=2$ và $e_j>2$; với trường hợp này, ta có thể chứng minh trực tiếp:
    
    $$
    \prod_{1\le r_j<2^{e_j},\ r_j\perp 2}r_j \equiv 1\pmod{2^{e_j}}.
    $$
    
    Tương tự ý tưởng chứng minh ở trên, ta có thể ghép cặp từng đôi các số lẻ $r_j$ thỏa mãn $1\le r_j<2^{e_j}$ để triệt tiêu nhau; những số không thể ghép cặp tất yếu phải là nghiệm của phương trình $x^2\equiv 1\pmod{2^{e_j}}$. Phương trình này có nghĩa là $2^{e_j}\mid (x-1)(x+1)$. Đặt $x=2y+1$, tất yếu ta có $2^{e_j-2}\mid y(y+1)$, mà $y$ và $y+1$ tất yếu một chẵn một lẻ, nên $y=t2^{e_j-2}$ hoặc $y=t2^{e_j-2}-1$. Do đó, $x=t2^{e_j-1}\pm 1$ với $t$ là số nguyên. Trong các số dư theo modulo $2^{e_j}$, chỉ có bốn giá trị là $\pm 1$ và $2^{e_j-1}\pm 1$. Vì vậy, ta có
    
    $$
    \prod_{1\le r_j<2^{e_j},\ r_j\perp 2}r_j \equiv (-1)(2^{e_j-1}-1)(2^{e_j-1}+1) \equiv 1\pmod{2^{e_j}}.
    $$
    
    Như vậy đã hoàn thành chứng minh cho mọi trường hợp.

Trong tính toán, trường hợp modulo là lũy thừa của số nguyên tố có vai trò đặc biệt quan trọng:

???+ note "Hệ quả"
    Với số nguyên tố $p$ và số nguyên dương $\alpha$, ta có
    
    $$
    \prod_{1\le k<p^\alpha,\ k\perp p}k \equiv 
    \begin{cases}
    1, & p=2\text{ and }\alpha\ge3,\\
    -1, &\text{otherwise}
    \end{cases}
    \pmod{p^\alpha}.
    $$

Lưu ý rằng vế trái không phải là $(p^\alpha!)_p$, vì vế sau còn cần tính thêm đóng góp từ các bội của $p$.

## Tính số dư của giai thừa

Mục này thảo luận về cách tính số dư $(n!)_p\bmod p^{\alpha}$.

### Trường hợp modulo là số nguyên tố

Biểu thức $(n!)_p$ có cấu trúc đệ quy rõ rệt. Để nhận thấy điều này, trước tiên hãy khảo sát một ví dụ cụ thể:

???+ example "Ví dụ"
    Để tính $(32!)_5 \bmod{5}$, ta có thể thực hiện tính đệ quy như sau:
    
    $$
    \begin{aligned}
    (32!)_5 &= 1\times 2\times 3 \times 4\times \underbrace{1}_{5}\times 6 \times 7 \times 8\times 9 \times \underbrace{2}_{10} \\
    &\quad\times 11 \times 12 \times 13 \times 14\times \underbrace{3}_{15}\times 16 \times 17\times 18\times 19\times \underbrace{4}_{20} \\
    &\quad\times 21 \times 22 \times 23 \times 24\times \underbrace{1}_{25}\times 26 \times 27\times 28\times 29\times \underbrace{6}_{30} \times 31 \times 32 \\
    &\equiv 1\times 2\times 3 \times 4\times \underbrace{1}_{5}\times 1 \times 2 \times 3\times 4 \times \underbrace{2}_{10} \\
    &\quad\times 1 \times 2 \times 3 \times 4\times \underbrace{3}_{15}\times 1 \times 2\times 3\times 4\times \underbrace{4}_{20} \\
    &\quad\times 1 \times 2 \times 3 \times 4\times \underbrace{1}_{25}\times 1 \times 2\times 3\times 4\times \underbrace{1}_{30}\times 1\times 2\\
    &= (1\times 2\times 3\times 4)^{6}\times(1\times 2)\times(\underbrace{1}_{5}\times \underbrace{2}_{10}\times \underbrace{3}_{15} \times \underbrace{4}_{20}\times \underbrace{1}_{25}\times \underbrace{1}_{30}) \pmod{5}
    \end{aligned}
    $$
    
    Có thể thấy rằng, nhờ tính tuần hoàn của số dư theo modulo $5$, ta có thể chia tích này thành nhiều khối có độ dài $5$, điểm khác biệt duy nhất giữa mỗi khối là số dư của phần tử cuối cùng. Vì $32$ chia $5$ được thương là $6$ và dư $2$, nên tích này được chia thành $6$ khối trọn vẹn và một khối không trọn vẹn độ dài $2$ ở cuối. Do đó, ta có thể tách phần tích của $6$ khối đầu tiên (bỏ đi phần tử cuối cùng của mỗi khối — phần này có thể giải quyết bằng Định lý Wilson), nhân với tích của khối không trọn vẹn cuối cùng, rồi nhân với tích các phần tử cuối cùng của $6$ khối đầu. Phần tử cuối cùng của mỗi khối đều là bội của $5$; sau khi bỏ đi các lũy thừa của $5$, tích của chúng chính là $(6!)_{5}\pmod{5}$. Như vậy bài toán ban đầu đã được đưa về bài toán có quy mô nhỏ hơn.

Tổng quát hóa cấu trúc đệ quy trong ví dụ này, ta thu được công thức truy hồi sau:

???+ note "Công thức truy hồi"
    Với số nguyên tố $p$ và số nguyên dương $n$, ta có
    
    $$
    (n!)_p \equiv (-1)^{\left\lfloor n/p\right\rfloor}\cdot (n\bmod p)!\cdot\left(\left\lfloor n/p\right\rfloor!\right)_p\pmod{p}.
    $$

??? note "Chứng minh"
    Ký hiệu $(n)_p$ là kết quả thu được khi loại bỏ toàn bộ lũy thừa của $p$ trong phân tích thừa số nguyên tố của $n$. Khi đó, ta có
    
    $$
    \begin{aligned}
    (n!)_p &= \prod_{k=1}^n(k)_p = \left(\prod_{1\le k\le n,\ k\perp p}(k)_p\right)\left(\prod_{1\le k\le\lfloor n/p\rfloor}(pk)_p\right) \\
    &= \left(\prod_{i=0}^{\lfloor n/p\rfloor-1}\prod_{j=1}^{p-1}(ip+j)\right)\left(\prod_{j=1}^{n\bmod p}(\lfloor n/p\rfloor p+j)\right)\left(\prod_{1\le k\le\lfloor n/p\rfloor}(k)_p\right) \\
    &\equiv\left(\prod_{j=1}^{p-1}j\right)^{\lfloor n/p\rfloor}\left(\prod_{j=1}^{n\bmod p}j\right)(\lfloor n/p\rfloor!)_p \\
    &\equiv (-1)^{\lfloor n/p\rfloor}\cdot(n\bmod p)!\cdot(\lfloor n/p\rfloor!)_p \pmod p.
    \end{aligned}
    $$
    
    Điều này hoàn tất chứng minh. Dưới đây giải thích cụ thể hơn cho chứng minh hình thức này.
    
    Cần tính giá trị $(n!)_p\bmod p$. Tương tự ví dụ trên, ta có
    
    $$
    \begin{aligned}
    (n!)_p &= 1 \cdot 2 \cdot 3 \cdot \ldots \cdot (p-2) \cdot (p-1) \cdot \underbrace{1}_{p} \cdot (p+1) \cdot (p+2) \cdot \ldots \cdot (2p-1) \cdot \underbrace{2}_{2p} \\
    &\quad \cdot (2p+1) \cdot \ldots \cdot (p^2-1) \cdot \underbrace{1}_{p^2} \cdot (p^2 +1) \cdot \ldots \cdot n \\
    &\equiv 1 \cdot 2 \cdot 3 \cdot \ldots \cdot (p-2) \cdot (p-1) \cdot \underbrace{1}_{p} \cdot 1 \cdot 2 \cdot \ldots \cdot (p-1) \cdot \underbrace{2}_{2p} \cdot 1 \cdot 2 \\
    &\quad \cdot \ldots \cdot (p-1) \cdot \underbrace{1}_{p^2} \cdot 1 \cdot 2 \cdot \ldots \cdot (n \bmod p) \pmod{p}.
    \end{aligned}
    $$
    
    Có thể thấy rõ rằng, ngoại trừ khối cuối cùng, giai thừa được chia thành một số khối trọn vẹn có độ dài bằng nhau.
    
    $$
    \begin{aligned}
    (n!)_p&\equiv \underbrace{1 \cdot 2 \cdot 3 \cdot \ldots \cdot (p-2) \cdot (p-1) \cdot 1}_{1\text{st}} \cdot \underbrace{1 \cdot 2 \cdot 3 \cdot \ldots \cdot (p-2) \cdot (p-1) \cdot 2}_{2\text{nd}} \cdot \ldots \\
    &\quad \cdot \underbrace{1 \cdot 2 \cdot 3 \cdot \ldots \cdot (p-2) \cdot (p-1) \cdot 1}_{p\text{th}} \cdot \ldots \cdot \quad \underbrace{1 \cdot 2 \cdot \ldots \cdot (n \bmod p)}_{\text{tail}} \pmod{p}.
    \end{aligned}
    $$
    
    Ngoài phần tử cuối cùng của mỗi khối, phần chính của mỗi khối trọn vẹn là $(p-1)!\bmod p$ rất dễ tính bằng cách áp dụng Định lý Wilson:
    
    $$
    (p-1)!\equiv -1\pmod p.
    $$
    
    Có tổng cộng $\left\lfloor \dfrac{n}{p} \right\rfloor$ khối trọn vẹn, do đó ta cần đưa $\left\lfloor \dfrac{n}{p} \right\rfloor$ lên làm số mũ của $-1$.
    
    Giá trị của khối không trọn vẹn cuối cùng chính là $(n\bmod p)!\bmod p$, có thể tính riêng.
    
    Phần còn lại chính là phần tử cuối cùng của mỗi khối. Nếu ẩn đi các phần tử đã xử lý, ta thấy quy luật sau:
    
    $$
    (n!)_p = \underbrace{ \ldots \cdot 1 } \cdot \underbrace{ \ldots \cdot 2} \cdot \ldots \cdot \underbrace{ \ldots \cdot (p-1)} \cdot \underbrace{ \ldots \cdot 1 } \cdot \underbrace{ \ldots \cdot 1} \cdot \underbrace{ \ldots \cdot 2} \cdots
    $$
    
    Đây cũng là một giai thừa đã được hiệu chỉnh, chỉ là có độ dài ngắn hơn nhiều. Nó chính là:
    
    $$
    \left(\left\lfloor \frac{n}{p} \right\rfloor !\right)_p.
    $$
    
    Nhân tất cả các phần lại với nhau, ta thu được công thức truy hồi ở trên.

Khi sử dụng công thức truy hồi này để tính toán, độ sâu đệ quy là $O(\log_p n)$. Nếu mỗi lần đều tính lại hạng tử ở giữa, thì độ phức tạp tính toán ở mỗi tầng là $O(p)$, tổng độ phức tạp thời gian là $O(p\log_p n)$; nếu tiền xử lý trước $n!\bmod p$ cho mọi $n=1,2,\cdots,p-1$, thì độ phức tạp tiền xử lý là $O(p)$, độ phức tạp ở mỗi tầng là $O(1)$, tổng độ phức tạp thời gian là $O(p+\log_p n)$.

Do đây là đệ quy đuôi (tail recursion), có thể cài đặt bằng vòng lặp. Cài đặt dưới đây thực hiện tiền xử lý trước $p-1$ giai thừa đầu tiên; nếu cần gọi hàm nhiều lần, có thể đưa phần tiền xử lý ra ngoài hàm.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/factorial/fact-mod-p.cpp:core"
    ```

Nếu bộ nhớ bị giới hạn và không thể lưu trữ toàn bộ các giai thừa, ta cũng có thể xác định trước tất cả các giá trị $n$ tương ứng với $n!\bmod p$ thực sự được dùng trong quá trình gọi hàm, sắp xếp lại rồi tính một lần giá trị các giai thừa này và tổng hợp vào kết quả cuối cùng, qua đó tránh được việc phải lưu toàn bộ bảng giai thừa.

### Trường hợp modulo là lũy thừa của số nguyên tố

Đối với trường hợp modulo là lũy thừa của số nguyên tố, ta có thể giải quyết tương tự trường hợp modulo là số nguyên tố, chỉ cần thay Định lý Wilson bằng dạng mở rộng của nó. Ký hiệu $\pm 1$ trong cả hai kết luận của mục này đều quy ước cụ thể như sau: nhận giá trị $1$ khi $p=2$ và $\alpha\ge 3$, nhận giá trị $-1$ trong các trường hợp còn lại.

???+ note "Công thức truy hồi"
    Với số nguyên tố $p$ và các số nguyên dương $\alpha,n$, ta có
    
    $$
    (n!)_{p} \equiv (\pm 1)^{\lfloor n/p^\alpha\rfloor}\cdot\left(\prod_{1\le j\le (n\bmod p^\alpha),\ j\perp p}j\right)\cdot(\lfloor n/p\rfloor!)_p\pmod{p^\alpha}.
    $$
    
    Trong đó, giá trị của $\pm 1$ được quy định như trong [mở rộng của Định lý Wilson](#mở-rộng).

??? note "Chứng minh"
    Ý tưởng chứng minh hoàn toàn giống với trường hợp modulo là số nguyên tố. Ký hiệu $(k)_p$ là kết quả sau khi loại bỏ toàn bộ lũy thừa của $p$ trong phân tích thừa số nguyên tố của $k$, khi đó
    
    $$
    \begin{aligned}
    (n!)_p
    &= \prod_{1\le k\le n}(k)_p = \left(\prod_{1\le k\le n,\ k\perp p}(k)_p\right)\left(\prod_{1\le k\le\lfloor n/p\rfloor}(pk)_p\right) \\
    &= \left(\prod_{i=0}^{\lfloor n/p^\alpha\rfloor-1}\prod_{1\le j\le p^\alpha,\ j\perp p}(ip^\alpha+j)_p\right)\left(\prod_{1\le j\le (n\bmod p^\alpha),\ j\perp p}(\lfloor n/p^\alpha\rfloor p^\alpha+j)_p\right)\left(\prod_{1\le k\le\lfloor n/p\rfloor}(k)_p\right)\\
    &\equiv \left(\prod_{1\le j\le p^\alpha,\ j\perp p}j\right)^{\lfloor n/p^\alpha\rfloor}\cdot\left(\prod_{1\le j\le (n\bmod p^\alpha),\ j\perp p}j\right)\cdot(\lfloor n/p\rfloor!)_p\\
    &\equiv (\pm 1)^{\lfloor n/p^\alpha\rfloor}\cdot\left(\prod_{1\le j\le (n\bmod p^\alpha),\ j\perp p}j\right)\cdot(\lfloor n/p\rfloor!)_p \pmod{p^\alpha}.
    \end{aligned}
    $$

Điểm khác biệt so với trường hợp modulo nguyên tố, ngoài việc $-1$ có thể cần thay bằng $\pm 1$, còn cần chú ý đến dữ liệu tiền xử lý khác nhau. Với trường hợp modulo là lũy thừa của số nguyên tố, đối với mọi số nguyên dương $n$ không vượt quá $p^\alpha$, ta cần tiền xử lý tích của tất cả các số nguyên từ $1$ đến $n$ nhưng không phải là bội của $p$, tức là

$$
\prod_{1\le k\le n,\ k\perp p} k\bmod{p^\alpha}.
$$

Trong trường hợp modulo nguyên tố, khi $n<p$, biểu thức này suy biến thành $n!\bmod p$, nhưng biểu thức này không còn đúng trong trường hợp lũy thừa số nguyên tố tổng quát.

Dưới đây cung cấp một ví dụ tính số dư của giai thừa trong trường hợp modulo là lũy thừa số nguyên tố để dễ hiểu phương pháp trên:

???+ example "Ví dụ"
    Để tính $(32!)_3\bmod 9$, ta có thể thực hiện tính đệ quy như sau:
    
    $$
    \begin{aligned}
    (32!)_3 
    &= 1\times 2\times \underbrace{1}_{3} \times 4\times 5\times \underbrace{2}_{6}\times 7\times 8\times\underbrace{1}_{9}\\
    &\quad\times 10\times 11\times\underbrace{4}_{12}\times 13\times 14\times\underbrace{5}_{15}\times 16\times 17\times\underbrace{2}_{18}\\
    &\quad\times 19\times 20\times\underbrace{7}_{21}\times 22\times 23\times\underbrace{8}_{24}\times 25\times 26\times\underbrace{1}_{27}\\
    &\quad\times 28\times 29\times\underbrace{10}_{30}\times 31\times 32\\
    &\equiv 1\times 2\times \underbrace{1}_{3} \times 4\times 5\times \underbrace{2}_{6}\times 7\times 8\times\underbrace{1}_{9}\\
    &\quad\times 1\times 2\times\underbrace{4}_{12}\times 4\times 5\times\underbrace{5}_{15}\times 7\times 8\times\underbrace{2}_{18}\\
    &\quad\times 1\times 2\times\underbrace{7}_{21}\times 4\times 5\times\underbrace{8}_{24}\times 7\times 8\times\underbrace{1}_{27}\\
    &\quad\times 1\times 2\times\underbrace{1}_{30}\times 4\times 5\\
    &=(1\times 2\times 4\times 5\times 7\times 8)^{3}\times (1\times 2\times 4\times 5)\\
    &\quad\times\begin{pmatrix}\underbrace{1}_{3}\times\underbrace{2}_{6}\times\underbrace{1}_{9}\times\underbrace{4}_{12}\times\underbrace{5}_{15}\times\underbrace{2}_{18}\\\times\underbrace{7}_{21}\times\underbrace{8}_{24}\times\underbrace{1}_{27}\times\underbrace{1}_{30}\end{pmatrix}\pmod{9}.
    \end{aligned}
    $$
    
    Kết quả phân tích biểu thức $(32!)_3\bmod 9$ cũng có thể chia thành ba phần:
    
    -   Các khối trọn vẹn: gồm tích của mọi số nguyên không chia hết cho $3$ trong khoảng $1\sim 9$, có tổng cộng $\lfloor 32/9\rfloor=3$ khối;
    -   Khối không trọn vẹn ở cuối: tích của tất cả các số nguyên không chia hết cho $3$ từ $1$ cho đến $32\bmod 9$;
    -   Tích của tất cả các số nguyên chia hết cho $3$: đối chiếu kết quả ở dấu bằng áp chót có thể thấy đây chính là $\lfloor 32/3\rfloor=10$ số hạng đầu tiên của nó, tức là $(\lfloor 32/3\rfloor!)_3\bmod 9$.
    
    Chỉ cần giải đệ quy phần trong dấu ngoặc cuối cùng, như vậy bài toán ban đầu đã được chuyển về bài toán nhỏ hơn.

Từ đó, ta thu được kết quả truy hồi sau:

???+ note "Kết quả truy hồi"
    Với số nguyên tố $p$ và các số nguyên dương $\alpha,n$, ta có
    
    $$
    (n!)_p \equiv (\pm 1)^{\sum_{j\ge\alpha}\lfloor{n}/{p^j}\rfloor}\prod_{j\ge 0}F(\lfloor n/p^j\rfloor\bmod p^\alpha)\pmod{p^\alpha},
    $$
    
    trong đó $F(m) = \prod_{1\le k\le m,\ k\perp p} k\bmod{p^\alpha}$ và giá trị của $\pm 1$ giống như đã nêu ở trên.

Cài đặt cho trường hợp modulo lũy thừa số nguyên tố tương tự như trường hợp modulo số nguyên tố, chỉ khác một vài chi tiết nhỏ. Tương tự trên, ta cũng có thể tiền xử lý ở bên ngoài hàm.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/factorial/fact-mod-pa.cpp:core"
    ```

Độ phức tạp thời gian tiền xử lý là $O(p^\alpha)$, độ phức tạp thời gian cho mỗi truy vấn là $O(\log_p n)$.

## Tính số mũ

Mục này thảo luận cách tính số mũ $\nu_p(n!)$ của $p$ trong giai thừa $n!$, kết quả này có thể dùng để tính số dư của hệ số nhị thức. Bởi vì trong hệ số nhị thức, giai thừa xuất hiện ở cả tử số và mẫu số, nên việc số nguyên tố $p$ ở tử số và mẫu số có triệt tiêu lẫn nhau được hay không là yếu tố quan trọng quyết định số dư cuối cùng.

### Công thức Legendre

Số mũ của số nguyên tố $p$ trong giai thừa $n!$ có thể được tính thông qua công thức Legendre, và có liên quan đến biểu diễn của $n$ trong hệ cơ số $p$.

???+ note "Công thức Legendre"
    Với số nguyên dương $n$, số mũ $\nu_p(n!)$ của số nguyên tố $p$ chứa trong giai thừa $n!$ là
    
    $$
    \nu_p(n!) = \sum_{i=1}^{\infty} \left\lfloor \dfrac{n}{p^i} \right\rfloor = \dfrac{n-S_p(n)}{p-1},
    $$
    
    trong đó $S_p(n)$ là tổng các chữ số của $n$ trong hệ cơ số $p$. Đặc biệt, số mũ của $2$ trong giai thừa là $\nu_2(n!)=n-S_2(n)$.

??? note "Chứng minh"
    Vì
    
    $$
    n! = 1\times 2\times \cdots \times p\times \cdots \times 2p\times \cdots \times \lfloor n/p\rfloor p\times \cdots \times n.
    $$
    
    Trong đó, tích của các bội của $p$ là $p\times 2p\times \cdots \times \lfloor n/p\rfloor p=p^{\lfloor n/p\rfloor }\lfloor n/p\rfloor !$, mà $\lfloor n/p\rfloor !$ có thể tiếp tục xuất hiện các bội của $p$. Do đó, đối với số mũ, ta có hệ thức truy hồi:
    
    $$
    \nu_p(n!) = \lfloor n/p\rfloor + \nu_p(\lfloor n/p\rfloor!).
    $$
    
    Khai triển hệ thức này ta thu được công thức Legendre.
    
    Để chứng minh dấu bằng thứ hai, trước hết khai triển $n$ sang hệ cơ số $p$, tương đương với việc viết nó dưới dạng tổng sau:
    
    $$
    n = n_\ell p^{\ell} + \cdots + n_1 p + n_0 = \sum_{k=0}^\ell n_kp^k.
    $$
    
    Vì vậy, ta có
    
    $$
    \begin{aligned}
    \nu_p(n!)
    &= \sum_{i=1}^{\ell}\left\lfloor\dfrac{n}{p^i}\right\rfloor 
    = \sum_{i=1}^\ell\sum_{k=i}^{\ell}n_kp^{k-i}
    = \sum_{k=1}^\ell n_k\sum_{i=1}^kp^{k-i} \\
    &= \sum_{k=1}^\ell n_k\dfrac{p^k-1}{p-1} 
    = \dfrac{\sum_{k=0}^\ell n_kp^k - \sum_{k=0}^\ell n_k}{p-1} 
    = \dfrac{n - S_p(n)}{p-1}.
    \end{aligned}
    $$

Cài đặt tham khảo để tìm số mũ của số nguyên tố trong giai thừa như sau:

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/factorial/multiplicity.cpp:core"
    ```

Độ phức tạp thời gian của nó là $O(\log n)$.

### Định lý Kummer

Kết quả của tổ hợp (hệ số nhị thức) khi lấy modulo một số thường tạo thành cấu trúc fractal, ví dụ như tam giác Sierpinski có thể thu được thông qua số tổ hợp modulo $2$.

Nếu phân tích kỹ, việc $p$ có chia hết số tổ hợp hay không thực chất liên quan đến việc phép trừ hai chỉ số trên và dưới trong hệ cơ số $p$ có cần mượn hay không. Từ đó ta có **Định lý Kummer**.

???+ note "Định lý Kummer"
    Số mũ của số nguyên tố $p$ trong số tổ hợp $\dbinom{m}{n}$ đúng bằng số lần cần mượn khi thực hiện phép trừ $m$ cho $n$ trong hệ cơ số $p$, tức là
    
    $$
    \nu_p\left(\dbinom{m}{n}\right)=\frac{S_p(n)+S_p(m-n)-S_p(m)}{p-1}.
    $$
    
    Đặc biệt, số mũ của $2$ trong số tổ hợp là $\nu_2\left(\dbinom{m}{n}\right)=S_2(n)+S_2(m-n)-S_2(m)$.

??? note "Chứng minh"
    Trước tiên chứng minh biểu thức dưới đây. Sử dụng công thức Legendre, ta có
    
    $$
    \begin{aligned}
    \nu_p\left(\dbinom{m}{n}\right)
    &=\nu_p(m!)-\nu_p(n!)-\nu_p((m-n)!)\\
    &=\sum_{i=1}^\infty\left(\left\lfloor\dfrac{m}{p^i}\right\rfloor-\left\lfloor\dfrac{n}{p^i}\right\rfloor-\left\lfloor\dfrac{m-n}{p^i}\right\rfloor\right)\\
    &=\frac{S_p(n)+S_p(m-n)-S_p(m)}{p-1}.
    \end{aligned}
    $$
    
    Biểu thức này có thể hiểu là số lần cần mượn khi lấy $m$ trừ $n$ trong hệ cơ số $p$. Bởi vì nếu khi tính ở hàng thứ $i$ (chỉ số của hàng thấp nhất là $1$) xảy ra trường hợp không đủ trừ nên phải mượn, thì phần các chữ số đứng trước hàng thứ $i$ trong kết quả phép trừ là $\left\lfloor\dfrac{m-n}{p^i}\right\rfloor$ thực chất bằng phần các chữ số đứng trước hàng thứ $i$ của $m$ là $\left\lfloor\dfrac{m}{p^i}\right\rfloor$, trừ đi một (tức phần đã cho mượn), rồi trừ tiếp cho phần các chữ số đứng trước hàng thứ $i$ của $n$ là $\left\lfloor\dfrac{n}{p^i}\right\rfloor$. Do đó, hiệu số
    
    $$
    \left\lfloor\dfrac{m}{p^i}\right\rfloor-\left\lfloor\dfrac{n}{p^i}\right\rfloor-\left\lfloor\dfrac{m-n}{p^i}\right\rfloor = 1
    $$
    
    khi và chỉ khi có một lần mượn xảy ra; ngược lại, hiệu số này bằng $0$. Vì vậy, tổng trong biểu thức trên có thể hiểu là số lần phép mượn xảy ra. Từ đó ta thu được phát biểu bằng lời của Định lý Kummer.

## Bài tập ví dụ

???+ example "Bài tập ví dụ [HDU 2973 - YAPTCHA](https://acm.hdu.edu.cn/showproblem.php?pid=2973)"
    Cho $n$, tính
    
    $$
    \sum_{k=1}^n\left\lfloor\frac{(3k+6)!+1}{3k+7}-\left\lfloor\frac{(3k+6)!}{3k+7}\right\rfloor\right\rfloor
    $$

??? note "Ý tưởng giải"
    Nếu $3k+7$ là số nguyên tố, thì
    
    $$
    (3k+6)!\equiv-1\pmod{3k+7}
    $$
    
    Đặt $(3k+6)!+1=m(3k+7)$
    
    Khi đó
    
    $$
    \left\lfloor\frac{(3k+6)!+1}{3k+7}-\left\lfloor\frac{(3k+6)!}{3k+7}\right\rfloor\right\rfloor=\left\lfloor m-\left\lfloor m-\frac{1}{3k+7}\right\rfloor\right\rfloor=1
    $$
    
    Nếu $3k+7$ không phải số nguyên tố, thì nó là hợp số lớn hơn $4$, nên có $(3k+7)\mid(3k+6)!$, tức là
    
    $$
    (3k+6)!\equiv 0\pmod{3k+7}
    $$
    
    Đặt $(3k+6)!=m(3k+7)$, khi đó
    
    $$
    \left\lfloor\frac{(3k+6)!+1}{3k+7}-\left\lfloor\frac{(3k+6)!}{3k+7}\right\rfloor\right\rfloor=\left\lfloor m+\frac{1}{3k+7}-m\right\rfloor=0
    $$
    
    Do đó
    
    $$
    \sum_{k=1}^n\left\lfloor\frac{(3k+6)!+1}{3k+7}-\left\lfloor\frac{(3k+6)!}{3k+7}\right\rfloor\right\rfloor=\sum_{k=1}^n[3k+7\text{ is prime}]
    $$

??? example "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/math/code/factorial/wilson_1.cpp"
    ```

## Tài liệu tham khảo

-   Phùng Khắc Cần (冯克勤). *Sơ đẳng số luận cập kỳ ứng dụng* (《初等数论及其应用》).
-   [Wilson's theorem - Wikipedia](https://en.wikipedia.org/wiki/Wilson%27s_theorem)
-   [Legendre's formula - Wikipedia](https://en.wikipedia.org/wiki/Legendre%27s_formula)

**Trang này chủ yếu được dịch từ bài viết [Вычисление факториала по модулю](http://e-maxx.ru/algo/modular_factorial) và bản dịch tiếng Anh của nó là [Factorial modulo p](https://cp-algorithms.com/algebra/factorial-modulo.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0. Nội dung có sự chỉnh sửa.**
