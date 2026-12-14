## Giới thiệu

Dãy truy hồi tuyến tính thuần nhất hệ số hằng (còn gọi là dãy C-finite hoặc C-recursive) là một lớp dãy truy hồi cơ bản và phổ biến.

Đối với dãy $\left(a_j\right)_{j\geq 0}$ và công thức truy hồi của nó

$$
a_n=\sum_{j=1}^{d}c_ja_{n-j},\qquad (n\geq d)
$$

Trong đó các $c_j$ không đồng thời bằng không, mục tiêu của chúng ta là tính $a_k$ khi biết các giá trị ban đầu $a_0,\dots ,a_{d-1}$ và các hệ số $c_1,\dots ,c_d$ trong công thức truy hồi. Nếu $k\gg d$, chúng ta mong muốn có một thuật toán nhanh hơn.

Ở đây $\left(a_j\right)_{j\geq 0}$ được gọi là dãy truy hồi tuyến tính thuần nhất hệ số hằng bậc $d$.

### Thuật toán Fiduccia

Thuật toán Fiduccia sử dụng phép chia lấy dư đa thức và lũy thừa nhanh để tính $a_k$ trong thời gian $O(\mathsf{M}(d)\log k)$, trong đó $O(\mathsf{M}(d))$ biểu thị thời gian nhân hai đa thức bậc $O(d)$.

**Thuật toán**: Xây dựng đa thức $\Gamma(x):=x^d-\sum_{j=0}^{d-1}c_{d-j}x^j$ và $A(x):=\sum_{j=0}^{d-1}a_jx^j$, khi đó

$$
a_k=\left\langle x^k\bmod{\Gamma(x)},A(x)\right\rangle
$$

trong đó ta định nghĩa tích vô hướng là $\left\langle \left(\sum_{j=0}^{n-1}f_jx^j\right),\left(\sum_{j=0}^{n-1}g_jx^j\right) \right\rangle :=\sum_{j=0}^{n-1}f_jg_j$.

**Chứng minh**: Ta định nghĩa ma trận đồng hành (companion matrix) của $\Gamma(x)$ là

$$
C_\Gamma:=
\begin{bmatrix}
&&&c_d \\
1&&&c_{d-1} \\
&\ddots &&\vdots \\
&&1&c_1
\end{bmatrix}
$$

Ta định nghĩa đa thức $b(x):=\sum_{j=0}^{d-1}b_jx^j$ và

$$
B_b:=\begin{bmatrix}b_0&b_1&\cdots &b_{d-1}\end{bmatrix}^{\intercal}
$$

Quan sát thấy

$$
\underbrace{\begin{bmatrix}
&&&c_d \\
1&&&c_{d-1} \\
&\ddots &&\vdots \\
&&1&c_1
\end{bmatrix}}_{C_\Gamma}
\underbrace{\begin{bmatrix}
b_0 \\
b_1 \\
\vdots \\
b_{d-1}
\end{bmatrix}}_{B_b}=
\underbrace{\begin{bmatrix}
c_db_{d-1} \\
b_0+c_{d-1}b_{d-1} \\
\vdots \\
b_{d-2}+c_1b_{d-1}
\end{bmatrix}} _ {B_{xb\bmod{\Gamma}}}
$$

và

$$
\begin{aligned}
C_\Gamma&=\begin{bmatrix}B_{x\bmod{\Gamma}}&B_{x^2\bmod{\Gamma}}&\cdots &B_{x^d\bmod{\Gamma}}\end{bmatrix}, \\
\left(C_\Gamma\right)^2&=\begin{bmatrix}B_{x^2\bmod{\Gamma}}&B_{x^3\bmod{\Gamma}}&\cdots &B_{x^{d+1}\bmod{\Gamma}}\end{bmatrix}, \\
\cdots \\
\left(C_\Gamma\right)^k&=\begin{bmatrix}B_{x^k\bmod{\Gamma}}&B_{x^{k+1}\bmod{\Gamma}}&\cdots &B_{x^{k+d-1}\bmod{\Gamma}}\end{bmatrix}
\end{aligned}
$$

Biểu diễn phép truy hồi này dưới dạng ma trận, ta có

