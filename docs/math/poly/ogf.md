author: sshwy

Hàm sinh thông thường (ordinary generating function, OGF) của một dãy $a$ được định nghĩa là chuỗi lũy thừa hình thức:

$$
F(x)=\sum_{n}a_n x^n
$$

$a$ có thể là dãy hữu hạn hoặc vô hạn. Các ví dụ thường gặp (giả sử $a$ bắt đầu từ chỉ số $0$):

1.  Hàm sinh thông thường của dãy $a=\langle 1,2,3\rangle$ là $1+2x+3x^2$.
2.  Hàm sinh thông thường của dãy $a=\langle 1,1,1,\cdots\rangle$ là $\sum_{n\ge 0}x^n$.
3.  Hàm sinh của dãy $a=\langle 1,2,4,8,16,\cdots\rangle$ là $\sum_{n\ge 0}2^nx^n$.
4.  Hàm sinh của dãy $a=\langle 1,3,5,7,9,\cdots\rangle$ là $\sum_{n\ge 0}(2n+1)x^n$.

Nói cách khác, nếu dãy $a$ có công thức tổng quát, thì hệ số của hàm sinh thông thường của nó chính là công thức tổng quát đó.

## Các phép toán cơ bản

Xét hàm sinh thông thường của hai dãy $a,b$, lần lượt là $F(x),G(x)$. Khi đó ta có

$$
F(x)\pm G(x)=\sum_n (a_n\pm b_n)x^n
$$

Do đó $F(x)\pm G(x)$ là hàm sinh thông thường của dãy $\langle a_n\pm b_n\rangle$.

Xét phép nhân, tức là phép tích chập (convolution):

$$
F(x)G(x)=\sum_n x^n \sum_{i=0}^na_ib_{n-i}
$$

Do đó $F(x)G(x)$ là hàm sinh thông thường của dãy $\langle \sum_{i=0}^n a_ib_{n-i} \rangle$.

## Dạng đóng

Khi sử dụng hàm sinh, chúng ta không phải lúc nào cũng dùng chuỗi lũy thừa hình thức, mà sẽ chuyển đổi sang dạng đóng (closed form) vào thời điểm thích hợp để thuận tiện cho việc rút gọn.

Ví dụ với hàm sinh thông thường $F(x)=\sum_{n\ge 0}x^n$ của dãy $\langle 1,1,1,\cdots\rangle$, ta có thể nhận thấy

$$
F(x)x+1=F(x)
$$

Giải phương trình này ta thu được

$$
F(x)=\frac{1}{1-x}
$$

Đây chính là dạng đóng của $\sum_{n\ge 0}x^n$.

Xét hàm sinh $F(x)=\sum_{n\ge 0}p^nx^n$ của cấp số nhân $\langle 1,p,p^2,p^3,p^4,\cdots\rangle$, ta có

$$
\begin{aligned}F(x)px+1 &=F(x)\\F(x) &=\frac{1}{1-px}\end{aligned}
$$

Dạng đóng và dạng khai triển của cấp số nhân là những phép biến đổi thường xuyên được sử dụng.

???+ note "Bài tập nhỏ"
    Hãy tìm hàm sinh thông thường (dưới dạng chuỗi lũy thừa hình thức và dạng đóng) của các dãy số sau. Độ khó tăng dần.
    
    1.  $a=\langle 0,1,1,1,1,\cdots\rangle$.
    2.  $a=\langle 1,0,1,0,1,\cdots \rangle$.
    3.  $a=\langle 1,2,3,4,\cdots \rangle$.
    4.  $a_n=\binom{m}{n}$ ($m$ là hằng số, $n\ge 0$).
    5.  $a_n=\binom{m+n}{n}$ ($m$ là hằng số, $n\ge 0$).

