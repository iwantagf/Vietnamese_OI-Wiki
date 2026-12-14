Bài viết này giới thiệu các phép toán cơ bản giữa các vectơ.

Trước khi vào nội dung chính, cần lưu ý về vấn đề dịch thuật ngữ. Do nguyên nhân lịch sử, trong toán học và vật lý tồn tại nhiều cách dịch khác nhau cho hai thuật ngữ «inner product» và «outer product».

Trong vật lý, chúng thường được dịch là «tích vô hướng» (标积) và «tích hữu hướng» (矢积), biểu thị kết quả của phép toán là một đại lượng vô hướng hay một vectơ. Sách giáo khoa toán trung học phổ thông cũng sử dụng cách dịch theo nghĩa này với tên gọi «tích số lượng» (数量积) và «tích vectơ» (向量积).

Trong toán học, người ta cũng thường dịch trực tiếp hai danh từ này là «tích trong» (内积) và «tích ngoài» (外积). Ngoài ra, «tích chấm» (点乘) và «tích chéo» (叉乘) là những tên gọi thông tục dựa trên ký hiệu của phép toán, và các cách gọi này cũng rất phổ biến.

Trong phép «nhân chấm», dấu chấm của phép toán thường được lược bỏ; trong đại số tuyến tính, phép toán này thậm chí còn được xem trực tiếp như phép nhân ma trận mà không viết dấu chấm.

## Tích trong

Khái niệm tích trong **áp dụng được cho vectơ ở mọi số chiều**.

### Định nghĩa

Tích trong có nhiều cách định nghĩa khác nhau nhưng tương đương nhau, dưới đây giới thiệu một số cách định nghĩa đó.

#### Định nghĩa hình học

Trong không gian Euclid $n$ chiều $\mathbf{R}^n$, cho hai vectơ $\boldsymbol{a}, \boldsymbol{b}$ có góc giữa chúng là $\theta$, khi đó:

$$
\boldsymbol{a} \cdot \boldsymbol{b} = |\boldsymbol{a}| |\boldsymbol{b}| \cos \theta
$$

là **tích trong** của hai vectơ này, còn gọi là **tích chấm** hoặc **tích vô hướng**. Trong đó, $|\boldsymbol{b}|\cos \theta$ được gọi là hình chiếu của $\boldsymbol{b}$ lên phương của $\boldsymbol{a}$. Ý nghĩa hình học của tích trong là: tích trong $\boldsymbol{a} \cdot \boldsymbol{b}$ bằng độ dài của $\boldsymbol{a}$ nhân với hình chiếu của $\boldsymbol{b}$ lên phương của $\boldsymbol{a}$.

#### Định nghĩa đại số

Trong không gian Euclid $n$ chiều $\mathbf{R}^n$, cho hai vectơ $\boldsymbol{a} = (a_1, a_2, \dots, a_n), \boldsymbol{b} = (b_1, b_2, \dots, b_n)$, khi đó:

$$
\boldsymbol{a} \cdot \boldsymbol{b} = \sum_{i = 1}^{n} a_i b_i
$$

là **tích trong** của hai vectơ này, còn gọi là **tích chấm** hoặc **tích vô hướng**. Định nghĩa hình học và định nghĩa đại số của tích trong là tương đương nhau trong không gian Euclid, trong đó định nghĩa đại số thuận tiện hơn khi sử dụng.

Nếu không gây nhầm lẫn, có thể lược bỏ dấu chấm của tích trong. Nếu ở góc trên bên phải của vectơ có chỉ số trên $2$, điều đó biểu thị cách viết tắt cho tích trong của vectơ với chính nó, tức là **bình phương độ dài của vectơ** (lược bỏ ký hiệu độ dài). Chỉ số trên $2$ này không được hiểu là bình phương của một vectơ, bởi vì kết quả của tích trong hai vectơ là một đại lượng vô hướng, không tồn tại tích trong của số lượng vectơ nào khác ngoài $2$. Tương tự, bình phương của bình phương độ dài vectơ không được viết tắt là chỉ số trên $4$, mà phải coi kết quả có chỉ số trên $2$ như một chỉnh thể, cứ thế suy rộng ra.