$$
\begin{bmatrix}
a_{k} \\
a_{k+1} \\
\vdots \\
a_{k+d-1}
\end{bmatrix}=\underbrace{\begin{bmatrix}
&1&& \\
&&\ddots & \\
&&&1 \\
c_d&c_{d-1}&\cdots &c_1
\end{bmatrix}^k} _ {\left(\left(C_\Gamma\right)^{\intercal}\right)^k=\left(\left(C_\Gamma\right)^{k}\right)^{\intercal}}
\begin{bmatrix}
a_0 \\
a_{1} \\
\vdots \\
a_{d-1}
\end{bmatrix}
$$

Suy ra hàng đầu tiên của $\left(\left(C_\Gamma\right)^{k}\right)^{\intercal}$ là $B_{x^k\bmod{\Gamma}}$, theo định nghĩa phép nhân ma trận ta có điều phải chứng minh.

### Biểu diễn dưới dạng hàm hữu tỷ

Đối với dãy $\left(a_j\right)_{j\geq 0}$ nêu trên, luôn tồn tại hàm hữu tỷ

$$
\frac{P(x)}{Q(x)}=\sum_{j\geq 0}a_jx^j
$$

với $Q(x)=x^d\Gamma\left(x^{-1}\right)$ và $\deg{P}<d$. Ta gọi nó là "**hàm hữu tỷ**" vì $P(x),Q(x)$ là các "**đa thức**".

**Chứng minh**: Với $P(x)=\sum_{j=0}^{d-1}p_jx^j$ và $Q(x):=\sum_{j=0}^{d}q_jx^j$, xét định nghĩa hệ số của $\dfrac{P(x)}{Q(x)}=\sum_{j\geq 0}\tilde{q}_jx^j$, đây gần như chính là định nghĩa "**phép chia**" chuỗi lũy thừa hình thức,

$$
\tilde{q}_N=
\begin{cases}
p_0q_0^{-1},&\text{ if }N=0, \\
\left(p_N-\sum_{j=1}^{N}q_j\tilde{q}_{N-j}\right)\cdot q_0^{-1},&\text{ else if }N<d, \\
-q_0^{-1}\sum_{j=1}^{d}q_j\tilde{q}_{N-j},&\text{ otherwise}.
\end{cases}
$$

Ta chỉ cần đặt

$$
P(x)=\left(\left(\sum_{j\geq 0}a_jx^j\right)\cdot x^d\Gamma\left(x^{-1}\right)\right)\bmod{x^d}
$$

khi đó theo định nghĩa của $\tilde{q}_N$, tất yếu có $\dfrac{P(x)}{Q(x)}=\sum_{j\geq 0}a_jx^j$.

### Thuật toán Bostan–Mori

#### Tính một số hạng đơn lẻ

Mục tiêu của chúng ta vẫn là cho trước hai đa thức $P(x),Q(x)$ nêu trên và tính $\left\lbrack x^k\right\rbrack\dfrac{P(x)}{Q(x)}$.

Thuật toán Bostan–Mori dựa trên phép lặp Graeffe; đối với hai đa thức $P(x),Q(x)$ nêu trên, ta có

$$
\frac{P(x)}{Q(x)}=\frac{P(x)Q(-x)}{Q(x)Q(-x)}=\frac{U_0(x^2)+xU_1(x^2)}{V(x^2)}
$$

Vì mẫu thức $V(x^2)$ là hàm chẵn nên bài toán con chỉ cần xét một phía tương ứng

$$
\left\lbrack x^k\right\rbrack\dfrac{P(x)}{Q(x)}=\left\lbrack x^{\left\lfloor k/2\right\rfloor}\right\rbrack \frac{U_{k\bmod{2}}(x)}{V(x)}
$$

Ta trả chi phí hai lần nhân đa thức để giảm kích thước bài toán đi ít nhất một nửa, còn khi $k=0$ thì hiển nhiên có $\left\lbrack x^0\right\rbrack \dfrac{P(x)}{Q(x)}=\dfrac{P(0)}{Q(0)}$; độ phức tạp thời gian tương tự như trên.

#### Tính một đoạn các số hạng liên tiếp

Mục tiêu là cho trước các đa thức $P(x),Q(x)$ nêu trên và tính $\left\lbrack x^{\left\lbrack L,R\right)}\right\rbrack\dfrac{P(x)}{Q(x)}$. Trong các phép tính dưới đây, ta chỉ cần xét những hệ số "**có ảnh hưởng**" đến đáp án — đây chính là điểm mấu chốt của thuật toán Bostan–Mori.

