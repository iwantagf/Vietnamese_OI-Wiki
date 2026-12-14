author: iamtwz, billchenchina, CBW2007, CCXXXI, chinggg, Enter-tainer, eyedeng, FFjet, gaojude, Great-designer, H-J-Granger, Henry-ZHR, hsfzLZH1, Ir1d, kenlig, Konano, ksyx, luoguyuntianming, Marcythm, Menci, NachtgeistW, ouuan, Peanut-Tang, qwqAutomaton, sshwy, StudyingFather, Tiphereth-A, TrisolarisHD, TRSWNCA, Xeonacid, Yuuko10032, Zhangjiacheng2006, Zhoier, Hszzzx, shenshuaijie, kfy666

## Giới thiệu

**Lũy thừa nhanh** (fast exponentiation), còn được gọi là **lũy thừa nhị phân** (binary exponentiation) hay **phương pháp bình phương và nhân** (exponentiation by squaring), là một kỹ thuật tính $a^n$ trong thời gian $\Theta(\log n)$, trong khi cách tính trực tiếp mất thời gian $\Theta(n)$.

Kỹ thuật này có thể áp dụng trong bất kỳ ngữ cảnh nào mà phép nhân của $a$ thỏa mãn tính chất kết hợp, chẳng hạn như tính lũy thừa theo modulo, lũy thừa ma trận, v.v., xem chi tiết ở mục [Ứng dụng](#ứng-dụng) bên dưới.

## Quy trình

Tính $a$ mũ $n$ tức là nhân $n$ số $a$ lại với nhau: $a^{n} = \underbrace{a \times a \cdots \times a}_{n\text{ thừa số }a}$. Tuy nhiên, khi $n$ quá lớn hoặc chi phí cho mỗi phép nhân quá cao, phương pháp này không còn phù hợp. Lũy thừa nhị phân dựa trên **biểu diễn nhị phân** của số mũ để chia nhỏ bài toán tính lũy thừa thành các tác vụ nhỏ hơn.

???+ example "Ví dụ"
    Giả sử cần tính $3^{13}$. Nếu khai triển thành tích liên tiếp, ta cần $13-1=12$ phép nhân. Tuy nhiên, vì
    
    $$
    3^{13} = 3^{(1101)_2} = 3^8 \times 3^4 \times 3^1,
    $$
    
    nên chỉ cần tính nhanh được $3^{1},3^{2},3^{4},3^{8}$, ta có thể tính được giá trị của $3^{13}$ chỉ với $2$ phép nhân. Do đó, ta chỉ cần một phương pháp nhanh để tính dãy các lũy thừa bậc $2^k$ của $3$ nêu trên. Điều này rất dễ dàng vì mỗi phần tử trong dãy (trừ phần tử đầu tiên) đều là bình phương của phần tử đứng ngay trước nó.
    
    Từ phân tích trên, ta có quá trình tính $3^{13}$ như sau:
    
    $$
    \begin{aligned}
    3^1 &= 3, \\
    3^2 &= \left(3^1\right)^2 = 3^2 = 9, \\
    3^4 &= \left(3^2\right)^2 = 9^2 = 81, \\
    3^8 &= \left(3^4\right)^2 = 81^2 = 6561, \\
    3^{13} &= 6561 \times 81 \times 3 = 1594323.
    \end{aligned}
    $$
    
    Trong toàn bộ quá trình, chỉ thực hiện $5$ phép nhân.

Đó là ý tưởng cơ bản của lũy thừa nhanh. Về cách cài đặt cụ thể, có hai phiên bản phổ biến.

### Phiên bản lặp

Đặt biểu diễn nhị phân của $n$ là $(n_tn_{t-1}\cdots n_1n_0)_2$, tức là ta có

$$
n = n_t2^t + n_{t-1}2^{t-1} + \cdots + n_12^1 + n_02^0,
$$

trong đó $n_i\in\{0,1\}$. Khi đó, ta có

$$
\begin{aligned}
a^n & = a^{n_t2^t + n_{t-1}2^{t-1} + \cdots + n_12^1 + n_02^0}\\
& = a^{n_0 2^0} \times a^{n_1 2^1}\times \cdots \times a^{n_{t-1}2^{t-1}} \times a^{n_t2^t}.
\end{aligned}
$$

Lưu ý rằng chỉ những số hạng có $n_i=1$ mới thực sự xuất hiện trong phép tính tích.

Dựa vào biểu thức này, trước hết ta có thể tính $\Theta(\log n)$ giá trị lũy thừa bậc $2^k$ của $a$ trong thời gian $\Theta(\log n)$, sau đó mất thời gian $\Theta(\log n)$ để chọn các lũy thừa tương ứng với các bit bằng $1$ nhân vào kết quả cuối cùng. Đây chính là cách cài đặt phiên bản lặp của lũy thừa nhanh.

Mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm }\text{FastPow}(a, n): \\
\textbf{Input. }\text{Base }a\text{ and exponent }n.\\
\textbf{Output. }\text{Power }a^n.\\
\textbf{Method.}\\
\begin{array}{ll}
1 & \textit{result}\gets\mathrm{Id}\\
2 & \textbf{while }n > 0\textbf{ do}\\
3 & \qquad \textbf{if }n \bmod 2 = 1\textbf{ then}\\
4 & \qquad \qquad \textit{result} \gets \textit{result}\cdot a\\
5 & \qquad \textbf{end if}\\
6 & \qquad a \gets a \cdot a\\
7 & \qquad n \gets n / 2\\
8 & \textbf{end while}\\
9 & \textbf{return }\textit{result}
\end{array}
\end{array}
$$

