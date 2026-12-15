Phương pháp ký hiệu hóa (symbolic method) là một phương pháp chuyển đổi nhanh chóng các đối tượng tổ hợp thành hàm sinh. Chúng ta sẽ xem xét các phép toán cụ thể được định nghĩa trên tập hợp, từ đó suy ra các phép toán hàm sinh tương ứng.

Ta gọi một lớp tổ hợp (hoặc gọi tắt là lớp) là $(\mathcal{A},\lvert \cdot \rvert)$, trong đó $\mathcal{A}$ là tập hợp các đối tượng tổ hợp, còn hàm $\lvert \cdot \rvert$ ánh xạ mỗi đối tượng tổ hợp tới một số nguyên không âm, thường được gọi là hàm kích thước. Lưu ý rằng số nguyên không âm này phải hữu hạn. Ví dụ, đối với string có bảng chữ cái $\lbrace 0,1\rbrace$, ta có thể đặt độ dài string làm hàm kích thước của nó; đối với cây hoặc đồ thị, có thể đặt số lượng đỉnh làm hàm kích thước, nhưng điều này không phải tuyệt đối, cũng có thể đặt hàm kích thước của một số đỉnh đặc biệt bằng $0$, v.v.

Bài viết này là bản tóm lược dựa trên chương 1 của cuốn sách Analytic Combinatorics.

## Hệ thống không đánh nhãn

Trong hệ thống không đánh nhãn, ta sẽ sử dụng hàm sinh thông thường (OGF). Đối với tập $\mathcal{A}$, OGF tương ứng của nó được ký hiệu là

$$
A(z)=\sum_{\alpha\in\mathcal{A}}z^{\lvert \alpha \rvert}=\sum_{n\geq 0}a_nz^n
$$

Ta quy ước sử dụng cùng một nhóm chữ cái để biểu diễn hàm sinh tương ứng của cùng một lớp, ví dụ dùng $a_n$ để biểu diễn $\lbrack z^n\rbrack A(z)$ tức hệ số của $z^n$ trong $A(z)$, dùng $\mathcal{A}_n$ để biểu diễn tập hợp các đối tượng có hàm kích thước bằng $n$ trong $\mathcal{A}$ (do đó $a_n=\operatorname{card}(\mathcal{A}_n)$ trong đó $\operatorname{card}$ là lực lượng (cardinality)).

Bài viết này sẽ không thảo luận về tính khả chấp (admissibility), bạn đọc có thể tham khảo nội dung trong tài liệu tham khảo.

Dưới đây sẽ giới thiệu hai loại lớp tổ hợp và đối tượng tổ hợp đặc biệt:

-   Ký hiệu $\epsilon$ là đối tượng trung hòa (neutral object) và $\mathcal{E}=\lbrace \epsilon \rbrace$ là lớp trung hòa (neutral class). Kích thước của đối tượng trung hòa là $0$, OGF của lớp trung hòa là $E(z)=1$.
-   Ký hiệu $\circ$ hoặc $\bullet$ là đối tượng nguyên tử (atom object) và $\mathcal{Z}_{\circ}=\lbrace \circ\rbrace$ hoặc $\mathcal{Z}_{\bullet}=\lbrace \bullet\rbrace$ hoặc viết tắt là $\mathcal{Z}$ là lớp nguyên tử (atom class). Kích thước của đối tượng nguyên tử là $1$, OGF của lớp nguyên tử là $Z(z)=z$.

Hai lớp tổ hợp $\mathcal{A}$ và $\mathcal{B}$ đẳng cấu theo nghĩa tổ hợp được ký hiệu là $\mathcal{A}=\mathcal{B}$ hoặc $\mathcal{A}\cong\mathcal{B}$, nhưng chỉ khi phép đẳng cấu đó không tầm thường thì mới sử dụng ký hiệu sau.

Ta có

$$
\mathcal{A}\cong\mathcal{E}\times \mathcal{A}\cong\mathcal{A}\times\mathcal{E}
$$

trong đó $\times$ là phép toán hai ngôi, biểu thị tích Descartes của tập hợp.

### Phép dựng hợp (rời nhau) của tập hợp

Hợp của hai lớp $\mathcal{A}$ và $\mathcal{B}$ được ký hiệu là

