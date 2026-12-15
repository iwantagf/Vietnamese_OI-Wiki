Định thức là một phép toán trên ma trận vuông. Đối với ma trận vuông $A$, $\det A$ biểu thị định thức của ma trận vuông $A$.

Bài viết này giới thiệu ba cách định nghĩa định thức. Có thể chứng minh rằng các phương pháp định nghĩa trong bài viết này là tương đương nhau.

## Định nghĩa bằng phương pháp hoán vị toàn phần

Kiến thức tiên quyết: [Hoán vị](../permutation.md), [Số nghịch thế](../permutation.md#số-nghịch-thế).

Khi tính thủ công các định thức bậc thấp, có thể sử dụng phương pháp này; độ phức tạp thời gian của nó ở mức giai thừa.

Sử dụng ký hiệu $\pi(j_1j_2\cdots j_n)$ để biểu thị số nghịch thế của hoán vị $j_1j_2\cdots j_n$, $S_n$ là tập hợp tất cả các hoán vị có độ dài $n$. Ký hiệu:

$$
\begin{aligned}
\det A &= \begin{vmatrix}
a_{11} & a_{12} & \cdots & a_{1n}\\
a_{21} & a_{22} & \cdots & a_{2n}\\
\vdots & \vdots &  & \vdots\\
a_{n1} & a_{n2} & \cdots & a_{nn}\\
\end{vmatrix} \\
&= \sum_{(j_1j_2\cdots j_n) \in S_n} (-1)^{\pi(j_1j_2\cdots j_n)} a_{1 j_1} a_{2 j_2}\dots a_{n j_n}
\end{aligned}
$$

Biểu thức định thức bậc $n$ này chỉ tổng đại số của $n!$ số hạng, các số hạng này là tích $a_{1j_1}a_{2j_2}\cdots a_{nj_n}$ của tất cả các cách chọn có thể gồm $n$ phần tử nằm trên các hàng khác nhau và các cột khác nhau trong ma trận vuông $A$.

Dấu đứng trước số hạng $a_{1j_1}a_{2j_2}\cdots a_{nj_n}$ là ${(-1)}^{\pi(j_1j_2\cdots j_n)}$, nghĩa là khi $j_1j_2\cdots j_n$ là hoán vị chẵn thì dấu là dương, còn khi $j_1j_2\cdots j_n$ là hoán vị lẻ thì dấu là âm.

Đối với quy tắc đường chéo của định thức bậc hai và bậc ba, thực chất chính là áp dụng định nghĩa hoán vị toàn phần. Định thức từ bậc bốn trở lên không còn áp dụng được quy tắc đường chéo nữa cũng vì cùng lý do này. Đặc biệt, định thức bậc một chính là bản thân phần tử đó.

Định lý: Lấy các phần tử từ các hàng thứ $i_1,i_2,\cdots,i_n$ và các cột thứ $j_1,j_2,\cdots,j_n$ của định thức bậc $n$ để lập thành tích

$$
a_{i_1j_1}a_{i_2j_2}\cdots a_{i_nj_n}
$$

Ở đây $i_1,i_2,\cdots,i_n$ và $j_1,j_2,\cdots,j_n$ đều là các hoán vị của $n$ số $1,2,\cdots,n$. Khi đó dấu của số hạng này trong định thức là ${(-1)}^{s+t}$, trong đó

$$
s=\pi(i_1i_2\cdots i_n)
$$

$$
t=\pi(j_1j_2\cdots j_n)
$$

Định lý: Định thức và định thức chuyển vị của nó bằng nhau.

Định lý: Giả sử tất cả các phần tử ở hàng thứ $i$ của định thức $\det A$ đều có thể biểu diễn thành tổng của hai số hạng:

$$
\begin{vmatrix}
a_{11} & a_{12} & \cdots & a_{1n}\\
\vdots & \vdots &  & \vdots\\
b_{i1}+c_{i1} & b_{i2}+c_{i2} & \cdots & b_{in}+c_{in}\\
\vdots & \vdots &  & \vdots\\
a_{n1} & a_{n2} & \cdots & a_{nn}\\
\end{vmatrix}
$$

Khi đó định thức này bằng tổng của hai định thức $\det A_1$ và $\det A_2$. Trong đó hàng thứ $i$ của $A_1$ là $b_{i1},b_{i2},\cdots,b_{in}$, hàng thứ $i$ của $A_2$ là $c_{i1},c_{i2},\cdots,c_{in}$, các hàng còn lại của $A_1$ và $A_2$ đều giống với $A$. Tính chất tương tự cũng đúng đối với cột.

## Định nghĩa bằng phương pháp quy nạp

Phương pháp này chỉ mô tả một tính chất đại số của định thức, độ phức tạp thời gian cũng ở mức giai thừa, không thích hợp để dùng cho việc tính toán.

### Phần bù đại số

Trong định thức bậc $n$ là $\det A$, chọn tùy ý $k$ hàng và $k$ cột của ma trận $A$. Ma trận bậc $k$ tạo thành bởi các phần tử nằm tại giao điểm của các hàng và cột này được gọi là ma trận con bậc $k$, và định thức của nó được gọi là định thức con bậc $k$.

Đối với định thức bậc $n$ là $\det A$, ma trận con bù $M_{ij}$ của một phần tử $a_{ij}$ chỉ ma trận con bậc $n-1$ còn lại sau khi gạch bỏ hàng và cột chứa $a_{ij}$ trong ma trận ban đầu $A$; định thức của nó $\det M_{ij}$ được gọi là định thức con bù.

Đối với định thức bậc $n$ là $\det A$, định thức con bù $\det M_{ij}$ của phần tử $a_{ij}$ sau khi gắn thêm dấu ${(-1)}^{i+j}$ được gọi là phần bù đại số của phần tử $a_{ij}$, ký hiệu là $A_{ij}$.

Từ định nghĩa bằng phương pháp hoán vị toàn phần ở mục trước có thể suy ra kết luận:

Định lý: Nếu trong một định thức bậc $n$ là $\det A$, các phần tử ở hàng thứ $i$ hoặc cột thứ $j$ ngoại trừ $a_{ij}$ đều bằng $0$, thì định thức này bằng tích của $a_{ij}$ và phần bù đại số $A_{ij}$ của nó.

### Khai triển định thức

Vì khi chuyển vị ma trận vuông thì định thức không đổi, nên chỉ cần giới thiệu một trong hai cách là khai triển theo hàng hoặc khai triển theo cột.

Định thức $\det A$ được định nghĩa là tổng của tích tất cả các phần tử trên một hàng (hoặc một cột) bất kỳ của nó với các phần bù đại số tương ứng của chúng.

Nói cách khác, định thức có thể được định nghĩa đệ quy bằng công thức khai triển theo hàng (hoặc theo cột):

$$
\begin{aligned}
\det A &= a_{i1}A_{i1}+a_{i2}A_{i2}+\cdots+a_{in}A_{in} \\
&= \sum_{j = 1}^{n} a_{ij}A_{ij} \\
&= \sum_{j = 1}^{n} (-1)^{i + j} a_{ij} \det M_{ij}
\end{aligned}
$$

$$
\begin{aligned}
\det A &= a_{1j}A_{1j}+a_{2j}A_{2j}+\cdots+a_{nj}A_{nj} \\
&= \sum_{i = 1}^{n} a_{ij}A_{ij} \\
&= \sum_{i = 1}^{n} (-1)^{i + j} a_{ij} \det M_{ij}
\end{aligned}
$$

Điểm dừng đệ quy là định thức của ma trận bậc một, giá trị của nó chính là phần tử duy nhất chứa trong ma trận đó.

Từ đó có kết luận:

Định lý: Tổng các tích của các phần tử trên một hàng (hoặc một cột) của định thức $\det A$ với phần bù đại số của các phần tử tương ứng trên một hàng khác (hoặc một cột khác) bằng $0$.

Nói cách khác, khi $i\neq j$:

$$
a_{i1}A_{j1}+a_{i2}A_{j2}+\cdots+a_{in}A_{jn}=0
$$

$$
a_{1i}A_{1j}+a_{2i}A_{2j}+\cdots+a_{ni}A_{nj}=0
$$

## Định nghĩa tiên đề hóa

Định nghĩa tiên đề hóa có nghĩa là, phép toán thỏa mãn một số tính chất nhất định chỉ có thể là định thức.

Kiến thức tiên quyết: [Phép biến đổi sơ cấp](./elementary-operations.md).

Ký hiệu $D_i(k)$ là [ma trận nhân hệ số](./elementary-operations.md#ma-trận-nhân), $P_{ij}$ là [ma trận hoán vị](./elementary-operations.md#ma-trận-đổi-chỗ), $T_{ij}(k)$ là [ma trận cộng bội](./elementary-operations.md#ma-trận-cộng-bội).

Đối với một phép toán $\det$ trên ma trận $A$ bậc $n$, nếu thỏa mãn bốn tính chất sau đây thì được gọi là định thức:

-   Nhân đồng thời tất cả các phần tử của một hàng hoặc một cột của định thức với một số $k$ thì bằng $k$ nhân với định thức đó.

    $$
    \det(D_i(k)A) = \det(AD_i(k)) = k \det A
    $$

-   Đổi chỗ hai hàng hoặc hai cột của một định thức thì định thức đổi dấu.

    $$
    \det(P_{ij}A) = \det(AP_{ij}) = -\det A
    $$

-   Nhân các phần tử của một hàng hoặc một cột của định thức với cùng một số rồi cộng vào các phần tử tương ứng của một hàng hoặc một cột khác thì định thức không đổi.

    $$
    \det(T_{ij}(k)A) = \det(AT_{ij}(k))= \det A
    $$

-   Định thức của ma trận đơn vị bằng $1$.

    $$
    \det I = 1
    $$

Sử dụng các tính chất liên quan đến phép biến đổi sơ cấp của định thức, ta có thể dễ dàng tính thủ công các định thức bậc cao hơn. Phương pháp [tính định thức bằng «Khử Gauss»](../numerical/gauss.md#tính-định-thức) cũng sử dụng tính chất này, với độ phức tạp thời gian là $O(n^3)$.

Các tính chất trên cũng có một số hệ quả:

-   Nhân tử chung của một hàng hoặc một cột trong định thức có thể đưa ra ngoài dấu định thức.
-   Nếu tất cả các phần tử của một hàng hoặc một cột trong định thức đều bằng $0$, thì định thức đó bằng $0$.
-   Nếu một định thức có hai hàng hoặc hai cột có các phần tử tương ứng tỷ lệ với nhau, thì định thức đó bằng $0$.
-   Nếu một định thức có hai hàng hoặc hai cột giống hệt nhau, thì định thức đó bằng $0$.

Những hệ quả này rất thường dùng khi tính định thức bằng tay.
