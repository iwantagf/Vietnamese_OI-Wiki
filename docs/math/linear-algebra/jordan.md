## Phân tích Jordan

Giả sử $T$ là một biến đổi tuyến tính trên không gian $n$ chiều $V$. Nếu đa thức tối tiểu của $T$ là:

$$
m_A(\lambda)={(\lambda-\lambda_1)}^{r_1}{(\lambda-\lambda_2)}^{r_2}\cdots{(\lambda-\lambda_k)}^{r_k}
$$

thì theo phân tích sơ cấp, không gian $V$ có thể phân tích thành tổng trực tiếp của các không gian con:

$$
V=V_1\oplus V_2\oplus\cdots\oplus V_k
$$

trong đó $V_i=N\left({(A-\lambda_i I)}^{r_i}\right)$, với $A$ là ma trận tương ứng của $T$, và các không gian con này đều bất biến dưới tác dụng của $T$.

Đặt biến đổi $T_i$ là phép chiếu của $V$ lên không gian con $V_i$, tức là xây dựng đa thức $u_i(T)$ sao cho:

-   $$
    T_i=u_i(T)\frac{m_A(T)}{{(T-\lambda_i T_e)}^{r_i}}
    $$
-   $$
    T_1+T_2+\cdots+T_k=T_e
    $$

trong đó $T_e$ biểu thị biến đổi đồng nhất của không gian $V$. Khi đó ta có tính chất:

-   Thu hẹp của biến đổi $T_i$ lên không gian $V_i$, ký hiệu ${T_i|}_{V_i}$, là biến đổi đồng nhất của không gian $V_i$.
-   Nếu $i$ khác $j$, thu hẹp của biến đổi $T_i$ lên không gian $V_j$, ký hiệu ${T_i|}_{V_j}$, là biến đổi không của không gian $V_j$.

Do đó biến đổi $T_i$ ánh xạ mỗi vectơ $\xi$ của không gian $V$ thành thành phần $\xi_i$ của nó trong không gian $V_i$.

Xây dựng biến đổi:

$$
T_D=\lambda_1 T_1+\lambda_2 T_2+\cdots+\lambda_k T_k
$$

Vì mỗi biến đổi $T_i$ đều là một đa thức của biến đổi $T$, nên biến đổi $T_D$ cũng là một đa thức của biến đổi $T$, do đó mỗi không gian con $V_i$ đều bất biến dưới biến đổi $T_D$.

Từ đẳng thức trên có thể thấy, thu hẹp ${T_D|}_{V_i}$ của biến đổi $T_D$ lên không gian con $V_i$ là một phép vị tự của không gian con $V_i$, với hệ số vị tự là $\lambda_i$. Vì vậy, biến đổi $T_D$ chéo hóa được.

Xây dựng:

$$
T_N=T-T_D
$$

Khi đó biến đổi $T_N$ cũng là một đa thức của biến đổi $T$, nên mỗi không gian con $V_i$ đều bất biến dưới biến đổi $T_N$. Với mọi vectơ $\xi_i$ trong không gian con $V_i$, ta có:

$$
{T_N}^{r_i}(\xi_i)={(T-T_D)}^{r_i}(\xi_i)={(T-\lambda_i T_i)}^{r_i}(\xi_i)=0
$$

Đặt $r$ là giá trị lớn nhất trong tất cả các $r_i$, khi đó với mọi vectơ $\xi$ trong không gian $V$, lũy thừa bậc $r$ của biến đổi $T_N$ ánh xạ vectơ $\xi$ về vectơ không. Do đó biến đổi $T_N$ là một biến đổi lũy linh.

Như vậy, mọi biến đổi $T$ của không gian $V$ đều có thể viết thành:

$$
T=T_D+T_N
$$

trong đó $T_D$ chéo hóa được, còn $T_N$ là một biến đổi lũy linh. Vì $T_D$ và $T_N$ đều là đa thức của biến đổi $T$, nên tích của chúng giao hoán với nhau:

$$
T_DT_N=T_NT_D
$$