### Tính chất

Có thể thấy kết quả thu được của tích trong là một đại lượng vô hướng, và điểm đặc biệt của nó là phép toán song tuyến tính đối với từng vectơ. Cụ thể, tích trong thỏa mãn:

$$
\begin{aligned}
(\boldsymbol{a} + \boldsymbol{b}) \cdot \boldsymbol{c} &= \boldsymbol{a} \cdot \boldsymbol{c} + \boldsymbol{b} \cdot \boldsymbol{c} \\
\boldsymbol{a} \cdot (\boldsymbol{b} + \boldsymbol{c}) &= \boldsymbol{a} \cdot \boldsymbol{b} + \boldsymbol{a} \cdot \boldsymbol{c} \\
(\lambda \boldsymbol{a}) \cdot \boldsymbol{b} &= \lambda (\boldsymbol{a} \cdot \boldsymbol{b}) \\
\boldsymbol{a} \cdot (\lambda \boldsymbol{b}) &= \lambda (\boldsymbol{a} \cdot \boldsymbol{b})
\end{aligned}
$$

Tích trong còn thỏa mãn tính chất giao hoán, tức là:

$$
\boldsymbol{a} \cdot \boldsymbol{b} = \boldsymbol{b} \cdot \boldsymbol{a}
$$

### Ứng dụng

Dưới đây giới thiệu một số ứng dụng thường gặp của phép toán tích trong.

1.  Kiểm tra hai vectơ vuông góc:

    $$
    \boldsymbol{a} \perp \boldsymbol{b} \iff \boldsymbol{a} \cdot \boldsymbol{b} = 0
    $$

    Tức là tích trong của hai vectơ vuông góc với nhau bằng $0$; tích trong của một vectơ bất kỳ với vectơ không bằng $0$. Nếu dùng điều kiện tích trong bằng không làm định nghĩa cho tính vuông góc, có thể suy ra vectơ không vuông góc với mọi vectơ.

2.  Kiểm tra hai vectơ cùng phương:

    $$
    \exists\lambda \in \mathbf{R} (\boldsymbol{a} = \lambda \boldsymbol{b}) \iff |\boldsymbol{a} \cdot \boldsymbol{b}| = |\boldsymbol{a}| |\boldsymbol{b}|
    $$

3.  Tính độ dài (mô-đun) của vectơ:

    $$
    |\boldsymbol a| = \sqrt{\boldsymbol{a} \cdot \boldsymbol{a}}
    $$

4.  Tính góc giữa hai vectơ:

    $$
    \theta = \arccos \frac{\boldsymbol{a} \cdot \boldsymbol{b}}{|\boldsymbol a| |\boldsymbol b|}
    $$

## Định thức cấp 2 và cấp 3

Định thức cấp 2 và cấp 3 có thể được định nghĩa riêng như những trường hợp tương đối đơn giản của định thức. Trong phần cuối cùng của giải tích là lý thuyết trường, công thức Green sử dụng định thức cấp 2, công thức Gauss sử dụng phép nhân chấm, còn công thức Stokes sử dụng định thức cấp 3.

Định thức cấp 2 có thể xem như hàm bốn biến, được định nghĩa là:

$$
\begin{vmatrix}
    a & b \\
    c & d
\end{vmatrix}=ad-bc
$$

Định thức cấp 3 có thể xem như hàm chín biến, được định nghĩa là:

$$
\begin{vmatrix}
    a & b & c \\
    d & e & f \\
    g & h & i
\end{vmatrix}=aei+dhc+gbf-ahf-dbi-gec
$$

Một cách ghi nhớ đặc biệt là sử dụng «quy tắc đường chéo»; quy tắc đường chéo chỉ áp dụng được cho định thức cấp 2 và cấp 3.

