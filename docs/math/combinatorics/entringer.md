## Số Entringer

Số Entringer (Entringer number, [OEIS A008281](http://oeis.org/A008281)) $E(n,k)$ là số lượng hoán vị của $n+1$ số từ $0$ đến $n$ thỏa mãn các điều kiện sau:

-   Phần tử đầu tiên là $k$;
-   Phần tử tiếp theo nhỏ hơn phần tử đầu tiên, phần tử kế tiếp lớn hơn phần tử trước đó, phần tử kế tiếp nữa lại nhỏ hơn phần tử trước đó…… mối quan hệ thứ tự giữa các phần tử liền kề phía sau đều tuân theo quy luật như vậy.

Các giá trị khởi tạo của số Entringer là:

$$
E(0,0)=1
$$

$$
E(n,0)=0,n>0
$$

Hệ thức truy hồi:

$$
E(n,k)=E(n,k-1)+E(n-1,n-k)
$$

## Tam giác Seidel–Entringer–Arnold

Một tam giác số được sắp xếp hợp lý từ các số Entringer được gọi là tam giác Seidel–Entringer–Arnold (Seidel–Entringer–Arnold triangle, [OEIS A008280](http://oeis.org/A008280)). Tam giác này sắp xếp các số Entringer $E(n,k)$ theo thứ tự "cày ruộng" (ox-plowing order):

$$
\begin{aligned}
& E(0,0) \\
& E(1,0) \rightarrow E(1,1) \\
& E(2,2) \leftarrow E(2,1) \leftarrow E(2,0) \\
& E(3,0) \rightarrow E(3,1) \rightarrow E(3,2) \rightarrow E(3,3) \\
& E(4,4) \leftarrow E(4,3) \leftarrow E(4,2) \leftarrow E(4,1) \leftarrow E(4,0)
\end{aligned}
$$

Tức là:

$$
\begin{aligned}
& 1 \\
& 0 \rightarrow 1 \\
& 1 \leftarrow 1 \leftarrow 0 \\
& 0 \rightarrow 1 \rightarrow 2 \rightarrow 2 \\
& 5 \leftarrow 5 \leftarrow 4 \leftarrow 2 \leftarrow 0
\end{aligned}
$$

Ưu điểm của việc sắp xếp số Entringer theo cách này là nó nhất quán với hệ thức truy hồi $E(n,k)=E(n,k-1)+E(n-1,n-k)$, giúp dễ nhớ và dễ hiểu.

Số Entringer có hàm sinh mũ:

$$
\sum_{m=0}^\infty\sum_{n=0}^\infty E\left(m+n,\frac{1}{2}\left(m+n+{(-1)}^{m+n}(n-m)\right)\right)\frac{x^m}{m!}\frac{y^n}{n!}=\frac{\cos x+\sin x}{\cos (x+y)}
$$

Phân bố hệ số của hàm sinh này thực chất là một phép biến dạng kéo giãn đơn giản của tam giác Seidel–Entringer–Arnold ở trên:

$$
\begin{array}{ccccc}
E(0,0) & E(1,1) & E(2,0) & E(3,3) & E(4,0) \\
E(1,0) & E(2,1) & E(3,2) & E(4,1) & \\
E(2,2) & E(3,1) & E(4,2) & & \\
E(3,0) & E(4,3) & & & \\
E(4,4) & & & &
\end{array}
$$

Tức là:

$$
\begin{aligned}
& 1\quad 1\quad 0\quad 2\quad 0\\
& 0\quad 1\quad 2\quad 2\\
& 1\quad 1\quad 4\\
& 0\quad 5\\
& 5
\end{aligned}
$$

## Hoán vị zigzag

Một hoán vị zigzag (zigzag permutation) là một hoán vị $c_1$ đến $c_n$ của các số từ $1$ đến $n$, sao cho giá trị của bất kỳ phần tử $c_i$ nào cũng không nằm giữa $c_{i-1}$ và $c_{i+1}$.

Đối với số lượng hoán vị zigzag $Z_n$ ([OEIS A001250](http://oeis.org/A001250)), bắt đầu từ $n=0$ ta có:

$$
1, 1, 2, 4, 10, 32, 122, 544, \cdots
$$

Ví dụ, các hoán vị xen kẽ với vài giá trị $n$ đầu tiên là:

$$
\begin{aligned}
n=1: & \{1\}\\
n=2: & \{1,2\}, \{2,1\}\\
n=3: & \{1,3,2\}, \{2,1,3\}, \{2,3,1\}, \{3,1,2\}\\
n=4: & \{1,3,2,4\}, \{1,4,2,3\}, \{2,1,4,3\}, \{2,3,1,4\}, \{2,4,1,3\}, \\
& \{3,1,4,2\}, \{3,2,4,1\}, \{3,4,1,2\}, \{4,1,3,2\}, \{4,2,3,1\}
\end{aligned}
$$

## Hoán vị xen kẽ và số zigzag

(Lưu ý phân biệt với "hoán vị hỗn loạn".)

Với $n$ lớn hơn $1$, mỗi hoán vị zigzag khi đảo ngược lại vẫn là một hoán vị zigzag, có thể ghép cặp từng đôi một, do đó số lượng chắc chắn là số chẵn.

Ở đây đưa ra thêm một cách ghép cặp: chia các hoán vị zigzag thành hoán vị xen kẽ (alternating permutation) và hoán vị phản xen kẽ (reverse alternating permutation).

Phần tử đầu tiên của hoán vị xen kẽ lớn hơn phần tử thứ hai, với quan hệ thứ tự:

$$
c_1>c_2<c_3>\cdots
$$

Phần tử đầu tiên của hoán vị phản xen kẽ nhỏ hơn phần tử thứ hai, với quan hệ thứ tự:

$$
c_1<c_2>c_3<\cdots
$$

Nếu đổi chỗ $1$ và $n$, đổi chỗ $2$ và $n-1$, cứ thế tiếp tục, thì có thể chuyển đổi qua lại giữa tập hợp hoán vị xen kẽ và tập hợp hoán vị phản xen kẽ. Do đó, số lượng hoán vị xen kẽ và hoán vị phản xen kẽ bằng nhau, đúng bằng một nửa số hoán vị zigzag.

Với $n$ lớn hơn $1$, ký hiệu:

$$
A_n=\frac{Z_n}{2}
$$

Định nghĩa giá trị khởi tạo:

$$
A_0=A_1=1
$$

Ở đây $A_n$ được gọi là số zigzag (Euler zigzag number, [OEIS A000111](http://oeis.org/A000111)), bắt đầu từ $n=0$ ta có:

$$
1, 1, 1, 2, 5, 16, 61, 272, \cdots
$$

Tiếp theo ta thử tính $A_n$.

Trong các số từ $1$ đến $n$, chọn $k$ số để tạo thành tập con, có $\dbinom{n}{k}$ cách chọn.

Trong tập con $k$ phần tử này, chọn một hoán vị phản xen kẽ $u$, có $A_k$ cách chọn; lấy tập hợp đầy đủ trừ đi tập con $k$ phần tử này, trong tập con $n-k$ phần tử còn lại, chọn một hoán vị phản xen kẽ $v$, có $A_{n-k}$ cách chọn.

Xét hoán vị $n+1$ phần tử $w$, đảo ngược $u$ làm phần đầu, nối thêm $n+1$, rồi nối tiếp $v$. Khi đó, $w$ chắc chắn là một hoán vị zigzag, hơn nữa bất kỳ hoán vị zigzag $n+1$ phần tử nào cũng đều có thể cắt tại vị trí $n+1$ để thu được các hoán vị phản xen kẽ $u$ và $v$ tương ứng, và các hoán vị zigzag $n+1$ phần tử khác nhau sẽ tương ứng với các $u$ và $v$ khác nhau.

Do đó ta có hệ thức truy hồi:

$$
2A_{n+1}=\sum_{k=0}^n \dbinom{n}{k} A_k A_{n-k}
$$

$$
2(n+1)\frac{A_{n+1}}{(n+1)!}=\sum_{k=0}^n \frac{A_k}{k!}\frac{A_{n-k}}{(n-k)!}
$$

Khi $n$ bằng $0$ thì không thỏa mãn công thức truy hồi này, các giá trị khởi tạo $A_0$ và $A_1$ đều là $1$.

Có thể thấy, đây là tích chập của một hàm sinh mũ. Giả sử hàm sinh mũ của $A_n$ là $y$, ta có phương trình vi phân:

$$
2\frac{\mathrm{d}y}{\mathrm{d}x}=y^2+1
$$

Vế phải cộng thêm $1$ là để xử lý trường hợp đặc biệt khi $n$ bằng $0$. Nghiệm tổng quát của phương trình này là:

$$
y=\tan\left(\frac{1}{2}x+C\right)
$$

Sau khi thay điều kiện số hạng thứ $0$ bằng $1$, ta thu được nghiệm riêng:

$$
y=\tan x+\sec x
$$

Hàm tang là hàm lẻ, hàm secant là hàm chẵn, tổng của cả hai tạo thành hàm sinh của số zigzag.

## Mối quan hệ giữa số Entringer và số zigzag

Theo định nghĩa của số Entringer, số Entringer $E(n,k)$ là số lượng hoán vị xen kẽ của các số từ $0$ đến $n$ có phần tử đầu tiên là $k$. Do đó giữa số Entringer và số zigzag thực chất có mối quan hệ:

$$
A_n=E(n,n)
$$

Việc gọi $A_n$ là "số zigzag" cũng có lý do: ký hiệu $E_n$ là số Euler (Euler number), $B_n$ là số Bernoulli.

Khi $n$ chẵn, số zigzag có chỉ số chẵn còn được gọi là "số secant" $S_n$ hoặc "số zig". Có mối quan hệ:

$$
A_n=(-1)^{n/2}E_n
$$

Các số hạng đầu tiên là ([OEIS A000364](http://oeis.org/A000364)):

$$
1, 1, 5, 61, 1385, \cdots
$$

Khi $n$ lẻ, số zigzag có chỉ số lẻ còn được gọi là "số tangent" $T_n$ hoặc "số zag". Có mối quan hệ:

$$
A_n=\frac{(-1)^{(n-1)/2}2^{n+1}(2^{n+1}-1)B_{n+1}}{n+1}
$$

Các số hạng đầu tiên là ([OEIS A000182](http://oeis.org/A000182)):

$$
1, 2, 16, 272, 7936, \cdots
$$

Do đó với khai triển Taylor tại $x=0$, có thể biểu diễn số secant và số tangent:

$$
\sec x=A_0+A_2\frac{x^2}{2!}+A_4\frac{x^4}{4!}+\cdots
$$

$$
\tan x=A_1x+A_3\frac{x^3}{3!}+A_5\frac{x^5}{5!}+\cdots
$$

Hoặc viết gộp lại:

$$
\sec x+\tan x=A_0+A_1x+A_2\frac{x^2}{2!}+A_3\frac{x^3}{3!}+A_4\frac{x^4}{4!}+A_5\frac{x^5}{5!}+\cdots
$$

Tạo thành hàm sinh của số zigzag.

## Tài liệu tham khảo và liên kết

1.  [Alternating permutation - Wikipedia](https://en.wikipedia.org/wiki/Alternating_permutation)
