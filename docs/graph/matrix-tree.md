author: pw384, s0cks5, Watersail2005, Xeonacid

Định lý Ma trận–Cây (Matrix-Tree Theorem) giải quyết bài toán đếm số cây khung của một đồ thị.

## Quy ước ký hiệu trong bài

Các đồ thị trong bài viết này, dù vô hướng hay có hướng, đều cho phép cạnh bội (cạnh song song), nhưng mặc định không có khuyên (self-loop).

??? note "Trường hợp có khuyên"
    Khuyên không ảnh hưởng đến số lượng cây khung, khi tính ma trận Laplace chỉ cần không tính khuyên vào là được. Tuy nhiên, khi đếm số chu trình Euler theo định lý BEST, bậc của đỉnh cần phải tính cả khuyên.

### Trường hợp đồ thị vô hướng

Cho $G$ là một đồ thị vô hướng có $n$ đỉnh. Định nghĩa ma trận bậc $D(G)$ là

$$
D_{ii}(G) = \mathrm{deg}(i),\ D_{ij} = 0,\ i\neq j.
$$

Đặt $\#e(i,j)$ là số cạnh nối giữa đỉnh $i$ và đỉnh $j$, và định nghĩa ma trận kề $A$ là

$$
A_{ij}(G)=A_{ji}(G)=\#e(i,j),\ i\neq j.
$$

Định nghĩa ma trận Laplace (còn gọi là ma trận Kirchhoff) $L$ là

$$
L(G) = D(G) - A(G).
$$

Ký hiệu số lượng tất cả các cây khung của đồ thị $G$ là $t(G)$.

### Trường hợp đồ thị có hướng

Cho $G$ là một đồ thị có hướng có $n$ đỉnh. Định nghĩa ma trận bậc ra $D^\mathrm{out}(G)$ là

$$
D^\mathrm{out}_{ii}(G) = \mathrm{deg}^\mathrm{out}(i),\ D^\mathrm{out}_{ij} = 0,\ i\neq j.
$$

Tương tự, định nghĩa ma trận bậc vào $D^\mathrm{in}(G)$.

Đặt $\#e(i,j)$ là số cạnh có hướng từ đỉnh $i$ đến đỉnh $j$, và định nghĩa ma trận kề $A$ là

$$
A_{ij}(G)=\#e(i,j),\ i\neq j.
$$

Định nghĩa ma trận Laplace bậc ra $L^\mathrm{out}$ là

$$
L^\mathrm{out}(G) = D^\mathrm{out}(G) - A(G).
$$

Định nghĩa ma trận Laplace bậc vào $L^\mathrm{in}$ là

$$
L^\mathrm{in}(G) = D^\mathrm{in}(G) - A(G).
$$

Ký hiệu số lượng tất cả các cây hướng gốc (arborescence hướng về gốc) có gốc $k$ của đồ thị $G$ là $t^\mathrm{root}(G,k)$. Cây hướng gốc là đồ thị có đồ thị nền là một cây, với tất cả các cạnh đều hướng về nút cha.

Ký hiệu số lượng tất cả các cây hướng lá (arborescence hướng ra lá) có gốc $k$ của đồ thị $G$ là $t^\mathrm{leaf}(G,k)$. Cây hướng lá là đồ thị có đồ thị nền là một cây, với tất cả các cạnh đều hướng về nút con.

## Phát biểu định lý

Định lý Ma trận–Cây có nhiều dạng khác nhau.

Định nghĩa $[n]=\{1,2,\cdots,n\}$, ma trận con $A_{S,T}$ của ma trận $A$ là ma trận thu được bằng cách chọn các phần tử $A_{i,j}\pod{i\in S,j\in T}$.

???+ note "Định lý 1 (Định lý Ma trận–Cây, đồ thị vô hướng, dạng định thức)"
    Với đồ thị vô hướng $G$ và mọi $k$, ta đều có
    
    $$
    t(G) = \det L(G)_{[n]\setminus\{k\},[n]\setminus\{k\}}.
    $$
    
    Nói cách khác, mọi định thức con chính cấp $n-1$ của ma trận Laplace của đồ thị vô hướng đều bằng nhau, và đều bằng số cây khung của đồ thị.

???+ note "Hệ quả 1 (Định lý Ma trận–Cây, đồ thị vô hướng, dạng giá trị riêng)"
    Giả sử $\lambda_1\ge\lambda_2\ge\cdots\ge\lambda_{n-1}\ge\lambda_n=0$ là $n$ giá trị riêng của $L(G)$, khi đó ta có
    
    $$
    t(G) = \frac{1}{n}\lambda_1\lambda_2\cdots\lambda_{n-1}.
    $$

???+ note "Định lý 2 (Định lý Ma trận–Cây, cây hướng gốc trên đồ thị có hướng, dạng định thức)"
    Với đồ thị có hướng $G$ và mọi $k$, ta đều có
    
    $$
    t^\mathrm{root}(G,k) = \det L^\mathrm{out}(G)_{[n]\setminus\{k\},[n]\setminus\{k\}}.
    $$
    
    Nói cách khác, định thức con chính thu được khi xóa hàng thứ $k$ và cột thứ $k$ của ma trận Laplace bậc ra của đồ thị có hướng bằng số cây hướng gốc có gốc $k$.

Do đó, nếu muốn đếm tất cả các cây hướng gốc của một đồ thị, ta chỉ cần duyệt qua mọi gốc $k$ và tính tổng các $t^\mathrm{root}(G,k)$.

???+ note "Định lý 3 (Định lý Ma trận–Cây, cây hướng lá trên đồ thị có hướng, dạng định thức)"
    Với đồ thị có hướng $G$ và mọi $k$, ta đều có
    
    $$
    t^\mathrm{leaf}(G,k) = \det L^\mathrm{in}(G)_{[n]\setminus\{k\},[n]\setminus\{k\}}.
    $$
    
    Nói cách khác, định thức con chính thu được khi xóa hàng thứ $k$ và cột thứ $k$ của ma trận Laplace bậc vào của đồ thị có hướng bằng số cây hướng lá có gốc $k$.

Do đó, nếu muốn đếm tất cả các cây hướng lá của một đồ thị, ta chỉ cần duyệt qua mọi gốc $k$ và tính tổng các $t^\mathrm{leaf}(G,k)$.

???+ note "Chú thích"
    Cây hướng gốc còn được gọi là cây hướng nội (in-tree), nhưng vì khi tính cây hướng nội ta lại dùng bậc ra, để tránh gây nhầm lẫn giữa $\mathrm{in}$ và $\mathrm{out}$, nên ta dùng cách gọi là cây hướng gốc.

## Chứng minh định lý

Nhận thấy dạng của các định lý trên rất giống nhau, ở đây ta đưa ra một cách chứng minh thống nhất, đồng thời mở rộng các kết luận trước đó sang đồ thị có trọng số.

Ý tưởng chính của chứng minh như sau:

-   Trước tiên, mọi trường hợp đều có thể quy về trường hợp đếm cây hướng gốc trên đồ thị có hướng;
-   Sử dụng ngôn ngữ ma trận để đưa ra điều kiện cần và đủ để một số cạnh được chọn tạo thành cây hướng gốc;
-   Liên hệ thao tác chọn cạnh với định thức của ma trận Laplace thông qua công thức Cauchy–Binet;
-   Cuối cùng, chuyển kết luận dạng định thức sang dạng giá trị riêng.

### Bổ đề: Công thức Cauchy–Binet

???+ note "Bổ đề 1 (Cauchy–Binet)"
    Cho ma trận $A$ cỡ $n\times m$ và ma trận $B$ cỡ $m\times n$, khi đó ta có
    
    $$
    \det(AB)=\sum_{S\subset[m];~|S|=n}\det A_{[n],S}\det B_{S,[n]},
    $$
    
    trong đó ký hiệu tổng có nghĩa là $S$ chạy qua tất cả các tập con cỡ $n$ của $[m]$. Nếu $n>m$, tất yếu $\det(AB)=0$.

??? note "Chứng minh (Góc nhìn tổ hợp)"
    Tham khảo mô hình của bài [「NOI2021」Giao điểm đường đi](https://loj.ac/p/3533), trước hết xét ý nghĩa tổ hợp của định thức như sau. Với ma trận $C$ cấp $n\times n$, dựng đồ thị có hướng không chu trình (DAG) $G=(V,E)$. Trong đó, tập đỉnh là $V=[2]\times[n]\subset\mathbb R^2$, tức hai cột điểm trên mặt phẳng. Ký hiệu cột điểm bên trái là $L=\{l_i=(1,i):i\in[n]\}$, cột điểm bên phải là $R=\{r_i=(2,i):i\in[n]\}$; còn tập cạnh có hướng là $E=\{(l_i,r_j):i,j\in[n]\}$, với trọng số cạnh $w(l_i,r_j)=C_{i,j}$. Trong đồ thị, gọi một tập con cạnh cỡ $n$ là $E^\sigma\subset E$ là một bộ đường đi nếu các điểm đầu của chúng đôi một khác nhau và các điểm cuối cũng đôi một khác nhau. Rõ ràng, bộ đường đi $E^\sigma$ và hoán vị $\sigma$ trên $[n]$ có thể tương ứng một-một. Nhận thấy rằng, nếu vẽ một bộ đường đi lên mặt phẳng, các cạnh này có thể cắt nhau từng đôi một, và số giao điểm này (tính cả bội) chính bằng số nghịch thế của $\sigma$. Đó là vì cạnh $(l_i,r_{\sigma(i)})$ và cạnh $(l_j,r_{\sigma(j)})$ cắt nhau khi và chỉ khi $(i-j)(\sigma(i)-\sigma(j))< 0$, tức đây là một cặp nghịch thế. Để thuận tiện, ta gọi tính chẵn lẻ của số nghịch thế của hoán vị tương ứng, tức tính chẵn lẻ của số giao điểm của bộ đường đi đó, là tính chẵn lẻ của bộ đường đi. Vì vậy, nếu đếm các bộ đường đi này theo trọng số, lấy số bộ đường đi có số giao điểm chẵn trừ đi số bộ đường đi có số giao điểm lẻ, ta sẽ thu được khai triển Leibniz của định thức:
    
    $$
    \det(C)=\sum_{\sigma\in S_n}\mathrm{sgn}(\sigma)\prod_{i\in[n]}C_{i,\sigma(i)},
    $$
    
    trong đó, $S_n$ là nhóm hoán vị trên $[n]$, còn $\mathrm{sgn}(\sigma)$ là dấu của hoán vị $\sigma$ (bằng $1$ khi số nghịch thế là chẵn; bằng $-1$ khi số nghịch thế là lẻ).
    
    Sau khi hiểu ý nghĩa tổ hợp của định thức, ta có thể dùng mô hình tổ hợp sau để chứng minh công thức Cauchy–Binet. Với ma trận $A$ cỡ $n\times m$ và ma trận $B$ cỡ $m\times n$, dựng đồ thị có hướng không chu trình $G=(V,E)$. Trong đó, tập đỉnh là $V=L\cup D\cup R$, với $L=\{l_i=(1,i):i\in[n]\}$, $D=\{d_i=(2,i):i\in[m]\}$ và $R=\{r_i=(3,i):i\in[n]\}$; còn tập cạnh có hướng là $E=E_L\cup E_R$, với $E_L=\{(l_i,d_j):i\in[n],j\in[m]\}$ và $E_R=\{(d_j,r_i):j\in[m],i\in[n]\}$, lần lượt được gán trọng số cạnh $w(l_i,d_j)=A_{i,j}$ và $w(d_j,r_i)=B_{j,i}$. Tương tự, xét các bộ đường đi từ $L$ qua $D$ đến $R$ (các đường đi đôi một không dùng chung đỉnh), đếm theo trọng số, rồi lấy số bộ đường đi có số giao điểm chẵn trừ đi số bộ đường đi có số giao điểm lẻ. Dưới đây ta sẽ chỉ ra hai vế của công thức Cauchy–Binet lần lượt tính đại lượng này theo hai cách.
    
    Đối với vế trái, dựa trên đồ thị $G$ mô tả ở trên, dựng đồ thị mới $G'$ có tập đỉnh $V'=L\cup R$, tập cạnh $E'=\{(l_i,r_j):i,j\in[n]\}$, và với cạnh $(l_i,r_j)$ gán trọng số $\sum_{k\in[m]}A_{i,k}B_{k,j}$, tức tổng có trọng số của các đường đi đơn từ $l_i$ đến $r_j$ trong đồ thị gốc $G$. Trọng số cạnh này chính là $(AB)_{i,j}$. Điều này tương đương với việc rút gọn đồ thị 3 tầng nói trên thành đồ thị 2 tầng. Tuy nhiên, các bộ đường đi (tính theo trọng số) trong đồ thị 2 tầng $G'$ không tương ứng một-một với các bộ đường đi trong đồ thị 3 tầng $G$. Do trong đồ thị 2 tầng, mỗi đường đi đều tương ứng với một số đường đi đơn trong đồ thị 3 tầng, nên khi đếm bộ đường đi trên đồ thị 2 tầng, ta cần nhân các trọng số lại, điều này tương đương với việc ghép cặp các tập đường đi tương ứng trong đồ thị 3 tầng, tất yếu sẽ dẫn đến trường hợp dùng chung đỉnh trung gian. Nhưng các cặp đường đi dùng chung đỉnh trung gian này không đóng góp vào đáp án cuối cùng, vì với $i_1< i_2$, $j_1< j_2$ và đỉnh trung gian $d$ bất kỳ, luôn tồn tại hai cặp đường đi đơn $(l_{i_1}\rightarrow d\rightarrow r_{j_1}, l_{i_2}\rightarrow d\rightarrow r_{j_2})$ và $(l_{i_1}\rightarrow d\rightarrow r_{j_2}, l_{i_2}\rightarrow d\rightarrow r_{j_1})$, mà tính chẵn lẻ của số giao điểm của hai bộ đường đi này trong đồ thị 3 tầng chắc chắn trái ngược nhau, bởi vì nếu chỉ nhìn điểm đầu và điểm cuối thì hai bộ đường đi đã đổi chỗ điểm cuối cho nhau. Do đó, các đường đi dùng chung đỉnh trung gian này khi đếm trên đồ thị 2 tầng rút gọn sẽ triệt tiêu lẫn nhau. Đối với các trường hợp còn lại, nếu đã cố định điểm đầu và điểm cuối của hai đường đi, thì bất kể chọn các điểm trung gian như thế nào (miễn là không chọn cùng một điểm), tính chẵn lẻ của số giao điểm của hai đường đi này sẽ không đổi. Vì vậy, mọi bộ đường đi trong đồ thị gốc $G$ tương ứng với một bộ đường đi trong $G'$ đều có cùng tính chẵn lẻ. Do đó, $\det(AB)$ cung cấp một cách tính hiệu số bộ đường đi đã nêu ở trên.
    
    Đối với vế phải, nó tương đương với việc duyệt qua tất cả các tổ hợp đỉnh trung gian có thể. Với bất kỳ tập đỉnh trung gian $S\subset D=[m]$ thỏa $|S|=n$, xét riêng bộ đường đi từ $L$ đến $S$ và bộ đường đi từ $S$ đến $R$, ta có thể nối lại để được bộ đường đi từ $L$ đến $R$, và tích hợp của các hoán vị tương ứng với hai bộ đường đi đầu chính bằng hoán vị tương ứng với bộ đường đi sau, do đó tích tính chẵn lẻ của hai bộ đường đi đầu bằng tính chẵn lẻ của bộ đường đi sau. Vì vậy, hiệu số đếm các bộ đường đi có tập đỉnh trung gian là $S$ chính bằng tích của hiệu số đếm các bộ đường đi từ $L$ đến $S$ và hiệu số đếm các bộ đường đi từ $S$ đến $R$. Lấy tổng theo mọi $S$ có thể, ta thu được vế phải, do đó nó chính là hiệu số bộ đường đi đã nêu ở trên.

??? note "Chứng minh (Góc nhìn đại số)"
    Chứng minh tổ hợp ở trên thực chất có thể dịch từng chữ sang chứng minh đại số. Ở đây ta trình bày một chứng minh đại số khác mang tính kỹ thuật cao hơn, sử dụng một vài kết luận quen thuộc. Khi $m< n$, định thức bằng $0$, vì
    
    $$
    \mathrm{rank}(AB)\le \min\{\mathrm{rank}(A),\mathrm{rank}(B)\}\le m< n.
    $$
    
    Khi $m=n$, công thức Cauchy–Binet chính là: định thức của tích các ma trận vuông bằng tích các định thức của các ma trận vuông đó.
    
    Khi $m>n$, chú ý rằng
    
    $$
    x^{m-n}\det(xI_n+AB) = \det(xI_m+BA).
    $$
    
    Lại theo kết luận đã biết, hệ số của $x^{n-k}$ trong $\det(xI_n+C)$ là tổng tất cả các định thức con chính cấp $k$ của $C$. Do đó, so sánh hệ số hai vế của đẳng thức trên, ta có
    
    $$
    \det(AB) = \sum_{S\subset[m];~|S|=n}\det (BA)_{S,S} = \sum_{S\subset[m];~|S|=n}\det B_{S,[n]}\det A_{[n],S} = \sum_{S\subset[m];~|S|=n}\det A_{[n],S}\det B_{S,[n]}.
    $$
    
    Ở đây, dấu bằng thứ hai sử dụng kết luận của trường hợp $m=n$.

### Mô tả cấu trúc đồ thị bằng ma trận liên thuộc

Với đồ thị có hướng $G=(V,E)$ có $n$ đỉnh, $m$ cạnh, và mỗi cạnh $e$ được gán trọng số $w(e)$. Từ đó, ta có thể định nghĩa ma trận liên thuộc bậc ra cỡ $m\times n$

$$
M^\mathrm{out}_{ij}=\begin{cases}
\sqrt{w(e_i)},&\exists u(e_i=(v_j,u)),\\
0,&\textrm{otherwise},
\end{cases}
$$

và ma trận liên thuộc bậc vào cỡ $m\times n$

$$
M^\mathrm{in}_{ij}=\begin{cases}
\sqrt{w(e_i)},&\exists u(e_i=(u,v_j)),\\
0,&\textrm{otherwise}.
\end{cases}
$$

Mỗi hàng của chúng đều ghi lại một cạnh: ma trận liên thuộc bậc ra $M^\mathrm{out}$ ghi lại đỉnh đầu của cạnh, còn ma trận liên thuộc bậc vào $M^\mathrm{in}$ ghi lại đỉnh cuối của cạnh.

Tính toán đơn giản cho thấy

$$
D^\mathrm{out}(G) = (M^\mathrm{out})^T M^\mathrm{out},\ A(G) = (M^\mathrm{out})^T M^\mathrm{in},\ D^\mathrm{in}(G) = (M^\mathrm{in})^T M^\mathrm{in}.
$$

Suy ra

$$
L^\mathrm{out}(G) = (M^\mathrm{out})^T (M^\mathrm{out}-M^\mathrm{in}),\ L^\mathrm{in}(G) = (M^\mathrm{in}-M^\mathrm{out})^T M^\mathrm{in}.
$$

Công thức Cauchy–Binet ở trên cho thấy, định thức con chính của ma trận Laplace thực chất là tổng của một loạt các cấu trúc con. Mỗi cấu trúc con đều phản ánh tính chất của đồ thị con tương ứng.

???+ note "Bổ đề 2"
    Với tập con đỉnh $W\subseteq V$ và tập con cạnh $S\subseteq E$, nếu chúng thỏa mãn $|W|=|S|\le n$, thì khi đồ thị con $T=(V,S)$ là một rừng hướng gốc có tập gốc là $V\setminus W$, biểu thức tương ứng
    
    $$
    \det(M^\mathrm{out}_{S,W})\det(M^\mathrm{out}_{S,W}-M^\mathrm{in}_{S,W})
    $$
    
    bằng $\prod_{e\in S}w(e)$, ký hiệu là $w(T)$; ngược lại, biểu thức này bằng $0$.

??? note "Chứng minh"
    Không mất tính tổng quát, giả sử $w(e)=1$. Điều này dựa vào tính đa tuyến tính của định thức: mỗi hàng của mỗi định thức đều có thể rút nhân tử $\sqrt{w(e)}$ ra ngoài, và tích của các nhân tử này là $w(T)$.
    
    Trước hết phân tích điều kiện để hai nhân tử bằng $0$. Nhân tử thứ nhất $\det(M^\mathrm{out}_{S,W})$ có tối đa một số khác $0$ trên mỗi hàng, đó là $+1$. Nếu có bất kỳ hàng nào toàn số $0$, hoặc có hai hàng mà $+1$ nằm ở cùng một cột, thì định thức đó chắc chắn bằng $0$. Do đó, định thức này khác $0$ khi và chỉ khi mỗi hàng và mỗi cột đều có đúng một số $+1$, tức là đỉnh đầu của mọi cạnh trong $S$ đều nằm trong $W$, và mỗi đỉnh trong $W$ đều là đỉnh đầu của đúng một cạnh trong $S$. Để $T$ trở thành một rừng hướng gốc với tập gốc $V\setminus W$, một điều kiện cần là ngoại trừ các gốc, mọi đỉnh đều có đúng một nút cha, điều này tất yếu làm cho nhân tử này khác $0$; nhưng chiều ngược lại chưa chắc đúng vì không đảm bảo được việc không tồn tại chu trình, nên ta cần khảo sát thêm nhân tử thứ hai. Lưu ý rằng đỉnh cuối của các cạnh trong $S$ không nhất thiết phải nằm trong $W$.
    
    Giả sử nhân tử thứ nhất khác $0$, khi đó đồ thị con $T$ là một rừng hướng gốc khi và chỉ khi trong $T$ không có chu trình. Lúc này, nhân tử sau $\det(M^\mathrm{out}_{S,W}-M^\mathrm{in}_{S,W})$ có một số $+1$ trên mỗi hàng, và có thể có một hoặc không có số $-1$ nào. Đối với cạnh có đỉnh cuối cũng nằm trong $W$, nếu đỉnh cuối của $e_i$ là đỉnh đầu của $e_j$, thì bằng cách cộng hàng tương ứng với $e_j$ vào hàng tương ứng với $e_i$, ta có thể khử số $-1$ trong hàng của $e_i$. Có thể hình dung lúc này hàng đó mô tả đường đi đơn nối tiếp nhau của $e_i$ và $e_j$. Nếu hàng đó xuất hiện một số $-1$ mới, chứng tỏ đỉnh cuối của $e_j$ cũng nằm trong $W$, và vị trí của $-1$ chính là đỉnh cuối của $e_j$; khi đó, ta lại tiếp tục tìm cạnh có đỉnh đầu là đỉnh cuối của $e_j$ để cộng thêm vào hàng đó. Cạnh như vậy luôn tồn tại, vì lập luận ở đoạn trên đã chỉ ra mỗi đỉnh trong $W$ đều là đỉnh đầu của đúng một cạnh trong $S$. Quá trình này tiếp diễn cho đến khi hàng đó không còn xuất hiện $-1$ nữa, tương đương với việc liên tục thêm cạnh mới vào đường đi đơn $e_i\rightarrow e_j\rightarrow \cdots\rightarrow e_k$. Lúc này, nếu hàng đó chỉ còn lại một số $+1$, chứng tỏ đỉnh cuối của $e_k$ không nằm trong tập đỉnh được chọn $W$, quá trình kết thúc; nếu cạnh vừa thêm vào vừa khéo triệt tiêu số $+1$ hiện có, tức hàng đó chỉ còn lại toàn số $0$, chứng tỏ đỉnh cuối của cạnh mới $e_k$ chính là đỉnh đầu của cạnh ban đầu $e_i$, tức là đã xuất hiện một chu trình; nếu quá trình này không bao giờ kết thúc, thì đường đi đã đi vào một chu trình, và các hàng tương ứng với các cạnh trên chu trình đó cũng sẽ biến thành $0$. Do đó, điều kiện cần và đủ để không có chu trình là định thức này qua các phép biến đổi trên có thể đưa về dạng mà mỗi hàng có đúng một số $+1$. Vì vị trí của các số $+1$ này là đỉnh đầu của các cạnh tương ứng với từng hàng, nên ma trận thu được lúc này thực chất chính là $M^\mathrm{out}_{S,W}$, suy ra định thức của chúng bằng nhau.
    
    Tóm lại, nếu $T$ không phải là rừng hướng gốc, thì hoặc $\det(M^\mathrm{out}_{S,W})=0$, hoặc $\det(M^\mathrm{out}_{S,W}-M^\mathrm{in}_{S,W})=0$; ngược lại, cả hai đều khác $0$, và tích của chúng bằng $\left(\det(M^\mathrm{out}_{S,W})\right)^2=1$.

### Định lý Ma trận–Cây cho đồ thị có hướng có trọng số

Bây giờ ta có thể chứng minh kết quả chính của bài viết. Các định lý Ma trận–Cây đã nêu trước đó đều là trường hợp đặc biệt của định lý này.

???+ note "Định lý 4 (Định lý Ma trận–Cây, cây hướng gốc trên đồ thị có hướng có trọng số, dạng định thức)"
    Với mọi $k$, ta đều có
    
    $$
    \sum_{T\in\mathcal T^\mathrm{root}(G,k)}w(T)=\det L^\mathrm{out}(G)_{[n]\setminus\{k\},[n]\setminus\{k\}}.
    $$
    
    Trong đó, $\mathcal T^\mathrm{root}(G,k)$ là tập hợp các cây hướng gốc có gốc $k$ của $G$.

??? note "Chứng minh"
    Đặt $W=[n]\setminus\{k\}$ là tập hợp các đỉnh còn lại sau khi bỏ đỉnh $k$. Khi đó, theo công thức Cauchy–Binet, vế phải có thể viết là
    
    $$
    \det L^\mathrm{out}(G)_{W,W} = \sum_{S\subset[m];~|S|=n-1}\det(M^\mathrm{out}_{S,W})\det(M^\mathrm{out}_{S,W}-M^\mathrm{in}_{S,W}).
    $$
    
    Duyệt qua mọi $S$, theo Bổ đề 2, khi và chỉ khi $T=(V,S)$ tạo thành một rừng hướng gốc có tập gốc $V\setminus W=\{k\}$, tức là $T$ là một cây hướng gốc có gốc $k$, thì vế phải cộng thêm một lượng $w(T)$.

Khi $w(e)=1$, trọng số của mỗi cây đều là $1$, thì vế trái chính là số lượng tất cả các cây, tức $t^\mathrm{root}(G,k)$, từ đó thu được Định lý 2. Tương tự như trên, ta có thể mở rộng trực tiếp kết luận sang cây hướng lá, từ đó thu được Định lý 3. Cuối cùng, để thu được công thức đếm cây khung trên đồ thị vô hướng, ta có thể áp dụng hệ quả sau.

???+ note "Hệ quả 2 (Định lý Ma trận–Cây, đồ thị vô hướng có trọng số, dạng định thức)"
    Với đồ thị vô hướng $G$ và mọi $k$, ta đều có
    
    $$
    \sum_{T\in\mathcal T(G)}w(T) = \det L(G)_{[n]\setminus\{k\},[n]\setminus\{k\}}.
    $$
    
    Trong đó, $\mathcal T(G)$ là tập hợp các cây khung của $G$. Điều này cũng cho thấy mọi định thức con chính cấp $(n-1)$ của $L(G)$ đều bằng nhau.

??? note "Chứng minh"
    Với đồ thị vô hướng $G=(V,E)$, ta có thể dựng đồ thị có hướng $G'=(V,E')$, trong đó $E'=\{(v_i,v_j):(v_i,v_j)\in E\}\cup\{(v_j,v_i):(v_i,v_j)\in E\}$, tức là mỗi cạnh vô hướng trong $G$ đều được tách thành hai cạnh có hướng ngược chiều nhau trong đồ thị có hướng. Lấy $k$ bất kỳ, khi đó các cây hướng gốc có gốc $k$ trong $G'$ tương ứng một-một với các cây khung trong $G$. Từ vế trước sang vế sau, chỉ cần bỏ hướng của các cạnh và bỏ việc chọn gốc; từ vế sau sang vế trước, chỉ cần bắt đầu từ gốc $k$ đã chọn, định hướng từng cạnh hướng về phía gốc. Do đó, ta có
    
    $$
    \sum_{T\in\mathcal T(G)}w(T) = \sum_{T\in\mathcal T^\mathrm{root}(G',k)}w(T) = \det L^\mathrm{out}(G')_{[n]\setminus\{k\},[n]\setminus\{k\}} = \det L(G)_{[n]\setminus\{k\},[n]\setminus\{k\}}.
    $$
    
    Ở đây đã sử dụng kết luận $L^\mathrm{out}(G')=L(G)$, điều này dễ dàng kiểm chứng trực tiếp.

### Dạng giá trị riêng

Ta vẫn xét kết luận trên đồ thị có hướng trước tiên.

???+ note "Định lý 5"
    Với đồ thị có hướng $G$, định nghĩa đa thức nhiều biến
    
    $$
    \chi(x_1,\cdots,x_n)=\det(\mathrm{diag}(x_1,\cdots,x_n)-L^\mathrm{out}(G)).
    $$
    
    Trong đó, $\mathrm{diag}(x_1,\cdots,x_n)$ chỉ ma trận đường chéo với các phần tử trên đường chéo là $x_1,\cdots,x_n$. Khi đó,
    
    $$
    (-1)^{n-r}[x_{k_1}\cdots x_{k_r}]\chi(x_1,\cdots,x_n)
    $$
    
    chính bằng tổng trọng số (số lượng có trọng số) các rừng hướng gốc có tập gốc là $\{k_1,\cdots,k_r\}$ của $G$.

??? note "Chứng minh"
    Làm tương tự chứng minh Định lý 4, chú ý rằng nếu đặt $W=[n]\setminus\{k_1,\cdots,k_r\}$, thì biểu thức trong định lý chính là $\det L^\mathrm{out}(G)_{W,W}$ (điều này có thể quan sát trực tiếp từ khai triển Leibniz của định thức). Theo công thức Cauchy–Binet, nó bằng
    
    $$
    \det L^\mathrm{out}(G)_{W,W} = \sum_{S\subset[m];~|S|=n-r}\det(M^\mathrm{out}_{S,W})\det(M^\mathrm{out}_{S,W}-M^\mathrm{in}_{S,W}).
    $$
    
    Duyệt qua mọi $S$, theo Bổ đề 2, khi và chỉ khi $T=(V,S)$ tạo thành một rừng hướng gốc có tập gốc $V\setminus W=\{k_1,\cdots,k_r\}$, vế phải cộng thêm một lượng $w(T)$.

Thay $x$ vào tất cả các ẩn số, ta thu được đa thức đặc trưng của ma trận Laplace

$$
P(x) = \det(xI-L^\mathrm{out}(G)) = \chi(x,\cdots,x).
$$

???+ note "Bổ đề 3"
    Ma trận Laplace $L^\mathrm{out}(G)$ có ít nhất một giá trị riêng bằng $0$.

??? note "Chứng minh"
    Chỉ cần chứng minh định thức của nó bằng $0$ là đủ. Làm tương tự chứng minh Định lý 4 và 5, lấy $W=[n]$ (tức tập gốc là rỗng), khi đó giá trị của định thức này phải bằng số lượng rừng hướng gốc có $0$ cây. Điều này không tồn tại, nên định thức đó bằng $0$.

???+ note "Hệ quả 3"
    Với đồ thị có hướng $G$, tổng trọng số của tất cả các rừng hướng gốc gồm $k$ cây bằng hệ số
    
    $$
    (-1)^{n-k}[x^k]P(x).
    $$

??? note "Chứng minh"
    Chỉ cần lấy tổng theo tất cả các cách chọn $k$ gốc có thể là được.

Định nghĩa rừng khung $k$ thành phần ($k$-spanning forest) là một đồ thị con bao trùm của đồ thị sao cho đồ thị con này có $k$ thành phần liên thông và không có chu trình.

???+ note "Hệ quả 4"
    Ký hiệu tập hợp các rừng khung $k$ thành phần của đồ thị vô hướng $G$ là $\mathcal T_k(G)$, $P(x)=\det(xI-L(G))$ là đa thức đặc trưng của ma trận Laplace của nó, khi đó
    
    $$
    \sum_{T\in\mathcal T_k(G)}w(T)Q(T) = (-1)^{n-k}[x^k]P(x).
    $$
    
    Trong đó, $Q(T)$ là tích số đỉnh của từng thành phần liên thông trong rừng $T$. Đặc biệt, khi $k=1$, ta có $Q(T)=n$, do đó
    
    $$
    n\sum_{T\in\mathcal T(G)}w(T) = \lambda_1\lambda_2\cdots\lambda_{n-1}.
    $$

??? note "Chứng minh"
    Làm tương tự chứng minh Hệ quả 2, ta có thể sử dụng trực tiếp kết luận của Hệ quả 3. Mỗi rừng hướng gốc gồm $k$ cây trong đồ thị có hướng đều tương ứng với một rừng khung $k$ thành phần trong đồ thị vô hướng. Tuy nhiên, vì mỗi rừng khung $k$ thành phần $T$ có $Q(T)$ cách chọn gốc, nên nó sẽ xuất hiện trong $Q(T)$ rừng hướng gốc của đồ thị có hướng.

## Ứng dụng

### Công thức Cayley

???+ note "Hệ quả 5 (Cayley)"
    Số cây không gốc có gán nhãn kích thước $n$ là $n^{n-2}$.

??? note "Chứng minh"
    Tương đương, ta chỉ cần tìm số lượng cây khung của đồ thị đầy đủ $n$ đỉnh bằng $n^{n-2}$ là đủ. Để làm vậy, viết ma trận Laplace
    
    $$
    L(G) = \left(\begin{matrix} n-1 & -1 & \cdots & -1 \\ -1 & n-1 & \cdots & -1 \\ \vdots & \vdots & \ddots & \vdots \\ -1 & -1 & \cdots & n-1  \end{matrix}\right)_{n\times n}.
    $$
    
    Tính một định thức con chính bất kỳ của nó, ta có
    
    $$
    \det(nI_{n-1}-{\bf 1}{\bf 1}^T) = n^{n-1}\det(I_{n-1}-n^{-1}{\bf 1}{\bf 1}^T) = n^{n-1}(1-n^{-1}{\bf 1}^T{\bf 1}) = n^{n-1}(1-(n-1)/n) = n^{n-2}.
    $$
    
    Áp dụng Định lý 1 sẽ thu được kết luận.

### Định lý BEST

Kiến thức tiên quyết: [Đồ thị Euler](./euler.md)

Định lý này liên hệ số lượng chu trình Euler trong đồ thị Euler có hướng với số lượng cây hướng gốc của đồ thị đó, qua đó giải quyết bài toán đếm số chu trình Euler trong đồ thị có hướng. Lưu ý rằng bài toán đếm số chu trình Euler trong đồ thị vô hướng bất kỳ là #P-đầy đủ (#P-complete).

Khi cài đặt thuật toán này, trước tiên cần kiểm tra xem đồ thị đã cho có phải là đồ thị Euler hay không, loại bỏ tất cả các đỉnh có bậc bằng $0$, sau đó dựng đồ thị để tính số cây hướng gốc, rồi áp dụng định lý BEST để thu được số chu trình Euler. Lưu ý rằng nếu đề bài yêu cầu đếm số chu trình Euler bắt đầu từ một đỉnh cho trước, ta cần nhân thêm đáp án với bậc ra của đỉnh đó, tương đương với việc chọn cạnh đầu tiên trong chu trình.

Trước khi chứng minh định lý BEST, ta cần biết kết luận sau.

???+ note "Tính chất (Điều kiện nhận biết đồ thị có hướng có chu trình Euler)"
    Một đồ thị có hướng có chu trình Euler khi và chỉ khi các đỉnh có bậc khác $0$ liên thông mạnh với nhau, và bậc ra bằng bậc vào ở mọi đỉnh.

Đối với đồ thị Euler, vì bậc ra và bậc vào bằng nhau, ta có thể lược bỏ chỉ số trên và ký hiệu chung là $\mathrm{deg}(v)$. Định lý BEST có thể phát biểu như sau.

???+ note "Định lý 6 (Định lý BEST)"
    Cho $G$ là đồ thị Euler có hướng, $k$ là một đỉnh bất kỳ, khi đó tổng số chu trình Euler phân biệt $\mathrm{ec}(G)$ của $G$ là
    
    $$
    \mathrm{ec}(G) = t^\mathrm{root}(G,k)\prod_{v\in V}(\deg (v) - 1)!.
    $$
    
    Điều này cũng cho thấy, với hai đỉnh bất kỳ $k, k'$ của đồ thị Euler $G$, ta đều có $t^\mathrm{root}(G,k)=t^\mathrm{root}(G,k')$.

??? note "Chứng minh"
    Ý tưởng chính của chứng minh là thiết lập tương ứng giữa các chu trình Euler xuất phát từ $k$ với các cây hướng gốc có gốc $k$ cùng các hoán vị của các cạnh ra tại mỗi đỉnh. Sau khi cố định chu trình Euler xuất phát từ $k$, đẳng thức đếm cần chứng minh tương đương với
    
    $$
    \mathrm{deg}(k)\mathrm{ec}(G) = t^\mathrm{root}(G,k)\deg(k)!\prod_{v\neq k}(\deg (v) - 1)!.
    $$
    
    Phép dựng tương ứng với ý nghĩa tổ hợp của phép đếm này như sau. Với một chu trình Euler bắt đầu tại $k$, dựa vào thứ tự xuất hiện của từng cạnh trong chu trình, ta có thể dựng ra
    
    -   Một cây hướng gốc có gốc $k$, gồm các cạnh ra cuối cùng tại tất cả các đỉnh không phải gốc, tức $t^\mathrm{root}(G,k)$ cách,
    -   Thứ tự sắp xếp của tất cả các cạnh ra tại gốc $k$, tức $\mathrm{deg}(k)!$ cách, và
    -   Thứ tự sắp xếp của tất cả các cạnh ra tại mỗi đỉnh không phải gốc $v\neq k$ ngoại trừ cạnh ra cuối cùng, tức $(\mathrm{deg}(v)-1)!$ cách.
    
    Dưới đây ta sẽ chỉ ra ánh xạ thu được từ phép dựng này là một song ánh.
    
    Một mặt, cho trước một chu trình Euler, ta cần chứng minh các cạnh ra cuối cùng tại tất cả các đỉnh không phải gốc tạo thành một cây hướng gốc. Theo phép dựng, mỗi đỉnh không phải gốc trong cây đúng thật chỉ có một cạnh ra, nên ta chỉ cần chứng minh các cạnh ra này không tạo thành chu trình. Nhận thấy rằng, nếu sắp xếp tất cả các đỉnh theo thứ tự lần xuất hiện cuối cùng của chúng trong chu trình Euler, thì cạnh ra cuối cùng của một đỉnh không phải gốc chắc chắn trỏ tới một đỉnh có thứ tự đứng sau nghiêm ngặt. Nếu tồn tại chu trình, thì trong chu trình đó phải có một đỉnh có thứ tự đứng sau cùng; vì nó nằm trong chu trình nên nó trỏ tới một đỉnh có thứ tự không đứng sau nó, điều này mâu thuẫn với nhận xét trên. Do đó, các cạnh ra cuối cùng của các đỉnh không phải gốc chắc chắn tạo thành một cây hướng gốc.
    
    Mặt khác, cho trước một cây hướng gốc bất kỳ và thứ tự sắp xếp của các cạnh ra còn lại, ta có thể khôi phục lại một chu trình Euler sao cho chu trình Euler này qua phép dựng trên sẽ thu được đúng cây hướng gốc và thứ tự sắp xếp các cạnh ra còn lại đã cho. Để làm vậy, chỉ cần xuất phát từ gốc $k$, mỗi khi đến một đỉnh, ta đều dựa theo thứ tự sắp xếp các cạnh ra đã cho tại đỉnh đó, chọn cạnh ra đứng đầu tiên chưa từng đi qua làm cạnh ra lần này trong chu trình Euler; nếu tất cả các cạnh ra trong danh sách sắp xếp tại đỉnh đó đều đã đi qua hết, thì chọn cạnh ra của đỉnh đó trong cây hướng gốc làm cạnh ra lần này trong chu trình Euler. Vì đồ thị là đồ thị Euler, bậc vào của mỗi đỉnh đều bằng bậc ra, nên quá trình này sẽ không thể dừng lại ở một đỉnh không phải gốc, tức đường đi thu được chắc chắn là một chu trình. Để chứng minh đường đi thu được là một chu trình Euler hợp lệ, chỉ cần chứng minh quá trình này đi qua được tất cả các cạnh.
    
    Nếu không thể, thì chắc chắn có một cạnh ra nào đó của một đỉnh $v$ nào đó chưa được đi qua. Xét đỉnh $v$. Đỉnh $v$ không thể là gốc, vì quá trình sẽ kết thúc ở gốc; nếu gốc vẫn còn cạnh ra dư, điều này mâu thuẫn với việc quá trình đã kết thúc. Do đó, $v$ chắc chắn không phải là gốc. Theo quá trình mô tả ở trên, hễ đỉnh không phải gốc $v$ còn bất kỳ cạnh ra nào chưa đi, thì cạnh ra $e$ của đỉnh không phải gốc đó trong cây chắc chắn chưa được đi qua. Đặt $e=(v,u)$. Vì một cạnh vào nào đó của $u$ chưa được đi qua, theo tính chất bậc ra bằng bậc vào của $u$, chắc chắn có một cạnh ra nào đó của $u$ chưa được đi qua. Sau đó, ta có thể xét tương tự với đỉnh $u$. Các suy luận này đã dịch chuyển đỉnh đang xét từ $v$ sang $u$, tức là di chuyển một bước dọc theo cây hướng gốc về phía gốc của cây. Bằng quy nạp, ta có thể chứng minh lúc này chắc chắn có một cạnh ra nào đó của gốc $k$ chưa được đi qua. Phần trên đã chỉ ra điều này là không thể, nên dẫn đến mâu thuẫn. Điều này chứng tỏ đường đi thu được ở đoạn trên đúng là một chu trình Euler hợp lệ.
    
    Có thể kiểm chứng các ánh xạ này đều là đơn ánh, do đó chúng tất yếu đều là song ánh. Mệnh đề ban đầu được chứng minh.

## Cài đặt

Viết ra ma trận Laplace theo đồ thị, xóa một hàng và một cột, rồi tính định thức của ma trận thu được. Để tính định thức có thể sử dụng phương pháp khử Gauss.

Ví dụ, số cây khung của một đồ thị hình vuông là

$$
\begin{pmatrix}
2 & 0 & 0 & 0 \\
0 & 2 & 0 & 0 \\
0 & 0 & 2 & 0 \\
0 & 0 & 0 & 2 \end{pmatrix}-\begin{pmatrix}
0 & 1 & 0 & 1 \\
1 & 0 & 1 & 0 \\
0 & 1 & 0 & 1 \\
1 & 0 & 1 & 0 \end{pmatrix}=\begin{pmatrix}
2 & -1 & 0 & -1 \\
-1 & 2 & -1 & 0 \\
0 & -1 & 2 & -1 \\
-1 & 0 & -1 & 2 \end{pmatrix}
$$

$$
\begin{vmatrix}
2 & -1 & 0 \\
-1 & 2 & -1 \\
0 & -1 & 2 \end{vmatrix} = 4
$$

Có thể giải quyết bằng khử Gauss với độ phức tạp thời gian là $O(n^3)$.

??? note "Cài đặt"
    ```cpp
    #include <algorithm>
    #include <cmath>
    #include <cstdlib>
    #include <cstring>
    #include <iostream>
    using namespace std;
    constexpr double eps = 1e-7;
    
    struct matrix {
      static constexpr int MAXN = 20;
      int n, m;
      double mat[MAXN][MAXN];
    
      matrix() { memset(mat, 0, sizeof(mat)); }
    
      void print() {
        cout << "MATRIX " << n << " " << m << endl;
        for (int i = 0; i < n; i++) {
          for (int j = 0; j < m; j++) {
            cout << mat[i][j] << "\t";
          }
          cout << endl;
        }
      }
    
      void random(int n) {
        this->n = n;
        this->m = n;
        for (int i = 0; i < n; i++)
          for (int j = 0; j < n; j++) mat[i][j] = rand() % 100;
      }
    
      void initSquare() {
        this->n = 4;
        this->m = 4;
        memset(mat, 0, sizeof(mat));
        mat[0][1] = mat[0][3] = -1;
        mat[1][0] = mat[1][2] = -1;
        mat[2][1] = mat[2][3] = -1;
        mat[3][0] = mat[3][2] = -1;
        mat[0][0] = mat[1][1] = mat[2][2] = mat[3][3] = 2;
        this->n--;  // Bỏ một hàng
        this->m--;  // Bỏ một cột
      }
    
      double gauss() {
        double ans = 1;
        for (int i = 0; i < n; i++) {
          int sid = i;
          for (int j = i + 1; j < n; j++)
            if (abs(mat[j][i]) > abs(mat[sid][i])) sid = j;
          if (abs(mat[sid][i]) <= eps) return 0;
          if (sid != i) {
            for (int j = 0; j < n; j++) swap(mat[sid][j], mat[i][j]);
            ans = -ans;
          }
          for (int j = i + 1; j < n; j++) {
            double ratio = mat[j][i] / mat[i][i];
            for (int k = 0; k < n; k++) {
              mat[j][k] -= mat[i][k] * ratio;
            }
          }
        }
        for (int i = 0; i < n; i++) ans *= mat[i][i];
        return ans;
      }
    };
    
    int main() {
      srand(1);
      matrix T;
      // T.random(2);
      T.initSquare();
      T.print();
      double ans = T.gauss();
      T.print();
      cout << ans << endl;
    }
    ```

## Bài tập ví dụ

???+ note "Ví dụ 1: [「HEOI2015」Phòng của Tiểu Z](https://loj.ac/problem/2122)"
    **Lời giải** Bài toán thuần túy áp dụng Định lý Ma trận–Cây. Coi mỗi căn phòng trống như một đỉnh, dựng đồ thị theo thông tin đầu vào, sau khi có ma trận Laplace thì xóa tùy ý hàng thứ $i$ và cột thứ $i$ của $L$, rồi tính định thức của định thức con này. Cách tính định thức là khử Gauss về ma trận tam giác trên rồi nhân các phần tử trên đường chéo. Ngoài ra, bài này cần thực hiện khử Gauss trên $\mathbb{Z}/10^9\mathbb{Z}$, chỉ cần áp dụng thuật toán Euclid chia lấy dư là được.

???+ note "Ví dụ 2: [「FJOI2007」Virus hình bánh xe](https://www.luogu.com.cn/problem/P2144)"
    **Lời giải** Bài này có nhiều cách giải, trong đó dùng Định lý Ma trận–Cây là cách trực tiếp nhất. Khi đầu vào là $n$, dễ dàng viết ra ma trận Laplace cấp $n+1$ của nó là:
    
    $$
    L_n = \begin{bmatrix}
    n&  -1&  -1&  -1&  \cdots&  -1&  -1\\
    -1&  3&  -1&  0&  \cdots&  0&  -1\\
    -1&  -1&  3&  -1&  \cdots&  0&  0\\
    -1&  0&  -1&  3&  \cdots&  0&  0\\
    \vdots&  \vdots&  \vdots&  \vdots&  \ddots&  \vdots&  \vdots\\
    -1&  0&  0&  0&  \cdots&  3&  -1\\
    -1&  -1&  0&  0&  \cdots&  -1&  3\\
    \end{bmatrix}_{n+1}
    $$
    
    Tính định thức của định thức con cấp $n$ của nó là được, phần còn lại chỉ là tính toán số lớn (BigInt).

??? note "Ví dụ 2+"
    Tăng giới hạn dữ liệu của Ví dụ 2, yêu cầu $n\leq 100000$, nhưng đáp án lấy modulo 1000007. (Bài này đòi hỏi một số kiến thức đại số tuyến tính)
    
    **Lời giải** Sau khi suy ra công thức truy hồi thì dùng lũy thừa ma trận nhanh để tính.
    
    Quá trình suy ra công thức truy hồi:
    
    Nhận thấy ma trận thu được sau khi xóa hàng 1 và cột 1 của $L_n$ rất có quy luật, do đó thực chất ta đang tính định thức của ma trận
    
    $$
    M_n = \begin{bmatrix}
    3&  -1&  0&  \cdots&  0&  -1\\
    -1&  3&  -1&  \cdots&  0&  0\\
    0&  -1&  3&  \cdots&  0&  0\\
    \vdots&  \vdots&  \vdots&  \ddots&  \vdots&  \vdots\\
    0&  0&  0&  \cdots&  3&  -1\\
    -1&  0&  0&  \cdots&  -1&  3\\
    \end{bmatrix}_{n}
    $$
    
    Khai triển định thức của $M_n$ theo cột đầu tiên, ta được
    
    $$
    \det M_n = 3\det \begin{bmatrix}
    3&  -1&  \cdots&  0&  0\\
    -1&  3&  \cdots&  0&  0\\
    \vdots&  \vdots&  \ddots&  \vdots&  \vdots\\
    0&  0&  \cdots&  3&  -1\\
    0&  0&  \cdots&  -1&  3\\
    \end{bmatrix}_{n-1} + \det\begin{bmatrix}
    -1&  0&  \cdots&  0&  -1\\
    -1&  3&  \cdots&  0&  0\\
    \vdots&  \vdots&  \ddots&  \vdots&  \vdots\\
    0&  0&  \cdots&  3&  -1\\
    0&  0&  \cdots&  -1&  3\\
    \end{bmatrix}_{n-1} + (-1)^n \det\begin{bmatrix}
    -1&  0&  \cdots&  0&  -1\\
    3&  -1&  \cdots&  0&  0\\
    -1&  3&  \cdots&  0&  0\\
    \vdots&  \vdots&  \ddots&  \vdots&  \vdots\\
    0&  0&  \cdots&  3&  -1\\
    \end{bmatrix}_{n-1}
    $$
    
    Ký hiệu định thức của ba ma trận trên là $d_{n-1}, a_{n-1}, b_{n-1}$.  
    Nhận thấy $d_n$ là định thức tam đường chéo (tridiagonal), áp dụng phương pháp khai triển tương tự ta thu được công thức truy hồi $d_n=3d_{n-1}-d_{n-2}$. Tương tự, dùng phương pháp khai triển ta thu được $a_{n-1}=-d_{n-2}-1$, và $(-1)^n b_{n-1}=-d_{n-2}-1$.  
    Thay các công thức truy hồi này vào biểu thức trên, ta được:
    
    $$
    \det M_n = 3d_{n-1}-2d_{n-2}-2
    $$
    
    $$
    d_n = 3d_{n-1}-d_{n-2}
    $$
    
    Từ đó dự đoán $\det M_n$ cũng là dãy truy hồi tuyến tính bậc hai không thuần nhất. Dùng phương pháp hệ số bất định ta thu được công thức truy hồi cuối cùng là
    
    $$
    \det M_n = 3\det M_{n-1} - \det M_{n-2} + 2
    $$
    
    Viết lại thành $(\det M_n+2) = 3(\det M_{n-1}+2) - (\det M_{n-2} + 2)$, sau đó dùng lũy thừa ma trận nhanh là có thể tính ra đáp án.

???+ note "Ví dụ 3: [「BZOJ3659」WHICH DREAMED IT](https://hydro.ac/p/bzoj-P3659)"
    **Lời giải** Bài này là ứng dụng trực tiếp của định lý BEST, nhưng cần chú ý rằng do đề bài quy định "hai cách hoàn thành nhiệm vụ được coi là khác nhau khi và chỉ khi thứ tự sử dụng chìa khóa khác nhau", nên với mỗi chu trình Euler, phòng số 1 có thể xuất phát theo bất kỳ cạnh ra nào, do đó đáp án còn phải nhân thêm bậc ra của phòng số 1.

???+ note "Ví dụ 4: [「Tỉnh tuyển liên hợp 2020 A」Bài tập về nhà](https://loj.ac/p/3304)"
    **Lời giải** Trước tiên cần dùng nghịch đảo Möbius để chuyển về tính tổng trọng số cạnh của tất cả các cây khung, vì phần này ít liên quan đến bài viết nên lược bỏ.
    
    Viết các phần tử của định thức dưới dạng $w_ix+1$, đáp án cuối cùng là hệ số bậc nhất của định thức, vì đáp án thực chất là tổng của (số cây khung sau khi cố định một cạnh $\times$ trọng số của cạnh đó), nên cạnh được nhân với hệ số bậc nhất chính là cạnh được cố định. Lúc này có thể bỏ qua các hạng tử có bậc cao hơn 1, độ phức tạp là $O(n^3)$.
    
    [「Tập huấn tỉnh tuyển Bắc Kinh 2019」Đếm cây khung](https://www.luogu.com.cn/problem/P5296) là trường hợp tổng quát hơn: tính tổng lũy thừa bậc $k$ của tổng trọng số cây khung, chỉ cần dựng phần tử của định thức theo cách tương tự, chi tiết xem lời giải trên Luogu.

???+ note "Ví dụ 5: [AGC051D C4](https://atcoder.jp/contests/agc051/tasks/agc051_d)"
    **Lời giải** Đếm số chu trình Euler trên đồ thị vô hướng là bài toán #P-đầy đủ, nhưng đồ thị trong bài này khá đơn giản: khi đã xác định được trong các cạnh $S-T$ có bao nhiêu cạnh hướng từ $S$ tới $T$, ta có thể xác định được phương án định hướng của 3 cạnh còn lại, sau đó áp dụng trực tiếp định lý BEST để thu được cách làm $O(a+b+c+d)$.