Định lý: Giả sử $T_1$ và $T_2$ là hai biến đổi chéo hóa được của không gian $V$, và $T_1T_2=T_2T_1$, khi đó tồn tại một cơ sở sao cho ma trận của $T_1$ và $T_2$ đối với cùng cơ sở này có dạng đường chéo.

Định lý: Giả sử $T$ là một biến đổi tuyến tính trên không gian $n$ chiều $V$, khi đó tồn tại một biến đổi chéo hóa được $T_D$ và một biến đổi lũy linh $T_N$, sao cho:

-   $$
    T=T_D+T_N
    $$
-   $$
    T_DT_N=T_NT_D
    $$

Chúng đều là đa thức của biến đổi $T$, và chúng được xác định duy nhất bởi biến đổi $T$.

Định lý này đưa ra một phân tích đối với biến đổi $T$, gọi là phân tích Jordan của $T$, $T_D$ được gọi là phần chéo hóa được của $T$, $T_N$ được gọi là phần lũy linh của $T$.

Tương tự, ta có phân tích Jordan của ma trận:

Định lý: Giả sử $A$ là một ma trận cấp $n$, khi đó tồn tại một ma trận chéo hóa được $D$ và một ma trận lũy linh $N$, sao cho:

-   $$
    A=D+N
    $$
-   $$
    DN=ND
    $$

Chúng đều là đa thức của ma trận $A$, và chúng được xác định duy nhất bởi ma trận $A$.

Định lý này đưa ra một phân tích đối với ma trận $A$, gọi là phân tích Jordan của $A$, $D$ được gọi là phần chéo hóa được của $A$, $N$ được gọi là phần lũy linh của $A$.

## Ma trận lambda

Phần tiếp theo giới thiệu là một loại ma trận tổng quát hơn có chứa tham số biến $\lambda$, không chỉ đơn thuần là một bảng số. Thảo luận trong phần này mang tính tổng quát hơn so với ma trận chỉ cấu thành từ các con số.

Đối với ma trận $\lambda$, trường tương ứng của không gian trở thành trường phân thức hữu tỉ chứa một biến $\lambda$.

Ma trận có các phần tử là đa thức của $\lambda$ được gọi là ma trận $\lambda$, ký hiệu là $A(\lambda)$.

Vì vành đa thức chứa trường số, ma trận số là trường hợp đặc biệt của ma trận $\lambda$; ma trận đặc trưng $\lambda I-A$ của ma trận số $A$ là một loại ma trận $\lambda$.

### Phép biến đổi sơ cấp của ma trận lambda

Đối với ma trận $\lambda$, ta cũng có thể định nghĩa phép cộng, trừ, nhân, phép biến đổi sơ cấp, hạng. Đối với ma trận vuông $\lambda$, ta cũng có thể định nghĩa định thức, định thức con, phần bù đại số.

Đối với ma trận $\lambda$, các phép biến đổi sơ cấp phần lớn giống với ma trận số, chỉ sửa đổi phép biến đổi cộng bội thành (ở đây lấy biến đổi hàng làm ví dụ):

-   Nhân một hàng với đa thức $\varphi(\lambda)$ của $\lambda$ rồi cộng vào một hàng khác.

Lưu ý phép biến đổi nhân không thay đổi. Điều này là do phép biến đổi cộng bội không làm thay đổi định thức, còn phép biến đổi nhân làm thay đổi định thức. Để bảo toàn tính chất hạng trên vành đa thức, định thức chỉ có thể thay đổi trên trường số.

Các ma trận sơ cấp tương ứng cũng được sửa đổi theo.

Dễ thấy định thức của ba loại ma trận sơ cấp đều là hằng số khác không, do đó đều có hạng đầy đủ. Vì vậy khi nhân trái hoặc nhân phải với chúng, hạng của ma trận $\lambda$ không thay đổi.

Nếu $A(\lambda)$ qua hữu hạn lần phép biến đổi sơ cấp biến thành $B(\lambda)$, thì ta nói $A(\lambda)$ và $B(\lambda)$ tương đương.