Đặc biệt lưu ý: định thức cấp 4 sau khi khai triển có tổng cộng 24 số hạng, hơn nữa dấu của số hạng trên đường chéo phụ là dấu dương. Nếu cố áp dụng «quy tắc đường chéo» của định thức cấp 3 thì không những số lượng số hạng không đủ mà dấu của số hạng trên đường chéo phụ cũng không đúng. Vì vậy, «quy tắc đường chéo» của định thức cấp 3 không áp dụng được cho định thức bậc cao hơn, và định thức bậc cao hơn cũng không thích hợp để tính bằng phương pháp khai triển trực tiếp.

## Tích ngoài

Tích ngoài là **phép toán đặc trưng của vectơ ba chiều**.

Trong vật lý, vectơ ba chiều mặc định là vectơ gắn với vị trí không gian và đều được ký hiệu bằng chữ in đậm. Tuy nhiên, vectơ bốn chiều liên quan đến thuyết tương đối trong vật lý không dùng chữ in đậm mà sử dụng ký hiệu và chỉ số đặc biệt.

Trong đại số tuyến tính, tất cả các vectơ đều được viết bằng chữ in đậm; vì viết như vậy khá bất tiện và trong đại số tuyến tính phần lớn là phép toán giữa vectơ và ma trận nên khó gây nhầm lẫn, khi viết tay có thể lược bỏ ký hiệu vectơ.

### Định nghĩa

Tích ngoài có nhiều cách định nghĩa khác nhau nhưng tương đương nhau, dưới đây giới thiệu một số cách định nghĩa đó.

#### Định nghĩa hình học

Trong không gian Euclid ba chiều $\mathbf{R}^3$, định nghĩa tích ngoài của hai vectơ $\boldsymbol{a}, \boldsymbol{b}$ là một vectơ, ký hiệu là $\boldsymbol{a} \times \boldsymbol{b}$, với độ dài và hướng được xác định như sau:

1.  $|\boldsymbol{a} \times \boldsymbol{b}| = |\boldsymbol{a}| |\boldsymbol{b}| \sin \langle \boldsymbol{a}, \boldsymbol{b} \rangle$;
2.  $\boldsymbol{a} \times \boldsymbol{b}$ vuông góc với cả $\boldsymbol{a}$ và $\boldsymbol{b}$, đồng thời hướng của $\boldsymbol{a}, \boldsymbol{b}, \boldsymbol{a} \times \boldsymbol{b}$ tuân theo quy tắc bàn tay phải.

Để ý đến độ dài của tích ngoài, liên hệ với công thức tính diện tích tam giác $S=\frac{1}{2}ab\sin C$, có thể thấy ý nghĩa hình học của tích ngoài là: **$|\boldsymbol{a} \times \boldsymbol{b}|$ là diện tích hình bình hành nhận $\boldsymbol{a}, \boldsymbol{b}$ làm hai cạnh kề**.

#### Định nghĩa đại số

Trong không gian Euclid ba chiều $\mathbf{R}^3$, định nghĩa tích ngoài của hai vectơ $\boldsymbol{a} = (x_1, y_1, z_1), \boldsymbol{b} = (x_2, y_2, z_2)$ là một vectơ $\boldsymbol{c}$, ký hiệu $\boldsymbol{c} = \boldsymbol{a} \times \boldsymbol{b}$, kết quả của nó có thể biểu diễn bằng định thức cấp 3:

$$
\begin{vmatrix}
    \boldsymbol{i} & \boldsymbol{j} & \boldsymbol{k} \\
    x_1 & y_1 & z_1  \\
    x_2 & y_2 & z_2
\end{vmatrix}
$$

Trong đó $\boldsymbol{i}, \boldsymbol{j}, \boldsymbol{k}$ biểu thị các vectơ đơn vị hướng theo các trục tọa độ $x, y, z$ và được đặt ở vị trí tọa độ tương ứng. Khai triển ta được:

$$
\begin{aligned}
\boldsymbol{c} &= \boldsymbol{a} \times \boldsymbol{b} \\
&= (y_1z_2 - y_2z_1)\boldsymbol{i} + (z_1x_2 - z_2x_1)\boldsymbol{j} + (x_1y_2 - x_2y_1)\boldsymbol{k} \\
&= (y_1z_2 - y_2z_1, z_1x_2 - z_2x_1, x_1y_2 - x_2y_1)
\end{aligned}
$$

