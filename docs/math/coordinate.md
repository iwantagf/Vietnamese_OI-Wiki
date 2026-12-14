author: Ir1d, HeRaNO, Chrogeek, abc1763613206, mxdyzmx

## Định nghĩa góc

Ở tiểu học hoặc trung học cơ sở, chúng ta đã học **định nghĩa tĩnh** của góc: hình tạo bởi hai tia có chung điểm gốc được gọi là góc.

Tuy nhiên, định nghĩa này giới hạn số đo góc trong đoạn $[0, 360^\circ]$, điều này gây ra một số khó khăn nhất định cho việc nghiên cứu sâu hơn, và còn những vấn đề khác không thể giải thích rõ ràng, chẳng hạn: xoay $720^\circ$ có nghĩa là gì?

Trong toán học trung học phổ thông, ta được học **định nghĩa động** của góc: hình được tạo thành khi một tia trong mặt phẳng quay quanh điểm gốc của nó từ một vị trí này sang một vị trí khác được gọi là góc.

Vị trí ban đầu gọi là **cạnh đầu** (tia đầu), vị trí kết thúc gọi là **cạnh cuối** (tia cuối). Và quy ước:

-   Góc tạo thành khi quay theo chiều **ngược chiều kim đồng hồ** gọi là **góc dương**, số đo góc mang dấu dương;
-   Góc tạo thành khi quay theo chiều **cùng chiều kim đồng hồ** gọi là **góc âm**, số đo góc mang dấu âm;
-   Góc mà cạnh cuối không thực hiện bất kỳ phép quay nào so với cạnh đầu gọi là **góc không**, số đo góc là $0^\circ$.

Như vậy, khái niệm góc đã được mở rộng thành **góc bất kỳ**.

???+ note "Lưu ý"
    Góc không có cạnh đầu và cạnh cuối trùng nhau, nhưng không phải mọi góc có cạnh đầu và cạnh cuối trùng nhau đều là góc không, chẳng hạn như các góc là bội của $360^\circ$.

## Hệ đơn vị radian

Trong thực tế thường xuyên có việc chuyển đổi từ góc sang các tham số khác nhau, và việc sử dụng đơn vị radian để mô tả góc giúp giảm bớt việc sử dụng các hệ số. Vì vậy tiếp theo, chúng ta sẽ giới thiệu **hệ đơn vị radian**:

Góc ở tâm chắn cung có độ dài bằng bán kính đường tròn được gọi là góc có số đo $1$ radian, ký hiệu là $\text{rad}$, đọc là: radian.

Theo quy ước trước đó, số đo radian của góc dương là dương, của góc âm là âm, của góc không là $0$. Nếu góc ở tâm $\alpha$ của đường tròn bán kính $r$ chắn cung có độ dài $l$, thì:

$$
|\alpha|=\dfrac{l}{r}
$$

Sử dụng công thức này còn có thể viết được công thức độ dài cung và diện tích hình quạt, ở đây xin lược bỏ.

Do đó, góc $360^\circ$ có số đo radian là $2\pi$. Dựa vào mối tương ứng này, ta có thể chuyển đổi giữa hệ độ và hệ radian:

$$
k \operatorname{rad} = \frac{\pi}{180^\circ} n^\circ
$$

Xét một góc, giữ nguyên vị trí cạnh đầu và quay cạnh cuối thêm một vòng, thậm chí nhiều vòng nữa, thì vị trí cạnh cuối luôn giống nhau; ta gọi những góc này là các góc có cùng vị trí cạnh cuối.

Tập hợp các góc có cùng vị trí cạnh cuối với góc $\alpha$ có thể dễ dàng suy ra là $\{\varphi \mid \varphi = \alpha + 2k\pi, k \in \mathbf{Z}\}$.

Có thể hiểu là: cho cạnh của góc đó quay thêm hết vòng này đến vòng khác, vị trí cạnh cuối vẫn không thay đổi.

???+ note "Hai hằng số toán học $\pi$ và $\tau$"
    Hiện nay trong giới toán học phương Tây có một số quan điểm cho rằng «số Pi thực sự» phải là $2\pi$, và ký hiệu giá trị này bằng chữ cái Hy Lạp $\tau$. Những người ủng hộ hằng số mới này chọn ngày 28 tháng 6 để kỷ niệm ngày số Pi «thực sự».
    
    Chẳng hạn, trong hệ radian, một góc đầy là $2\pi$, chia đều trực tiếp $2\pi$ sẽ thu được các phần bằng nhau của góc đầy. Hoặc ví dụ khác, trong hàm biến phức thường xuyên xuất hiện tổ hợp $2\pi$, v.v.
    
    Để phù hợp với thói quen quy ước chung ở các khu vực Trung Quốc, trên **OI Wiki**, chúng tôi sử dụng tham số $\pi$ để biểu thị số Pi.

