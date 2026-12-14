Nghiên cứu ánh xạ tuyến tính là nghiên cứu các ánh xạ giữa các không gian tuyến tính.

Ánh xạ tuyến tính có thể được biểu diễn dưới dạng ma trận, do đó trong ánh xạ tuyến tính có thể tìm thấy mối quan hệ tương ứng với rất nhiều khái niệm trong ma trận.

## Ánh xạ tuyến tính và biến đổi tuyến tính

Giả sử $V$ và $W$ là hai không gian tuyến tính trên trường $F$, $T$ là một ánh xạ từ $V$ vào $W$.

Nếu với mọi vectơ $x$ và $y$ trong $V$, mọi vô hướng $k$ và $l$ trong trường $F$, ta có:

$$
T(kx+ly)=kTx+lTy
$$

thì $T$ được gọi là một ánh xạ tuyến tính từ $V$ vào $W$. Nếu $W=V$, thì $T$ được gọi là một biến đổi tuyến tính trên $V$.

Ví dụ, biến đổi đồng nhất $T_e$ giữ nguyên không gian không đổi, còn biến đổi không $T_0$ ánh xạ toàn bộ không gian vào không gian không.

Ta có thể ký hiệu $L(V,W)$ là tập hợp tất cả các ánh xạ tuyến tính từ $V$ vào $W$. Đối với toàn bộ các biến đổi tuyến tính $L(V,V)$, còn được ký hiệu là $L(V)$.

### Tính chất

-   Ánh xạ tuyến tính ánh xạ vectơ không thành vectơ không.
-   Ánh xạ tuyến tính bảo toàn dạng của các phép toán tuyến tính, tức là ánh xạ tuyến tính của một tổ hợp tuyến tính bằng tổ hợp tuyến tính của các ánh xạ tuyến tính.
-   Ánh xạ tuyến tính bảo toàn tính phụ thuộc tuyến tính, tức là nếu trước khi ánh xạ phụ thuộc tuyến tính thì sau khi ánh xạ cũng phụ thuộc tuyến tính.

Tuy nhiên, ánh xạ tuyến tính không bảo toàn tính độc lập tuyến tính. Nếu trước khi ánh xạ độc lập tuyến tính thì sau khi ánh xạ chưa chắc đã độc lập tuyến tính.

## Biểu diễn ma trận của ánh xạ tuyến tính

Giả sử số chiều của $V$ là $n$, một cơ sở của $V$ là $\alpha_1,\cdots,\alpha_n$, số chiều của $W$ là $m$, một cơ sở của $W$ là $\beta_1,\cdots,\beta_m$, và $T$ là một ánh xạ tuyến tính từ $V$ vào $W$.

Biểu diễn mỗi vectơ sau khi $\alpha$ được ánh xạ qua $T$ theo cơ sở $\beta$:

$$
T\alpha_j=a_{1j}\beta_1+\cdots+a_{mj}\beta_m
$$

Sử dụng ký pháp ma trận:

$$
T(\alpha_1,\cdots,\alpha_n)=(T\alpha_1,\cdots,T\alpha_n)=(\beta_1,\cdots,\beta_m)A
$$

Ma trận $A$ được gọi là biểu diễn ma trận của ánh xạ tuyến tính $T$ đối với hai cơ sở này.

## Không gian hạt nhân và không gian ảnh của ánh xạ tuyến tính

Không gian hạt nhân và không gian ảnh ở đây được trình bày dưới góc độ của ánh xạ tuyến tính. Thông qua biểu diễn ma trận có thể thấy rằng, không gian hạt nhân và không gian ảnh của ánh xạ tuyến tính trùng khớp với không gian hạt nhân và không gian ảnh của ma trận.

Giả sử $T$ là ánh xạ tuyến tính từ không gian $V$ vào không gian $W$, đặt:

$$
N(T)=\{x\in V|Tx=0\}
$$

$$
R(T)=Im(T)=\{y\in W|y=Tx,x\in V\}
$$