??? note "Đáp án"
    Câu thứ nhất:
    
    $$
    F(x)=\sum_{n\ge 1}x^n=\dfrac{x}{1-x}
    $$
    
    Câu thứ hai:
    
    $$
    \begin{aligned}
    F(x)&=\sum_{n\ge 0}x^{2n}\\
    &=\sum_{n\ge 0}(x^2)^{n}\\
    &=\frac{1}{1-x^2}
    \end{aligned}
    $$
    
    Câu thứ ba (lấy đạo hàm):
    
    $$
    \begin{aligned}F(x)&=\sum_{n\ge 0}(n+1)x^n\\&=\sum_{n\ge 1}nx^{n-1}\\&=\sum_{n\ge 0}(x^n)'\\&=\left(\frac{1}{1-x}\right)'\\&=\frac{1}{(1-x)^2}\end{aligned}
    $$
    
    Câu thứ tư (định lý nhị thức):
    
    $$
    F(x)=\sum_{n\ge 0}\binom{m}{n}x^n=(1+x)^m
    $$
    
    Câu thứ năm:
    
    $$
    F(x)=\sum_{n\ge 0}\binom{m+n}{n}x^n=\frac{1}{(1-x)^{m+1}}
    $$
    
    Có thể chứng minh bằng quy nạp.
    
    Trước hết khi $m=0$, ta có $F(x)=\dfrac{1}{1-x}$.
    
    Còn khi $m>0$, ta có
    
    $$
    \begin{aligned}
    \frac{1}{(1-x)^{m+1}}
    &=\frac{1}{(1-x)^m}\frac{1}{1-x}\\
    &=\left(\sum_{n\ge 0}\binom{m+n-1}{n}x^n \right)\left(\sum_{n\ge 0}x^n \right)\\
    &=\sum_{n\ge 0} x^n\sum_{i=0}^n \binom{m+i-1}{i}\\
    &=\sum_{n\ge 0}\binom{m+n}{n}x^n
    \end{aligned}
    $$

## Hàm sinh của dãy Fibonacci

Tiếp theo, chúng ta sẽ suy diễn hàm sinh của dãy Fibonacci.

Dãy Fibonacci được định nghĩa là $a_0=0,a_1=1,a_n=a_{n-1}+a_{n-2}\;(n>1)$. Giả sử hàm sinh thông thường của nó là $F(x)$, khi đó dựa vào công thức truy hồi của nó, ta có thể lập một phương trình tương tự theo $F(x)$:

$$
F(x)=xF(x)+x^2F(x)-a_0x+a_1x+a_0
$$

Giải ra ta được

$$
F(x)=\frac{x}{1-x-x^2}
$$

Vậy câu hỏi tiếp theo là, làm thế nào để tìm dạng khai triển của nó?

### Cách khai triển thứ nhất

Ta có thể coi $x+x^2$ như một khối thống nhất, khi đó thu được

$$
\begin{aligned}
F(x) &= \dfrac{x}{1-(x+x^2)} \\
&= x\sum_{k=0}^{\infty}(x+x^2)^k \\
&= x\sum_{k=0}^{\infty}\sum_{i=0}^k\binom{k}{i}x^{k-i}(x^2)^i \\
&= \sum_{k=0}^{\infty}\sum_{i=0}^k\binom{k}{i}x^{k+i+1} \\
&= \sum_{n=1}^{\infty}\sum_{i=0}^{\lfloor(n-1)/2\rfloor}\binom{n-i-1}{i}x^n.
\end{aligned}
$$

Ở bước cuối cùng, đặt $n=k+i+1$ và đổi thứ tự lấy tổng. Từ đó, ta thu được công thức tổng quát:

$$
a_n = \sum_{i=0}^{\lfloor(n-1)/2\rfloor}\binom{n-i-1}{i}.
$$

Đây chưa phải là dạng liên quan đến tỷ lệ vàng mà chúng ta quen thuộc.

### Cách khai triển thứ hai

Xét việc giải một phương trình hệ số bất định:

$$
\frac{A}{1-ax}+\frac{B}{1-bx}= \frac{x}{1-x-x^2}
$$

Quy đồng mẫu số ta được

$$
\frac{A-Abx+B-aBx}{(1-ax)(1-bx)} = \frac{x}{1-x-x^2}
$$

Đồng nhất hệ số các số hạng tương ứng, ta được

$$
\begin{cases}
A+B=0\\
-Ab-aB=1\\
a+b=1\\
ab=-1
\end{cases}
$$

Giải ra ta được

$$
\begin{cases}
A=\frac{1}{\sqrt{5}}\\
B=-\frac{1}{\sqrt{5}}\\
a=\frac{1+\sqrt{5}}{2}\\
b=\frac{1-\sqrt{5}}{2}
\end{cases}
$$

