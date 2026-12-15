Tương tự như Biến đổi Fourier rời rạc (DFT), Biến đổi Chirp Z (Chirp Z-Transform) là một thuật toán cho trước đa thức $f(x) = \sum_{i = 0}^{m - 1} f_i x^i \in \mathbb{C}\lbrack x\rbrack$ và $q \in \mathbb{C} \setminus \{0\}$ để tính $f(1), f(q), \dots, f(q^{n - 1})$, không yêu cầu $q$ phải là căn đơn vị. Nó cũng có thể được sử dụng cho Biến đổi Lý thuyết Số (NTT). Phần sau sẽ giới thiệu Biến đổi Chirp Z và biến đổi ngược của nó.

## Biến đổi Chirp Z

Theo định nghĩa, Biến đổi Chirp Z có thể được viết là

$$
\operatorname{\mathsf{CZT}}_n : \left(f(x), q\right) \mapsto
\begin{bmatrix}
f(1) & f(q) & \cdots & f\left(q^{n - 1}\right)
\end{bmatrix}
$$

trong đó $f(x) := \sum_{i = 0}^{m - 1} f_i x^i \in \mathbb{C}\lbrack x\rbrack$ và $q \in \mathbb{C} \setminus \{0\}$.

### Thuật toán Bluestein

Xét

$$
ij = \binom{i}{2} + \binom{-j}{2} - \binom{i - j}{2}
$$

với $i, j \in \mathbb{Z}$, ta có thể xây dựng

$$
\begin{aligned}
G(x) & := \sum_{i = -(m - 1)}^{n - 1} q^{-\binom{i}{2}}x^i, \\
F(x) & := \sum_{i = 0}^{m - 1} f_i q^{\binom{-i}{2}}x^i.
\end{aligned}
$$

trong đó $G(x) \in \mathbb{C}\left\lbrack x, x^{-1}\right\rbrack$, và với $i = 0, \dots, n - 1$ ta có

$$
\begin{aligned}
\left\lbrack x^i\right\rbrack\left(G(x)F(x)\right) &=
\sum_{j = 0}^{m - 1}\left(\left(\left\lbrack x^{i - j}\right\rbrack G(x)\right)\left(\left\lbrack x^j\right\rbrack F(x)\right)\right) \\
&= \sum_{j = 0}^{m - 1} f_j q^{\binom{-j}{2} - \binom{i - j}{2}} \\
&= q^{-\binom{i}{2}} f\left(q^i\right)
\end{aligned}
$$

và $q^{\binom{i + 1}{2}} = q^{\binom{i}{2}}\cdot q^i$, $\binom{-i}{2} = \binom{i + 1}{2}$. Có thể tính toán chỉ bằng một phép nhân đa thức; thuật toán này được gọi là thuật toán Bluestein.

??? note "Bài mẫu ([P6800 【Mẫu】 Chirp Z-Transform](https://www.luogu.com.cn/problem/P6800))"
    ```cpp
    --8<-- "docs/math/code/poly/czt/czt_1.cpp:core"
    ```

## Biến đổi Chirp Z ngược

Biến đổi Chirp Z ngược có thể được viết là

$$
\operatorname{\mathsf{ICZT}}_n :
\left(
    \begin{bmatrix} f(1) & f(q) & \cdots & f\left(q^{n - 1}\right)
    \end{bmatrix},q
\right)
\mapsto f(x)
$$

trong đó $f(x) \in \mathbb{C}\left\lbrack x\right\rbrack_{< n}$ và $q \in \mathbb{C} \setminus \{0\}$, đồng thời $q^i \neq q^j$ đúng với mọi $i \neq j$; đây là điều kiện của nội suy đa thức.

### Thuật toán Bostan–Schost