???+ note "Cách viết số $\pi$ thông dụng trong lập trình"
    Trong ngôn ngữ C/C++, thông thường lấy $\pi$ là `acos(-1)`, chỉ có giá trị này mới là số thực dấu phẩy động gần $\pi$ nhất. Giá trị $\pi$ viết bằng `acos(-1)` hoặc `4 * atan(1)` là $3.14159265358979310000$.
    
    Sử dụng các giá trị khác, ví dụ như `acos(-1.0/2.0)`, `acos(1.0/2.0)`, `asin(1.0/2.0)`, v.v., sẽ cho ra $\pi$ là $3.14159265358979360000$, đây không phải là số thực dấu phẩy động gần $\pi$ nhất.
    
    Nếu bạn nhớ được, cũng có thể viết trực tiếp là $3.1415926535897932$.

## Hệ tọa độ vuông góc phẳng

Hai trục số vuông góc với nhau và có chung gốc tọa độ trên cùng một mặt phẳng tạo thành hệ tọa độ vuông góc phẳng (Rectangular Coordinates).

Thông thường, hai trục số được đặt lần lượt ở vị trí nằm ngang và vị trí thẳng đứng, lấy hướng sang phải và hướng lên trên làm chiều dương của hai trục số. Trục số nằm ngang gọi là trục $x$ (x-axis) hay trục hoành, trục số thẳng đứng gọi là trục $y$ (y-axis) hay trục tung, trục $x$ và trục $y$ gọi chung là các trục tọa độ, gốc chung $O$ của chúng gọi là gốc tọa độ (origin) của hệ tọa độ vuông góc phẳng, hệ tọa độ vuông góc phẳng có gốc tại điểm $O$ được ký hiệu là hệ tọa độ vuông góc phẳng $xOy$.

Trục $x$ và trục $y$ chia mặt phẳng tọa độ thành bốn góc phần tư (quadrant): phần phía trên bên phải gọi là góc phần tư thứ nhất, ba phần còn lại theo chiều ngược chiều kim đồng hồ lần lượt gọi là góc phần tư thứ hai, góc phần tư thứ ba và góc phần tư thứ tư. Các góc phần tư lấy các trục số làm ranh giới, những điểm nằm trên trục hoành, trục tung và gốc tọa độ không thuộc bất kỳ góc phần tư nào. Thông thường, trục $x$ và trục $y$ lấy cùng một đơn vị độ dài, nhưng trong những trường hợp đặc biệt, cũng có thể lấy các đơn vị độ dài khác nhau.

### Biểu diễn vị trí trong hệ tọa độ vuông góc phẳng

Trong hệ tọa độ vuông góc phẳng, đối với một điểm bất kỳ trên mặt phẳng, luôn có duy nhất một cặp số có thứ tự (tức tọa độ (coordinates) của điểm đó) tương ứng với nó; ngược lại, đối với một cặp số có thứ tự bất kỳ, luôn có duy nhất một điểm trên mặt phẳng tương ứng với nó.

Đối với một điểm $C$ bất kỳ trong mặt phẳng, từ điểm $C$ lần lượt hạ các đường vuông góc xuống trục $x$ và trục $y$; các điểm tương ứng $a, b$ của chân đường vuông góc trên trục $x$ và trục $y$ lần lượt được gọi là hoành độ và tung độ của điểm $C$, cặp số có thứ tự (ordered pair) $(a, b)$ được gọi là tọa độ vuông góc của điểm $C$. Một điểm nằm ở các góc phần tư khác nhau hoặc trên các trục tọa độ khác nhau sẽ có tọa độ khác nhau.

## Hệ tọa độ cực phẳng

Xét tình huống thực tế, chẳng hạn trong hàng hải, người ta nói «điểm $B$ nằm ở hướng $30^\circ$ lệch đông so với hướng bắc của điểm $A$, khoảng cách là $100$ mét», chứ không nói «lấy $A$ làm gốc dựng hệ tọa độ vuông góc phẳng, $B(50,50\sqrt 3)$».

Như vậy:

1.  Chọn một điểm cố định $O$ trên mặt phẳng, gọi là **gốc cực**;
2.  Từ gốc cực kẻ một tia $Ox$, gọi là **trục cực**;
3.  Chọn một đơn vị độ dài (trong các bài toán toán học thường là $1$), một đơn vị đo góc (thường là radian) và chiều dương của nó (thường là chiều ngược chiều kim đồng hồ);

Ta đã thiết lập được **hệ tọa độ cực**.

### Biểu diễn vị trí trong hệ tọa độ cực

Giả sử $A$ là một điểm trên mặt phẳng.

-   Khoảng cách $|OA|$ giữa gốc cực $O$ và $A$ gọi là **bán kính cực**, ký hiệu là $\rho$;
-   Góc $\angle xOA$ có cạnh đầu là trục cực và cạnh cuối là $OA$ gọi là **góc cực**, ký hiệu là $\varphi$;

Khi đó cặp số có thứ tự $(\rho,\varphi)$ chính là **tọa độ cực** của $A$.

Theo định nghĩa về các góc có cùng vị trí cạnh cuối, $(\rho,\varphi)$ và $(\rho,\varphi + 2k\pi)\ (k\in \mathbf{Z})$ thực chất biểu diễn cùng một điểm. Đặc biệt, tọa độ cực của gốc cực là $(0,\varphi)\ (\varphi \in \mathbf{R})$, do đó có vô số cách biểu diễn tọa độ cực cho các điểm trong mặt phẳng.

Nếu quy định $\rho \ge 0,0 \le \varphi < 2\pi$, thì ngoại trừ gốc cực, các điểm khác trong mặt phẳng đều có thể được biểu diễn bằng một cặp số có thứ tự $(\rho,\varphi)$ duy nhất, và điểm được biểu diễn bởi tọa độ cực $(\rho,\varphi)$ là xác định duy nhất.

### Chuyển đổi qua lại giữa hệ tọa độ vuông góc phẳng và hệ tọa độ cực

Tất nhiên, đôi khi việc nghiên cứu các hình trong hệ tọa độ cực có phần bất tiện. Để chuyển sang nghiên cứu trong hệ tọa độ vuông góc, ta có các công thức chuyển đổi qua lại. Tọa độ vuông góc $(x,y)$ của điểm $A(\rho,\varphi)$ có thể biểu diễn như sau:

$$
\begin{aligned}
x &= \rho \cos \varphi \\
y &= \rho \sin \varphi
\end{aligned}
$$

Từ đó suy ra:

$$
\begin{aligned}
\rho^2 &= x^2 + y^2\\
\tan \varphi &= \frac{y}{x}\ \ \ \ (x\not =0)
\end{aligned}
$$

Do đó ta có $\rho = \sqrt{x^2+y^2}$.

Nhưng với cùng một giá trị $\dfrac{y}{x}$, $\tan\varphi$ có hai giá trị $\varphi$ khả dĩ, lúc này còn cần dựa vào giá trị của $x, y$ để xác định hướng. Cụ thể, định nghĩa hàm:

$$
\operatorname{atan2}(y, x) = \begin{cases}
\arctan(\frac{y}{x}) & \text{if } x > 0 \\
\arctan(\frac{y}{x}) + \pi & \text{if } y \ge 0, x < 0 \\
\arctan(\frac{y}{x}) - \pi & \text{if } y < 0, x < 0 \\
\pi/2 & \text{if } y > 0, x = 0 \\
-\pi/2 & \text{if } y < 0, x = 0 \\
\text{any} & \text{if } y = 0, x = 0
\end{cases}
$$

Thì $\varphi = \operatorname{atan2}(y, x)$. Lưu ý rằng miền giá trị của hàm trên là $(-\pi, \pi]$.

