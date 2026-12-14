Bài viết này sẽ giới thiệu các đặc trưng số của biến ngẫu nhiên như kỳ vọng, phương sai, v.v.

## Kỳ vọng

### Định nghĩa

#### Biến ngẫu nhiên rời rạc

Giả sử phân phối xác suất của biến ngẫu nhiên rời rạc $X$ là $p_i = P\{ X = x_i \}$, nếu chuỗi

$$
\sum x_i p_i
$$

hội tụ tuyệt đối, thì giá trị đó được gọi là **kỳ vọng** của $X$, ký hiệu là $EX$.

#### Biến ngẫu nhiên liên tục

Giả sử hàm mật độ của biến ngẫu nhiên liên tục $X$ là $f(x)$. Nếu tích phân

$$
\int_{\mathbb{R}} xf(x) \text{d} x
$$

hội tụ tuyệt đối, thì giá trị đó được gọi là **kỳ vọng** của $X$, ký hiệu là $EX$.

#### Định nghĩa thống nhất

Giả sử hàm phân phối của biến ngẫu nhiên $X$ là $F(x)$, nếu [tích phân Stieltjes](https://en.wikipedia.org/wiki/Riemann%E2%80%93Stieltjes_integral)

$$
\int_{\mathbb{R}} x \text{d} F(x)
$$

hội tụ tuyệt đối, thì giá trị đó được gọi là **kỳ vọng** của $X$, ký hiệu là $EX$.

??? example "Ví dụ về trường hợp kỳ vọng không tồn tại"
    Xét biến ngẫu nhiên rời rạc $X$ có phân phối như sau
    
    $$
    P\left\{ X = (-1)^k \frac{2^k}{k} \right\} = \frac{1}{2^k}, \quad k = 1, 2, \cdots
    $$
    
    Mặc dù chuỗi $\sum x_i p_i$ hội tụ về $- \ln 2$, nhưng vì nó không hội tụ tuyệt đối nên kỳ vọng của $X$ không tồn tại.
    
    Xét tiếp biến ngẫu nhiên liên tục $Y$ có hàm mật độ như sau
    
    $$
    f(y) = \frac{1}{\pi} \cdot \frac{1}{1 + y^2}, \quad y \in (-\infty, +\infty)
    $$
    
    Dễ dàng kiểm chứng kỳ vọng của $Y$ cũng không tồn tại.

### Tính chất của kỳ vọng

#### Tính tuyến tính

Nếu kỳ vọng của các biến ngẫu nhiên $X, Y$ tồn tại, thì

-   Với mọi số thực $a, b$, ta có $E(aX + b) = a \cdot EX + b$.
-   $E(X + Y) = EX + EY$.

#### Kỳ vọng của tích các biến ngẫu nhiên

Nếu kỳ vọng của các biến ngẫu nhiên $X$, $Y$ tồn tại và $X$, $Y$ độc lập với nhau, thì ta có

$$
E(XY) = EX \cdot EY
$$

Lưu ý: Tính độc lập trong tính chất trên **không phải** là điều kiện cần.

??? example "Phản ví dụ"
    Xét hai biến ngẫu nhiên $X$ và $Y$, trong đó $X$ tuân theo phân phối đều trên $[-1, 1]$ và $Y = X^2$.

### Chuyển đổi giữa kỳ vọng và xác suất

Đối với biến cố ngẫu nhiên $A$, xét hàm chỉ thị $I_A$ của nó:

$$
I_A(\omega) = \begin{cases}
    1, & \omega \in A \\
    0, & \omega \notin A
\end{cases}
$$

Theo định nghĩa, ta có thể tính được kỳ vọng $EI_A = P(A)$. Phép chuyển đổi này rất phổ biến trong các ứng dụng thực tế.

??? example "Ví dụ"
    Giả sử đối với một dãy $\{ a_i \}$ có độ dài $n$, trong đó $a_k$ nhận giá trị $k$ với xác suất $p_k$ và nhận giá trị $0$ với xác suất $1 - p_k$. Hãy xét cách tính kỳ vọng của $S = \sum_{i=1}^{n} a_i$.
    
    Nếu tính trực tiếp theo định nghĩa, cần phải tìm xác suất tại mỗi giá trị có thể của $S$, quá trình tính toán này khá rườm rà nên không trình bày ở đây.
    
    Mặt khác, dùng $I_k$ để biểu thị hàm chỉ thị của biến cố ngẫu nhiên $a_k = k$, ta có
    
    $$
    S = \sum_{k=1}^{n} k \cdot I_k
    $$
    
    Từ đó không khó để tính được
    
    $$
    ES = E \left( \sum_{k=1}^{n} k \cdot I_k \right) = \sum_{k=1}^{n} k \cdot E[I_k] = \sum_{k=1}^{n} k \cdot p_k
    $$

## Phân phối có điều kiện và Kỳ vọng có điều kiện

Trước đây chúng ta đã nghiên cứu về xác suất có điều kiện, tương tự cũng có thể đưa ra khái niệm gọi là kỳ vọng có điều kiện.

### Định nghĩa

Đối với hai biến ngẫu nhiên $X$, $Y$, phân phối xác suất (hàm mật độ) của $X$ trong điều kiện đã biết $Y = y$ được gọi là **phân phối xác suất có điều kiện (mật độ xác suất có điều kiện)**, lần lượt ký hiệu là

$$
P( X = x_i | Y = y ) \qquad f_{X|Y}(x|y)
$$

Trong điều kiện này, kỳ vọng của $X$ được gọi là **kỳ vọng có điều kiện**, ký hiệu là $E[X|Y=y]$.

### Tính chất của kỳ vọng có điều kiện

Nhiều tính chất của kỳ vọng có điều kiện có thể suy ra từ xác suất có điều kiện, ở đây xin không đi sâu.

Điều đáng nói là $E[X | Y]$ nói chung là một hàm của biến ngẫu nhiên $Y$, và hàm này thường không tuyến tính. Nhưng trên thực tế ta có

$$
E[E[X|Y]] = EX
$$

Công thức trên được gọi là **công thức kỳ vọng toàn phần**.

### Ứng dụng

???+ example "[HDU 5984 Pocky](https://acm.hdu.edu.cn/showproblem.php?pid=5984)"
    Có một thanh Pocky dài $L$, mỗi lần bẻ ngẫu nhiên thành hai đoạn. Nếu độ dài đoạn bên phải không lớn hơn $d$ thì dừng lại, nếu không thì lặp lại quá trình trên với đoạn bên phải. Tính kỳ vọng số lần lặp lại.

??? note "Lời giải"
    Ký hiệu $f(x)$ là kỳ vọng số lần với độ dài $x$. Trường hợp $x \leq d$ là tầm thường.
    
    Khi $x > d$, giả sử vị trí bẻ cách đầu bên phải một đoạn dài $k$, hiển nhiên $k \sim U[0, x]$, khi đó kỳ vọng số lần lặp lại là
    
    $$
    g(k) = \begin{cases}
        1, & k \leq d \\
        1 + f(k), & k > d
    \end{cases}
    $$
    
    Theo công thức kỳ vọng toàn phần ta có
    
    $$
    f(x) = Eg(k) = 1 + \frac{1}{x} \cdot \int_{d}^{x} f(t) \text{d} t
    $$
    
    Giải phương trình tích phân trên và thay điều kiện ban đầu vào ta được
    
    $$
    f(x) = 1 + \ln \frac{x}{d}
    $$

## Phương sai

### Định nghĩa

Giả sử kỳ vọng $EX$ của biến ngẫu nhiên $X$ tồn tại và kỳ vọng

$$
E(X - EX)^2
$$

cũng tồn tại, thì giá trị trên được gọi là **phương sai** của biến ngẫu nhiên $X$, ký hiệu là $DX$ hoặc $Var(X)$. Căn bậc hai số học của phương sai được gọi là **độ lệch chuẩn**, ký hiệu là $\sigma(X) = \sqrt{DX}$.

### Tính chất của phương sai

Nếu phương sai của biến ngẫu nhiên $X$ tồn tại, thì

-   Với mọi hằng số $a, b$ ta đều có $D(aX + b) = a^2 \cdot DX$
-   $DX = E(X^2) - (EX)^2$

## Hiệp phương sai và Hệ số tương quan

Nói chung, đẳng thức $D(X + Y) = DX + DY$ không đúng, một cách tự nhiên ta sẽ đặt ra hai câu hỏi:

-   Phần chênh lệch giữa $D(X + Y)$ và $DX + DY$ thực chất là gì.
-   $D(X + Y)$ và $DX + DY$ bằng nhau trong trường hợp nào.

Đối với câu hỏi thứ nhất, ta đưa vào hiệp phương sai làm lời giải đáp.

### Định nghĩa hiệp phương sai

Đối với hai biến ngẫu nhiên $X, Y$, đại lượng

$$
E((X - EX)(Y - EY))
$$

được gọi là **hiệp phương sai** của $X$ và $Y$, ký hiệu là $\operatorname{Cov}(X, Y)$.

### Tính chất của hiệp phương sai

Đối với các biến ngẫu nhiên $X, Y, Z$, ta có

-   $\operatorname{Cov}(X, Y) = \operatorname{Cov}(Y, X)$
-   Với mọi hằng số $a, b$, ta có $\operatorname{Cov}(aX + bY, Z) = a \cdot \operatorname{Cov}(X, Z) + b \cdot \operatorname{Cov}(Y, Z)$

Đồng thời hiệp phương sai và phương sai cũng có mối liên hệ sau:

-   $DX = \operatorname{Cov}(X, X)$
-   $D(X + Y) = DX + 2 \operatorname{Cov}(X, Y) + DY$

??? note "Về hiệp phương sai"
    Bạn có thể nhận thấy các tính chất của hiệp phương sai có sự tương đồng rất cao về mặt hình thức với các tính chất phép toán của tích vô hướng vectơ.
    
    Dưới góc nhìn của giải tích hàm, đối với một không gian xác suất cho trước, toàn bộ các biến ngẫu nhiên trên đó tạo thành một không gian tuyến tính, còn hiệp phương sai là một tích vô hướng trên không gian này, và độ lệch chuẩn chính là chuẩn được cảm sinh bởi tích vô hướng đó.

Đối với câu hỏi thứ hai vừa đặt ra, không khó để thấy $D(X + Y) = DX + DY$ khi và chỉ khi $\operatorname{Cov}(X, Y) = 0$. Một điều kiện đủ trực quan là $X$ và $Y$ độc lập, vì khi đó ta có

$$
\operatorname{Cov}(X, Y) = E((X - EX)(Y - EY)) = E(X - EX) E(Y - EY) = 0
$$

Nhưng điều kiện này không phải là điều kiện cần. Để mô tả mối quan hệ giữa các biến ngẫu nhiên $X$, $Y$ thỏa mãn $\operatorname{Cov}(X, Y) = 0$, ta đưa vào hệ số tương quan.

### Hệ số tương quan

Đối với hai biến ngẫu nhiên $X, Y$, đại lượng

$$
\frac{ \operatorname{Cov}(X, Y)}{ \sigma(X)\sigma(Y) }
$$

được gọi là **hệ số tương quan Pearson** của $X$ và $Y$, ký hiệu là $\rho_{X,Y}$.

Hệ số tương quan Pearson mô tả mức độ liên kết tuyến tính chặt chẽ giữa hai biến ngẫu nhiên. $|\rho_{X,Y}|$ càng lớn thì mức độ liên kết tuyến tính giữa $X$ và $Y$ càng mạnh. Không khó để chứng minh $|\rho_{X,Y}| \leq 1$, và $|\rho_{X,Y}| = 1$ chỉ có thể xảy ra trong hai trường hợp sau

-   Khi tồn tại số thực $a$ và số thực dương $b$ sao cho $P(X = a + bY) = 1$, ta có $\rho_{X,Y} = 1$;
-   Khi tồn tại số thực $a$ và số thực âm $b$ sao cho $P(X = a + bY) = 1$, ta có $\rho_{X,Y} = -1$.

Khi $\rho_{X,Y} = 0$ ta nói hai biến ngẫu nhiên $X$ và $Y$ **không tương quan**, lúc này giữa $X$ và $Y$ không tồn tại quan hệ tuyến tính.

??? note "«Không tương quan» và «Độc lập»"
    Hai biến ngẫu nhiên không tương quan chỉ biểu thị giữa chúng không có liên kết tuyến tính, chứ không có nghĩa là không có các dạng liên hệ khác.
    
    Do đó, việc hai biến ngẫu nhiên $X, Y$ không tương quan là điều kiện **cần nhưng không đủ** để chúng độc lập với nhau.

Đối với câu hỏi thứ hai được nêu ở đầu tiểu mục này, ta đưa ra kết luận: điều kiện cần và đủ để $\operatorname{Cov}(X, Y) = 0$ là một trong hai biến $X$, $Y$ nhận giá trị hằng số với xác suất $1$, hoặc $X, Y$ không tương quan.