Nhắc lại [công thức nội suy Lagrange](../numerical/interp.md#phương-pháp-nội-suy-lagrange) là

$$
f(x) = \sum_{i = 0}^{n - 1}\left(f\left(x_i\right)\prod_{0 \leq j < n \atop j \neq i} \frac{x - x_j}{x_i - x_j}\right)
$$

với $x_i \neq x_j$ đúng với mọi $i \neq j$. Tương tự như trong [Nội suy đa thức nhanh](./multipoint-eval-interpolation.md#nội-suy-nhanh-đa-thức), ta đặt $M(x) := \prod_{i = 0}^{n - 1}\left(x - x_i\right)$, theo quy tắc L'Hôpital, ta có

$$
M'(x_i) = \lim_{x \to x_i} \frac{M(x)}{x - x_i} = \prod_{0 \leq j < n \atop j \neq i}\left(x_i - x_j\right)
$$

**Công thức nội suy Lagrange hiệu chỉnh** chính là

$$
f(x) = M(x)\left(\sum_{i = 0}^{n - 1}\frac{f\left(x_i\right)/M'(x_i)}{x - x_i}\right)
$$

Khi đó bây giờ ta có

$$
f(x) = M(x)\left(\sum_{i = 0}^{n - 1}\frac{f\left(q^i\right)/M'\left(q^i\right)}{x - q^i}\right)
$$

trong đó $M(x)=\prod_{j = 0}^{n - 1}\left(x - q^j\right)$. Nếu ta giả sử $n$ là số chẵn, đặt $n = 2k$ và $H(x) := \prod_{j = 0}^{k - 1}\left(x - q^j\right)$, thì

$$
M(x) = H(x) \cdot q^{k^2} \cdot H\left(\frac{x}{q^k}\right)
$$

Điều này cho phép ta tính nhanh $M(x)$. Sau đó dùng thuật toán Bluestein để tính $M'(1), \dots, M'(q^{n - 1})$. Đặt $c_i := f\left(q^i\right)/M'\left(q^i\right)$, ta có

$$
f(x) = M(x)\left(\sum_{i = 0}^{n - 1}\frac{c_i}{x - q^i}\right)
$$

Vì $\deg f(x) < n$, ta chỉ cần tính $\sum_{i = 0}^{n - 1}\frac{c_i}{x - q^i}\bmod{x^n}$, trong đó $\frac{c_i}{x - q^i} \in \mathbb{C}\left\lbrack\left\lbrack x\right\rbrack\right\rbrack$, tức là

$$
\begin{aligned}
\sum_{i = 0}^{n - 1}\frac{c_i}{x - q^i} \bmod x^n &=
-\sum_{i = 0}^{n - 1}\left(\sum_{j = 0}^{n - 1} c_i q^{-i(j+1)}x^j\right) \\
&= -\sum_{j = 0}^{n - 1} C\left(q^{-j - 1}\right) x^j
\end{aligned}
$$

trong đó $C(x) = \sum_{i = 0}^{n - 1} c_i x^i$. Có thể dùng thuật toán Bluestein để tính $C\left(q^{-1}\right), \dots, C\left(q^{-n}\right)$.

Nói một cách đơn giản, các bước tính toán như sau:

1.  Tính $M(x)$ bằng phương pháp giảm để trị (decrease and conquer);
2.  Tính $M'(1), \dots, M'(q^{n - 1})$ bằng thuật toán Bluestein;
3.  Tính $C\left(q^{-1}\right), \dots, C\left(q^{-n}\right)$ bằng thuật toán Bluestein;
4.  Tính $f(x)$ bằng một phép nhân đa thức.

Trong đó, độ phức tạp thời gian của mỗi bước đều bằng độ phức tạp thời gian của phép nhân hai đa thức có bậc nhỏ hơn hoặc bằng $n$.

??? note "Cài đặt mẫu"
    ```cpp
    --8<-- "docs/math/code/poly/czt/inv_czt_1.cpp:core"
    ```

## Tài liệu tham khảo

1.  [Bostan, A. (2010). Fast algorithms for polynomials and matrices. JNCF 2010. Algorithms Project, INRIA.](https://specfun.inria.fr/bostan/publications/exposeJNCF.pdf)
