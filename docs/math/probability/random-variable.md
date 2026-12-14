## Các khái niệm liên quan

### Biến ngẫu nhiên

Cho không gian xác suất $(\Omega, \mathcal{F}, P)$, hàm $X : \Omega \to \mathbb{R}$ xác định trên không gian mẫu $\Omega$ nếu thỏa mãn: với mọi $t \in \mathbb{R}$ đều có

$$
\{ \omega \in \Omega : X(\omega) \le t \} \in \mathcal{F}
$$

thì $X$ được gọi là **biến ngẫu nhiên**.

### Hàm chỉ thị

Đối với biến cố $A$ trên không gian mẫu $\Omega$, định nghĩa biến ngẫu nhiên

$$
I_A(\omega) = \begin{cases}
    1, & \omega \in A \\
    0, & \omega \notin A
\end{cases}
$$

gọi $I_A$ là **hàm chỉ thị** của biến cố $A$.

### Hàm phân phối

Đối với biến ngẫu nhiên $X$, gọi hàm

$$
F(x) = P( X \leq x )
$$

là **hàm phân phối** của biến ngẫu nhiên $X$. Ký hiệu là $X \sim F(x)$.

Hàm phân phối có các tính chất sau:

-   **Tính liên tục phải**: $F(x) = F(x + 0)$
-   **Tính đơn điệu**: Đơn điệu tăng (không ngặt) trên $\mathbb{R}$
-   $F(-\infty) = 0$, $F(+\infty) = 1$

Đồng thời ta có thể chứng minh rằng, mọi hàm thỏa mãn các yêu cầu trên đều là hàm phân phối của một biến ngẫu nhiên nào đó. Do đó, có sự tương ứng 1-1 giữa hàm phân phối và phân phối của biến ngẫu nhiên.

## Phân loại biến ngẫu nhiên

Biến ngẫu nhiên được phân loại theo việc tập giá trị của nó (theo định nghĩa, biến ngẫu nhiên là một hàm số) có đếm được hay không thành hai loại: **rời rạc** và **liên tục**.

### Biến ngẫu nhiên rời rạc

Giả sử $X$ là biến ngẫu nhiên rời rạc, tất cả các giá trị có thể nhận của nó là $x_1, x_2, \cdots$, khi đó ta có thể mô tả $X$ bằng một dãy các đẳng thức có dạng $P\{ X = x_i \} = p_i$. Đây chính là **bảng phân phối xác suất** mà chúng ta đã học trong sách giáo khoa trung học.

### Biến ngẫu nhiên liên tục

Giả sử $X$ là biến ngẫu nhiên liên tục, việc xét $P\{ X = x \}$ thường không có ý nghĩa (vì xác suất này rất có thể bằng $0$).

??? note "Tại sao nói xác suất 'rất có thể' bằng $0$"
    Xét biến ngẫu nhiên $X$ như sau: nó nhận giá trị $0$ với xác suất $\frac{1}{2}$, và tuân theo phân phối đều trên khoảng mở $(0, 1)$ với xác suất $\frac{1}{2}$. Rõ ràng $X$ thỏa mãn định nghĩa của biến ngẫu nhiên liên tục.
    
    Với mọi số thực $r \in (0, 1)$, không khó để suy ra $P\{ X = r \} = 0$, nhưng đồng thời lại có $P\{ X = 0 \} = \frac{1}{2}$.

Mặt khác, giả sử $X \sim F(x)$, khi đó

$$
P( l < X \leq l + \Delta x ) = F(l + \Delta x) - F(l)
$$

Một ý tưởng tự nhiên là dùng giới hạn $\lim\limits_{\Delta x \to 0^+} \frac{F(l + \Delta x) - F(l)}{\Delta x}$ để mô tả khả năng $X$ nhận giá trị $l$.

Biểu thức này chính là đạo hàm quen thuộc, do đó bài toán quy về việc tìm một hàm không âm $f(x)$ sao cho

$$
F(x) = \int_{-\infty}^{x} f(x) \text{d} x
$$

Nếu hàm $f(x)$ như vậy tồn tại, thì nó được gọi là **hàm mật độ** của $X$.

## Tính độc lập của biến ngẫu nhiên

Ở phần trước đã thảo luận về tính độc lập của các biến cố ngẫu nhiên. Do biến ngẫu nhiên và biến cố ngẫu nhiên có mối liên hệ chặt chẽ, ta cũng có thể đưa ra định nghĩa tương tự cho tính độc lập của các biến ngẫu nhiên.

### Định nghĩa

Nếu hai biến ngẫu nhiên $X, Y$ thỏa mãn với mọi $x, y \in \mathbb{R}$ đều có

$$
P( X \leq x, Y \leq y ) = P( X \leq x ) P( Y \leq y )
$$

thì hai biến ngẫu nhiên $X, Y$ được gọi là **độc lập**.

??? note "Note"
    Một số bạn có thể nhận thấy rằng, trong sách giáo khoa trung học, tính độc lập của biến ngẫu nhiên được định nghĩa bằng các xác suất có dạng $P(X = \alpha)$, nhưng vì xác suất để biến ngẫu nhiên liên tục nhận một giá trị cụ thể thường bằng $0$, nên trong trường hợp tổng quát hơn, việc định nghĩa thông qua hàm phân phối là lựa chọn hợp lý hơn nhiều.

### Tính chất

Nếu hai biến ngẫu nhiên $X$, $Y$ độc lập với nhau, thì với mọi hàm $f, g$, hai biến ngẫu nhiên $f(X)$ và $g(Y)$ cũng độc lập với nhau.

??? warning "Lưu ý"
    Đôi khi chúng ta sẽ nghiên cứu phân phối của một hàm $f(X, Y)$ nào đó (chẳng hạn như $XY^2$) của hai biến ngẫu nhiên độc lập $X$, $Y$.
    
    Mặc dù $X$ và $Y$ độc lập, nhưng không thể mặc nhiên cho rằng với một giá trị $y$ nào đó của $Y$, thì $f(X, y)$ và $f(X, Y)$ tuân theo cùng một phân phối.
