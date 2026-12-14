Trước khi vào bài viết này, xin lưu ý riêng một vấn đề về dịch thuật. Do nguyên nhân lịch sử, ngành toán học và ngành vật lý có cách dịch khác nhau đối với từ «vector».

Trong vật lý học, từ này thường được dịch là «矢量» (thỉ lượng), đối lập với từ «标量» (tiêu lượng / đại lượng vô hướng). Trong toán học, từ này thường được dịch là «向量» (hướng lượng / vectơ). Sự khác biệt trong cách dịch như vậy còn gặp ở «本征» và «特征», «幺正» và «酉», v.v.

Trên **OI Wiki**, nội dung chủ yếu hướng đến các ngành kỹ thuật như khoa học máy tính, gần gũi với toán học hơn, nên sử dụng thuật ngữ «向量» (trong tiếng Việt tương ứng là «vectơ»).

## Định nghĩa và các khái niệm liên quan

**Vectơ**: Đại lượng có cả độ lớn và hướng được gọi là vectơ. Vectơ được nghiên cứu trong toán học là **vectơ tự do**, tức là chỉ cần không làm thay đổi độ lớn và hướng của nó thì điểm đầu và điểm cuối có thể tịnh tiến song song một cách tùy ý. Ký hiệu là $\vec a$ hoặc $\boldsymbol{a}$.

**Đoạn thẳng có hướng**: Đoạn thẳng có gắn hướng được gọi là đoạn thẳng có hướng. Đoạn thẳng có hướng có ba yếu tố: **điểm đầu, hướng, độ dài**; khi biết ba yếu tố này thì điểm cuối được xác định duy nhất. Thông thường ta dùng đoạn thẳng có hướng để biểu diễn vectơ.

**Mô-đun của vectơ**: Độ dài của đoạn thẳng có hướng $\overrightarrow{AB}$ được gọi là mô-đun của vectơ, tức là độ lớn của vectơ này. Ký hiệu là: $|\overrightarrow{AB}|$ hoặc $|\boldsymbol{a}|$.

**Vectơ không**: Vectơ có mô-đun bằng $0$. Hướng của vectơ không là tùy ý. Ký hiệu là: $\vec 0$ hoặc $\boldsymbol{0}$.

**Vectơ đơn vị**: Vectơ có mô-đun bằng $1$ được gọi là vectơ đơn vị theo hướng đó. Thường ký hiệu là $\vec e$ hoặc $\boldsymbol{e}$.

**Vectơ song song**: Hai vectơ **khác không** có cùng hướng hoặc ngược hướng. Ký hiệu là: $\boldsymbol a\parallel \boldsymbol b$. Đối với nhiều vectơ song song với nhau, ta có thể dựng một đường thẳng bất kỳ song song với các vectơ này, khi đó bất kỳ nhóm vectơ song song nào cũng có thể tịnh tiến về cùng một đường thẳng, nên vectơ song song còn được gọi là **vectơ cùng phương**.

**Vectơ bằng nhau**: Các vectơ có mô-đun bằng nhau và cùng hướng.

**Vectơ đối**: Các vectơ có mô-đun bằng nhau và ngược hướng.

**Góc giữa hai vectơ**: Cho hai vectơ khác không $\boldsymbol a,\boldsymbol b$, dựng $\overrightarrow{OA}=\boldsymbol a,\overrightarrow{OB}=\boldsymbol b$, khi đó $\theta=\angle AOB$ chính là góc giữa vectơ $\boldsymbol a$ và vectơ $\boldsymbol b$. Ký hiệu là: $\langle \boldsymbol a,\boldsymbol b\rangle$. Rõ ràng khi $\theta=0$ hai vectơ cùng hướng, khi $\theta=\pi$ hai vectơ ngược hướng, khi $\theta=\frac{\pi}{2}$ hai vectơ vuông góc với nhau, ký hiệu là $\boldsymbol a\perp \boldsymbol b$, và quy ước $\theta \in [0,\pi]$.

Lưu ý rằng vectơ trong mặt phẳng có tính định hướng, hai vectơ không thể so sánh lớn nhỏ (nhưng có thể so sánh độ dài mô-đun của hai vectơ). Tuy nhiên, hai vectơ có thể bằng nhau.

## Các phép toán tuyến tính trên vectơ

### Phép cộng và phép trừ vectơ