Khi đó dựa vào công thức khai triển của cấp số nhân, ta có thể thu được công thức tổng quát của dãy Fibonacci:

$$
\frac{x}{1-x-x^2}=\sum_{n\ge 0}x^n
\frac{1}{\sqrt{5}}\left( \left(\frac{1+\sqrt{5}}{2}\right)^n-\left(\frac{1-\sqrt{5}}{2}\right)^n \right)
$$

Đây cũng được gọi là một dạng đóng khác của dãy Fibonacci ($\frac{x}{1-x-x^2}$ là một dạng đóng).

Đối với hai đa thức bất kỳ $P(x),Q(x)$, dạng khai triển của hàm sinh $\dfrac{P(x)}{Q(x)}$ đều có thể tìm được bằng phương pháp trên. Khi áp dụng thực tế, ta thường tìm nghiệm của $Q(x)$ trước, biểu diễn mẫu số dưới dạng $\prod (1-p_ix)^{d_i}$, rồi sau đó mới tìm tử số.

Khi mẫu số sau khi phân tích thành nhân tử có nghiệm bội, cứ mỗi nghiệm bội sẽ có thêm một phân thức, chẳng hạn xét công thức tổng quát cho hệ số của hàm sinh

$$
G(x)=\frac{1}{(1-x)(1-2x)^2}
$$

khi đó ta có

$$
G(x)=\frac{c_0}{1-x}+\frac{c_1}{1-2x}+\frac{c_2}{(1-2x)^2}
$$

Giải ra ta được

$$
\begin{cases}
c_0&=1\\
c_1&=-2\\
c_2&=2
\end{cases}
$$

Khi đó

$$
[x^n]G(x)=1-2^{n+1}+(n+1)\cdot 2^{n+1}
$$

## Định lý nhị thức Newton

Ta định nghĩa lại phép toán tổ hợp:

$$
\binom{r}{k}=\frac{r^{\underline{k}}}{k!}\quad(r\in\mathbf{C},k\in\mathbf{N})
$$

Chú ý phạm vi của $r$ là trường số phức. Trong trường hợp này, với $\alpha\in\mathbf{C}$, ta có

$$
(1+x)^{\alpha}=\sum_{n\ge 0}\binom{\alpha}{n}x^n
$$

Định lý nhị thức thực chất là một trường hợp đặc biệt của định lý nhị thức Newton.

## Hàm sinh của số Catalan

