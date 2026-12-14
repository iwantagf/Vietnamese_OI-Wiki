Nếu bạn đã học các kiến thức liên quan đến số phức, vui lòng bỏ qua trang này.

Để học kiến thức về số phức, bạn cần một phần nền tảng về vector; nếu chưa học kiến thức về vector, vui lòng chuyển sang [trang Vector](../math/linear-algebra/vector.md).

## Số phức

### Giới thiệu

???+ note "Chú thích"
    Phương pháp dẫn nhập dưới đây lấy từ sách giáo khoa Toán học THPT bản A (bắt buộc tập 2) của Nhà xuất bản Giáo dục Nhân dân Trung Quốc.

Xét từ góc độ phương trình, việc một số thực âm có thể khai căn bậc hai được hay không chính là việc phương trình $x^2+a=0 (a>0)$ có nghiệm hay không, từ đó có thể quy về việc phương trình $x^2+1=0$ có nghiệm hay không.

Nhìn lại quá trình mở rộng các tập hợp số đã có, có thể thấy mỗi lần mở rộng đều gắn liền với nhu cầu thực tế. Ví dụ, để giải quyết bài toán đo đường chéo hình vuông, cũng như việc các phương trình như $x^2-2=0$ vô nghiệm trên tập số hữu tỉ, người ta đã mở rộng tập số hữu tỉ lên tập số thực. Sau khi mở rộng tập hợp số, phép cộng và phép nhân được định nghĩa trên tập số thực hoàn toàn nhất quán với phép cộng và phép nhân đã định nghĩa trước đó trên tập số hữu tỉ, đồng thời cả phép cộng và phép nhân đều thỏa mãn tính chất giao hoán và kết hợp, phép nhân phân phối đối với phép cộng.

Theo tư tưởng đó, để giải quyết vấn đề các phương trình như $x^2+1=0$ vô nghiệm trong hệ số thực, ta giả sử đưa thêm một số mới $\mathrm{i}$, sao cho $x=\mathrm{i}$ là nghiệm của phương trình $x^2+1=0$, tức là sao cho $\mathrm{i}^2=-1$.

Suy ngẫm: Khi thêm số $\mathrm{i}$ mới được đưa vào tập số thực, ta mong muốn giữa số $\mathrm{i}$ và các số thực vẫn có thể thực hiện các phép toán cộng và nhân giống như số thực, đồng thời mong muốn phép cộng và phép nhân đều thỏa mãn tính chất giao hoán, kết hợp, cũng như phép nhân phân phối đối với phép cộng. Vậy sau khi hệ số thực được mở rộng, hệ số mới thu được gồm những số nào?

Theo giả thiết trên, nhân số thực $b$ với $\mathrm{i}$, kết quả ký hiệu là $b\mathrm{i}$; cộng số thực $a$ với $b\mathrm{i}$, kết quả ký hiệu là $a+b\mathrm{i}$. Nhận thấy mọi số thực cũng như $\mathrm{i}$ đều có thể viết dưới dạng $a+b\mathrm{i}(a,b\in \mathbf{R})$, do đó những số này đều nằm trong tập hợp số mới sau khi mở rộng.

### Định nghĩa

Ta định nghĩa số có dạng $a+b\mathrm{i}$, trong đó $a,b\in \mathbf{R}$, được gọi là **số phức** (complex number), trong đó $\mathrm{i}$ gọi là **đơn vị ảo** (imaginary unit), tập hợp tất cả các số phức gọi là **tập số phức**, ký hiệu là $\mathbf{C}$.

Số phức thường được ký hiệu là $z$, tức là $z=a+b\mathrm{i}$. Dạng này gọi là **dạng đại số của số phức**. Trong đó $a$ gọi là **phần thực** của số phức $z$, ký hiệu là $\operatorname{Re}(z)$, $b$ gọi là **phần ảo** của số phức $z$, ký hiệu là $\operatorname{Im}(z)$. Nếu không có giải thích đặc biệt nào khác, luôn có $a,b\in \mathbf{R}$.

Đối với một số phức $z$, khi và chỉ khi $b=0$ thì nó là số thực, khi $b\not = 0$ thì nó là số ảo (số phức không thực), khi $a=0$ và $b\not = 0$ thì nó là số thuần ảo.