Sau khi định nghĩa một loại đại lượng, ta mong muốn trang bị các phép toán cho nó. Các phép toán trên vectơ có thể liên hệ tương tự với các phép toán trên số, hoặc cũng có thể nghiên cứu các phép toán vectơ xuất phát từ góc độ vật lý học.

Liên hệ tương tự với khái niệm độ dịch chuyển trong vật lý: giả sử một người đi từ $A$ qua $B$ đến $C$, khi đó độ dịch chuyển mà người đó đi được là $\overrightarrow{AB}+\overrightarrow{BC}$, điều này thực chất tương đương với việc người đó đi thẳng từ $A$ đến $C$, tức là $\overrightarrow{AB}+\overrightarrow{BC}=\overrightarrow{AC}$.

Lưu ý rằng quy tắc tổng hợp lực — quy tắc hình bình hành — cũng có thể được xem như phép cộng một số vectơ.

Tổng hợp lại các quy tắc cộng vectơ:

1.  **Quy tắc tam giác của phép cộng vectơ**: Nếu các vectơ cần tính tổng được nối tiếp đuôi-đầu lần lượt, thì tổng của các vectơ này là vectơ có điểm đầu là điểm đầu của vectơ thứ nhất và điểm cuối là điểm cuối của vectơ cuối cùng;
2.  **Quy tắc hình bình hành của phép cộng vectơ**: Nếu hai vectơ cần tính tổng **chung điểm đầu**, thì vectơ tổng của chúng là đường chéo của hình bình hành nhận hai vectơ này làm hai cạnh kề, với điểm đầu là điểm đầu chung của hai vectơ, và hướng dọc theo đường chéo hình bình hành.

Như vậy, phép cộng vectơ mang ý nghĩa hình học. Hơn nữa, có thể kiểm chứng rằng phép cộng vectơ thỏa mãn **tính chất giao hoán và tính chất kết hợp**.

Vì phép trừ số thực có thể viết dưới dạng cộng với số đối, ta xét cách viết tương tự khi thực hiện phép trừ vectơ. Tức là: $\boldsymbol a-\boldsymbol b=\boldsymbol a+(-\boldsymbol b)$.

Do đó, xét hai vectơ chung điểm đầu, dựng hiệu của chúng theo quy tắc hình bình hành, sau khi tịnh tiến ta có thể thấy **«vectơ hiệu của hai vectơ chung điểm đầu» là đoạn thẳng có hướng đi từ «vectơ trừ» đến «vectơ bị trừ»**. Đây cũng chính là ý nghĩa hình học của phép trừ vectơ.

Đôi khi có hai điểm $A,B$, muốn biết $\overrightarrow{AB}$, ta có thể dùng phép trừ $\overrightarrow{AB}=\overrightarrow{OB}-\overrightarrow{OA}$ để thu được.

### Phép nhân vectơ với một số

Quy ước «tích của số thực $\lambda$ với vectơ $\boldsymbol a$» là một vectơ; phép toán này gọi là **phép nhân vectơ với một số** (phép nhân vô hướng với vectơ), ký hiệu là $\lambda \boldsymbol a$, độ dài và hướng của nó được quy định như sau:

1.  $|\lambda \boldsymbol a|=|\lambda||\boldsymbol a|$;
2.  Khi $\lambda >0$, $\lambda\boldsymbol a$ cùng hướng với $\boldsymbol a$; khi $\lambda =0$, $\lambda \boldsymbol a=\boldsymbol 0$; khi $\lambda<0$, $\lambda \boldsymbol a$ ngược hướng với $\boldsymbol a$.

Theo định nghĩa của phép nhân với một số, có thể kiểm chứng các tính chất phép toán sau:

$$
\begin{aligned}
\lambda(\mu \boldsymbol a)&=(\lambda \mu)\boldsymbol a\\
(\lambda+\mu)\boldsymbol a&=\lambda \boldsymbol a+\mu \boldsymbol a\\
\lambda(\boldsymbol a+\boldsymbol b)&=\lambda \boldsymbol a+\lambda \boldsymbol b
\end{aligned}
$$

Đặc biệt:

$$
\begin{gathered}
(-\lambda)\boldsymbol a=-(\lambda \boldsymbol a)=-\lambda(\boldsymbol a)\\
\lambda(\boldsymbol a-\boldsymbol b)=\lambda \boldsymbol a-\lambda \boldsymbol b
\end{gathered}
$$

### Xác định hai vectơ cùng phương

