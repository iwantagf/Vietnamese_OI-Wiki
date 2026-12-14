author: 383494, CCXXXI, chunibyo-wly, Enter-tainer, Great-designer, megakite, Menci, shawlleyw, shuzhouliu, StudyingFather, Tiphereth-A, untitledunrevised, c-forrest, Resorie

## Giới thiệu

Liên phân số có thể biểu diễn một số thực dưới dạng giới hạn của một dãy số hữu tỷ hội tụ. Các số hữu tỷ trong dãy này dễ tính toán và cung cấp phép xấp xỉ tốt nhất cho số thực đó, nên liên phân số thường được sử dụng trong lập trình thi đấu. Ngoài ra, liên phân số còn liên hệ mật thiết với thuật toán Euclid, do đó có thể ứng dụng vào hàng loạt bài toán lý thuyết số.

???+ info "Về cài đặt các thuật toán liên quan đến liên phân số"
    Bài viết này cung cấp một loạt cài đặt thuật toán cho liên phân số, trong đó một số thuật toán có thể không đảm bảo các số nguyên xuất hiện trong quá trình tính toán trung gian đều nằm trong phạm vi của biến kiểu nguyên 32-bit hoặc 64-bit. Đối với trường hợp này, vui lòng tham khảo cài đặt Python tương ứng, hoặc thay thế biến kiểu nguyên trong cài đặt C++ bằng [lớp số nguyên lớn](../bignum.md). Để làm nổi bật trọng tâm, một số đoạn mã trong quá trình trình bày có thể gọi lại các hàm đã được cài đặt ở phần trước mà không lặp lại phần cài đặt.

## Liên phân số

Bản thân **liên phân số** (continued fraction) chỉ là một ký hiệu hình thức.

???+ abstract "Liên phân số hữu hạn"
    Với dãy số $\{a_k\}_{k=0}^n$, liên phân số $[a_0,a_1,\ldots,a_n]$ biểu thị khai triển
    
    $$
    x = a_0+\dfrac{1}{a_1+\dfrac{1}{a_2+\dfrac{1}{\cdots+\dfrac{1}{a_n}}}}.
    $$
    
    Liên phân số có nghĩa khi và chỉ khi khai triển tương ứng có nghĩa. Các $a_k$ này được gọi là các **hạng tử** (term) hoặc **hệ số** (coefficient) của liên phân số.

???+ info "Ký hiệu"
    Liên phân số tổng quát hơn cho phép tử số trong khai triển không nhất thiết luôn bằng $1$, và ký hiệu liên phân số tương ứng cũng cần thay đổi, điều này nằm ngoài phạm vi của bài viết. Ngoài ra, một số tài liệu viết dấu phẩy đầu tiên «$,$» thành dấu chấm phẩy «$;$», điều này không có sự khác biệt về mặt ý nghĩa so với ký hiệu trong bài viết này.

Tất nhiên, liên phân số cũng có thể mở rộng cho trường hợp dãy vô hạn.

???+ abstract "Liên phân số vô hạn"
    Với dãy số vô hạn $\{a_k\}_{k=0}^\infty$, liên phân số $[a_0,a_1,\ldots]$ biểu thị giới hạn
    
    $$
    x = \lim_{k\rightarrow\infty} x_k = \lim_{k\rightarrow\infty} [a_0,a_1,\ldots,a_k].
    $$
    
    Liên phân số có nghĩa khi và chỉ khi giới hạn tương ứng có nghĩa. Trong đó, $x_k=[a_0,a_1,\ldots,a_k]$ được gọi là **giản phân** (convergent) hay **phân số hội tụ** thứ $k$ của $x$, còn $r_k=[a_k,a_{k+1},\ldots]$ được gọi là **phần dư** hoặc **thương đầy đủ** (complete quotient) thứ $k$ của $x$. Tương ứng, hạng tử $a_k$ đôi khi cũng được gọi là **thương riêng** (partial quotient) thứ $k$.

### Liên phân số đơn giản

Trong lý thuyết số, người ta chủ yếu xét trường hợp các hạng tử của liên phân số đều là số nguyên.

???+ abstract "Liên phân số đơn giản"
    Với liên phân số $[a_0,a_1,\ldots]$, nếu $a_0$ là số nguyên và $a_1,a_2,\ldots$ đều là các số nguyên dương, thì nó được gọi là **liên phân số đơn giản** (simple continued fraction), hay gọi tắt là **liên phân số**. Nếu dãy $\{a_i\}$ hữu hạn, nó được gọi là **liên phân số (đơn giản) hữu hạn**; ngược lại gọi là **liên phân số (đơn giản) vô hạn**. Hơn nữa, $a_0$ được gọi là **phần nguyên** (integer part) của nó.

Trừ khi có giải thích đặc biệt, liên phân số được nhắc đến trong bài viết này đều chỉ liên phân số đơn giản. Có thể chứng minh rằng liên phân số đơn giản vô hạn chắc chắn hội tụ, và phần dư của liên phân số đơn giản cũng nhất định dương.

Liên phân số có các tính chất cơ bản sau:

???+ note "Tính chất"
    Giả sử số thực $x=[a_0,a_1,a_2,\ldots]$. Khi đó, các tính chất sau đúng:
    
    1.  Với mọi $k\in\mathbf Z$, ta có $x+k=[a_0+k,a_1,a_2,\ldots]$;
    2.  Với số thực $x>1$, ta có $a_0>0$, và nghịch đảo của nó là $x^{-1}=[0,a_0,a_1,a_2,\ldots]$.

Liên phân số hữu hạn tương ứng với số hữu tỷ. Mỗi số hữu tỷ có đúng hai cách biểu diễn thành liên phân số, với độ dài tất yếu một lẻ một chẵn. Điểm khác biệt duy nhất giữa hai cách này nằm ở việc hạng tử cuối cùng có bằng $1$ hay không, tức là

$$
x = [a_0,a_1,\ldots,a_n] = [a_0,a_1,\ldots,a_n-1,1].
$$

Hai liên phân số này được gọi là **biểu diễn liên phân số** (continued fraction representation) của số hữu tỷ $x$. Trong đó, dạng có hạng tử cuối khác $1$ gọi là biểu diễn chuẩn, dạng có hạng tử cuối bằng $1$ gọi là biểu diễn không chuẩn.[^one-representation]

??? example "Ví dụ"
    Biểu diễn liên phân số của số hữu tỷ $x=\dfrac{5}{3}$ là
    
    $$
    \begin{aligned}
    x = [1,1,1,1] &= 1+\dfrac{1}{1+\dfrac{1}{1+\dfrac{1}{1}}},\\
    x = [1,1,2] &= 1+\dfrac{1}{1+\dfrac{1}{2}}.
    \end{aligned}
    $$

Liên phân số vô hạn tương ứng với số vô tỷ. Hơn nữa, mỗi số vô tỷ đều có thể biểu diễn duy nhất dưới dạng liên phân số, gọi là biểu diễn liên phân số của số vô tỷ đó.

### Cách tìm biểu diễn liên phân số

Để tìm biểu diễn liên phân số của một số thực $x$, chỉ cần nhận thấy rằng nếu phần dư $r_k$ của nó không phải là số nguyên, thì nhất định thỏa mãn

$$
r_k = [a_k,a_{k+1},\ldots] = [a_k,r_{k+1}] = a_k + \dfrac{1}{r_{k+1}}.
$$

Hơn nữa, $r_{k+1}>1$. Do đó, ta có thể bắt đầu từ $r_0=x$ và tính đệ quy

$$
a_k = \lfloor r_k\rfloor,\ r_{k+1} = \dfrac{1}{r_k-a_k}.
$$

Dãy $\{a_k\}$ sinh ra bởi quá trình này luôn được xác định duy nhất, trừ khi một phần dư $r_k$ nào đó trở thành số nguyên. Nếu xuất hiện $r_k$ là số nguyên, điều đó chứng tỏ quá trình nên dừng lại, và có thể chọn xuất ra biểu diễn chuẩn hoặc biểu diễn không chuẩn tương ứng.

Trong lập trình thi đấu, trường hợp thường gặp là số hữu tỷ $x=\dfrac{p}{q}$. Lúc này, mỗi phần dư $r_k$ đều là số hữu tỷ $\dfrac{p_k}{q_k}$, và với $k>0$, vì $r_k>1$ nên luôn có $p_k>q_k$. Tính cụ thể hệ thức truy hồi trên, ta có thể thấy

$$
a_k = \left\lfloor\frac{p_k}{q_k}\right\rfloor,\ r_{k+1} = \dfrac{1}{r_k-a_k} = \dfrac{q_k}{p_k-a_kq_k} = \dfrac{q_k}{p_k\bmod q_k}.
$$