Đối với ma trận $\lambda$, nếu tương đương thì hạng bằng nhau. Điều ngược lại không đúng, đây là điểm khác biệt với ma trận số.

## Dạng chuẩn Smith

Định lý: Giả sử hạng của ma trận $\lambda$ là $r$, thì $A(\lambda)$ nhất định tương đương với:

$$
\begin{pmatrix}
D(\lambda) & 0\\
0 & 0\\
\end{pmatrix}
$$

trong đó:

$$
D(\lambda)=\begin{pmatrix}
d_1(\lambda) &  & \\
 & \ddots & \\
 &  & d_r(\lambda)\\
\end{pmatrix}
$$

Mỗi $d_i(\lambda)$ là một đa thức monic (hệ số bậc cao nhất bằng $1$), và hai đa thức kề nhau có quan hệ chia hết $d_i(\lambda)|d_{i+1}(\lambda)$.

Dạng chuẩn này gọi là dạng chuẩn Smith, và các $d_i(\lambda)$ gọi là nhân tử bất biến.

Cách cụ thể để tìm dạng chuẩn Smith là khử dần từ góc trên bên trái xuống góc dưới bên phải, mỗi lần phần tử ở góc trên bên trái là ước chung lớn nhất của toàn bộ các đa thức còn lại ở phía dưới bên phải, và dùng phần tử ở góc trên bên trái đó để khử toàn bộ hàng và cột tương ứng về $0$.

Định lý: Điều kiện $A(\lambda)$ và $B(\lambda)$ tương đương, tương đương với điều kiện $A(\lambda)$ và $B(\lambda)$ có các nhân tử bất biến hoàn toàn giống nhau.

### Nhân tử sơ cấp

Theo định lý cơ bản của đại số, giả sử phân tích các nhân tử bất biến $d_1(\lambda),d_2(\lambda),\cdots,d_m(\lambda)$ của $A(\lambda)$ là:

$$
d_i(\lambda)={(\lambda-\lambda_1)}^{e_{i1}}{(\lambda-\lambda_2)}^{e_{i2}}\cdots{(\lambda-\lambda_S)}^{e_{iS}}
$$

trong đó $\lambda_1,\cdots,\lambda_S$ đôi một khác nhau. Do:

$$
d_i(\lambda)|d_{i+1}(\lambda)
$$

nên các số mũ $e_{1j},e_{2j},\cdots,e_{mj}$ tăng dần, và các số mũ trong hạng tử cuối cùng $d_m(\lambda)$ đều khác không.

Tất cả các nhân tử có số mũ lớn hơn không trong công thức trên được gọi chung là nhân tử sơ cấp của $A(\lambda)$.

Lưu ý, nhân tử sơ cấp tính cả bội. Nếu với một $j$ nào đó, số mũ $e_{ij}$ xuất hiện nhiều lần, thì nhân tử sơ cấp tương ứng ${(\lambda-\lambda_j)}^{e_{ij}}$ cũng phải xuất hiện số lần tương ứng.

Định lý trước đó chỉ ra rằng $A(\lambda)$ và $B(\lambda)$ tương đương tương đương với việc hai ma trận có các nhân tử bất biến hoàn toàn giống nhau. Khi nhân tử bất biến hoàn toàn giống nhau, tự nhiên nhân tử sơ cấp cũng hoàn toàn giống nhau, nhưng điều ngược lại không đúng. Thực tế có kết luận sau:

Định lý: $A(\lambda)$ và $B(\lambda)$ có nhân tử bất biến hoàn toàn giống nhau, tương đương với việc nhân tử sơ cấp và hạng đều hoàn toàn giống nhau.

Do đó «nhân tử sơ cấp và hạng đều hoàn toàn giống nhau» cũng trở thành điều kiện để xét tính tương đương của ma trận $\lambda$.

Khi thực hiện phép biến đổi sơ cấp, ta cũng có thể biến đổi $A(\lambda)$ về ma trận chéo trước, rồi tìm nhân tử sơ cấp và hạng, sau đó tìm nhân tử bất biến để thu được dạng chuẩn. Có kết luận sau:

Định lý: Giả sử $A(\lambda)$ tương đương với ma trận chéo:

$$
\operatorname{diag}\{f_1(\lambda),f_2(\lambda),\cdots,f_r(\lambda),0,\cdots,0\}
$$

thì toàn bộ các lũy thừa của nhân tử bậc nhất ${(\lambda-\lambda_j)}^{e_{ij}}$ của $f_1(\lambda),f_2(\lambda),\cdots,f_r(\lambda)$ tạo thành các nhân tử sơ cấp của $A(\lambda)$.

Phương pháp cụ thể để xây dựng nhân tử bất biến từ nhân tử sơ cấp và hạng là: trước tiên phân loại các nhân tử sơ cấp theo nhân tử tuyến tính, xếp thành bảng, xếp các nhân tử cùng loại theo số mũ giảm dần trên cùng một hàng, đưa lũy thừa bậc cao nhất của mỗi loại vào một cột, bổ sung số cột bằng $1$ cho đủ hạng $r$, khi đó tích của mỗi cột tạo thành một nhân tử bất biến.

### Ứng dụng trong ma trận đặc trưng

Nếu $A$ và $B$ là ma trận số, thì ma trận đặc trưng của chúng là ma trận $\lambda$. Có kết luận:

Định lý: Điều kiện ma trận số $A$ và $B$ đồng dạng, tương đương với điều kiện ma trận đặc trưng $\lambda I-A$ và $\lambda I-B$ tương đương.

Vì ma trận đặc trưng $\lambda I-A$ chỉ chứa $n$ phần tử $\lambda$ trên đường chéo chính, nên có hạng là $n$. Từ suy luận trên, hạng của các ma trận đặc trưng của những ma trận số cùng kích thước luôn bằng nhau, do đó có tính tương đương:

Ma trận số $A$ và $B$ đồng dạng, tương đương với ma trận đặc trưng $\lambda I-A$ và $\lambda I-B$ có các nhân tử sơ cấp hoàn toàn giống nhau.

Đối với ma trận đặc trưng $\lambda I-A$, phép biến đổi sơ cấp bảo toàn tính tương đương, nên không làm thay đổi hạng.

Quan sát ba loại phép biến đổi sơ cấp, vì phép biến đổi cộng bội duy nhất được sửa đổi không làm thay đổi định thức, thực tế ba loại phép biến đổi sơ cấp chỉ làm thay đổi đa thức kết quả của định thức đi một bội hằng số, do đó không làm thay đổi phép phân tích nhân tử và bậc của đa thức kết quả định thức.

Do đó định thức của ma trận đặc trưng $\lambda I-A$ là đa thức bậc $n$, sau khi dùng phép biến đổi sơ cấp đưa về dạng chuẩn Smith, vì hạng là $n$, định thức chính là tích của toàn bộ các nhân tử bất biến trên đường chéo chính, cũng bằng tích của toàn bộ các nhân tử sơ cấp. Vì vậy, tổng bậc của toàn bộ các nhân tử sơ cấp của ma trận đặc trưng $\lambda I-A$ bằng $n$.

## Dạng chuẩn Jordan

Ma trận

$$
\begin{pmatrix}
\lambda & 1 & 0 & \cdots & 0 & 0\\
0 & \lambda & 1 & \cdots & 0 & 0\\
0 & 0 & \lambda & \cdots & 0 & 0\\
\vdots & \vdots & \vdots &  & \vdots & \vdots\\
0 & 0 & 0 & \cdots & \lambda & 1\\
0 & 0 & 0 & \cdots & 0 & \lambda\\
\end{pmatrix}
$$

có các phần tử trên đường chéo chính đều là $\lambda$, các phần tử ngay phía trên đường chéo chính đều là $1$, các vị trí còn lại đều là $0$, được gọi là một ma trận Jordan thuộc về $\lambda$, hay gọi là khối Jordan.

Hiển nhiên, ma trận Jordan lũy linh là trường hợp đặc biệt của ma trận Jordan, tức trường hợp $\lambda$ bằng $0$.