Dễ dàng kiểm chứng $N(T)$ là không gian con của $V$, $R(T)$ là không gian con của $W$. Ta gọi $N(T)$ và $R(T)$ lần lượt là không gian hạt nhân (kernel) và không gian ảnh (image) của $T$, đồng thời gọi số chiều của $N(T)$ là **độ không (nullity)** hoặc **số khuyết** của $T$, và số chiều của $R(T)$ là **hạng (rank)** của $T$.

Định lý: Giả sử $T$ là ánh xạ tuyến tính từ không gian $V$ vào không gian $W$, với $V$ có số chiều hữu hạn, khi đó $N(T)$ và $R(T)$ đều là hữu hạn chiều, và ta có:

$$
\operatorname{dim} N(T)+\operatorname{dim} R(T)=\operatorname{dim} V
$$

Tức là độ không cộng hạng của $T$ bằng số chiều của miền xác định $V$.

## Biểu diễn ma trận của biến đổi tuyến tính

Giả sử số chiều của $V$ là $n$, một cơ sở của $V$ là $\alpha_1,\cdots,\alpha_n$, $T$ là một biến đổi tuyến tính trên $V$, khi đó ta có:

$$
T\alpha_j=a_{1j}\alpha_1+\cdots+a_{nj}\alpha_n
$$

Sử dụng ký pháp ma trận:

$$
T(\alpha_1,\cdots,\alpha_n)=(T\alpha_1,\cdots,T\alpha_n)=(\alpha_1,\cdots,\alpha_n)A
$$

Ma trận $A$ được gọi là biểu diễn ma trận của biến đổi tuyến tính $T$ đối với cơ sở này.

Do cấu trúc không gian và tính chất tuyến tính của $T$, $T$ được xác định hoàn toàn bởi $T\alpha_1,\cdots,T\alpha_n$, nên $T$ xác định duy nhất một ma trận $A$.

Định lý: Giả sử số chiều của $V$ là $n$, $\alpha_1,\cdots,\alpha_n$ là một cơ sở của $V$. Lấy tùy ý một ma trận vuông cấp $n$ là $A$, có một và chỉ một biến đổi tuyến tính $T$ từ $V$ vào $V$ sao cho ma trận của $T$ chính là $A$.

Hệ quả: Giữa $L(V,V)$ và tập hợp tất cả các ma trận vuông cấp $n$ tồn tại mối quan hệ tương ứng một-một.

Ví dụ: Biến đổi không tương ứng với ma trận không, biến đổi đồng nhất tương ứng với ma trận đơn vị.

## Không gian tạo bởi các biến đổi tuyến tính

Định lý: $L(V)$ cũng có thể tạo thành một không gian tuyến tính. Đưa vào các phép toán trong $L(V)$: với mọi $T_1$ và $T_2$ trong $L(V)$, mọi $x$ trong $V$, và mọi $k$ trong trường $F$, ta có:

$$
(T_1+T_2)x=T_1x+T_2x
$$

$$
(kT_1)x=k(T_1x)
$$

Dễ dàng kiểm chứng $L(V)$ là một không gian tuyến tính trên $F$, tức là không gian các biến đổi tuyến tính.

Đối với các biến đổi tuyến tính $T_1$ và $T_2$ trong $L(V)$, định nghĩa tích $T_1T_2$ của $T_1$ và $T_2$ là:

$$
(T_1T_2)x=T_1(T_2x)
$$

Có thể kiểm chứng $(T_1T_2)$ cũng là một biến đổi tuyến tính trong $L(V)$, hơn nữa phép nhân các biến đổi tuyến tính thỏa mãn tính chất kết hợp, nhưng không thỏa mãn tính chất giao hoán, tương tự như phép nhân ma trận.

Đối với biến đổi tuyến tính $T_1$ trong $L(V)$, nếu tồn tại biến đổi tuyến tính $T_2$ trong $L(V)$ sao cho với mọi vectơ $x$ trong $V$, ta có:

$$
(T_1T_2)x=T_1(T_2x)=x
$$

thì $T_2$ được gọi là biến đổi nghịch đảo của $T_1$, ký hiệu là:

$$
T_2=T_1^{-1}
$$

và ta có:

$$
T_1T_2=T_2T_1=T_e
$$