Quá trình tính toán lúc này thực chất là thực hiện [thuật toán Euclid](./gcd.md#thuật-toán-euclid) trên $p$ và $q$. Điều này cũng cho thấy, với số hữu tỷ $x=\dfrac{p}{q}$, độ dài biểu diễn liên phân số là $O(\log\min\{p, q\})$. Độ phức tạp để tính liên phân số của số hữu tỷ $\dfrac{p}{q}$ cũng là $O(\log\min\{p, q\})$.

???+ example "Cài đặt tham khảo"
    Cho tử số $p$ và mẫu số $q$ của phân số, xuất ra dãy hệ số $[a_0,a_1,\ldots,a_n]$ của liên phân số.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/diophantine.cpp:fraction"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/diophantine.py:fraction"
        ```

## Giản phân

Trong phần định nghĩa liên phân số đã giới thiệu khái niệm giản phân. Giản phân của một số thực chính là giản phân của biểu diễn liên phân số của nó: trong biểu diễn liên phân số của số thực $x$, chỉ giữ lại $k$ hạng tử đầu tiên, liên phân số $x_k$ thu được gọi là giản phân thứ $k$ của số thực $x$. Các giản phân $x_k$ của số thực $x$ đều là số hữu tỷ, và dãy $\{x_k\}$ hội tụ về số thực $x$.

??? example "Ví dụ: Giản phân của tỷ lệ vàng"
    Các giản phân đầu tiên của liên phân số $x=[1,1,1,1,\ldots]$ lần lượt là
    
    $$
    \begin{aligned}
    x_0 &= [1]=1,\\
    x_1 &= [1,1]=2,\\
    x_2 &= [1,1,1]=\dfrac{3}{2},\\
    x_3 &= [1,1,1,1]=\dfrac{5}{3},\\
    x_4 &= [1,1,1,1,1]=\dfrac{8}{5}.
    \end{aligned}
    $$
    
    Có thể chứng minh bằng quy nạp rằng
    
    $$
    x_k = \frac{F_{k+2}}{F_{k+1}},
    $$
    
    trong đó $\{F_k\}$ là [dãy Fibonacci](../combinatorics/fibonacci.md). Theo công thức số hạng tổng quát của nó, ta có
    
    $$
    x_k = \frac{\phi^{k+2}-(-\phi)^{-(k+2)}}{\phi^{k+1}-(-\phi)^{-(k+1)}},
    $$
    
    với $\phi=\dfrac{1+\sqrt{5}}{2}$ là tỷ lệ vàng. Khi $k$ tiến ra vô cùng, ta có
    
    $$
    x=\lim_{k\rightarrow\infty}x_k=\phi.
    $$
    
    Do đó, liên phân số $x=[1,1,1,1,\ldots]$ biểu diễn tỷ lệ vàng $\phi$.

Các giản phân này tiến gần tới số thực tương ứng, nên có thể dùng để xấp xỉ số thực đó. Vì vậy, cần thiết phải hiểu rõ các tính chất của giản phân.

### Quan hệ truy hồi

Trước hết, cần giải quyết vấn đề tính toán các giản phân này. Mặc dù giản phân luôn là việc thêm một hạng tử vào phía sau liên phân số, nhưng không cần phải tính lại giá trị của nó từ đầu mỗi lần. Thực tế, giản phân có quan hệ truy hồi sau:

???+ note "Công thức truy hồi"
    Với liên phân số $x=[a_0,a_1,a_2,\ldots]$, giả sử giản phân thứ $k$ của nó là $x_k=[a_0,a_1,\ldots,a_k]$ có thể viết duy nhất dưới dạng phân số tối giản $\dfrac{p_k}{q_k}$. Khi đó, ta có
    
    $$
    \begin{aligned}
    p_k &= a_kp_{k-1}+p_{k-2},\\
    q_k &= a_kq_{k-1}+q_{k-2}.
    \end{aligned}
    $$
    
    Điểm khởi đầu của truy hồi là các phân số (hình thức)
    
    $$
    x_{-1}=\frac{p_{-1}}{q_{-1}}=\frac{1}{0},\ x_{-2}=\frac{p_{-2}}{q_{-2}}=\frac{0}{1}.
    $$

??? note "Chứng minh"
    Mỗi giản phân đều là một liên phân số hữu hạn. Trước đó đã đề cập rằng việc tìm liên phân số hữu hạn thực chất tương đương với thực hiện thuật toán Euclid. Tuy nhiên, thuật toán Euclid thực tế thu được một hậu tố của liên phân số, trong khi giản phân lại cần một tiền tố của liên phân số. Để thu được tiền tố này, cần khảo sát sự thay đổi của liên phân số mỗi khi thêm một bước. Để làm điều đó, có thể dùng phép nhân ma trận để biểu diễn một bước của quá trình chia lấy dư, tức là
    
    $$
    M(a)=\begin{pmatrix} a & 1 \\ 1 & 0 \end{pmatrix},\qquad
    M(a)\begin{pmatrix} u\\ v \end{pmatrix}=\begin{pmatrix} au+v\\u \end{pmatrix},\qquad
    \frac{au+v}{u}=a+\frac{1}{u/v}.
    $$
    
    Vector $(a_k,1)^{\mathrm{T}}$ biểu diễn liên phân số hữu hạn $[a_k]$; lần lượt nhân ma trận vào bên trái tương đương với việc lần lượt bổ sung các hệ số của liên phân số ở bên trái. Quá trình bổ sung liên phân số này thành giản phân $x_k=\dfrac{p_k}{q_k}=[a_0,a_1,\ldots,a_k]$ cho ta đẳng thức sau:
    
    $$
    M(a_0)M(a_1)M(a_2)\cdots M(a_{k-1})\begin{pmatrix}a_k\\1\end{pmatrix}=\begin{pmatrix}p_k\\q_k\end{pmatrix}.
    $$
    
    Từ $\det(M(a_0)M(a_1)\cdots M(a_{k-1}))=(-1)^{k}$, phép biến đổi ma trận này biến vector nguyên thủy $(a_k,1)^{\mathrm{T}}$ thành $(p_k,q_k)^{\mathrm{T}}$, do đó $p_k$ và $q_k$ tất yếu nguyên tố cùng nhau. Cột thứ hai của $M(a_k)$ là $(1,0)^{\mathrm{T}}$, và $M(a_{k-1})(1,0)^{\mathrm{T}}=(a_{k-1},1)^{\mathrm{T}}$, tích của cột này có thể thế truy hồi vào để thu được. Bổ sung cột này, ta thu được
    
    $$
    M(a_0)M(a_1)M(a_2)\cdots M(a_k)=\begin{pmatrix}p_k & p_{k-1}\\q_k & q_{k-1}\end{pmatrix}.
    $$
    
    Bây giờ chỉ cần thay tích của $k$ hạng tử đầu tiên của phép nhân ma trận vào, ta dễ dàng thu được công thức truy hồi của giản phân:
    
    $$
    \begin{aligned}
    \begin{pmatrix}p_{k-1} & p_{k-2}\\q_{k-1} & q_{k-2}\end{pmatrix}M(a_k)
    &=\begin{pmatrix}p_k & p_{k-1}\\q_k & q_{k-1}\end{pmatrix}\\
    \Rightarrow\quad p_k&=a_k p_{k-1}+p_{k-2},\qquad q_k=a_k q_{k-1}+q_{k-2}.
    \end{aligned}
    $$

???+ info "Ký hiệu"
    Trong bài viết này, khi ký hiệu giản phân $x_k$ là $\dfrac{p_k}{q_k}$, luôn mặc định tử số $p_k$ và mẫu số $q_k$ được cho bởi quan hệ truy hồi trên. Chứng minh ở trên chỉ ra rằng cách này luôn thu được biểu diễn tối giản của giản phân.

Công thức truy hồi này cho thấy

$$
x_k=\dfrac{a_kp_{k-1}+p_{k-2}}{a_kq_{k-1}+q_{k-2}}
$$

nằm giữa $x_{k-1}$ và $x_{k-2}$.

Sử dụng quan hệ truy hồi thu được trong mục này, ta có thuật toán tính giản phân như sau:

???+ example "Cài đặt tham khảo"
    Cho các hệ số $a_0,a_1,\ldots,a_n$ của liên phân số, tìm dãy tử số và mẫu số $(p_0,q_0),(p_1,q_1),\ldots,(p_n,q_n)$ của các giản phân.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/diophantine.cpp:convergents"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/diophantine.py:convergents"
        ```

### Continuant

**Continuant** (liên hạng thức) bắt nguồn từ các đại lượng trung gian trong quan hệ truy hồi của giản phân.[^continuant]

???+ abstract "Continuant"
    Với một dãy hữu hạn bất kỳ, định nghĩa đệ quy continuant như sau:
    
    -   $K(\varnothing)=1,\, K(a)=a$;
    -   Với $n\ge 1$, $K(a_0,\ldots,a_n)=a_n K(a_0,\ldots,a_{n-1})+K(a_0,\ldots,a_{n-2})$.

Theo công thức truy hồi của giản phân, dễ thấy rằng với $x=[a_0,a_1,a_2,\ldots]$, giản phân $\dfrac{p_k}{q_k}=[a_0,a_1,\ldots,a_k]$ của nó có thể biểu diễn dưới dạng continuant:

$$
p_k=K(a_0,a_1,\ldots,a_k),\quad q_k=K(a_1,\ldots,a_k).
$$

Nói cách khác, continuant có thể dùng để biểu diễn liên phân số hữu hạn:

$$
\frac{K(a_0,a_1,\ldots,a_k)}{K(a_1,\ldots,a_k)}=[a_0,a_1,\ldots,a_k].
$$

Biểu diễn ma trận trước đó cũng dễ dàng viết lại bằng continuant. Khi $k\ge 1$, ta có

$$
M(a_0)\cdots M(a_k)=
\begin{pmatrix}
K(a_0,\ldots,a_k)&K(a_0,\ldots,a_{k-1})\\
K(a_1,\ldots,a_k)&K(a_1,\ldots,a_{k-1})
\end{pmatrix}.
$$

Tính chất quan trọng nhất của continuant là tính đối xứng của nó.

???+ note "Tính đối xứng của continuant"
    Với mọi dãy hữu hạn $(a_0,\ldots,a_n)$, ta có
    
    $$
    K(a_0,\ldots,a_n)=K(a_n,\ldots,a_0).
    $$

??? note "Chứng minh"
    Do mọi ma trận $M(a)$ đều là ma trận đối xứng, chuyển vị tích của chúng, ta thu được
    
    $$
    (M(a_0)\cdots M(a_n))^{\mathrm{T}}=M(a_n)^{\mathrm{T}}\cdots M(a_0)^{\mathrm{T}}=M(a_n)\cdots M(a_0).
    $$
    
    So sánh phần tử góc trên bên trái của hai ma trận tích, lập tức có điều phải chứng minh.

Từ tính đối xứng, quan hệ truy hồi của continuant cũng có thể viết theo chiều ngược lại:

$$
K(a_0,\ldots,a_n)=a_0 K(a_1,\ldots,a_n)+K(a_2,\ldots,a_n).
$$

??? info "Biểu diễn định thức của continuant"
    Continuant có thể viết dưới dạng định thức:
    
    $$
    K(a_0,\ldots,a_k)=\det
    \begin{pmatrix}
    a_0 & 1 & 0 & \cdots & 0 \\
    -1 & a_1 & 1 & \ddots & \vdots \\
    0 & -1 & a_2 & \ddots & 0 \\
    \vdots & \ddots & \ddots & \ddots & 1 \\
    0 & \cdots & 0 & -1 & a_k
    \end{pmatrix}.
    $$
    
    Đây là định thức của một [ma trận ba đường chéo](https://en.wikipedia.org/wiki/Tridiagonal_matrix); khai triển từ góc trên bên trái sẽ thu được công thức truy hồi ngược. Ngược lại, khai triển từ góc dưới bên phải sẽ thu được quan hệ truy hồi trong định nghĩa.

Một tính chất thú vị khác của continuant là tính chất ghép nối.

???+ note "Ghép nối continuant"
    Với hai dãy khác rỗng $(a_1,\ldots,a_m)$ và $(b_1,\ldots,b_n)$, ta có
    
    $$
    K(a_1,\ldots,a_m,b_1,\ldots,b_n)=K(a_1,\ldots,a_m)K(b_1,\ldots,b_n)+K(a_1,\ldots,a_{m-1})K(b_2,\ldots,b_n).
    $$

??? note "Chứng minh"
    Chỉ cần dùng tính kết hợp để tách tích ma trận thành hai đoạn. Đặt
    
    $$
    P=M(a_1)\cdots M(a_m),\quad Q=M(b_1)\cdots M(b_n),
    $$
    
    khi đó ta có
    
    $$
    (PQ)_{1,1}=P_{1,1}Q_{1,1}+P_{1,2}Q_{2,1}.
    $$
    
    Điều này khớp chính xác với đẳng thức của tính chất ghép nối.

Tính chất này có thể dùng để khảo sát các đại lượng trung gian của thuật toán Euclid. Ví dụ, Heilbronn từng dùng nó để ước lượng số bước trung bình của thuật toán Euclid[^heilbronn]. Dưới đây là một bài tập ví dụ trong kỳ thi sử dụng tính chất này để xử lý bài toán tính tổng liên quan.

???+ example "[Luogu P17229 \[Math×Girl²\] 英雄变奏曲](https://www.luogu.com.cn/problem/P17229)"
    Cho một số nguyên dương $N$, cùng giá trị tại điểm của hai hàm số nguyên $g,h:\{1,2,\ldots,N\}\to\mathbf{Z}$.
    
    Với các số nguyên $x,y$ thỏa mãn $1\le y<x\le N$, đặt $z=x\bmod y$, và định nghĩa đệ quy
    
    $$
    f(x,y)=
    \begin{cases}
    0, & z=0,\\
    g\!\left(\left\lfloor\dfrac{x}{y}\right\rfloor\right)
    h\!\left(\left\lfloor\dfrac{y}{z}\right\rfloor\right)
    +f(y,z), & z>0.
    \end{cases}
    $$
    
    Tính
    
    $$
    S(N)=
    \sum_{\substack{1\le b<a\le N\\\gcd(a,b)=1}}f(a,b).
    $$

??? note "Ý tưởng"
    Định nghĩa của $f(x,y)$ trong đề bài tương ứng với quá trình của thuật toán Euclid. Biểu diễn thuật toán Euclid bằng liên phân số, giả sử $\dfrac{x}{y}=[a_0,a_1,\ldots,a_k]$ là biểu diễn chuẩn của liên phân số hữu hạn, khi đó ta có
    
    $$
    f(x,y)=\sum_{i=0}^{k-1}g(a_i)h(a_{i+1}).
    $$
    
    Sử dụng tính chất ghép nối của continuant, cắt continuant tại vị trí $a_i$, ta có
    
    $$
    K(a_0,a_1,\ldots,a_k)=K(a_0,\ldots,a_i)K(a_{i+1},\ldots,a_k)+K(a_0,\ldots,a_{i-1})K(a_{i+2},\ldots,a_k).
    $$
    
    Đặt
    
    $$
    \begin{aligned}
    X&=K(a_0,\ldots,a_i),\quad Y=K(a_0,\ldots,a_{i-1}),\\
    Z&=K(a_{i+1},\ldots,a_k),\quad W=K(a_{i+2},\ldots,a_k).
    \end{aligned}
    $$
    
    Từ tính chất biểu diễn liên phân số hữu hạn của continuant, ta thu được
    
    $$
    \frac{X}{Y}=[a_i,a_{i-1},\ldots,a_0],\quad \frac{Z}{W}=[a_{i+1},a_{i+2},\ldots,a_k].
    $$
    
    Các điều kiện cần thỏa mãn là $\gcd(X,Y)=\gcd(Z,W)=1$, $1\le Y\le X$, $1\le W\le Z$, $XZ+YW=x\le N$. Thoạt nhìn ta như đã tạo ra một song ánh giữa $(x,y,i)$ và $(X,Y,Z,W)$. Tuy nhiên lưu ý rằng ở đây do $a_0$ có thể bằng $1$, liên phân số tương ứng với $\dfrac{X}{Y}$ có thể là biểu diễn không chuẩn; trong khi liên phân số tương ứng với $\dfrac{Z}{W}$ chắc chắn là biểu diễn chuẩn (từ đó cũng không thể có $Z=W=1$).
    
    Bây giờ tính đóng góp của bộ bốn $(X,Y,Z,W)$ vào tổng ban đầu sau phép biến đổi này. Lấy phần nguyên của phân số sẽ thu được hạng tử đầu tiên của liên phân số, nhờ đó ta có được đối số của hàm. Tiếp theo xét từng trường hợp của $(X,Y)$:
    
    1.  $Y>1$: cả biểu diễn chuẩn và không chuẩn của $\dfrac{X}{Y}$ đều tương ứng với một bộ $(x,y,i)$, đóng góp là $2g\left(\left\lfloor\dfrac{X}{Y}\right\rfloor\right)h\left(\left\lfloor\dfrac{Z}{W}\right\rfloor\right)$;
    2.  $Y=1,X\ge2$: $\dfrac{X}{Y}=X$, tương ứng với $[X]$ và $[X-1,1]$, lưu ý đóng góp của cái sau khác nhau, tổng đóng góp là $(g(X)+g(X-1))h\left(\left\lfloor\dfrac{Z}{W}\right\rfloor\right)$;
    3.  $X=Y=1$: đóng góp là $g(1)h\left(\left\lfloor\dfrac{Z}{W}\right\rfloor\right)$.
    
    Nhờ đó, ta biến tổng $S(N)$ rất khó xử lý thành tổng sau đây theo $X,Y,Z,W$ (định nghĩa bổ sung $g(0)=2g(1)$):
    
    $$
    \begin{aligned}
    S(N)={}&2\sum_{\substack{XZ+YW\le N\\X>Y\ge 1,\, Z>W\ge 1\\ \gcd(X,Y)=\gcd(Z,W)=1}}g(\lfloor X/Y\rfloor)h(\lfloor Z/W\rfloor) \\
    &+\sum_{\substack{XZ+W\le N\\X\ge 1,\, Z>W\ge 1\\\gcd(Z,W)=1}}(g(X-1)-g(X))h(\lfloor Z/W\rfloor).
    \end{aligned}
    $$
    
    Tổng này tương đối dễ xử lý hơn bằng các công cụ thông thường, ở đây không đi sâu thêm.

Như hệ quả của quan hệ truy hồi của giản phân và tính chất của continuant, ta có định lý đảo ngược và định lý nghịch đảo sau:

???+ note "Định lý đảo ngược"
    Giả sử giản phân thứ $k$ của số thực $x=[a_0,a_1,a_2,\ldots]>0$ là $\dfrac{p_k}{q_k}$, khi đó tỷ số giữa hai tử số và hai mẫu số của hai giản phân liên tiếp lần lượt là
    
    $$
    \begin{aligned}
    \frac{p_k}{p_{k-1}}&=[a_k,a_{k-1},\ldots,a_1,a_0],\\
    \frac{q_k}{q_{k-1}}&=[a_k,a_{k-1},\ldots,a_1].
    \end{aligned}
    $$
    
    Nếu $a_0=0$ và $k\ge 2$, thì liên phân số thứ nhất cần được hiểu là cắt cụt tại hạng tử áp chót, tức là $[a_k,a_{k-1},\ldots,a_2]$.

??? note "Chứng minh"
    Theo biểu diễn bằng continuant, ta có
    
    $$
    \frac{q_k}{q_{k-1}}=\frac{K(a_1,\ldots,a_{k-1},a_k)}{K(a_1,\ldots,a_{k-1})}=\frac{K(a_k,a_{k-1},\ldots,a_1)}{K(a_{k-1},\ldots,a_1)}=[a_k,a_{k-1},\ldots,a_1].
    $$
    
    Nếu $a_0\neq 0$, thì
    
    $$
    \frac{p_k}{p_{k-1}}=\frac{K(a_0,\ldots,a_{k-1},a_k)}{K(a_0,\ldots,a_{k-1})}=\frac{K(a_k,a_{k-1},\ldots,a_0)}{K(a_{k-1},\ldots,a_0)}=[a_k,a_{k-1},\ldots,a_0].
    $$
    
    Nếu $a_0=0$, theo quan hệ truy hồi của continuant ta có $K(0,a_1,a_2,\ldots,a_k)=K(a_2,\ldots,a_k)$, do đó
    
    $$
    \frac{p_k}{p_{k-1}}=\frac{K(a_2,\ldots,a_{k-1},a_k)}{K(a_2,\ldots,a_{k-1})}=\frac{K(a_k,a_{k-1},\ldots,a_2)}{K(a_{k-1},\ldots,a_2)}=[a_k,a_{k-1},\ldots,a_2].
    $$

???+ note "Định lý nghịch đảo"
    Nghịch đảo của các giản phân của số thực $x>0$ là các giản phân của $x^{-1}$.

??? note "Chứng minh"
    Không mất tính tổng quát, giả sử $x>1$ và có biểu diễn liên phân số $[a_0,a_1,a_2,\ldots]$, khi đó biểu diễn liên phân số của $x^{-1}$ là $[0,a_0,a_1,a_2,\ldots]$. Các giản phân của chúng có thể tìm từ quan hệ truy hồi. Hơn nữa, với $x$, ta có điều kiện ban đầu $x_{-2}=\dfrac{0}{1}$ và $x_{-1}=\dfrac{1}{0}$; với $y=x^{-1}$, ta có điều kiện ban đầu $y_{-1}=\dfrac{1}{0}$ và $y_{0}=\dfrac{0}{1}$. Do đó, ta có $x_{-2}=(y_{-1})^{-1}$ và $x_{-1}=(y_0)^{-1}$. Theo quan hệ truy hồi, ta suy ra $x_k=y_{k+1}^{-1}$. Điều này chứng tỏ nghịch đảo của giản phân của $x$ chính là giản phân của $y=x^{-1}$. Với trường hợp $0<x\le 1$, cũng có thể biện luận tương tự.

### Đánh giá sai số

Sử dụng công thức truy hồi của giản phân, ta có thể ước lượng sai số phát sinh khi dùng giản phân để xấp xỉ số thực.

Trước hết, có thể tính hiệu giữa hai giản phân liên tiếp:

???+ note "Sai phân của giản phân"
    Giả sử $x_k=\dfrac{p_k}{q_k}$ là giản phân thứ $k$ của số thực $x$. Khi đó, ta có
    
    $$
    p_{k+1}q_k - p_kq_{k+1} = (-1)^k.
    $$
    
    Do đó, sai phân của hai giản phân liên tiếp là
    
    $$
    x_{k+1} - x_k = \dfrac{(-1)^k}{q_{k+1}q_k}.
    $$

??? note "Chứng minh"
    Theo quan hệ truy hồi, ta có
    
    $$
    \begin{aligned}
    \det\begin{pmatrix}
    p_{k+1} & p_k \\
    q_{k+1} & q_k 
    \end{pmatrix}
    &=
    \det\begin{pmatrix}
    a_{k+1}p_{k}+p_{k-1} & p_k \\
    a_{k+1}q_{k}+q_{k-1} & q_k 
    \end{pmatrix}
    =
    \det\begin{pmatrix}
    p_{k-1} & p_k\\
    q_{k-1} & q_k
    \end{pmatrix}
    \\
    &=
    -
    \det\begin{pmatrix}
    p_k & p_{k-1}\\
    q_k & q_{k-1}
    \end{pmatrix}
    =
    (-1)^{k+2}
    \det\begin{pmatrix}
    1 & 0\\
    0 & 1
    \end{pmatrix}
    =(-1)^k.
    \end{aligned}
    $$
    
    Đây chính là $p_{k+1}q_k - p_kq_{k+1} = (-1)^k$. Chia cả hai vế cho $q_{k+1}q_k$, ta thu được kết luận về $x_{k+1}-x_k$.

Do đó, các giản phân chỉ số lẻ luôn lớn hơn hai số hạng kề nó, các giản phân chỉ số chẵn luôn nhỏ hơn hai số hạng kề nó: giản phân biến thiên đan dấu.

Nếu chỉ xét dãy giản phân chỉ số chẵn (chỉ số lẻ), dãy cũng đơn điệu tăng (giảm). Đó là vì

$$
x_{k+2}-x_k = \dfrac{(-1)^{k+1}}{q_{k+2}q_{k+1}}+\dfrac{(-1)^{k}}{q_{k+1}q_{k}} = \dfrac{(-1)^k(q_{k+2}-q_k)}{q_{k+2}q_{k+1}q_k} = \dfrac{(-1)^ka_{k+2}}{q_{k+2}q_k}
$$

dương (âm) khi $k$ chẵn (lẻ). Đồng thời, vì thỏa mãn quan hệ truy hồi $q_{k}=a_kq_{k-1}+q_{k-2}$, tốc độ tăng của mẫu số $q_k$ sẽ không chậm hơn tốc độ của dãy Fibonacci. Vì vậy, hiệu giữa hai số hạng liên tiếp nhất định tiến về 0. Điều này chứng tỏ giản phân chỉ số chẵn và chỉ số lẻ lần lượt tiến dần từ dưới lên và từ trên xuống tới cùng một giới hạn. Từ đó chứng minh được liên phân số đơn giản vô hạn nhất định hội tụ. Quá trình giản phân tiến tới số thực tương ứng có thể xem trong hình dưới đây:

![](./images/golden-ratio-convergents.svg)

???+ abstract "Giản phân trên (dưới)"
    Với số thực $x$ và giản phân $x_k$ của nó, nếu $x_k>x$ ($x_k<x$), ta gọi $x_k$ là **giản phân trên (dưới)** (upper (lower) convergent) của $x$.

Ở trên đã giải thích rằng giản phân trên chính là giản phân chỉ số lẻ, còn giản phân dưới chính là giản phân chỉ số chẵn.

Sử dụng công thức sai phân, ta có thể viết số thực $x$ dưới dạng chuỗi đan dấu:

$$
x = a_0+\sum_{k=0}^{\infty}\dfrac{(-1)^k}{q_{k+1}q_k}.
$$

Giản phân và phần dư trong định nghĩa liên phân số chính là tổng riêng và phần dư của chuỗi này.

Sử dụng công thức sai phân, ta cũng có thể trực tiếp đánh giá sai số phát sinh khi dùng giản phân để xấp xỉ số thực:

???+ note "Sai số"
    Giả sử $x_k=\dfrac{p_k}{q_k}\neq x$ là giản phân thứ $k$ của số thực $x$. Khi đó, ta có
    
    $$
    x_k - x = \dfrac{(-1)^k}{q_k\left(r_{k+1}q_k+q_{k-1}\right)},
    $$
    
    trong đó $r_{k+1}$ là phần dư thứ $k+1$ của số thực $x$. Hơn nữa, ta có
    
    $$
    \dfrac{1}{2q_{k+1}^2} \le \dfrac{1}{q_k(q_k+q_{k+1})} \le \left|x-\frac{p_k}{q_k}\right| \le \dfrac{1}{q_kq_{k+1}} \le \dfrac{1}{q_k^2}.
    $$

??? note "Chứng minh"
    Vì $x=[a_0,a_1,\ldots,a_k,r_{k+1}]$, và công thức sai phân của giản phân cũng đúng với liên phân số hình thức, nên ta có
    
    $$
    x-x_k = \dfrac{(-1)^k}{q_k\left(r_{k+1}q_k+q_{k-1}\right)},
    $$
    
    trong đó $r_{k+1}q_k+q_{k-1}$ chính là mẫu số của giản phân thứ $k+1$ của liên phân số hình thức này thu được theo công thức truy hồi.
    
    Để hoàn tất đánh giá bất đẳng thức tiếp theo, chỉ cần chú ý rằng khi $x_k\neq x$, luôn có
    
    $$
    1\le a_{k+1}\le r_{k+1} \le a_{k+1}+1,
    $$
    
    nên ta có
    
    $$
    q_{k+1}=a_{k+1}q_k+q_{k-1}\le r_{k+1}q_k+q_{k-1} \le q_k+(a_{k+1}q_k+q_{k-1}) = q_k+q_{k+1}.
    $$
    
    Do đó, ta có bất đẳng thức
    
    $$
    \dfrac{1}{q_k(q_k+q_{k+1})} \le \left|x-\frac{p_k}{q_k}\right| = \dfrac{1}{q_k\left(r_{k+1}q_k+q_{k-1}\right)} \le \dfrac{1}{q_kq_{k+1}}.
    $$
    
    Để thu được các đánh giá ở hai đầu ngoài cùng, chỉ cần chú ý thêm $q_k\le q_{k+1}$ là đủ.

Công thức sai phân trong mục này còn có một hệ quả đơn giản: các giản phân $\dfrac{p_k}{q_k}$ đều tối giản.

???+ note "Hệ quả"
    Với mọi số thực $x$, nếu tử số và mẫu số của giản phân $x_k=\dfrac{p_k}{q_k}$ được cho bởi công thức truy hồi, thì $\dfrac{p_k}{q_k}$ là phân số tối giản, tức là $\gcd(p_k,q_k)=1$.

??? note "Chứng minh"
    Áp dụng [định lý Bézout](./bezouts.md) vào công thức sai phân là xong.

Thực tế, phương trình nghiệm nguyên bậc nhất hai ẩn có thể giải bằng liên phân số.

???+ example "Giải phương trình nghiệm nguyên bậc nhất hai ẩn"
    Cho $A, B, C \in \mathbf Z$. Tìm $x, y \in \mathbf Z$ sao cho $Ax + By = C$.

??? note "Lời giải"
    Mặc dù bài toán này thường được giải bằng [thuật toán Euclid mở rộng](./bezouts.md#trường-hợp-hai-biến), nhưng cũng có thể giải thông qua liên phân số.
    
    Giả sử $\dfrac{A}{B}=[a_0, a_1, \ldots, a_k]$. Ở trên đã chứng minh $p_k q_{k-1} - p_{k-1} q_k = (-1)^{k-1}$. Thay $p_k$ và $q_k$ bởi $A$ và $B$, ta thu được
    
    $$
    Aq_{k-1} - Bp_{k-1} = (-1)^{k-1} g,
    $$
    
    trong đó $g = \gcd(A, B)$. Nếu $g$ chia hết $C$, thì một cặp nghiệm là $x = (-1)^{k-1}\dfrac{C}{g} q_{k-1}$ và $y = (-1)^{k}\dfrac{C}{g} p_{k-1}$; ngược lại thì vô nghiệm.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/diophantine.cpp:dio"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/diophantine.py:dio"
        ```

## Xấp xỉ Diophantine

Một ứng dụng quan trọng của lý thuyết liên phân số là lý thuyết xấp xỉ Diophantine. Xấp xỉ Diophantine (Diophantine approximation) chỉ việc xấp xỉ số thực bằng số hữu tỷ. Tất nhiên, do tính trù mật của tập số hữu tỷ, nếu không đặt ra giới hạn, ta có thể thu được phép xấp xỉ với sai số nhỏ tùy ý. Do đó, cần đặt ra giới hạn đối với các số hữu tỷ được phép sử dụng, chẳng hạn chỉ được chọn các số hữu tỷ có mẫu số nhỏ hơn một giá trị nào đó. Mục này thảo luận mối quan hệ giữa phép xấp xỉ tốt nhất dưới giới hạn đó và liên phân số.

### Xấp xỉ số thực bằng giản phân

Trước hết, sử dụng đánh giá sai số của giản phân, lập tức thu được kết quả sau:

???+ note "Định lý (Dirichlet)"
    Với số vô tỷ $x$, tồn tại vô số phân số tối giản $\dfrac{p}{q}$ sao cho
    
    $$
    \left|x-\dfrac{p}{q}\right| < \dfrac{1}{q^2}.
    $$

??? note "Chứng minh"
    Theo đánh giá sai số của giản phân, với giản phân thứ $k$ của số vô tỷ $x$ là $x_k=\dfrac{p_k}{q_k}$, ta có
    
    $$
    \left|x-\dfrac{p_k}{q_k}\right|\le\frac{1}{q_k^2}.
    $$
    
    Kiểm tra chứng minh của công thức sai số sẽ thấy, với mọi số vô tỷ $x$, dấu bằng không xảy ra. Do đó, tử số và mẫu số của tất cả các giản phân của nó đều thỏa mãn yêu cầu.

Định lý này cũng có thể coi là hệ quả của [định lý xấp xỉ Dirichlet](https://en.wikipedia.org/wiki/Dirichlet%27s_approximation_theorem). Đây gần như đã là kết quả tốt nhất. Số mũ $2$ ở mẫu số vế phải không thể cải thiện thêm nữa, nhưng về hằng số thì có thể làm tốt hơn. Định lý Hurwitz chỉ ra rằng vế phải của bất đẳng thức có thể thu hẹp xuống còn $\dfrac{1}{\sqrt{5}q^2}$, và đây là cận tốt nhất.

???+ note "Định lý Hurwitz"
    Với số vô tỷ $x$, tồn tại vô số phân số tối giản $\dfrac{p}{q}$ sao cho
    
    $$
    \left|x-\dfrac{p}{q}\right| < \dfrac{1}{\sqrt{5}q^2},
    $$
    
    hơn nữa $\sqrt{5}$ ở vế phải của bất đẳng thức không thể thay bằng bất kỳ số thực nào lớn hơn.

??? note "Chứng minh (Borel)"
    Thực chất Borel đã chứng minh rằng trong ba giản phân liên tiếp bất kỳ của số vô tỷ $x$, tất yếu có ít nhất một giản phân thỏa mãn điều kiện trên. Vì có vô số giản phân và chúng đều là phân số tối giản, nên phần thứ nhất của định lý Hurwitz tất yếu đúng.
    
    Chứng minh bằng phản chứng. Giả sử tồn tại số vô tỷ $x$ và các giản phân $x_{k-1},x_k,x_{k+1}$ của nó sao cho
    
    $$
    \left|x-\dfrac{p_{k-1}}{q_{k-1}}\right|\ge\dfrac{1}{\sqrt{5}q_{k-1}^2},\ 
    \left|x-\dfrac{p_{k}}{q_{k}}\right|\ge\dfrac{1}{\sqrt{5}q_{k}^2},\ 
    \left|x-\dfrac{p_{k+1}}{q_{k+1}}\right|\ge\dfrac{1}{\sqrt{5}q_{k+1}^2}.
    $$
    
    Vì hai giản phân liên tiếp tất yếu nằm về hai phía của $x$, nên theo công thức sai phân ta có
    
    $$
    \dfrac{1}{q_{k-1}q_{k}}=\left|\dfrac{p_{k-1}}{q_{k-1}}-\dfrac{p_{k}}{q_{k}}\right|=\left|x-\dfrac{p_{k-1}}{q_{k-1}}\right|+\left|x-\dfrac{p_{k}}{q_{k}}\right|\ge\dfrac{1}{\sqrt{5}q_{k-1}^2}+\dfrac{1}{\sqrt{5}q_{k}^2}.
    $$
    
    Nó có thể viết thành bất đẳng thức theo thương $\dfrac{q_{k}}{q_{k-1}}$:
    
    $$
    \dfrac{q_k}{q_{k-1}}+\dfrac{q_{k-1}}{q_k}\le\sqrt 5.
    $$
    
    Vì vế trái là số hữu tỷ còn vế phải là số vô tỷ, dấu bằng tất yếu không thể xảy ra. Lại vì $q_k\ge q_{k-1}$, nên giải ra được
    
    $$
    1\le \dfrac{q_{k}}{q_{k-1}} < \dfrac{\sqrt{5}+1}{2}.
    $$
    
    Tương tự, có thể chứng minh
    
    $$
    1\le \dfrac{q_{k+1}}{q_{k}} < \dfrac{\sqrt{5}+1}{2}.
    $$
    
    Tuy nhiên theo công thức truy hồi, kết hợp hai bất đẳng thức trên ta thấy
    
    $$
    a_{k+1} = \frac{q_{k+1}}{q_k}-\frac{q_{k-1}}{q_k} < \dfrac{\sqrt{5}+1}{2}-\dfrac{\sqrt{5}-1}{2} = 1,
    $$
    
    điều này mâu thuẫn với định nghĩa liên phân số đơn giản. Do đó, kết luận của Borel đúng.
    
    Để chứng tỏ cận thu được như vậy là tốt nhất, chỉ cần tìm được $x$ sao cho với mọi $C>\sqrt{5}$, chỉ tồn tại hữu hạn phân số tối giản $\dfrac{p}{q}$ thỏa mãn bất đẳng thức
    
    $$
    \left|x-\dfrac{p}{q}\right| < \dfrac{1}{Cq^2}.
    $$
    
    Dưới đây chứng minh $\phi=\dfrac{\sqrt{5}+1}{2}$ chính là $x$ như vậy.[^sqrt5]
    
    Đặt $\phi'=\dfrac{-\sqrt{5}+1}{2}$ là nghiệm liên hợp của $\phi$. Chúng đều là nghiệm của phương trình $x^2-x-1=0$. Do đó, với mọi số thực $x$, đều có
    
    $$
    x^2-x-1 = (x-\phi)(x-\phi').
    $$
    
    Thay phân số tối giản $\dfrac{p}{q}$ vào, ta thu được
    
    $$
    \dfrac{1}{q^2}\le\frac{|p^2-pq-q^2|}{q^2}=\left|\dfrac{p}{q}-\phi\right|\left|\dfrac{p}{q}-\phi'\right|\le\left|\dfrac{p}{q}-\phi\right|\left(\left|\dfrac{p}{q}-\phi\right|+|\phi-\phi'|\right)<\dfrac{1}{Cq^2}\left(\dfrac{1}{Cq^2}+\sqrt{5}\right).
    $$
    
    Với $C>\sqrt{5}$, có thể giải trực tiếp ra $q<\dfrac{1}{\sqrt{C(C-\sqrt{5})}}$, do đó không thể tồn tại vô số cặp nghiệm thỏa mãn bất đẳng thức trên.

Chứng minh của các định lý này cho thấy giản phân cung cấp các phép xấp xỉ Diophantine khá tốt. Tuy nhiên, đây chưa chắc đã là phép xấp xỉ tốt nhất. Để thảo luận về phép xấp xỉ tốt nhất, cần làm rõ thước đo mức độ xấp xỉ. Thường có hai lựa chọn.

???+ warning "Có thể tồn tại trường hợp các kết luận về xấp xỉ tốt nhất không đúng"
    Hai mục tiếp theo sẽ trình bày một số kết quả về xấp xỉ tốt nhất. Những kết quả này có thể không đúng đối với một vài trường hợp tầm thường cá biệt. Ví dụ, cả hai định nghĩa của xấp xỉ tốt nhất đều yêu cầu dấu bất đẳng thức nghiêm ngặt, nhưng với số bán nguyên $x=n+\dfrac12$ với $n\in\mathbf Z$, dạng liên phân số của nó có thể là $[n,1,1]$. Lúc này, hai giản phân đầu tiên của nó là $x_0=n$ và $x_1=n+1$ đều có mẫu số là $1$, và khoảng cách tới $x$ là như nhau. Điều này cho thấy chúng đều không phải là xấp xỉ tốt nhất. Đối với các kết luận được trình bày trong mục này, bạn đọc nên mặc định rằng những trường hợp như vậy đã được loại trừ. Nếu bạn đọc không quan tâm đến vài giản phân cuối cùng, hoặc chỉ quan tâm đến việc xấp xỉ số vô tỷ, thì không cần bận tâm đến những trường hợp phức tạp thêm này.

### Xấp xỉ tốt nhất loại một: Phân số trung gian

Xấp xỉ tốt nhất loại một sử dụng

$$
\left|x-\dfrac{p}{q}\right|
$$

để đo lường mức độ xấp xỉ.

???+ abstract "Xấp xỉ tốt nhất loại một"
    Với số thực $x$ và số hữu tỷ $\dfrac{p}{q}$, nếu với mọi $\dfrac{p'}{q'}\neq \dfrac{p}{q}$ và $0<q'\le q$ đều có
    
    $$
    \left|x-\dfrac{p}{q}\right|<\left|x-\dfrac{p'}{q'}\right|,
    $$
    
    thì số hữu tỷ $\dfrac{p}{q}$ được gọi là **xấp xỉ tốt nhất loại một** (best approximation of the first kind) của số thực $x$.

Xấp xỉ tốt nhất loại một chưa chắc là giản phân, mà là một lớp phân số rộng hơn.

???+ abstract "Phân số trung gian"
    Giả sử số thực $x$ có giản phân $x_{k+1}=[a_0,a_1,\ldots,a_k,a_{k+1}]$, và số nguyên $t$ thỏa mãn $0\le t\le a_{k+1}$[^semi-range], thì phân số $x_{k,t}=[a_0,a_1,\ldots,a_{k},t]$ được gọi là **phân số trung gian** (intermediate fraction), **bán giản phân** (semiconvergent) hoặc **giản phân thứ cấp** (secondary convergent) của $x$.[^semiconvergent]
    
    Tương tự trường hợp giản phân, phân số trung gian lớn hơn (nhỏ hơn) $x$ được gọi là **phân số trung gian trên (dưới)** (upper (lower) semiconvergent).

Theo công thức truy hồi, phân số trung gian có thể viết là

$$
x_{k,t} = \frac{tp_{k}+p_{k-1}}{tq_{k}+q_{k-1}}.
$$

Nó tất yếu là phân số tối giản, và nằm giữa các giản phân $x_{k-1}$ và $x_{k+1}$. Khi $t$ tăng lên, nó cũng dần tiến về phía $x_{k+1}$: (lấy ví dụ trường hợp $k$ chẵn)

$$
x_{k-1} = x_{k,0} < x_{k,1} < x_{k,2} < \cdots < x_{k,a_{k+1}} = x_{k+1}.
$$

Vì tử số và mẫu số của giản phân đều tăng, tử số và mẫu số của phân số trung gian $x_{k,t}$ ($t\neq 0$) rơi vào giữa $x_{k}$ và $x_{k+1}$. Nếu sắp xếp các phân số này theo kích thước mẫu số, phân số trung gian chính là một số phân số nằm giữa các giản phân kề nhau.

Mọi xấp xỉ tốt nhất loại một đều là phân số trung gian, nhưng không phải mọi phân số trung gian đều là xấp xỉ tốt nhất loại một.

???+ note "Định lý"
    Mọi xấp xỉ tốt nhất loại một đều là phân số trung gian.

??? note "Chứng minh"
    Vì $a_0\le x\le a_0+1$, nên xấp xỉ tốt nhất loại một tất yếu nằm giữa $x_{1,0}=a_0$ và $x_{0,1}=a_0+1$. Mọi phân số trung gian có thể sắp xếp theo thứ tự tăng dần thành
    
    $$
    x_{1,0}<x_{1,1}< \cdots < x_{1,a_2}=x_{3,0}<\cdots<x<\cdots<x_{2,0}=x_{0,a_1}<\cdots<x_{0,1}.
    $$
    
    Các phân số trung gian cùng bậc xuất hiện liên tiếp, và giữa các phân số trung gian khác bậc lại không có khoảng trống. Điều này có nghĩa là bất kỳ số hữu tỷ $\dfrac{p}{q}$ nào nằm giữa $x_{1,0}=a_0$ và $x_{0,1}=a_0+1$ tất yếu rơi vào giữa hai phân số trung gian cùng bậc $x_{k,t}$ và $x_{k,t+1}$. Không mất tính tổng quát, giả sử nó không phải phân số trung gian và nhỏ hơn $x$, do đó có
    
    $$
    x_{k,t}<\dfrac{p}{q}<x_{k,t+1}<x.
    $$
    
    Lúc này, một mặt ta có
    
    $$
    \left|x_{k,t}-\dfrac{p}{q}\right| < \left|x_{k,t}-x_{k,t+1}\right| = \dfrac{1}{((t+1)q_k+q_{k-1})(tq_k+q_{k-1})}.
    $$
    
    Mặt khác ta có
    
    $$
    \left|x_{k,t}-\dfrac{p}{q}\right| = \dfrac{|q(tp_k+p_{k-1})-p(tq_k+q_{k-1})|}{q(tq_k+q_{k-1})}\ge\dfrac{1}{q(tq_k+q_{k-1})}.
    $$
    
    Do đó, tất yếu có
    
    $$
    q>(t+1)q_k+q_{k-1}.
    $$
    
    Nói cách khác, mẫu số của số hữu tỷ $\dfrac{p}{q}$ nhất định lớn hơn mẫu số của $x_{k,t+1}$, nhưng nó lại không phải phép xấp xỉ tốt hơn:
    
    $$
    \left|x-\dfrac{p}{q}\right|>\left|x-x_{k,t+1}\right|.
    $$
    
    Do đó, nó không thể là xấp xỉ tốt nhất loại một. Điều này chứng tỏ nếu không phải phân số trung gian thì không phải xấp xỉ tốt nhất loại một; tức là mọi xấp xỉ tốt nhất loại một đều là phân số trung gian.

Ngược lại, không thể khẳng định mọi phân số trung gian đều là xấp xỉ tốt nhất loại một. Tuy nhiên, hoàn toàn có thể đưa ra điều kiện để phân số trung gian trở thành xấp xỉ tốt nhất loại một.

???+ note "Định lý"
    Mọi giản phân đều là xấp xỉ tốt nhất loại một. Ngoài ra, giả sử $0<t<a_{k+1}$, khi đó phân số trung gian $x_{k,t}$ là xấp xỉ tốt nhất loại một khi và chỉ khi $t>\dfrac{a_{k+1}}{2}$ hoặc $t=\dfrac{a_{k+1}}{2}$ và $r_{k+2}>\dfrac{q_k}{q_{k-1}}$.

??? note "Chứng minh"
    Bên dưới sẽ chứng minh rằng giản phân đều là xấp xỉ tốt nhất loại hai, do đó tất yếu là xấp xỉ tốt nhất loại một. Điểm mấu chốt nằm ở các phân số trung gian không phải là giản phân.
    
    Ở trên đã nói rằng mẫu số của phân số trung gian $x_{k,t}$ nằm giữa $x_k$ và $x_{k+1}$, và tăng dần khi $t$ tăng, nhưng $x_{k,t}$ lại dần tiến gần $x_{k+1}$, do đó gần $x$ hơn. Lấy ví dụ $x_{k,t}<x$, quan hệ vị trí tương đối giữa nó và các phân số trung gian lân cận thỏa mãn:
    
    $$
    x_{k-1} < x_{k,t} < x_{k+1} < x < x_{k}.
    $$
    
    Vì mẫu số của $x_k$ nhỏ hơn $x_{k,t}$, nên điều kiện cần để $x_{k,t}$ trở thành xấp xỉ tốt nhất loại một là nó gần $x$ hơn so với $x_k$. Đây cũng là điều kiện đủ, bởi vì với tư cách là giản phân, không có phân số nào có mẫu số nhỏ hơn $x_k$ mà khoảng cách lại gần hơn, còn những phân số trung gian có mẫu số lớn hơn $x_k$ tất yếu cùng bậc với $x_{k,t}$, nhưng có mẫu số nhỏ hơn, nên tất yếu xa $x$ hơn. Đối với sai số của giản phân và phân số trung gian, qua tính toán ta có
    
    $$
    \begin{aligned}
    \left|x_k-x\right| &= \dfrac{1}{q_k(r_{k+1}q_k+q_{k-1})},\\
    \left|x_{k,t}-x\right| &= \left|\dfrac{tp_{k}+p_{k-1}}{tq_{k}+q_{k-1}}-\dfrac{r_{k+1}p_{k}+p_{k-1}}{r_{k+1}q_{k}+q_{k-1}}\right| \\
    &=\dfrac{r_{k+1}-t}{(tq_{k}+q_{k-1})(r_{k+1}q_{k}+q_{k-1})}.
    \end{aligned}
    $$
    
    Trong đó đã sử dụng $r_{k+1}\ge a_{k+1}>t$. Do đó, $x_{k,t}$ gần $x$ hơn $x_k$, tức trở thành xấp xỉ tốt nhất loại một, khi và chỉ khi
    
    $$
    \dfrac{r_{k+1}-t}{tq_{k}+q_{k-1}}<\dfrac{1}{q_k} \iff r_{k+1}<2t+\dfrac{q_{k-1}}{q_k}.
    $$
    
    Lúc này, có ba trường hợp có thể xảy ra:
    
    1.  Nếu $t<\dfrac{a_{k+1}}{2}$, thì $2t<a_{k+1}$. Vì hai vế đều là số nguyên, nên $2t\le a_{k+1}-1$, do đó $2t+\dfrac{q_{k-1}}{q_k}\le 2t+1\le a_{k+1}\le r_{k+1}$. Lúc này, $x_{k,t}$ không phải là xấp xỉ tốt nhất loại một;
    2.  Nếu $t>\dfrac{a_{k+1}}{2}$, thì $2t>a_{k+1}$. Vì hai vế đều là số nguyên, nên $2t\ge a_{k+1}+1>r_{k+1}$. Lúc này, $x_{k,t}$ là xấp xỉ tốt nhất loại một;
    3.  Nếu $a_{k+1}$ là số chẵn, còn trường hợp thứ ba, tức là $t=\dfrac{a_{k+1}}{2}$. Điều kiện trên tương đương với $\dfrac{1}{r_{k+2}}=r_{k+1}-a_{k+1}<\dfrac{q_{k-1}}{q_k}$, hay $r_{k+2}>\dfrac{q_k}{q_{k-1}}$.

Vì vậy, nếu sắp xếp tất cả các xấp xỉ tốt nhất loại một của số thực $x$ theo thứ tự mẫu số tăng dần, nó sẽ chia thành một số đoạn dựa theo quan hệ lớn nhỏ với $x$. Mỗi đoạn luôn gồm một số (có thể bằng không) phân số trung gian cùng bậc liên tiếp, và luôn kết thúc bằng một giản phân. Trong một đoạn luôn giữ ở cùng một phía của số thực $x$, còn giữa các đoạn với nhau thì nằm xen kẽ về hai phía của $x$.

??? example "Ví dụ: Xấp xỉ tốt nhất loại một của số pi $\pi$"
    Số pi $\pi=[3,7,15,1,292,\ldots]$, do đó 15 xấp xỉ tốt nhất loại một có mẫu số nhỏ nhất của nó là:
    
    $$
    \begin{aligned}
    &x_0 = \dfrac{3}{1},\
    x_{0,4} = \dfrac{13}{4},\
    x_{0,5} = \dfrac{16}{5},\
    x_{0,6} = \dfrac{19}{6},\
    x_1 = \dfrac{22}{7},\\
    &x_{1,8} = \dfrac{179}{57},\
    x_{1,9} = \dfrac{201}{64},\
    x_{1,10} = \dfrac{223}{71},\
    x_{1,11} = \dfrac{245}{78},\
    x_{1,12} = \dfrac{267}{85},\\
    &x_{1,13} = \dfrac{289}{92},\ 
    x_{1,14} = \dfrac{311}{99},\
    x_2 = \dfrac{333}{106},\
    x_3 = \dfrac{355}{113},\
    x_{3,146} = \dfrac{52163}{16604}.
    \end{aligned}
    $$

### Xấp xỉ tốt nhất loại hai

Xấp xỉ tốt nhất loại hai sử dụng $|qx-p|$ để đo lường mức độ xấp xỉ.

???+ abstract "Xấp xỉ tốt nhất loại hai"
    Với số thực $x$ và số hữu tỷ $\dfrac{p}{q}$, nếu với mọi $\dfrac{p'}{q'}\neq \dfrac{p}{q}$ và $0<q'\le q$ đều có
    
    $$
    \left|qx-p\right|<\left|q'x-p'\right|,
    $$
    
    thì số hữu tỷ $\dfrac{p}{q}$ được gọi là **xấp xỉ tốt nhất loại hai** (best approximation of the second kind) của số thực $x$.

Điều kiện của xấp xỉ tốt nhất loại hai tương đương với

$$
\left|x-\dfrac{p}{q}\right|<\dfrac{q'}{q}\left|x-\dfrac{p'}{q'}\right|.
$$

Vì $q'\le q$, nên điều kiện của xấp xỉ tốt nhất loại hai khắt khe hơn so với xấp xỉ tốt nhất loại một.

Xấp xỉ tốt nhất loại hai có thể và chỉ có thể là giản phân.

???+ note "Định lý"
    Mọi xấp xỉ tốt nhất loại hai nhất định là giản phân, và mọi giản phân cũng nhất định là xấp xỉ tốt nhất loại hai.

??? note "Chứng minh"
    Để chứng minh phần thứ nhất, vì xấp xỉ tốt nhất loại hai cũng nhất định là xấp xỉ tốt nhất loại một, nên chỉ cần chứng minh phân số trung gian không phải giản phân thì không thể trở thành xấp xỉ tốt nhất loại hai là được. Để làm vậy, giả sử $x_{k,t}=\dfrac{p}{q}$ là phân số trung gian nhưng không phải giản phân, khi đó giả sử $x_{k,t}<x$, ta có
    
    $$
    x_{k-1} < x_{k,t} < x_{k+1} < x < x_{k}.
    $$
    
    Vì sai số giữa $x_{k,t}$ và $x$ thỏa mãn
    
    $$
    |x_{k,t}-x|\ge |x_{k,t}-x_{k+1}|=\left|\dfrac{p}{q}-\dfrac{p_{k+1}}{q_{k+1}}\right|=\dfrac{|pq_{k+1}-p_{k+1}q|}{qq_{k+1}}\ge\dfrac{1}{qq_{k+1}},
    $$
    
    và sử dụng đánh giá sai số của giản phân, nên luôn có
    
    $$
    |qx_{k,t}-p| \ge \dfrac{1}{q_{k+1}} \ge |q_kx_k-p_k|,
    $$
    
    tức là mức độ xấp xỉ của $x_{k,t}$ không tốt hơn mức độ xấp xỉ của $x_k$ có mẫu số nhỏ hơn, nên không thể là xấp xỉ tốt nhất loại hai.
    
    Ngược lại, để chứng minh phần thứ hai, tức là mỗi giản phân $x_k=\dfrac{p_k}{q_k}$ đều là xấp xỉ tốt nhất loại hai. Điều này có nghĩa là với mọi phân số $\dfrac{p}{q}$ có $q\le q_k$, đều có $|q_kx-p_k|<|qx-p|$. Không xét trường hợp số bán nguyên, ta có thể giả sử $k>0$. Trước hết, theo đánh giá sai số khi dùng giản phân xấp xỉ số thực, ta có
    
    $$
    |q_{k-1} x-p_{k-1}| \ge \frac{1}{q_{k-1}+q_{k}} \ge \dfrac{1}{q_{k+1}}\ge |q_kx-p_k|.
    $$
    
    Tất cả các bất đẳng thức đều xảy ra dấu bằng khi và chỉ khi $a_{k+1}=1$ và là hạng tử cuối cùng của liên phân số. Không xét trường hợp như vậy, khi đó $x_{k-1}=\dfrac{p_{k-1}}{q_{k-1}}$ kém hơn nghiêm ngặt so với $x_k=\dfrac{p_k}{q_k}$.
    
    Lấy bất kỳ một phân số $\dfrac{p}{q}\neq x_k$ với $0<q\le q_k$, vì có công thức sai phân $p_{k}q_{k-1} - p_{k-1}q_{k} = (-1)^{k-1}$, nên theo quy tắc Cramer, hệ phương trình tuyến tính
    
    $$
    \begin{cases}
    \lambda p_k+\mu p_{k-1} = p,\\
    \lambda q_k+\mu q_{k-1} = q
    \end{cases}
    $$
    
    tất yếu tồn tại nghiệm nguyên duy nhất $(\lambda,\mu)$. Nếu $\lambda\mu>0$, thì $q>|\lambda|q_k\ge q_k$, mâu thuẫn. Ngược lại, $\lambda\mu\le 0$, tức là $\lambda$ và $\mu$ trái dấu, khi đó vì $q_{k-1}x-p_{k-1}$ và $q_kx-p_k$ cũng trái dấu, nên $\lambda(q_{k-1}x-p_{k-1})$ và $\mu(q_kx-p_k)$ cùng dấu, do đó
    
    $$
    |qx-p|=|\lambda||q_kx-p_k|+|\mu||q_{k-1}x-p_{k-1}|>|q_{k}x-p_{k}|.
    $$
    
    Dấu bất đẳng thức cuối cùng là nghiêm ngặt vì $x_{k-1}$ kém hơn nghiêm ngặt so với $x_k$, và $\dfrac{p}{q}\neq x_k$. Điều này chứng tỏ $x_k$ là xấp xỉ tốt nhất loại hai.

Tính chất này cho thấy giản phân thực sự là những phép xấp xỉ Diophantine rất tốt.

### Tiêu chuẩn nhận biết giản phân

Xấp xỉ tốt nhất loại hai cung cấp điều kiện cần và đủ để kiểm tra xem một phân số nào đó có phải là giản phân hay không. Điều này có nghĩa là có thể kiểm tra mức độ xấp xỉ tương đối của một phân số để xác định nó có phải giản phân hay không. Tiêu chuẩn Legendre cung cấp phương pháp nhận biết giản phân dựa trên mức độ xấp xỉ tuyệt đối. Phát biểu gốc của tiêu chuẩn Legendre cung cấp điều kiện cần và đủ, nhưng dạng thức của nó không thực dụng. Mục này cung cấp phiên bản rút gọn của tiêu chuẩn Legendre, và chỉ ra rằng nó không bỏ sót quá nhiều giản phân.

???+ note "Định lý (Legendre)"
    Với số thực $x$ và phân số $\dfrac{p}{q}$, nếu có
    
    $$
    \left|x-\dfrac{p}{q}\right|<\dfrac{1}{2q^2},
    $$
    
    thì $\dfrac{p}{q}$ nhất định là giản phân của $x$.

??? note "Chứng minh"
    Giả sử $\epsilon\in\{-1,1\}$ và $\theta\in(0,1/2)$ là các hằng số sao cho
    
    $$
    x-\dfrac{p}{q} = \dfrac{\epsilon\theta}{q^2}.
    $$
    
    Khai triển số hữu tỷ $\dfrac{p}{q}$ thành liên phân số $[a_0,a_1,\ldots,a_n]$. Ở đây, số hữu tỷ có hai biểu diễn liên phân số với chỉ số $n$ chênh nhau đúng $1$, nên có thể chọn biểu diễn liên phân số sao cho $(-1)^n=\epsilon$, và ký hiệu giản phân của biểu diễn liên phân số này là $\dfrac{p_k}{q_k}$. Giả sử số thực $\omega$ thỏa mãn
    
    $$
    x = \dfrac{\omega p_n+p_{n-1}}{\omega q_n+q_{n-1}}.
    $$
    
    Khi đó, tất yếu có
    
    $$
    \dfrac{\epsilon\theta}{q^2} = x-\dfrac{p}{q} = x-\dfrac{p_n}{q_n} = \dfrac{p_{n-1}q_n-p_nq_{n-1}}{(\omega q_n+q_{n-1})q_n} = \dfrac{(-1)^n}{(\omega q_n+q_{n-1})q_n}.
    $$
    
    Do đó, ta có
    
    $$
    \theta = \dfrac{q_n}{\omega q_n+q_{n-1}}.
    $$
    
    Điều này cho thấy
    
    $$
    \omega=\dfrac{1}{\theta}-\dfrac{q_{n-1}}{q_n}>1.
    $$
    
    Khai triển $\omega$ thành liên phân số $[b_0,b_1,\ldots]$, khi đó
    
    $$
    x = \dfrac{\omega p_n+p_{n-1}}{\omega q_n+q_{n-1}} = [a_0,a_1,\ldots,a_n,\omega] = [a_0,a_1,\ldots,a_n,b_0,b_1,\ldots].
    $$
    
    Đây là một liên phân số đơn giản hợp lệ, vì vậy $\dfrac{p}{q}$ chính là giản phân của $x$.
    
    Chứng minh này thực chất chỉ ra rằng điều kiện cần và đủ để $\dfrac{p}{q}$ trở thành giản phân là $\omega>1$ trong chứng minh trên, đây chính là dạng gốc của tiêu chuẩn Legendre.

Tiêu chuẩn này cho thấy chỉ cần mức độ xấp xỉ đủ tốt thì chắc chắn là giản phân. Định lý tiếp theo chỉ ra rằng có đủ nhiều giản phân tốt như vậy: ít nhất một nửa số giản phân đều thỏa mãn điều kiện này.

???+ note "Định lý (Vahlen)"
    Trong hai giản phân liên tiếp bất kỳ của số thực $x$, có ít nhất một giản phân thỏa mãn
    
    $$
    \left|x-\dfrac{p}{q}\right|<\dfrac{1}{2q^2}.
    $$

??? note "Chứng minh"
    Giả sử ngược lại. Tồn tại số thực $x$ có hai giản phân liên tiếp $x_k$ và $x_{k+1}$ thỏa mãn
    
    $$
    \left|x-\dfrac{p_k}{q_k}\right|\ge \dfrac{1}{2q_{k}^2},\ \left|x-\dfrac{p_{k+1}}{q_{k+1}}\right|\ge \dfrac{1}{2q_{k+1}^2}.
    $$
    
    Vì $x$ nằm giữa $x_k$ và $x_{k+1}$, nên
    
    $$
    \dfrac{1}{2q_{k}^2} + \dfrac{1}{2q_{k+1}^2} \le \left|x-\dfrac{p_k}{q_k}\right| + \left|x-\dfrac{p_{k+1}}{q_{k+1}}\right| = \left|\dfrac{p_k}{q_k}-\dfrac{p_{k+1}}{q_{k+1}}\right| = \dfrac{1}{q_kq_{k+1}}.
    $$
    
    Điều này suy ra $q_k=q_{k+1}$. Do đó tất yếu có $k=0$ và $a_1=1$. Lúc này hai giản phân đầu tiên là $x_0=a_0$ và $x_1=a_0+1$. Vậy phản ví dụ duy nhất của mệnh đề là số bán nguyên; theo giải thích ở phần trước, bài viết này không xét trường hợp này.

## Giải thích hình học

Lý thuyết liên phân số có một cách giải thích hình học tuyệt đẹp.

![](./images/continued-convergents-geometry.svg)

Như hình vẽ, với số thực $\xi>0$, đường thẳng $y=\xi x$ chia các điểm nguyên (lattice point) trong góc phần tư thứ nhất (bao gồm các điểm trên trục $x$ và trục $y$ nhưng không bao gồm gốc tọa độ, dưới đây đều quy ước như vậy) thành hai phần trên và dưới. Đối với trường hợp $\xi$ là số hữu tỷ, các điểm nằm trên đường thẳng $y=\xi x$ vừa được tính là điểm phía trên đường thẳng, vừa được tính là điểm phía dưới đường thẳng. Xét bao lồi của các điểm thuộc hai phần này. Khi đó, các giản phân chỉ số lẻ là các đỉnh của bao lồi phần trên, còn các giản phân chỉ số chẵn là các đỉnh của bao lồi phần dưới. Các điểm nguyên nằm trên đoạn thẳng nối giữa hai đỉnh kề nhau của bao lồi chính là các phân số trung gian. Hình vẽ minh họa các giản phân và phân số trung gian (điểm xám) của $\xi=\dfrac{9}{7}$.

Phần lớn các kết luận về liên phân số ở phần trước đều có cách giải thích hình học tương ứng:

??? note "Giải thích hình học"
    -   Mỗi phân số $\nu=\dfrac{p}{q}$ đều tương ứng với một điểm nguyên $\vec\nu=(q,p)$ trong góc phần tư thứ nhất, độ lớn của phân số tương ứng với hệ số góc của đường thẳng nối với gốc tọa độ.
    -   Vector chỉ phương của đường thẳng $y=\xi x$ là $\vec\xi=(1,\xi)$. Sử dụng khái niệm [tích có hướng](../linear-algebra/product.md#trường-hợp-vectơ-hai-chiều) $(x_1,y_1)\times(x_2,y_2)=x_1y_2-x_2y_1$, có thể dựa vào dấu của $\vec\xi\times\vec\nu=p-q\xi$ để xác định điểm nằm phía trên hay phía dưới đường thẳng. Do đó, các điểm nằm phía trên đường thẳng tương ứng với các phân số lớn hơn hoặc bằng $\xi$, các điểm nằm phía dưới đường thẳng tương ứng với các phân số nhỏ hơn hoặc bằng $\xi$. Giá trị tuyệt đối của tích có hướng $|\vec\xi\times\vec\nu|$ tỷ lệ thuận với khoảng cách từ điểm $\vec\nu$ đến đường thẳng $y=\xi x$:
    
        $$
        \dfrac{|p-q\xi|}{\sqrt{1+\xi^2}},
        $$
    
        tương ứng với mức độ xấp xỉ của phân số $\nu$ đối với số thực $\xi$.
    -   Ký hiệu điểm tương ứng với giản phân $\xi_k=\dfrac{p_k}{q_k}$ là $\vec\xi_k=(q_k,p_k)$, khi đó công thức truy hồi có thể viết là
    
        $$
        \vec\xi_k = a_k\vec\xi_{k-1} + \vec\xi_{k-2}.
        $$
    
        Điểm khởi đầu của đệ quy là $\vec\xi_{-2} = (1,0)$ và $\vec\xi_{-1} = (0,1)$.
    -   Với số nguyên $t$, nếu $0\le t\le a_k$, thì điểm
    
        $$
        \vec\xi_{k-1,t} = t\vec\xi_{k-1} + \vec\xi_{k-2}
        $$
    
        rơi trên đoạn thẳng nối điểm $\vec\xi_{k-2}$ và điểm $\vec\xi_k$. Chúng tương ứng với các phân số trung gian $\xi_{k-1,t}$.
    -   Sử dụng phương pháp hình học có thể kiến tạo toàn bộ các giản phân và phân số trung gian. Bắt đầu từ điểm $\vec\xi_{-2}=(1,0)$ và điểm $\vec\xi_{-1}=(0,1)$, hai điểm nằm về hai phía của đường thẳng $y=\xi x$, nghĩa là $\vec\xi\times\vec\xi_{-2}$ và $\vec\xi\times\vec\xi_{-1}$ trái dấu. Cộng $\vec\xi_{-1}$ vào $\vec\xi_{-2}$ theo phép cộng vector cho đến khi không thể cộng thêm được nữa mà không vượt qua đường thẳng $y=\xi x$, ký hiệu kết quả là $\vec\xi_0$, lúc này vẫn khác phía với $\vec\xi_{-1}$. Tiếp theo lại cộng $\vec\xi_0$ vào $\vec\xi_{-1}$ cho đến khi không thể cộng thêm được nữa mà không vượt qua đường thẳng $y=\xi x$, ký hiệu kết quả là $\vec\xi_1$, lúc này vẫn khác phía với $\vec\xi_0$. Quá trình này có thể tiếp diễn đến vô cùng, trừ khi sau hữu hạn bước có một $\vec\xi_n$ nào đó rơi đúng lên đường thẳng $y=\xi x$. Trường hợp sau có nghĩa là vector $\vec\xi$ cùng phương với $\vec\xi_n$, tức là $\xi=\dfrac{p_n}{q_n}$ là điểm hữu tỷ. Quá trình này tạo ra hình ảnh trong sơ đồ minh họa ở trên. Boris Delaunay gọi một cách hình tượng quá trình này là thuật toán kéo dài mũi (nose-stretching algorithm)[^nose-stretching].
    -   Nếu cần tính nhanh số lần cộng $\vec\xi_{k-1}$ vào $\vec\xi_{k-2}$ ở mỗi bước, có thể nhờ vào tích có hướng. Vì $\vec\xi\times\vec\xi_{k-1}$ và $\vec\xi\times\vec\xi_{k-2}$ trái dấu, nên nếu ký hiệu $\vec\xi_{k-1,t}=t\vec\xi_{k-1}+\vec\xi_{k-2}$ là kết quả khi cộng $t$ lần $\vec\xi_{k-1}$ vào $\vec\xi_{k-2}$, thì $\vec\xi\times\vec\xi_{k-1,t}=t(\vec\xi\times\vec\xi_{k-1})+(\vec\xi\times\vec\xi_{k-2})$ không đổi dấu có nghĩa là chưa vượt qua đường thẳng. Trước khi đổi dấu, giá trị tuyệt đối của $\vec\xi\times\vec\xi_{k-1,t}$ sẽ giảm dần. Đặt
    
        $$
        r_{k} = \left|\dfrac{\vec\xi\times\vec\xi_{k-2}}{\vec\xi\times\vec\xi_{k-1}}\right| = -\dfrac{\vec\xi\times\vec\xi_{k-2}}{\vec\xi\times\vec\xi_{k-1}}.
        $$
    
        Khi đó, số lần giảm tối đa có thể thực hiện là
    
        $$
        a_{k} = \lfloor r_{k}\rfloor = \left\lfloor\left|\dfrac{q_{k-1}\xi-p_{k-1}}{q_{k-2}\xi-p_{k-2}}\right|\right\rfloor.
        $$
    
        Đây chính là hạng tử thứ $k$ của khai triển liên phân số. Hơn nữa, $r_k$ chính là phần dư của khai triển liên phân số, nó thỏa mãn hệ thức:
    
        $$
        r_k = -\dfrac{q_{k-1}\xi-p_{k-1}}{q_{k-2}\xi-p_{k-2}} \iff \xi = \dfrac{p_{k-1}r_k + p_{k-2}}{q_{k-1}r_k+q_{k-2}}.
        $$
    
        Đây chính là hệ thức liên phân số $\xi = [a_0,a_1,\ldots,a_{k-1},r_k]$.
    -   Vì bước nhảy thay đổi của $\vec\xi\times\vec\xi_{k-1,t}$ mỗi lần cộng vector đều là $|\vec\xi\times\vec\xi_{k-1}|$, nên khoảng cách còn lại cuối cùng $|\vec\xi\times\vec\xi_k|$ tất yếu nhỏ hơn nghiêm ngặt so với $|\vec\xi\times\vec\xi_{k-1}|$. Điều này chứng tỏ mức độ xấp xỉ của giản phân (đo bằng $|qx-p|$) tốt hơn nghiêm ngặt khi $k$ tăng lên.
    -   Sử dụng quy tắc tính tích có hướng, ta có
    
        $$
        \vec\xi_{k}\times\vec\xi_{k+1} = \vec\xi_{k}\times(a_{k+1}\vec\xi_k+\vec\xi_{k-1}) = \vec\xi_{k}\times\vec\xi_{k-1} = -\vec\xi_{k-1}\times\vec\xi_{k}.
        $$
    
        Quy nạp suy ra
    
        $$
        \vec\xi_{k}\times\vec\xi_{k+1} = (-1)^{k+2}\vec\xi_{k-2}\times\vec\xi_{k-1} = (-1)^{k}.
        $$
    
        Đây chính là công thức sai phân của giản phân $p_{k+1}q_k-p_kq_{k+1}=(-1)^k$.
    -   Diện tích giữa hai bao lồi trên và dưới có thể chia thành một số (có thể vô hạn) tam giác, trong đó các đỉnh của mỗi tam giác lần lượt là $\vec\xi_{k-2}$, $\vec\xi_k$ và $\vec 0$. Diện tích của tam giác như vậy là
    
        $$
        \dfrac12|\vec\xi_{k-2}\times\vec\xi_k| = \dfrac12|\vec\xi_{k-2}\times(a_k\vec\xi_{k-1}+\vec\xi_{k-2})| = \dfrac{a_k}{2}|\vec\xi_{k-2}\times\vec\xi_{k-1}| = \dfrac{a_k}{2}.
        $$
    
        Theo [định lý Pick](../../geometry/pick.md), điều này có nghĩa là nếu đặt $I$ và $B$ lần lượt là số điểm nguyên bên trong và trên biên của tam giác, thì
    
        $$
        I + \dfrac{B}{2} - 1 = \dfrac{a_k}{2}.
        $$
    
        Lại biết trên biên của tam giác đã có sẵn $\{\vec 0\}\cup\{\vec\xi_{k-1,t}:0\le t\le a_k\}$, tổng cộng $a_k+2$ điểm nguyên. Điều này suy ra nhất định phải có $I=0$ và $B=a_k+2$. Do đó, trên cạnh của tam giác không còn điểm nguyên nào khác, và bên trong tam giác cũng không có điểm nguyên nào. Nói cách khác, $q_k$ và $p_k$ nguyên tố cùng nhau, các phân số trung gian là toàn bộ các điểm nguyên trên cạnh nối $\vec\xi_{k-2}$ và $\vec\xi_k$, và mọi điểm nguyên trong góc phần tư thứ nhất đều nằm trong hai bao lồi trên và dưới.

Hai bao lồi trên và dưới thu được như vậy gọi là đa giác Klein. Trong không gian nhiều chiều cũng có thể định nghĩa tương tự, thu được [đa diện Klein](https://en.wikipedia.org/wiki/Klein_polyhedron) (Klein polyhedron), nó có thể mở rộng khái niệm liên phân số lên không gian nhiều chiều.

## Cây của liên phân số

Bài chính: [Cây Stern–Brocot và dãy Farey](./stern-brocot.md)

Cây Stern–Brocot là một [cây tìm kiếm nhị phân](../../ds/bst.md) lưu trữ tất cả các phân số nằm trong khoảng $[0,\infty]$. Liên phân số hữu hạn thực chất mã hóa đường đi từ gốc đến vị trí của một phân số trên cây Stern–Brocot. Nói cách khác, biểu diễn liên phân số $[a_0,a_1,\ldots,a_{n-1},1]$ của số hữu tỷ $x$ có nghĩa là bắt đầu từ gốc cây $\dfrac{1}{1}$, trước tiên cần đi sang nút con phải $a_0$ lần, sau đó đi sang nút con trái $a_1$ lần, luân phiên đổi hướng cho đến khi đi theo một hướng nào đó $a_{n-1}$ lần thì dừng. Cần lưu ý rằng ở đây chỉ được sử dụng biểu diễn liên phân số có tận cùng bằng $1$.

Hiểu biểu diễn liên phân số như đường đi trên cây Stern–Brocot sẽ cho ta thuật toán so sánh độ lớn của hai liên phân số.

???+ example "So sánh độ lớn liên phân số"
    Cho các liên phân số $\alpha=[\alpha_0,\alpha_1,\ldots,\alpha_n]$ và $\beta=[\beta_0,\beta_1,\ldots,\beta_m]$, so sánh độ lớn của chúng.

??? note "Lời giải"
    Trước hết chuyển cả hai biểu diễn liên phân số về dạng có tận cùng bằng $1$. Không mất tính tổng quát, giả sử đề bài đã cho sẵn dạng liên phân số như vậy, tức là $\alpha_n=\beta_m=1$. Vì các vị trí chẵn (chỉ số bắt đầu từ $0$) là số bước đi sang phải, còn các vị trí lẻ là số bước đi sang trái, nên $\alpha<\beta$ khi và chỉ khi so sánh theo [thứ tự từ điển](../../string/basic.md#thứ-tự-từ-điển), ta có
    
    $$
    (\alpha_0,-\alpha_1,\alpha_2,\ldots,(-1)^{n-1}\alpha_{n-1},0,\ldots)<(\beta_0,-\beta_1,\beta_2,\ldots,(-1)^{m-1}\beta_{m-1},0,\ldots).
    $$
    
    So với biểu diễn liên phân số, ta thêm dấu cộng trừ xen kẽ, xóa số $1$ ở cuối, và điền $0$ vào các vị trí còn thiếu độ dài.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/compare.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/compare.py:core"
        ```

???+ example "Điểm trong tốt nhất"
    Với $\dfrac{0}{1}\le\dfrac{p_0}{q_0}<\dfrac{p_1}{q_1}\le\dfrac{1}{0}$, tìm số hữu tỷ $\dfrac{p}{q}$ thỏa mãn $\dfrac{p_0}{q_0}<\dfrac{p}{q}<\dfrac{p_1}{q_1}$ sao cho $(q,p)$ nhỏ nhất.

??? note "Lời giải"
    Vì cây Stern–Brocot vừa là cây tìm kiếm nhị phân của các phân số trong $[0,\infty]$, vừa là [cây Descartes (Cartesian Tree)](../../ds/cartesian-tree.md) của cặp $(q,p)$, nên bài toán gần như có thể chuyển thành tìm LCA (tổ tiên chung gần nhất) của hai điểm trên cây Stern–Brocot. Tuy nhiên, LCA chỉ xử lý được trường hợp đoạn đóng, LCA có thể là chính đầu mút. Để tránh phải biện luận thêm, trước tiên có thể dựng $\dfrac{p_0}{q_0}+\varepsilon$ và $\dfrac{p_1}{q_1}-\varepsilon$, sau đó tính LCA. Khi đã tính được đường đi từ gốc đến nút thông qua liên phân số, LCA chỉ cần lấy đoạn đường đi chung dài nhất là xong.
    
    Để dựng $x\pm\varepsilon$, tại nút $x$ chỉ cần đi sang phải (trái) một lần trước, sau đó đi sang trái (phải) $\infty$ lần là được. Chuyển sang ngôn ngữ liên phân số, với phân số $x=[a_0,a_1,\ldots,a_{n-1},1]$, có thể biết $x\pm\varepsilon$ tất yếu là $[a_0,a_1,\ldots,a_{n-1}+1,\infty]$ và $[a_0,a_1,\ldots,a_{n-1},1,\infty]$, do đó chỉ cần so sánh hai liên phân số này, chọn cái lớn hơn (nhỏ hơn) làm $x\pm\varepsilon$.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/inner-point.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/inner-point.py:core"
        ```

???+ example "[GCJ 2019, Round 2 - New Elements: Part 2](https://github.com/google/coding-competitions-archive/blob/main/codejam/2019/round_2/new_elements_part_2/statement.pdf)"
    Cho $N$ cặp số nguyên dương $(C_i,J_i)$, tìm cặp số nguyên dương $(x,y)$ sao cho $\{C_ix+J_iy\}$ tăng nghiêm ngặt. Trong tất cả các cặp số thỏa mãn yêu cầu, xuất ra cặp có thứ tự từ điển nhỏ nhất.

??? note "Lời giải"
    Đặt $A_i=C_i-C_{i-1}$ và $B_i=J_i-J_{i-1}$. Bài toán chuyển thành tìm $(x,y)$ sao cho mọi $A_ix+B_iy$ đều dương. Các cặp số này có thể chia thành bốn trường hợp:
    
    1.  Trường hợp $A_i,B_i>0$ có thể bỏ qua, vì đã giả thiết $(x,y)>0$;
    2.  Trường hợp $A_i,B_i\le 0$ xuất thẳng «IMPOSSIBLE»;
    3.  Trường hợp $A_i>0,B_i\le 0$ tương đương với ràng buộc $\dfrac{y}{x}<\dfrac{A_i}{-B_i}$;
    4.  Trường hợp $A_i\le 0,B_i>0$ tương đương với ràng buộc $\dfrac{y}{x}>\dfrac{-A_i}{B_i}$.
    
    Do đó, lấy $\dfrac{p_0}{q_0}$ là $\dfrac{-A_i}{B_i}$ lớn nhất trong trường hợp thứ tư, và lấy $\dfrac{p_1}{q_1}$ là $\dfrac{A_i}{-B_i}$ nhỏ nhất trong trường hợp thứ ba. Bài toán gốc trở thành tìm $(q,p)$ có thứ tự từ điển nhỏ nhất sao cho $\dfrac{p_0}{q_0}<\dfrac{p}{q}<\dfrac{p_1}{q_1}$.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/gcj-2019.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/gcj-2019.py:core"
        ```

Muốn tìm hiểu thêm về tính chất và ứng dụng của cây Stern–Brocot, có thể tham khảo trang bài viết chính của nó.

## Biến đổi tuyến tính phân thức

Một khái niệm quan trọng khác liên quan đến liên phân số là cái gọi là biến đổi tuyến tính phân thức.

???+ abstract "Biến đổi tuyến tính phân thức"
    **Biến đổi tuyến tính phân thức** (fractional linear transformation) chỉ hàm số $L:\mathbf R\rightarrow\mathbf R$ sao cho
    
    $$
    L(x) = \dfrac{ax+b}{cx+d},
    $$
    
    trong đó $a,b,c,d\in\mathbf R$ và $ad-bc\neq 0$.

???+ info "Về điều kiện $ad-bc\neq 0$"
    Dễ kiểm tra rằng khi $ad-bc=0$, hàm số có thể không xác định hoặc là hàm hằng.

Biến đổi tuyến tính phân thức có các tính chất sau:

???+ note "Tính chất của biến đổi tuyến tính phân thức"
    Giả sử $L_1,L_2,L_3$ là các biến đổi tuyến tính phân thức, và ký hiệu ma trận tạo bởi các hệ số của $L_i$ là
    
    $$
    M_i=\begin{pmatrix}a_i & b_i \\ c_i & d_i\end{pmatrix},
    $$
    
    khi đó chúng có các tính chất sau:[^pgl2]
    
    1.  Hợp thành $L_1\circ L_2$ và biến đổi nghịch đảo $L_1^{-1}$ của biến đổi tuyến tính phân thức vẫn là biến đổi tuyến tính phân thức, tức là tập hợp tất cả các biến đổi tuyến tính phân thức tạo thành một [nhóm](../algebra/basic.md#nhóm);
    2.  Biến đổi tuyến tính phân thức không đổi khi nhân đồng thời các hệ số với một hằng số khác 0, tức là với mọi $\lambda\neq 0$, nếu $M_2=\lambda M_1$, thì $L_2=L_1$;
    3.  Ma trận hệ số của hợp thành các biến đổi tuyến tính phân thức tương ứng với tích của các ma trận hệ số, tức là nếu $M_1M_2=M_3$, thì $L_1\circ L_2=L_3$;
    4.  Ma trận hệ số của biến đổi nghịch đảo tương ứng với ma trận nghịch đảo của ma trận hệ số, tức là nếu $M_1^{-1}=M_2$, thì $L_1^{-1}=L_2$.

??? note "Chứng minh"
    Ở đây chỉ cung cấp dạng thức của phép hợp thành và biến đổi nghịch đảo của biến đổi tuyến tính phân thức. Sau khi có dạng thức này, mọi tính chất đều dễ dàng kiểm chứng.
    
    Hợp thành của biến đổi tuyến tính phân thức $L_1$ và $L_2$:
    
    $$
    \begin{aligned}
    L_1\circ L_2 &= \dfrac{a_1\dfrac{a_2x+b_2}{c_2x+d_2}+b_1}{c_1\dfrac{a_2x+b_2}{c_2x+d_2}+d_1} = \dfrac{(a_1a_2+b_1c_2)x+(a_1b_2+b_1d_2)}{(c_1a_2+d_1c_2)x+(c_1b_2+d_1d_2)}.
    \end{aligned}
    $$
    
    Biến đổi nghịch đảo của biến đổi tuyến tính phân thức $L_1(x)$:
    
    $$
    y = L_1(x) = \dfrac{a_1x+b_1}{c_1x+d_1} \iff x = L_1^{-1}(y) = \dfrac{d_1y - b_1}{-c_1y + a_1}.
    $$

Liên phân số hữu hạn $[a_0,a_1,\ldots,a_n]$ có thể coi là kết quả của việc hợp thành một loạt các biến đổi tuyến tính phân thức. Đặt

$$
L_i(x) = \dfrac{a_ix+1}{x} = [a_i,x]. 
$$

Khi đó, liên phân số hữu hạn là

$$
[a_0,a_1,\ldots,a_n] = L_0\circ L_1\circ\cdots\circ L_n(\infty).
$$

Trong đó, giá trị của biến đổi tuyến tính phân thức $L(x)=\dfrac{ax+b}{cx+d}$ tại $x=\infty$ là $\dfrac{a}{c}$, đây là giá trị giới hạn của hàm số khi $x\rightarrow\pm\infty$.

Với liên phân số tổng quát, giả sử phần dư của số thực $x$ là $r_{k+1}$, tức $x=[a_0,\ldots,a_k,r_{k+1}]$, thì ta có

$$
x = L_0\circ L_1\circ\cdots\circ L_k(r_{k+1}) = \dfrac{p_kr_{k+1}+p_{k-1}}{q_kr_{k+1}+q_{k-1}}.
$$

Điều này đồng thời cũng cho dạng thức của biến đổi tuyến tính phân thức $L_0\circ L_1\circ\cdots\circ L_k$.

Tất nhiên cũng có thể kiểm chứng trực tiếp biểu thức này. Tại điểm ban đầu là

$$
x=\dfrac{x+0}{0x+1}=\dfrac{p_{-1}x+p_{-2}}{q_{-1}x+q_{-2}}.
$$

Tiếp theo, nếu $L_0\circ L_1\circ\cdots\circ L_{k-1}$ có dạng

$$
\dfrac{p_{k-1}x+p_{k-2}}{q_{k-1}x+q_{k-2}},
$$

thì theo công thức hợp thành của biến đổi tuyến tính phân thức, ta có

$$
L_0\circ L_1\circ\cdots\circ L_{k-1}\circ L_k = \dfrac{(p_{k-1}a_k+p_{k-2})x+p_{k-1}}{(q_{k-1}a_k+q_{k-2})x+q_{k-1}} = \dfrac{p_kx+p_{k-1}}{q_kx+q_{k-1}}.
$$

Từ đó có thể thu được dạng thức trên bằng quy nạp. Biến đổi tuyến tính phân thức cũng cung cấp một góc nhìn khác để hiểu công thức truy hồi và điều kiện ban đầu.

???+ example "[DMOPC '19 Contest 7 P4 - Bob and Continued Fractions](https://dmoj.ca/problem/dmopc19c7p4)"
    Cho mảng số nguyên dương $a_1,\ldots,a_n$ và $m$ truy vấn, mỗi truy vấn cho $l\le r$, yêu cầu tính giá trị của $[a_l,\ldots,a_r]$.

??? note "Lời giải"
    Hiểu liên phân số là kết quả của việc hợp thành một dãy các biến đổi tuyến tính phân thức lấy giá trị tại $x=\infty$, chỉ cần có thể truy vấn nhiều lần phép hợp thành của một đoạn biến đổi tuyến tính phân thức là được. Vì mỗi biến đổi tuyến tính phân thức đều có nghịch đảo, nên có thể tiền xử lý mảng cộng dồn (Prefix Sum) rồi dùng phương pháp hiệu để truy vấn, độ phức tạp là $O(n+m)$; nếu cần chỉnh sửa, cũng có thể dùng các cấu trúc như cây phân đoạn (Segment Tree) để lưu trữ.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/flt-presum.cpp"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/flt-presum.py"
        ```

### Bốn phép toán cơ bản của liên phân số

Sử dụng biến đổi tuyến tính phân thức, có thể thực hiện bốn phép toán cơ bản trên liên phân số. Thuật toán này được Gosper đề xuất đầu tiên.

Nền tảng của thuật toán là tính biến đổi tuyến tính phân thức của liên phân số. Mục này lấy liên phân số hữu hạn làm ví dụ, nhưng vì thuật toán mỗi lần xuất ra một chữ số chỉ cần đọc vào hữu hạn hạng tử của liên phân số, nên nó cũng áp dụng được cho liên phân số vô hạn, và có thể tính đến độ chính xác tùy ý. Kết hợp với thuật toán so sánh liên phân số ở phần trước, có thể so sánh chính xác sự chênh lệch giữa các số thực với độ chính xác tùy ý.

???+ example "Biến đổi tuyến tính phân thức của liên phân số"
    Cho biến đổi tuyến tính phân thức $L(x)=\dfrac{ax+b}{cx+d}$ và liên phân số $\alpha=[\alpha_0,\alpha_1,\ldots,\alpha_n]$, tìm biểu diễn liên phân số $[\beta_0,\beta_1,\ldots,\beta_m]$ của $\beta=L(\alpha)$.

??? note "Lời giải"
    Ý tưởng cơ bản của thuật toán là xác định từng giá trị $\beta_i$ một. Ký hiệu
    
    $$
    L_\gamma(x) = \gamma+\dfrac{1}{x} = \dfrac{\gamma x+1}{x}.
    $$
    
    Vì liên phân số
    
    $$
    L(\alpha) = L\circ L_{\alpha_0}\circ L_{\alpha_1}\circ\cdots\circ L_{\alpha_n}(\infty),
    $$
    
    nên có thể hợp thành dần $L$ với $L_{\alpha_k}$ để tính giá trị của $L(\alpha)$. Tuy nhiên, nếu muốn thu được biểu diễn liên phân số của $L(\alpha)$, thì không cần tính hoàn toàn giá trị của $L(\alpha)$ rồi mới tìm biểu diễn liên phân số. Có thể xác định giá trị của $\beta_0,\beta_1,\ldots$ ngay trong quá trình hợp thành $L_{\alpha_i}$.
    
    Ví dụ, giả sử hiện tại đã tính đến
    
    $$
    L\circ L_{\alpha_0}\circ L_{\alpha_1}\circ\cdots\circ L_{\alpha_k}(x) = \dfrac{a_kx+b_k}{c_kx+d_k}
    $$
    
    và $c_k,d_k$ cùng dấu. Khi đó, $L\circ L_{\alpha_0}\circ L_{\alpha_1}\circ\cdots\circ L_{\alpha_k}(x)$ đơn điệu trên $[0,\infty]$, và tất yếu nhận giá trị nằm giữa $\dfrac{a_k}{c_k}$ và $\dfrac{b_k}{d_k}$. Vì vậy, nếu
    
    $$
    \left\lfloor\dfrac{a_k}{c_k}\right\rfloor = \left\lfloor\dfrac{b_k}{d_k}\right\rfloor,
    $$
    
    thì có thể xác định đó chính là phần nguyên $\beta_0$ của $L\circ L_{\alpha_0}\circ L_{\alpha_1}\circ\cdots\circ L_{\alpha_k}(x)$. Lúc này, hợp thành $L_{\beta_0}^{-1}$ vào bên trái sẽ thu được
    
    $$
    L_{\beta_0}^{-1}\circ L\circ L_{\alpha_0}\circ L_{\alpha_1}\circ\cdots\circ L_{\alpha_k}.
    $$
    
    Lúc này, tiếp tục thêm $L_{\alpha_{k+1}},L_{\alpha_{k+2}},\ldots$ sẽ xác định được phần nguyên mới, tức là $\beta_1$. Cứ tính như vậy cho đến khi xác định hết tất cả các giá trị $\beta_j$.
    
    Thuật toán yêu cầu $c$ và $d$ cùng dấu là để đảm bảo điểm gián đoạn của hàm số không nằm trong phạm vi $[0,\infty]$. Điều này luôn thực hiện được, vì định nghĩa của liên phân số đơn giản yêu cầu các hệ số (ngoài $\alpha_0$) đều là số nguyên dương. Từ đó có thể chứng minh rằng chắc chắn sau hữu hạn bước sẽ đạt được $c$ và $d$ cùng dấu, và sau đó sẽ luôn duy trì cùng dấu.
    
    Khi cài đặt cụ thể, chỉ cần duy trì ma trận hệ số của biến đổi tuyến tính phân thức hiện tại $\begin{pmatrix}a&b\\c&d\end{pmatrix}$ và kiểm tra xem $c$ và $d$ có cùng dấu không, cũng như $\dfrac{a}{c}$ và $\dfrac{b}{d}$ có cùng phần nguyên không. Khi hợp thành phải với $L_{\alpha_i}$, ta thu được $\begin{pmatrix}a\alpha_i+b&a\\ c\alpha_i+d&c\end{pmatrix}$. Nếu phần nguyên của cả hai giống nhau và bằng $\beta_j$, thì thêm $\beta_j$ vào liên phân số kết quả, đồng thời hợp thành trái với $L_{\beta_j}^{-1}$, điều này tương đương với việc tính $\begin{pmatrix}c&d\\ a\bmod c & b \bmod d \end{pmatrix}$.

Biến đổi tuyến tính phân thức của liên phân số đã có thể dùng để tính các phép toán bốn phép tính cơ bản giữa phân số và liên phân số:

$$
\dfrac{p}{q}\pm x = \dfrac{\pm qx+p}{0x+q},\ \dfrac{p}{q}x = \dfrac{px+0}{0x+q},\ \frac{p}{q}/x = \dfrac{0x+p}{qx+0}.
$$

Đối với bốn phép toán cơ bản giữa các liên phân số tổng quát với nhau, cần dùng đến biến đổi song tuyến tính phân thức:

$$
x+y = \dfrac{0xy+x+y+0}{0xy+0x+0y+1},\ xy = \dfrac{1xy+0x+0y+0}{0xy+0x+0y+1},\ \dfrac{x}{y} = \dfrac{0xy+x+0y+0}{0xy+0x+y+0}.
$$

???+ example "Biến đổi song tuyến tính phân thức của liên phân số"
    Cho biến đổi song tuyến tính phân thức $L(x,y)=\dfrac{axy+bx+cy+d}{exy+fx+gy+h}$ cùng các liên phân số $\alpha=[\alpha_0,\alpha_1,\ldots,\alpha_n]$ và $\beta=[\beta_0,\beta_1,\ldots,\beta_m]$, tìm biểu diễn liên phân số $[\gamma_0,\gamma_1,\ldots,\gamma_\ell]$ của $\gamma=L(\alpha,\beta)$.

??? note "Lời giải"
    Tương tự trường hợp biến đổi tuyến tính phân thức một biến, để xác định phần nguyên chỉ cần đảm bảo phần nguyên của biến đổi tuyến tính phân thức hiện tại trên $(x,y)\in[0,\infty]\times[0,\infty]$ không đổi, tức là $e,f,g,h$ đều cùng dấu, và
    
    $$
    \left\lfloor\dfrac{a}{e}\right\rfloor = \left\lfloor\dfrac{b}{f}\right\rfloor = \left\lfloor\dfrac{c}{g}\right\rfloor = \left\lfloor\dfrac{d}{h}\right\rfloor.
    $$
    
    Phép hợp thành phải cần thay bằng việc tính $L(x,y)\mapsto L(L_{\alpha_i}(x),y)$ và $L(x,y)\mapsto L(x,L_{\beta_j}(y))$, điều này cũng được biểu diễn thành phép biến đổi tuyến tính của các hệ số. Phép hợp thành trái thì hoàn toàn giống với trường hợp một biến, chỉ cần tính phép chia lấy dư là được.
    
    So với trường hợp một biến, trường hợp hai biến cần quyết định xem nên hợp thành $L_{\alpha_i}$ hay $L_{\beta_j}$ trước. Vì thứ tự hợp thành không liên quan đến kết quả cuối cùng, nên có thể tự do chọn thứ tự hợp thành, chẳng hạn hợp thành xen kẽ $L_{\alpha_i}$ và $L_{\beta_j}$. Hoặc áp dụng quy tắc kinh nghiệm, ưu tiên hợp thành chiều có độ chênh lệch tỷ số lớn hơn: nếu $\left|\dfrac{b}{f}-\dfrac{d}{h}\right|>\left|\dfrac{c}{g}-\dfrac{d}{h}\right|$, thì hợp thành $L_{\alpha_i}$ trước; ngược lại, hợp thành $L_{\beta_j}$ trước.

## Liên phân số tuần hoàn

Tương tự khái niệm số thập phân vô hạn tuần hoàn, nếu các hệ số của liên phân số tạo thành chu kỳ lặp lại, thì gọi là liên phân số tuần hoàn.

???+ abstract "Liên phân số tuần hoàn"
    Giả sử liên phân số $x=[a_0,a_1,a_2,\ldots]$, và tồn tại số tự nhiên $K$ cùng số nguyên dương $L$ sao cho với mọi $k\ge K$, đều có $a_k=a_{k+L}$, thì liên phân số $x$ được gọi là **liên phân số tuần hoàn** (periodic continued fraction). Giá trị $L$ nhỏ nhất thỏa mãn điều kiện này được gọi là chu kỳ dương nhỏ nhất của nó, còn dãy $a_{k},\ldots,a_{k+L-1}$ xuất hiện lặp lại trong liên phân số được gọi là chu kỳ (hay phần tuần hoàn) của nó. Sử dụng phần tuần hoàn, liên phân số tuần hoàn có thể viết là $x=[a_0,\ldots,a_{k-1},\overline{a_k,\ldots,a_{k+L-1}}]$. Nếu $K$ có thể lấy bằng $0$, tức là $x=[\overline{a_0,\ldots,a_{L-1}}]$, thì gọi nó là **liên phân số tuần hoàn đơn** (purely periodic continued fraction), ngược lại gọi là **liên phân số tuần hoàn tạp** (eventually periodic continued fraction).

### Số vô tỷ bậc hai

Khái niệm liên quan mật thiết đến liên phân số tuần hoàn là [số vô tỷ bậc hai (thực)](./quadratic.md) (quadratic irrational), tức là nghiệm vô tỷ của phương trình bậc hai hệ số nguyên. Mọi số vô tỷ bậc hai đều có thể biểu diễn dưới dạng

$$
a+b\sqrt D,
$$

trong đó $a,b$ là số hữu tỷ và $D$ là số nguyên dương không chứa thừa số chính phương. Số vô tỷ bậc hai được nhắc đến trong bài viết này mặc định là số thực. Hơn nữa, số liên hợp của $a+b\sqrt D$ là $a-b\sqrt{D}$.

Kết quả của Euler chỉ ra rằng mọi liên phân số tuần hoàn đều là số vô tỷ bậc hai.

???+ note "Định lý (Euler)"
    Mọi liên phân số tuần hoàn đều biểu diễn số vô tỷ bậc hai.

??? note "Chứng minh"
    Với liên phân số tuần hoàn tổng quát $x=[a_0,\ldots,a_{k-1},\overline{a_k,\ldots,a_{k+L-1}}]$, có thể đặt $y=[\overline{a_k,\ldots,a_{k+L-1}}]$, khi đó
    
    $$
    \begin{aligned}
    x&=[a_0,\ldots,a_{k-1},y] = L_0(y),\\
    y&=[a_k,\ldots,a_{k+L-1},y] = L_1(y),
    \end{aligned}
    $$
    
    trong đó $L_0(\cdot)$ và $L_1(\cdot)$ đều là biến đổi tuyến tính phân thức. Do đó, thu được phương trình mà $x$ thỏa mãn:
    
    $$
    x = L_0\circ L_1\circ L_0^{-1}(x). 
    $$
    
    Giả sử biến đổi tuyến tính phân thức $L_0\circ L_1\circ L_0^{-1}(x) = \dfrac{ax+b}{cx+d}$, thì thu được phương trình mà $x$ thỏa mãn:
    
    $$
    cx^2+(d-a)x-b=0.
    $$
    
    Do đó, liên phân số tuần hoàn đều là nghiệm của phương trình bậc hai hệ số nguyên. Lại vì liên phân số vô hạn đều là số vô tỷ, nên liên phân số tuần hoàn đều biểu diễn số vô tỷ bậc hai.

Kết quả của Lagrange chỉ ra điều ngược lại cũng đúng, do đó số vô tỷ bậc hai và liên phân số tuần hoàn là tương đương nhau.

???+ note "Định lý (Lagrange)"
    Số vô tỷ bậc hai có thể biểu diễn thành liên phân số tuần hoàn.

??? note "Chứng minh"
    Ý tưởng là chứng minh phần dư sẽ xuất hiện lặp lại. Giả sử số vô tỷ bậc hai $x$ có thể viết dưới dạng
    
    $$
    x = \dfrac{P_0+\sqrt{D}}{Q_0},
    $$
    
    trong đó $P_0,Q_0,D$ đều là số nguyên và $Q_0\mid D-P_0^2$. Điều này luôn làm được, chẳng hạn số vô tỷ bậc hai $x$ luôn có thể viết thành
    
    $$
    a+b\sqrt{D'} = \dfrac{p_a}{q_a}+\dfrac{p_b}{q_b}\sqrt{D'} = \dfrac{p_aq_b+\sqrt{p_b^2q_a^2D'}}{q_aq_b} = \dfrac{p_aq_aq_b^2+\sqrt{(q_aq_b)^2p_b^2q_a^2D'}}{(q_aq_b)^2},
    $$
    
    rồi đặt $P=p_aq_aq_b^2$, $Q=(q_aq_b)^2$ và $D=Qp_b^2q_a^2D'$ là được (ở đây giả sử $b>0$; nếu $b<0$, chỉ cần đổi dấu đồng thời cả $P$ và $Q$).
    
    Lợi ích của việc viết dưới dạng này là có thể chứng minh mọi phần dư của nó đều có dạng tương tự:
    
    $$
    r_k=\dfrac{P_k+\sqrt D}{Q_k},
    $$
    
    trong đó $P_k,Q_k$ là số nguyên và $Q_k\mid D-P_k^2$. Trong đó, điều kiện $Q_k\mid D-P_k^2$ đảm bảo hệ số đứng trước $\sqrt{D}$ trong tử số của mọi phần dư đều là $1$.
    
    Để thu được dạng của phần dư, có thể dùng quy nạp toán học. Khi $k=0$, hiển nhiên đúng. Giả sử đã có dạng của $r_k$, và đặt $a_k=\lfloor r_k\rfloor$, ta có
    
    $$
    r_k = a_k+\dfrac{1}{r_{k+1}}.
    $$
    
    Giả sử $r_{k+1}$ cũng có dạng tương tự, thay cùng với $r_k$ vào đẳng thức trên, ta có
    
    $$
    \dfrac{P_k+\sqrt D}{Q_k} = a_k + \dfrac{Q_{k+1}}{P_{k+1}+\sqrt{D}} = a_k + \dfrac{Q_{k+1}P_{k+1}-Q_{k+1}\sqrt{D}}{P_{k+1}^2-D}.
    $$
    
    Vì cách biểu diễn số vô tỷ bậc hai thành $a+b\sqrt{D}$ là duy nhất, nên so sánh hệ số hai vế ta thấy
    
    $$
    \dfrac{P_k}{Q_k} = a_k+\dfrac{Q_{k+1}P_{k+1}}{P_{k+1}^2-D},\ \dfrac{1}{Q_k}=-\dfrac{Q_{k+1}}{P_{k+1}^2-D}.
    $$
    
    Thay đẳng thức thứ hai vào đẳng thức thứ nhất có thể giải ra $P_{k+1}$:
    
    $$
    \dfrac{P_k}{Q_k} = a_k-\dfrac{P_{k+1}}{Q_k} \iff P_{k+1} = a_kQ_k-P_k.
    $$
    
    Thay tiếp vào đẳng thức thứ hai, có thể giải ra $Q_{k+1}$:
    
    $$
    Q_{k+1} = \dfrac{D-P_{k+1}^2}{Q_k} = \dfrac{D-(a_kQ_k-P_k)^2}{Q_k} = -a_k^2Q_k+2a_kP_k+\dfrac{D-P_k^2}{Q_k}.
    $$
    
    Theo giả thiết quy nạp, $Q_k\mid D-P_k^2$, nên quả thực $P_{k+1}$ và $Q_{k+1}$ đều là số nguyên, tức là $r_{k+1}$ cũng có dạng như yêu cầu.
    
    Cuối cùng, chứng minh phần dư chỉ có thể nhận hữu hạn giá trị, do đó tất yếu lặp lại. Ở trên đã tìm được phần dư
    
    $$
    \dfrac{P_k+\sqrt{D}}{Q_k} = r_k = -\dfrac{q_{k-2}x-p_{k-2}}{q_{k-1}x-p_{k-1}},
    $$
    
    và với số vô tỷ, luôn có $r_k>1$. Đồng thời, liên hợp của nó
    
    $$
    \dfrac{P_k-\sqrt{D}}{Q_k} = r_k^* = -\dfrac{q_{k-2}x^*-p_{k-2}}{q_{k-1}x^*-p_{k-1}} = -\dfrac{q_{k-2}}{q_{k-1}}\dfrac{x^*-\dfrac{p_{k-2}}{q_{k-2}}}{x^*-\dfrac{p_{k-1}}{q_{k-1}}}
    $$
    
    với $k$ đủ lớn tất yếu nhỏ hơn $0$, bởi vì
    
    $$
    \dfrac{q_{k-2}}{q_{k-1}}>0,\ \lim_{k\rightarrow\infty}\dfrac{x^*-\dfrac{p_{k-2}}{q_{k-2}}}{x^*-\dfrac{p_{k-1}}{q_{k-1}}}=\dfrac{x^*-x}{x^*-x}=1.
    $$
    
    Điều này cho thấy
    
    $$
    \dfrac{2\sqrt{D}}{Q_k} = r_k-r_k^*>1 \iff 0<Q_k\le 2\sqrt{D}.
    $$
    
    Do đó, $Q_k$ chỉ có thể nhận hữu hạn giá trị. Hơn nữa,
    
    $$
    D-P_{k}^2=Q_kQ_{k-1}>0 \iff |P_k|<\sqrt{D},
    $$
    
    nên $P_k$ cũng chỉ có thể nhận hữu hạn giá trị. Vậy phần dư $r_k$ chỉ có hữu hạn giá trị khả dĩ, tất yếu lặp lại trong dãy vô hạn hạng tử.

Chứng minh của định lý cũng cung cấp một công thức truy hồi để tính phần dư của số vô tỷ bậc hai:

???+ note "Công thức truy hồi cho phần dư của số vô tỷ bậc hai"
    Số vô tỷ bậc hai luôn có thể biểu diễn dưới dạng
    
    $$
    x=\dfrac{P_0+\sqrt{D}}{Q_0},
    $$
    
    với $Q_0\mid D-P^2_0$. Trong phần dư
    
    $$
    r_{k}=\dfrac{P_k+\sqrt{D}}{Q_k}
    $$
    
    của nó, $P_k,Q_k$ đều là số nguyên, và thỏa mãn quan hệ truy hồi
    
    $$
    \begin{aligned}
    P_{k+1} &= a_kQ_k-P_k,\\
    Q_{k+1} &= \dfrac{D-P_{k+1}^2}{Q_k}.
    \end{aligned}
    $$

Công thức truy hồi này có thể dùng trực tiếp để tính liên phân số của số vô tỷ bậc hai, và theo chứng minh của định lý, $|P_k|<\sqrt{D}$ và $Q_k\le 2\sqrt{D}$. Độ phức tạp của thuật toán này phụ thuộc vào độ dài chu kỳ, và độ dài chu kỳ có thể chứng minh là $O(\sqrt{D}\log D)$[^period-surd].

???+ example "Số vô tỷ bậc hai"
    Cho số vô tỷ bậc hai $\alpha=\dfrac{x+y\sqrt{n}}{z}$, tìm biểu diễn liên phân số của nó. Trong đó $x,y,z,n\in\mathbf Z$ và $n>0$ không phải số chính phương.

??? note "Lời giải"
    Trước tiên biểu diễn số vô tỷ bậc hai về dạng trên, sau đó dùng công thức truy hồi để tính. Các hạng tử của liên phân số được cho bởi $a_k=\lfloor r_k\rfloor$. Để tìm chu kỳ tuần hoàn, cần lưu chỉ số xuất hiện lần đầu tiên của $(P_k,Q_k)$.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/quadratic-irrational.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/quadratic-irrational.py:core"
        ```

???+ example "[Tavrida NU Akai Contest - Continued Fraction](https://timus.online/problem.aspx?space=1&num=1814)"
    Cho $x$ và $k$, với $x$ không phải số chính phương, $0\le k\le 10^9$. Tìm giản phân thứ $k$ là $x_k$ của $\sqrt{x}$.

??? note "Lời giải"
    Trước tiên dùng thuật toán trên để giải ra chu kỳ của $\sqrt{x}$, biểu diễn phần tuần hoàn thành biến đổi tuyến tính phân thức, sau đó có thể dùng [lũy thừa nhanh](../binary-exponentiation.md) để thu được giá trị của $x_k$. Tất nhiên, đối với phần chưa đi vào chu kỳ và phần chưa đủ một chu kỳ, cần xử lý riêng.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/surd-convergent.cpp"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/surd-convergent.py"
        ```

### Liên phân số tuần hoàn đơn

Số vô tỷ bậc hai là điều kiện cần và đủ để có biểu diễn liên phân số tuần hoàn; phần thảo luận trong mục này sẽ đưa ra điều kiện cần và đủ để một số thực có biểu diễn liên phân số tuần hoàn đơn.

Trước hết, vì liên phân số tuần hoàn đơn có dạng tương tự liên phân số hữu hạn, nên có thể thực hiện thao tác «đảo ngược». Tương tự định lý đảo ngược, giữa biểu diễn liên phân số thu được như vậy và biểu diễn liên phân số ban đầu có mối quan hệ xác định.

???+ note "Định lý (Galois)"
    Với liên phân số tuần hoàn đơn
    
    $$
    x = \left[\overline{a_0,a_1,\ldots,a_{\ell}}\right],
    $$
    
    ký hiệu
    
    $$
    x' = \left[\overline{a_{\ell},\ldots,a_1,a_0}\right].
    $$
    
    Khi đó $x$ và $x'$ là «nghịch đảo đối liên hợp» của nhau, tức là số đối của nghịch đảo của liên hợp của $x$ chính là $x'$.

??? note "Chứng minh"
    Vì không yêu cầu $\ell+1$ là chu kỳ dương nhỏ nhất, nên không mất tính tổng quát giả sử $\ell>0$. Sử dụng định lý đảo ngược ta thấy,
    
    $$
    \begin{aligned}
    \dfrac{p_\ell}{p_{\ell-1}} &= [a_\ell,\ldots,a_1,a_0] = \dfrac{p'_\ell}{q'_\ell},\\
    \dfrac{q_\ell}{q_{\ell-1}} &= [a_\ell,\ldots,a_1] = \dfrac{p'_{\ell-1}}{q'_{\ell-1}}.
    \end{aligned}
    $$
    
    Vì hai vế của đẳng thức đều là phân số tối giản, nên
    
    $$
    p'_\ell = p_\ell,\ q'_\ell = p_{\ell-1},\ p'_{\ell-1}=q_\ell,\ q'_{\ell-1} = q_{\ell-1}.
    $$
    
    Với liên phân số tuần hoàn đơn $x$, phần dư thứ $\ell+1$ của nó chính là $x$, do đó ta có
    
    $$
    x = \dfrac{xp_\ell+p_{\ell-1}}{xq_\ell+q_{\ell-1}}.
    $$
    
    Vì vậy, nó thỏa mãn phương trình bậc hai
    
    $$
    q_\ell x^2+(q_{\ell-1}-p_\ell)x-p_{\ell-1} = 0.
    $$
    
    Tương tự, $x'$ thỏa mãn phương trình bậc hai
    
    $$
    q'_\ell(x')^2+(q'_{\ell-1}-p'_\ell)x'-p'_{\ell-1} = 0.
    $$
    
    Sử dụng quan hệ giữa các hệ số, phương trình này có thể viết thành
    
    $$
    p_{\ell-1}(x')^2+(q_{\ell-1}-p_\ell)x'-q_\ell = 0.
    $$
    
    Đặt $y=-\dfrac{1}{x'}$, khi đó $x$ và $y$ thỏa mãn cùng một phương trình. Tuy nhiên, $x>0>y$, do đó chúng không phải cùng một nghiệm, mà là quan hệ liên hợp của nhau, điều này chứng minh mệnh đề ban đầu.

Galois đã sử dụng quan sát này để tiếp tục đưa ra điều kiện cần và đủ để một số vô tỷ bậc hai có biểu diễn liên phân số tuần hoàn đơn.

???+ note "Định lý (Galois)"
    Số vô tỷ bậc hai $x$ có thể biểu diễn thành liên phân số tuần hoàn đơn khi và chỉ khi $x>1$ và liên hợp của nó thỏa mãn $-1<x^*<0$.

??? note "Chứng minh"
    Nếu $x$ là liên phân số tuần hoàn đơn, thì sử dụng ký hiệu ở trên, ta có $a_0=a_{\ell+1}\ge 1$, do đó $x>1$. Lại vì nghịch đảo đối liên hợp của nó cũng là liên phân số tuần hoàn, nên liên hợp $x^*$ của nó thỏa mãn $-\dfrac{1}{x^*}>1$, tức là $-1<x^*<0$. Điều này chứng minh mọi liên phân số tuần hoàn đơn đều thỏa mãn điều kiện đó.
    
    Ngược lại, giả sử số vô tỷ bậc hai $x>1$ và $-1<x^*<0$. Với phần dư $r_k$ của $x$, có quan hệ truy hồi
    
    $$
    r_k = a_k+\dfrac{1}{r_{k+1}}.
    $$
    
    Hai vế đẳng thức đều là số vô tỷ bậc hai, lấy liên hợp ta thấy
    
    $$
    r_{k}^* = a_k+\dfrac{1}{r_{k+1}^*}.
    $$
    
    Sử dụng quan hệ truy hồi này, có thể chứng minh $-1<r_{k}^*<0$ đúng với mọi $k\ge 0$.
    
    Trước hết, với $k=0$, có $-1<r_0^*=x^*<0$, hiển nhiên đúng. Với $k\ge 0$, theo định nghĩa liên phân số đơn giản và $x>1$ ta thấy $a_k\ge 1$. Do đó, giả sử $-1<r_k^*<0$, ta có
    
    $$
    -1<-\dfrac{1}{a_k}< r_{k+1}^* = \dfrac{1}{r_k^*-a_k} < -\dfrac{1}{1+a_k} < 0.
    $$
    
    Điều này chứng minh bằng quy nạp rằng $-1<r_{k}^*<0$ đúng với mọi $k\ge 0$. Do đó, ta có
    
    $$
    a_k = -\dfrac{1}{r_{k+1}^*}+r_k^* = \left\lfloor-\dfrac{1}{r_{k+1}^*}\right\rfloor.
    $$
    
    Vì số vô tỷ bậc hai nhất định là liên phân số tuần hoàn, nên tồn tại số nguyên dương $L$ và ít nhất một $k$ đủ lớn nào đó sao cho $r_{k}=r_{k+L}$. Tuy nhiên, lúc này tất yếu cũng có
    
    $$
    a_{k-1} = \left\lfloor-\dfrac{1}{r_{k}^*}\right\rfloor = \left\lfloor-\dfrac{1}{r_{k+L}^*}\right\rfloor = a_{k+L-1}.
    $$
    
    Do đó,
    
    $$
    r_{k-1} = a_{k-1}+\dfrac{1}{r_k} = a_{k+L-1}+\dfrac{1}{r_{k+L}} = r_{k+L-1}.
    $$
    
    Điều này có nghĩa là giá trị $k$ nhỏ nhất có thể làm cho $r_{k}=r_{k+L}$ đúng tất yếu phải là $0$. Nói cách khác, $x$ có thể biểu diễn thành liên phân số tuần hoàn đơn.

Định lý Galois tiết lộ quy luật biểu diễn liên phân số của căn bậc hai thuần túy (pure quadratic surd) — tức là số vô tỷ bậc hai có dạng $\sqrt{r}$.

???+ note "Hệ quả"
    Với số hữu tỷ $r>1$, nếu $\sqrt{r}$ là số vô tỷ, thì
    
    $$
    \sqrt{r} = [\lfloor\sqrt{r}\rfloor,\overline{a_1,\ldots,a_{\ell},2\lfloor\sqrt{r}\rfloor}],
    $$
    
    và với mọi $1\le k\le\ell$, đều có $a_k = a_{\ell+1-k}$.

??? note "Chứng minh"
    Với số vô tỷ bậc hai $\sqrt{r}$, vì $\lfloor\sqrt{r}\rfloor+\sqrt{r}>1$ và $-1<\lfloor\sqrt{r}\rfloor-\sqrt{r}<0$, nên $\lfloor\sqrt{r}\rfloor+\sqrt{r}$ là liên phân số tuần hoàn đơn:
    
    $$
    \lfloor\sqrt{r}\rfloor+\sqrt{r} = [\overline{2\lfloor\sqrt{r}\rfloor,a_1,\ldots,a_\ell}].
    $$
    
    Theo định lý trên, nghịch đảo đối liên hợp của nó có dạng
    
    $$
    \dfrac{1}{\sqrt{r}-\lfloor\sqrt{r}\rfloor} = [\overline{a_\ell,\ldots,a_1,2\lfloor\sqrt{r}\rfloor}].
    $$
    
    Sử dụng tính chất cơ bản của liên phân số ta thấy
    
    $$
    \sqrt{r}=\lfloor\sqrt{r}\rfloor+\dfrac{1}{\dfrac{1}{\sqrt{r}-\lfloor\sqrt{r}\rfloor}}=[\lfloor\sqrt{r}\rfloor,\overline{a_\ell,\ldots,a_1,2\lfloor\sqrt{r}\rfloor}].
    $$
    
    Tuy nhiên, lại từ biểu diễn liên phân số của $\lfloor\sqrt{r}\rfloor+\sqrt{r}$ ta thấy
    
    $$
    \sqrt{r} = -\lfloor\sqrt{r}\rfloor+\left(\lfloor\sqrt{r}\rfloor+\sqrt{r}\right) = [\lfloor\sqrt{r}\rfloor,\overline{a_1,\ldots,a_\ell,2\lfloor\sqrt{r}\rfloor}].
    $$
    
    Vì biểu diễn liên phân số của số vô tỷ là duy nhất, nên so sánh các hệ số ở giữa ta biết được $a_k=a_{\ell+1-k}$ đúng với mọi $1\le k\le\ell$.

??? example "Ví dụ: Khai triển liên phân số của $\sqrt{74}$"
    Liên phân số của $\sqrt{74}$ có thể tính như sau: (ở đây chỉ nhằm mục đích minh họa, khi lập trình tính toán nên sử dụng thuật toán đệ quy đã đề cập ở phần trước)
    
    $$
    \begin{aligned}
    \sqrt{74}&=8+(-8)+\sqrt{74}=\left[8,\frac{8+\sqrt{74}}{10}\right]\\
    &=\left[8,1+\frac{-2+\sqrt{74}}{10}\right]=\left[8,1,\frac{2+\sqrt{74}}{7}\right]\\
    &=\left[8,1,1+\frac{-5+\sqrt{74}}{7}\right]=\left[8,1,1,\frac{5+\sqrt{74}}{7}\right]\\
    &=\left[8,1,1,1+\frac{-2+\sqrt{74}}{7}\right]=\left[8,1,1,1,\frac{2+\sqrt{74}}{10}\right]\\
    &=\left[8,1,1,1,1+\frac{-8+\sqrt{74}}{10}\right]=\left[8,1,1,1,1,8+\sqrt{74}\right]\\
    &=\left[8,1,1,1,1,16+(-8)+\sqrt{74}\right]=\left[8,\overline{1,1,1,1,16}\right]
    \end{aligned}
    $$
    
    Các phần dư lần lượt là:
    
    $$
    \begin{alignedat}{3}
    r_1&=\frac{8+\sqrt{74}}{10}&&=\left[\overline{1,1,1,1,16}\right]\\
    r_2&=\frac{2+\sqrt{74}}{7}&&=\left[\overline{1,1,1,16,1}\right]\\
    r_3&=\frac{5+\sqrt{74}}{7}&&=\left[\overline{1,1,16,1,1}\right]\\
    r_4&=\frac{2+\sqrt{74}}{10}&&=\left[\overline{1,16,1,1,1}\right]\\
    r_5&=8+\sqrt{74}&&=\left[\overline{16,1,1,1,1}\right]
    \end{alignedat}
    $$
    
    Theo kết luận của Galois, phần tuần hoàn của các phần dư $r_k$ và $r_{L+1-k}$ ngược nhau hoàn toàn, do đó là nghịch đảo đối liên hợp của nhau. Nếu độ dài chu kỳ $L$ của $\sqrt{D}$ là số lẻ, thì hạng tử ở chính giữa sẽ là nghịch đảo đối liên hợp của chính nó; nếu độ dài chu kỳ $L$ là số chẵn, sẽ không tồn tại hạng tử như vậy. Thảo luận ở mục phương trình Pell sẽ chỉ ra rằng tính chẵn lẻ của độ dài chu kỳ sẽ quyết định phương trình $x^2-Dy^2=-1$ có nghiệm hay không.

Khai triển liên phân số của số vô tỷ bậc hai $\sqrt{D}$ chủ yếu được ứng dụng trong việc giải [phương trình Pell](./pell-equation.md).

## Bài tập ví dụ

Sau khi nắm vững các khái niệm cơ bản, cần nghiên cứu một số bài tập ví dụ cụ thể để hiểu cách ứng dụng phương pháp liên phân số trong lập trình thi đấu.

???+ example "Bao lồi dưới đường thẳng"
    Cho $r=[a_0,a_1,\ldots,a_n]$, tìm bao lồi của tập hợp các điểm nguyên $(x,y)$ thỏa mãn $0\le x\le N$ và $0\le y\le rx$.

??? note "Lời giải"
    Đối với tập không bị chặn $x\ge 0$, bao lồi trên chính là bản thân đường thẳng $y=rx$. Tuy nhiên, như hình dưới đây, nếu yêu cầu thêm $x\le N$, thì bao lồi trên cuối cùng sẽ lệch khỏi đường thẳng.
    
    ![](./images/lattice-hull.svg)
    
    Bắt đầu từ $(0,0)$, có thể tìm lần lượt từ trái sang phải tất cả các điểm nguyên của bao lồi trên. Giả sử điểm nguyên cuối cùng của bao lồi trên đã tìm được hiện tại là $(x,y)$. Bây giờ cần tìm điểm nguyên tiếp theo $(x',y')$. Đỉnh $(x',y')$ nằm ở phía trên bên phải của $(x,y)$, ký hiệu $(\Delta x,\Delta y)=(x'-x,y'-y)$ là hiệu giữa hai điểm. Khi đó, tất yếu có
    
    $$
    0<\Delta x\le N-x,\ 0\le \Delta y\le r\Delta x.
    $$
    
    Bất đẳng thức thứ hai đúng vì điều kiện $\Delta y>r\Delta x$ mâu thuẫn với việc $(x,y)$ đã nằm trên bao lồi trên. Quan sát các điều kiện mà $(\Delta x,\Delta y)$ cần thỏa mãn, với các điểm $(x,y)$ khác nhau, chỉ có cận trên của $\Delta x$ thay đổi. Do đó, chỉ cần giải được bài toán con này, ta có thể tìm đệ quy được tất cả các điểm nguyên của bài toán gốc.
    
    Tiếp theo, xét cách giải bài toán con. So với bài toán gốc, bài toán con tương đương với việc sửa cận trên của $x$ thành $N'$, và tìm điểm nguyên đầu tiên kề với gốc tọa độ trên bao lồi trên. Ký hiệu nghiệm của bài toán con là $(q,p)$. Khi đó, $p$ và $q$ tất yếu nguyên tố cùng nhau (nếu không thì không phải điểm nguyên đầu tiên), và hệ số góc $\dfrac{p}{q}$ của đường thẳng nối với gốc tọa độ là lớn nhất trong tất cả các điểm nguyên nằm dưới đường thẳng $y=rx$ có hoành độ không vượt quá $N'$ (nếu không thì không nằm trên bao lồi). Kết hợp với [Giải thích hình học](#giải-thích-hình-học) ở trên, điểm $(x,y)$ như vậy tất yếu tương ứng với một phân số trung gian dưới của $r$. Vì phân số trung gian dưới có mẫu số càng lớn thì càng gần $r$, nên nghiệm $(q,p)$ của bài toán con tương ứng với phân số trung gian dưới có mẫu số lớn nhất trong tất cả các phân số trung gian dưới có mẫu số không vượt quá $N'$.
    
    Tất nhiên, khi giải thực tế, không cần phải tìm lại phân số trung gian dưới như vậy cho mỗi bài toán con. Trước tiên nên tìm tất cả các giản phân, điều này tương đương với việc cung cấp phương pháp duyệt qua toàn bộ các phân số trung gian dưới. Sau đó duyệt các phân số trung gian dưới theo thứ tự mẫu số từ lớn đến nhỏ, mỗi lần đều thử cộng nó vào điểm nguyên trước đó $(x,y)$ cho đến khi không thể cộng thêm được nữa mới tiếp tục thử phân số trung gian dưới tiếp theo.
    
    Ở đây có một số tối ưu hóa hiển nhiên. Trước hết, với phân số trung gian dưới $(q,p)$, tất yếu tồn tại $k$ lẻ và $0\le t<a_{k+1}$ sao cho $(q,p)=(q_{k-1},p_{k-1})+t(q_k,p_k)$. Chỉ cần tìm $t$ lớn nhất sao cho $q_{k-1}+tq_k+x\le N$ được thỏa mãn là được, tức là $t=\left\lfloor\dfrac{N-q_{k-1}-x}{q_k}\right\rfloor$. Không cần lo lắng $t$ vượt quá giới hạn, vì giản phân dưới lớn hơn $(q_{k+1},p_{k+1})$ đã được cộng xong rồi. Và mỗi khi xác định số lần cộng, chỉ cần tính trực tiếp $\left\lfloor\dfrac{N-x}{q}\right\rfloor$ là được, không cần phải thử từng cái một.
    
    Độ phức tạp của thuật toán sau khi tối ưu là $O(n)$. Mặc dù số điểm nguyên tương ứng với các phân số trung gian dưới có thể rất nhiều, nhưng số lần thực sự trở thành bước tăng (increment) lại không nhiều. Dưới đây sẽ chỉ ra rằng trong tất cả các phân số trung gian dưới $(q,p)=(q_{k-1},p_{k-1})+t(q_k,p_k)$ với $0\le t<a_{k+1}$, xuất hiện tối đa hai bước tăng. Giả sử trong các phân số trung gian dưới này quả thực xuất hiện bước tăng, thì lúc này tất yếu có $q_{k-1}\le N-x<q_{k+1}$. Đặt $t=\left\lfloor\dfrac{N-q_{k-1}-x}{q_k}\right\rfloor$. Nếu $t=0$, thì bước tăng sẽ có $\Delta x=q_{k-1}$, do đó sau khi cộng bước tăng xong, sẽ có $N-x'<q_{k-1}$, không thể xuất hiện bước tăng mới trong các phân số trung gian dưới này nữa; nếu $t>0$, thì sau khi cộng bước tăng xong, tất yếu có $N-x'=(N-q_{k-1}-x)\bmod q_k<q_k$, ngay cả khi vẫn còn xuất hiện bước tăng mới trong cùng đoạn phân số trung gian dưới này, lần sau cũng chỉ có thể là $t'=0$. Do đó, trong một đoạn phân số trung gian dưới như vậy, chỉ có thể xuất hiện tối đa hai bước tăng. Điều này chứng tỏ tổng độ phức tạp thời gian là $O(n)$.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/hull-under-line.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/hull-under-line.py:core"
        ```

???+ example "[Timus - Crime and Punishment](https://timus.online/problem.aspx?space=1&num=1430)"
    Cho các số nguyên dương $A,B,N \le 2\times 10^9$, tìm $x,y\ge 0$ sao cho $Ax+By\le N$ và $Ax+By$ lớn nhất có thể.

??? note "Lời giải"
    Bài toán này có một lời giải với độ phức tạp $O(\sqrt N)$: không mất tính tổng quát giả sử $A\ge B$, vì $A(B+x)+By=Ax+B(A+y)$, nên chỉ cần tìm kiếm đáp án trong $x\le\min\{N/A, B\}$ là được. Cách này đủ để vượt qua bài toán này. Tuy nhiên, nếu áp dụng phương pháp liên phân số, thì độ phức tạp thời gian có thể giảm xuống còn $O(\log N)$.
    
    Để thuận tiện cho việc thảo luận, trước tiên đổi dấu của $x$ thông qua phép thế $x\mapsto\left\lfloor N/A\right\rfloor-x$. Đặt $C=N\bmod A$ và $M=\left\lfloor N/A\right\rfloor$, khi đó bài toán gốc chuyển thành tìm $(x,y)$ tối ưu dưới điều kiện $0\le x\le M$ và $By-Ax\le C$ sao cho $By-Ax$ lớn nhất. Với mỗi $x$ cố định, giá trị $y$ tối ưu là $\left\lfloor\dfrac{Ax+C}{B}\right\rfloor$.
    
    Tiếp theo sẽ chỉ ra rằng bài toán này có cách giải tương tự bài tập ví dụ trước. Tuy nhiên, khác với việc sử dụng phân số trung gian dưới để lệch khỏi đường thẳng ở bài trước, bài này cần sử dụng phân số trung gian trên để tiến gần tới đường thẳng. Cụ thể, giá trị $C-(By-Ax)$ tỷ lệ thuận với khoảng cách từ điểm $(x,y)$ đến đường thẳng $By-Ax=C$. Để tối đa hóa $By-Ax$, tương đương với việc tối thiểu hóa khoảng cách này. Mục tiêu của thuật toán là tìm điểm nguyên khả dĩ nằm phía dưới đường thẳng $By-Ax=C$ và gần nó nhất. Ý tưởng của thuật toán là bắt đầu từ điểm tận cùng bên trái, tìm kiếm dọc theo bao lồi trên của các điểm nguyên này, thu hẹp dần khoảng cách tới đường thẳng cho đến khi thu được nghiệm tối ưu.
    
    Trong hệ tọa độ $(x,y)$, thuật toán xuất phát từ $(0,\lfloor C/B\rfloor)$, tìm kiếm đệ quy và cộng thêm bước tăng tối ưu $(\Delta x,\Delta y)$, đồng thời đảm bảo điểm sau khi cộng gần đường thẳng $By-Ax=C$ hơn so với trước, nhưng không được vượt sang phía bên kia của đường thẳng, cũng không được làm hoành độ lớn hơn $M$. Giả sử điểm đã có là $(x,y)$, khi đó điều kiện mà bước tăng $(\Delta x,\Delta y)$ cần thỏa mãn chính là
    
    $$
    0<B\Delta y-A\Delta x\le C-(By-Ax),\ 0<\Delta x\le M-x.
    $$
    
    Theo ý tưởng tìm kiếm dọc theo bao lồi dưới, chỉ cần tìm điểm có $\Delta x$ nhỏ nhất trong các điểm thỏa mãn những điều kiện này là được. Viết lại bất đẳng thức thứ nhất thành
    
    $$
    \Delta y \le \dfrac{A}{B}\Delta x+\dfrac{C-(By-Ax)}{B}.
    $$
    
    Kết hợp với [Giải thích hình học](#giải-thích-hình-học) ở trên, chỉ cần số hạng hằng số phía sau nhỏ hơn $1$, thì trong các điểm nguyên $(\Delta x,\Delta y)$ thỏa mãn bất đẳng thức này, điểm có hoành độ nhỏ nhất nhất định tương ứng với một phân số trung gian trên nào đó. Điều này là vì nó là phân số xấp xỉ một số thực từ phía trên tốt nhất trong tất cả các phân số có mẫu số không vượt quá mẫu số của nó, và điều đó chỉ có thể là phân số trung gian trên. Và mỗi lần sau khi cộng thêm bước tăng, đều làm cho cận trên của $\Delta y$ trở nên chặt hơn, điều này có nghĩa là phải khảo sát phân số trung gian trên có mẫu số lớn hơn.
    
    Làm theo ý tưởng của bài tập ví dụ trước. Khảo sát tất cả các phân số trung gian trên theo thứ tự mẫu số từ nhỏ đến lớn; nếu tìm được phân số trung gian trên có cả hoành độ và tung độ đều không vượt quá giới hạn, thì cộng vào và cập nhật cận trên tương ứng. Khi đã cộng xong tất cả các phân số trung gian trên khả dĩ, kết quả thu được chính là nghiệm tối ưu. So với bài trước, bài toán này cần đồng thời đảm bảo cả hoành độ và tung độ đều không vượt giới hạn, cần đặc biệt lưu ý. Dựa trên lập luận tương tự bài tập ví dụ trước, nhưng lần này dùng $B\Delta y-A\Delta x$ thay cho $\Delta x$ trước đó, có thể chứng minh độ phức tạp của thuật toán này là $O(\log\min\{A,B\})$.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/closest-dio.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/closest-dio.py:core"
        ```

???+ example "[June Challenge 2017 - Euler Sum](https://www.codechef.com/problems/ES)"
    Tính giá trị của $\sum\limits_{x=1}^N \lfloor \mathrm{e}x \rfloor$, trong đó $\mathrm{e}$ là cơ số của logarit tự nhiên.
    
    Gợi ý: $\mathrm{e} = [2,1,2,1,1,4,1,1,6,1,\ldots,1,2n,1, \ldots]$.[^continued-fraction-of-e]

??? note "Lời giải"
    Tổng này bằng số điểm nguyên trong tập hợp $\{(x,y):1\le x\le N,1\le y\le\mathrm{e}x\}$. Sau khi dựng xong bao lồi của các điểm nguyên nằm dưới đường thẳng $y=\mathrm{e}x$, có thể dùng [định lý Pick](../../geometry/pick.md) để tính số điểm nguyên. Độ phức tạp thời gian là $O(\log N)$.
    
    Đề bài gốc yêu cầu $N \le 10^{4000}$. Đoạn mã C++ ở đây chỉ mang tính minh họa, chưa cài đặt lớp tính toán số nguyên lớn.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/sum-floor.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/sum-floor.py:core"
        ```

???+ example "[NAIPC 2019 - It's a Mod, Mod, Mod, Mod World](https://open.kattis.com/problems/itsamodmodmodmodworld)"
    Cho các số nguyên dương $p,q,n$, tính giá trị của $\sum\limits_{i=1}^n [pi \bmod q]$.

??? note "Lời giải"
    Vì tổng có thể biến đổi thành
    
    $$
    \sum_{i=1}^n [pi \bmod q] 
    =\sum_{i=1}^n\left(pi - q\left\lfloor\dfrac{pi}{q}\right\rfloor\right) = \dfrac{pn(n+1)}{2} - q\sum_{i=1}^n\left\lfloor\dfrac{p}{q}i\right\rfloor,
    $$
    
    bài toán này có thể quy về bài toán trước, chỉ cần thay $\mathrm{e}$ bằng $\dfrac{p}{q}$ là được. Độ phức tạp thời gian cho một lần truy vấn là $O(\log\min\{p,q\})$.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/mod-mod-mod.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/mod-mod-mod.py:core"
        ```

???+ example "[Library Checker - Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear)"
    Cho các số nguyên dương $N,M,A,B$, tính giá trị của $\displaystyle\sum_{i=0}^{N-1} \left\lfloor \dfrac{A \cdot i + B}{M} \right\rfloor$.

??? note "Lời giải"
    Đây là bài toán phức tạp nhất tính đến hiện tại. Nó có thể tính bằng [thuật toán tựa Euclid](./euclidean.md). Ở đây đưa ra thuật toán dựa trên liên phân số, độ phức tạp thời gian là $O(\log\min\{A,M\})$.
    
    Có thể dựng bao lồi của toàn bộ các điểm nguyên nằm dưới đường thẳng $y=\dfrac{Ax+B}{M}$ và thỏa mãn $0\le x< N$, rồi dùng định lý Pick để tính số điểm nguyên. Trước đó đã giải quyết trường hợp $B=0$. Đối với trường hợp tổng quát, có thể chia làm hai bước. Trước tiên thêm phân số trung gian trên để tiến dần lại gần đường thẳng (tức bài tập ví dụ thứ hai) cho đến khi tìm được điểm gần đường thẳng nhất, sau đó thêm phân số trung gian dưới để tiến dần ra xa đường thẳng (tức bài tập ví dụ thứ nhất).
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/sum-floor-axbc.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/sum-floor-axbc.py:core"
        ```

???+ example "[OKC 2 - From Modular to Rational](https://codeforces.com/gym/102354/problem/I)"
    Có một số hữu tỷ chưa biết $\dfrac{p}{q}$ với $1\le p, q\le 10^9$, có thể hỏi giá trị của $pq^{-1}$ sau khi lấy modulo theo một số nguyên tố $m\in[10^9,10^{12}]$. Hãy xác định giá trị của $p$ và $q$ trong không quá 10 lần hỏi.
    
    Bài toán này tương đương với việc tìm $x$ trong $[1,n]$ sao cho $rx\bmod m$ nhỏ nhất, trong đó $r$ là kết quả của $pq^{-1}$ modulo $m$, và $n=10^9$.

??? note "Lời giải"
    Theo [Định lý số dư Trung Hoa](./crt.md), việc hỏi kết quả lấy modulo theo nhiều số nguyên tố tương đương với việc hỏi kết quả lấy modulo theo tích của các số nguyên tố đó. Do đó, bài toán này có thể coi là hỏi kết quả của phân số sau khi lấy modulo theo một modulo $m$ đủ lớn, yêu cầu xác định tử số và mẫu số của phân số.
    
    Với một modulo $m$ nào đó, cặp số $(p,q)$ thỏa mãn $qr\equiv p\pmod m$ có thể không duy nhất. Giả sử cả $(p_1,q_1)$ và $(p_2,q_2)$ đều thỏa mãn đồng dư thức này, thì tất yếu có $(p_1q_2-p_2q_1)r\equiv 0\pmod m$. Theo cách tạo $r$, ta biết $r$ nguyên tố cùng nhau với $m$, nên $p_1q_2-p_2q_1\equiv 0\pmod m$, tức là $m\mid(p_1q_2-p_2q_1)$. Nếu $p_1q_2-p_2q_1$ khác 0, thì giá trị tuyệt đối của nó ít nhất phải là $m$. Đề bài giới hạn $p,q\in[1,10^9]$, điều này có nghĩa là hiệu số này không vượt quá $10^{18}$, do đó chỉ cần lấy $m>10^{18}$ là có thể đảm bảo $(p,q)$ tìm được là duy nhất.
    
    Bài toán bây giờ quy về: cho modulo $m$ và số dư $r$, tìm cặp số nguyên dương $(p,q)$ không vượt quá $n$ sao cho $qr\equiv p\pmod m$. Trong trường hợp đã biết nghiệm như vậy là duy nhất, thực chất chỉ cần tìm $q\in[1,n]$ sao cho $qr\bmod m$ nhỏ nhất là được, vì lúc này có duy nhất một $q$ sao cho số dư không vượt quá $n$. Đây chính là phát biểu tương đương đã nhắc đến ở trên.
    
    Trong hệ tọa độ phẳng $(q,k)$, điều này tương đương với việc tìm điểm nguyên nằm dưới đường thẳng $qr-km=0$ và gần nó nhất khi $q\in[1,n]$, vì số dư $qr\bmod m$ tỷ lệ thuận với khoảng cách từ điểm nguyên đến đường thẳng. Kết hợp với [Giải thích hình học](#giải-thích-hình-học) ở trên, điểm nguyên như vậy tất yếu tương ứng với một phân số trung gian dưới nào đó của phân số hữu tỷ $\dfrac{r}{m}$. Độ phức tạp thuật toán là $O(\log\min\{r,m\})$.
    
    === "C++"
        ```cpp
        --8<-- "docs/math/code/continued-fraction/recover-fraction.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/continued-fraction/recover-fraction.py:core"
        ```

## Bài tập tự luyện

-   [UVa OJ - Continued Fractions](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=775)
-   [ProjectEuler+ #64: Odd period square roots](https://www.hackerrank.com/contests/projecteuler/challenges/euler064/problem)
-   [「LibreOJ NOI Round #2」单枪匹马](https://loj.ac/p/573)
-   [Codeforces Round #184 (Div. 2) - Continued Fractions](https://codeforces.com/contest/305/problem/B)
-   [Codeforces Round #201 (Div. 1) - Doodle Jump](https://codeforces.com/contest/346/problem/E)
-   [Codeforces Round #325 (Div. 1) - Alice, Bob, Oranges and Apples](https://codeforces.com/contest/585/problem/C)
-   [POJ Founder Monthly Contest 2008.03.16 - A Modular Arithmetic Challenge](http://poj.org/problem?id=3530)
-   [2019 Multi-University Training Contest 5 - fraction](http://acm.hdu.edu.cn/showproblem.php?pid=6624)
-   [SnackDown 2019 Elimination Round - Election Bait](https://www.codechef.com/SNCKEL19/problems/EBAIT)
-   [Luogu P5179. Fraction](https://www.luogu.com.cn/problem/P5179)
-   [Luogu P7739. \[NOI2021\] 密码箱](https://www.luogu.com.cn/problem/P7739)

## Tài liệu tham khảo và đọc thêm

-   Hardy, G. H., Wright, E. M., Heath-Brown, R., & Silverman, J. (2008). An Introduction to the Theory of Numbers. Oxford Mathematics.
-   Chu Nghiêu Thần, Vương Liên Tường《Dẫn luận Xấp xỉ Diophantine》(*丢番图逼近引论*)
-   [Blog của FatFish - Nhập môn Liên phân số](https://chaoli.club/index.php/2756)
-   [Simple continued fraction - Wikipedia](https://en.wikipedia.org/wiki/Simple_continued_fraction)
-   [Periodic continued fraction - Wikipedia](https://en.wikipedia.org/wiki/Periodic_continued_fraction)
-   [Gosper's original notes on continued fraction arithmetic algorithms](https://perl.plover.com/yak/cftalk/INFO/gosper.txt)
-   [Understanding Bill Gosper's continued fraction arithmetic (implemented in Python)](https://hsinhaoyu.github.io/cont_frac/)

**Nội dung chính của trang này được dịch từ bài viết [Continued fractions](https://cp-algorithms.com/algebra/continued-fractions.html), theo giấy phép bản quyền CC-BY-SA 4.0, có chỉnh sửa.**

[^one-representation]: Số tự nhiên $1$ chỉ có biểu diễn không chuẩn: $1=[1]=[0,1]$.

[^continuant]: Thuật ngữ dịch tham khảo từ bản dịch tiếng Trung của Trương Minh Nghiêu, Trương Phàm cho cuốn *Concrete Mathematics* (《具体数学》), mục 6.7.

[^heilbronn]: [H. Heilbronn, On the Average Length of a Class of Finite Continued Fractions, 1969.](https://link.springer.com/chapter/10.1007/978-1-4615-4819-5_7)

[^sqrt5]: Lúc này không thể mặc định phân số tối giản $\dfrac{p}{q}$ nhất định là giản phân, mặc dù định lý Legendre chỉ ra rằng $\dfrac{p}{q}$ quả thực chỉ có thể là một giản phân nào đó. Đối với trường hợp giản phân, có thể chứng minh bắt đầu từ sai số khi dùng giản phân xấp xỉ số thực.

[^semi-range]: Các tài liệu khác nhau có thể có cách xử lý khác nhau về việc phạm vi giá trị của $t$ ở đây có bao gồm các đầu mút hay không.

[^semiconvergent]: Khi $t=0$, cần hiểu là liên phân số hình thức, tương đương với việc cắt cụt đến hạng tử áp chót của liên phân số.

[^nose-stretching]: Cách gọi này không phải thuật ngữ chuyên ngành. Có thể được dịch lại từ tài liệu tiếng Nga [ЦЕПНЫЕ ДРОБИ](https://old.mccme.ru/free-books/mmmf-lectures/book.14-full.pdf), trong mục Алгоритм «вытягивания носов».

[^pgl2]: Các tính chất này cho thấy nhóm tất cả các biến đổi tuyến tính phân thức đẳng cấu với [nhóm tuyến tính xạ ảnh](https://en.wikipedia.org/wiki/Projective_linear_group) $PGL_2(\mathbf R)$.

[^period-surd]: Chứng minh xem tại tài liệu tham khảo trên [trang Wikipedia](https://en.wikipedia.org/wiki/Periodic_continued_fraction#Length_of_the_repeating_block).

[^continued-fraction-of-e]: Về chứng minh khai triển liên phân số của cơ số logarit tự nhiên $\mathrm{e}$, có thể tham khảo [tại đây](https://proofwiki.org/wiki/Continued_Fraction_Expansion_of_Euler%27s_Number).