$$
\mathcal{A}+\mathcal{B}=(\mathcal{E}_{1}\times\mathcal{A})+(\mathcal{E}_2\times\mathcal{B})
$$

Định nghĩa như vậy để không vi phạm yêu cầu các tập hợp phải rời nhau trong lý thuyết tập hợp; ta có thể hình dung là tô màu đỏ cho các đối tượng trong $\mathcal{A}$ và tô màu xanh lam cho các đối tượng trong $\mathcal{B}$.

OGF tương ứng là

$$
A(z)+B(z)
$$

Xét

$$
A(z)+B(z)=\sum _ {\alpha\in\mathcal{A}}z^{\lvert \alpha\rvert} + \sum _ {\beta\in\mathcal{B}}z^{\lvert \beta\rvert}=\sum_{n\geq 0}(a_n+b_n)z^n
$$

tương ứng với phép cộng chuỗi lũy thừa hình thức.

### Phép dựng tích Descartes của tập hợp

Tích Descartes của hai lớp $\mathcal{A}$ và $\mathcal{B}$ được ký hiệu là

$$
\mathcal{A}\times \mathcal{B}=\left\lbrace (\alpha, \beta)\mid \alpha \in \mathcal{A},\beta\in\mathcal{B}\right\rbrace
$$

OGF tương ứng là

$$
A(z)\cdot B(z)
$$

Ta định nghĩa kích thước của $(\alpha,\beta)$ bằng tổng kích thước các thành phần cấu tạo nên nó, khi đó hiển nhiên cũng có

$$
\gamma =(\alpha_1,\alpha_2,\dots ,\alpha_n)\implies \lvert \gamma\rvert =\lvert \alpha_1\rvert +\lvert \alpha_2\rvert +\cdots +\lvert \alpha_n\rvert
$$

Do đó

$$
A(z)\cdot B(z)=\left(\sum _ {\alpha\in\mathcal{A}}z^{\lvert \alpha\rvert}\right)\left(\sum _ {\beta\in\mathcal{B}}z^{\lvert \beta\rvert}\right)=\sum _ {(\alpha, \beta)\in(\mathcal{A}\times \mathcal{B})}z^{\lvert \alpha\rvert +\lvert \beta\rvert}=\sum_{n\geq 0}\sum_{i+j=n}a_ib_jz^n
$$

tương ứng với phép nhân chuỗi lũy thừa hình thức.

### Phép dựng Sequence của tập hợp

Phép dựng Sequence sinh ra tất cả các tổ hợp có thể.

???+ note "Ví dụ"
    $$
    \begin{aligned}
    \operatorname{SEQ}(\lbrace a\rbrace)&=\lbrace \epsilon\rbrace +\lbrace a\rbrace +\lbrace (a,a)\rbrace +\lbrace (a,a,a)\rbrace +\cdots\\
    \operatorname{SEQ}(\lbrace a,b\rbrace)&=\lbrace \epsilon\rbrace +\lbrace a,b\rbrace +\lbrace (a,b)\rbrace + \lbrace(b,a)\rbrace +\lbrace (a,a)\rbrace +\lbrace (b,b)\rbrace\\
    &+\lbrace (a,b,a)\rbrace +\lbrace (a,b,b)\rbrace +\lbrace (a,a,b)\rbrace\\
    &+\lbrace (b,b,a)\rbrace +\lbrace (b,a,b)\rbrace +\lbrace (b,b,b)\rbrace +\lbrace (a,a,a)\rbrace +\lbrace (b,a,a)\rbrace\\
    &+\cdots
    \end{aligned}
    $$
    
    Có thể thấy phép dựng trên đã sinh ra các phần tử có thứ tự thành phần khác nhau như $\lbrace (a,b)\rbrace ,\lbrace (b,a)\rbrace$; có thể coi phép dựng Sequence sinh ra các tổ hợp có thứ tự.

Ta định nghĩa

$$
\operatorname{SEQ}(\mathcal{A})=\mathcal{E}+\mathcal{A}+(\mathcal{A}\times \mathcal{A})+(\mathcal{A}\times \mathcal{A}\times \mathcal{A})+\cdots
$$