Mối quan hệ giữa số thuần ảo, số ảo, số thực và số phức được minh họa như hình dưới đây.

![](./images/complex-relation.svg)

## Tính chất và phép toán

### Ý nghĩa hình học

Ta đã biết các số có dạng tương tự như $a+b\mathrm{i}$ được gọi là số phức, đồng thời đã đưa ra định nghĩa và phân loại; ta cũng có thể khai thác thêm các tính chất sâu hơn.

Ta đã đặt tất cả các số thực lên trục số và nhận thấy có sự tương ứng một-một giữa các điểm trên trục số và các số thực. Ta xem xét xử lý tương tự đối với số phức.

Trước hết ta định nghĩa **hai số phức bằng nhau**: hai số phức $z_1=a+b\mathrm{i},z_2=c+d\mathrm{i}$ bằng nhau khi và chỉ khi $a=c$ và $b=d$.

Định nghĩa như vậy là hết sức tự nhiên, ở đây không giải thích thêm.

Nói cách khác, ta có thể dùng một cặp số thực có thứ tự duy nhất $(a,b)$ để biểu diễn một số phức $z=a+b\mathrm{i}$. Liên hệ với hệ tọa độ vuông góc trên mặt phẳng, có thể thấy **tập số phức tương ứng một-một với tập hợp các điểm trong hệ tọa độ vuông góc trên mặt phẳng**. Vậy là ta đã tìm ra một ý nghĩa hình học của số phức.

Khi đó, hệ tọa độ vuông góc này không còn bình thường nữa, vì mỗi điểm trong hệ tọa độ mang một ý nghĩa đặc biệt — biểu diễn một số phức, nên ta gọi hệ tọa độ vuông góc như vậy là **mặt phẳng phức**, trục $x$ gọi là **trục thực**, trục $y$ gọi là **trục ảo**. Ta nói sâu hơn: **tập số phức tương ứng một-một với tập hợp tất cả các điểm nằm trong mặt phẳng phức**.

Liên hệ với kiến thức vector phẳng đã học, ta thấy biểu diễn tọa độ của một vector cũng là một cặp số thực có thứ tự $(a,b)$. Rõ ràng, số phức $z=a+b\mathrm{i}$ ứng với điểm $Z(a,b)$ trong mặt phẳng phức, thì nó cũng ứng với vector phẳng $\overrightarrow{OZ}=(a,b)$. Từ đó ta lại tìm ra một ý nghĩa hình học khác của số phức: **tập số phức tương ứng một-một với tập hợp các vector trong mặt phẳng phức (số thực $0$ ứng với vector không)**.

Do đó, ta chuyển kiến thức từ vector sang số phức, định nghĩa **module của số phức** chính là độ dài (module) của vector tương ứng với số phức đó. Module của số phức $z=a+b\mathrm{i}$ là $|z|=\sqrt{a^2+b^2}$.

Vì vậy để thuận tiện, ta thường gọi số phức $z=a+b\mathrm{i}$ là điểm $Z$ hoặc vector $\overrightarrow {OZ}$, và quy ước các vector bằng nhau biểu diễn cùng một số phức.

Hơn nữa từ kiến thức về vector, ta thấy các số ảo không thể so sánh lớn nhỏ (nhưng các số thực thì có thể).

### Phép cộng và phép trừ

Với hai số phức $z_1=a+b\mathrm{i},z_2=c+d\mathrm{i}$, quy tắc cộng được định nghĩa như sau:

$$
z_1+z_2=(a+c)+(b+d)\mathrm{i}
$$

Rất rõ ràng, tổng của hai số phức vẫn là một số phức.

Xét phép cộng vector, ta thấy phép cộng số phức tuân theo quy tắc cộng vector, điều này cũng chứng minh tính đúng đắn của ý nghĩa hình học của số phức.

Tương tự có thể kiểm chứng, phép cộng số phức thỏa mãn **tính chất giao hoán** và **tính chất kết hợp**. Tức là:

$$
\begin{aligned}
z_1+z_2&=z_2+z_1\\
(z_1+z_2)+z_3&=z_1+(z_2+z_3)
\end{aligned}
$$