Trong thư viện `<math.h>` hoặc `<cmath>` của ngôn ngữ C/C++ đã định nghĩa sẵn [hàm này](https://zh.cppreference.com/w/cpp/numeric/math/atan2), chỉ cần gọi `atan2(y, x)` là được.

## Hệ tọa độ vuông góc trong không gian

Sử dụng phương pháp sau để thiết lập hệ tọa độ vuông góc trong không gian:

1.  Chọn một điểm cố định $O$ trong không gian;
2.  Qua điểm $O$ dựng ba trục số đôi một vuông góc $\overrightarrow{Ox}, \overrightarrow{Oy}, \overrightarrow{Oz}$, lần lượt gọi là trục $x$ (trục hoành), trục $y$ (trục tung), trục $z$ (trục cao), gọi chung là các trục tọa độ; chiều dương của chúng tuân theo quy tắc bàn tay phải, tức là dùng tay phải nắm lấy trục $z$, khi bốn ngón tay phải hướng từ chiều dương của trục $x$ sang chiều dương của trục $y$ thì ngón tay cái chỉ theo chiều dương của trục $z$;
3.  Thiết lập đơn vị độ dài trên mỗi trục, thông thường đều đặt là $1$.

Như vậy đã tạo thành một hệ tọa độ vuông góc trong không gian, gọi là hệ tọa độ vuông góc trong không gian $O-xyz$. Điểm cố định $O$ gọi là gốc tọa độ của hệ tọa độ này.

Hai trục tọa độ bất kỳ xác định một mặt phẳng, như vậy có thể xác định được ba mặt phẳng đôi một vuông góc, gọi chung là các mặt phẳng tọa độ. Trong đó mặt phẳng tọa độ xác định bởi trục $x$ và trục $y$ gọi là mặt phẳng $xOy$, tương tự có mặt phẳng $yOz$ và mặt phẳng $zOx$. Ba mặt phẳng tọa độ chia không gian thành tám phần, mỗi phần gọi là một góc phần tám (octant).

### Biểu diễn vị trí trong hệ tọa độ vuông góc trong không gian

Sau khi xác định hệ tọa độ vuông góc trong không gian $O-xyz$, ta có thể thiết lập sự tương ứng một-một giữa các điểm trong không gian và các bộ ba số.

Giả sử $M$ là một điểm trong không gian, qua điểm $M$ lần lượt dựng các mặt phẳng vuông góc với trục $x$, trục $y$ và trục $z$. Giả sử giao điểm của ba mặt phẳng này với trục $x$, trục $y$ và trục $z$ lần lượt là $P, Q, R$, các điểm $P, Q, R$ lần lượt được gọi là hình chiếu của điểm $M$ lên trục $x$, trục $y$ và trục $z$. Lại giả sử tọa độ của các điểm $P, Q, R$ trên trục $x$, trục $y$ và trục $z$ lần lượt là $x, y, z$, khi đó điểm $M$ xác định một bộ ba $(x, y, z)$.

Ngược lại, nếu cho trước một bộ ba $(x, y, z)$, ta có thể lấy điểm $P$ có tọa độ $x$ trên trục $x$, lấy điểm $Q$ có tọa độ $y$ trên trục $y$, lấy điểm $R$ có tọa độ $z$ trên trục $z$, sau đó qua các điểm $P, Q, R$ lần lượt dựng ba mặt phẳng vuông góc với trục $x$, trục $y$ và trục $z$; chúng giao nhau tại một điểm $M$ trong không gian, điểm $M$ chính là điểm được xác định bởi bộ ba $(x, y, z)$.

Như vậy, giữa điểm $M$ trong không gian và bộ ba $(x, y, z)$ đã thiết lập được mối quan hệ tương ứng một-một. Bộ ba $(x, y, z)$ được gọi là tọa độ của điểm $M$, ký hiệu là $M(x, y, z)$, trong đó $x$ gọi là hoành độ, $y$ gọi là tung độ, $z$ gọi là cao độ.

## Hệ tọa độ trụ trong không gian

Hệ tọa độ trụ trong không gian mở rộng hệ tọa độ cực lên ba chiều: trong hệ tọa độ cực phẳng, qua gốc cực $O$ thêm một trục $z$ vuông góc với mặt phẳng đó và hướng lên trên.

Để tìm điểm được mô tả bởi tọa độ trụ $(\rho, \varphi, z)$, trước tiên có thể xử lý $\rho$ và $\varphi$ trong hệ tọa độ cực, sau đó di chuyển «lên trên» hoặc «xuống dưới» dọc theo trục $z$ dựa theo tọa độ $z$.

### Chuyển đổi qua lại giữa hệ tọa độ trụ và hệ tọa độ vuông góc trong không gian

Giá trị của $z$ trong hai hệ tọa độ là giống nhau.

Việc chuyển đổi qua lại giữa $(x,y)$ và $(\rho, \varphi)$ xem ở phần trên [Chuyển đổi qua lại giữa hệ tọa độ vuông góc phẳng và hệ tọa độ cực](#chuyển-đổi-qua-lại-giữa-hệ-tọa-độ-vuông-góc-phẳng-và-hệ-tọa-độ-cực).

## Hệ tọa độ cầu trong không gian

Tọa độ cầu có thể được xác định thông qua phương pháp sau:

1.  Đứng tại gốc tọa độ, quay mặt về hướng của trục cực nằm ngang; chiều của trục thẳng đứng là từ chân hướng lên đầu;
2.  Giơ cánh tay lên trên, hướng theo chiều trục cực thẳng đứng;
3.  Quay ngược chiều kim đồng hồ một góc $\varphi$;
4.  Hạ cánh tay xuống một góc $\vartheta$, cánh tay chỉ theo hướng được xác định bởi $\varphi$ và $\vartheta$;
5.  Di chuyển một khoảng cách $r$ từ gốc tọa độ theo hướng đó.

Như vậy có thể đi đến điểm được mô tả bởi tọa độ cầu $(r,\vartheta,\varphi)$. Trong đó $\vartheta$ gọi là **góc thiên đỉnh**, $\varphi$ gọi là **góc phương vị**.

???+ warning "Warning"
    Vì nhiều lý do, một số tài liệu dùng $\phi$ để biểu thị góc thiên đỉnh và dùng $\theta$ để biểu thị góc phương vị. Khi đọc các bài viết gặp hệ tọa độ cầu xin hãy đặc biệt lưu ý điểm này.
    
    Đồng thời, khi viết bài, nếu có sử dụng đến hệ tọa độ cầu, khuyến nghị khai báo rõ từ trước ký hiệu nào được dùng để biểu thị góc thiên đỉnh và góc phương vị.

### Chuyển đổi qua lại giữa hệ tọa độ trụ và hệ tọa độ cầu

Giá trị của $\varphi$ trong hai hệ tọa độ là giống nhau.

Từ hệ tọa độ trụ sang hệ tọa độ cầu:

$$
\begin{aligned}
r &= \sqrt{\rho^2 + z^2} \\
\vartheta &= \begin{cases}
\arctan\left(\frac{\rho}{z}\right) & \text{if }z > 0 \\
\pi/2 & \text{if }z = 0, \rho \not= 0 \\
\arctan\left(\frac{\rho}{z}\right) + \pi & \text{if }z < 0 \\
\end{cases}
\end{aligned}
$$

Lưu ý rằng đối với điểm $(0,0,0)$ trong hệ tọa độ trụ, giá trị $\vartheta$ trong tọa độ cầu của nó là không xác định.

Từ hệ tọa độ cầu sang hệ tọa độ trụ:

$$
\begin{aligned}
\rho &= r \sin \vartheta \\
z &= r \cos \vartheta
\end{aligned}
$$

### Chuyển đổi qua lại giữa hệ tọa độ vuông góc trong không gian và hệ tọa độ cầu

Có thể kết hợp sử dụng phần [Chuyển đổi qua lại giữa hệ tọa độ vuông góc phẳng và hệ tọa độ cực](#chuyển-đổi-qua-lại-giữa-hệ-tọa-độ-vuông-góc-phẳng-và-hệ-tọa-độ-cực) và phần [Chuyển đổi qua lại giữa hệ tọa độ trụ và hệ tọa độ cầu](#chuyển-đổi-qua-lại-giữa-hệ-tọa-độ-trụ-và-hệ-tọa-độ-cầu) ở trên, hoặc sử dụng trực tiếp các công thức dưới đây:

Từ hệ tọa độ vuông góc trong không gian sang hệ tọa độ cầu:

$$
\begin{aligned}
r &= \sqrt{x^2 + y^2 + z^2} \\
\vartheta &= \arccos\left(\frac{z}{\sqrt{x^2 + y^2 + z^2}}\right) \\
\varphi &= \operatorname{atan2}(y, x)
\end{aligned}
$$

Trong đó định nghĩa của $\operatorname{atan2}$ xem tại [Chuyển đổi qua lại giữa hệ tọa độ vuông góc phẳng và hệ tọa độ cực](#chuyển-đổi-qua-lại-giữa-hệ-tọa-độ-vuông-góc-phẳng-và-hệ-tọa-độ-cực).

Lưu ý rằng đối với điểm $(0,0,0)$ trong hệ tọa độ vuông góc trong không gian, giá trị $\vartheta$ và $\varphi$ trong tọa độ cầu của nó là không xác định.

Từ hệ tọa độ cầu sang hệ tọa độ vuông góc trong không gian:

$$
\begin{aligned}
x &= r \sin \vartheta \cos \varphi \\
y &= r \sin \vartheta \sin \varphi \\
z &= r \cos \vartheta
\end{aligned}
$$