Hai vectơ **khác không** $\boldsymbol a$ và $\boldsymbol b$ cùng phương $\iff$ tồn tại duy nhất một số thực $\lambda$ sao cho $\boldsymbol b=\lambda \boldsymbol a$.

Chứng minh: Theo định nghĩa phép nhân với một số, đối với vectơ **khác không** $\boldsymbol a$, nếu tồn tại số thực $\lambda$ sao cho $\boldsymbol b=\lambda \boldsymbol a$, thì $\boldsymbol a \parallel \boldsymbol b$.

Ngược lại, nếu $\boldsymbol a\parallel \boldsymbol b$, $\boldsymbol a \not = \boldsymbol 0$, và $|\boldsymbol b|=\mu |\boldsymbol a|$, thì khi $\boldsymbol a$ và $\boldsymbol b$ cùng hướng ta có $\boldsymbol b=\mu \boldsymbol a$, còn khi ngược hướng ta có $\boldsymbol b=-\mu \boldsymbol a$.

Cuối cùng, phép cộng, phép trừ và phép nhân với một số của vectơ được gọi chung là các phép toán tuyến tính trên vectơ.

## Định lý cơ bản và biểu diễn tọa độ của vectơ trong mặt phẳng

### Định lý cơ bản về vectơ trong mặt phẳng

Nội dung định lý: Nếu hai vectơ $\boldsymbol{e_1},\boldsymbol{e_2}$ không cùng phương, thì tồn tại duy nhất một cặp số thực $(x,y)$ sao cho mọi vectơ $\boldsymbol p$ đồng phẳng với $\boldsymbol{e_1},\boldsymbol{e_2}$ đều thỏa mãn $\mathbf p=x\boldsymbol{e_1}+y\boldsymbol{e_2}$.

Có rất nhiều vectơ trong mặt phẳng, làm thế nào để biểu diễn tất cả các vectơ trong mặt phẳng bằng ít đại lượng nhất có thể?

Rõ ràng không thể chỉ dùng một vectơ để biểu diễn mọi vectơ, nhiều nhất cũng chỉ biểu diễn được các vectơ nằm trên một đường thẳng nào đó.

Thêm vào một vectơ nữa, dùng hai vectơ **không cùng phương** để biểu diễn (hai vectơ cùng phương ở đây có thể coi là cùng một vectơ), như vậy có thể phân tích một vectơ bất kỳ trong mặt phẳng theo hướng của hai vectơ này.

Hai vectơ không cùng phương trong cùng một mặt phẳng được gọi là một **cơ sở**. Nếu các vectơ cơ sở vuông góc với nhau, thì việc phân tích vectơ khi đó gọi là **phân tích trực giao**.

### Biểu diễn tọa độ của vectơ trong mặt phẳng

Nếu lấy các vectơ đơn vị $i,j$ cùng hướng với trục hoành và trục tung làm một cơ sở, thì theo định lý cơ bản về vectơ trong mặt phẳng, mọi vectơ trên mặt phẳng tương ứng một-một với một cặp số thực có thứ tự $(x,y)$.

Mà cặp số thực có thứ tự $(x,y)$ lại tương ứng một-một với các điểm trên hệ trục tọa độ vuông góc phẳng, do đó khi dựng $\overrightarrow{OP}=\boldsymbol p$, điểm cuối $P(x,y)$ cũng được xác định duy nhất. Vì đối tượng nghiên cứu là vectơ tự do, có thể tự do tịnh tiến điểm đầu, nên trong hệ trục tọa độ vuông góc phẳng, mỗi vectơ đều có thể được biểu diễn duy nhất bằng một cặp số thực có thứ tự.

## Các phép toán tọa độ của vectơ trong mặt phẳng

### Phép toán tuyến tính trên vectơ trong mặt phẳng

Từ các phép toán tuyến tính trên vectơ trong mặt phẳng có thể suy ra các phép toán tọa độ của chúng; phương pháp chính là biểu diễn toàn bộ tọa độ qua cơ sở, sau đó dùng các quy tắc phép toán để gộp lại, cuối cùng viết ra dạng tọa độ của kết quả.

Nếu hai vectơ $\boldsymbol a=(m,n)$, $\boldsymbol b=(p,q)$, thì:

$$
\begin{aligned}
\boldsymbol a+\boldsymbol b&=(m+p,n+q)\\
\boldsymbol a-\boldsymbol b&=(m-p,n-q)\\
k\boldsymbol a&=(km,kn)
\end{aligned}
$$