### Tính chất

1.  Tích ngoài là phép toán song tuyến tính theo từng vectơ. Cụ thể, tích ngoài thỏa mãn:

    $$
    \begin{aligned}
    (\boldsymbol{a} + \boldsymbol{b}) \times \boldsymbol{c} &= \boldsymbol{a} \times \boldsymbol{c} + \boldsymbol{b} \times \boldsymbol{c} \\
    \boldsymbol{a} \times (\boldsymbol{b} + \boldsymbol{c}) &= \boldsymbol{a} \times \boldsymbol{b} + \boldsymbol{a} \times \boldsymbol{c} \\
    (\lambda \boldsymbol{a}) \times \boldsymbol{b} &= \lambda (\boldsymbol{a} \times \boldsymbol{b}) \\
    \boldsymbol{a} \times (\lambda \boldsymbol{b}) &= \lambda (\boldsymbol{a} \times \boldsymbol{b})
    \end{aligned}
    $$

    Hai dòng đầu còn có thể gọi là tính chất phân phối, tức là tích ngoài thỏa mãn tính chất phân phối đối với phép cộng vectơ.

2.  Tích ngoài thỏa mãn tính chất phản giao hoán, tức là:

    $$
    \boldsymbol a \times \boldsymbol b=-\boldsymbol b \times \boldsymbol a
    $$

3.  Theo định nghĩa hình học của tích trong và tích ngoài ở trên:

    $$
    \begin{aligned}
    |\boldsymbol a \times \boldsymbol b| &= |\boldsymbol a| |\boldsymbol b| \sin \langle \boldsymbol a, \boldsymbol b \rangle \\
    \boldsymbol a \cdot \boldsymbol b &= |\boldsymbol a| |\boldsymbol b| \cos \theta \\
    &= |\boldsymbol a| |\boldsymbol b| \cos \langle \boldsymbol a, \boldsymbol b\rangle
    \end{aligned}
    $$

    Ta có thể viết được đẳng thức:

    $$
    (\boldsymbol a\times \boldsymbol b) \cdot (\boldsymbol a\times \boldsymbol b) = |\boldsymbol a|^2 |\boldsymbol b|^2-{(\boldsymbol a \cdot \boldsymbol b)}^2
    $$

4.  Tích ngoài thỏa mãn đẳng thức Jacobi:

    $$
    \boldsymbol a \times (\boldsymbol b \times \boldsymbol c) + \boldsymbol b \times (\boldsymbol c \times \boldsymbol a) + \boldsymbol c \times (\boldsymbol a \times \boldsymbol b) = \boldsymbol 0
    $$

### Ứng dụng

Dưới đây giới thiệu một số ứng dụng thường gặp của phép toán tích ngoài.

1.  Kiểm tra hai vectơ có cùng phương hay không:

    $$
    \exists\lambda \in \mathbf{R} (\boldsymbol{a} = \lambda \boldsymbol{b}) \iff \boldsymbol{a} \times \boldsymbol{b} = \boldsymbol{0}
    $$

    Tức là tích ngoài của hai vectơ ba chiều cùng phương bằng $\boldsymbol 0$; tích ngoài của một vectơ ba chiều với chính nó bằng $\boldsymbol 0$; tích ngoài của một vectơ ba chiều với vectơ không bằng $\boldsymbol 0$. Nếu dùng điều kiện tích ngoài bằng không làm định nghĩa cho hai vectơ cùng phương, có thể suy ra vectơ không cùng phương với mọi vectơ.

2.  Tính diện tích hình bình hành dựng trên hai vectơ:

    $$
    S \langle \boldsymbol a, \boldsymbol b \rangle = |\boldsymbol a \times \boldsymbol b|
    $$

#### Trường hợp vectơ hai chiều