Sử dụng phương pháp này để tính lũy thừa nhanh cần thực hiện $\Theta(\log n)$ phép nhân.

### Phiên bản đệ quy

Quá trình này cũng có thể được cài đặt dưới dạng đệ quy. Nhận thấy rằng khai triển nhị phân của số mũ $n$ có thể viết một cách đệ quy như sau

$$
(n_tn_{t-1}\cdots n_1n_0)_2 = 2 \times (n_tn_{t-1}\cdots n_1)_2 + n_0.
$$

Do đó, lũy thừa $a^n$ có thể được tính đệ quy theo công thức

$$
a^n = \begin{cases}
1, & n = 0,\\
(a^{\lfloor n/2\rfloor})^2, & n > 0 \text{ and }n\text{ is even},\\
(a^{\lfloor n/2\rfloor})^2\cdot a, & n > 0 \text{ and }n\text{ is odd}.\\
\end{cases}
$$

Đây là cách cài đặt phiên bản đệ quy của lũy thừa nhanh.

Mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm }\text{FastPow}(a, n): \\
\textbf{Input. }\text{Base }a\text{ and exponent }n.\\
\textbf{Output. }\text{Power }a^n.\\
\textbf{Method.}\\
\begin{array}{ll}
1 & \textbf{if }n = 0\textbf{ then}\\
2 & \qquad \textbf{return }\mathrm{Id}\\
3 & \textbf{end if}\\
4 & \textit{result} \gets \text{FastPow}(a, n / 2) \\
5 & \textbf{if }n\bmod 2 = 0\textbf{ then}\\
6 & \qquad \textbf{return }\textit{result}\cdot\textit{result}\\
7 & \textbf{else}\\
8 & \qquad \textbf{return }\textit{result}\cdot\textit{result}\cdot a\\
9 & \textbf{end if}
\end{array}
\end{array}
$$

Sử dụng phương pháp này để tính lũy thừa nhanh cần gọi đệ quy $\Theta(\log n)$ lần, và cũng cần $\Theta(\log n)$ phép nhân. Mặc dù độ phức tạp là như nhau, nhưng do bản thân đệ quy có một lượng chi phí phụ nhất định nên trong thực tế phiên bản lặp chạy nhanh hơn.

## Ứng dụng

### Lũy thừa theo modulo

???+ example "[Luogu P1226【Mẫu】Lũy thừa nhanh](https://www.luogu.com.cn/problem/P1226)"
    Cho ba số nguyên $a,b,p$, tính $a^b\bmod p$. Trong đó $p\ge 2$.

Đây là một ứng dụng rất phổ biến, ví dụ nó có thể dùng để tính nghịch đảo modulo. Vì ta biết phép lấy modulo không làm ảnh hưởng đến phép nhân, nên ta chỉ cần lấy modulo ngay trong quá trình tính toán.

Trước hết, ta có thể cài đặt trực tiếp theo phương pháp đệ quy nêu trên:

???+ note "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/binary-exponentiation/luogu-P1226-1.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/binary-exponentiation/luogu-P1226-1.py:core"
        ```

Cách cài đặt thứ hai không dùng đệ quy. Trong quá trình lặp, nó nhân dồn các lũy thừa tương ứng với các bit nhị phân bằng 1 vào đáp án. Mặc dù độ phức tạp lý thuyết của cả hai là giống nhau, nhưng cách thứ hai chạy nhanh hơn trong thực tế vì đệ quy tốn thêm chi phí phụ.

???+ note "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/binary-exponentiation/luogu-P1226-2.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/binary-exponentiation/luogu-P1226-2.py:core"
        ```