Phép trừ là phép toán ngược của phép cộng, do đó có thể suy ra quy tắc trừ dựa trên quy tắc cộng và định nghĩa hai số phức bằng nhau:

$$
z_1-z_2=(a-c)+(b-d)\mathrm{i}
$$

Điều này cũng phù hợp với phép trừ vector.

### Phép nhân, phép chia và số phức liên hợp

Với hai số phức $z_1=a+b\mathrm{i},z_2=c+d\mathrm{i}$, quy tắc nhân được định nghĩa như sau:

$$
\begin{aligned}
z_1z_2&=(a+b\mathrm{i})(c+d\mathrm{i})\\
&=ac+bc\mathrm{i}+ad\mathrm{i}+bd\mathrm{i}^2\\
&=(ac-bd)+(bc+ad)\mathrm{i}
\end{aligned}
$$

Có thể thấy, nhân hai số phức tương tự như nhân hai đa thức, chỉ cần thay $\mathrm{i}^2$ bằng $-1$, rồi gộp riêng phần thực và phần ảo là được.

Phép nhân số phức có hình thức tương tự tích có hướng/tích vector.

Dễ thấy phép nhân số phức thỏa mãn **tính chất giao hoán**, **tính chất kết hợp** và **tính chất phân phối đối với phép cộng**, tức là:

-   $z_1z_2=z_2z_1$
-   $(z_1z_2)z_3=z_1(z_2z_3)$
-   $z_1(z_2+z_3)=z_1z_2+z_1z_3$

Vì số phức cũng thỏa mãn các tính chất phép toán này, các **hằng đẳng thức phép nhân trong trường số thực cũng áp dụng được trong trường số phức**.

Phép chia là phép toán ngược của phép nhân, ta có thể suy diễn như sau:

$$
\begin{aligned}
\frac{a+b\mathrm{i}}{c+d\mathrm{i}}&=\frac{(a+b\mathrm{i})(c-d\mathrm{i})}{(c+d\mathrm{i})(c-d\mathrm{i})}\\
&=\frac{ac+bd}{c^2+d^2}+\frac{bc-ad}{c^2+d^2}\mathrm{i} &(c+d\mathrm{i}\not =0)
\end{aligned}
$$

Vì vector không có phép chia nên ở đây không bàn về mối quan hệ với vector.

Để thực hóa mẫu số, ta đã nhân thêm $c-d\mathrm{i}$, biểu thức này rất có ý nghĩa.

Với số phức $z=a+b\mathrm{i}$, ta gọi $a-b\mathrm{i}$ là **số phức liên hợp** của $z$, thường ký hiệu là $\bar z$. Nếu hai số phức là liên hợp của nhau, thì chúng **đối xứng nhau qua trục thực**.

Với các số phức $z,w$, số phức liên hợp có các tính chất sau:

-   $z\cdot\bar{z}=|z|^2$
-   $\overline{\overline{z}}=z$
-   $\operatorname{Re}(z)=\dfrac{z+\bar{z}}{2}$, $\operatorname{Im}(z)=\dfrac{z-\bar{z}}{2\mathrm{i}}$
-   $\overline{z\pm w}=\bar{z}\pm\bar{w}$
-   $\overline{zw}=\bar{z}\bar{w}$
-   $\overline{z/w}=\bar{z}/\bar{w}$

### Argument và argument chính

Nếu đặt đơn vị thực $1$ làm chiều dương nằm ngang, đơn vị ảo $\mathrm{i}$ làm chiều dương thẳng đứng, ta thu được mặt phẳng phức dưới góc nhìn tọa độ vuông góc.

Để biểu diễn vị trí của số phức $z$, cũng có thể xác định nhờ tọa độ cực $(r, \theta)$. Ở trên đã đề cập $r$ là module của số phức $z$.

Góc $\theta$ tính từ chiều dương trục thực đến vector ứng với số phức **khác không** $z=x+\mathrm{i}y$ thỏa mãn hệ thức:

$$
\tan \theta=\frac{y}{x}
$$

được gọi là **argument** (góc cực) của số phức $z$, ký hiệu là:

$$
\theta= \arg z
$$