Đối với vectơ hai chiều, không thể tính trực tiếp tích ngoài, nhưng vẫn có thể tính diện tích hình bình hành dựng trên hai vectơ đó:

Ký hiệu $\boldsymbol{a} = (m, n), \boldsymbol{b} = (p, q)$. Mở rộng hệ tọa độ Đề-các vuông góc phẳng thành hệ tọa độ Đề-các vuông góc trong không gian sao cho mặt phẳng ban đầu nằm trên mặt phẳng $xOy$ của hệ tọa độ mới; khi đó tọa độ $(m, n)$ và $(p, q)$ ban đầu trở thành $(m, n, 0)$ và $(p, q, 0)$.

Khi ấy, tích ngoài của hai vectơ là $(0, 0, mq - np)$, do đó diện tích hình bình hành là $|mq - np|$, có thể xem là giá trị tuyệt đối của kết quả phép tính định thức cấp 2.

Lúc này, dựa vào quy tắc bàn tay phải và dấu của tọa độ $z$, có thể suy ra chiều của $\boldsymbol b$ so với $\boldsymbol a$: nếu theo chiều ngược kim đồng hồ thì tọa độ $z$ mang giá trị dương, ngược lại là giá trị âm, thường nhớ ngắn gọn là **thuận âm nghịch dương**.

## Tích hỗn tạp

Cũng giống như tích ngoài, tích hỗn tạp của các vectơ là **phép toán đặc trưng của vectơ ba chiều**.

### Định nghĩa

Cho $\boldsymbol a, \boldsymbol b, \boldsymbol c$ là ba vectơ trong không gian ba chiều, khi đó $(\boldsymbol a \times \boldsymbol b) \cdot \boldsymbol c$ được gọi là tích hỗn tạp của ba vectơ $\boldsymbol a, \boldsymbol b, \boldsymbol c$, ký hiệu là $[\boldsymbol a \boldsymbol b \boldsymbol c]$, $(\boldsymbol a, \boldsymbol b, \boldsymbol c)$, $(\boldsymbol a \boldsymbol b \boldsymbol c)$ hoặc $\det(\boldsymbol a, \boldsymbol b, \boldsymbol c)$. Giá trị tuyệt đối $|(\boldsymbol a \times \boldsymbol b) \cdot \boldsymbol c|$ của tích hỗn tạp có ý nghĩa hình học là thể tích của hình hộp nhận $\boldsymbol a, \boldsymbol b, \boldsymbol c$ làm ba cạnh.

Tích hỗn tạp của vectơ có thể biểu diễn bằng định thức cấp 3:

$$
\begin{aligned}
(\boldsymbol a \times \boldsymbol b) \cdot \boldsymbol c &= \det(\boldsymbol a, \boldsymbol b, \boldsymbol c) \\
&= \begin{vmatrix}
    a_x & b_x & c_x \\
    a_y & b_y & c_y \\
    a_z & b_z & c_z
\end{vmatrix} \\
&= a_x b_y c_z + a_y b_z c_x + a_z b_x c_y - a_z b_y c_x -a _y b_x c_z - a_x b_z c_y
\end{aligned}
$$

### Tính chất

1.  Tích hỗn tạp có tính tuyến tính theo từng vectơ trong cả ba vectơ. Cụ thể, ta có:

    $$
    \begin{aligned}
    \det(\lambda\boldsymbol{u} + \mu\boldsymbol{v}, \boldsymbol{b}, \boldsymbol{c}) &= \lambda\det(\boldsymbol{u}, \boldsymbol{b}, \boldsymbol{c}) + \mu\det(\boldsymbol{v}, \boldsymbol{b}, \boldsymbol{c}) \\
    \det(\boldsymbol{a}, \lambda\boldsymbol{u} + \mu\boldsymbol{v}, \boldsymbol{c}) &= \lambda\det(\boldsymbol{a}, \boldsymbol{u}, \boldsymbol{c}) + \mu\det(\boldsymbol{a}, \boldsymbol{v}, \boldsymbol{c}) \\
    \det(\boldsymbol{a}, \boldsymbol{b}, \lambda\boldsymbol{u} + \mu\boldsymbol{v}) &= \lambda\det(\boldsymbol{a}, \boldsymbol{b}, \boldsymbol{u}) + \mu\det(\boldsymbol{a}, \boldsymbol{b}, \boldsymbol{v})
    \end{aligned}
    $$

