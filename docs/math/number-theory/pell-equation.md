Kiến thức tiên quyết: [Liên phân số](./continued-fraction.md), [Trường bậc hai](./quadratic.md)

## Giới thiệu

Bài viết này thảo luận về cách giải phương trình Pell (tổng quát). Phương trình Pell tổng quát là phương trình vô định theo hai ẩn $x$ và $y$ có dạng

$$
x^2-Dy^2=N,
$$

trong đó, $D$ là số nguyên dương và không phải là số chính phương[^not-square], $N$ là số nguyên khác $0$. Phương trình Pell theo nghĩa hẹp đặc biệt chỉ trường hợp $N=1$ hoặc $N=\pm 1$, đôi khi cũng bao gồm cả trường hợp $N=\pm 4$. Phương trình Pell tổng quát có liên hệ mật thiết với việc tìm số nguyên bậc hai có chuẩn bằng $N$ trong vành số nguyên bậc hai thực, còn các trường hợp thường được gọi là phương trình Pell (theo nghĩa hẹp) có thể được xem là việc tìm các đơn vị trong vành số nguyên bậc hai thực.

Khi bài viết này nhắc đến phương trình Pell, nó đặc biệt chỉ trường hợp $N=1$. Tương ứng, trường hợp $N=-1$ được gọi là phương trình Pell âm[^neg-pell] (negative Pell's equation).

## Cấu trúc nghiệm

Nghiệm nguyên $(x,y)$ của phương trình Pell tổng quát có liên hệ mật thiết với số nguyên bậc hai $x+y\sqrt{D}$, do đó trong các tài liệu, nghiệm của phương trình Pell thường được viết dưới dạng $x+y\sqrt{D}$. Vì chuẩn của số nguyên bậc hai là

$$
N(x+y\sqrt{D}) = x^2-Dy^2,
$$

nên phương trình Pell tổng quát đại khái tương đương với việc tìm số nguyên bậc hai có chuẩn bằng $N$. Tuy nhiên, giữa hai khái niệm này thực sự có một sự khác biệt tinh tế. Khi $x$ và $y$ đều là số nguyên, $x+y\sqrt{D}$ chắc chắn là số nguyên bậc hai; ngược lại, số nguyên bậc hai không nhất thiết yêu cầu $x$ và $y$ đều là số nguyên — trong trường hợp $D\equiv 1\pmod 4$, $x$ và $y$ còn có thể đồng thời là số bán nguyên[^half-int].

Sự khác biệt này đặc biệt quan trọng khi tìm đơn vị cơ bản. Bởi vì đơn vị trong vành số nguyên bậc hai là các số nguyên bậc hai có chuẩn bằng $\pm 1$. Đối với $D\equiv 2,3\pmod 4$, để tìm được các đơn vị như vậy, chỉ cần giải phương trình Pell tổng quát trong trường hợp $N=\pm 1$; nhưng đối với $D\equiv 1\pmod 4$, cần phải xét thêm trường hợp $N=\pm 4$. [Phần dưới đây](#truong-hop-chuan-bang-4) sẽ thảo luận về phương pháp tìm đơn vị.

Để hiểu cấu trúc nghiệm của phương trình Pell tổng quát, cần bắt đầu từ [đẳng thức Brahmagupta](https://en.wikipedia.org/wiki/Brahmagupta%27s_identity):

$$
(x_1^2-Dy_1^2)(x_2^2-Dy_2^2)=(x_1x_2+Dy_1y_2)^2-D(x_1y_2+x_2y_1)^2.
$$

Điều này tương đương với tính chất bảo toàn phép nhân của chuẩn số nguyên bậc hai, tức là

$$
\begin{aligned}
N\left(x_1+y_1\sqrt{D}\right)N\left(x_2+y_2\sqrt{D}\right) &= N\left((x_1+y_1\sqrt{D})(x_2+y_2\sqrt{D})\right) \\
&= N\left((x_1x_2+Dy_1y_2)+(x_1y_2+x_2y_1)\sqrt{D}\right).
\end{aligned}
$$

Sử dụng đẳng thức này, ta có thể kết hợp nghiệm nguyên của phương trình $x^2-Dy^2=N_1$ và phương trình $x^2-Dy^2=N_2$ thành nghiệm nguyên của phương trình $x^2-Dy^2=N_1N_2$. Tất nhiên, đứng từ góc độ số nguyên bậc hai, việc kết hợp nghiệm chính là phép nhân các số nguyên bậc hai, điều này thể hiện sự thuận tiện của việc ký hiệu nghiệm phương trình Pell dưới dạng số nguyên bậc hai. Đặc biệt, lấy $N_1=N$ và $N_2=1$, ta có thể thấy rằng nếu biết một nghiệm của $x^2-Dy^2=N$ và toàn bộ nghiệm của phương trình Pell tương ứng $x^2-Dy^2=1$, thì có thể thu được nhiều nghiệm hơn của $x^2-Dy^2=N$. Tất nhiên, phương pháp này chưa chắc đã sinh ra được toàn bộ nghiệm. Nhưng ít nhất điều này cho thấy việc hiểu cấu trúc nghiệm của phương trình Pell đóng vai trò quan trọng đối với việc hiểu cấu trúc nghiệm của phương trình Pell tổng quát.

### Phương trình Pell

Ý nghĩa hình học của phương trình $x^2-Dy^2=1$ là một đường hyperbol có trục thực nằm trên trục $x$ và trục ảo nằm trên trục $y$. Mỗi điểm trên hyperbol tương ứng duy nhất với một giá trị khác $0$ của $x+y\sqrt{D}$: nhánh trái của hyperbol tương ứng với giá trị âm của $x+y\sqrt{D}$, còn nhánh phải tương ứng với giá trị dương. Hơn nữa, trên mỗi nhánh, giá trị của $x+y\sqrt{D}$ tương ứng với hyperbol tăng ngặt từ dưới lên trên. Giá trị của số nguyên bậc hai đã gán một thứ tự tự nhiên cho các nghiệm của phương trình Pell.

Hyperbol đối xứng qua cả trục $x$ và trục $y$, do đó khi thảo luận nghiệm của phương trình Pell chỉ cần xét phần nằm trong góc phần tư thứ nhất là đủ, các nghiệm còn lại có thể thu được nhờ tính đối xứng. Điều này tương đương với việc chỉ xét các nghiệm $x+y\sqrt{D}>1$. Nếu phương trình ngoài $(\pm 1,0)$ còn tồn tại nghiệm không tầm thường, thì trong góc phần tư thứ nhất chắc chắn tồn tại nghiệm $(x_1,y_1)$ có giá trị $x+y\sqrt{D}$ nhỏ nhất, đây cũng là điểm nguyên có cả hoành độ và tung độ nhỏ nhất trong góc phần tư thứ nhất (không tính các trục tọa độ), được gọi là nghiệm cơ bản (fundamental solution)[^fundamental-solution] của phương trình Pell. Theo thảo luận ở trên, các cặp số nguyên $(x_k,y_k)$ thỏa mãn $x_k+y_k\sqrt{D}=(x_1+y_1\sqrt{D})^k$ đều là nghiệm của phương trình Pell, và đều nằm trong góc phần tư thứ nhất. Ngược lại, đây thực sự là toàn bộ nghiệm của phương trình Pell trong góc phần tư thứ nhất. Kết hợp lại với tính đối xứng, ta thu được kết luận sau:

???+ note "Định lý"
    Giả sử nghiệm cơ bản của phương trình Pell $x^2-Dy^2=1$ là $(x_1,y_1)$. Khi đó, toàn bộ nghiệm của nó là
    
    $$
    \{(x,y):x+y\sqrt{D}=\pm(x_1+y_1\sqrt{D})^k,k\in\mathbf Z\}.
    $$

??? note "Chứng minh"
    Trước hết chứng minh trong góc phần tư thứ nhất không tồn tại nghiệm nào khác. Giả sử tồn tại một nghiệm khác $x+y\sqrt{D}$ sao cho với một số $k\ge 0$ nào đó ta có
    
    $$
    x_k+y_k\sqrt{D}< x+y\sqrt{D}< x_{k+1}+y_{k+1}\sqrt{D}.
    $$
    
    Về mặt hình học, điều này tương đương với việc điểm nguyên $(x,y)$ rơi vào giữa $(x_k,y_k)$ và $(x_{k+1},y_{k+1})$ trên đường hyperbol (không tính hai đầu mút). Nhân đồng thời bất đẳng thức với $x_k-y_k\sqrt{D}=(x_k+y_k\sqrt{D})^{-1}$, ta được
    
    $$
    1< (x+y\sqrt{D})(x_k-y_k\sqrt{D})=(xx_k-Dyy_k)+(x_ky-xy_k)\sqrt{D} < x_1+y_1\sqrt{D}.
    $$
    
    Theo tính đơn điệu đã đề cập ở trên, bất đẳng thức này cho thấy $(xx_k-Dyy_k,x_ky-xy_k)$ là một điểm nguyên nằm giữa $(1,0)$ và $(x_1,y_1)$. Điều này mâu thuẫn với cách chọn $(x_1,y_1)$.
    
    Khi mở rộng nghiệm từ góc phần tư thứ nhất ra toàn bộ mặt phẳng, việc lấy số đối của số mũ $k$ (tức là lấy nghịch đảo toàn bộ) chính là đối xứng qua trục $x$, còn lấy số đối toàn bộ chính là đối xứng qua gốc tọa độ. Cộng thêm nghiệm tầm thường khi $k=0$, ta thu được toàn bộ nghiệm của phương trình Pell.

Thảo luận ở trên chỉ mới giả sử sự tồn tại của nghiệm cơ bản. Bây giờ cần chỉ ra rằng phương trình Pell luôn tồn tại nghiệm không tầm thường.

???+ note "Định lý"
    Phương trình Pell $x^2-Dy^2=1$ luôn tồn tại nghiệm nguyên khác $(\pm 1,0)$.

??? note "Chứng minh"
    Trước hết, [Định lý Dirichlet](./continued-fraction.md#xap-xi-so-thuc-bang-gian-phan) chỉ ra rằng tồn tại vô số cặp số nguyên dương $(x,y)$ sao cho
    
    $$
    \left|\dfrac{x}{y}-\sqrt{D}\right| \le \dfrac{1}{y^2}
    $$
    
    đều thỏa mãn bất đẳng thức
    
    $$
    |x^2-Dy^2|=y^2\left|\dfrac{x}{y}-\sqrt{D}\right|\left|\dfrac{x}{y}+\sqrt{D}\right| \le \dfrac{1}{y^2}+2\sqrt{D}<1+2\sqrt{D}.
    $$
    
    Do đó, tất yếu tồn tại số nguyên $m\in(-1-2\sqrt{D},1+2\sqrt{D})$ sao cho có vô số cặp $(x,y)$ đều thỏa mãn $x^2-Dy^2 = m$. Phân loại các cặp $(x,y)$ này theo số dư khi chia cho $m$, ta biết rằng với một cặp số nguyên $(x_0,y_0)$ nào đó, chắc chắn tồn tại vô số cặp $(x,y)$ sao cho $x\equiv x_0\pmod m$ và $y\equiv y_0\pmod m$. Lấy bất kỳ hai cặp phân biệt $(x_1,y_1)$ và $(x_2,y_2)$ thỏa mãn các điều kiện này, khi đó
    
    $$
    \dfrac{x_1+y_1\sqrt{D}}{x_2+y_2\sqrt{D}}=\dfrac{x_1x_2-Dy_1y_2}{m}+\dfrac{x_2y_1-x_1y_2}{m}\sqrt{D}.
    $$
    
    Vì theo quan hệ đồng dư ta có
    
    $$
    \begin{aligned}
    x_1x_2-Dy_1y_2 &\equiv x_0^2-Dy_0^2 = m \equiv 0 \pmod{|m|},\\
    x_2y_1-x_1y_2 &\equiv x_0y_0-x_0y_0 = 0 \pmod{|m|},
    \end{aligned}
    $$
    
    điều này cho thấy vế phải của biểu thức trên cho ra một nghiệm nguyên. Hơn nữa, vì $(x_1,y_1)\neq(x_2,y_2)$ nên nó không tầm thường. Điều này chứng tỏ phương trình Pell thực sự tồn tại nghiệm không tầm thường.

Tất nhiên, phần này chỉ cung cấp một chứng minh không mang tính kiến thiết; ở phần sau khi thảo luận về cách giải phương trình Pell, ta sẽ sử dụng trực tiếp giản phân của liên phân số để kiến thiết nghiệm của phương trình Pell, qua đó cung cấp một chứng minh khác cho sự tồn tại nghiệm không tầm thường của phương trình Pell. Ngoài ra, mặc dù cấu trúc nghiệm của phương trình Pell thu được trong phần này nhất quán với cấu trúc đơn vị của vành số nguyên bậc hai thực, nhưng đối với trường hợp $D\equiv 1\pmod 4$, phần này chưa giải quyết hoàn toàn bài toán cấu trúc đơn vị của vành số nguyên bậc hai tương ứng, điều này sẽ được thảo luận thêm ở phần dưới.

### Phương trình Pell tổng quát

Đồ thị của phương trình Pell tổng quát $x^2-Dy^2=N$ cũng là một đường hyperbol trên mặt phẳng, cũng nhận trục $x$ và trục $y$ làm trục đối xứng. Ở trên đã chỉ ra rằng một số nghiệm của phương trình $x^2-Dy^2=N$ có thể chỉ sai khác nhau một nhân tử là nghiệm của phương trình Pell, điều này có nghĩa là có thể phân hoạch tập nghiệm của phương trình $x^2-Dy^2=N$ thành các lớp tương đương. Đối với hai nghiệm $(x_1,y_1)$ và $(x_2,y_2)$ của phương trình $x^2-Dy^2=N$, nếu tồn tại nghiệm $(u,v)$ của phương trình Pell sao cho $x_2+y_2\sqrt{D}=(x_1+y_1\sqrt{D})(u+v\sqrt{D})$, thì hai nghiệm $(x_1,y_1)$ và $(x_2,y_2)$ được gọi là tương đương. Điều kiện cần và đủ để hai nghiệm tương đương là

$$
N\mid (x_1x_2-Dy_1y_2),\ N\mid (x_2y_1-x_1y_2).
$$

Vì nghiệm của phương trình Pell tương đối dễ tìm, một ý tưởng tự nhiên là tìm một nghiệm trong mỗi lớp tương đương kể trên. Chỉ cần biết những nghiệm này, ta có thể dùng nghiệm của phương trình Pell tương ứng để thu được toàn bộ nghiệm của phương trình Pell tổng quát cần tìm. Trong một lớp tương đương nghiệm của phương trình Pell tổng quát, do tính đối xứng, mỗi lớp tương đương đều tồn tại nghiệm có tung độ $y$ không âm nhưng nhỏ nhất có thể: nếu nghiệm như vậy là duy nhất, nó được gọi là nghiệm cơ bản của lớp tương đương đó; ngược lại, lớp tương đương đó tất yếu có hai nghiệm có $y$ không âm và nhỏ nhất, hơn nữa chúng đối xứng nhau qua trục $y$, khi đó chọn nghiệm có $x>0$ làm nghiệm cơ bản. Từ đó, việc giải phương trình Pell tổng quát $x^2-Dy^2=N$ tương đương với việc tìm tập nghiệm cơ bản $U$ của nó. Giả sử nghiệm cơ bản của phương trình Pell tương ứng là $(r,s)$, thì tập hợp toàn bộ nghiệm của phương trình Pell tổng quát là

$$
\{(x,y):x+y\sqrt{D}=\pm(r+s\sqrt{D})^k(u+v\sqrt{D}),k\in\mathbf Z,u+v\sqrt{D}\in U\}.
$$

Số lượng nghiệm cơ bản của phương trình Pell tổng quát chắc chắn là hữu hạn. Điều này là do từ biểu thức nghiệm tổng quát ở trên có thể thấy giá trị tuyệt đối $|u+v\sqrt{D}|$ chắc chắn nằm giữa $r-s\sqrt{D}$ và $r+s\sqrt{D}$. Các tài liệu tham khảo ở cuối bài cung cấp ước lượng chặt hơn về phạm vi tọa độ của nghiệm cơ bản. Tất nhiên, khác với trường hợp phương trình Pell, phương trình Pell tổng quát có thể vô nghiệm.

Ngoài việc sử dụng phép kết hợp nghiệm, để từ một nghiệm $(u,v)$ của phương trình Pell tổng quát và nghiệm cơ bản $(r,s)$ của phương trình Pell thu được toàn bộ nghiệm trong cùng một lớp tương đương, ta còn có thể sử dụng quan hệ truy hồi sau

$$
x_{k} = 2rx_{k-1} - x_{k-2},\ y_{k} = 2ry_{k-1} - y_{k-2},
$$

trong đó, $x_k+y_k\sqrt{D}=(r+s\sqrt{D})^k(u+v\sqrt{D})$. Điều này là do cả $x_k$ và $y_k$ đều có thể viết dưới dạng $A(r+s\sqrt{D})^k+B(r-s\sqrt{D})^k$ đối với một cặp số thực $(A,B)$ nào đó, và theo định lý Viète, $r\pm s\sqrt{D}$ là hai nghiệm thực của phương trình $x^2-2rx+1=0$, do đó $x_k$ và $y_k$ đều thỏa mãn quan hệ truy hồi tuyến tính bậc hai hệ số hằng ở trên. So với phép kết hợp nghiệm, công thức truy hồi này có ít phép nhân hơn.

## Phương pháp giải

Cả phương trình Pell và phương trình Pell tổng quát đều có thể giải bằng liên phân số.

### Thuật toán PQa

Các thuật toán được thảo luận trong bài viết này đều dựa trên thuật toán PQa, thuật toán này có thể dùng để tìm biểu diễn liên phân số của một số vô tỷ bậc hai cụ thể.

Giả sử các số nguyên $P_0,Q_0,D$ thỏa mãn $Q_0\neq 0$, $D>0$ và không phải là số chính phương, cùng với $P_0^2\equiv D\pmod{Q_0}$. Khi đó, biểu diễn liên phân số $[a_0,a_1,\cdots]$ của số vô tỷ bậc hai

$$
\omega=\dfrac{P_0+\sqrt{D}}{Q_0}
$$

có thể tìm được thông qua [công thức truy hồi](./continued-fraction.md#so-vo-ty-bac-hai) sau:

$$
a_k = \left\lfloor\dfrac{P_k+\sqrt{D}}{Q_k}\right\rfloor,\ P_{k+1} = a_kQ_k - P_k,\ Q_{k+1} = \dfrac{D-P_{k+1}^2}{Q_k}.
$$

Tiếp theo, tử số và mẫu số $A_k$ và $B_k$ của giản phân thứ $k$ của $\omega$ được cho bởi [công thức truy hồi](./continued-fraction.md#quan-he-truy-hoi) sau:

$$
A_k = a_kA_{k-1} + A_{k-2},\ B_k = a_kB_{k-1} + B_{k-2}
$$

với $A_{-1} = 1$, $A_{-2}=0$, $B_{-1}=0$, $B_{-2}=1$.

Tính đúng đắn của các công thức này đã được chứng minh trong bài viết về liên phân số. Ở đó cũng đã chỉ ra rằng, vì số vô tỷ bậc hai là [liên phân số tuần hoàn](./continued-fraction.md#so-vo-ty-bac-hai), nên bộ ba $(P_k,Q_k,a_k)$ cuối cùng sẽ đi vào chu kỳ, thuật toán luôn có thể dừng sau hữu hạn bước. Giả sử độ dài nhỏ nhất của chu kỳ là $\ell$, và vị trí bắt đầu sớm nhất của chu kỳ là $k_0$, thì biểu diễn liên phân số của số vô tỷ bậc hai có thể viết thành

$$
\omega=[a_0,\cdots,a_{k_0-1},\overline{a_{k_0},\cdots,a_{k_0+\ell-1}}].
$$

Để giải phương trình Pell bằng thuật toán PQa, cần thiết lập kết luận sau:

???+ note "Định lý"
    Tiếp tục sử dụng các ký hiệu trên. Đặt $G_k=Q_0A_k-P_0B_k$, khi đó cặp số nguyên $(G_{k-1},B_{k-1})$ thỏa mãn hệ thức
    
    $$
    G_{k-1}^2-DB_{k-1}^2=(-1)^{k}Q_0Q_{k},
    $$
    
    và ước chung lớn nhất $\gcd(G_{k-1},B_{k-1})$ của chúng chia hết $Q_{k}$.

??? note "Chứng minh"
    Giả sử trong biểu diễn liên phân số của $\omega$, phần dư (thương đầy đủ) thứ $k$ là $\omega_{k}$, tức là
    
    $$
    \omega = [a_0,a_1,\cdots,a_{k-1},\omega_k] = \dfrac{\omega_k A_{k-1}+A_{k-2}}{\omega_k B_{k-1}+B_{k-2}}.
    $$
    
    Thay $\omega=(P_0+\sqrt{D})/Q_0$ và $\omega_k=(P_k+\sqrt{D})/Q_k$ vào biểu thức trên, ta được
    
    $$
    \dfrac{P_0+\sqrt{D}}{Q_0} = \dfrac{(P_k+\sqrt{D})A_{k-1}+Q_kA_{k-2}}{(P_k+\sqrt{D})B_{k-1}+Q_kB_{k-2}}.
    $$
    
    Khử mẫu ở hai vế và so sánh hệ số của phần hữu tỷ và phần vô tỷ, sau đó thay biểu thức của $G_k$ vào, ta thu được các đẳng thức sau:
    
    $$
    \begin{aligned}
    G_{k-1} &= P_kB_{k-1} + Q_kB_{k-2},\\
    DB_{k-1} &= P_kG_{k-1} + Q_kG_{k-2}.
    \end{aligned}
    $$
    
    Do đó, nhân phương trình thứ nhất với $G_{k-1}$ trừ đi phương trình thứ hai nhân với $B_{k-1}$, ta có
    
    $$
    \begin{aligned}
    G_{k-1}^2-DB_{k-1}^2 &= (B_{k-2}G_{k-1}-B_{k-1}G_{k-2})Q_k \\
    &= (A_{k-1}B_{k-2}-B_{k-1}A_{k-2})Q_0Q_k \\
    &= (-1)^kQ_0Q_k.
    \end{aligned}
    $$
    
    Bước cuối cùng sử dụng [công thức hiệu](./continued-fraction.md#danh-gia-sai-so) của giản phân. Điều này chứng minh được kết luận thứ nhất.
    
    Để chứng minh kết luận thứ hai, thay biểu thức của $G_k$ vào kết luận thứ nhất, ta có
    
    $$
    (Q_0A_{k-1}-P_0B_{k-1})^2 - DB_{k-1}^2 = (-1)^kQ_0Q_k.
    $$
    
    Vì vậy, sử dụng $Q_0\mid(P_0^2-D)$, ta có
    
    $$
    Q_0A_{k-1}^2 +\left(\dfrac{P_0^2-D}{Q_0}B_{k-1}- 2P_0A_{k-1}\right)B_{k-1} = (-1)^kQ_k.
    $$
    
    Do đó, $\gcd(G_{k-1},B_{k-1}) = \gcd(Q_0A_{k-1},B_{k-1})$ chia hết $Q_k$.

Kết luận này cung cấp một phương pháp để tìm nghiệm của phương trình $x^2-Dy^2=N$. Nếu chọn hợp lý $Q_0>0$ và chọn $P_0$ là nghiệm của phương trình đồng dư $P_0^2\equiv D\pmod{Q_0}$, thì bằng cách thực hiện thuật toán PQa đối với $(P_0+\sqrt{D})/Q_0$ cho đến khi tìm được $(-1)^kQ_0Q_{k}=N$, khi đó $(G_{k-1},B_{k-1})$ sẽ trở thành một nghiệm của phương trình ban đầu. Hơn nữa, nếu $Q_k=\pm 1$, thì nghiệm thu được bằng cách này chắc chắn là nghiệm nguyên thủy, nghĩa là $G_{k-1}$ và $B_{k-1}$ chắc chắn nguyên tố cùng nhau.

Ý tưởng này là cốt lõi để giải phương trình Pell và phương trình Pell tổng quát. Sau khi hiểu ý tưởng này, dưới đây ta sẽ bắt tay vào xử lý một số chi tiết của thuật toán và chứng minh rằng mọi nghiệm đều có thể thu được thông qua cách này.

### Phương trình Pell

Để giải phương trình Pell $x^2-Dy^2=1$, chỉ cần chạy thuật toán PQa cho $(P_0,Q_0,D)=(0,1,D)$ cho đến khi xuất hiện $(-1)^kQ_k=1$, khi đó $(A_{k-1},B_{k-1})$ chính là một nghiệm của phương trình Pell (vì $G_{k-1}$ lúc này chính là $A_{k-1}$). Tất nhiên, đối với phương trình Pell, ta có thể mô tả quá trình này một cách chính xác hơn.

Trước hết, nghiệm chắc chắn xuất hiện ở cuối chu kỳ. Quá trình trên tương đương với việc khai triển liên phân số cho $\sqrt{D}$. Về điều này, đã có [kết luận](./continued-fraction.md#lien-phan-so-tuan-hoan-don):

$$
\sqrt{D} = [\lfloor\sqrt{D}\rfloor,\overline{a_1,\cdots,a_{\ell-1},2\lfloor\sqrt{D}\rfloor}].
$$

Ở đây, độ dài chu kỳ là $\ell$, và vị trí bắt đầu là số hạng thứ $1$ (chỉ số bắt đầu từ $0$). Hơn nữa, phần dư thứ $\ell$ của nó bằng $\lfloor\sqrt{D}\rfloor+\sqrt{D}$, điều này cho thấy $Q_{\ell}=1$. Do đó, nếu $\ell$ là số chẵn, thì $(A_{\ell-1},B_{\ell-1})$ là một nghiệm không tầm thường của phương trình Pell; nếu $\ell$ là số lẻ, thì $(A_{2\ell-1},B_{2\ell-1})$ là một nghiệm không tầm thường của phương trình Pell.

Tiếp theo cần chỉ ra rằng nghiệm vừa thu được này chắc chắn là nghiệm cơ bản. Kết luận này dựa trên hai lý do: thứ nhất, mọi phân số $x/y$ tương ứng với nghiệm nguyên dương $(x,y)$ của phương trình Pell đều xuất hiện trong các giản phân của $\sqrt{D}$, điều này đảm bảo $(x,y)$ tất yếu là một cặp $(A_k,B_k)$ nào đó trong quá trình thuật toán PQa; thứ hai, ngoại trừ cuối chu kỳ, sẽ không xuất hiện vị trí nào khác có $Q_k=1$, bởi vì quan hệ truy hồi của $A_k$ và $B_k$ đảm bảo độ lớn của chúng tăng theo chỉ số, nên nghiệm nguyên dương nhỏ nhất (tức là nghiệm cơ bản) tất yếu xuất hiện tại vị trí vừa chỉ ra. Hai lý do này có thể được suy ra lần lượt từ hai định lý sau đây:

???+ note "Định lý"
    Giả sử phương trình $x^2-Dy^2=N$ có nghiệm nguyên dương $(x,y)$, nếu $|N|<\sqrt{D}$, thì $\dfrac{x}{y}$ chắc chắn bằng một giản phân của $\sqrt{D}$.

??? note "Chứng minh"
    Khi $N>0$, vì $x^2-Dy^2>0$, nên $x>y\sqrt{D}$. Do đó, ta có
    
    $$
    \left|\dfrac{x}{y}-\sqrt{D}\right| = \dfrac{N}{y(x+y\sqrt{D})}<\dfrac{N}{2y^2\sqrt{D}}<\dfrac{1}{2y^2}.
    $$
    
    Theo [tiêu chuẩn nhận biết Legendre](./continued-fraction.md#tieu-chuan-nhan-biet-gian-phan), $\dfrac{x}{y}$ là một giản phân của $\sqrt{D}$.
    
    Khi $N<0$, $x>y\sqrt{D}$ không còn đúng nữa. Vì vậy, chuyển sang xét nghiệm của phương trình $y^2-\dfrac{1}{D}x^2=-\dfrac{N}{D}$. Vì $\dfrac{|N|}{D}<\sqrt{\dfrac{1}{D}}$, nên lập luận trên vẫn đúng. Điều này cho thấy $\dfrac{y}{x}$ là một giản phân của $\dfrac{1}{\sqrt{D}}$. Theo [định lý nghịch đảo](./continued-fraction.md#quan-he-truy-hoi), $\dfrac{x}{y}$ cũng là một giản phân của $\sqrt{D}$.

???+ note "Định lý"
    Trong quá trình chạy thuật toán PQa ở trên cho $(P_0,Q_0,D)=(0,1,D)$, $Q_k=1$ tất yếu suy ra $\ell\mid k$.

??? note "Chứng minh"
    Trong biểu diễn liên phân số của $\sqrt{D}$, ngoại trừ phần dư thứ $0$, tất cả các phần dư khác đều là [liên phân số tuần hoàn đơn](./continued-fraction.md#lien-phan-so-tuan-hoan-don). Giả sử $Q_k=1$. Theo kết luận của Galois, tất yếu có phần dư $\omega_k=P_k+\sqrt{D}>1$, và liên hợp của nó $-1<P_k-\sqrt{D}<0$, điều này cho thấy $P_k=\lfloor\sqrt{D}\rfloor$. Do đó, phần dư $\omega_k$ bằng $\omega_\ell$. Nhưng sự lặp lại của phần dư đồng nghĩa với sự tuần hoàn của liên phân số, nếu $k$ không phải là bội nguyên của $\ell$, sẽ mâu thuẫn với việc $\ell$ là chu kỳ dương nhỏ nhất. Vì vậy, tất yếu có $\ell\mid k$.

Tổng hợp thảo luận của phần này ta thấy rằng, chỉ cần khai triển liên phân số cho $\sqrt{D}$, tức là chạy thuật toán PQa bắt đầu từ $(P_0,Q_0,D)=(0,1,D)$, khi lần đầu tiên thu được $Q_\ell=1$, ta đã đến cuối chu kỳ đầu tiên. Lúc này, nếu $\ell$ là số chẵn, thì $(A_{\ell-1},B_{\ell-1})$ là nghiệm cơ bản của phương trình Pell; ngược lại, $(A_{2\ell-1},B_{2\ell-1})$ là nghiệm cơ bản của phương trình Pell. Đối với trường hợp độ dài chu kỳ $\ell$ là số lẻ, không cần thiết phải chạy tiếp thuật toán PQa đến gấp đôi chu kỳ, vì ngay sau đây ta sẽ chỉ ra rằng $A_{2\ell-1}+B_{2\ell-1}\sqrt{D}=(A_{\ell-1}+B_{\ell-1}\sqrt{D})^2$, do đó có thể tính trực tiếp nghiệm cơ bản của phương trình Pell từ $(A_{\ell-1},B_{\ell-1})$. Tất cả các nghiệm khác của phương trình Pell đều có thể tính thông qua nghiệm cơ bản của nó.

??? example "Ví dụ"
    1.  Giải phương trình $x^2-14y^2=1$.
    
        Chạy thuật toán PQa cho $(P_0,Q_0,D)=(0,1,14)$ cho kết quả như sau: (phần tô đỏ là chu kỳ đầu tiên)
    
        | $k$ | $P$ | $Q$ |        $a$       |  $A$  |  $B$ |  $G$  | $G^2-DB^2$ |
        | :-: | :-: | :-: | :--------------: | :---: | :--: | :---: | :--------: |
        | $0$ | $0$ | $1$ |        $3$       |  $3$  |  $1$ |  $3$  |    $-5$    |
        | $1$ | $3$ | $5$ | $\color{red}{1}$ |  $4$  |  $1$ |  $4$  |     $2$    |
        | $2$ | $2$ | $2$ | $\color{red}{2}$ |  $11$ |  $3$ |  $11$ |    $-5$    |
        | $3$ | $2$ | $5$ | $\color{red}{1}$ |  $15$ |  $4$ |  $15$ |     $1$    |
        | $4$ | $3$ | $1$ | $\color{red}{6}$ | $101$ | $27$ | $101$ |    $-5$    |
        | $5$ | $3$ | $5$ |        $1$       | $116$ | $31$ | $116$ |     $2$    |
    
        Độ dài chu kỳ $\ell=4$ là số chẵn. Nghiệm nguyên dương nhỏ nhất của phương trình là $(G_3,B_3)=(15,4)$.
    2.  Giải phương trình $x^2-41y^2=1$.
    
        Chạy thuật toán PQa cho $(P_0,Q_0,D)=(0,1,41)$ cho kết quả như sau: (phần tô đỏ là chu kỳ đầu tiên)
    
        | $k$ | $P$ | $Q$ |        $a$        |   $A$   |   $B$  |   $G$   | $G^2-DB^2$ |
        | :-: | :-: | :-: | :---------------: | :-----: | :----: | :-----: | :--------: |
        | $0$ | $0$ | $1$ |        $6$        |   $6$   |   $1$  |   $6$   |    $-5$    |
        | $1$ | $6$ | $5$ |  $\color{red}{2}$ |   $13$  |   $2$  |   $13$  |     $5$    |
        | $2$ | $4$ | $5$ |  $\color{red}{2}$ |   $32$  |   $5$  |   $32$  |    $-1$    |
        | $3$ | $6$ | $1$ | $\color{red}{12}$ |  $397$  |  $62$  |  $397$  |     $5$    |
        | $4$ | $6$ | $5$ |        $2$        |  $826$  |  $129$ |  $826$  |    $-5$    |
        | $5$ | $4$ | $5$ |        $2$        |  $2049$ |  $320$ |  $2049$ |     $1$    |
        | $6$ | $6$ | $1$ |        $12$       | $25414$ | $3969$ | $25414$ |    $-5$    |
        | $7$ | $6$ | $5$ |        $2$        | $52877$ | $8258$ | $52877$ |     $5$    |
    
        Độ dài chu kỳ $\ell=3$ là số lẻ. Nghiệm nguyên dương nhỏ nhất của phương trình là $(G_5,B_5)=(2049,320)$. Nó cũng có thể được tính thông qua $(G_2,B_2)=(32,5)$:
    
        $$
        (32+5\sqrt{41})^2=2049+320\sqrt{41}.
        $$

### Phương trình Pell âm

Theo thảo luận ở phần trước, nghiệm của phương trình Pell âm cũng tất yếu tương ứng với các giản phân của $\sqrt{D}$, và chỉ có thể xuất hiện tại vị trí $(-1)^kQ_k=-1$. Điều này chỉ có thể xuất hiện ở cuối chu kỳ. Do đó, phương trình Pell âm có nghiệm khi và chỉ khi độ dài chu kỳ $\ell$ là số lẻ. Khi nghiệm tồn tại, $(A_{\ell-1},B_{\ell-1})$ chính là nghiệm cơ bản của phương trình Pell âm. Cách giải của nó nhất quán với phần trước.

Sử dụng ý tưởng tương tự như chứng minh cấu trúc nghiệm của phương trình Pell ở trên, có thể chứng minh kết luận sau:

???+ note "Định lý"
    Giả sử phương trình $x^2-Dy^2=-1$ có nghiệm, và nghiệm cơ bản là $(x_1,y_1)$. Khi đó, mọi nghiệm nguyên của $x^2-Dy^2=\pm 1$ đều thuộc tập hợp
    
    $$
    \{(x,y):x+y\sqrt{D}=\pm(x_1+y_1\sqrt{D})^k,k\in\mathbf Z\}.
    $$
    
    Đặc biệt, nghiệm nguyên $(x_2,y_2)$ thỏa mãn $x_2+y_2\sqrt{D}=(x_1+y_1\sqrt{D})^2$ chính là nghiệm cơ bản của $x^2-Dy^2=1$.

??? note "Chứng minh"
    Do tính đối xứng, chỉ cần xét các nghiệm nguyên dương, tức là trường hợp $x+y\sqrt{D}>1$. Nhưng vì $x^2-Dy^2=\pm 1$ là hai nhánh hyperbol nên $x+y\sqrt{D}$ không thể thiết lập tương ứng một-một với $(x,y)$. Để xử lý khó khăn này, trước hết chứng minh $(x_2,y_2)$ ở trên là nghiệm cơ bản của $x^2-Dy^2=1$.
    
    Hiển nhiên $(x_2,y_2)$ là nghiệm của $x^2-Dy^2=1$. Nếu đặt $(z,w)$ là nghiệm cơ bản của $x^2-Dy^2=1$, thì tất yếu có $1<z+w\sqrt{D}\le x_2+y_2\sqrt{D}$. Nếu bất đẳng thức bên phải không chứa dấu bằng, thì chia đồng thời bất đẳng thức cho $x_1+y_1\sqrt{D}$ ta được $-x_1+y_1\sqrt{D}<(z+w\sqrt{D})(-x_1+y_1\sqrt{D})<x_1+y_1\sqrt{D}$. Khai triển biểu thức ở giữa bất đẳng thức này sẽ thu được dạng $x'+y'\sqrt{D}$, chuẩn của nó là $-1$ và $(x',y')$ cũng là nghiệm nguyên. Lấy nghịch đảo bất đẳng thức này, ta thấy $-x'+y'\sqrt{D}$ cũng rơi vào khoảng giữa $-x_1+y_1\sqrt{D}$ và $x_1+y_1\sqrt{D}$. Hai số nguyên bậc hai $\pm x'+y'\sqrt{D}$ là nghịch đảo của nhau, tất yếu có một số lớn hơn $1$. Nhưng giữa $1$ và $x_1+y_1\sqrt{D}$ không thể xuất hiện thêm số nguyên bậc hai nào khác có chuẩn bằng $-1$, điều này mâu thuẫn với tính nhỏ nhất của $x_1+y_1\sqrt{D}$. Vì vậy, tất yếu phải có $x_2+y_2\sqrt{D}=z+w\sqrt{D}$, tức là $(x_2,y_2)$ là nghiệm cơ bản của phương trình $x^2-Dy^2=1$.
    
    Dựa trên điều này, nếu xuất hiện nghiệm $(x,y)$ của phương trình $x^2-Dy^2=\pm 1$ không tương ứng với bất kỳ $(x_1+y_1\sqrt{D})^k$ nào, thì tất yếu tồn tại $k$ sao cho $(x_1+y_1\sqrt{D})^{2k}<x+y\sqrt{D}<(x_1+y_1\sqrt{D})^{2k+2}$, khử nhân tử $(x_1+y_1\sqrt{D})^{2k+1}$, ta thấy tồn tại số nguyên bậc hai $x'+y'\sqrt{D}\neq 1$ có chuẩn bằng $\pm 1$ nằm giữa $-x_1+y_1\sqrt{D}$ và $x_1+y_1\sqrt{D}$. Lặp lại lập luận dùng nghịch đảo ở đoạn trên, điều này mâu thuẫn với tính nhỏ nhất của $x_1+y_1\sqrt{D}$. Do đó mệnh đề ban đầu được chứng minh.

Vì $(A_{\ell-1},B_{\ell-1})$ là nghiệm nguyên dương nhỏ nhất của phương trình Pell âm, mà mọi nghiệm nguyên dương của $x^2-Dy^2=\pm 1$ đều xuất hiện trong tập hợp

$$
\{(x,y):x+y\sqrt{D}=(A_{\ell-1}+B_{\ell-1}\sqrt{D})^k,k\in\mathbf N_+\},
$$

hơn nữa các nghiệm nguyên dương này tất yếu tương ứng với các giản phân của $\sqrt{D}$ tại vị trí (liền trước) cuối chu kỳ, và tử số cùng mẫu số của giản phân tăng ngặt, nên với mọi $k\in\mathbf N_+$ ta luôn có

$$
(A_{\ell-1}+B_{\ell-1}\sqrt{D})^k = A_{k\ell-1}+B_{k\ell-1}\sqrt{D}.
$$

Trong tất cả các nghiệm nguyên dương này, khi $k$ lẻ thì đó là nghiệm của phương trình Pell âm, khi $k$ chẵn thì đó là nghiệm của phương trình Pell, hai loại này xuất hiện xen kẽ nhau.

Để phán đoán xem phương trình Pell âm có nghiệm hay không, cần tính độ dài chu kỳ của khai triển liên phân số của $\sqrt{D}$, điều này không dễ tính, do đó người ta hy vọng tìm được phương pháp phán đoán đơn giản hơn. Tuy nhiên, hiện tại vẫn chưa có phương pháp phán đoán nào có điều kiện ngắn gọn và dễ tính toán[^solubility-neg-pell]. Ở đây chỉ đưa ra một kết luận đơn giản.

???+ note "Định lý"
    Nếu phương trình $x^2-Dy^2=-1$ có nghiệm, thì $4$ không chia hết $D$ và $D$ không chứa ước nguyên tố dạng $4k+3$. Ngược lại, nếu $D=2$ hoặc $D$ là số nguyên tố dạng $4k+1$, thì phương trình chắc chắn có nghiệm.

??? note "Chứng minh"
    Trước hết, phương trình Pell âm có nghiệm đồng nghĩa với việc $-1$ là thặng dư bậc hai của $D$, do đó $-1$ cũng là thặng dư bậc hai của bất kỳ ước $d$ nào của $D$, suy ra $d\neq 4$ và $d$ không phải là số nguyên tố dạng $4k+3$. Ngược lại, phương trình $x^2-2y^2=-1$ có nghiệm không tầm thường $(1,1)$. Trường hợp còn lại là khi $D$ là số nguyên tố dạng $4k+1$.
    
    Giả sử $D$ là số nguyên tố dạng $4k+1$, cần chứng minh phương trình $x^2-Dy^2=-1$ có nghiệm. Ý tưởng là xuất phát từ nghiệm cơ bản $(u,v)$ của phương trình Pell $x^2-Dy^2=1$ để kiến thiết nghiệm $(\alpha,\beta)$ của $x^2-Dy^2=-1$. Nếu $u$ là số chẵn, lấy modulo $4$ hai vế của $u^2-Dv^2=1$ ta được $v^2\equiv -1\pmod 4$, nhưng $-1$ không phải là thặng dư bậc hai modulo $4$. Mâu thuẫn này chứng tỏ $u$ là số lẻ. Xét đẳng thức $Dv^2=u^2-1=(u+1)(u-1)$. Vì $u$ là số lẻ nên $\gcd(u+1,u-1)=\gcd(u+1,2)=2$. Dựa vào sự thật này, phân bổ các ước của $Dv^2$ cho $u+1$ và $u-1$, tất yếu một số có dạng $2\alpha^2$, số còn lại có dạng $2D\beta^2$, trong đó $\alpha$ và $\beta$ là các số nguyên dương nguyên tố cùng nhau và $v=2\alpha\beta$. Thay $u=\alpha^2+D\beta^2$ và $v=2\alpha\beta$ vào $u^2-Dv^2=1$, ta được $\alpha^2-D\beta^2=\pm 1$. Vì $(u,v)$ là nghiệm cơ bản của phương trình Pell và $(\alpha,\beta)$ là cặp số nguyên dương nhỏ hơn $(u,v)$, nên vế phải của đẳng thức này không thể là $+1$, do đó chỉ có thể là $-1$. Điều này chứng tỏ $x^2-Dy^2=-1$ tồn tại nghiệm $(\alpha,\beta)$.

Nếu $D$ là hợp số, thì việc không chứa ước nguyên tố dạng $4k+3$ và không chứa ước chính phương cũng không thể đảm bảo phương trình $x^2-Dy^2=-1$ có nghiệm, ví dụ phương trình $x^2-34y^2=-1$ vô nghiệm.

??? example "Ví dụ"
    Sử dụng kết quả tính toán trong ví dụ trên, ta biết rằng phương trình $x^2-14y^2=-1$ vô nghiệm, và nghiệm nguyên dương nhỏ nhất của phương trình $x^2-41y^2=-1$ là $(G_2,B_2)=(32,5)$.

### Trường hợp chuẩn bằng ±4

Tiếp theo ta thảo luận nghiệm của phương trình $x^2-Dy^2=\pm 4$. Lúc này, tính chất của nghiệm phụ thuộc vào giá trị của $D\bmod 4$.

Có một số trường hợp khá dễ. Nếu $D\equiv 0\pmod 4$, thì $x$ là số chẵn, do đó $(x/2,y)$ là nghiệm của phương trình $u^2-(D/4)v^2=\pm 1$. Trong các trường hợp còn lại, tất yếu $x,y$ cùng lẻ hoặc cùng chẵn. Nếu $x,y$ cùng lẻ, lấy modulo $4$ hai vế phương trình ta được $D\equiv 1\pmod 4$. Vì vậy, nếu $D\equiv 2,3\pmod 4$, thì $x,y$ chỉ có thể cùng chẵn, do đó $(x/2,y/2)$ là nghiệm của phương trình $u^2-Dv^2=\pm 1$. Do đó, ngoại trừ trường hợp $D\equiv 1\pmod 4$, nghiệm của phương trình $x^2-Dy^2=\pm 4$ đều có thể thu được thông qua nghiệm của phương trình Pell (âm) tương ứng.

Bây giờ thảo luận trường hợp $D\equiv 1\pmod 4$, trường hợp này không thể quy giản đơn giản về các trường hợp đã giải quyết. Để tìm nghiệm cơ bản, có thể áp dụng thuật toán PQa cho $(P_0,Q_0,D)=(1,2,D)$, khi lần đầu tiên thu được $Q_\ell=2$, ta đã đến cuối chu kỳ đầu tiên. Nếu độ dài chu kỳ $\ell$ là số chẵn, thì $(G_{\ell-1},B_{\ell-1})$ chính là nghiệm cơ bản của phương trình $x^2-Dy^2=4$; ngược lại, $(G_{\ell-1},B_{\ell-1})$ chính là nghiệm cơ bản của phương trình $x^2-Dy^2=-4$. Xuất phát từ $(G_{\ell-1},B_{\ell-1})$, có thể thu được mọi nghiệm của phương trình $x^2-Dy^2=\pm 4$:

$$
\left\{(x,y):\dfrac{x+y\sqrt{D}}{2}=\pm\left(\dfrac{G_{\ell-1}+B_{\ell-1}\sqrt{D}}{2}\right)^k,k\in\mathbf Z\right\}.
$$

Nếu độ dài chu kỳ $\ell$ là số chẵn, tất cả các cặp này đều là nghiệm của phương trình $x^2-Dy^2=4$; ngược lại, khi $k$ lẻ, $(x,y)$ là nghiệm của phương trình $x^2-Dy^2=-4$, còn khi $k$ chẵn, $(x,y)$ là nghiệm của phương trình $x^2-Dy^2=4$.

Tính đúng đắn của thuật toán này phụ thuộc vào các sự thật sau:

???+ note "Định lý"
    Giả sử phương trình $x^2-Dy^2=\pm 4$ có nghiệm nguyên dương $(x,y)$. Nếu $D\equiv 1\pmod 4$, thì $\dfrac{(x+y)/2}{y}$ chắc chắn là một giản phân của $\dfrac{1+\sqrt{D}}{2}$.

??? note "Chứng minh"
    Trước hết lưu ý rằng lúc này $x,y$ tất yếu cùng tính chẵn lẻ, nên $(x+y)/2$ là số nguyên. Nếu $(x,y)$ là nghiệm của phương trình $x^2-Dy^2=4$, thì $x>y\sqrt{D}>2y$, vì vậy,
    
    $$
    \left|\dfrac{(x+y)/2}{y}-\dfrac{1+\sqrt{D}}{2}\right| = \dfrac{2}{y(x+y\sqrt{D})}<\dfrac{1}{2y^2}.
    $$
    
    Theo [tiêu chuẩn nhận biết Legendre](./continued-fraction.md#tieu-chuan-nhan-biet-gian-phan), $\dfrac{(x+y)/2}{y}$ là một giản phân của $\dfrac{1+\sqrt{D}}{2}$.
    
    Nếu $(x,y)$ là nghiệm của phương trình $x^2-Dy^2=-4$, thì để thiết lập bất đẳng thức trên, chỉ cần chứng minh $4y<x+y\sqrt{D}$. Điều này đúng ít nhất cho mọi trường hợp ngoại trừ $D=5,13$. Đối với trường hợp $D=5,13$, thay $x=\sqrt{Dy^2-4}$ vào bất đẳng thức đó ta thấy nó tương đương với $2(\sqrt{D}-2)y^2>1$. Ngoại trừ $(D,y)=(5,1)$, bất đẳng thức này đúng với mọi $D=5,13$ và mọi số nguyên dương $y$. Việc còn lại là kiểm chứng trường hợp $(D,y)=(5,1)$, lúc này nghiệm của phương trình $x^2-5y^2=-4$ là $(x,y)=(1,1)$, cần kiểm chứng $\dfrac{1}{1}$ là giản phân của $\dfrac{1+\sqrt{5}}{2}=[\overline{1}]$, và điều này hiển nhiên đúng.

???+ note "Định lý"
    Giả sử $D$ là số nguyên dương nhưng không phải là số chính phương. Khai triển liên phân số của số vô tỷ bậc hai $\omega=\dfrac{1+\sqrt{D}}{2}$ có dạng
    
    $$
    \omega = [\lfloor\omega\rfloor,\overline{a_1,\cdots,a_{\ell-1},2\lfloor\omega\rfloor-1}],
    $$
    
    trong đó, $\ell$ là độ dài chu kỳ, và $a_k=a_{\ell-k}$ đúng với mọi $1\le k<\ell$.

??? note "Chứng minh"
    Vì $\lfloor\omega\rfloor-1+\omega>1$, và liên hợp của nó bằng $\lfloor\omega\rfloor - \omega$, nằm giữa $-1$ và $0$, nên theo [kết luận của Galois](./continued-fraction.md#lien-phan-so-tuan-hoan-don), $\lfloor\omega\rfloor-1+\omega$ là liên phân số tuần hoàn đơn, có thể viết thành
    
    $$
    \lfloor\omega\rfloor-1+\omega = [\overline{2\lfloor\omega\rfloor-1,a_1,\cdots,a_{\ell-1}}].
    $$
    
    Mà kết luận của Galois về nghịch đảo liên hợp âm chỉ ra rằng
    
    $$
    \dfrac{1}{\omega-\lfloor\omega\rfloor} = [\overline{a_{\ell-1},\cdots,a_1,2\lfloor\omega\rfloor-1}].
    $$
    
    Do đó, theo định nghĩa liên phân số, ta có
    
    $$
    \lfloor\omega\rfloor-1+\omega = 2\lfloor\omega\rfloor-1 + \dfrac{1}{\dfrac{1}{\omega-\lfloor\omega\rfloor}} = [2\lfloor\omega\rfloor-1,\overline{a_{\ell-1},\cdots,a_1,2\lfloor\omega\rfloor-1}].
    $$
    
    Tính duy nhất của biểu diễn liên phân số cho thấy $a_k=a_{\ell-k}$ đúng với mọi $1\le k<\ell$, do đó biểu thức khai triển cần chứng minh cũng đúng.

???+ note "Định lý"
    Giả sử $D\equiv 1\pmod 4$. Trong quá trình chạy thuật toán PQa ở trên cho $(P_0,Q_0,D)=(1,2,D)$, $Q_k=2$ tất yếu suy ra $\ell\mid k$.

??? note "Chứng minh"
    Trong biểu diễn liên phân số của $\dfrac{1+\sqrt{D}}{2}$, ngoại trừ phần dư thứ $0$, tất cả các phần dư khác đều là [liên phân số tuần hoàn đơn](./continued-fraction.md#lien-phan-so-tuan-hoan-don). Giả sử $Q_k=2$. Theo kết luận của Galois, tất yếu có liên hợp của phần dư $\omega_k=\dfrac{P_k+\sqrt{D}}{2}$ thỏa mãn $-1<\dfrac{P_k-\sqrt{D}}{2}<0$, tức là $\sqrt{D}-2<P_k<\sqrt{D}$. Vì trong thuật toán PQa luôn có $Q_k\mid P_k^2-D$ (xem [chứng minh tính đúng đắn của thuật toán](./continued-fraction.md#so-vo-ty-bac-hai)), nên $P_k$ chắc chắn là số lẻ, điều này cho thấy $P_k$ nhận giá trị duy nhất, tức là $P_k=P_0+2(\lfloor\omega\rfloor-1)$, nói cách khác phần dư $\omega_k=\omega_\ell$. Nhưng sự lặp lại của phần dư đồng nghĩa với sự tuần hoàn của liên phân số, nếu $k$ không phải là bội nguyên của $\ell$, sẽ mâu thuẫn với việc $\ell$ là chu kỳ dương nhỏ nhất. Vì vậy, tất yếu có $\ell\mid k$.

???+ note "Định lý"
    Giả sử nghiệm nguyên dương nhỏ nhất của phương trình $x^2-Dy^2=\pm 4$ là $(x_1,y_1)$. Khi đó, toàn bộ nghiệm của nó là
    
    $$
    \left\{(x,y):\dfrac{x+y\sqrt{D}}{2}=\pm\left(\dfrac{x_1+y_1\sqrt{D}}{2}\right)^k,k\in\mathbf Z\right\}.
    $$

??? note "Chứng minh"
    Do tính đối xứng, chỉ cần xét các nghiệm nguyên dương $(x,y)$ là đủ. Điều cần chứng minh ở đây chỉ là các cặp số thực $(x,y)$ trong tập hợp thực sự là nghiệm nguyên của phương trình $x^2-Dy^2=\pm 4$. Phần còn lại chỉ cần lặp lại chứng minh về cấu trúc nghiệm của phương trình $x^2-Dy^2=\pm 1$.
    
    Thực chất điều cần chứng minh là, với mọi nghiệm nguyên $(x_1,y_1)$ và $(x_2,y_2)$ của phương trình $x^2-Dy^2=\pm 4$, cặp số thực dương $(x_3,y_3)$ được định nghĩa như sau vẫn là nghiệm nguyên:
    
    $$
    \dfrac{x_3+y_3\sqrt{D}}{2} = \dfrac{x_1+y_1\sqrt{D}}{2}\dfrac{x_2+y_2\sqrt{D}}{2}.
    $$
    
    Khai triển vế phải, so sánh hệ số của số hạng hữu tỷ và số hạng vô tỷ ta được
    
    $$
    x_3=\dfrac{x_1x_2+Dy_1y_2}{2},\ y_3=\dfrac{x_1y_2+x_2y_1}{2}.
    $$
    
    Vì với $i=1,2$ ta có $x_i\equiv x_i^2\equiv Dy_i^2\equiv Dy_i\pmod 2$, nên
    
    $$
    \begin{aligned}
    2x_3 &= x_1x_2+Dy_1y_2 \equiv D^2y_1y_2+Dy_1y_2=D(D+1)y_1y_2 \equiv 0 \pmod 2,\\
    2y_3 &= x_1y_2+x_2y_1 \equiv Dy_1y_2+Dy_2y_1 = 2Dy_1y_2 \equiv 0 \pmod 2.
    \end{aligned}
    $$
    
    Điều này cho thấy $x_3$ và $y_3$ đều là số nguyên. Sử dụng thêm tính chất chuẩn bảo toàn phép nhân ta biết được $(x_3,y_3)$ là nghiệm của $x^2-Dy^2=\pm 4$.

Tổng hợp các sự thật này, lặp lại lập luận của các phần trước, ta có thể chứng minh tính đúng đắn của thuật toán trên dùng để giải phương trình $x^2-Dy^2=\pm 4$. Các kết quả này cho thấy phương trình $x^2-Dy^2=\pm 4$ có cấu trúc nghiệm đơn giản tương tự như phương trình $x^2-Dy^2=\pm 1$: mọi nghiệm của nó đều có thể biểu diễn thông qua nghiệm nguyên dương nhỏ nhất của nó mà không cần giải thêm phương trình nào khác.

Thực ra, mọi nghiệm của phương trình $x^2-Dy^2=\pm 1$ đều có thể tìm thấy trong các nghiệm của phương trình $x^2-Dy^2=\pm 4$, do đó nhìn từ góc độ này, phương trình $x^2-Dy^2=\pm 4$ mang tính cơ bản hơn. Hiển nhiên, $(x,y)$ là nghiệm của phương trình $x^2-Dy^2=\pm 1$ khi và chỉ khi $(2x,2y)$ là nghiệm của phương trình $x^2-Dy^2=\pm 4$. Phân tích ở trên đã chỉ ra rằng khi $D\equiv 2,3\pmod 4$, mọi nghiệm của phương trình $x^2-Dy^2=\pm 4$ đều chắc chắn cùng là số chẵn, do đó tương ứng với nghiệm của $x^2-Dy^2=\pm 1$.

Khi $D\equiv 0\pmod 4$, trong nghiệm $(x,y)$ của phương trình $x^2-Dy^2=\pm 4$, $x$ chắc chắn là số chẵn, nhưng $y$ có thể là số lẻ. Nếu trong nghiệm nguyên dương nhỏ nhất $(x_1,y_1)$ của phương trình $x^2-Dy^2=\pm 4$, $y_1$ là số chẵn, thì trong mọi nghiệm $y$ cũng chắc chắn là số chẵn, lúc này các nghiệm nguyên đó tương ứng một-một với nghiệm nguyên của phương trình $x^2-Dy^2=\pm 1$; nhưng nếu trong nghiệm nguyên nhỏ nhất $(x_1,y_1)$, $y_1$ là số lẻ, thì tính chẵn lẻ của $y_k$ sẽ giống với $k$ và thay đổi xen kẽ, do đó chỉ khi $k$ chẵn mới tương ứng với nghiệm của phương trình $x^2-Dy^2=\pm 1$. Nếu trong nghiệm nguyên dương nhỏ nhất của $x^2-Dy^2=\pm 4$, $y_1$ là số lẻ và chuẩn của $x_1+y_1\sqrt{D}$ là $-4$, thì đối với các $D$ như vậy, $x^2-Dy^2=-4$ có nghiệm, nhưng $x^2-Dy^2=-1$ vô nghiệm.

Khi $D\equiv 1\pmod 4$, nghiệm $(x,y)$ của phương trình $x^2-Dy^2=\pm 4$ có thể cùng là số lẻ, cũng có thể cùng là số chẵn. Nếu nghiệm nguyên dương nhỏ nhất $(x_1,y_1)$ đã cùng là số chẵn, thì mọi nghiệm nguyên của nó cũng chắc chắn cùng là số chẵn, nên luôn tương ứng với nghiệm nguyên của phương trình $x^2-Dy^2=\pm 1$. Nếu nghiệm nguyên dương nhỏ nhất $(x_1,y_1)$ cùng là số lẻ, thì ta có kết luận sau:

???+ note "Định lý"
    Giả sử nghiệm nguyên dương nhỏ nhất của phương trình $x^2-Dy^2=\pm 4$ là $(x_1,y_1)$. Nếu $x_1$ và $y_1$ cùng là số lẻ, thì $D\equiv 5\pmod 8$, và nghiệm nguyên $(x,y)$ của phương trình này cùng là số chẵn khi và chỉ khi
    
    $$
    \dfrac{x+y\sqrt{D}}{2} = \pm\left(\dfrac{x_1+y_1\sqrt{D}}{2}\right)^{3k},k\in\mathbf Z.
    $$

??? note "Chứng minh"
    Lấy modulo $8$ đồng thời hai vế của đẳng thức $x_1^2-Dy_1^2=\pm 4$, ta thu được $D\equiv 5\pmod 8$. Để chứng minh kết luận thứ hai, trước hết chứng minh $(x_3,y_3)$ đều là số chẵn, bởi vì
    
    $$
    \dfrac{x_3+y_3\sqrt{D}}{2} = \left(\dfrac{x_1+y_1\sqrt{D}}{2}\right)^{3} = \dfrac{x_1^3+3Dx_1y_1^2}{8}+\dfrac{3x_1^2y_1+Dy_1^3}{8}\sqrt{D},
    $$
    
    nên chỉ cần chứng minh vế phải là số nguyên. Vì bình phương của số lẻ chia $8$ dư $1$, nên ta có
    
    $$
    \begin{aligned}
    &x_1^3+3Dx_1y_1^2 = x_1(x_1^2+3Dy_1^2) \equiv x_1(1+3\times 5\times 1) = 16x_1 = 0 \pmod 8,\\
    &3x_1^2y_1+Dy_1^3 = y_1(3x_1^2+Dy_1^2) \equiv y_1(3\times 1+5\times 1) = 8y_1 = 0 \pmod 8.
    \end{aligned}
    $$
    
    Điều này chứng tỏ $x_3,y_3$ đều là số chẵn. Từ đó, với mọi $k\in\mathbf Z$, đều có
    
    $$
    \dfrac{x+y\sqrt{D}}{2} = \pm\left(\dfrac{x_1+y_1\sqrt{D}}{2}\right)^{3k} = \pm\left(\dfrac{x_3+y_3\sqrt{D}}{2}\right)^k \in \mathbf Z[\sqrt{D}],
    $$
    
    do đó các $(x,y)$ lúc này đều là số chẵn. Ngược lại, với $r=1,2$, ta luôn có
    
    $$
    \pm\left(\dfrac{x_1+y_1\sqrt{D}}{2}\right)^{3k+r} = \pm\left(\dfrac{x_3+y_3\sqrt{D}}{2}\right)^k\left(\dfrac{x_r+y_r\sqrt{D}}{2}\right).
    $$
    
    Để chứng minh $(x,y)$ tương ứng không phải là số nguyên, chỉ cần chứng minh biểu thức này không phải là số nguyên, tức là thừa số thứ hai trong tích ở vế phải không phải là số nguyên. Điều này khi $r=1$ chính là giả thiết đã cho; khi $r=2$, bởi vì
    
    $$
    \dfrac{x_2+y_2\sqrt{D}}{2} = \left(\dfrac{x_1+y_1\sqrt{D}}{2}\right)^2 = \dfrac{x_1^2+Dy_1^2}{4} + \dfrac{x_1y_1}{2}\sqrt{D},
    $$
    
    hơn nữa $x_1^2+Dy_1^2\equiv 1+1\times 1=2\pmod 4$, $x_1y_1\equiv 1\pmod 2$, nên biểu thức này cũng không phải là số nguyên. Điều này chứng minh rằng chỉ khi số mũ là bội của $3$, thì nghiệm tương ứng mới cùng là số chẵn.

Nói cách khác, cứ mỗi ba nghiệm của phương trình $x^2-Dy^2=\pm 4$ thì có một nghiệm cùng là số chẵn, nó tương ứng với nghiệm nguyên của $x^2-Dy^2=\pm 1$. Điều này cũng cho thấy, đối với $D\equiv 1\pmod 4$, phương trình $x^2-Dy^2=-4$ có nghiệm khi và chỉ khi phương trình $x^2-Dy^2=-1$ có nghiệm.

Những thảo luận tính đến hiện tại đã đủ để tính đơn vị cơ bản của vành số nguyên bậc hai thực. Giả sử $D$ là số nguyên dương và không chứa ước chính phương. Đối với trường hợp $D\equiv 2,3\pmod 4$, chỉ cần tìm nghiệm nguyên dương nhỏ nhất của $x^2-Dy^2=\pm 1$; còn đối với trường hợp $D\equiv 1\pmod 4$, chỉ cần tìm nghiệm nguyên dương nhỏ nhất của $x^2-Dy^2=\pm 4$. Khi tìm được nghiệm nguyên dương nhỏ nhất $(x,y)$, đối với $D\equiv 2,3\pmod 4$, đơn vị cơ bản chính là $\pm x\pm y\sqrt{D}$; đối với $D\equiv 1\pmod 4$, đơn vị cơ bản chính là $\dfrac{\pm x\pm y\sqrt{D}}{2}$.

??? example "Ví dụ"
    1.  Giải phương trình $x^2-14y^2=\pm 4$.
    
        Sử dụng tính toán trong ví dụ trước, ta biết rằng nghiệm nguyên dương nhỏ nhất của phương trình $x^2-14y^2=4$ là $(30,8)$, còn phương trình $x^2-14y^2=-4$ vô nghiệm.
    2.  Giải phương trình $x^2-41y^2=\pm 4$.
    
        Chạy thuật toán PQa cho $(P_0,Q_0,D)=(1,2,41)$ cho kết quả như sau: (phần tô đỏ là chu kỳ đầu tiên)
    
        |  $k$ | $P$ | $Q$ |        $a$       |   $A$   |   $B$  |   $G$   | $G^2-DB^2$ |
        | :--: | :-: | :-: | :--------------: | :-----: | :----: | :-----: | :--------: |
        |  $0$ | $1$ | $2$ |        $3$       |   $3$   |   $1$  |   $5$   |    $-16$   |
        |  $1$ | $5$ | $8$ | $\color{red}{1}$ |   $4$   |   $1$  |   $7$   |     $8$    |
        |  $2$ | $3$ | $4$ | $\color{red}{2}$ |   $11$  |   $3$  |   $19$  |    $-8$    |
        |  $3$ | $5$ | $4$ | $\color{red}{2}$ |   $26$  |   $7$  |   $45$  |    $16$    |
        |  $4$ | $3$ | $8$ | $\color{red}{1}$ |   $37$  |  $10$  |   $64$  |    $-4$    |
        |  $5$ | $5$ | $2$ | $\color{red}{5}$ |  $211$  |  $57$  |  $365$  |    $16$    |
        |  $6$ | $5$ | $8$ |        $1$       |  $248$  |  $67$  |  $429$  |    $-8$    |
        |  $7$ | $3$ | $4$ |        $2$       |  $707$  |  $191$ |  $1223$ |     $8$    |
        |  $8$ | $5$ | $4$ |        $2$       |  $1662$ |  $449$ |  $2875$ |    $-16$   |
        |  $9$ | $3$ | $8$ |        $1$       |  $2369$ |  $640$ |  $4098$ |     $4$    |
        | $10$ | $5$ | $2$ |        $5$       | $13507$ | $3649$ | $23365$ |    $-16$   |
        | $11$ | $5$ | $8$ |        $1$       | $15876$ | $4289$ | $27463$ |     $8$    |
    
        Độ dài chu kỳ $\ell=5$ là số lẻ. Nghiệm nguyên dương nhỏ nhất của phương trình $x^2-41y^2=-4$ là $(G_4,B_4)=(64,10)$, nghiệm nguyên dương nhỏ nhất của phương trình $x^2-41y^2=4$ là $(G_9,B_9)=(4098,640)$. Giữa chúng có mối quan hệ sau:
    
        $$
        \dfrac{4098+640\sqrt{41}}{2} = \left(\dfrac{64+10\sqrt{41}}{2}\right)^2.
        $$
    
        Tất nhiên, vì $D\equiv 1\pmod 8$, theo kết luận ở trên, lúc này nghiệm nguyên dương nhỏ nhất của phương trình $x^2-41y^2=\pm 4$ chắc chắn đều là số chẵn, và luôn bằng $2$ lần nghiệm nguyên dương nhỏ nhất của phương trình $x^2-41y^2=\pm 1$, nên cũng có thể suy ra trực tiếp từ ví dụ trước.
    3.  Giải phương trình $x^2-13y^2=\pm 4$.
    
        Chạy thuật toán PQa cho $(P_0,Q_0,D)=(1,2,13)$ cho kết quả như sau: (phần tô đỏ là chu kỳ đầu tiên)
    
        | $k$ | $P$ | $Q$ |        $a$       |  $A$ |  $B$ |  $G$  | $G^2-DB^2$ |
        | :-: | :-: | :-: | :--------------: | :--: | :--: | :---: | :--------: |
        | $0$ | $1$ | $2$ |        $2$       |  $2$ |  $1$ |  $3$  |    $-4$    |
        | $1$ | $3$ | $2$ | $\color{red}{3}$ |  $7$ |  $3$ |  $11$ |     $4$    |
        | $2$ | $3$ | $2$ |        $3$       | $23$ | $10$ |  $36$ |    $-4$    |
        | $3$ | $3$ | $2$ |        $3$       | $74$ | $33$ | $119$ |     $4$    |
    
        Độ dài chu kỳ $\ell=1$ là số lẻ. Nghiệm nguyên dương nhỏ nhất của phương trình $x^2-13y^2=-4$ là $(G_0,B_0)=(3,1)$, nghiệm nguyên dương nhỏ nhất của phương trình $x^2-13y^2=4$ là $(G_1,B_1)=(11,3)$.
    
        Vì các nghiệm nguyên dương nhỏ nhất của phương trình này đều là số lẻ, nên có thể sử dụng cặp số ở cuối chu kỳ thứ ba $(G_2,B_2)=(36,10)$ để thu được nghiệm nguyên dương nhỏ nhất $(18,5)$ của phương trình Pell (âm) tương ứng $x^2-13y^2=\pm 1$. Nó cũng có thể thu được bằng cách tính trực tiếp:
    
        $$
        \dfrac{36+10\sqrt{13}}{2}=\left(\dfrac{3+\sqrt{13}}{2}\right)^3.
        $$
    
        Hơn nữa, đây là nghiệm của phương trình Pell âm. Nghiệm nguyên dương nhỏ nhất của phương trình Pell tương ứng là $(649,180)$.
    4.  Giải phương trình $x^2-52y^2=\pm 4$.
    
        Vì các nghiệm nguyên dương nhỏ nhất của phương trình $x^2-13y^2=\pm 1$ lần lượt là $(18,5)$ và $(649,180)$, nên các nghiệm nguyên dương nhỏ nhất của phương trình $x^2-52y^2=\pm 4$ lần lượt là $(36,10)$ và $(1298,360)$.

### Trường hợp tổng quát

Cuối cùng, thảo luận về cách giải phương trình Pell tổng quát.

Đối với trường hợp $|N|<\sqrt{D}$ có một cách giải đơn giản. Kết luận ở trên chỉ ra rằng nghiệm $(x,y)$ của phương trình $x^2-Dy^2=N$ chắc chắn thỏa mãn $\dfrac{x}{y}$ bằng một giản phân nào đó của $\sqrt{D}$. Hơn nữa, theo cấu trúc nghiệm đã thảo luận ở trên, mỗi nghiệm cơ bản $(x,y)$ đều thỏa mãn $x+y\sqrt{D}$ nhỏ hơn hoặc bằng nghiệm cơ bản $x_1+y_1\sqrt{D}$ của phương trình Pell tương ứng $x^2-Dy^2=1$. Sử dụng tính đơn điệu của dãy mẫu số $B_k$ trong thuật toán PQa, ta biết rằng các nghiệm cơ bản này của phương trình Pell tổng quát chắc chắn xuất hiện trước khi nghiệm cơ bản của phương trình Pell tương ứng xuất hiện. Do đó, chỉ cần chạy thuật toán PQa cho $(P_0,Q_0,D)=(0,1,D)$ cho đến khi $Q_{\ell'}=1$ và $\ell'$ là số chẵn thì dừng, trong quá trình đó kiểm tra với mỗi $(A_k,B_k)$ xuất hiện xem có tồn tại số nguyên $f$ sao cho

$$
A_k^2-DB_k^2 = (-1)^{k+1}Q_{k+1} = N/f^2
$$

đúng hay không, nếu đúng, thì ghi nhận $(fA_{k},fB_{k})$ là một nghiệm nguyên dương nhỏ nhất. Toàn bộ các $(fA_k,fB_k)$ được ghi nhận trong quá trình này chính là tất cả các nghiệm nguyên dương nhỏ nhất của phương trình $x^2-Dy^2=N$. Sử dụng $(A_{\ell'-1},B_{\ell'-1})$, tức là nghiệm cơ bản của phương trình Pell tương ứng, dựa vào các nghiệm nguyên dương nhỏ nhất vừa tìm được này, ta có thể sinh ra mọi nghiệm của phương trình Pell tổng quát. Lưu ý rằng, tùy thuộc vào độ dài chu kỳ $\ell$ là chẵn hay lẻ, $\ell'$ ở trên có thể là $\ell$ hoặc $2\ell$.

Đối với trường hợp $N$ tổng quát hơn, phương pháp trên không còn áp dụng được nữa. Trước hết, duyệt qua tất cả các ước chính phương $f^2$ của $N$, đặt $m=N/f^2$, và duyệt tất cả các nghiệm $z$ của phương trình đồng dư $z^2\equiv D\pmod{|m|}$ thỏa mãn $-|m|/2<z \le |m|/2$. Sau đó, chạy thuật toán PQa cho $(P_0,Q_0,D)=(z,|m|,D)$ cho đến khi $Q_k=\pm 1$ hoặc đã kết thúc một chu kỳ. Trong trường hợp thứ hai, nghiệm của phương trình liên quan đến cặp $(f,z)$ này không tồn tại. Trong trường hợp thứ nhất, cần kiểm tra tiếp xem $(-1)^kQ_k=N/|N|$ có đúng hay không. Nếu cùng dấu, thì $(fG_{k-1},fB_{k-1})$ chính là nghiệm của phương trình $x^2-Dy^2=N$. Ngược lại, nó là nghiệm của phương trình $x^2-Dy^2=-N$, và khi và chỉ khi nghiệm của phương trình Pell âm tương ứng tồn tại, mới có thể kết hợp nó với nghiệm cơ bản của phương trình Pell âm tương ứng để thu được nghiệm của phương trình $x^2-Dy^2=N$. Sau khi hoàn tất duyệt qua tất cả các cặp $(f,z)$, ta sẽ thu được chính xác một nghiệm trong mỗi lớp tương đương nghiệm của phương trình $x^2-Dy^2=N$, và nghiệm đó là nghiệm cơ bản hoặc nghiệm nguyên dương nhỏ nhất trong lớp tương đương đó. Sử dụng chúng cùng với nghiệm cơ bản của phương trình Pell tương ứng, có thể sinh ra toàn bộ nghiệm nguyên của phương trình này. Thuật toán này được gọi là **thuật toán Lagrange–Matthews–Mollin**.

Tính đúng đắn của thuật toán này được đảm bảo bởi định lý sau:

???+ note "Định lý"
    Giả sử phương trình $x^2-Dy^2=N$ có nghiệm nguyên $(x,y)$ với $x\ge 0, y>0,\gcd(x,y)=1$. Đặt $Q_0=|N|$, khi đó $\gcd(Q_0,y)=1$. Giả sử $P_0$ là nghiệm của phương trình đồng dư $x\equiv -P_0y\pmod{Q_0}$ với $-Q_0/2<P_0\le Q_0/2$, và giả sử số nguyên $X$ sao cho $x=Q_0X-P_0y$. Khi đó, $P_0^2\equiv D\pmod{Q_0}$, $\dfrac{X}{y}$ là một giản phân $\dfrac{A_{k-1}}{B_{k-1}}$ của $\omega=\dfrac{P_0+\sqrt{D}}{Q_0}$, và $Q_k=(-1)^k\dfrac{N}{|N|}$.

??? note "Chứng minh"
    Sử dụng $x\equiv -P_0y\pmod{Q_0}$ và $x^2-Dy^2=N\equiv 0\pmod{Q_0}$, hiển nhiên có $P_0^2\equiv D\pmod{Q_0}$. Do đó,
    
    $$
    P_0x+Dy\equiv -P_0^2y+Dy = (D-P_0^2)y\equiv 0\pmod{Q_0}.
    $$
    
    Từ đó, có thể xét ma trận hệ số nguyên
    
    $$
    \begin{pmatrix}P & R \\ Q & S\end{pmatrix}
    =
    \begin{pmatrix}X & \dfrac{P_0x+Dy}{Q_0} \\ y & x\end{pmatrix}.
    $$
    
    Định thức của nó là
    
    $$
    PS-QR = \dfrac{x(x+P_0y)-y(P_0x+Dy)}{Q_0} = \dfrac{x^2-Dy^2}{Q_0} = \pm 1.
    $$
    
    Hơn nữa, đặt $\zeta =\sqrt{D} > 1$, ta có
    
    $$
    \dfrac{P\zeta+R}{Q\zeta+S} = \dfrac{(x+P_0y)\sqrt{D}+(P_0x+Dy)}{(x+y\sqrt{D})Q_0} = \dfrac{P_0+\sqrt{D}}{Q_0} = \omega.
    $$
    
    Dưới đây cần chứng minh $\dfrac{P}{Q}$ là một giản phân của $\omega$. Giả sử $\dfrac{P}{Q}$ có [khai triển liên phân số](./continued-fraction.md#lien-phan-so-don-gian)
    
    $$
    \dfrac{P}{Q} = [a_0,a_1,\cdots,a_k]
    $$
    
    với $PS-QR = (-1)^{k-1}$. Nếu đặt $\dfrac{p_k}{q_k}$ là giản phân thứ $k$ của nó, thì $(p_k,q_k)=(P,Q)$, và theo [công thức hiệu của giản phân](./continued-fraction.md#danh-gia-sai-so), ta có $p_kq_{k-1}-q_kp_{k-1}=(-1)^{k-1}$. Điều này cho thấy
    
    $$
    p_k(S-q_{k-1}) = q_k(R-p_{k-1}).
    $$
    
    Xét các trường hợp:
    
    -   Nếu $S=0$, thì dễ dàng kiểm chứng $Q=R=1$, do đó $\omega=P+\zeta^{-1}=[P,\zeta]$, suy ra $\dfrac{P}{Q}=P$ là giản phân thứ $0$ của $\omega$;
    -   Nếu $Q=S>0$, thì $Q=S=1$ và $P-R=\pm 1$. Lúc này,
        -   Nếu $P=R+1$, thì $\omega=R+\dfrac{1}{1+\zeta^{-1}}=[R,1,\zeta]$, suy ra $\dfrac{P}{Q}=\dfrac{R+1}{1}=[R,1]$ là giản phân thứ $1$ của $\omega$;
        -   Nếu $P=R-1$, thì $\omega=R-1+\dfrac{1}{1+\zeta}=[R-1,\zeta-1]$, suy ra $\dfrac{P}{Q}=R-1$ là giản phân thứ $0$ của $\omega$;
    -   Nếu $Q\neq S>0$, thì do $Q=q_k\mid(S-q_{k-1})$, luôn tồn tại số nguyên $\kappa$ sao cho $S=\kappa q_k+q_{k-1}$ và $R=\kappa p_k+p_{k-1}$. Vì $q_k\ge q_{k-1}$ và $S>0$, nên $\kappa\ge 0$. Do đó, $\omega=\dfrac{(\kappa+\zeta)p_k+p_{k-1}}{(\kappa+\zeta)q_k+q_{k-1}}=[a_0,a_1,\cdots,a_k,\kappa+\zeta]$, suy ra $\dfrac{P}{Q}$ là giản phân thứ $k$ của nó.
    
    Tóm lại, luôn có $\dfrac{X}{y}$ là giản phân của $\omega=\dfrac{P_0+\sqrt{D}}{Q_0}$, và ký hiệu theo ký hiệu trong thuật toán PQa là $\dfrac{A_{k-1}}{B_{k-1}}$. Vì $A_{k-1}^2-DB_{k-1}^2=(-1)^kQ_0Q_k$, nên $Q_k=(-1)^k\dfrac{N}{|N|}$.

Định lý này đảm bảo rằng mọi nghiệm dương của phương trình đều tồn tại trong các giản phân của số vô tỷ bậc hai tương ứng. Vì khi dùng thuật toán PQa để tính giản phân, chỉ cần đi vào chu kỳ thì chắc chắn đảm bảo được giản phân luôn dương. Do đó, chỉ cần duyệt tất cả các số vô tỷ bậc hai được phép bởi điều kiện của định lý, tính các giản phân của nó cho đến hết một chu kỳ, là có thể tìm được một nghiệm. Vì hai nghiệm xuất hiện trong giản phân của cùng một số vô tỷ bậc hai chắc chắn tương đương nhau, nên chỉ cần thu được nghiệm đầu tiên thỏa mãn $(-1)^kQ_k=N/|N|$, là có thể dừng việc tính toán tiếp theo sau đó. Khác với tất cả các thuật toán trước đó, ở đây giá trị $k$ thỏa mãn điều kiện có thể xuất hiện khi chưa đi vào chu kỳ.

??? example "Ví dụ"
    1.  Giải phương trình $x^2-157y^2=12$.
    
        Vì $12^2<157$, nên chạy thuật toán PQa cho $(P_0,Q_0,D)=(0,1,157)$ cho kết quả như sau: (phần tô đỏ là chu kỳ đầu tiên)
    
        |  $k$ |  $P$ |  $Q$ |        $a$        |         $A$        |        $B$       |         $G$        | $G^2-DB^2$ |
        | :--: | :--: | :--: | :---------------: | :----------------: | :--------------: | :----------------: | :--------: |
        |  $0$ |  $0$ |  $1$ |        $12$       |        $12$        |        $1$       |        $12$        |    $-13$   |
        |  $1$ | $12$ | $13$ |   $\color{red}1$  |        $13$        |        $1$       |        $13$        |    $12$    |
        |  $2$ |  $1$ | $12$ |   $\color{red}1$  |        $25$        |        $2$       |        $25$        |    $-3$    |
        |  $3$ | $11$ |  $3$ |   $\color{red}7$  |        $188$       |       $15$       |        $188$       |    $19$    |
        |  $4$ | $10$ | $19$ |   $\color{red}1$  |        $213$       |       $17$       |        $213$       |    $-4$    |
        |  $5$ |  $9$ |  $4$ |   $\color{red}5$  |       $1253$       |       $100$      |       $1253$       |     $9$    |
        |  $6$ | $11$ |  $9$ |   $\color{red}2$  |       $2719$       |       $217$      |       $2719$       |    $-12$   |
        |  $7$ |  $7$ | $12$ |   $\color{red}1$  |       $3972$       |       $317$      |       $3972$       |    $11$    |
        |  $8$ |  $5$ | $11$ |   $\color{red}1$  |       $6691$       |       $534$      |       $6691$       |    $-11$   |
        |  $9$ |  $6$ | $11$ |   $\color{red}1$  |       $10663$      |       $851$      |       $10663$      |    $12$    |
        | $10$ |  $5$ | $12$ |   $\color{red}1$  |       $17354$      |      $1385$      |       $17354$      |    $-9$    |
        | $11$ |  $7$ |  $9$ |   $\color{red}2$  |       $45371$      |      $3621$      |       $45371$      |     $4$    |
        | $12$ | $11$ |  $4$ |   $\color{red}5$  |      $244209$      |      $19490$     |      $244209$      |    $-19$   |
        | $13$ |  $9$ | $19$ |   $\color{red}1$  |      $289580$      |      $23111$     |      $289580$      |     $3$    |
        | $14$ | $10$ |  $3$ |   $\color{red}7$  |      $2271269$     |     $181267$     |      $2271269$     |    $-12$   |
        | $15$ | $11$ | $12$ |   $\color{red}1$  |      $2560849$     |     $204378$     |      $2560849$     |    $13$    |
        | $16$ |  $1$ | $13$ |   $\color{red}1$  |      $4832118$     |     $385645$     |      $4832118$     |    $-1$    |
        | $17$ | $12$ |  $1$ | $\color{red}{24}$ |     $118531681$    |     $9459858$    |     $118531681$    |    $13$    |
        | $18$ | $12$ | $13$ |        $1$        |     $123363799$    |     $9845503$    |     $123363799$    |    $-12$   |
        | $19$ |  $1$ | $12$ |        $1$        |     $241895480$    |    $19305361$    |     $241895480$    |     $3$    |
        | $20$ | $11$ |  $3$ |        $7$        |    $1816632159$    |    $144983030$   |    $1816632159$    |    $-19$   |
        | $21$ | $10$ | $19$ |        $1$        |    $2058527639$    |    $164288391$   |    $2058527639$    |     $4$    |
        | $22$ |  $9$ |  $4$ |        $5$        |    $12109270354$   |    $966424985$   |    $12109270354$   |    $-9$    |
        | $23$ | $11$ |  $9$ |        $2$        |    $26277068347$   |   $2097138361$   |    $26277068347$   |    $12$    |
        | $24$ |  $7$ | $12$ |        $1$        |    $38386338701$   |   $3063563346$   |    $38386338701$   |    $-11$   |
        | $25$ |  $5$ | $11$ |        $1$        |    $64663407048$   |   $5160701707$   |    $64663407048$   |    $11$    |
        | $26$ |  $6$ | $11$ |        $1$        |   $103049745749$   |   $8224265053$   |   $103049745749$   |    $-12$   |
        | $27$ |  $5$ | $12$ |        $1$        |   $167713152797$   |   $13384966760$  |   $167713152797$   |     $9$    |
        | $28$ |  $7$ |  $9$ |        $2$        |   $438476051343$   |   $34994198573$  |   $438476051343$   |    $-4$    |
        | $29$ | $11$ |  $4$ |        $5$        |   $2360093409512$  |  $188355959625$  |   $2360093409512$  |    $19$    |
        | $30$ |  $9$ | $19$ |        $1$        |   $2798569460855$  |  $223350158198$  |   $2798569460855$  |    $-3$    |
        | $31$ | $10$ |  $3$ |        $7$        |  $21950079635497$  |  $1751807067011$ |  $21950079635497$  |    $12$    |
        | $32$ | $11$ | $12$ |        $1$        |  $24748649096352$  |  $1975157225209$ |  $24748649096352$  |    $-13$   |
        | $33$ |  $1$ | $13$ |        $1$        |  $46698728731849$  |  $3726964292220$ |  $46698728731849$  |     $1$    |
        | $34$ | $12$ |  $1$ |        $24$       | $1145518138660728$ | $91422300238489$ | $1145518138660728$ |    $-13$   |
        | $35$ | $12$ | $13$ |        $1$        | $1192216867392577$ | $95149264530709$ | $1192216867392577$ |    $12$    |
    
        Độ dài chu kỳ $\ell=17$ là số lẻ, nên cần xét các trường hợp trong hai chu kỳ mà $G_k^2-157B_k^2$ sai khác $12$ một ước chính phương, tức là các trường hợp $k=1,9,13,19,23,31$. Các nghiệm tương ứng của chúng chính là $(fG,fB)$ trong bảng dưới đây:
    
        |  $k$ | $f$ |      $fG_k$      |      $fB_k$     |    $x$    |   $y$   |
        | :--: | :-: | :--------------: | :-------------: | :-------: | :-----: |
        |  $1$ | $1$ |       $13$       |       $1$       |    $13$   |   $1$   |
        |  $9$ | $1$ |      $10663$     |      $851$      |  $10663$  |  $851$  |
        | $13$ | $2$ |     $579160$     |     $46222$     |  $579160$ | $46222$ |
        | $19$ | $2$ |    $483790960$   |    $38610722$   | $-579160$ | $46222$ |
        | $23$ | $1$ |   $26277068347$  |   $2097138361$  |  $-10663$ |  $851$  |
        | $31$ | $1$ | $21950079635497$ | $1751807067011$ |   $-13$   |   $1$   |
    
        Toàn bộ $(fG,fB)$ chính là các nghiệm nguyên dương nhỏ nhất trong mọi lớp tương đương của tập nghiệm phương trình $x^2-157y^2=12$. Để thu được toàn bộ nghiệm thông qua các nghiệm này, có thể sử dụng nghiệm cơ bản $(46698728731849,3726964292220)$ của phương trình Pell tương ứng. Chẳng hạn, có thể chuyển đổi chúng thành nghiệm cơ bản $(x,y)$ trong lớp tương đương đó, các nghiệm tương ứng cũng được liệt kê cùng trong bảng trên.
    2.  Giải phương trình $x^2-157y^2=12$.
    
        Lần này sử dụng thuật toán Lagrange–Matthews–Mollin để giải. Trước hết, duyệt các ước chính phương của $N=12$:
    
        -   Khi $f^2=1^2$, có $m=12$, phương trình đồng dư $z^2\equiv 157\pmod{12}$ có các nghiệm $z=\pm 1,\pm 5$;
        -   Khi $f^2=2^2$, có $m=3$, phương trình đồng dư $z^2\equiv 157\pmod{3}$ có các nghiệm $z=\pm 1$.
    
        Chạy thuật toán PQa với tham số khởi tạo $(P_0,Q_0,D)=(z,|m|,D)$ cho mọi tổ hợp $(f,z)$ có thể, và tìm vị trí đầu tiên có $(-1)^kQ_k=1$, cặp $(fG_{k-1},fB_{k-1})$ tương ứng chính là một nghiệm. Kết quả được thể hiện trong bảng dưới đây:
    
        | $f$ |  $z$ |  $m$ |  $k$ |    $fG_{k-1}$    |    $fB_{k-1}$   |
        | :-: | :--: | :--: | :--: | :--------------: | :-------------: |
        | $1$ |  $1$ | $12$ | $32$ | $21950079635497$ | $1751807067011$ |
        | $1$ | $-1$ | $12$ |  $2$ |       $13$       |       $1$       |
        | $1$ |  $5$ | $12$ | $24$ |   $26277068347$  |   $2097138361$  |
        | $1$ | $-5$ | $12$ | $10$ |      $10663$     |      $851$      |
        | $2$ |  $1$ |  $3$ | $20$ |    $483790960$   |    $38610722$   |
        | $2$ | $-1$ |  $3$ | $14$ |     $579160$     |     $46222$     |
    
        Đây chính là các nghiệm nguyên dương nhỏ nhất trong mọi lớp tương đương đã liệt kê ở trên, có thể sử dụng nghiệm cơ bản của phương trình Pell để chuyển đổi chúng thành nghiệm cơ bản.
    3.  Giải phương trình $x^2-79y^2=\pm 101$.
    
        Vẫn sử dụng thuật toán Lagrange–Matthews–Mollin để giải. Vì $N=101$ là số nguyên tố nên chắc chắn có $f=1$. Lúc này, $m=101$, phương trình đồng dư tương ứng $z^2\equiv 79\pmod{101}$ có các nghiệm $z=\pm 33$.
    
        Chạy thuật toán PQa cho $(P_0,Q_0,D)=(33,101,79)$ cho kết quả như sau: (phần tô đỏ là chu kỳ đầu tiên)
    
        | $k$ |  $P$  |  $Q$  |       $a$      |  $A$  |   $B$  |   $G$   | $G^2-DB^2$ |
        | :-: | :---: | :---: | :------------: | :---: | :----: | :-----: | :--------: |
        | $0$ |  $33$ | $101$ |       $0$      |  $0$  |   $1$  |  $-33$  |   $1010$   |
        | $1$ | $-33$ | $-10$ |       $2$      |  $1$  |   $2$  |   $35$  |    $909$   |
        | $2$ |  $13$ |  $9$  |       $2$      |  $2$  |   $5$  |   $37$  |   $-606$   |
        | $3$ |  $5$  |  $6$  | $\color{red}2$ |  $5$  |  $12$  |  $109$  |    $505$   |
        | $4$ |  $7$  |  $5$  | $\color{red}3$ |  $17$ |  $41$  |  $364$  |   $-303$   |
        | $5$ |  $8$  |  $3$  | $\color{red}5$ |  $90$ |  $217$ |  $1929$ |   $1010$   |
        | $6$ |  $7$  |  $10$ | $\color{red}1$ | $107$ |  $258$ |  $2293$ |   $-707$   |
        | $7$ |  $3$  |  $7$  | $\color{red}1$ | $197$ |  $475$ |  $4222$ |    $909$   |
        | $8$ |  $4$  |  $9$  | $\color{red}1$ | $304$ |  $733$ |  $6515$ |   $-606$   |
        | $9$ |  $5$  |  $6$  |       $2$      | $805$ | $1941$ | $17252$ |    $505$   |
    
        Độ dài chu kỳ $\ell=6$ là số chẵn. Cho đến khi kết thúc một chu kỳ, vẫn không tồn tại $Q_k=\pm 1$, do đó, trường hợp này vô nghiệm. Tương ứng, khi chạy thuật toán PQa cho $(P_0,Q_0,D)=(-33,101,79)$ cũng có thể quan sát thấy tình huống tương tự. Vì vậy, phương trình này vô nghiệm.

## Bài tập

-   [LOJ 6687.「Project Euler 66」解方程](https://loj.ac/p/6687)
-   [SPOJ EQU2 - Yet Another Equation](https://www.spoj.com/problems/EQU2/)
-   [SPOJ PELL2 - Pell (Mid pelling)](https://www.spoj.com/problems/PELL2/)
-   [UVa 12909. Numeric Center](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=862&page=show_problem&problem=4774)
-   [UVa 10241. Semi-triangular and also Square](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=14&page=show_problem&problem=1182)

## Tài liệu tham khảo và chú thích

-   [Pell's equation - Wikipedia](https://en.wikipedia.org/wiki/Pell%27s_equation)
-   [John P. Robertson - Solving the generalized Pell equation $x^2-Dy^2=N$](https://citeseerx.ist.psu.edu/document?repid=rep1&type=pdf&doi=5ac34a344ee346855184ff949eeaed18685b155c)
-   [Keith Matthews - The Diophantine Equation $x^2-Dy^2=N$,$D>0$](http://www.numbertheory.org/PDFS/patz5.pdf)
-   [Existence of Solution to Pell’s Equation - Suryateja Gavva's Blog](https://surya-teja.com/2011/01/11/existence-of-solution-to-pells-equation/)
-   [Calculating the simple continued fraction of a quadratic irrational - Number Theory Web](http://www.numbertheory.org/php/surd.html) (thuật toán PQa)
-   [Solving the diophantine equation x2–Dy2 = N, D > 0 and not a perfect square, N ≠ 0 - Number Theory Web](http://www.numbertheory.org/php/patz.html) (thuật toán Lagrange–Matthews–Mollin)

[^not-square]: Khi $D$ là số chính phương, phân tích thành nhân tử trực tiếp ta thấy $(x+y\sqrt{D})(x-y\sqrt{D})=N$, do đó mọi nghiệm có thể tìm được bằng cách duyệt qua các ước của $N$. Đặc biệt, khi $N=1$, phương trình chỉ có nghiệm $(\pm 1,0)$; khi $N=-1$ và $D\neq 1$, phương trình vô nghiệm.

[^neg-pell]: Một số tài liệu tiếng Trung cũng gọi nó là phương trình Pell loại hai.

[^half-int]: Tức là số hữu tỷ có dạng $n+\dfrac12$ với $n\in\mathbf Z$.

[^fundamental-solution]: Lưu ý rằng định nghĩa nghiệm cơ bản trong phương trình Pell không hoàn toàn giống với định nghĩa đơn vị cơ bản trong vành số nguyên bậc hai thực. Thứ nhất, trong một số vành số nguyên bậc hai thực, đơn vị cơ bản $x+y\sqrt{D}$ có $x,y$ là số bán nguyên, do đó không phải là nghiệm của phương trình Pell. Thứ hai, cùng một vành số nguyên bậc hai thực có bốn đơn vị cơ bản, nhưng nghiệm cơ bản chỉ có một, vì nghiệm cơ bản yêu cầu $x,y$ đều là số dương.

[^solubility-neg-pell]: Một phương pháp và công cụ phán đoán tương đối thực dụng có thể xem tại [đây](http://www.numbertheory.org/php/hardy_williams.html) và các tài liệu tham khảo của nó. Danh sách các số nguyên dương $D$ làm cho phương trình $x^2-Dy^2=-1$ có nghiệm là [OEIS A031396](https://oeis.org/A031396).