Tham khảo [Biến đổi đại số cho số Catalan](../combinatorics/catalan.md#chứng-minh-đại-số).

## Ứng dụng

Dưới đây là một số bài tập ví dụ để giới thiệu ứng dụng cụ thể của hàm sinh trong OI.

### Thức ăn

???+ note "[Thức ăn](https://hydro.ac/p/bzoj-P3028)"
    Chọn ra $n$ món từ rất nhiều loại thức ăn khác nhau, giới hạn của từng loại thức ăn như sau:
    
    1.  Hamburger Thừa Đức: số lượng chẵn
    2.  Coca: 0 hoặc 1 lon
    3.  Đùi gà: 0, 1 hoặc 2 cái
    4.  Nước đào: số lượng lẻ
    5.  Gà viên: số lượng là bội của 4
    6.  Bánh bao: 0, 1, 2 hoặc 3 cái
    7.  Thịt xào khoai tây thái lát: không quá một phần.
    8.  Bánh mì: số lượng là bội của 3
    
    Mỗi loại thức ăn đều tính theo đơn vị "cái/phần", chỉ cần tổng số lượng cộng lại bằng $n$ thì được tính là một cách chọn. Với $n$ cho trước, bạn cần tính số cách chọn, lấy phần dư theo modulo $10007$.

Đây là một bài toán hàm sinh kinh điển. Đối với một loại thức ăn, ta có thể đặt $a_n$ biểu thị số cách chọn $n$ phần thức ăn loại đó và tìm hàm sinh của nó. Khi đó hàm sinh của số cách chọn tổng cộng $n$ phần từ hai loại thức ăn chính là tích chập của hai hàm sinh của chúng. Hàm sinh của số cách chọn tổng cộng $n$ phần từ nhiều loại thức ăn cũng là tích chập các hàm sinh của chúng.

Sau khi biết số cách chọn có thể biểu diễn bằng tích chập, ta có thể xây dựng hàm sinh (chỉ số tương ứng với chỉ số của thức ăn trong đề bài):

1.  $\displaystyle\sum_{n\ge 0}x^{2n}=\dfrac{1}{1-x^2}$.
2.  $1+x$.
3.  $1+x+x^2=\dfrac{1-x^3}{1-x}$.
4.  $\dfrac{x}{1-x^2}$.
5.  $\displaystyle \sum_{n\ge 0}x^{4n}=\dfrac{1}{1-x^4}$.
6.  $1+x+x^2+x^3=\dfrac{1-x^4}{1-x}$.
7.  $1+x$.
8.  $\dfrac{1}{1-x^3}$.

Nhân tất cả lại với nhau, ta thu được hàm sinh của đáp án:

$$
F(x)=\frac{(1+x)(1-x^3)x(1-x^4)(1+x)}{(1-x^2)(1-x)(1-x^2)(1-x^4)(1-x)(1-x^3)}
=\frac{x}{(1-x)^4}
$$

Sau đó chuyển nó sang dạng khai triển (sử dụng bài tập thứ năm trong phần bài tập dạng đóng):

$$
F(x)=\sum_{n\ge 1}\binom{n+2}{n-1}x^n
$$

Do đó đáp án chính là $\dbinom{n+2}{n-1}=\dbinom{n+2}{3}$.

### Sweet

???+ note "[「CEOI2004」Sweet](https://hydro.ac/p/bzoj-P3027)"
    Có $n$ đống kẹo. Loại kẹo ở các đống khác nhau là khác nhau (tức là các viên kẹo trong cùng một đống thì cùng loại, còn các viên kẹo ở các đống khác nhau thì khác loại). Đống thứ $i$ có $m_i$ viên kẹo. Hiện tại cần ăn ít nhất $a$ viên kẹo, nhưng không vượt quá $b$ viên. Hỏi có bao nhiêu cách ăn.
    
    Hai cách ăn được coi là khác nhau khi và chỉ khi tổng số kẹo ăn là khác nhau, hoặc có một loại kẹo nào đó mà số lượng viên được ăn ở hai cách là khác nhau.
    
    $n\le 10,0\le a\le b\le 10^7,m_i\le 10^6$.

Hàm sinh của số cách ăn $j$ viên kẹo ở đống thứ $i$ (hiển nhiên bằng 1) là

$$
F_i(x)=\sum_{j=0}^{m_i}x^j=\frac{1-x^{m_i+1}}{1-x}
$$

Do đó hàm sinh của số cách ăn tổng cộng $i$ viên kẹo chính là

$$
G(x)=\prod_{i=1}^n F_i(x)=(1-x)^{-n}\prod_{i=1}^n(1-x^{m_i+1})
$$

Hiện tại giá trị ta cần tìm là $\sum_{i=a}^b[x^i]G(x)$.

Do $n\le 10$, ta có thể duyệt vét cạn để khai triển $\prod_{i=1}^n(1-x^{m_i+1})$ (tối đa chỉ có $2^n$ số hạng).

Sau đó áp dụng định lý nhị thức Newton cho $(1-x)^{-n}$:

$$
\begin{aligned}
(1-x)^{-n}
&=\sum_{i\ge 0}\binom{-n}{i}(-x)^i\\
&=\sum_{i\ge 0}\binom{n-1+i}{i}x^i
\end{aligned}
$$

Ta duyệt qua hệ số của số hạng $x^k$ trong $\prod_{i=1}^n(1-x^{m_i+1})$, giả sử là $c_k$. Khi đó sau khi nhân với $(1-x)^{-n}$, đóng góp của nó vào đáp án là

$$
c_k\sum_{i=a-k}^{b-k}\binom{n-1+i}{i}=c_k\left(
\binom{n+b-k}{b-k}-
\binom{n+a-k-1}{a-k-1}
\right)
$$

Như vậy có thể tìm ra đáp án trong thời gian $O(b)$.

Độ phức tạp thời gian $O(2^n+b)$.