2.  Tích hỗn tạp có tính phản đối xứng: đổi chỗ hai vectơ sẽ làm tích hỗn tạp đổi dấu thành số đối của nó, do đó ta có:

    $$
    \det(\boldsymbol a, \boldsymbol b, \boldsymbol c) = \det(\boldsymbol b, \boldsymbol c, \boldsymbol a) = \det(\boldsymbol c, \boldsymbol a, \boldsymbol b) = -\det(\boldsymbol b, \boldsymbol a, \boldsymbol c) = -\det(\boldsymbol a, \boldsymbol c, \boldsymbol b)= -\det(\boldsymbol c, \boldsymbol b, \boldsymbol a)
    $$

    Từ đó còn có thể suy ra mối liên hệ giữa tích trong và tích ngoài như sau:

    $$
    (\boldsymbol a \times \boldsymbol b) \cdot \boldsymbol c = \boldsymbol a \cdot (\boldsymbol b \times \boldsymbol c)
    $$

### Ứng dụng

Tích hỗn tạp của vectơ có những ứng dụng thường gặp sau.

1.  Tính thể tích tứ diện $ABCD$:

    $$
    V=\frac{1}{6}\left|\det(\overrightarrow{AB}, \overrightarrow{AC}, \overrightarrow{AD})\right|
    $$

2.  Kiểm tra xem $\boldsymbol a, \boldsymbol b, \boldsymbol c$ có đồng phẳng hay không;

    Điều kiện cần và đủ để ba vectơ ba chiều $\boldsymbol a, \boldsymbol b, \boldsymbol c$ đồng phẳng là $\det(\boldsymbol a, \boldsymbol b, \boldsymbol c)=0$.

3.  Xác định tính thuận tay của hệ tọa độ tạo bởi $\boldsymbol a, \boldsymbol b, \boldsymbol c$;

    Dấu của tích hỗn tạp $\det(\boldsymbol a, \boldsymbol b, \boldsymbol c)$ là dương hay âm phụ thuộc vào góc tạo bởi $\boldsymbol a \times \boldsymbol b$ và $\boldsymbol c$ là góc nhọn hay góc tù, tức là chúng hướng về cùng một phía hay hai phía khác nhau của mặt phẳng căng bởi $\boldsymbol a$ và $\boldsymbol b$; điều này tương đương với việc ba vectơ $\boldsymbol a, \boldsymbol b, \boldsymbol c$ theo thứ tự đó tạo thành hệ thuận tay phải hay hệ thuận tay trái. Cụ thể:

    -   $\det(\boldsymbol a, \boldsymbol b, \boldsymbol c) < 0$ tương đương với $\boldsymbol a, \boldsymbol b, \boldsymbol c$ theo thứ tự tạo thành hệ thuận tay trái;
    -   $\det(\boldsymbol a, \boldsymbol b, \boldsymbol c) > 0$ tương đương với $\boldsymbol a, \boldsymbol b, \boldsymbol c$ theo thứ tự tạo thành hệ thuận tay phải.

## Tích ngoài kép

Tích hỗn tạp của vectơ ba chiều là sự kết hợp giữa tích trong và tích ngoài, có tính đối xứng hoán vị vòng quanh. Tích ngoài của hai vectơ ba chiều vẫn là một vectơ ba chiều, vậy tích ngoài của tích ngoài có kết luận liên quan nào không?

Trước tiên ta chứng minh một bổ đề.

$$
(\boldsymbol a \times \boldsymbol b)\times \boldsymbol a = (\boldsymbol a \cdot \boldsymbol a) \boldsymbol b - (\boldsymbol a \cdot \boldsymbol b) \boldsymbol a
$$