Định lý: Giả sử số chiều của $V$ là $n$, $\alpha_1,\cdots,\alpha_n$ là một cơ sở của $V$. Trong cơ sở này, ma trận của biến đổi tuyến tính $T_1$ là $A$, ma trận của $T_2$ là $B$, khi đó:

-   Ma trận của biến đổi tuyến tính $T_1+T_2$ là $A+B$
-   Ma trận của phép nhân vô hướng biến đổi tuyến tính $kT_1$ là $kA$
-   Ma trận của tích các biến đổi tuyến tính $T_1T_2$ là $AB$
-   Nếu biến đổi nghịch đảo của $T_1$ tồn tại, ma trận của nó là $A^{-1}$

## Tọa độ

Giả sử $n$ vectơ $x$ là một cơ sở của không gian $n$ chiều $V$. Đối với mọi vectơ $y$ trong $V$, biểu diễn $y$ dưới dạng:

$$
y=a_1x_1+a_2x_2+\cdots+a_nx_n=(x_1,x_2,\cdots,x_n)\begin{pmatrix}a_1\\a_2\\\vdots\\a_n\end{pmatrix}
$$

Ta gọi vectơ cột:

$$
\begin{pmatrix}a_1\\a_2\\\vdots\\a_n\end{pmatrix}
$$

là **tọa độ** của vectơ $y$ trong cơ sở $x_1,x_2,\cdots,x_n$.

Có thể thấy, tọa độ là vectơ cột được tạo thành từ các vô hướng trong trường, cần phân biệt với vectơ trong nhóm Abel.

## Công thức biến đổi tọa độ

Giả sử số chiều của $V$ là $n$, trong $L(V)$ có biến đổi $T$, ma trận của $T$ trong cơ sở $\alpha_1,\cdots,\alpha_n$ là $A$. Giả sử:

$$
\xi=(\alpha_1,\cdots,\alpha_n)\begin{pmatrix}x_1\\x_2\\\vdots\\x_n\end{pmatrix}
$$

và có:

$$
T\xi=(\alpha_1,\cdots,\alpha_n)\begin{pmatrix}y_1\\y_2\\\vdots\\y_n\end{pmatrix}
$$

khi đó ta có:

$$
T\xi=(\alpha_1,\cdots,\alpha_n)\begin{pmatrix}y_1\\y_2\\\vdots\\y_n\end{pmatrix}=(\alpha_1,\cdots,\alpha_n)A\begin{pmatrix}x_1\\x_2\\\vdots\\x_n\end{pmatrix}
$$

Các điểm vectơ cột trong không gian $V$ về bản chất đều có dạng "cơ sở nhân tọa độ". Điểm vectơ cột $x$ trong không gian $V$ vốn đã sử dụng ma trận đơn vị $I$ làm cơ sở, tức là $x=Ix$.

Chỉ khi xét trên cùng một cơ sở và cơ sở đứng yên, biến đổi tuyến tính $T$ đơn thuần chính là việc nhân bên trái tọa độ với một ma trận thông thường.

Hãy coi biến đổi tuyến tính $T$ như một bộ lọc quan sát đối với không gian $V$. Đối tượng tác động của biến đổi tuyến tính $T$ là không gian $V$, làm biến dạng không gian $V$. Sau khi thêm bộ lọc, vị trí của bản thân điểm đó không hề thay đổi.

Định lý này cũng cho thấy, đối với biến đổi tuyến tính $T$ của cơ sở vectơ cột, tương đương với việc nhân bên phải cơ sở với một ma trận chuyển cơ sở.

Do đó, giữa các cơ sở khác nhau, mối quan hệ tọa độ là nhân bên trái với ma trận nghịch đảo của ma trận chuyển cơ sở.

## Ma trận chuyển cơ sở

Giả sử $n$ vectơ $x$ và $n$ vectơ $y$ là hai cơ sở của không gian $V$. Với $1\leq i\leq n$, đặt tọa độ của mỗi vectơ $y_i$ trong cơ sở $x_1,x_2,\cdots,x_n$ là:

$$
y_i=(x_1,x_2,\cdots,x_n)\begin{pmatrix}a_{1i}\\a_{2i}\\\vdots\\a_{ni}\end{pmatrix}
$$