Định lý: Giả sử $T$ là một biến đổi của không gian $n$ chiều $V$, $\lambda_1,\cdots,\lambda_k$ là tất cả các giá trị riêng đôi một khác nhau của $T$, khi đó tồn tại một cơ sở sao cho ma trận của $T$ đối với cơ sở này có dạng:

$$
\begin{pmatrix}
B_1 &  &  & 0\\
 & B_2 &  & \\
 &  & \ddots & \\
0 &  &  & B_k\\
\end{pmatrix}
$$

trong đó

$$
B_i=\begin{pmatrix}
J_{i1} &  &  & 0\\
 & J_{i2} &  & \\
 &  & \ddots & \\
0 &  &  & J_{is_i}\\
\end{pmatrix}
$$

trong đó $J_{i1},\cdots,J_{is_i}$ đều là các khối Jordan thuộc về $\lambda_i$.

Điều này là do, trước hết theo đa thức tối tiểu:

$$
m_A(\lambda)={(\lambda-\lambda_1)}^{r_1}{(\lambda-\lambda_2)}^{r_2}\cdots{(\lambda-\lambda_k)}^{r_k}
$$

ta có phân tích sơ cấp:

$$
V=V_1\oplus V_2\oplus\cdots\oplus V_k
$$

trong đó:

$$
V_i=N\left({(A-\lambda_i I)}^{r_i}\right)
$$

với $A$ là ma trận tương ứng của $T$.

Đặt biến đổi $S_i$ là thu hẹp ${T|}_{V_i}$ của $T$ lên $V_i$, tiếp theo ta tìm cách thực hiện phân tích Jordan cho từng $S_i$.

Ký hiệu $T_e$ là biến đổi đồng nhất trên $V$. Khác với phân tích Jordan ở phần trước, ký hiệu $T_i$ là phần lũy linh trong phân tích Jordan của $S_i$:

$$
S_i=\lambda_i T_e+T_i
$$

Khi đó $T_i$ là một biến đổi lũy linh của không gian con $V_i$, thực tế cũng là thu hẹp ${(T-\lambda_i T_e)|}_{V_i}$ của $T-\lambda_i T_e$ lên $V_i$.

Không gian con $V_i$ có thể phân tích thành tổng trực tiếp của các không gian con cyclic của biến đổi lũy linh $T_i$:

$$
V_i=W_{i1}\oplus W_{i2}\oplus\cdots\oplus W_{is_i}
$$

Trong mỗi không gian con cyclic $W_{ij}$, lấy một cơ sở cyclic rồi sắp xếp theo thứ tự ngược lại, ghép lại thành một cơ sở của $V_i$, khi đó ma trận của $T_i$ đối với cơ sở này có dạng:

$$
N_i=\begin{pmatrix}
N_{i1} &  &  & 0\\
 & N_{i2} &  & \\
 &  & \ddots & \\
0 &  &  & N_{is_i}\\
\end{pmatrix}
$$

Tất cả $N_{ij}$ đều là các khối Jordan lũy linh. Do đó đối với cơ sở đã chọn ở trên của $V_i$, ma trận tương ứng của $S_i$ là:

$$
B_i=\begin{pmatrix}
\lambda_i &  &  & 0\\
 & \lambda_i &  & \\
 &  & \ddots & \\
0 &  &  & \lambda_i\\
\end{pmatrix}+\begin{pmatrix}
N_{i1} &  &  & 0\\
 & N_{i2} &  & \\
 &  & \ddots & \\
0 &  &  & N_{is_i}\\
\end{pmatrix}=\begin{pmatrix}
J_{i1} &  &  & 0\\
 & J_{i2} &  & \\
 &  & \ddots & \\
0 &  &  & J_{is_i}\\
\end{pmatrix}
$$

Ở đây $J_{i1},J_{i2},\cdots,J_{is_i}$ đều là các khối Jordan thuộc về $\lambda_i$.

