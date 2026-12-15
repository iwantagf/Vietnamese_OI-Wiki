Hợp và nghịch đảo hợp của chuỗi lũy thừa hình thức cũng là những phép toán phổ biến trên chuỗi lũy thừa hình thức. Đối với $f$ không có tính chất đặc biệt, trước đây chúng ta thường sử dụng thuật toán $O\left(n^2\right)$ (thuật toán này vẫn cần dùng FFT) để tính $f(g) \bmod{x^n}$ với $f\in\mathbb{C}\left\lbrack\left\lbrack x\right\rbrack\right\rbrack,g\in x\mathbb{C}\left\lbrack\left\lbrack x\right\rbrack\right\rbrack$, nhưng do hiệu quả thấp nên ít được ứng dụng. Chúng ta sẽ giới thiệu thuật toán $O\left(\mathsf{M}\left(n\right)\log n\right)$ của Kinoshita–Li, trong đó $O\left(\mathsf{M}\left(n\right)\right)$ là thời gian nhân hai đa thức bậc $O\left( n\right)$.

## Hợp của chuỗi lũy thừa hình thức / đa thức

Nếu muốn tính $f\left(g\left(x\right)\right)\bmod{x^n}$ thì cần mỗi hệ số của $f\left(g\left(x\right)\right)$ đều là tổng của hữu hạn số hạng, do đó trước đây yêu cầu $f(x)\in\mathbb{C}\left\lbrack\left\lbrack x\right\rbrack\right\rbrack,g(x)\in x\mathbb{C}\left\lbrack\left\lbrack x\right\rbrack\right\rbrack$, tuy nhiên nếu $f(x),g(x)\in\mathbb{C}\left\lbrack x\right\rbrack$ cũng có thể thỏa mãn điều kiện này. Vì chúng ta cần cắt cụt các hệ số của $f\left(g\left(x\right)\right)$, nên có thể xét trực tiếp trường hợp cả $f(x),g(x)$ đều là đa thức. Đối với $f(x)=\sum_{j=0}^{n-1}f_jx^j$, ta có

$$
f\left(g\left(x\right)\right)=\sum_{j=0}^{n-1}f_jg\left(x\right)^j
$$

Ta xét hàm hữu tỷ trên vành $\mathbb{C}\left\lbrack x\right\rbrack\left(\left( y\right)\right)$:

$$
\begin{aligned}
\frac{f\left(y^{-1}\right)}{1-y\cdot g(x)}&=\sum_{j\geq 0}\left(\cdots +f_jy^{-j}+\cdots\right)g(x)^jy^j \\
f\left(g\left(x\right)\right)&=\left\lbrack y^0\right\rbrack\frac{f\left(y^{-1}\right)}{1-y\cdot g(x)}
\end{aligned}
$$

Theo thuật toán Bostan–Mori được đề cập trong [Truy hồi tuyến tính thuần nhất hệ số hằng](./linear-recurrence.md), Kinoshita và Li chỉ ra rằng có thể sửa đổi nó sang dạng hai biến:

$$
\begin{aligned}
\frac{P\left(y\right)}{Q\left(x,y\right)}\bmod{x^n}&=\left(\frac{P\left(y\right)}{Q\left(x,y\right)Q\left(-x,y\right)}\bmod{x^n}\right)Q\left(-x,y\right)\bmod{x^n} \\
&=\left(\frac{P(y)}{V(x^2,y)}\bmod{x^n}\right)Q\left(-x,y\right)\bmod{x^n} \\
&=\left.\left(\frac{P(y)}{V(z,y)}\bmod{z^{\left\lceil n/2\right\rceil}}\right)\right|_{z=x^2}Q\left(-x,y\right)\bmod{x^n}
\end{aligned}
$$

Với cách tính đệ quy như vậy, khi $n=1$ ta chỉ cần tính

$$
\frac{P(y)}{Q(x,y)}\bmod{x}=\frac{P(y)}{Q(0,y)}\in\mathbb{C}\left(\left( y\right)\right)
$$

Khi tính $\dfrac{P(y)}{V(z,y)}\bmod{z^{\left\lceil n/2\right\rceil}}\in\mathbb{C}\left\lbrack z\right\rbrack\left(\left( y\right)\right)$, chúng ta không cần giữ lại tất cả các hệ số của $y$, vì cuối cùng ta chỉ cần trích xuất hệ số của $y^0$, nên các hệ số của $y^{>0}$ là không cần thiết; mặt khác, vì sau khi tìm được biểu thức trên cần nhân nó với một số "**đa thức**" có dạng $Q(-x,y)\in\mathbb{C}\left\lbrack x,y\right\rbrack$, nên chỉ cần giữ lại các hệ số có đóng góp cho $y^0$ là đủ. Ta sẵn sàng đưa ra mã giả:

$$
\begin{array}{ll}
&\textbf{Algorithm }\operatorname{\mathsf{Comp}}\left(P(y),Q(x,y),n,m\right)\text{:} \\
&\textbf{Input}\text{: }P=\sum_{0\leq j< n}p_jy^{-j}\in\mathbb{C}((y)),Q\in\mathbb{C}\left\lbrack x,y\right\rbrack ,n,m\in\mathbb{N}_{>0}\text{.} \\
&\textbf{Output}\text{: }\left\lbrack y^{\left(-m,0\right\rbrack}\right\rbrack\dfrac{P(y)}{Q(x,y)}\bmod{x^n}\text{.} \\
&\textbf{Require}\text{: }\left\lbrack x^0y^0\right\rbrack Q=1\text{.} \\
1&\textbf{if }n=1\textbf{ then return }\left(\left\lbrack y^{-m+1}\right\rbrack\frac{P(y)}{Q(0,y)},\dots ,\left\lbrack y^0\right\rbrack\frac{P(y)}{Q(0,y)}\right) \\
2&V(x^2,y)\gets Q(x,y)Q(-x,y)\bmod{x^n} \\
3&d\gets\deg_y Q\left(-x,y\right)\\
4&\left(t_{-(m+d)+1},\dots ,t_0\right)\gets \operatorname{\mathsf{Comp}}\left(P(y),V(x,y),\left\lceil n/2\right\rceil,m+d\right) \\
5&T(x,y)\gets \sum_{j=-(m+d)+1}^0t_jy^j \\
6&U(x,y)=\sum_{j=-(m+d)+1}^d u_jy^j\gets T(x^2,y)Q(-x,y)\bmod{x^n} \\
7&\textbf{return }\left(u_{-m+1},\dots ,u_0\right)
\end{array}
$$

Khi đó ta có

$$
f\left(g\left(x\right)\right)\bmod{x^n}=\operatorname{\mathsf{Comp}}\left(f\left(y^{-1}\right),1-y\cdot g(x),\max\left\lbrace 1+\deg f,n\right\rbrace ,1\right)\bmod{x^n}
$$

Lưu ý tham số thứ ba là do $g(0)$ có thể khác $0$. Nếu $\deg f\geq n$ thì lúc này không thể cắt cụt $f(x)$ để tính $f\left(g(x)\right)$; chúng ta cũng có thể chọn tính $f(g)=f\circ \left(x+g(0)\right)\circ \left(g-g(0)\right)$, khi đó có thể lấy $F:=f\left(x+g(0)\right)\bmod{x^n}$ và $G:=g-g(0)$ để chuyển sang tính $\operatorname{\mathsf{Comp}}\left(F\left(y^{-1}\right),1-y\cdot G(x),n,1\right)$.

Ngoài ra, do ràng buộc khi gọi hàm, ở bước kết thúc đệ quy cuối cùng, $Q(0,y)^{-1}$ có thể suy ra trực tiếp mà không cần dùng thuật toán nghịch đảo nhân của chuỗi lũy thừa hình thức; ta chỉ cần tính một phép nhân rồi trích xuất các hệ số cần thiết.

## Các dạng hợp đặc biệt thường gặp

Các [Hàm sơ cấp đa thức](./elementary-func.md) thường dùng đều có thể tính thông qua phép hợp:

$$
\begin{aligned}
g(0)=1&,\space g^{-1}=1+(1-g)+(1-g)^2+\cdots \\
g(0)=1&,\space \log g=-\dfrac{1-g}{1}-\dfrac{(1-g)^2}{2}-\dfrac{(1-g)^3}{3}-\cdots \\
g(0)=0&,\space \exp g=1+\dfrac{g}{1!}+\dfrac{g^2}{2!}+\dfrac{g^3}{3!}+\cdots \\
g(0)=1&,\space g^e=1+\dfrac{e}{1!}(g-1)+\dfrac{e(e-1)}{2!}(g-1)^2+\cdots
\end{aligned}
$$

Trong việc tính nghịch đảo hợp, chúng ta cũng sẽ sử dụng hàm lũy thừa.

### Phép thế Kronecker

Trước khi phân tích độ phức tạp thời gian, ta hãy xem xét cách thực hiện phép nhân đa thức hai biến. Một ý tưởng là "đóng gói" các hệ số; phương pháp này được Kronecker đưa ra vào năm 1882 bằng cách thông qua $y\mapsto x^N$ để quy phép nhân trên $R\left\lbrack x,y\right\rbrack$ về phép nhân trên $R\left\lbrack x\right\rbrack$, nhưng đòi hỏi $N$ phải đủ lớn.

Giả sử $\deg_x \left(AB\right)<N$, khi đó sau khi tính $A\left(x,x^N\right)B\left(x,x^N\right)$ ta vẫn có thể khôi phục lại $A(x,y)B(x,y)$, và thời gian "đóng gói" cùng "mở gói" là tuyến tính.

Ta sử dụng phép thế Kronecker rồi tính phép nhân đa thức một biến. Không khó để thấy rằng khi $n$ là lũy thừa của $2$, thuật toán trên có thể hoàn thành trong thời gian $O\left(\mathsf{M}\left(n\right)\log n\right)$, vì ở mỗi bước đệ quy, bậc của $y$ tăng gấp đôi nhưng bậc của $x$ giảm một nửa.

??? note "Code mẫu ([P5373【模板】多项式复合函数](https://www.luogu.com.cn/problem/P5373))"
    Code đã được đơn giản hóa và chỉnh sửa một chút so với thuật toán gốc để ngắn gọn hơn.
    
    ```cpp
    --8<-- "docs/math/code/poly/comp-rev/comp_1.cpp"
    ```

## Nghịch đảo hợp của chuỗi lũy thừa hình thức

Cho trước $f\in x\mathbb{C}\left\lbrack\left\lbrack x\right\rbrack\right\rbrack$ và $f'(0)\neq 0$, hãy tìm $g(x)\bmod{x^n}$ thỏa mãn $f(g)\equiv g(f)\equiv x\pmod{x^n}$.

Theo [Đảo ngược Lagrange](./lagrange-inversion.md), với $n>1,k\geq 0$ ta có

$$
\left\lbrack x^{n-1}\right\rbrack f(x)^k=\frac{k}{n-1}\left\lbrack x^{n-1-k}\right\rbrack \left(\frac{g(x)}{x}\right)^{-(n-1)}
$$

Nghĩa là nếu ta có thể tính được $\left\lbrack x^{n-1}\right\rbrack f(x)^k$ với $k=0,1,\dots ,n-1$, thì có thể tìm được nghịch đảo hợp của nó.

Kinoshita và Li chỉ ra rằng ta có thể xét hàm hữu tỷ hai biến

$$
\frac{1}{1-y\cdot f(x)}=\sum_{j\geq 0}f(x)^jy^j
$$

Và bài toán này có một dạng tổng quát hơn là bài toán Power Projection: ta xét việc tính

$$
u:=\left\lbrack x^{n-1}\right\rbrack\frac{P(x,y)}{Q(x,y)}\bmod{y^m}
$$

Khi $n-1=0$, hiển nhiên có $u=\dfrac{P(0,y)}{Q(0,y)}\bmod{y^m}$; ngược lại ta có

$$
\frac{P(x,y)}{Q(x,y)}=\frac{P(x,y)Q(-x,y)}{Q(x,y)Q(-x,y)}=\frac{U_e\left(x^2,y\right)+xU_o\left(x^2,y\right)}{V\left(x^2,y\right)}
$$

Khi đó

$$
\begin{aligned}
u&=\begin{cases}
\left\lbrack x^{n-1}\right\rbrack\dfrac{U_e\left(x^2,y\right)}{V\left(x^2,y\right)}&\text{ if }n-1\text{ is even,} \\
\left\lbrack x^{n-1}\right\rbrack\dfrac{xU_o\left(x^2,y\right)}{V\left(x^2,y\right)}&\text{ if }n-1\text{ is odd.}
\end{cases} \\
&=\begin{cases}
\left\lbrack x^{\left\lceil n/2\right\rceil-1}\right\rbrack\dfrac{U_e\left(x,y\right)}{V\left(x,y\right)}&\text{ if }n-1\text{ is even,} \\
\left\lbrack x^{\left\lceil n/2\right\rceil-1}\right\rbrack\dfrac{U_o\left(x,y\right)}{V\left(x,y\right)}&\text{ if }n-1\text{ is odd.}
\end{cases}
\end{aligned}
$$

Ta đưa ra mã giả của nó:

$$
\begin{array}{ll}
&\textbf{Algorithm }\operatorname{\mathsf{PowProj}}\left(P(x,y),Q(x,y),n,m\right)\text{:} \\
&\textbf{Input}\text{: }P,Q\in\mathbb{C}\left\lbrack x,y\right\rbrack ,n,m\in\mathbb{N}_{>0}\text{.} \\
&\textbf{Output}\text{: }\left\lbrack x^{n-1}\right\rbrack\dfrac{P(x,y)}{Q(x,y)}\bmod{y^m}\text{.} \\
&\textbf{Require}\text{: }\left\lbrack x^0y^0\right\rbrack Q=1\text{.} \\
1&\textbf{while }n>1\textbf{ do} \\
2&\qquad U(x,y)\gets P(x,y)Q(-x,y)\bmod{x^n}\bmod{y^m} \\
3&\qquad \textbf{if }n-1\text{ is even }\textbf{then} \\
4&\qquad\qquad P(x,y)\gets \sum_{j=0}^{\left\lceil n/2\right\rceil +1}\left(\left\lbrack x^{2j}\right\rbrack U(x,y)\right)x^j \\
5&\qquad \textbf{else} \\
6&\qquad\qquad P(x,y)\gets \sum_{j=0}^{\left\lceil n/2\right\rceil +1}\left(\left\lbrack x^{2j+1}\right\rbrack U(x,y)\right)x^j \\
7&\qquad \textbf{end if} \\
8&\qquad V(x,y)\gets Q(x,y)Q(-x,y)\bmod{x^n}\bmod{y^m} \\
9&\qquad Q(x,y)\gets \sum_{j=0}^{\left\lceil n/2\right\rceil +1}\left(\left\lbrack x^{2j}\right\rbrack V(x,y)\right)x^j \\
10&\qquad n\gets \left\lceil n/2\right\rceil \\
11&\textbf{end while} \\
12&\textbf{return }\left(\frac{P(0,y)}{Q(0,y)}\bmod{y^m}\right)
\end{array}
$$

Tương tự, ta cũng có thể suy ra trực tiếp $Q(0,y)^{-1}$ mà không cần tính nghịch đảo nhân của chuỗi lũy thừa hình thức, khi đó thuật toán nghịch đảo hợp là

$$
\begin{array}{ll} &\textbf{Algorithm }\operatorname{\mathsf{Rev}}(f(x),n)\text{:} \\
&\textbf{Input}\text{: }f\in x\mathbb{C}\left\lbrack\left\lbrack x\right\rbrack\right\rbrack, f'(0)\neq 0,n\in\mathbb{N}_{\geq 2}\text{.} \\
&\textbf{Output}\text{: }g(x)\bmod{x^n} \text{ such that }f(g)\equiv g(f)\equiv x\pmod{x^n}\text{.} \\
1&t\gets f'(0) \\
2&F(x)\gets f\left(t^{-1}x\right) \\
3&\sum_{k=0}^{n-1}a_ky^k\gets \operatorname{\mathsf{PowProj}}\left(1,1-y\cdot F(x),n,n\right) \\
4&G(x)\gets \sum_{k=1}^{n-1}\frac{n-1}{k}a_{k}x^{n-1-k} \\
5&H(x)\gets \left(G(x)^{1/(n-1)}\right)^{-1}\bmod{x^{n-1}} \\
6&\textbf{return }\left((t^{-1}x) \circ \left(x\cdot H\right)\right)
\end{array}
$$

??? note "Code mẫu ([P5809【模板】多项式复合逆](https://www.luogu.com.cn/problem/P5809))"
    Code đã được đơn giản hóa và chỉnh sửa một chút so với thuật toán gốc để ngắn gọn hơn.
    
    ```cpp
    --8<-- "docs/math/code/poly/comp-rev/rev_1.cpp"
    ```

### Suy ra từ nguyên lý chuyển vị

Bài toán Power Projection là chuyển vị của bài toán Modular Composition; Kinoshita và Li chỉ ra rằng thuật toán hợp ở phần trước có thể thu được trực tiếp bằng cách chuyển vị thuật toán Power Projection. Tương tự, nếu một tối ưu hóa có thể áp dụng cho thuật toán Power Projection, nó cũng có thể áp dụng cho thuật toán Modular Composition. Chúng tôi xin lược bỏ phần chi tiết.

## Tài liệu tham khảo

1.  Yasunori Kinoshita, Baitian Li.[Power Series Composition in Near-Linear Time](https://arxiv.org/abs/2404.05177). FOCS 2024.
2.  Alin Bostan, Ryuhei Mori.[A Simple and Fast Algorithm for Computing the N-th Term of a Linearly Recurrent Sequence](https://arxiv.org/abs/2008.08822). SOSA 2021: 118-132
3.  R. P. Brent and H. T. Kung. 1978.[Fast Algorithms for Manipulating Formal Power Series](https://doi.org/10.1145/322092.322099). J. ACM 25, 4 (Oct. 1978), 581–595.
4.  Daniel J. Bernstein. "[Fast multiplication and its applications](https://cr.yp.to/papers.html#multapps)." Pages 325–384 in Algorithmic number theory: lattices, number fields, curves and cryptography, edited by Joe Buhler, Peter Stevenhagen, Cambridge University Press, 2008, ISBN 978-0521808545.