Khi đó $n$ vectơ $y$ xếp thành ma trận ở vế trái đẳng thức, còn $n$ tọa độ xếp thành ma trận $A$ ở vế phải đẳng thức:

$$
(y_1,y_2,\cdots,y_n)=(x_1,x_2,\cdots,x_n)A
$$

Ma trận $A$ được gọi là **ma trận chuyển cơ sở** (cũng gọi là ma trận biến đổi) từ cơ sở $x_1,x_2\cdots,x_n$ sang cơ sở $y_1,y_2\cdots,y_n$.

Rõ ràng ma trận chuyển cơ sở là khả nghịch. Đối với đẳng thức trên, ma trận chuyển cơ sở từ cơ sở $y_1,y_2\cdots,y_n$ sang cơ sở $x_1,x_2\cdots,x_n$ là $A^{-1}$.

Có thể thấy, ma trận chuyển cơ sở là ma trận được tạo thành từ các vô hướng trong trường, chứ không phải ma trận xếp từ các vectơ trong nhóm Abel, cần phải phân biệt rõ.

Giả sử $n$ vectơ $x$ và $n$ vectơ $y$ là hai cơ sở của không gian $V$. Đối với cùng một vectơ $z$ trong không gian $V$, ta có:

$$
z=(x_1,x_2,\cdots,x_n)\begin{pmatrix}\xi_1\\\xi_2\\\vdots\\\xi_n\end{pmatrix}=(y_1,y_2\cdots,y_n)\begin{pmatrix}\eta_1\\\eta_2\\\vdots\\\eta_n\end{pmatrix}
$$

Thay biểu thức ở trên vào:

$$
(y_1,y_2\cdots,y_n)=(x_1,x_2\cdots,x_n)A
$$

Do tính duy nhất, ta thu được:

$$
\begin{pmatrix}\xi_1\\\xi_2\\\vdots\\\xi_n\end{pmatrix}=A\begin{pmatrix}\eta_1\\\eta_2\\\vdots\\\eta_n\end{pmatrix}
$$

hoặc

$$
\begin{pmatrix}\eta_1\\\eta_2\\\vdots\\\eta_n\end{pmatrix}=A^{-1}\begin{pmatrix}\xi_1\\\xi_2\\\vdots\\\xi_n\end{pmatrix}
$$

Đây là phép biến đổi thuần túy giữa các tọa độ với nhau, các công thức biến đổi tọa độ đều nằm trong trường vô hướng. Vì đã phân biệt ở phần trước, các vectơ trong không gian tuyến tính và nhóm Abel là "vectơ trừu tượng", còn các phần tử của tọa độ và ma trận chuyển cơ sở đều nằm trong trường vô hướng, được xem là "vectơ cụ thể"; hai loại vectơ này cần được xem là "những thứ khác nhau".

Ma trận có thể biến đổi toàn bộ không gian, tức là toàn bộ các tọa độ, với vectơ cột $x$ đóng vai trò là tọa độ trải khắp toàn bộ không gian.

Ma trận đơn vị $I$ được cấu thành từ các vectơ đơn vị. Ma trận $A$ sẽ biến đổi ma trận đơn vị $I$ thành từng vectơ cột của ma trận $A$, tức là biến đổi các vectơ đơn vị thành từng vectơ cột của ma trận $A$. Do đó, nhân bên trái với ma trận $A$ cũng có thể được xem là thực hiện phép biến đổi như vậy đối với không gian.

Vectơ nhân bên trái với ma trận cũng có thể được xem là tọa độ nhân bên trái với hệ vectơ. Nhìn dưới góc độ tọa độ thì chính là:

$$
Iy=Xa
$$

Cùng một vectơ cột $y$, trong không gian "bình thường" — không gian được đại diện bởi ma trận đơn vị $I$ — có tọa độ là $y$; còn trong không gian mới sau khi biến đổi, tọa độ sẽ được ghi là $a$. Như vậy, ma trận $X$ không chỉ là một cơ sở trong không gian bình thường, mà còn là ma trận chuyển cơ sở từ hệ vectơ $I$ sang hệ vectơ $X$.

