## Tính giá trị đa thức tại nhiều điểm

### Mô tả

Cho một đa thức $f\left(x\right)$ và $n$ điểm $x_{1},x_{2},\dots,x_{n}$, hãy tính

$$
f\left(x_{1}\right),f\left(x_{2}\right),\dots,f\left(x_{n}\right)
$$

### Lời giải

Ta sử dụng chia để trị để giảm một nửa kích thước bài toán.

Chia các điểm đã cho thành hai phần:

$$
\begin{aligned}
    X_{0}&=\left\{x_{1},x_{2},\dots,x_{\left\lfloor\frac{n}{2}\right\rfloor}\right\}\\
    X_{1}&=\left\{x_{\left\lfloor\frac{n}{2}\right\rfloor+1},x_{\left\lfloor\frac{n}{2}\right\rfloor+2},\dots,x_{n}\right\}
\end{aligned}
$$

Xây dựng đa thức

$$
g_{0}\left(x\right)=\prod_{x_{i}\in X_{0}}\left(x-x_{i}\right)
$$

Khi đó $\forall x\in X_{0}:g_{0}\left(x\right)=0$.

Xét việc biểu diễn $f\left(x\right)$ dưới dạng $g_{0}\left(x\right)Q\left(x\right)+f_{0}\left(x\right)$, tức là:

$$
f_{0}\left(x\right)\equiv f\left(x\right)\pmod{g_{0}\left(x\right)}
$$

Khi đó ta có $\forall x\in X_{0}:f\left(x\right)=g_{0}\left(x\right)Q\left(x\right)+f_{0}\left(x\right)=f_{0}\left(x\right)$, và tương tự với $X_{1}$.

Đến đây, kích thước bài toán đã giảm đi một nửa, ta có thể giải quyết bằng cách kết hợp chia để trị và phép chia lấy dư đa thức.

Độ phức tạp thời gian:

$$
T\left(n\right)=2T\left(\frac{n}{2}\right)+O\left(n\log{n}\right)=O\left(n\log^{2}{n}\right)
$$

## Nội suy nhanh đa thức

### Mô tả

Cho một tập hợp gồm $n$ điểm

$$
X=\left\{\left(x_{1},y_{1}\right),\dots,\left(x_{n},y_{n}\right)\right\}
$$

Hãy tìm một đa thức $f\left(x\right)$ có bậc tối đa $n-1$ sao cho $\forall\left(x,y\right)\in X:f\left(x\right)=y$.

### Lời giải

Xét công thức nội suy Lagrange:

$$
f(x) = \sum_{i=1}^{n} \prod_{j\neq i }\frac{x-x_j}{x_i-x_j} y_i
$$

Đặt đa thức $M(x) = \prod_{i=1}^n (x - x_i)$, theo quy tắc L'Hôpital ta có:

$$
\prod_{j\neq i} (x_i - x_j) = \lim_{x\rightarrow x_i} \frac{\prod_{j=1}^n (x - x_j)}{x - x_i} = M'(x_i)
$$

Do đó, đa thức có thể được biểu diễn dưới dạng:

$$
f(x) = \sum_{i = 1}^n \frac{y_i}{M'(x_i)}\prod_{j \neq i}(x - x_j)
$$

Trước tiên, ta dùng chia để trị để tính biểu diễn dạng hệ số của $M(x)$, sau đó có thể tính tất cả các giá trị $M'(x_i)$ trong thời gian $O(n\log^2 n)$ bằng thuật toán tính giá trị đa thức tại nhiều điểm.

Đặt $v_i = \frac{y_i}{M'(x_i)}$, tiếp theo ta tính $f(x)$. Khi $n = 1$, ta có $f(x) = v_1, M(x) = x - x_1$. Ngược lại, đặt:

$$
\begin{aligned}
f_0(x) & = \sum_{i = 1}^{\left\lfloor \frac n2 \right \rfloor} v_i\prod_{j \neq i \wedge j \le \left\lfloor \frac n2 \right \rfloor}(x - x_j)\\
M_0(x) & = \prod_{i = 1}^{\left\lfloor \frac n2 \right \rfloor} (x - x_i)\\
f_1(x) & = \sum_{i = \left\lfloor \frac n2 \right \rfloor+1}^n v_i\prod_{j \neq i \wedge \left\lfloor \frac n2 \right \rfloor < j \le n}(x - x_j) \\
M_1(x) & = \prod_{i = \left\lfloor \frac n2 \right \rfloor+1}^n (x - x_i)
\end{aligned}
$$

Ta thu được $f(x) = f_0(x)M_1(x) + f_1(x)M_0(x), M(x) = M_0(x)M_1(x)$, do đó có thể tính bằng chia để trị; độ phức tạp của phần này cũng là $O(n\log^2 n)$.