Ta có thể giả sử $\deg{P}<\deg{Q}$, nếu không ta cũng có thể đưa bài toán về trường hợp này bằng một phép chia đa thức có dư.

Trước tiên, ta xét bài toán đơn giản hơn:

$$
\left\lbrack x^{\left\lbrack L,R\right)}\right\rbrack\frac{1}{Q(x)}=\left\lbrack x^{\left\lbrack L,R\right)}\right\rbrack\frac{1}{Q(x)Q(-x)}\cdot Q(-x)
$$

Ta cần tính $\left\lbrack x^{\left\lbrack L-\deg{Q},R\right)}\right\rbrack\dfrac{1}{Q(x)Q(-x)}$ rồi thực hiện một phép nhân và lấy ra các hệ số của $x^L,\dots ,x^{R-1}$. Đặt $V(x^2)=Q(x)Q(-x)$ thì ta chỉ cần tính

$$
\left\lbrack x^{\left\lbrack \left\lceil\frac{L-\deg{Q}}{2}\right\rceil,\left\lceil\frac{R}{2}\right\rceil\right)}\right\rbrack\frac{1}{V(x)}
$$

là có thể khôi phục được $\left\lbrack x^{\left\lbrack L-\deg{Q},R\right)}\right\rbrack\dfrac{1}{Q(x)Q(-x)}$. Tiếp theo, ta chỉ cần tính $\left\lbrack x^{\left\lbrack L-\deg{P},R\right)}\right\rbrack\dfrac{1}{Q(x)}$ rồi nhân với $P(x)$ một lần là thu được $\left\lbrack x^{\left\lbrack L,R\right)}\right\rbrack\dfrac{P(x)}{Q(x)}$.

Thuật toán trên tuy đã hoạt động được, nhưng độ phức tạp thời gian của mỗi bước đệ quy lại phụ thuộc vào $R-L$. Ta mong muốn ít nhất trong quá trình tính đệ quy có thể thoát khỏi sự phụ thuộc vào $R-L$; cụ thể hơn, trước hết ta xét việc tính $\left\lbrack x^{\left\lbrack L,L+\deg Q+1\right)}\right\rbrack \dfrac{1}{Q(x)}$. Xét

$$
\left\lbrack x^{\left\lbrack L,L+\deg Q+1\right)}\right\rbrack \frac{1}{Q(x)}=\left\lbrack x^{\left\lbrack L,L+\deg Q+1\right)}\right\rbrack \dfrac{1}{Q(x)Q(-x)}\cdot Q(-x)
$$

Ta cần tính

$$
\left\lbrack x^{\left\lbrack L-\deg Q,L+\deg Q+1\right)}\right\rbrack \dfrac{1}{Q(x)Q(-x)}
$$

Khi đó với $V(x^2)=Q(x)Q(-x)$, ta chỉ cần tính

$$
\left\lbrack x^{\left\lbrack \lceil (L-\deg Q)/2 \rceil,\lceil (L+\deg Q+1)/2 \rceil\right)}\right\rbrack \frac{1}{V(x)}
$$

Điều này là do

$$
\left\lbrack x^{k}\right\rbrack\dfrac{1}{Q(x)Q(-x)}=
\begin{cases}
\left\lbrack x^{k/2}\right\rbrack\dfrac{1}{V(x)},&\text{if }k\equiv 0\pmod{2}, \\
0,&\text{otherwise}.
\end{cases}
$$

Ta biết $L+\deg Q$ và $L-\deg Q$ có cùng tính chẵn lẻ, do đó

$$
\left\lceil \frac{L+\deg Q+1}{2}\right\rceil -\left\lceil \frac{L-\deg Q}{2}\right\rceil =
\begin{cases}
\deg Q+1,&\text{if }L+\deg Q\equiv 0\pmod{2}, \\
\deg Q,&\text{otherwise}.
\end{cases}
$$

Nhờ vậy ta có thể viết mã giả