### Tìm biểu diễn tọa độ của một vectơ

Cho hai điểm $A(a,b),B(c,d)$, dễ dàng chứng minh $\overrightarrow{AB}=(c-a,d-b)$.

### Tịnh tiến một điểm

Đôi khi cần tịnh tiến một điểm $P$ theo một hướng nhất định một độ dài đơn vị nào đó; khi ấy ta gộp hướng và khoảng cách cần tịnh tiến thành một vectơ, áp dụng quy tắc tam giác của phép cộng vectơ, lấy $\overrightarrow{OP}$ cộng với vectơ này, điểm cuối của vectơ thu được chính là điểm sau khi tịnh tiến.

### Điều kiện ba điểm thẳng hàng

Nếu ba điểm $A,B,C$ thẳng hàng, thì $\overrightarrow{OB}=\lambda \overrightarrow{OA}+(1-\lambda)\overrightarrow{OC}$.

### Mở rộng điều kiện ba điểm thẳng hàng

Trong tam giác $ABC$, nếu $D$ là điểm chia đoạn $BC$ theo tỉ lệ ($n\ BD=k\ DC$), thì ta có: $\overrightarrow{AD}=\frac{n}{k+n}\overrightarrow{AB}+\frac{k}{k+n}\overrightarrow{AC}$

## Mở rộng trong không gian ba chiều (Hình học không gian / Vectơ không gian)

Trong không gian, toàn bộ các nội dung đã trình bày ở phần trên đều đúng. Ngoài ra còn có:

### Định lý cơ bản về vectơ không gian

Nội dung định lý: Nếu ba vectơ $\boldsymbol{e_1},\boldsymbol{e_2},\boldsymbol{e_3}$ không đồng phẳng, thì tồn tại duy nhất một bộ ba số thực $(x,y,z)$ sao cho mọi vectơ $\boldsymbol p$ trong không gian đều thỏa mãn $\mathbf p=x\boldsymbol{e_1}+y\boldsymbol{e_2}+z\boldsymbol{e_3}$.
Theo định lý cơ bản về vectơ không gian, ta cũng có thể dùng ba vectơ cơ sở đôi một vuông góc $\boldsymbol{e_1},\boldsymbol{e_2},\boldsymbol{e_3}$ làm cơ sở trực giao để thiết lập **hệ trục tọa độ vuông góc không gian** và dùng một bộ ba $(x,y,z)$ làm tọa độ để biểu diễn vectơ không gian.

### Định lý cơ bản về vectơ đồng phẳng

Nếu tồn tại hai vectơ không cùng phương $\boldsymbol{x},\boldsymbol{y}$, thì điều kiện cần và đủ để vectơ $\boldsymbol{p}$ đồng phẳng với $\boldsymbol{x},\boldsymbol{y}$ là tồn tại duy nhất cặp số thực $(a,b)$ sao cho $\boldsymbol{p}=a\boldsymbol{x}+b\boldsymbol{y}$.

### Vectơ chỉ phương

Hướng của một đường thẳng trong không gian được biểu diễn bằng một vectơ khác không song song với đường thẳng đó; vectơ này được gọi là một vectơ chỉ phương của đường thẳng. Vị trí của đường thẳng trong không gian được **xác định hoàn toàn** bởi một điểm trong không gian mà nó đi qua và một vectơ chỉ phương của nó.

Lưu ý rằng đường thẳng trong mặt phẳng cũng có vectơ chỉ phương.

Đối với đường thẳng trong **không gian**, ta có các cách tìm vectơ chỉ phương như sau:

-   Nếu có $A(x_1,y_1,z_1),B(x_2,y_2,z_2)$, thì một vectơ chỉ phương của đường thẳng $AB$ là $\boldsymbol{s}=(x_2-x_1,y_2-y_1,z_2-z_1)$.

-   Nếu biết một mặt phẳng **vuông góc** với đường thẳng cần tìm, phương trình tổng quát của mặt phẳng đó là $ax+by+cz+d=0$, thì một vectơ chỉ phương của đường thẳng vuông góc với mặt phẳng đó là $\boldsymbol{s}=(a,b,c)$, và vectơ chỉ phương này cũng chính là **một vectơ pháp tuyến** của mặt phẳng đó.

### Vectơ pháp tuyến