???+ warning "Lưu ý"
    -   Modulo thông thường lớn hơn $1$. Trong trường hợp rất đặc biệt khi modulo $p$ bằng $1$, cần xét riêng trường hợp $b=0$.
    -   Khi số mũ quá lớn, cần sử dụng [Định lý Euler mở rộng](./number-theory/fermat.md#định-lý-euler-mở-rộng) để hạ bậc số mũ trước khi tính.

### Tính số Fibonacci

Dựa theo công thức truy hồi của dãy Fibonacci $F_n = F_{n-1} + F_{n-2}$, ta có thể xây dựng một ma trận $2\times 2$ để biểu diễn phép biến đổi từ $F_i,F_{i+1}$ sang $F_{i+1},F_{i+2}$. Do đó, dùng lũy thừa nhanh để tính lũy thừa bậc $n$ của ma trận này có thể tính ra kết quả trong thời gian $\Theta(\log n)$. Để biết thêm chi tiết, xem [Dãy Fibonacci](./combinatorics/fibonacci.md), và xem cài đặt lũy thừa nhanh ma trận tại [Tăng tốc truy hồi bằng ma trận](../math/linear-algebra/matrix.md#tăng-tốc-truy-hồi-bằng-ma-trận).

### Hoán vị nhiều lần

???+ note "Mô tả bài toán"
    Cho một dãy có độ dài $n$ và một phép hoán vị, hãy áp dụng phép hoán vị này lên dãy $k$ lần.

Chỉ cần lấy lũy thừa bậc $k$ của phép hoán vị này rồi áp dụng lên dãy. Độ phức tạp thời gian là $O(n \log k)$. Để biết thêm chi tiết, xem [Hợp của các hoán vị](./permutation.md#phép-hợp).

???+ warning "Lưu ý"
    Dựng đồ thị cho phép hoán vị này, sau đó tính lũy thừa bậc $k$ riêng trên từng chu trình (thực chất tương đương với lấy $k$ modulo độ dài chu trình), có thể giải quyết bài toán này với độ phức tạp thời gian $O(n)$.

### Tăng tốc các phép biến đổi trên tập điểm trong hình học

???+ example "[HDU 4087 A Letter to Programmers](https://acm.hdu.edu.cn/showproblem.php?pid=4087)"
    Cho $n$ điểm $p_i$ trong không gian ba chiều, yêu cầu áp dụng $m$ thao tác lên các điểm này. Có 3 loại thao tác:
    
    1.  Tịnh tiến vị trí điểm theo một vector (Shift).
    2.  Co giãn tọa độ của điểm theo tỷ lệ (Scale).
    3.  Quay quanh một đường thẳng (Rotate).
    
    Ngoài ra còn có một thao tác đặc biệt là lặp lại một chuỗi thao tác nào đó $k$ lần (Repeat), thao tác Repeat có thể lồng nhau. Hãy xuất ra tọa độ của mỗi điểm sau khi thực hiện xong các thao tác.

Tham khảo nội dung trong [Vector và Ma trận](./linear-algebra/vector.md#vectơ-và-ma-trận), mỗi thao tác đều có thể biểu diễn bằng một ma trận biến đổi, và một chuỗi các biến đổi liên tiếp có thể biểu diễn bằng tích các ma trận. Một thao tác Repeat tương đương với việc lấy lũy thừa bậc $k$ của một ma trận. Như vậy, ta có thể tính ma trận cuối cùng của toàn bộ chuỗi biến đổi trong thời gian $O(m \log k)$. Cuối cùng áp dụng ma trận đó lên $n$ điểm, tổng độ phức tạp là $O(n + m \log k)$.

### Đếm số đường đi có độ dài cố định

???+ note "Mô tả bài toán"
    Cho một đồ thị có hướng (trọng số cạnh bằng 1), tìm số đường đi có độ dài $k$ từ $u$ đến $v$ giữa mọi cặp hai điểm $u,v$.

Ta lấy lũy thừa bậc $k$ của ma trận kề $M$ của đồ thị đó, khi đó $M_{i,j}$ chính là số đường đi độ dài $k$ từ $i$ đến $j$. Độ phức tạp của thuật toán này là $O(n^3 \log k)$. Chi tiết về thuật toán này xin xem trang [Ma trận](./linear-algebra/matrix.md#đếm-số-đường-đi-có-độ-dài-cố-định).

### Phép nhân số nguyên theo modulo

???+ note "Mô tả bài toán"
    Cho các số nguyên không âm $a,b$ và số nguyên dương $m$, tính $a\times b\bmod m$, với $a,b\le m\le 10^{18}$.

Tương tự tư tưởng của lũy thừa nhị phân, lần này ta biểu diễn một trong hai thừa số dưới dạng tổng của các lũy thừa của 2. Vì phép nhân 2 kết hợp lấy modulo có thể chuyển thành phép cộng trừ, giúp tránh tràn số nguyên. Nhờ đó bài toán có thể giải trong độ phức tạp thời gian $O(\log m)$. Công thức đệ quy như sau:

$$
a \cdot b = \begin{cases}
0 &\text{if }a = 0 \\
2 \cdot \frac{a}{2} \cdot b &\text{if }a > 0 \text{ and }a \text{ even} \\
2 \cdot \frac{a-1}{2} \cdot b + b &\text{if }a > 0 \text{ and }a \text{ odd}
\end{cases}
$$

Tuy nhiên trong thực tế sử dụng, phương pháp này làm tăng độ phức tạp tính toán dẫn đến hiệu năng thời gian không tối ưu. Khi lập trình thực tế, với modulo nằm trong phạm vi `long long`, người ta thường dùng [Phép nhân nhanh](./number-theory/mod-arithmetic.md#nhân-nhanh-fast-multiplication) để tính tích.

### Lũy thừa nhanh với số lớn

Kiến thức tiên quyết: [Nhân số nguyên lớn](./bignum.md#phép-nhân)

???+ example "[Luogu P1045 \[NOIP 2003 Sơ cấp\] Số Mersenne](https://www.luogu.com.cn/problem/P1045)"
    Cho số nguyên $P$ ($1000 < P < 3100000$), hãy tính số chữ số và $500$ chữ số cuối cùng (biểu diễn ở hệ thập phân) của $2^P−1$, nếu không đủ $500$ chữ số thì điền thêm số 0 ở các hàng cao.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/binary-exponentiation/luogu-P1045.cpp"
    ```

## Lũy thừa nhanh tiền xử lý với cơ số cố định

Khi cơ số $a$ cố định, ta có thể vận dụng [Tư tưởng chia khối](../ds/decompose.md) để tiền xử lý trong một khoảng thời gian nhất định, sau đó trả lời mỗi truy vấn lũy thừa trong thời gian $O(1)$. Thuật toán này cũng thường được gọi là lũy thừa tốc độ ánh sáng. Quy trình như sau:

1.  Chọn một số $s$, tiền xử lý giá trị của $a^0,a^1,\cdots,a^{s-1}$ và $a^0,a^s,\cdots,a^{\lfloor n/s\rfloor s}$ rồi lưu vào hai mảng;
2.  Với mỗi truy vấn $a^b$, tách $b$ thành $\lfloor b/s\rfloor s+(b\bmod s)$, khi đó $a^b=a^{\lfloor b/s\rfloor s}\cdot a^{b\bmod s}$, có thể tính ra đáp án trong $O(1)$.

Giả sử số mũ $b$ nằm trong khoảng $[0,n]$, thì kích thước khối $s$ thường được chọn là $\sqrt{n}$ hoặc một lũy thừa của $2$ gần với giá trị đó. Chọn $\sqrt{n}$ giúp đạt độ phức tạp tiền xử lý tối ưu là $O(\sqrt{n})$, còn chọn lũy thừa của $2$ cho phép dùng các phép toán bit để đơn giản hóa việc tính toán.

Đặc biệt, đối với phép tính lũy thừa theo modulo, việc cơ số $a$ giống nhau cũng ngầm yêu cầu modulo $m$ phải giống nhau. Nhờ [Định lý Euler mở rộng](./number-theory/fermat.md#định-lý-euler-mở-rộng), với modulo $m$ bất kỳ, cận trên phạm vi số mũ cần tiền xử lý là $n = 2\varphi(m)$; với modulo nguyên tố $p$, cận trên phạm vi tiền xử lý là $n = p - 1$. Trong cả hai trường hợp, độ phức tạp tiền xử lý đều là $O(\sqrt{m})$.

???+ example "Mã tham khảo"
    ```cpp
    --8<-- "docs/math/code/binary-exponentiation/pre-exp.cpp:core"
    ```

## Bài tập

-   [UVa 1230 - MODEX](http://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=3671)
-   [UVa 374 - Big Mod](http://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=310)
-   [UVa 11029 - Leading and Trailing](https://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1970)
-   [Codeforces - Parking Lot](http://codeforces.com/problemset/problem/630/I)
-   [SPOJ - The last digit](http://www.spoj.com/problems/LASTDIG/)
-   [SPOJ - Locker](http://www.spoj.com/problems/LOCKER/)
-   [SPOJ - Just add it](http://www.spoj.com/problems/ZSUM/)

**Một phần nội dung trang này được dịch từ bài viết [Бинарное возведение в степень](http://e-maxx.ru/algo/binary_pow) và bản dịch tiếng Anh [Binary Exponentiation](https://cp-algorithms.com/algebra/binary-exp.html). Trong đó, bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**