và yêu cầu $\mathcal{A}_0=\varnothing$, tức là trong $\mathcal{A}$ không có đối tượng nào có kích thước bằng $0$.

OGF tương ứng là

$$
Q(A(z))=1+A(z)+A(z)^2+A(z)^3+\cdots =\frac{1}{1-A(z)}
$$

trong đó $Q$ là giả nghịch đảo Pólya (quasi-inversion).

???+ note "Ví dụ: Cây có gốc có thứ tự (ordered rooted tree)"
    Có thể dùng phép dựng Sequence để định nghĩa cây có gốc có thứ tự, tức là cây có gốc mà thứ tự giữa các nút con có ý nghĩa. Gọi lớp tổ hợp này là $\mathcal{T}$, khi đó một cây gồm một nút gốc và một Sequence các cây, tức là
    
    $$
    \mathcal{T}=\lbrace \bullet\rbrace\times\operatorname{SEQ}(\mathcal{T})
    $$
    
    OGF tương ứng là
    
    $$
    T(z)=\frac{z}{1-T(z)}
    $$
    
    Các hệ số đầu tiên là `0 1 1 2 5 14 42 132 429 1430 4862 16796`, bỏ qua số hạng hằng số chính là OEIS [A000108](http://oeis.org/A000108).

### Phép dựng Multiset của tập hợp

Phép dựng Multiset sinh ra tất cả các tổ hợp có thể, nhưng không phân biệt thứ tự giữa các phần tử thành phần.

???+ note "Ví dụ"
    $$
    \begin{aligned}
    \operatorname{MSET}(\lbrace a\rbrace)&=\lbrace \epsilon\rbrace +\lbrace a\rbrace +\lbrace (a,a)\rbrace +\lbrace (a,a,a)\rbrace +\cdots\\
    \operatorname{MSET}(\lbrace a,b\rbrace)&=\lbrace \epsilon\rbrace +\lbrace a\rbrace +\lbrace (a,a)\rbrace +\lbrace (a,a,a)\rbrace +\cdots\\
    &+\lbrace b\rbrace +\lbrace (a,b)\rbrace +\lbrace (a,a,b)\rbrace +\cdots \\
    &+\lbrace (b,b)\rbrace + \lbrace (a,b,b)\rbrace +\lbrace (a,a,b,b)\rbrace + \cdots\\
    &+\cdots
    \end{aligned}
    $$
    
    Chú ý rằng $\lbrace (b,a)\rbrace,\lbrace (a,b,a)\rbrace$ xuất hiện trong $\operatorname{SEQ}(\lbrace a,b\rbrace)$ nhưng không xuất hiện trong $\operatorname{MSET}(\lbrace a,b\rbrace)$; có thể coi Multiset sinh ra các tổ hợp không có thứ tự.

Ta định nghĩa công thức truy hồi của nó là

$$
\operatorname{MSET}(\lbrace \alpha_0,\alpha_1,\dots, \alpha_n\rbrace)=\operatorname{MSET}(\lbrace \alpha_0,\alpha_1,\dots, \alpha_{n-1}\rbrace)\times \operatorname{SEQ}(\lbrace \alpha_n\rbrace)
$$

tức là

$$
\operatorname{MSET}(\mathcal{A})=\prod _ {\alpha\in\mathcal{A}}\operatorname{SEQ}(\lbrace \alpha\rbrace)
$$

và yêu cầu $\mathcal{A}_0=\varnothing$. Hoặc cũng có thể đưa ra định nghĩa tương đương là

$$
\operatorname{MSET}(\mathcal{A})=\operatorname{SEQ}(\mathcal{A})/\mathbf{R}
$$

trong đó $\mathbf{R}$ là quan hệ tương đương, ta nói $(\alpha_1,\dots,\alpha_n)\mathbf{R}(\beta_1,\dots,\beta_n)$ khi và chỉ khi tồn tại một hoán vị $\sigma$ bất kỳ sao cho với mọi $j$ đều thỏa mãn $\beta_{j}=\alpha_{\sigma(j)}$.

OGF tương ứng là

$$
\operatorname{Exp}(A(z))=\prod _ {\alpha \in\mathcal{A}}\left(1-z^{\lvert \alpha \rvert}\right)^{-1}=\prod _ {n\geq 1}\left(1-z^n\right)^{-a_n}
$$

Chú ý rằng

$$
\ln(1+z)=\frac{z}{1}-\frac{z^2}{2}+\frac{z^3}{3}-\cdots =\sum_{n\geq 1}\frac{(-1)^{n-1}z^n}{n}
$$

và $A(z)=\exp(\ln(A(z)))$ nên

$$
\begin{aligned}
\operatorname{Exp}(A(z))&=\exp\left(\sum _ {n\geq 1}-a_n\cdot \ln\left(1-z^n\right)\right)\\
&=\exp\left(\sum _ {n\geq 1}-a_n\cdot \sum _ {m\geq 1}\frac{-z^{nm}}{m}\right)\\
&=\exp\left(\frac{A(z)}{1}+\frac{A(z^2)}{2}+\frac{A(z^3)}{3}+\cdots \right)
\end{aligned}
$$

trong đó $\operatorname{Exp}$ là hàm mũ Pólya, còn gọi là biến đổi Euler.

???+ note "Bài tập ví dụ [LOJ 6268. Phân hoạch số](https://loj.ac/p/6268)"
    **Đề bài**: Cho $f(n)$ biểu thị số cách phân hoạch $n$, hãy tính giá trị của $f(1),f(2),\dots,f(10^5)$ theo modulo $998244353$.
    
    **Lời giải**: Gọi lớp toàn thể các số nguyên dương là $\mathcal{I}$, khi đó $\mathcal{I}=\operatorname{SEQ}_{\geq 1}(\mathcal{Z})=\mathcal{Z}\times \operatorname{SEQ}(\mathcal{Z})$ (chỉ số dưới $\geq 1$ là phép dựng có ràng buộc, xem phần sau). Kết quả cần tìm chính là
    
    $$
    \operatorname{MSET}(\mathcal{I})
    $$
    
    Các hệ số đầu tiên của OGF tương ứng là `1 2 3 5 7 11 15 22 30 42` (bỏ qua số hạng hằng số), chính là OEIS [A000041](https://oeis.org/A000041).

???+ note "Bài tập ví dụ [Luogu P4389. Túi của công chúa Phó](https://www.luogu.com.cn/problem/P4389)"
    **Đề bài**: Cho $n$ loại mặt hàng có thể tích lần lượt là $v_1,\dots ,v_n$ và số nguyên dương $m$, tính số cách xếp đầy túi có thể tích $1,2,\dots,m$ (số lượng mỗi mặt hàng không giới hạn, có thể có nhiều loại mặt hàng khác nhau cùng thể tích) theo modulo $998244353$. Ràng buộc $1\leq n,m\leq 10^5$ và $1\leq v_i\leq m$.
    
    **Lời giải**: Gọi lớp tổ hợp của các mặt hàng là $\mathcal{A}$, kết quả cần tìm chính là các hệ số của OGF tương ứng với $\operatorname{MSET}(\mathcal{A})$.

???+ note "Bài tập ví dụ [Luogu P5900. Đếm cây không gốc không đánh nhãn](https://www.luogu.com.cn/problem/P5900)"
    **Đề bài**: Tính số lượng cây không gốc không đánh nhãn có $n$ đỉnh theo modulo $998244353$. Ràng buộc $1\leq n\leq 2\times 10^5$.
    
    **Lời giải**: Gọi lớp tổ hợp của cây có gốc không đánh nhãn là $\mathcal{T}$, khi đó
    
    $$
    \mathcal{T}=\lbrace \bullet\rbrace\times\operatorname{MSET}(\mathcal{T})
    $$
    
    Theo mô tả trong bài báo [The Number of Trees](https://users.math.msu.edu/users/magyarp/Math482/Otter-Trees.pdf) của Richard Otter, OGF tương ứng của cây không gốc là
    
    $$
    T(z)-\frac{1}{2}T^2(z)+\frac{1}{2}T(z^2)
    $$
    
    Các hệ số đầu tiên là `1 1 1 2 3 6 11 23 47 106` (bỏ qua số hạng hằng số), chính là OEIS [A000055](https://oeis.org/A000055).

### Phép dựng Powerset của tập hợp

Phép dựng Powerset sinh ra tất cả các tập con.

???+ note "Ví dụ"
    $$
    \begin{aligned}
    \operatorname{PSET}(\lbrace a\rbrace)&=\lbrace \epsilon\rbrace +\lbrace a\rbrace \\
    \operatorname{PSET}(\lbrace a,b\rbrace)&=\lbrace \epsilon\rbrace +\lbrace a\rbrace +\lbrace b\rbrace +\lbrace (a,b)\rbrace \\
    \operatorname{PSET}(\lbrace a,b,c\rbrace)&=\lbrace \epsilon\rbrace +\lbrace a\rbrace +\lbrace b\rbrace +\lbrace (a,b)\rbrace +\lbrace c\rbrace +\lbrace (a,c)\rbrace +\lbrace (b,c)\rbrace +\lbrace (a,b,c)\rbrace\\
    \end{aligned}
    $$

Ta định nghĩa công thức truy hồi của nó là

$$
\operatorname{PSET}(\lbrace \alpha_0,\alpha_1,\dots, \alpha_n\rbrace)=\operatorname{PSET}(\lbrace \alpha_0,\alpha_1,\dots, \alpha_{n-1}\rbrace)\times (\lbrace \epsilon\rbrace +\lbrace \alpha_n\rbrace)
$$

tức là

$$
\operatorname{PSET}(\mathcal{A})\cong \prod _ {\alpha\in\mathcal{A}}\left(\lbrace \epsilon \rbrace +\lbrace \alpha\rbrace\right)
$$

và yêu cầu $\mathcal{A}_0=\varnothing$.

OGF tương ứng là

$$
\begin{aligned}
\overline{\operatorname{Exp}}(A(z))&=\prod _ {\alpha\in\mathcal{A}}\left(1+z^{\lvert \alpha \rvert}\right)=\prod _ {n\geq 1}\left(1+z^n\right)^{a_n}\\
&=\exp\left(\sum _ {n\geq 1}a_n\cdot \ln\left(1+z^n\right)\right)\\
&=\exp\left(\sum _ {n\geq 1}a_n\cdot \sum _ {m\geq 1}\frac{(-1)^{m-1}z^{nm}}{m}\right)\\
&=\exp\left(\frac{A(z)}{1}-\frac{A(z^2)}{2}+\frac{A(z^3)}{3}-\cdots \right)
\end{aligned}
$$

trong đó $\overline{\operatorname{Exp}}$ là hàm mũ Pólya (biến thể).

Dễ dàng nhận thấy $\operatorname{PSET}(\mathcal{A})\subset \operatorname{MSET}(\mathcal{A})$.

### Phép dựng Cycle của tập hợp

Phép dựng Cycle sinh ra tất cả các tổ hợp có thể, nhưng không phân biệt các tổ hợp chỉ khác nhau bởi phép dịch vòng.

Ta định nghĩa là

$$
\operatorname{CYC}(\mathcal{A})=\left(\operatorname{SEQ}(\mathcal{A})\setminus\lbrace \epsilon\rbrace\right)/\mathbf{S}
$$

trong đó $\mathbf{S}$ là quan hệ tương đương, ta nói $(\alpha_1,\dots,\alpha_n)\mathbf{S}(\beta_1,\dots,\beta_n)$ khi và chỉ khi tồn tại một phép dịch vòng $\tau$ bất kỳ sao cho với mọi $j$ đều thỏa mãn $\beta_j=\alpha_{\tau(j)}$.

???+ note "Ví dụ"
    Để đơn giản ta cho $\texttt{a},\texttt{b}$ đều là các ký tự có kích thước $1$, ở đây chỉ liệt kê các string có kích thước $3$ và $4$:
    
    $$
    \operatorname{CYC}(\lbrace \texttt{a},\texttt{b}\rbrace)_3=\lbrace \texttt{aaa}\rbrace +\lbrace \texttt{aab}\rbrace+\lbrace \texttt{abb}\rbrace+\lbrace \texttt{bbb}\rbrace
    $$
    
    trong đó $\texttt{aab}\mathbf{S}\texttt{baa}\mathbf{S}\texttt{aba}$ chỉ giữ lại một đại diện; tương tự $\texttt{abb}\mathbf{S}\texttt{bab}\mathbf{S}\texttt{bba}$ chỉ giữ lại một đại diện.
    
    $$
    \operatorname{CYC}(\lbrace \texttt{a},\texttt{b}\rbrace)_4=\lbrace \texttt{aaaa}\rbrace +\lbrace \texttt{aaab}\rbrace+\lbrace \texttt{aabb}\rbrace+\lbrace \texttt{abbb}\rbrace+\lbrace \texttt{bbbb}\rbrace +\lbrace \texttt{abab}\rbrace
    $$
    
    trong đó có $\texttt{aaab}\mathbf{S}\texttt{baaa}\mathbf{S}\texttt{abaa}\mathbf{S}\texttt{aaba}$, $\texttt{aabb}\mathbf{S}\texttt{baab}\mathbf{S}\texttt{bbaa}\mathbf{S}\texttt{abba}$, $\texttt{abbb}\mathbf{S}\texttt{babb}\mathbf{S}\texttt{bbab}\mathbf{S}\texttt{bbba}$ và $\texttt{abab}\mathbf{S}\texttt{baba}$.

OGF tương ứng là

$$
\operatorname{Log}(A(z))=\sum _ {n\geq 1}\frac{\varphi(n)}{n}\ln\frac{1}{1-A(z^n)}
$$

trong đó $\varphi$ là hàm phi Euler, $\operatorname{Log}$ là logarit Pólya.

Do chứng minh khá phức tạp, bạn đọc có thể tham khảo bài báo [The Cycle Construction](https://epubs.siam.org/doi/10.1137/0404006) của Flajolet hoặc phần phụ lục của Analytic Combinatorics.

### Phép dựng có ràng buộc

Đối với tất cả các phép dựng trên, ta đều chưa giới hạn số lượng «thành phần» của chúng. Nếu ở chỉ số dưới của $\operatorname{SEQ}$ ta đặt một vị từ tác động lên số nguyên để ràng buộc số lượng thành phần, chẳng hạn như

$$
\operatorname{SEQ}_{=k}(\mathcal{B}),\quad \operatorname{SEQ}_{\geq k}(\mathcal{B}),\quad \operatorname{SEQ}_{1..k}(\mathcal{B})
$$

trong đó $\operatorname{SEQ}_{=k}(\mathcal{B})$ cũng thường được viết tắt là $\operatorname{SEQ}_k(\mathcal{B})$, còn $\operatorname{SEQ}_{1..k}(\mathcal{B})$ biểu thị trên đoạn $\lbrack 1..k\rbrack$.

Gọi $\mathfrak{K}$ là một phép dựng bất kỳ trong $\operatorname{SEQ},\operatorname{PSET},\operatorname{MSET},\operatorname{CYC}$ ở trên, và

$$
\mathcal{A}=\mathfrak{K}_k(\mathcal{B})
$$

tức là với $\alpha\in\mathcal{A}$ ta cần có

$$
\alpha =\lbrace (\beta_1,\beta_2,\dots ,\beta_k)\mid \beta\in\mathcal{B}\rbrace
$$

Giả sử hàm $\chi$ tác động lên đối tượng tổ hợp cho ra số lượng thành phần của nó, tức là cần cho $\chi(\alpha)=k$; ta có thể thêm một biến để «theo dõi» số lượng thành phần.

Đặt

$$
A _ {n,k}=\operatorname{card}\left\lbrace \alpha\in\mathcal{A}\mid \lvert \alpha\rvert =n,\chi(\alpha)=k\right\rbrace
$$

khi đó

$$
A(z,u)=\sum _ {n,k}A _ {n,k}u^kz^n=\sum _ {\alpha\in\mathcal{A}}z^{\lvert \alpha\rvert}u^{\chi(\alpha)}
$$

Sau đó ta chỉ cần trích xuất hệ số của $u^k$ là có thể thu được biểu thức tương ứng. Ví dụ $\mathcal{A}=\operatorname{SEQ}_k(\mathcal{B})$ có thể suy ra trực tiếp

$$
\begin{aligned}
&{}A(z,u)=\sum _ {k\geq 0}u^kB(z)^k=\frac{1}{1-uB(z)}\\
\implies &{}A(z)=B(z)^k
\end{aligned}
$$

Hiển nhiên cũng có

$$
\mathcal{A}=\operatorname{SEQ}_{\geq k}(\mathcal{B})\implies A(z)=\frac{B(z)^k}{1-B(z)}
$$

Còn đối với $\operatorname{MSET} _ k(\mathcal{B})$ và $\operatorname{PSET} _ k(\mathcal{B})$ ta đã có

$$
\begin{aligned}
&{}A(z,u)=\prod_n\left(1-uz^n\right)^{-b_n}\\
\implies &{}A(z)=\lbrack u^k\rbrack \exp\left(\frac{u}{1}B(z)+\frac{u^2}{2}B(z^2)+\frac{u^3}{3}B(z^3)+\cdots\right)
\end{aligned}
$$

và

$$
\begin{aligned}
&{}A(z,u)=\prod_n\left(1+uz^n\right)^{b_n}\\
\implies &{}A(z)=\lbrack u^k\rbrack \exp\left(\frac{u}{1}B(z)-\frac{u^2}{2}B(z^2)+\frac{u^3}{3}B(z^3)-\cdots\right)
\end{aligned}
$$

Đối với $\operatorname{CYC}_k(\mathcal{B})$ cũng tương tự.

??? note "Sử dụng công thức trên để tính OGF tương ứng của $\operatorname{MSET}_3(\mathcal{B})$ và $\operatorname{MSET}_4(\mathcal{B})$"
    Thử tính với $\mathcal{A}=\operatorname{MSET}_3(\mathcal{B})$:
    
    $$
    \begin{aligned}
    \lbrack u^3\rbrack A(z,u)&= \frac{1}{0!}\left(\lbrack u^3\rbrack 1\right)+\frac{1}{1!}\left(\lbrack u^3\rbrack \left(\frac{u}{1}B(z)+\frac{u^2}{2}B(z^2)+\frac{u^3}{3}B(z^3)+\cdots \right)\right)\\
    &+\frac{1}{2!}\left(\lbrack u^3\rbrack \left(\frac{u}{1}B(z)+\frac{u^2}{2}B(z^2)+\cdots \right)^2\right)\\
    &+\frac{1}{3!}\left(\lbrack u^3\rbrack \left(\frac{u}{1}B(z)+\cdots \right)^3\right)\\
    &=\frac{B(z)^3}{6}+\frac{B(z)B(z^2)}{2}+\frac{B(z^3)}{3}
    \end{aligned}
    $$
    
    Thử tính với $\mathcal{A}=\operatorname{MSET}_4(\mathcal{B})$:
    
    $$
    \begin{aligned}
    \lbrack u^4\rbrack A(z,u)&= \frac{1}{0!}\left(\lbrack u^4\rbrack 1\right)+\frac{1}{1!}\left(\lbrack u^4\rbrack \left(\frac{u}{1}B(z)+\frac{u^2}{2}B(z^2)+\frac{u^3}{3}B(z^3)+\frac{u^4}{4}B(z^4)+\cdots \right)\right)\\
    &+\frac{1}{2!}\left(\lbrack u^4\rbrack \left(\frac{u}{1}B(z)+\frac{u^2}{2}B(z^2)+\frac{u^3}{3}B(z^3)+\cdots \right)^2\right)\\
    &+\frac{1}{3!}\left(\lbrack u^4\rbrack \left(\frac{u}{1}B(z)+\frac{u^2}{2}B(z^2)+\cdots \right)^3\right)\\
    &+\frac{1}{4!}\left(\lbrack u^4\rbrack \left(\frac{u}{1}B(z)+\cdots \right)^4\right)\\
    &=\frac{B(z^4)}{4}+\frac{1}{2!}\left(\frac{B(z^2)^2}{4}+\frac{2B(z)B(z^3)}{3}\right)+\frac{1}{3!}\left(\frac{3B(z)^2B(z^2)}{2}\right)+\frac{B(z)^4}{4!}\\
    &=\frac{B(z)^4}{24}+\frac{B(z)^2B(z^2)}{4}+\frac{B(z)B(z^3)}{3}+\frac{B(z^2)^2}{8}+\frac{B(z^4)}{4}
    \end{aligned}
    $$

Ta nhận thấy trong $\mathcal{A}=\mathfrak{K}_k(\mathcal{B})$, $A(z)$ là một biểu thức theo $B(z),B(z^2),\dots ,B(z^k)$.

Lưu ý rằng đối với phép dựng có ràng buộc $\mathfrak{K}_k(\mathcal{B})$, không có yêu cầu $\mathcal{B}_0=\varnothing$.

???+ note "Các phép dựng có ràng buộc thường dùng"
    $$
    \begin{aligned}
    \operatorname{PSET} _ {2}(\mathcal{A})&:\quad \frac{A(z)^2}{2}-\frac{A(z^2)}{2}\\
    \operatorname{MSET} _ {2}(\mathcal{A})&:\quad \frac{A(z)^2}{2}+\frac{A(z^2)}{2}\\
    \operatorname{CYC} _ {2}(\mathcal{A})&:\quad \frac{A(z)^2}{2}+\frac{A(z^2)}{2}
    \end{aligned}
    $$
    
    $$
    \begin{aligned}
    \operatorname{PSET} _ {3}(\mathcal{A})&:\quad \frac{A(z)^3}{6}-\frac{A(z)A(z^2)}{2}+\frac{A(z^3)}{3}\\
    \operatorname{MSET} _ {3}(\mathcal{A})&:\quad \frac{A(z)^3}{6}+\frac{A(z)A(z^2)}{2}+\frac{A(z^3)}{3}\\
    \operatorname{CYC} _ {3}(\mathcal{A})&:\quad \frac{A(z)^3}{3}+\frac{2A(z^3)}{3}\\
    \end{aligned}
    $$
    
    $$
    \begin{aligned}
    \operatorname{PSET} _ {4}(\mathcal{A})&:\quad \frac{A(z)^4}{24}-\frac{A(z)^2A(z^2)}{4}+\frac{A(z)A(z^3)}{3}+\frac{A(z^2)^2}{8}-\frac{A(z^4)}{4}\\
    \operatorname{MSET} _ {4}(\mathcal{A})&:\quad \frac{A(z)^4}{24}+\frac{A(z)^2A(z^2)}{4}+\frac{A(z)A(z^3)}{3}+\frac{A(z^2)^2}{8}+\frac{A(z^4)}{4}\\
    \operatorname{CYC} _ {4}(\mathcal{A})&:\quad \frac{A(z)^4}{4}+\frac{A(z^2)^2}{4}+\frac{A(z^4)}{2}\\
    \end{aligned}
    $$

Phương pháp tính toán trên tuy hiệu quả nhưng khá rườm rà; bạn đọc có thể tham khảo các tài liệu liên quan như [Pólya Enumeration Theorem](https://mathworld.wolfram.com/PolyaEnumerationTheorem.html) và [Cycle Index](https://mathworld.wolfram.com/CycleIndex.html) trên trang web WolframMathWorld, trong đó Cycle Index cũng thường xuyên xuất hiện trong các biểu thức hàm sinh của OEIS.

???+ note "Bài tập ví dụ [LOJ 6538. Đếm nhóm alkyl (Bản tăng cường 2)](https://loj.ac/p/6538)"
    **Đề bài**: Tính số lượng cây không thứ tự có gốc gồm $n$ đỉnh sao cho bậc của đỉnh gốc không vượt quá $3$ và bậc của các đỉnh còn lại không vượt quá $4$, theo modulo $998244353$. Ràng buộc $1\leq n\leq 10^5$.
    
    **Lời giải**: Gọi lớp tổ hợp là $\mathcal{T}$, khi đó
    
    $$
    \mathcal{T}=\lbrace \bullet\rbrace\times\operatorname{MSET}_{0,1,2,3}(\mathcal{T})
    $$
    
    Hoặc đặt lớp tổ hợp $\hat{\mathcal{T}}=\mathcal{T}+\lbrace \epsilon\rbrace$, khi đó
    
    $$
    \hat{\mathcal{T}}=\lbrace \epsilon\rbrace +\lbrace \bullet\rbrace\times\operatorname{MSET}_{3}(\hat{\mathcal{T}})
    $$
    
    cũng thu được kết quả tương tự.

## Tài liệu tham khảo

-   Philippe Flajolet and Robert Sedgewick.[Analytic Combinatorics](http://algo.inria.fr/flajolet/Publications/books.html).