Đối với một mặt phẳng $ABCD$, vectơ pháp tuyến $\boldsymbol{n}$ của nó vuông góc với mặt phẳng này.

Cách tính: Lấy tùy ý hai đường thẳng nằm trong mặt phẳng $\overrightarrow{AB},\overrightarrow{AD}$, sao cho $\overrightarrow{AB} \cdot \boldsymbol{n}=0$ và $\overrightarrow{AD} \cdot \boldsymbol{n}=0$, sau đó sử dụng phương pháp tọa độ để tính.

## Vectơ và ma trận

Trong đại số tuyến tính, phép biến đổi tuyến tính có thể được biểu diễn bằng ma trận. Gọi $T$ là một phép biến đổi tuyến tính ánh xạ từ $\mathbf R^n$ sang $\mathbf R^m$, $\mathbf x$ là một vectơ cột $n$ chiều, khi đó tồn tại một ma trận $A$ cỡ $m\times n$ sao cho

$$
T(\mathbf x)=A\mathbf x.
$$

Ma trận $A$ được gọi là ma trận biến đổi của phép biến đổi tuyến tính $T$. Trong các bài toán thuật toán, phép biến đổi tuyến tính thường được thực hiện trong cùng số chiều, do đó $A$ là một ma trận vuông. Như vậy, bài toán biến đổi tuyến tính trên vectơ có thể quy về bài toán nhân ma trận.

Tiếp theo, chúng ta tìm hiểu ba phép biến đổi khá phổ biến trong các kỳ thi cùng ma trận biến đổi tương ứng của chúng: phép co giãn (ma trận biến đổi ký hiệu là $S$), phép quay (ma trận biến đổi ký hiệu là $R$) và phép tịnh tiến (ma trận biến đổi ký hiệu là $T$).

### Phép co giãn

Đối với vectơ cột $n$ chiều $\boldsymbol a$, co giãn từng chiều của nó lên $v_1,v_2,\ldots,v_n$ lần. Rất dễ thấy ma trận biến đổi $S$ của phép co giãn là ma trận đường chéo cỡ $n\times n$, tức là $S=\operatorname{diag}\{v_1,v_2,\ldots,v_n\}$.

### Phép quay

Phép quay vectơ tương đối phức tạp, ở đây chỉ bàn đến hai chiều và ba chiều.

#### Quay vectơ quanh một điểm

Đối với việc quay vectơ quanh một điểm, thông thường là quay vectơ quanh gốc tọa độ. Để quay một điểm nào đó quanh một điểm $P$ khác, ta có thể dùng phép tịnh tiến sao cho điểm $P$ nằm tại gốc tọa độ, thực hiện quay vectơ rồi tịnh tiến hệ tọa độ trở lại vị trí ban đầu. Giả sử ma trận của phép biến đổi tịnh tiến đưa $P$ về gốc tọa độ là $T$, ma trận của phép quay quanh gốc tọa độ là $R$, thì ma trận biến đổi của toàn bộ quá trình là $T^{-1}RT$. Theo ý nghĩa hình học, $T^{-1}$ chắc chắn tồn tại.

Trong không gian hai chiều, giả sử $\boldsymbol a=(x,y)$, góc nghiêng là $\theta$, độ dài là $l=\sqrt{x^2+y^2}$. Khi đó $x=l\cos \theta,y=l\sin\theta$. Cho vectơ quay ngược chiều kim đồng hồ quanh gốc tọa độ một góc $\alpha$, ta thu được vectơ $\boldsymbol b=(l\cos(\theta+\alpha),l\sin(\theta+\alpha))$.

![](./images/vector-rotation.svg)

Áp dụng công thức lượng giác, ta được

$$
\boldsymbol{b}=(l(\cos\theta\cos\alpha-\sin\theta\sin\alpha),l(\sin\theta\cos\alpha+\cos\theta\sin\alpha))
$$

Rút gọn,

$$
\boldsymbol b=(l\cos\theta\cos\alpha-l\sin\theta\sin\alpha,l\sin\theta\cos\alpha+l\cos\theta\sin\alpha)
$$

Thay $x,y$ ở trên trở lại ta được

$$
\boldsymbol b=(x\cos\alpha-y\sin\alpha,y\cos\alpha+x\sin\alpha)
$$

Do đó trong không gian hai chiều, ma trận biến đổi $R$ là

$$
R=
\begin{bmatrix}
\cos\alpha & -\sin\alpha\\
\sin\alpha & \cos\alpha
\end{bmatrix}.
$$