Mọi số phức **khác không** $z$ đều có vô số argument, do đó $\arg z$ thực chất là một tập hợp. Nhờ ký hiệu viết hoa chữ cái đầu $\operatorname{Arg} z$ để biểu diễn **một giá trị xác định trong số đó**, thỏa mãn điều kiện:

$$
-\pi<\operatorname{Arg} z \le \pi
$$

Ta gọi $\operatorname{Arg} z$ là **argument chính** (principal argument). Argument là argument chính cộng thêm một số nguyên lần (có thể bằng không hoặc nguyên âm) $2k\pi$, tức là $\arg z = \{\operatorname{Arg} z + 2k\pi \mid k\in \mathbf Z\}$.

Lưu ý, tổng của hai argument chính chưa chắc vẫn là argument chính, nhưng tổng của hai argument chắc chắn vẫn là một argument hợp lệ.

Tập hợp các số phức có module nhỏ hơn $1$ tạo thành hình trên mặt phẳng phức gọi là **đường tròn đơn vị** (hay đĩa đơn vị). Số phức có module bằng $1$ gọi là **số phức đơn vị**, hình tạo bởi toàn bộ các số phức đơn vị trên mặt phẳng phức gọi là **chu vi đường tròn đơn vị**. Trong trường hợp không gây nhầm lẫn, đôi khi chu vi đường tròn đơn vị cũng được gọi tắt là đường tròn đơn vị.

Dưới góc nhìn tọa độ cực, phép nhân và phép chia số phức trở nên rất đơn giản. Nhân hai số phức: nhân các module, cộng các argument. Chia hai số phức: chia các module, trừ các argument.

### Công thức Euler