Biến đổi tuyến tính $T$ sẽ ánh xạ một cơ sở thành một cơ sở khác, từ đó tọa độ cũng được ánh xạ thành một tọa độ khác.

Nếu ma trận chuyển cơ sở tương ứng với biến đổi tuyến tính $T$ ánh xạ cơ sở $\alpha$ sang $\beta$ là $A$, thì ma trận cơ sở tương ứng sẽ có $\beta=\alpha A$.

Do đó mối quan hệ giữa các tọa độ hoàn toàn ngược lại. Giả sử tọa độ sau khi biến đổi tuyến tính $T$ ánh xạ là $b$, tức là tọa độ quan sát được sau khi thêm bộ lọc là $b$, khi đó biểu diễn của điểm trong $V$ chính là $\beta b$. Cách khôi phục là dùng ma trận chuyển cơ sở, viết lại biểu diễn của điểm trong $V$ thành $\alpha Ab$. Từ đó cách hiểu rằng biến đổi tọa độ là nhân bên trái với ma trận nghịch đảo của ma trận chuyển cơ sở trở nên rõ ràng.

## Biến đổi tuyến tính và ma trận đồng dạng

Mối quan hệ của một biến đổi tuyến tính $T$ trong không gian $V$ đối với cơ sở $\alpha$ của không gian $V$:

Biến đổi tuyến tính $T$ tác động lên cơ sở $\alpha$, ánh xạ cơ sở $\alpha$ thành $T(\alpha)$, tương đương với việc nhân bên phải cơ sở $\alpha$ với một ma trận $A$, tức là $T(\alpha)=\alpha A$.

Bài toán mà ma trận đồng dạng xem xét là: cùng một biến đổi tuyến tính $T$, trong không gian $V$ với cơ sở $\beta$ được mô tả bởi ma trận $B$, còn trong không gian $V$ với cơ sở $\alpha$ được mô tả bởi ma trận $A$.

Nếu ma trận chuyển cơ sở là $C$, tức là $\beta=\alpha C$, thì giữa hai mô tả $B$ và $A$ có mối liên hệ như thế nào?

Vì là cùng một biến đổi $T$, ta có thể nhận thấy một sự thật là mối quan hệ ma trận chuyển cơ sở trước và sau khi biến đổi luôn luôn đúng, tức là:

$$
T(\beta)=T(\alpha)C=\alpha AC
$$

Biến đổi tuyến tính $T$ dưới góc nhìn của cơ sở $\beta$ vẫn là phép nhân bên phải; chuyển từ cơ sở $\beta$ về cơ sở $\alpha$ bằng cách nhân bên phải thêm một $C$, trước và sau khi biến đổi vẫn bảo toàn mối quan hệ của ma trận chuyển cơ sở $C$:

$$
T(\beta)=\beta B=\alpha CB
$$

Từ đó bài toán được giải quyết:

$$
B=C^{-1}AC
$$

Định lý: Giả sử trong $L(V)$ có biến đổi $T$, khi đó các ma trận của $T$ dưới các cơ sở khác nhau thì **đồng dạng** với nhau.

Đối với ma trận vuông $A$ và ma trận vuông $B$, nếu tồn tại ma trận khả nghịch $C$ sao cho $B=C^{-1}AC$, thì $A$ và $B$ đồng dạng với nhau.

Ma trận đồng dạng bảo toàn hạng không đổi, do đó hai ma trận đồng dạng có thể suy ra hai ma trận tương đương. Tuy nhiên, hai ma trận tương đương chưa chắc đã đồng dạng.

Vì sự đồng dạng của ma trận có liên quan mật thiết đến hình dạng, nên giữa ma trận đồng dạng với hệ vectơ tương đương hay hệ phương trình tương đương không có mối liên hệ nào.

Nhìn lại, lời giải thích cho ma trận đồng dạng chính là 4 đẳng thức: $\beta=\alpha C$, $T(\alpha)=\alpha A$, $T(\beta)=\beta B$, $T(\beta)=T(\alpha)C$.

## Tài liệu tham khảo

-   [【官方双语/合集】线性代数的本质 - 系列合集 P13 09 - 基变换](https://www.bilibili.com/video/BV1Ls411b7r2)