Đối với không gian ba chiều, phép quay vectơ cần sử dụng hai tham số góc, tức là góc quay thiên đỉnh và góc quay phương vị; có thể dựa vào [Hệ tọa độ cầu trong không gian](../coordinate.md#hệ-tọa-độ-cầu-trong-không-gian) để quay vectơ.

#### Quay vectơ quanh một đường thẳng

Đối với vectơ ba chiều, phổ biến hơn là quay quanh một đường thẳng nào đó. Tương tự để thuận tiện, đường thẳng này đi qua gốc tọa độ. Nếu đường thẳng không đi qua gốc tọa độ, ta vẫn có thể tịnh tiến hệ tọa độ để quy về trường hợp trên.

Lấy vectơ chỉ phương đơn vị của đường thẳng là $\boldsymbol u=(u_x,u_y,u_z)$, giả sử vectơ ba chiều quay quanh nó ngược chiều kim đồng hồ một góc $\theta$. Khi đó ma trận biến đổi $R$ tương ứng là[^note1]

$$
R=
\begin{bmatrix}
u_x^2 \left(1-\cos \theta\right) + \cos \theta & u_x u_y \left(1-\cos \theta\right) - u_z \sin \theta & u_x u_z \left(1-\cos \theta\right) + u_y \sin \theta \\ 
u_x u_y \left(1-\cos \theta\right) + u_z \sin \theta & u_y^2\left(1-\cos \theta\right) + \cos \theta & u_y u_z \left(1-\cos \theta\right) - u_x \sin \theta \\ 
u_x u_z \left(1-\cos \theta\right) - u_y \sin \theta & u_y u_z \left(1-\cos \theta\right) + u_x \sin \theta & u_z^2\left(1-\cos \theta\right) + \cos \theta
\end{bmatrix}.
$$

### Phép tịnh tiến

Phép tịnh tiến không phải là phép biến đổi tuyến tính, mà là phép biến đổi afin. Tuy nhiên, phép biến đổi afin trong $\mathbf R^n$ vẫn có thể được biểu diễn bằng phép biến đổi tuyến tính trong $\mathbf R^{n+1}$.

Xét vectơ $n$ chiều $\boldsymbol a=(a_1,a_2, \ldots , a_n)$, bây giờ ta muốn tịnh tiến nó theo vectơ $\boldsymbol t=(t_1, t_2, \ldots , t_n)$. Ta thêm một chiều vào vectơ cột $\boldsymbol a$ và đặt giá trị bằng $1$, thu được vectơ cột mới $\boldsymbol a'=(a_1, a_2, \ldots , a_n, 1)$. Khi đó ma trận biến đổi $T$ có thể viết là

$$
T=
\begin{bmatrix}
1 &   &        &   & t_1    \\
  & 1 &        &   & t_2    \\
  &   & \ddots &   & \vdots \\
  &   &        & 1 & t_n    \\
  &   &        &   & 1      \\
\end{bmatrix}.
$$

Đối với các ma trận biến đổi tuyến tính khác, ta thêm một cột và một hàng vào ma trận, ngoại trừ phần tử ở góc dưới bên phải bằng $1$ thì các phần tử còn lại điền $0$; bằng cách này, mọi ma trận biến đổi tuyến tính đều có thể chuyển đổi thành ma trận biến đổi afin. Chẳng hạn, đối với phép quay vectơ hai chiều, ma trận biến đổi có thể trở thành

$$
R'=
\begin{bmatrix}
\cos\alpha & -\sin\alpha & 0\\
\sin\alpha & \cos\alpha & 0\\
0 & 0 & 1
\end{bmatrix}.
$$

## Định nghĩa chặt chẽ hơn về vectơ

Ở trên, chúng ta đã định nghĩa vectơ là đoạn thẳng có hướng trong không gian. Tuy nhiên nói một cách chặt chẽ, vectơ không chỉ là đoạn thẳng có hướng. Để đưa ra định nghĩa chặt chẽ hơn về vectơ, trước tiên cần định nghĩa [không gian tuyến tính](./vector-space.md); nội dung chi tiết xem tại phần giới thiệu ở trang [Không gian tuyến tính](./vector-space.md).

[^note1]: Xem [Rotation matrix from axis and angle - Wikipedia](https://en.wikipedia.org/wiki/Rotation_matrix#Rotation_matrix_from_axis_and_angle)