Chứng minh: Theo quy tắc bàn tay phải, $\boldsymbol a \times \boldsymbol b$ vuông góc với cả $\boldsymbol a$ và $\boldsymbol b$, còn vế trái của đẳng thức cần chứng minh vuông góc với $\boldsymbol a \times \boldsymbol b$, do đó vế trái của đẳng thức cần chứng minh đồng phẳng với $\boldsymbol a$ và $\boldsymbol b$.

Vì vậy có thể giả sử:

$$
(\boldsymbol a \times \boldsymbol b)\times \boldsymbol a = \lambda \boldsymbol a + \mu \boldsymbol b
$$

Dựa vào các kết luận liên quan đến tích hỗn tạp, thực hiện tích trong hai vế của đẳng thức trên lần lượt với $\boldsymbol a$ và $\boldsymbol b$, ta có:

$$
\begin{aligned}
\lambda (\boldsymbol a \cdot \boldsymbol a)+\mu (\boldsymbol a \cdot \boldsymbol b) &= 0 \\
\lambda (\boldsymbol a \cdot \boldsymbol b) + \mu (\boldsymbol b \cdot \boldsymbol b) &= \det(\boldsymbol b, \boldsymbol a \times \boldsymbol b, \boldsymbol a) \\
&= (\boldsymbol a \times \boldsymbol b) \cdot (\boldsymbol a \times \boldsymbol b)
\end{aligned}
$$

Từ đẳng thức đã suy ra ở phần trước:

$$
(\boldsymbol a \times \boldsymbol b) \cdot (\boldsymbol a \times \boldsymbol b) = |\boldsymbol a|^2|\boldsymbol b|^2-(\boldsymbol a \cdot \boldsymbol b)^2
$$

Có thể giải ra được:

$$
\begin{aligned}
\lambda &= -\boldsymbol a \cdot \boldsymbol b \\
\mu &= \boldsymbol a \cdot \boldsymbol a
\end{aligned}
$$

Điều phải chứng minh.

Trong chứng minh ở trên có đề cập rằng kết quả khi lấy tích chéo của $\boldsymbol a \times \boldsymbol b$ với một vectơ bất kỳ sẽ đồng phẳng với $\boldsymbol a$ và $\boldsymbol b$. Tiếp theo, ta chứng minh kết luận của **tích ngoài kép**:

$$
(\boldsymbol a\times \boldsymbol b)\times \boldsymbol c=(\boldsymbol a \cdot \boldsymbol c)\boldsymbol b - (\boldsymbol b \cdot \boldsymbol c)\boldsymbol a
$$

Tính đồng phẳng nói trên giúp dễ ghi nhớ kết luận của tích ngoài kép. Có thể thấy bổ đề ở trên chính là trường hợp đặc biệt của tích ngoài kép.

Chứng minh: Ở đây chỉ cần xét trường hợp cả ba vectơ đều khác không và không cùng phương, các trường hợp đặc biệt khác là hiển nhiên.

Ba vectơ ba chiều $\boldsymbol a$, $\boldsymbol b$ và $\boldsymbol a \times \boldsymbol b$ không đồng phẳng, do đó có thể giả sử:

$$
\boldsymbol c = \alpha \boldsymbol a + \beta \boldsymbol b + \gamma(\boldsymbol a \times \boldsymbol b)
$$

Suy ra:

$$
\begin{aligned}
(\boldsymbol a \times \boldsymbol b) \times \boldsymbol c &= (\boldsymbol a \times \boldsymbol b) \times (\alpha \boldsymbol a + \beta \boldsymbol b + \gamma(\boldsymbol a \times \boldsymbol b)) \\
&= \alpha(\boldsymbol a \times \boldsymbol b) \times \boldsymbol a + \beta(\boldsymbol a \times \boldsymbol b) \times \boldsymbol b
\end{aligned}
$$

Theo bổ đề ở trên ta có:

$$
\begin{aligned}
(\boldsymbol a \times \boldsymbol b) \times \boldsymbol a &=(\boldsymbol a \cdot \boldsymbol a) \boldsymbol b - (\boldsymbol a \cdot \boldsymbol b) \boldsymbol a \\
(\boldsymbol a \times \boldsymbol b) \times \boldsymbol b
&= -(\boldsymbol b \times \boldsymbol a) \times \boldsymbol b \\
&= -(\boldsymbol b \cdot \boldsymbol b)\boldsymbol a+(\boldsymbol a \cdot \boldsymbol b) \boldsymbol b
\end{aligned}
$$

Do đó ta có:

$$
\begin{aligned}
(\boldsymbol a \times \boldsymbol b) \times \boldsymbol c &= \alpha((\boldsymbol a \cdot \boldsymbol a)\boldsymbol b - (\boldsymbol a \cdot \boldsymbol b)\boldsymbol a) + \beta((\boldsymbol a \cdot \boldsymbol b)\boldsymbol b - (\boldsymbol b \cdot \boldsymbol b)\boldsymbol a) \\
&=(\alpha(-\boldsymbol a \cdot \boldsymbol b) + \beta(-\boldsymbol b \cdot \boldsymbol b))\boldsymbol a + (\alpha \boldsymbol a \cdot \boldsymbol a + \beta \boldsymbol a \cdot \boldsymbol b)\boldsymbol b \\
&= (\boldsymbol a \cdot \boldsymbol c) \boldsymbol b - (\boldsymbol b \cdot \boldsymbol c) \boldsymbol a
\end{aligned}
$$

Điều phải chứng minh.

Dựa vào tính phản giao hoán của tích ngoài, có thể thu được hai công thức của tích ngoài kép:

$$
\begin{aligned}
(\boldsymbol a\times \boldsymbol b)\times \boldsymbol c &=(\boldsymbol a \cdot \boldsymbol c)\boldsymbol b - (\boldsymbol b \cdot \boldsymbol c)\boldsymbol a \\
\boldsymbol a \times(\boldsymbol b \times \boldsymbol c) &= (\boldsymbol a \cdot \boldsymbol c)\boldsymbol b - (\boldsymbol a \cdot \boldsymbol b)\boldsymbol c
\end{aligned}
$$

Có thể thấy, tích ngoài kép có yêu cầu nghiêm ngặt về thứ tự thực hiện phép toán.

Nhờ tích hỗn tạp và tích ngoài kép, ta còn có thể chứng minh đẳng thức Lagrange:

$$
(\boldsymbol a \times \boldsymbol b) \cdot (\boldsymbol c \times \boldsymbol d)=(\boldsymbol a \cdot \boldsymbol c)(\boldsymbol b \cdot \boldsymbol d)-(\boldsymbol a \cdot \boldsymbol d)(\boldsymbol b \cdot \boldsymbol c)
$$

Chứng minh:

$$
\begin{aligned}
(\boldsymbol a \times \boldsymbol b) \cdot (\boldsymbol c \times \boldsymbol d) &= \det(\boldsymbol c, \boldsymbol d, \boldsymbol a \times \boldsymbol b) \\
&= \det(\boldsymbol a \times \boldsymbol b, \boldsymbol c, \boldsymbol d) \\
&= ((\boldsymbol a \times \boldsymbol b)\times \boldsymbol c)\cdot \boldsymbol d \\
&= (\boldsymbol b(\boldsymbol a \cdot \boldsymbol c)- \boldsymbol a(\boldsymbol b \cdot \boldsymbol c))\cdot \boldsymbol d \\
&= (\boldsymbol a \cdot \boldsymbol c)(\boldsymbol b \cdot \boldsymbol d) - (\boldsymbol a \cdot \boldsymbol d)(\boldsymbol b \cdot \boldsymbol c)
\end{aligned}
$$

Có thể thấy, đẳng thức ở phần trước

$$
(\boldsymbol a \times \boldsymbol b) \cdot (\boldsymbol a \times \boldsymbol b) = |\boldsymbol a|^2|\boldsymbol b|^2 - (\boldsymbol a \cdot \boldsymbol b)^2
$$

là trường hợp đặc biệt của đẳng thức Lagrange.