$$
\begin{array}{ll}
&\textbf{Algorithm }\operatorname{Slice-Coefficients}(Q,L)\text{:} \\
&\textbf{Input}\text{: }Q(x)\in\mathbb{C}\left\lbrack x\right\rbrack,L\in\mathbb{Z}\text{.} \\
&\textbf{Output}\text{: }\left\lbrack x^{\left\lbrack L,L+\deg Q+1\right)}\right\rbrack Q(x)^{-1}\text{.} \\
1&\textbf{if }L\leq 1\textbf{ then return }\left\lbrack x^{\left\lbrack L,L+\deg Q+1\right)}\right\rbrack Q(x)^{-1} \\
&\text{Use other algorithm to compute }Q(x)^{-1} \\
2&V(x^2)\gets Q(x)Q(-x) \\
3&k\gets \left\lceil \frac{L-\deg Q}{2}\right\rceil \\
4&(t_k,\dots ,t_{k+\deg Q})\gets \operatorname{Slice-Coefficients}\left(V,k\right) \\
5&T(x)\gets x^{(L-\deg Q)\bmod{2}}\sum_{j=0}^{\deg Q}t_{j+k}x^{2j} \\
6&\textbf{return }\left\lbrack x^{\left\lbrack \deg Q,2\deg Q+1\right)}\right\rbrack T(x)Q(-x)
\end{array}
$$

Tuy nhiên chỉ riêng thuật toán này vẫn chưa đủ, ta cần tìm lại một hàm hữu tỷ mới để tính thêm nhiều hệ số hơn.

#### Tìm biểu diễn hàm hữu tỷ mới

Khi biết bản thân $Q(x)$ và một đoạn các hệ số liên tiếp của $Q(x)^{-1}$ chẳng hạn như $\left\lbrack x^{\left\lbrack L,L+\deg Q\right)}\right\rbrack Q(x)^{-1}$ với $L\geq 0$, ta muốn tính $\left\lbrack x^{\left\lbrack L+\deg Q,L+2\deg Q\right)}\right\rbrack Q(x)^{-1}$. Điều này tương đương với việc tìm một đa thức $P(x)$ có $\deg P< \deg Q$ sao cho $\deg Q$ số hạng đầu tiên của $\dfrac{P(x)}{Q(x)}$ trùng với $\left\lbrack x^{\left\lbrack L,L+\deg Q\right)}\right\rbrack Q(x)^{-1}$. Nói đơn giản: quan hệ truy hồi (mẫu thức của hàm hữu tỷ) không đổi, việc ta làm chỉ là thay đổi giá trị ban đầu (tử thức của hàm hữu tỷ).

Cụ thể, xét

$$
\frac{P(x)}{Q(x)}=\sum_{j\geq 0}a_jx^j
$$

Bây giờ ta muốn đẩy dãy truy hồi tiến lên $n$ số hạng, khi đó ta có

$$
\sum_{j\geq n}a_jx^{j-n}=\frac{P(x)}{Q(x)x^n}-\frac{Q(x)\sum_{j=0}^{n-1}a_jx^j}{Q(x)x^n}
$$

Trước tiên ta gọi $\operatorname{Slice-Coefficients}(Q,L-\deg{P})$ một lần để tính $\left\lbrack x^{\left\lbrack L-\deg{P},L-\deg{P}+\deg{Q}+1\right)}\right\rbrack Q(x)^{-1}$, sau đó mở rộng và gộp lại để thu được $\left\lbrack x^{\left\lbrack L-\deg{P},L+\deg{Q}\right)}\right\rbrack Q(x)^{-1}$, rồi tính lại một tử thức mới sao cho

$$
\frac{\widetilde{P}(x)}{Q(x)}=\sum_{j\geq 0}\left(\left\lbrack x^{L+j}\right\rbrack \frac{P(x)}{Q(x)}\right)x^j
$$

Cuối cùng, ta sử dụng phép chia chuỗi lũy thừa hình thức để tính $\left\lbrack x^{\left\lbrack 0,R-L\right)}\right\rbrack\dfrac{\widetilde{P}(x)}{Q(x)}$ với thời gian $O(\mathsf{M}(d)\log L+\mathsf{M}(R-L))$.

## Tài liệu tham khảo

1.  Alin Bostan, Ryuhei Mori.[A Simple and Fast Algorithm for Computing the $N$-th Term of a Linearly Recurrent Sequence](https://arxiv.org/abs/2008.08822).
