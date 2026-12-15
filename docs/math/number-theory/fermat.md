author: PeterlitsZo, Tiphereth-A

Bài viết này trình bày Định lý nhỏ Fermat, Định lý Euler và phiên bản mở rộng của chúng. Các định lý này giải quyết bài toán tính lũy thừa với số mũ lớn tùy ý dưới modulo tùy ý.

## Định lý nhỏ Fermat

**Định lý nhỏ Fermat** (Fermat's little theorem) là một trong những định lý cơ bản nhất của lý thuyết số. Nó cũng là cơ sở lý thuyết của [Kiểm tra nguyên tố Fermat](./prime.md#kiểm-tra-tính-nguyên-tố-fermat).

???+ note "Định lý nhỏ Fermat"
    Giả sử $p$ là số nguyên tố. Với mọi số nguyên $a$ thỏa mãn $p\nmid a$, ta đều có $a^{p-1}\equiv 1\pmod p$.

???+ note "Định lý"
    Giả sử $p$ là số nguyên tố. Với mọi số nguyên $a$, ta đều có $a^{p}\equiv a\pmod p$.

Hai quan hệ đồng dư này tương đương khi $p\nmid a$; còn khi $p\mid a$, $a^p\equiv 0\equiv a\pmod p$ hiển nhiên đúng. Do đó, hai mệnh đề này tương đương nhau. Cả hai mệnh đề đều thường được gọi là Định lý nhỏ Fermat.

??? note "Chứng minh 1"
    Giả sử $p$ là số nguyên tố và $p\nmid a$. Trước hết chứng minh rằng: với $i=1,2,\cdots,p-1$, các số dư $ia \bmod p$ đôi một khác nhau. Chứng minh bằng phản chứng. Giả sử tồn tại $1\le i < j < p$ sao cho
    
    $$
    ia \bmod p = ja \bmod p \iff (j-i)a\equiv 0.\pmod p
    $$
    
    Tuy nhiên, cả $(j-i)$ và $a$ đều không phải là bội của $p$, điều này rõ ràng mâu thuẫn.
    
    Nói cách khác, các số dư này là một hoán vị của $\{1,2,\cdots,p-1\}$. Do đó, ta có
    
    $$
    \prod_{i=1}^{p-1}i = \prod_{i=1}^{p-1}(ia\bmod p) \equiv \prod_{i=1}^{p-1}ia = a^{p-1}\prod_{i=1}^{p-1}i.\pmod p
    $$
    
    Điều này suy ra
    
    $$
    (a^{p-1}-1)\prod_{i=1}^{p-1}i \equiv 0. \pmod{p}
    $$
    
    Tức là vế trái của đẳng thức là bội của $p$, nhưng với mọi $i=1,2,\cdots, p-1$ đều không phải là bội của $p$, do đó bắt buộc phải có $p\mid (a^{p-1}-1)$, nghĩa là Định lý nhỏ Fermat đúng.

??? note "Chứng minh 2"
    Nhận thấy phát biểu thứ hai của Định lý nhỏ Fermat đúng với mọi $a\in\mathbf N$, do đó ta có thể nghĩ đến việc sử dụng quy nạp toán học. Trường hợp số nguyên âm dễ dàng quy về trường hợp số nguyên không âm.
    
    Bước cơ sở là $0^p\equiv 0\pmod p$, hiển nhiên đúng. Giả sử định lý đúng với $a\in\mathbf N$, ta cần chứng minh định lý cũng đúng với $a+1$. Theo định lý nhị thức Newton, ta có
    
    $$
    (a+1)^p=a^p+\binom{p}{1}a^{p-1}+\binom{p}{2}a^{p-2}+\cdots +\binom{p}{p-1}a+1.
    $$
    
    Ngoại trừ hai số hạng đầu và cuối, trong biểu thức tổ hợp $\dbinom{p}{k} = \dfrac{p!}{k!(p-k)!}$, $p$ chia hết tử số nhưng không chia hết mẫu số, do đó các hệ số này với $k\neq 0,p$ đều là bội của $p$. Vì vậy, ta có
    
    $$
    (a+1)^p \equiv a^p + 1\equiv a + 1. \pmod{p}
    $$
    
    Trong đó, bước thứ hai áp dụng giả thiết quy nạp. Do đó, theo quy nạp toán học, Định lý nhỏ Fermat đúng.

Định lý đảo của Định lý nhỏ Fermat không đúng. Ngay cả khi với mọi $a$ nguyên tố cùng nhau với $n$ đều có $a^{n-1}\equiv 1\pmod n$, thì $n$ cũng chưa chắc là số nguyên tố. Thảo luận chi tiết xem tại mục [Kiểm tra nguyên tố Fermat](./prime.md#kiểm-tra-tính-nguyên-tố-fermat).

## Định lý Euler

**Định lý Euler** (Euler's theorem) tổng quát hóa Định lý nhỏ Fermat cho trường hợp modulo tổng quát, nhưng vẫn yêu cầu cơ số và modulo phải nguyên tố cùng nhau.

???+ note "Định lý Euler"
    Với số nguyên $m>0$ và số nguyên $a$ thỏa mãn $\gcd(a,m)=1$, ta có $a^{\varphi(m)}\equiv 1\pmod{m}$, trong đó $\varphi(\cdot)$ là [Hàm Euler](./euler-totient.md).

??? note "Chứng minh"
    Tương tự chứng minh 1 của Định lý nhỏ Fermat, ta vẫn lấy một dãy các số nguyên tố cùng nhau với $m$ rồi thực hiện biến đổi. Xét tập hợp
    
    $$
    R = \{r\in\mathbf N : 0 < r < m,~\gcd(r,m)=1\}.
    $$
    
    Đây là [hệ thặng dư thu gọn](./basic.md#lớp-đồng-dư-và-hệ-thặng-dư) modulo $m$. Theo định nghĩa của hàm Euler, ta có $|R|=\varphi(m)$. Tương tự như trên, nhân các phần tử với $a$ tương đương với việc hoán vị tập hợp này:
    
    $$
    R = \{ar\bmod m: r\in R\}.
    $$
    
    Điều này là do ta dễ dàng kiểm tra được $\gcd(ar,m)=1$ và với hai phần tử khác nhau $r_1,r_2\in R$ thì $ar_1\bmod m$ và $ar_2\bmod m$ cũng nhất định khác nhau. Do đó, ta có
    
    $$
    \prod_{r\in R}r \equiv \prod_{r\in R}ar = a^{\varphi(m)}\prod_{r\in R}r. \pmod{m}
    $$
    
    Lặp lại lập luận trước đó, rút gọn $\prod_{r\in R}r$, ta thu được $a^{\varphi(m)}\equiv 1\pmod m$.

Với số nguyên tố $p$, ta có $\varphi(p)=p-1$, do đó Định lý nhỏ Fermat là một trường hợp đặc biệt của Định lý Euler. Ngoài ra, số mũ $\varphi(m)$ trong Định lý Euler nhìn chung không phải là số mũ nhỏ nhất làm cho đẳng thức này đúng. Nó có thể được cải tiến xuống $\lambda(m)$, trong đó $\lambda(\cdot)$ là [Hàm Carmichael](./primitive-root.md#hàm-carmichael). Về bối cảnh đại số của các kết quả liên quan, có thể tham khảo mục [Nhóm nhân của các lớp đồng dư số nguyên](../algebra/ring-theory.md#ứng-dụng-nhóm-nhân-các-lớp-đồng-dư-số-nguyên).

## Định lý Euler mở rộng

Định lý Euler mở rộng[^ex-euler] tiếp tục tổng quát hóa kết luận sang trường hợp cơ số và modulo không nguyên tố cùng nhau. Nhờ đó, nó giải quyết triệt để bài toán tính lũy thừa với cơ số tùy ý dưới modulo tùy ý, đưa chúng về trường hợp số mũ nhỏ hơn $2\varphi(m)$, từ đó có thể tính bằng [Lũy thừa nhị phân](../binary-exponentiation.md) trong thời gian $O(\log\varphi(m))$.

???+ note "Định lý Euler mở rộng"
    Với mọi số nguyên dương $m$, số nguyên $a$ và số nguyên không âm $k$, ta có
    
    $$
    a^k \equiv \begin{cases}
    a^{k \bmod \varphi(m)},                &\gcd(a,m) =  1,                   \\
    a^k,                                   &\gcd(a,m)\ne 1, k <   \varphi(m), \\
    a^{(k \bmod \varphi(m)) + \varphi(m)}, &\gcd(a,m)\ne 1, k \ge \varphi(m).
    \end{cases} \pmod m
    $$

Trường hợp thứ hai có nghĩa là nếu $k < \varphi(m)$ thì không cần tiếp tục hạ bậc số mũ, chỉ cần áp dụng trực tiếp lũy thừa nhị phân; còn điểm khác biệt lớn nhất giữa trường hợp thứ ba và trường hợp thứ nhất là sau khi lấy dư để hạ bậc số mũ, có cần cộng thêm một lượng $\varphi(m)$ hay không. Tất nhiên, việc gộp trường hợp thứ nhất vào trường hợp thứ hai và thứ ba cũng vẫn đúng.

### Hiểu trực quan

Trước khi chứng minh chặt chẽ định lý, ta có thể hiểu trực quan ý nghĩa của định lý trước.

![fermat1](./images/fermat.svg)

Xét sự thay đổi của số dư $a^k\bmod m$ khi $k$ tăng dần. Vì giá trị của số dư nhất định nằm trong nửa khoảng $[0,m)$, trong khi $k$ có vô hạn giá trị. Coi $a^k\bmod m \mapsto a^{k+1}\bmod m$ là các cạnh có hướng giữa các nút số dư này. Khi đó, chúng nhất định tạo thành chu trình như hình minh họa.

Định lý Euler mở rộng chỉ ra rằng các chu trình này có thể là chu trình thuần túy (trường hợp thứ nhất) hoặc chu trình hỗn hợp (trường hợp thứ hai và thứ ba). Trong chu trình thuần túy, không có nút nào có hai nút tiền nhiệm, còn trong chu trình hỗn hợp thì xuất hiện trường hợp như vậy. Do đó, với trường hợp tổng quát, chỉ cần tìm được độ dài của chu kỳ và độ dài đoạn trước khi đi vào chu kỳ là có thể lợi dụng tính chất này để hạ bậc số mũ.

### Chứng minh chặt chẽ

Mục này trình bày chứng minh chặt chẽ cho Định lý Euler mở rộng.

??? note "Chứng minh"
    Trước hết chứng minh tồn tại $k_0\in\mathbf N$ sao cho số nguyên $a$ và $m':=\dfrac{m}{\gcd(a^{k_0},m)}$ nguyên tố cùng nhau. Để làm điều đó, đặt $\nu_p(n)$ là số mũ của số nguyên tố $p$ trong phân tích thừa số nguyên tố của số nguyên $n$, khi đó ta có thể chọn
    
    $$
    k_0 = \max\left\{\left\lceil\dfrac{\nu_p(m)}{\nu_p(a)}\right\rceil : \nu_p(a)>0\right\}.
    $$
    
    Vì số mũ của tất cả các thừa số nguyên tố chung giữa $m$ và $a$ đều đã nằm trong $a^{k_0}$, nên $a$ nguyên tố cùng nhau với thừa số còn lại của $m$ là $m'=\dfrac{m}{\gcd(a^{k_0},m)}$.
    
    Tiếp theo, với $k\ge k_0$, xét quan hệ đồng dư
    
    $$
    b\equiv a^k. \pmod m
    $$
    
    Do $\gcd(a^{k_0},m)=\gcd(a^k,m)\mid b$, nên khi chia cả hai vế của đẳng thức (bao gồm cả modulo) cho $\gcd(a^{k_0},m)$, ta có
    
    $$
    \dfrac{b}{\gcd(a^{k_0},m)} \equiv \dfrac{a^{k_0}}{\gcd(a^{k_0},m)}\cdot a^{k-k_0}. \pmod{m'}
    $$
    
    Lúc này, vì $a$ và modulo $m'$ nguyên tố cùng nhau, ta có thể áp dụng trực tiếp Định lý Euler, thu được
    
    $$
    \dfrac{b}{\gcd(a^{k_0},m)} \equiv \dfrac{a^{k_0}}{\gcd(a^{k_0},m)}\cdot a^{(k-k_0)\bmod\varphi(m')}. \pmod{m'}
    $$
    
    Do đó, nhân ngược thừa số $\gcd(a^{k_0},m)$ trở lại, ta thu được
    
    $$
    b \equiv a^{k_0}\cdot a^{(k-k_0)\bmod\varphi(m')} = a^{k_0 + (k-k_0)\bmod\varphi(m')}. \pmod{m}
    $$
    
    Như vậy ta đã thu được dạng của Định lý Euler mở rộng. Công thức cho thấy độ dài của chu kỳ là $\varphi(m')$, và độ dài đoạn trước khi đi vào chu kỳ là $k_0$.
    
    Các tham số thu được ở đây chặt hơn so với trong Định lý Euler mở rộng, nhưng nhìn chung việc tính các tham số này không dễ. Ta có thể chứng minh rằng các tham số này có thể nới lỏng thành trường hợp trong Định lý Euler mở rộng. Trước hết, sử dụng [biểu thức của hàm Euler](./euler-totient.md), ta biết vì $m'\mid m$ nên $\varphi(m')\mid\varphi(m)$. Nói cách khác, $\varphi(m)$ cũng là một chu kỳ của nó. Thứ hai, $k_0$ cũng có thể nới lỏng thành $\varphi(m)$. Điều này là do với mọi $m\in\mathbf N_+$ và mọi $p\mid m$, ta đều có
    
    $$
    \begin{aligned}
    \varphi(m) &\ge \varphi(p^{\nu_p(m)}) = (p-1)p^{\nu_p(m)-1} \ge p^{\nu_p(m)-1} \\
    &= (1+(p-1))^{\nu_p(m)-1} \ge 1 + (p-1)(\nu_p(m)-1) \\
    &\ge 1 + (\nu_p(m)-1) = \nu_p(m).
    \end{aligned}
    $$
    
    Trong đó, bất đẳng thức ở dòng thứ hai sử dụng khai triển nhị thức Newton và chỉ giữ lại số hạng hằng số và số hạng bậc nhất. Do đó, ta có
    
    $$
    k_0 \le \max\{\nu_p(m):p\in\mathbf P\}\le \varphi(m).
    $$
    
    Điều này hoàn tất việc chứng minh kết luận đã nêu.

## Bài tập ví dụ

Mục này trình bày một ứng dụng kinh điển của Định lý Euler mở rộng thông qua một bài tập ví dụ — tính tháp lũy thừa dưới modulo tùy ý. **Tháp lũy thừa** (power tower) chỉ biểu thức có dạng $A\uparrow(B\uparrow(C\uparrow(D\uparrow\cdots)))$, trong đó $\uparrow$ là ký hiệu mũi tên Knuth, và $A,B,C,D,\cdots$ là một dãy các số nguyên không âm.

???+ example "[Library Checker - Tetration Mod](https://judge.yosupo.jp/problem/tetration_mod)"
    Có $T$ bộ test. Trong mỗi bộ test, cho $A,B,M$, tính $(A\uparrow\uparrow B)\bmod M$. Trong đó, $A\uparrow\uparrow B$ biểu thị tháp lũy thừa gồm $B$ số $A$. Hoặc định nghĩa một cách hình thức:
    
    $$
    A \uparrow\uparrow B =
    \begin{cases}
    1 , & B = 0,\\
    A\uparrow(A\uparrow\uparrow(B-1)), & B > 0.
    \end{cases}
    $$
    
    Quy ước $0^0=1$.

??? note "Lời giải"
    Sử dụng định nghĩa của $A\uparrow\uparrow B$ và tính bằng đệ quy. Để tính $(A\uparrow\uparrow B)\bmod M$, chỉ cần áp dụng Định lý Euler mở rộng để tính $(A\uparrow\uparrow(B-1))\bmod\varphi(M)$. Do $\varphi(\varphi(n)) \le n/2$ đúng với mọi $n\ge 2$, quá trình đệ quy chắc chắn kết thúc trong $O(\log M)$ bước. Khi áp dụng Định lý Euler mở rộng, cần phân biệt xem kết quả tính toán hiện tại có nhỏ hơn hẳn modulo hiện tại hay không. Để làm điều này, chỉ cần kiểm tra thêm một bước khi lấy dư. Ngoài ra, cần chú ý xử lý các trường hợp biên.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/fermat/tetration.cpp"
    ```

??? warning "Chứng minh tính đúng đắn của kỹ thuật lấy modulo"
    Cài đặt này sử dụng
    
    $$
    r_m(v) = \begin{cases} v\bmod m, &\text{if }v < m, \\ v \bmod m + m, &\text{if }v \ge m\end{cases}
    $$
    
    thay cho phép lấy modulo thông thường, tương đương với việc đồng thời lưu thông tin số dư $v\bmod m$ và thông tin vượt ngưỡng $v \ge m$. Định lý Euler mở rộng chỉ đảm bảo rằng khi cả thông tin số dư và thông tin vượt ngưỡng của số mũ đều đúng thì phép tính lũy thừa mới cho ra thông tin số dư đúng; tuy nhiên, tính đúng đắn của thông tin vượt ngưỡng lại không được đảm bảo. Ví dụ, khi tính $r_6(2^4)$, số mũ cần lấy modulo theo $\varphi(6)=2$, mà $r_2(4)=2$ (tức số dư là $0$ và có vượt ngưỡng), sau khi tính lũy thừa sẽ thu được $r_6(2^2) = 4$; so với đáp án đúng $r_6(2^4) = 10$, số dư modulo $6$ là đúng, nhưng thông tin vượt ngưỡng bị mất. Tuy nhiên, có thể chứng minh rằng mặc dù thông tin vượt ngưỡng có thể bị mất, thông tin số dư vẫn luôn đúng. Do đó, thuật toán tính lũy thừa dựa trên kỹ thuật lấy modulo này cũng luôn đúng.
    
    Xét quá trình lặp của thuật toán. Giả sử khi quay lui từ tầng trong cùng ra các hàm tầng ngoài, lỗi thông tin vượt ngưỡng đầu tiên xảy ra khi tính $r_m(a^k)$. Khi $k<\varphi(m)$ thì số mũ chính xác, không thể sai sót, do đó giả sử $k\ge\varphi(m)$; lúc này $k\ge k\bmod\varphi(m)+\varphi(m)$, tức là việc lấy modulo chỉ đánh giá thấp số mũ đi, thông tin vượt ngưỡng không thể tự nhiên sinh ra, khả năng sai duy nhất là lẽ ra phải ghi nhận vượt ngưỡng nhưng thực tế lại không ghi nhận, tức là
    
    $$
    a^{k\bmod\varphi(m)+\varphi(m)} < m \le a^{k}.
    $$
    
    Bất đẳng thức này chỉ có thể xảy ra khi $a \ge 2$, nên biểu thức vế trái không nhỏ hơn $2^{\varphi(m)}$. Tuy nhiên, $2^{\varphi(m)} < m$ chỉ xảy ra khi $m = 6$.[^phi-ineq] Thay vào bất đẳng thức trên, ta được $a^{k\bmod 2 + 2} < 6 \le a^{k}$. Ở biểu thức vế trái, nếu $k$ chẵn thì số mũ là $2$, suy ra $a = 2$ và $k \ge 4$; nếu $k$ lẻ thì số mũ là $3$, vô nghiệm. Tóm lại, việc mất thông tin vượt ngưỡng chỉ xảy ra khi $m=6,~a=2$ và $k\ge 4$ là số chẵn.
    
    Dưới đây chứng minh rằng trong trường hợp này, việc mất thông tin vượt ngưỡng không ảnh hưởng đến các phép tính tiếp theo. Chỉ xét các trường hợp không tầm thường $a_i\ge 2$ (khi $a_i\le 1$ thì giá trị lũy thừa không vượt quá $1$, không bao giờ vượt ngưỡng). Modulo ở tầng trong là $6$, nên modulo $m_1$ sau khi quay lui một tầng thỏa mãn $\varphi(m_1)=6$, chỉ có thể là một trong các giá trị $7,9,14,18$. Khi quay lui đến tầng này, cần tính $r_{m_1}(a_1^{k_1})$, trong đó $k_1$ đáng lẽ phải là $10$, nhưng thực tế lại là $4$. Nhưng với mọi $a_1$ và các giá trị $m_1$ này, ta đều có $a_1^{4}\equiv a_1^{10}\pmod {m_1}$. Để thấy điều này, chú ý rằng trong phần [Chứng minh](#chứng-minh-chặt-chẽ) Định lý Euler mở rộng ở trên ta đã có: với mọi $a$ và $m$, độ dài $k_0$ trước khi số dư lũy thừa $a^k\bmod m$ đi vào chu kỳ đều không vượt quá $\nu_+(m):=\max\{\nu_p(m) : p\mid m\}$, và độ dài chu kỳ là ước của $\varphi(m)$. Mà $\nu_+(m_1)\le 2$, nên $k_1=4$ đã đi vào chu kỳ, và nó cách $10$ đúng $\varphi(m_1)=6$, tức là đồng dư thức trên luôn đúng. Do đó thông tin số dư là đúng. Tiếp theo xét thông tin vượt ngưỡng. Vì giá trị thực ở tầng trong là $2^k\ge 16>10$, nên $a_1^{2^k}\ge a_1^{10}\ge m_1$, tầng này luôn phải đánh dấu vượt ngưỡng. Nhưng tầng này chỉ trả về việc $a_1^4$ có vượt ngưỡng hay không; khả năng sai duy nhất là $a_1^4<m_1$, tức chỉ có thể là $a_1=2,~m_1=18$. Các trường hợp còn lại đều đã đánh dấu vượt ngưỡng đúng, tiếp tục quay lui tự nhiên sẽ đúng. Còn khi $a_1=2,~m_1=18$, lẽ ra phải trả về $34$, thực tế trả về $16$, cần quay lui thêm một tầng nữa, lúc này $m_2$ chỉ có thể là một trong các giá trị $19,27,38,54$. Lúc này luôn có $\nu_+(m_2)\le 3 < 16$ và $34-16=\varphi(m_2)$, nên thông tin số dư đúng; hơn nữa $a_2^{16}\ge m_2$ luôn đúng, nên thông tin vượt ngưỡng cũng đúng. Do đó kết quả lúc này đúng, và các bước quay lui tiếp theo tất yếu cũng đúng.
    
    Vì modulo ở các tầng giảm nghiêm ngặt nên $m=6$ xuất hiện tối đa một lần. Tóm lại, khi sử dụng kỹ thuật lấy modulo này để tính lũy thừa nhiều tầng, thông tin số dư ở mọi tầng đều đúng, và tối đa chỉ có hai tầng bị sai thông tin vượt ngưỡng. Chú ý rằng trong chứng minh không giả sử cơ số ở các tầng lấy lũy thừa giống nhau, nên kết luận cũng đúng cho trường hợp các cơ số khác nhau.

## Bài tập

-   [Luogu P5091【模板】扩展欧拉定理](https://www.luogu.com.cn/problem/P5091)
-   [Codeforces 906 D. Power Tower](https://codeforces.com/problemset/problem/906/D)
-   [Luogu P3747 \[六省联考 2017\] 相逢是问候](https://www.luogu.com.cn/problem/P3747)
-   [Luogu P4139 上帝与集合的正确用法](https://www.luogu.com.cn/problem/P4139)
-   [Luogu P3934 \[Ynoi Easy Round 2016\] 炸脖龙 I](https://www.luogu.com.cn/problem/P3934)
-   [Luogu P6736「Wdsr-2」白泽教育](https://www.luogu.com.cn/problem/P6736)

## Tài liệu tham khảo và chú thích

-   [Fermat's little theorem - Wikipedia](https://en.wikipedia.org/wiki/Fermat%27s_little_theorem)
-   [Euler's theorem - Wikipedia](https://en.wikipedia.org/wiki/Euler%27s_theorem)
-   Hardy, Godfrey Harold, and Edward Maitland Wright. An introduction to the theory of numbers. Oxford university press, 1979.

[^ex-euler]: Tên gọi này chủ yếu xuất hiện trong giới lập trình thi đấu, chứ không phải tên gọi phổ biến chung cho kết quả này.

[^phi-ineq]: Theo bài báo Kendall, R. and Osborn, R. (1965) Two Simple Lower Bounds for the Euler ϕ-Function. Texas Journal of Science, 17, 324-326, với $m > 6$ ta luôn có $\varphi(m)\ge\sqrt{m}$. Tính toán trực tiếp cho thấy với $m\ge 16$, luôn có $\sqrt{m}\ge\log_2m$. Do đó, bất đẳng thức $\varphi(m)\ge\log_2m$ đúng với mọi $m\ge 16$. Các trường hợp còn lại có thể kiểm tra từng trường hợp một.