???+ note "Công thức Euler (Euler's formula)[^ref1]"
    Với mọi số thực $x$, ta có
    
    $$
    \mathrm{e}^{\mathrm{i}x}=\cos x+\mathrm{i}\sin x
    $$
    
    Sau khi bổ sung định nghĩa của [hàm số mũ phức và hàm lượng giác phức](#hàm-số-mũ-và-hàm-lượng-giác), công thức này có thể mở rộng cho mọi số phức.

### Hàm số mũ và hàm lượng giác

Đối với số phức $z=x+\mathrm{i}y$, hàm số $f(z)=\mathrm{e}^x(\cos y+\mathrm{i}\sin y)$ thỏa mãn $f(z_1+z_2)=f(z_1)f(z_2)$. Từ đó đưa ra định nghĩa **hàm số mũ phức**:

$$
\exp z=\mathrm{e}^x(\cos y+\mathrm{i}\sin y)
$$

Hàm số mũ phức trên tập số thực hoàn toàn nhất quán với định nghĩa hàm số mũ thực. Trên mặt phẳng phức có các tính chất:

-   Module luôn dương: $|\exp z|=\exp x>0$.
-   Argument: $\arg(\exp z)=\{y + 2k\pi \mid k\in\mathbf Z\}$.
-   Định lý cộng: $\exp (z_1+z_2)=\exp (z_1)\exp (z_2)$.
-   Tính tuần hoàn: $\exp z$ là hàm tuần hoàn với chu kỳ cơ sở $2\pi \mathrm{i}$. Nếu mọi chu kỳ của một hàm $f(z)$ đều là bội nguyên của một chu kỳ nào đó, ta gọi chu kỳ đó là **chu kỳ cơ sở**.

Định nghĩa **hàm lượng giác phức** (cũng gọi tắt là **hàm lượng giác**) như sau:

$$
\cos z=\frac{\exp (\mathrm{i}z)+\exp (-\mathrm{i}z)}{2}
$$

$$
\sin z=\frac{\exp (\mathrm{i}z)-\exp (-\mathrm{i}z)}{2\mathrm{i}}
$$

Nếu lấy $z\in\mathbf{R}$, thì theo [Công thức Euler](#công-thức-euler) ta có:

$$
\cos z=\operatorname{Re}\left(\mathrm{e}^{\mathrm{i}z}\right)
$$

$$
\sin z=\operatorname{Im}\left(\mathrm{e}^{\mathrm{i}z}\right)
$$

Hàm lượng giác phức trên tập số thực hoàn toàn nhất quán với định nghĩa hàm lượng giác thực. Trên mặt phẳng phức có các tính chất:

-   Tính chẵn lẻ: hàm sin là hàm lẻ, hàm cos là hàm chẵn.
-   Hằng đẳng thức lượng giác: các hằng đẳng thức lượng giác thông thường đều đúng, ví dụ tổng bình phương bằng $1$, hoặc công thức cộng trừ góc, v.v.
-   Tính tuần hoàn: hàm sin và cos có chu kỳ cơ sở là $2\pi$.
-   Nghiệm (điểm không): toàn bộ các nghiệm của hàm sin thực và cos thực tạo thành toàn bộ các nghiệm của hàm sin phức và cos phức. Sự mở rộng này không sinh thêm nghiệm mới nào.
-   Tính không bị chặn của module: hàm sin phức và cos phức có độ dài module lớn hơn bất kỳ số dương cho trước nào, không còn bị giới hạn trong phạm vi $1$ như hàm sin thực và cos thực nữa.

## Ba dạng biểu diễn của số phức

Nhờ góc nhìn hệ tọa độ vuông góc và góc nhìn hệ tọa độ cực, có thể viết ra ba dạng của số phức.

**Dạng đại số** của số phức dùng để biểu diễn số phức bất kỳ.

$$
z=x+y\mathrm{i}
$$

Dạng đại số tiện cho việc tính bốn phép toán cộng, trừ, nhân, chia số phức.

**Dạng lượng giác** và **dạng mũ** của số phức dùng để biểu diễn số phức khác không.

$$
z=r(\cos \theta +\mathrm{i}\sin \theta)=r \exp (\mathrm{i}\theta)
$$

Hai dạng này tương đối thuận tiện để tính hai phép toán nhân, chia và các phép toán tiếp theo. Nếu chỉ dùng các hàm đã gặp ở bậc THPT, có thể dùng dạng lượng giác. Nếu đã đưa vào hàm số mũ phức, viết dưới dạng mũ tương đương sẽ thuận tiện hơn nữa.

## Căn đơn vị

Xét nghiệm của phương trình $x^n=1$ trên tập số phức. Rõ ràng có $n$ nghiệm như vậy, ta gọi $n$ nghiệm này đều là **căn (phức) bậc $n$ của đơn vị** ($n$-th root of unity). Theo kiến thức về mặt phẳng phức, các căn bậc $n$ của đơn vị chia đường tròn đơn vị thành $n$ phần bằng nhau.

Đặt $\omega_n=\exp\dfrac{2\pi \mathrm{i}}{n}$ (tức số phức đơn vị có argument là $2\pi/n$), khi đó tập nghiệm của $x^n=1$ được biểu diễn là $\{\omega_n^k\mid k=0,1\cdots,n-1\}$, trong đó,

$$
w_n^k = \exp\dfrac{2\pi k \mathrm{i}}{n} = \cos\dfrac{2\pi k}{n} + \mathrm{i}\sin\dfrac{2\pi k}{n}.
$$

Nếu không nói gì thêm, trong cách diễn đạt thông thường, căn bậc $n$ của đơn vị chỉ nghiệm đầu tiên tính từ $1$ theo chiều ngược kim đồng hồ, tức là $\omega_n$ nêu trên; các nghiệm khác đều có thể biểu diễn bằng lũy thừa của $\omega_n$.

???+ tip "Tại sao khi nhắc đến căn bậc $n$ của đơn vị, thường chỉ đích danh nghiệm đầu tiên?"
    Chủ yếu là để thuận tiện khi áp dụng. Mọi căn bậc $n$ của đơn vị đều có thể biểu diễn thành lũy thừa của căn bậc $n$ của đơn vị đầu tiên $\omega_n$; hơn nữa, với mọi $k < n$, số phức $\omega_n$ đều không phải là căn bậc $k$ của đơn vị.

### Căn nguyên thủy của đơn vị

Thực tế, trong các căn bậc $n$ của đơn vị không chỉ có mình $\omega_n$ thỏa mãn tính chất tương tự. Ta gọi các phần tử trong tập hợp

$$
\{\omega_n^k\mid 0\le k<n,~\gcd(n,k)=1\}
$$

là **căn nguyên thủy bậc $n$ của đơn vị** ($n$-th primitive root of unity). Theo biểu thức trên, có tất cả $\varphi(n)$ căn nguyên thủy bậc $n$ của đơn vị, trong đó $\varphi(n)$ là [hàm phi Euler](./number-theory/euler-totient.md).

Mọi căn nguyên thủy của đơn vị $\omega$ đều có tính chất giống như $\omega_n$ ở trên: với mọi $0<k<n$, lũy thừa bậc $k$ của $\omega$ khác $1$, tức là $\omega$ không phải là căn bậc $k$ của đơn vị. Do đó, nhờ bất kỳ một căn nguyên thủy của đơn vị nào, ta đều có thể sinh ra toàn bộ các căn của đơn vị.

Để hiểu cấu trúc của căn nguyên thủy bậc $n$ của đơn vị, cần xét tính chất sau của căn đơn vị:

???+ note "Tính chất"
    Với các số nguyên $n$ và $k$, đặt $d=\gcd(n,k)$, ta có $\omega_n^k = \omega_{n/d}^{k/d}$.

??? note "Chứng minh"
    Tính trực tiếp ta thấy
    
    $$
    w_n^k = \exp\dfrac{2\pi k\mathrm{i}}{n} = \exp\dfrac{2\pi (k/d)\mathrm{i}}{n/d} = \omega_{n/d}^{k/d}.
    $$

Điều này cho thấy, hễ $\gcd(n,k)\neq 1$ thì $\omega_n^k$ chắc chắn là căn (nguyên thủy) bậc $\dfrac{n}{\gcd(n,k)}$ của đơn vị. Do đó, căn đơn vị $\omega_n^k$ thỏa mãn tính chất đã nêu ở trên chắc chắn phải thỏa mãn $\gcd(n,k)=1$. Đây chính là lý do căn nguyên thủy của đơn vị có định nghĩa như trên.

Ngoài ra, như một hệ quả đơn giản của những phân tích này, ta có:

???+ note "Định lý"
    Khi $k$ duyệt qua các ước của $n$, tất cả các căn nguyên thủy bậc $k$ của đơn vị tạo thành một phân hoạch của các căn bậc $n$ của đơn vị. Hơn nữa, với $\ell\perp n$, ánh xạ $x\mapsto x^\ell$ cho một song ánh giữa các căn bậc $n$ của đơn vị và bảo toàn phân hoạch nói trên: nó ánh xạ các căn nguyên thủy bậc $k\mid n$ của đơn vị vẫn vào các căn nguyên thủy bậc $k$ của đơn vị.

Mặc dù căn nguyên thủy của đơn vị có nhiều lựa chọn, nhưng vì nghiệm đầu tiên $\omega_n$ có dạng đơn giản nhất nên trong lập trình thi đấu $\omega_n$ vẫn được dùng phổ biến nhất. Đối với một số tình huống, để nâng cao hiệu suất tính toán, cũng có thể cân nhắc dùng [căn nguyên thủy của đơn vị](./number-theory/residue.md#căn-đơn-vị) theo một modulo nào đó để thay thế cho $\omega_n$ trong trường số phức.

## Số phức trong ngôn ngữ lập trình

### Số phức trong C

Trong chuẩn C99, có tệp tiêu đề `<complex.h>`.

Trong tệp tiêu đề `<complex.h>`, cung cấp ba kiểu dữ liệu là `double complex`, `float complex` và `long double complex`.

Các toán tử số học '+', '-', '\*' và '/' có thể dùng tùy ý khi trộn lẫn số thực dấu phẩy động và số phức. Khi một trong hai vế của biểu thức là số phức, kết quả tính toán là số phức.

Tệp tiêu đề `<complex.h>` cung cấp đơn vị ảo `I`; khi nhúng tệp tiêu đề này, chữ cái viết hoa `I` không thể dùng làm tên biến.

Đối với một số phức đơn lẻ, `<complex.h>` cung cấp một số thao tác: hàm `creal` dùng để trích xuất phần thực, hàm `cimag` dùng để trích xuất phần ảo, hàm `cabs` dùng để tính module, hàm `carg` dùng để tính argument chính.

Tất cả các hàm tùy theo kiểu dữ liệu khác nhau đều có ba phiên bản. Ví dụ hàm `creal` có ba hàm là `creal`, `crealf`, `creall`, dùng để xử lý ba kiểu tương ứng là `double`, `float` và `long double`. Hàm không có hậu tố ở cuối mặc định xử lý kiểu `double`. Mọi hàm dưới đây đều tuân theo quy luật này và không giải thích riêng nữa.

Giá trị trả về của các hàm này đều là số thực dấu phẩy động thông thường. Có thể gán trực tiếp một số thực dấu phẩy động thông thường cho số phức, nhưng không thể gán trực tiếp số phức cho số thực dấu phẩy động, mà cần dùng các thao tác trích xuất kể trên.

Hàm `conj` dùng để tính số phức liên hợp, giá trị trả về là số phức.

Hàm `cexp` tính lũy thừa phức, `clog` tính giá trị chính của logarit, `csin` tính sin, `ccos` tính cos, `ctan` tính tan.

Hàm `cpow` tính hàm lũy thừa, `csqrt` tính căn bậc hai, `casin` tính arcsin, `cacos` tính arccos, `catan` tính arctan. Toàn bộ các hàm này đều tính giá trị chính của hàm đa trị.

### Số phức trong C++

Tệp `<ctype.h>` trong C khi sang C++ sẽ biến thành `<cctype>`, hầu hết các tệp tiêu đề đều tuân theo quy luật đặt tên này.

Tuy nhiên, `<complex.h>` không tuân theo; C++ không có tệp tiêu đề `<ccomplex>`. Số phức của C++ dùng trực tiếp `<complex>`, và những gì chứa bên trong hoàn toàn khác với C.

Điều này rất thú vị. Nguyên nhân là vì ngay từ phiên bản đầu tiên của C++ là C++98 đã có `<complex>`, còn ngôn ngữ C đến C99 mới bổ sung.

Trong C++, định nghĩa kiểu số phức sử dụng `complex<float>`, `complex<double>` và `complex<long double>`. Nhờ tính đa hình của lập trình hướng đối tượng, tên các hàm dưới đây đều là duy nhất, không cần hậu tố f hay l.

Một đối tượng số phức sở hữu các hàm thành viên `real` và `imag`, có thể truy cập phần thực và phần ảo.

Một đối tượng số phức có các hàm không phải thành viên `real`, `imag`, `abs`, `arg`, trả về phần thực, phần ảo, module và argument.

Một đối tượng số phức còn có các hàm không phải thành viên: `norm` là bình phương module, `conj` là số phức liên hợp.

Một đối tượng số phức còn có các hàm không phải thành viên `exp`, `log` (giá trị chính của logarit cơ số $\mathrm{e}$), `log10` (giá trị chính của logarit cơ số 10, trong C không có), `pow`, `sqrt`, `sin`, `cos`, `tan`, ý nghĩa giống với ý nghĩa trong C.

Từ phiên bản C++14 trở về sau, đã định nghĩa [toán tử literal `std::literals::complex_literals::""if, ""i, ""il`](https://zh.cppreference.com/w/cpp/numeric/complex/operator%2522%2522i.html). Ví dụ nhập `100if`, `100i` và `100il`, cả ba sẽ lần lượt trả về `std::complex<float>{0.0f, 100.0f}`, `std::complex<double>{0.0, 100.0}` và `std::complex<long double>{0.0l, 100.0l}`. Nhờ đó có thể viết một cách thuận tiện các khai báo số phức có dạng như `auto z = 4.0 + 3i`.

## Tài liệu tham khảo và liên kết

-   [Complex number - Wikipedia](https://en.wikipedia.org/wiki/Complex_number)
-   [Euler's formula - Wikipedia](https://en.wikipedia.org/wiki/Euler's_formula)
-   [Complex number arithmetic - cppreference.com](https://en.cppreference.com/w/c/numeric/complex)
-   [std::complex - cppreference.com](https://en.cppreference.com/w/cpp/numeric/complex)

[^ref1]: Để tìm hiểu thêm về công thức Euler, có thể tham khảo hai video: [Công thức Euler và lý thuyết nhóm sơ cấp](https://www.bilibili.com/video/BV1fx41187tZ), [Khái luận phương trình vi phân - Chương 5: Hiểu $\mathrm{e}^{\mathrm{i}\pi}$ trong 3.14 phút](https://www.bilibili.com/video/BV1G4411D7kZ).