Đối với mỗi không gian con $V_i$, chọn một cơ sở theo cách trên, ghép lại thành cơ sở của $V$, khi đó ma trận của $T$ đối với cơ sở này tạo thành dạng được quy định bởi định lý.

Ma trận cấp $n$ có dạng:

$$
\begin{pmatrix}
J_1 &  &  & 0\\
 & J_2 &  & \\
 &  & \ddots & \\
0 &  &  & J_m\\
\end{pmatrix}
$$

trong đó mỗi $J_i$ đều là một khối Jordan, được gọi là một dạng chuẩn Jordan.

Định lý: Mọi ma trận $A$ cấp $n$ đều đồng dạng với một dạng chuẩn Jordan. Ngoài thứ tự sắp xếp của các khối Jordan, dạng chuẩn Jordan đồng dạng với $A$ được xác định duy nhất bởi $A$.

Lưu ý trong ma trận $B_i$ được xây dựng ở trên, hạng tử thứ nhất là một bội của ma trận đơn vị, tự nhiên giao hoán được với hạng tử thứ hai. Do đó, hạng tử thứ nhất chính là phần chéo hóa được trong phân tích Jordan của $B_i$, còn hạng tử thứ hai chính là phần lũy linh trong phân tích Jordan của $B_i$.

Trong dạng chuẩn Jordan tương ứng với một ma trận, ma trận chéo tạo bởi các phần tử trên đường chéo chính là phần chéo hóa được của dạng chuẩn Jordan tương ứng với ma trận này, thay các phần tử trên đường chéo chính bằng $0$ sẽ thu được phần lũy linh của dạng chuẩn Jordan tương ứng với ma trận này.

Định lý: Đối với dạng chuẩn Jordan của ma trận $A$, mỗi khối Jordan:

$$
J_i=\begin{pmatrix}
\lambda_i & 1 &  &  & \\
 & \lambda_i & 1 &  & \\
 &  & \ddots & \ddots & \\
 &  &  & \ddots & 1\\
 &  &  &  & \lambda_i\\
\end{pmatrix}
$$

tương ứng với một nhân tử sơ cấp ${(\lambda-\lambda_i)}^{n_i}$ của ma trận đặc trưng $\lambda I-A$, toàn bộ các nhân tử sơ cấp của ma trận đặc trưng $\lambda I-A$ tương ứng với toàn bộ các khối Jordan trong dạng chuẩn Jordan của ma trận $A$.

Điều này là do ma trận $A$ đồng dạng với dạng chuẩn Jordan của nó, nên ma trận đặc trưng của cả hai cũng tương đương; đưa ma trận đặc trưng của dạng chuẩn Jordan về dạng chuẩn Smith sẽ thấy ngay điều này.

Từ định lý này, nhờ vào các nhân tử sơ cấp của ma trận đặc trưng $\lambda I-A$, ta có thể viết ra dạng chuẩn Jordan của ma trận $A$.

Một hệ quả là ma trận $A$ chéo hóa được tương đương với việc các nhân tử sơ cấp của ma trận đặc trưng $\lambda I-A$ đều có bậc nhất.

## Định lý Frobenius

Phần trên đã chỉ ra rằng dạng chuẩn Smith của ma trận đặc trưng cấp $n$ có hạng bằng $n$.

Định lý: Giả sử dạng chuẩn Smith của ma trận đặc trưng $\lambda I-A$ của ma trận $A$ là:

$$
\operatorname{diag}\{d_1(\lambda),d_2(\lambda),\cdots,d_n(\lambda)\}
$$

thì nhân tử bất biến cuối cùng $d_n(\lambda)$ chính là đa thức tối tiểu $m_A(\lambda)$ của ma trận $A$.

Hệ quả: Điều kiện tương đương để ma trận $A$ chéo hóa được là:

-   Đa thức tối tiểu $m_A(\lambda)$ không có nghiệm bội.
-   Các nhân tử bất biến của ma trận đặc trưng $\lambda I-A$ không có nghiệm bội.
-   Các nhân tử sơ cấp của ma trận đặc trưng $\lambda I-A$ đều có bậc nhất.
