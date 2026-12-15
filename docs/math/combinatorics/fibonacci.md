Dãy Fibonacci (The Fibonacci sequence, [OEIS A000045](http://oeis.org/A000045)) được định nghĩa như sau:

$$
F_0 = 0, F_1 = 1, F_n = F_{n-1} + F_{n-2}
$$

Một số hạng đầu tiên của dãy là:

$$
0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, \dots
$$

## Dãy Lucas

Dãy Lucas (The Lucas sequence, [OEIS A000032](http://oeis.org/A000032)) được định nghĩa như sau:

$$
L_0 = 2, L_1 = 1, L_n = L_{n-1} + L_{n-2}
$$

Một số hạng đầu tiên của dãy là:

$$
2, 1, 3, 4, 7, 11, 18, 29, 47, 76, 123, 199, \dots
$$

Khi nghiên cứu dãy Fibonacci, rất nhiều lúc ta cần sử dụng dãy Lucas làm công cụ hỗ trợ.

## Công thức số hạng tổng quát của dãy Fibonacci

Số Fibonacci thứ $n$ có thể được tính trong thời gian $\Theta (n)$ bằng công thức truy hồi. Tuy nhiên, chúng ta vẫn có những phương pháp tính nhanh hơn.

### Nghiệm giải tích

Nghiệm giải tích tức là lời giải dưới dạng công thức đóng. Ta có công thức số hạng tổng quát của dãy Fibonacci (Công thức Binet / Binet's Formula):

$$
F_n = \frac{\left(\frac{1 + \sqrt{5}}{2}\right)^n - \left(\frac{1 - \sqrt{5}}{2}\right)^n}{\sqrt{5}}
$$

Công thức này dễ dàng chứng minh bằng quy nạp, hoặc suy ra thông qua hàm sinh, hay giải phương trình.

Tất nhiên bạn có thể nhận thấy rằng số hạng thứ hai ở tử số của công thức này luôn nhỏ hơn $1$ và giảm theo tốc độ hàm mũ. Do đó, ta có thể viết lại công thức này thành

$$
F_n = \left[\frac{\left(\frac{1 + \sqrt{5}}{2}\right)^n}{\sqrt{5}}\right]
$$

Dấu ngoặc vuông ở đây biểu thị việc làm tròn đến số nguyên gần nhất.

Việc tính toán theo hai công thức này đòi hỏi độ chính xác cực kỳ cao, nên trong thực tế ít được sử dụng. Tuy nhiên đừng xem nhẹ chúng! Kết hợp với khái niệm thặng dư bậc hai và nghịch đảo modulo, việc sử dụng công thức này trong OI vẫn rất hữu ích.

### Công thức số hạng tổng quát của dãy Lucas

Ta có công thức số hạng tổng quát của dãy Lucas:

$$
L_n = \left(\frac{1 + \sqrt{5}}{2}\right)^n + \left(\frac{1 - \sqrt{5}}{2}\right)^n
$$

Rất giống với dãy Fibonacci. Thực tế ta có:

$$
\frac{L_n + F_n\sqrt{5}}{2} = \left(\frac{1 + \sqrt{5}}{2}\right)^n
$$

Nói cách khác, $L_n$ và $F_n$ chính là các hệ số ở tử số sau khi khai triển nhị thức $\left(\frac{1 + \sqrt{5}}{2}\right)^n$ rồi gộp các hạng tử đồng dạng. Hay nói cách khác, toàn bộ các nghiệm nguyên không âm của phương trình Pell

$$
x^2-5y^2=\pm 4
$$

chính xác là

$$
\frac{x_n + y_n\sqrt{5}}{2} = \frac{L_n + F_n\sqrt{5}}{2}
$$

tức là dãy Lucas và dãy Fibonacci, trong đó khi $n$ lẻ thì vế phải là $-4$, còn khi $n$ chẵn thì vế phải là $4$. Do đó ta có

$$
{L_n}^2-5{F_n}^2=4{\left(-1\right)}^n
$$

### Dạng ma trận

Phép truy hồi của dãy Fibonacci có thể được biểu diễn dưới dạng nhân ma trận:

$$
\begin{bmatrix}F_{n-1} & F_{n} \cr\end{bmatrix} = \begin{bmatrix}F_{n-2} & F_{n-1} \cr\end{bmatrix} \begin{bmatrix}0 & 1 \cr 1 & 1 \cr\end{bmatrix}
$$

Đặt $P = \begin{bmatrix}0 & 1 \cr 1 & 1 \cr\end{bmatrix}$, ta thu được

$$
\begin{bmatrix}F_n & F_{n+1} \cr\end{bmatrix} = \begin{bmatrix}F_0 & F_1 \cr\end{bmatrix} P^n
$$

Nhờ vậy, ta có thể dùng phép nhân ma trận để tính dãy Fibonacci trong thời gian $\Theta(\log n)$. Ngoài ra, công thức ở phần trước cũng có thể suy ra thông qua việc chéo hóa ma trận.

### Phương pháp nhân đôi nhanh

Từ phương pháp trên, ta có thể suy ra các đẳng thức sau:

$$
\begin{aligned}
F_{2k} &= F_k (2 F_{k+1} - F_{k}) \\
F_{2k+1} &= F_{k+1}^2 + F_{k}^2
\end{aligned}
$$

Do đó, ta có thể tính nhanh hai số Fibonacci liên tiếp bằng phương pháp này (hằng số nhỏ hơn so với nhân ma trận). Code như sau, giá trị trả về là một cặp $(F_n,F_{n+1})$.

```cpp
pair<int, int> fib(int n) {
  if (n == 0) return {0, 1};
  auto p = fib(n >> 1);
  int c = p.first * (2 * p.second - p.first);
  int d = p.first * p.first + p.second * p.second;
  if (n & 1)
    return {d, c + d};
  else
    return {c, d};
}
```

## Tính chất

Dãy Fibonacci sở hữu rất nhiều tính chất thú vị, dưới đây liệt kê một số tính chất đơn giản:

1.  Đồng nhất thức Cassini (Cassini's identity): $F_{n-1} F_{n+1} - F_n^2 = (-1)^n$.
2.  Tính chất cộng: $F_{n+k} = F_k F_{n+1} + F_{k-1} F_n$.
3.  Chọn $k = n$ trong tính chất trên, ta được $F_{2n} = F_n (F_{n+1} + F_{n-1})$.
4.  Từ tính chất trên có thể chứng minh bằng quy nạp rằng $\forall k\in \mathbb{N}, F_n \mid F_{nk}$.
5.  Khi $a\neq 2$, tính chất trên có chiều đảo, tức là $F_a \mid F_b \Rightarrow a \mid b$. Khi $a=2$ thì không đúng, vì $F_2=1$ chia hết mọi $F_b$, ví dụ $F_2 \mid F_3$ nhưng $2\nmid 3$.
6.  Tính chất GCD: $(F_m, F_n) = F_{(m, n)}$.
7.  Việc lấy hai số hạng liên tiếp của dãy Fibonacci làm đầu vào sẽ khiến thuật toán Euclid rơi vào độ phức tạp tệ nhất (xem chi tiết tại [Wikipedia - Gabriel Lamé](https://en.wikipedia.org/wiki/Gabriel_Lam%C3%A9)).

### Mối quan hệ giữa dãy Fibonacci và dãy Lucas

Không khó để nhận ra các đẳng thức liên quan đến dãy Lucas và dãy Fibonacci có sự tương đồng rất lớn với các công thức lượng giác. Ví dụ:

$$
\frac{L_n + F_n\sqrt{5}}{2} = \left(\frac{1 + \sqrt{5}}{2}\right)^n
$$

rất giống với

$$
\cos nx + i\sin nx = \left(\cos x + i\sin x\right)^n
$$

Và

$$
{L_n}^2-5{F_n}^2=4{\left(-1\right)}^n
$$

rất giống với

$$
\cos^2 x + \sin^2 x = 1
$$

Vì vậy, dãy Lucas rất giống hàm cosin, còn dãy Fibonacci rất giống hàm sin. Chẳng hạn, dựa vào

$$
\left(\frac{1 + \sqrt{5}}{2}\right)^m\left(\frac{1 + \sqrt{5}}{2}\right)^n = \left(\frac{1 + \sqrt{5}}{2}\right)^{m+n}
$$

ta thu được đẳng thức tổng hai chỉ số:

$$
2L_{m+n}=5F_mF_n+L_mL_n
$$

$$
2F_{m+n}=F_mL_n+L_mF_n
$$

Từ đó suy ra hệ quả là đẳng thức nhân đôi chỉ số:

$$
L_{2n}={L_n}^2-2{\left(-1\right)}^n
$$

$$
F_{2n}=F_nL_n
$$

Đây cũng là một cách để nhân đôi nhanh chỉ số. Tương tự, ta cũng có thể mô phỏng theo các công thức lượng giác như tính chẵn lẻ, biến đổi tổng thành tích, tích thành tổng, công thức hạ bậc/góc chia đôi, phép thế vạn năng, v.v., để suy ra nhiều đẳng thức tương ứng khác liên quan đến dãy Lucas và dãy Fibonacci.

## Mã hóa Fibonacci

Chúng ta có thể dùng dãy Fibonacci để mã hóa các số nguyên dương. Theo [Định lý Zeckendorf](https://zh.wikipedia.org/wiki/%E9%BD%8A%E8%82%AF%E5%A4%9A%E5%A4%AB%E5%AE%9A%E7%90%86), mọi số tự nhiên $n$ đều có thể được biểu diễn một cách duy nhất dưới dạng tổng của một số số Fibonacci:

$$
N = F_{k_1} + F_{k_2} + \ldots + F_{k_r}
$$

với $k_1 \ge k_2 + 2,\ k_2 \ge k_3 + 2,\  \ldots,\  k_r \ge 2$ (tức là không được sử dụng hai số Fibonacci liên tiếp).

Do đó, ta có thể biểu diễn một số nguyên dương bằng mã $d_0 d_1 d_2 \dots d_s 1$, trong đó $d_i=1$ biểu thị có sử dụng $F_{i+2}$. Ở vị trí cuối cùng của mã, ta bắt buộc thêm một bit 1 (như vậy sẽ xuất hiện hai bit 1 đứng cạnh nhau) để đánh dấu kết thúc chuỗi mã hóa. Dưới đây là một vài ví dụ:

$$
\begin{aligned}
1 &=& 1 &=& F_2 &=& (11)_F \\
2 &=& 2 &=& F_3 &=& (011)_F \\
6 &=& 5 + 1 &=& F_5 + F_2 &=& (10011)_F \\
8 &=& 8 &=& F_6 &=& (000011)_F \\
9 &=& 8 + 1 &=& F_6 + F_2 &=& (100011)_F \\
19 &=& 13 + 5 + 1 &=& F_7 + F_5 + F_2 &=& (1001011)_F
\end{aligned}
$$

Quá trình mã hóa $n$ có thể được giải quyết bằng thuật toán tham lam:

1.  Duyệt các số Fibonacci $F_i$ theo thứ tự từ lớn đến nhỏ cho đến khi $F_i\le n$.
2.  Trừ $n$ đi $F_i$, đặt một bit 1 tại vị trí $i-2$ trong mã (mã được đánh chỉ số từ trái sang phải bắt đầu từ 0).
3.  Nếu $n$ vẫn dương, quay lại bước 1.
4.  Cuối cùng, thêm một bit 1 vào cuối mã để đánh dấu vị trí kết thúc mã.

Quá trình giải mã thực hiện tương tự: trước tiên xóa bit 1 ở cuối, sau đó với mỗi vị trí $i$ có giá trị 1 trong mã (đánh chỉ số từ trái sang phải bắt đầu từ 0), cộng dồn $F_{i+2}$ vào kết quả. Kết quả cuối cùng chính là số ban đầu.

## Tính tuần hoàn theo modulo

Đối với dãy Fibonacci theo modulo $m$, ta có thể dễ dàng dùng nguyên lý Dirichlet (nguyên lý chuồng bồ câu) để chứng minh rằng dãy này có tính tuần hoàn. Vì giá trị của mỗi số hạng Fibonacci phụ thuộc vào hai số hạng liền trước, ta cần dùng cặp số gồm hai số Fibonacci liên tiếp để mô tả trạng thái hiện tại của dãy. Xét $m^2+1$ cặp số Fibonacci đầu tiên theo modulo $m$:

$$
(F_0,\ F_1),\ (F_1,\ F_2),\ \ldots,\ (F_{m^2},\ F_{m^2 + 1})
$$

Hệ thặng dư modulo $m$ có kích thước là $m$, điều này có nghĩa là có tối đa $m^2$ cặp số đôi một khác nhau. Vì vậy, trong $m^2+1$ cặp số đầu tiên chắc chắn có hai cặp giống nhau, và từ hai cặp số này trở đi sẽ sinh ra cùng một dãy Fibonacci. Như vậy, dãy Fibonacci là tuần hoàn, và chu kỳ (dương nhỏ nhất) không vượt quá $m^2$.

### Chu kỳ Pisano

Chu kỳ dương nhỏ nhất của dãy Fibonacci theo modulo $m$ được gọi là **chu kỳ Pisano** (Pisano period, [OEIS A001175](http://oeis.org/A001175)). Trong bài viết này, ta ký hiệu $\pi(m)$ là chu kỳ Pisano theo modulo $m$.

Nhận xét này có thể được dùng để tính giá trị số Fibonacci thứ $n$ theo modulo $m$. Nếu $n$ rất lớn, ta cần tính chu kỳ của số Fibonacci theo modulo $m$. Tất nhiên, chỉ cần tính được một chu kỳ là đủ, không nhất thiết phải là chu kỳ dương nhỏ nhất.

Để làm được điều đó, ta có các kết quả sau:

1.  Với các modulo nguyên tố cùng nhau $m_1, m_2$, ta có $\pi(m_1m_2)=\operatorname{lcm}(\pi(m_1),\pi(m_2))$.
2.  Với số nguyên tố $p$ và số nguyên dương $e$, ta có $\pi(p^{e})\mid p^{e-1}\pi(p)$.
3.  Với $m=2^e~(e\in\mathbf N_+)$, ta có $\pi(m)=3\cdot 2^{e-1}$.
4.  Với $m=5^e~(e\in\mathbf N_+)$, ta có $\pi(m)=4\cdot 5^e$.
5.  Cuối cùng, với số nguyên tố $p\equiv\pm1\pmod{10}$, ta có $\pi(p)\mid(p-1)$; với số nguyên tố $p\equiv\pm3\pmod{10}$, ta có $\pi(p)\mid 2(p+1)$.

Tổng hợp các trường hợp này, có thể chỉ ra rằng: chu kỳ Pisano theo modulo $m$ sẽ không vượt quá $6m$, dấu bằng xảy ra khi và chỉ khi $m = 2\times 5^e~(e\in\mathbf N_+)$.

Sử dụng các kết quả trên, dựa vào thuật toán phân tích thừa số nguyên tố, ta có thể thu được phương pháp tính nhanh chu kỳ Pisano như sau:

??? example "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/combinatorics/fibonacci/pisano_estimate.cpp:pisano"
    ```

Chu kỳ thu được theo cách này có thể chỉ là một bội số của chu kỳ Pisano. Để thu được chu kỳ Pisano chính xác, ta có thể tiếp tục xét các ước của chu kỳ đó; hoặc có thể tính trực tiếp bằng [Thuật toán BSGS](../number-theory/discrete-logarithm.md#thuật-toán-bước-lớn-bước-nhỏ-baby-step-giant-step) với độ phức tạp thời gian $O(\sqrt{m})$.

### Chứng minh

Cuối cùng, bài viết này trình bày ngắn gọn chứng minh cho các kết luận về chu kỳ Pisano ở trên. Cần lưu ý rằng bằng phương pháp trình bày dưới đây, các kết luận tương tự có thể tổng quát hóa cho dãy truy hồi tuyến tính thuần nhất hệ số hằng bậc hai tổng quát. Mặc dù hằng số cụ thể có sự khác biệt, chu kỳ Pisano theo modulo $m$ của các dãy này đều là $O(m)$.

Nhận xét đầu tiên là: sử dụng [Định lý thặng dư Trung Hoa](../number-theory/crt.md), ta có thể thu hẹp phạm vi xét về trường hợp modulo là lũy thừa của số nguyên tố. Giả sử $m_1, m_2$ là hai modulo nguyên tố cùng nhau. Chu kỳ của dãy Fibonacci theo modulo $m_1$ là $\pi(m_1)$ và các bội của nó, theo modulo $m_2$ là $\pi(m_2)$ và các bội của nó, do đó chu kỳ dương nhỏ nhất của nó theo modulo $m_1m_2$ chính là bội chung nhỏ nhất của $\pi(m_1)$ và $\pi(m_2)$. Đây chính là kết luận 1 ở phần trước.

Một nhận xét khác là: chu kỳ Pisano theo modulo $m$ thực chất là số nguyên dương $k$ nhỏ nhất sao cho

$$
A^k = \begin{pmatrix} 1&1\\1&0 \end{pmatrix}^k \equiv I \pmod{m}.
$$

Nói cách khác, nó chính là [cấp](../algebra/group-theory.md#cấp) của ma trận $A$ theo modulo $m$[^mod-m].

Đối với trường hợp modulo lũy thừa số nguyên tố $m=p^e$, ta có thể liên hệ với trường hợp modulo số nguyên tố tương ứng thông qua lập luận nâng lũy thừa kinh điển. Đặt $k=\pi(p^e)$, khi đó tồn tại ma trận vuông cấp hai $\Lambda$ sao cho

$$
A^k = p^e\Lambda + I 
$$

thỏa mãn. Do đó, theo [Định lý nhị thức](./combination.md#định-lý-nhị-thức), ta có

$$
A^{kp} = (p^e\Lambda + I)^p = I + \sum_{i=1}^p\binom{p}{i}(p^e\Lambda)^i \equiv I\pmod{p^{e+1}}. 
$$

Vì vậy, theo [tính chất của cấp](../number-theory/primitive-root.md#cấu-trúc-tuần-hoàn-của-lũy-thừa), ta có $\pi(p^{e+1})\mid kp = p\pi(p^e)$. Quy nạp theo $e$, ta biết $\pi(p^e)\mid p^{e-1}\pi(p)$ luôn đúng.

Đối với trường hợp modulo số nguyên tố $p$, bài viết này thảo luận hai cách chứng minh.

=== "Sử dụng công thức số hạng tổng quát"
    Một cách là sử dụng công thức số hạng tổng quát của dãy Fibonacci:
    
    $$
    F_n = \dfrac{1}{\sqrt{5}}\left(\dfrac{1+\sqrt{5}}{2}\right)^n - \dfrac{1}{\sqrt{5}}\left(\dfrac{1-\sqrt{5}}{2}\right)^n.
    $$
    
    Khai triển bằng định lý nhị thức và triệt tiêu các hạng tử chứa căn:
    
    $$
    F_n = \dfrac{1}{2^{n-1}}\sum_{i=0}^{\lfloor(n-1)/2\rfloor}\binom{n}{2i+1}5^i.
    $$
    
    Với $p=2$, biểu thức này không thể lấy modulo trực tiếp, nhưng có thể kiểm chứng được chu kỳ Pisano tương ứng là $\pi(2)=3$. Với $p=5$, ta có $F_n\equiv n\cdot 3^{n-1}\pmod{p}$, có thể kiểm chứng trực tiếp chu kỳ Pisano tương ứng là $\pi(5)=20$. Với các modulo nguyên tố lẻ còn lại, có thể chia làm hai trường hợp:
    
    -   Nếu $p\equiv 1,4\pmod{5}$, thì
    
        $$
        \begin{aligned}
        F_{p} &\equiv \dfrac{1}{2^{p-1}}\binom{p}{p}5^{(p-1)/2} \equiv 1 \pmod{p},\\
        F_{p+1} &\equiv \dfrac{1}{2^p}\left(\binom{p+1}{1} + \binom{p+1}{p}5^{(p-1)/2}\right) \equiv 1 \pmod{p}.
        \end{aligned}
        $$
    
        Trong quá trình rút gọn, ta đã sử dụng các kết luận sau: theo [Định lý Lucas](../number-theory/lucas.md), với mọi $0 < k < p$ đều có $\dbinom{p}{k}\equiv 0\pmod{p}$, và với mọi $1 < k < p$ đều có $\dbinom{p+1}{k}\equiv 0\pmod{p}$; theo [Định lý nhỏ Fermat](../number-theory/fermat.md#định-lý-nhỏ-fermat), ta có $2^{p-1}\equiv 5^{p-1}\equiv 1\pmod{p}$; với $p\equiv 1,4\pmod{5}$, thì $p$ là thặng dư bậc hai modulo $5$, áp dụng [Luật thuận nghịch bậc hai](../number-theory/quad-residue.md#luật-tương-hỗ-bậc-hai), $5$ cũng là thặng dư bậc hai modulo $p$, do đó $5^{(p-1)/2} \equiv 1\pmod{p}$. Từ đây, ta có $(F_p,F_{p+1}) \equiv (F_1,F_2) \pmod{p}$, nên $(p-1)$ là một chu kỳ theo modulo $p$. Vậy $\pi(p)\mid(p-1)$.
    -   Nếu $p\equiv 2,3\pmod{5}$, thì
    
        $$
        \begin{aligned}
        F_{2p} &\equiv \dfrac{1}{2^{2p-1}}\binom{2p}{p}5^{(p-1)/2} \equiv -1 \pmod{p},\\
        F_{2p+1} &\equiv \dfrac{1}{2^{2p}}\left(\binom{2p+1}{1} + \binom{2p+1}{p}5^{(p-1)/2} + \binom{2p+1}{2p+1}5^p\right) \equiv -1\pmod{p}.
        \end{aligned}
        $$
    
        Trong quá trình rút gọn, ta đã sử dụng các kết luận sau: theo Định lý Lucas, với mọi $0 < k < p$ và $p < k < 2p$ đều có $\dbinom{p}{k}\equiv 0\pmod{p}$, cùng với $\dbinom{2p}{p}\equiv 2\pmod{p}$, và với mọi $1 < k < p$ và $p + 1 < k < 2p$ đều có $\dbinom{p}{k}\equiv 0\pmod{p}$, cùng với $\dbinom{2p+1}{p}\equiv 2\pmod{p}$; theo Định lý nhỏ Fermat, ta có $2^{p-1}\equiv 5^{p-1}\equiv 1\pmod{p}$; với $p\equiv 2,3\pmod{5}$, thì $p$ là bất thặng dư bậc hai modulo $5$, áp dụng Luật thuận nghịch bậc hai, $5$ cũng là bất thặng dư bậc hai modulo $p$, do đó $5^{(p-1)/2} \equiv -1\pmod{p}$. Từ đây, ta có $(F_{2p},F_{2p+1}) \equiv (F_{-2},F_{-1}) \pmod{p}$, nên $2(p+1)$ là một chu kỳ theo modulo $p$. Vậy $\pi(p)\mid 2(p+1)$.
    
    Như vậy chứng minh hoàn tất. Hạn chế của phương pháp này là nó phụ thuộc rất nhiều vào công thức số hạng tổng quát của dãy Fibonacci, nên khó mở rộng trực tiếp cho trường hợp tổng quát.

=== "Sử dụng mở rộng trường"
    Một cách chứng minh khác là tìm cách tính trực tiếp cấp của ma trận $A=\begin{pmatrix}1&1\\1&0\end{pmatrix}$. [Đa thức đặc trưng](../linear-algebra/char-poly.md) của nó là $f(x) = x^2-x-1$, với biệt thức tương ứng là $\Delta = 5$. Với modulo $p=5$, ta có $\Delta\equiv 0\pmod{5}$, ma trận $A$ có hai giá trị riêng bằng nhau $\lambda=3$ và không thể chéo hóa, cần tính riêng. Với modulo $p\equiv 1,4\pmod{5}$, theo luật thuận nghịch bậc hai, biệt thức $\Delta=5$ là thặng dư bậc hai modulo $p$, ma trận $A$ có hai giá trị riêng phân biệt $\lambda_1\neq\lambda_2$ trong trường $\mathbf F_p$, cấp của ma trận $A$ chính là $\operatorname{lcm}(\operatorname{ord}(\lambda_1),\operatorname{ord}(\lambda_2))$, chắc chắn chia hết $|\mathbf F_p^\times|=p-1$. Với modulo $p\equiv 2,3\pmod{5}$, theo luật thuận nghịch bậc hai, biệt thức $\Delta=5$ là bất thặng dư bậc hai modulo $p$, ma trận $A$ không có giá trị riêng trong trường $\mathbf F_p$, mà chỉ có hai giá trị riêng phân biệt $\lambda_1\neq\lambda_2$ trong [mở rộng trường](../algebra/field-theory.md#mở-rộng-trường) $\mathbf F_p[\sqrt{5}]$. Do tự đồng cấu Frobenius $x\mapsto x^p$ hoán đổi hai nghiệm, ta có $\lambda_2=\lambda_1^p$, suy ra $\lambda_1^{p+1}=\lambda_2^{p+1}=\lambda_1\lambda_2=-1$, hay $\lambda_1^{2(p+1)}=\lambda_2^{2(p+1)}=1$. Từ đó, cấp của ma trận $A$ chính là $\operatorname{lcm}(\operatorname{ord}(\lambda_1),\operatorname{ord}(\lambda_2))$, chắc chắn chia hết $2(p+1)$. Kết quả này hoàn toàn trùng khớp với phương pháp trước.

Tóm lại, đối với các trường hợp khác nhau, ta tương ứng có:

-   $\pi(2^e)=\dfrac{3}{2}\cdot 2^e,~\dfrac{1}{4}\pi(5^e)=5^e$.
-   Khi $p\equiv\pm1\pmod{10}$, $\pi(p^e) \mid (p-1)p^{e-1}$, nên $\pi(p^e)\le p^e$.
-   Khi $p\equiv\pm3\pmod{10}$, $\dfrac{1}{4}\pi(p^e) \mid \dfrac{p+1}{2}p^{e-1}$, nên $\dfrac{1}{4}\pi(p^e)\le p^e$.

Vì vậy, áp dụng kết luận 1, với modulo tổng quát $m=\prod_i p_i^{e_i}$, ta có

$$
\begin{aligned}
\pi(m)&=\operatorname{lcm}\{\pi(p_i^{e_i}):p_i\in\mathbf P\} \\
&\le \operatorname{lcm}\{\pi(p_i^{e_i}):p_i=2\text{ or }p_i\equiv\pm1~(\operatorname{mod}{10})\}\\
&\quad \cdot 4\cdot\operatorname{lcm}\{\pi(p_i^{e_i})/4:p_i=5\text{ or }p_i\equiv\pm3~(\operatorname{mod}{10})\}\\
&\le \prod\{\pi(p_i^{e_i}):p_i=2\text{ or }p_i\equiv\pm1~(\operatorname{mod}{10})\}\\
&\quad \cdot 4\cdot\prod\{\pi(p_i^{e_i})/4:p_i=5\text{ or }p_i\equiv\pm3~(\operatorname{mod}{10})\}\\
&\le \dfrac{3}{2}\cdot\prod\{p_i^{e_i}:p_i=2\text{ or }p_i\equiv\pm1~(\operatorname{mod}{10})\}\\
&\quad \cdot 4\cdot\prod\{p_i^{e_i}:p_i=5\text{ or }p_i\equiv\pm3~(\operatorname{mod}{10})\}\\
&= 6m.
\end{aligned}
$$

Điều này chứng tỏ chu kỳ Pisano của dãy Fibonacci theo modulo $m$ luôn không vượt quá $6m$, hơn nữa dấu bằng xảy ra khi và chỉ khi $m=2\cdot 5^e$.

## Bài tập

-   [SPOJ - Euclid Algorithm Revisited](http://www.spoj.com/problems/MAIN74/)
-   [SPOJ - Fibonacci Sum](http://www.spoj.com/problems/FIBOSUM/)
-   [HackerRank - Is Fibo](https://www.hackerrank.com/challenges/is-fibo/problem)
-   [Project Euler - Even Fibonacci numbers](https://www.hackerrank.com/contests/projecteuler/challenges/euler002/problem)
-   [Luogu P4000 Dãy Fibonacci](https://www.luogu.com.cn/problem/P4000)

## Tài liệu tham khảo và chú thích

-   [Fibonacci sequence - Wikipedia](https://en.wikipedia.org/wiki/Fibonacci_sequence)
-   [Zeckendorf's theorem - Wikipedia](https://en.wikipedia.org/wiki/Zeckendorf%27s_theorem)
-   [Pisano period - Wikipedia](https://en.wikipedia.org/wiki/Pisano_period)

**Trang này chủ yếu được dịch từ bài viết [Числа Фибоначчи](http://e-maxx.ru/algo/fibonacci_numbers) và bản dịch tiếng Anh [Fibonacci Numbers](https://cp-algorithms.com/algebra/fibonacci-numbers.html). Trong đó, bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0. Nội dung có sửa đổi.**

[^mod-m]: Nói chính xác hơn, đó là cấp của ma trận $A$ trong nhóm tuyến tính tổng quát $GL_2(\mathbf Z_m)$.
