Bài viết này giới thiệu ngắn gọn các khái niệm liên quan đến trường bậc hai. Hai ví dụ quan trọng gắn liền với nó là số nguyên Gauss và số nguyên Eisenstein, chúng có thể được sử dụng để giải quyết một số bài toán lý thuyết số.

## Khái niệm cơ bản

Mục này trước hết giới thiệu một loạt các khái niệm cơ bản. Trường bậc hai và vành số nguyên bậc hai đều là các trường hợp riêng của các khái niệm tổng quát hơn là mở rộng trường đại số và vành số nguyên đại số, do đó hầu như mọi định nghĩa và kết luận trong mục này đều có thể được mở rộng một cách thích hợp sang trường hợp tổng quát. Thảo luận trong mục này sẽ giới hạn trong trường hợp riêng là trường bậc hai mà không đưa vào quá nhiều nội dung của lý thuyết số đại số.

### Trường bậc hai

Các phần tử của trường bậc hai đều là các số đại số bậc hai.

**Số đại số bậc hai** (quadratic algebraic number) là số phức có thể biểu diễn dưới dạng nghiệm của một phương trình bậc hai một ẩn với hệ số nguyên. Từ công thức nghiệm của phương trình bậc hai một ẩn, mọi số đại số bậc hai đều có thể biểu diễn dưới dạng

$$
a+b\sqrt{d}
$$

trong đó $a$ và $b$ là các số hữu tỉ, còn $d$ là số nguyên không chứa ước chính phương. Mọi số có dạng này cũng đều là số đại số bậc hai. Số đại số bậc hai có thể chia thành số hữu tỉ và **số vô tỉ bậc hai** (quadratic irrational number). Rõ ràng, cách biểu diễn một số vô tỉ bậc hai dưới dạng trên là duy nhất.

Với mọi số nguyên không chứa ước chính phương $d\neq 0,1$, ta đều có thể kiểm chứng tập hợp $\mathbf Q(\sqrt{d})=\{a+b\sqrt{d}:a,b\in\mathbf Q\}$ đóng đối với phép cộng, trừ, nhân, chia. Vì tập hợp đóng đối với bốn phép toán số học được gọi là [trường](../algebra/basic.md#trường), nên tập hợp $\mathbf Q(\sqrt{d})$ được gọi là **trường bậc hai** (quadratic field). Mỗi trường bậc hai đều chứa toàn bộ các số hữu tỉ, do đó chúng đều là [mở rộng bậc hai](../algebra/field-theory.md#mở-rộng-trường) của trường số hữu tỉ $\mathbf Q$. Khi $d>0$, mọi số trong trường bậc hai $\mathbf Q(\sqrt{d})$ đều là số thực, lúc này $\mathbf Q(\sqrt{d})$ được gọi là trường bậc hai thực; khi $d<0$, mọi số trong trường bậc hai ngoại trừ số hữu tỉ đều không phải là số thực, lúc này $\mathbf Q(\sqrt{d})$ được gọi là trường bậc hai ảo.

### Liên hợp và chuẩn

**Liên hợp** (conjugate) của số vô tỉ bậc hai $a+b\sqrt{d}$ được định nghĩa là $a-b\sqrt{d}$. Hai số vô tỉ bậc hai liên hợp là hai nghiệm phân biệt của cùng một phương trình bậc hai hệ số nguyên. Trong trường bậc hai thực, liên hợp của số vô tỉ bậc hai không trùng với liên hợp phức của nó; trong trường bậc hai ảo, liên hợp của số vô tỉ bậc hai chính là liên hợp phức của nó. Cuối cùng, liên hợp của số hữu tỉ được quy ước là chính nó. Như vậy khái niệm liên hợp đã được định nghĩa cho toàn bộ các số đại số bậc hai.

Trong một trường bậc hai bất kỳ, các đẳng thức sinh ra từ bốn phép toán cộng, trừ, nhân, chia không thể phân biệt quan hệ liên hợp. Nghĩa là, trong một đẳng thức nếu thay mỗi số bằng liên hợp của nó, tức là đổi dấu mọi căn bậc hai, thì đẳng thức vẫn đúng.

Sử dụng phép liên hợp, ta có thể xây dựng một số ánh xạ từ số đại số bậc hai vào số hữu tỉ, giúp chuyển việc khảo sát số đại số bậc hai về việc khảo sát số hữu tỉ. Đơn giản nhất là **vết** (trace) của số đại số bậc hai $\alpha$, tức tổng của một số với liên hợp của nó, ký hiệu là $\operatorname{tr}(\alpha)$. Vì thực chất đây chỉ là $2$ lần phần hữu tỉ của nó nên không cung cấp nhiều thông tin.

Hữu ích hơn nhiều là chuẩn của số đại số bậc hai. Tích của một số đại số bậc hai với liên hợp của nó được gọi là **chuẩn** (norm) của nó:

$$
N(a+b\sqrt{d})=a^2-db^2
$$

Rõ ràng, trong trường bậc hai ảo, khái niệm chuẩn trùng với khái niệm bình phương môđun của số phức; tuy nhiên, trong trường bậc hai thực hai khái niệm này không trùng nhau.

Chuẩn có những tính chất rất tốt. Thứ nhất, vì $d$ không chứa ước chính phương nên không thể là số chính phương, do đó chỉ có $0$ mới có chuẩn bằng $0$. Thứ hai, chuẩn bảo toàn phép nhân và phép chia:

$$
N(a_1+b_1\sqrt{d})N(a_2+b_2\sqrt{d})=N((a_1+b_1\sqrt{d})(a_2+b_2\sqrt{d})),
$$

$$
\frac{N(a_1+b_1\sqrt{d})}{N(a_2+b_2\sqrt{d})}=N\left(\frac{a_1+b_1\sqrt{d}}{a_2+b_2\sqrt{d}}\right).
$$

Ngoài ra, nghịch đảo của một số đại số bậc hai chính là tỉ số giữa liên hợp và chuẩn của nó:

$$
\dfrac{1}{a+b\sqrt{d}}=\frac{a-b\sqrt{d}}{N(a+b\sqrt{d})}.
$$

Áp dụng định lý Vieta, ta thấy số đại số bậc hai $\alpha$ thực chất là nghiệm của phương trình

$$
x^2-\operatorname{tr}(\alpha)x+N(\alpha)=0.
$$

Biệt thức của phương trình này cũng được gọi là **biệt thức** (discriminant) của số đại số bậc hai đó, ký hiệu là $\operatorname{disc}(\alpha)$, có giá trị bằng $4db^2$.

???+ note "Biểu diễn ma trận"
    Tương tự số phức, số đại số bậc hai cũng có thể biểu diễn bằng ma trận. Cho $d\neq 0,1$ là số nguyên không chứa ước chính phương và $a,b$ là các số hữu tỉ, khi đó $a+b\sqrt{d}$ có thể biểu diễn thành ma trận
    
    $$
    \begin{pmatrix}a & b \\ db & a\end{pmatrix}.
    $$
    
    Có thể kiểm chứng rằng kết quả của bốn phép toán cộng, trừ, nhân, chia trên ma trận này tương ứng với kết quả phép toán trên số đại số bậc hai. Vết và định thức của ma trận lần lượt tương ứng với vết và chuẩn của số đại số bậc hai, biệt thức của đa thức đặc trưng của ma trận chính là biệt thức của số đại số bậc hai. Ma trận phụ hợp của ma trận tương ứng với liên hợp của số đại số bậc hai.

### Vành số nguyên bậc hai

Một lớp đặc biệt trong các số đại số bậc hai là số nguyên bậc hai. **Số nguyên bậc hai** (quadratic integer) chỉ số phức có thể biểu diễn dưới dạng nghiệm của một phương trình bậc hai một ẩn hệ số nguyên có hệ số bậc hai bằng $1$. Điểm khác biệt duy nhất so với số đại số bậc hai chính là sự giới hạn đối với hệ số của số hạng bậc hai. Theo công thức nghiệm, hai nghiệm của phương trình bậc hai $x^2+px+q=0$ là

$$
\frac{-p\pm\sqrt{p^2-4q}}{2}.
$$

Nếu $p$ chẵn, tức $p=2k$, thì hai nghiệm có thể viết là $-k\pm\sqrt{k^2-q}$; nếu $p$ lẻ, tức $p=2k+1$, thì hai nghiệm có thể viết là $-k-\dfrac{1\pm\sqrt{4(k^2+k-q)+1}}{2}$. Từ hai trường hợp này có thể quy nạp ra rằng mọi số nguyên bậc hai trong $\mathbf Q(\sqrt{d})$ tất yếu có thể viết dưới dạng

$$
a+b\omega
$$

trong đó $a$ và $b$ là các số nguyên, còn

$$
\omega=\begin{cases}
\dfrac{1+\sqrt{d}}{2}, & d\equiv 1\pmod 4,\\
\sqrt{d}, & d\equiv 2,3\pmod 4.
\end{cases}
$$

Ngược lại, mọi số phức có dạng này đều là số nguyên bậc hai. Cách viết một số nguyên bậc hai không hữu tỉ dưới dạng này là duy nhất.

Tập hợp tất cả các số nguyên bậc hai trong trường bậc hai $\mathbf Q(\sqrt{d})$ được ký hiệu là $\mathbf Z[\omega]$. Vì tập hợp này đóng đối với phép cộng, trừ, nhân nên nó còn được gọi là **vành số nguyên bậc hai** (quadratic integer ring). Các số hữu tỉ nằm trong vành số nguyên bậc hai chính là toàn bộ các số nguyên. Nếu xét tập hợp tất cả các tỉ số của các số nguyên bậc hai trong $\mathbf Z[\omega]$, ta sẽ thu được trường bậc hai tương ứng $\mathbf Q(\sqrt{d})$.

Vết, chuẩn và biệt thức của số nguyên bậc hai đều là số nguyên. Giá trị có trị tuyệt đối nhỏ nhất trong các biệt thức của mọi số vô tỉ bậc hai thuộc vành số nguyên bậc hai $\mathbf Z[\omega]$ cũng được gọi là biệt thức của trường bậc hai tương ứng $\mathbf Q(\sqrt{d})$. Khi $d\equiv 1\pmod 4$, biệt thức là $d$; khi $d\equiv 2,3\pmod 4$, biệt thức là $4d$.

### Chia hết, liên kết và đơn vị

Tương tự như số nguyên, đối với số nguyên bậc hai ta cũng có thể xây dựng lý thuyết chia hết. Tất nhiên, mọi thảo luận phải được tiến hành trong cùng một vành số nguyên bậc hai.

Với hai số nguyên bậc hai $\alpha$ và $\beta$ trong vành số nguyên bậc hai $\mathbf Z[\omega]$, nếu tồn tại số nguyên bậc hai $\gamma$ trong cùng vành sao cho $\beta=\alpha\gamma$, ta nói $\alpha$ chia hết $\beta$, ký hiệu là $\alpha\mid\beta$. Quan hệ chia hết là một quan hệ [tiền thứ tự](../order-theory.md#quan-hệ-hai-ngôi) trên vành số nguyên bậc hai. Nếu đồng thời có $\alpha\mid\beta$ và $\beta\mid\alpha$, thì khi nghiên cứu lý thuyết chia hết có thể coi $\alpha$ và $\beta$ là cùng một số, chúng được gọi là **liên kết** (associate). Quan hệ liên kết là một quan hệ tương đương trên vành số nguyên bậc hai.

Liên hệ với lý thuyết chia hết của số nguyên, quan hệ liên kết chính là hai số đối nhau. Trong lý thuyết chia hết số nguyên thường chỉ cần xét số tự nhiên mà không cần khảo sát trường hợp số âm. Đối với số nguyên bậc hai, quan hệ liên kết có thể phức tạp hơn. Nếu hai số nguyên bậc hai $\alpha$ và $\beta$ liên kết với nhau, thì tồn tại các số nguyên bậc hai $\gamma$ và $\delta$ sao cho $\beta=\alpha\gamma$ và $\alpha=\beta\delta$. Do đó, tỉ số $\gamma$ giữa $\beta$ và $\alpha$ tất yếu là một số nguyên bậc hai đặc biệt, tức tồn tại số nguyên bậc hai $\delta$ sao cho $\gamma\delta=1$. Số nguyên bậc hai $\gamma$ như vậy được gọi là **đơn vị** (unit), hay còn gọi là phần tử khả nghịch. Hai số nguyên bậc hai liên kết với nhau khi và chỉ khi tỉ số của chúng là một đơn vị. Vì vậy, để hiểu quan hệ liên kết trên vành số nguyên bậc hai, cần phải hiểu cấu trúc các đơn vị của nó.

Vì chuẩn bảo toàn phép nhân và chuẩn của số nguyên bậc hai luôn là số nguyên, nên nhờ chuẩn ta có thể chuyển quan hệ chia hết của số nguyên bậc hai về quan hệ chia hết của số nguyên. Nghĩa là, nếu $\alpha\mid\beta$, thì tất yếu có $N(\alpha)\mid N(\beta)$. Tương tự, số nguyên bậc hai $\alpha$ là đơn vị khi và chỉ khi chuẩn của nó $N(\alpha)=\pm 1$. Do đó, để tìm tất cả các đơn vị trong vành số nguyên bậc hai $\mathbf Z[\omega]$, ta chỉ cần giải phương trình vô định:

$$
N(a+b\omega)=\pm 1,
$$

trong đó biểu thức của chuẩn là

$$
N(a+b\omega)=\begin{cases}
a^2+ab+\dfrac{1-d}{4}b^2, & d\equiv 1\pmod 4,\\
a^2-db^2, & d\equiv 2,3\pmod 4.
\end{cases}
$$

Đối với vành số nguyên bậc hai ảo, tức khi $d<0$, vì chuẩn tất yếu là số nguyên không âm, dễ dàng kiểm chứng với mọi số âm không chứa ước chính phương $d\neq -1,-3$, phương trình chỉ có nghiệm $(a,b)=(\pm 1,0)$, nghĩa là ngoài $\mathbf Z[\sqrt{-1}]$ và $\mathbf Z[\frac{1+\sqrt{-3}}{2}]$, các đơn vị của vành số nguyên bậc hai ảo chỉ có $\pm 1$. Ký hiệu $\mathrm{i}=\sqrt{-1}$, thì vành số nguyên bậc hai $\mathbf Z[\mathrm{i}]$ còn được gọi là vành số nguyên Gauss, tập hợp các đơn vị của nó là $\{\pm 1,\pm\mathrm{i}\}$. Ký hiệu $\omega=\frac{1+\sqrt{-3}}{2}$, thì vành số nguyên bậc hai $\mathbf Z[\omega]$ còn được gọi là vành số nguyên Eisenstein, tập hợp các đơn vị của nó là $\{\pm 1,\pm\omega,\pm\omega^2\}$.

Đối với vành số nguyên bậc hai thực, tức khi $d>0$, tình huống phức tạp hơn và có thể quy về việc khảo sát [phương trình Pell](./pell-equation.md) tương ứng. Từ các kết luận liên quan đến phương trình Pell, tập hợp toàn bộ các đơn vị lúc này có thể viết là $\{\pm u^k:k\in\mathbf Z\}$, trong đó $u$ được gọi là **đơn vị cơ bản** (fundamental unit). Đơn vị cơ bản có thể tìm được bằng cách giải phương trình Pell tương ứng. Đơn vị cơ bản không phải là duy nhất: nếu $u$ là một đơn vị cơ bản, thì liên hợp $\bar u$ cũng như $-u$ và $-\bar u$ đều là đơn vị cơ bản.

Cấu trúc đơn vị của vành số nguyên bậc hai có thể mở rộng lên [vành số nguyên đại số](../algebra/field-theory.md#mở-rộng-đại-số) tổng quát. [Định lý đơn vị Dirichlet](https://en.wikipedia.org/wiki/Dirichlet%27s_unit_theorem) trong lý thuyết số đại số chỉ ra rằng toàn bộ các đơn vị của mọi vành số nguyên đại số đều tạo thành một [nhóm Abel hữu hạn sinh](../algebra/group-theory.md#nhóm-abel-hữu-hạn-sinh), đồng thời định lý này cũng cho biết hạng của nhóm đó.

Các nội dung trong lý thuyết chia hết số nguyên như ước chung lớn nhất, phép chia có dư, định lý Bezout, định lý phân tích duy nhất,... đều có thể mở rộng sang một phần hoặc toàn bộ các vành số nguyên bậc hai. Việc có thể thực hiện sự mở rộng như vậy trên một vành số nguyên bậc hai nào đó thực chất phản ánh tính chất của vành số nguyên bậc hai ấy có đủ gần với vành số nguyên hay không. Không phải mọi vành số nguyên bậc hai đều thỏa mãn định lý phân tích duy nhất; trong số các vành số nguyên bậc hai thỏa mãn định lý phân tích duy nhất, cũng chỉ có một phần cho phép thực hiện phép chia có dư. Để tìm hiểu kỹ hơn về phần này, bạn đọc có thể tham khảo mục [vành số nguyên bậc hai](../algebra/ring-theory.md#ví-dụ-vành-số-nguyên-bậc-hai) trong phần lý thuyết vành hoặc các sách chuyên khảo liên quan.

### Phân tích duy nhất

Định lý phân tích duy nhất của số nguyên nếu có thể mở rộng lên vành số nguyên bậc hai thì phải có dạng như sau: mỗi số nguyên bậc hai trong vành $\mathbf Z[\omega]$ đều có thể viết thành tích của một số phần tử bất khả quy, và cách phân tích này là duy nhất sai khác các phần tử liên kết và thứ tự. Trong đó [phần tử bất khả quy](../algebra/ring-theory.md#quan-hệ-chia-hết) chỉ số nguyên bậc hai không thể tiếp tục phân tích thành tích của các phần tử không phải đơn vị, tương tự như số nguyên tố trong định lý phân tích duy nhất của số nguyên. Như đã đề cập ở trên, không phải mọi vành số nguyên bậc hai đều thỏa mãn định lý phân tích duy nhất.

Ví dụ, trong $\mathbf Z[\sqrt{-5}]$ có phân tích $9=3\times 3=(2+\sqrt{-5})\times(2-\sqrt{-5})$, tuy nhiên $3$ và $2\pm\sqrt{-5}$ đều đã là phần tử bất khả quy, do đó cách phân tích không duy nhất. Để chứng minh ba số này đều là phần tử bất khả quy, có thể xét chuẩn của chúng: chuẩn của chúng đều là $9$, nếu chúng có thể phân tích thành tích của các phần tử không phải đơn vị, thì chuẩn của các nhân tử thu được chỉ có thể là $3$, nhưng trong $\mathbf Z[\sqrt{-5}]$ không có số nguyên bậc hai nào có chuẩn bằng $3$.

Nguyên nhân chính khiến định lý phân tích duy nhất không đúng trong các vành số nguyên bậc hai tổng quát là việc chỉ sử dụng các số nguyên bậc hai để phân tích là chưa đủ triệt để. Chẳng hạn cần phân tích tích $abcd$, nhưng các phần tử cơ bản được chọn chỉ có $\{ab,cd,ac,bd\}$ thì cách phân tích thu được đương nhiên không duy nhất; để có định lý phân tích duy nhất, bắt buộc phải xét sâu hơn tới $\{a,b,c,d\}$. Trong vành số nguyên bậc hai, cấu trúc mịn hơn số nguyên bậc hai chính là [ideal](../algebra/ring-theory.md#i-đê-an) của vành số nguyên bậc hai; ánh xạ số nguyên bậc hai vào ideal chính tương ứng của nó giúp nhúng lớp tương đương liên kết của nó vào tập hợp các ideal, do đó phép phân tích số nguyên chỉ là trường hợp riêng của phép phân tích ideal. Nếu xét sự phân tích các ideal trong vành số nguyên bậc hai, có thể chứng minh mọi ideal của vành số nguyên bậc hai đều phân tích được một cách duy nhất thành tích của một số ideal nguyên tố. Điều này cho thấy các vành số nguyên bậc hai đều là [miền Dedekind](https://en.wikipedia.org/wiki/Dedekind_domain). Tổng quát hơn, mọi vành số nguyên đại số đều là miền Dedekind.

Nếu một vành số nguyên bậc hai thỏa mãn định lý phân tích duy nhất, thì các ideal nguyên tố và các phần tử bất khả quy (theo nghĩa lớp tương đương liên kết) của nó tương ứng một-một, do đó với loại vành số nguyên bậc hai này, việc phân tích ideal thành các ideal nguyên tố tương đương với việc phân tích số nguyên bậc hai thành các phần tử bất khả quy. Hơn nữa, phần tử bất khả quy lúc này còn được gọi là [phần tử nguyên tố](../algebra/ring-theory.md#quan-hệ-chia-hết), nó tương đương với khái niệm số nguyên tố trong tập số nguyên. Thảo luận dưới đây sẽ sử dụng ideal nguyên tố và các khái niệm liên quan; bạn đọc chưa quen với khái niệm này có thể thay thế từng chữ một thành phần tử nguyên tố, thì các lập luận đó vẫn đúng trong trường hợp định lý phân tích duy nhất được thỏa mãn.

Để làm rõ hoàn toàn sự phân tích duy nhất trên một vành số nguyên bậc hai $\mathbf Z[\omega]$ tổng quát, cần biết có những ideal nguyên tố nào trong $\mathbf Z[\omega]$. Trước hết, mỗi ideal nguyên tố trong $\mathbf Z[\omega]$ đều chia hết (ideal chính của) chuẩn của nó. Phân tích chuẩn của nó trong tập số nguyên thành tích của các số nguyên tố, theo định lý phân tích duy nhất, ideal nguyên tố đó tất yếu phải chia hết (ideal chính của) một trong các ước nguyên tố này. Do đó, các ideal nguyên tố trong $\mathbf Z[\omega]$ chắc chắn thu được bằng cách tiếp tục phân tích các số nguyên tố trong tập số nguyên. Để liệt kê toàn bộ các ideal nguyên tố trong $\mathbf Z[\omega]$, chỉ cần đưa ra phân tích duy nhất của (ideal chính của) số nguyên tố $p$ trong $\mathbf Z$ khi đặt trong $\mathbf Z[\omega]$ là đủ. Vì chuẩn của (ideal chính của) số nguyên tố $p$ trong $\mathbf Z[\omega]$ là $p^2$, mà việc phân tích nó thành các ideal nguyên tố có nghĩa là chuẩn của các ideal nguyên tố thành phần tất yếu phải là ước của $p^2$, do đó chỉ có thể là $p$ hoặc $p^2$. Điều này dẫn đến chỉ có đúng ba khả năng sau:

1.  $p$ là **trơ** (inert) trong $\mathbf Z[\omega]$, tức $(p)$ vẫn là ideal nguyên tố trong $\mathbf Z[\omega]$;
2.  $p$ **tách** (split) trong $\mathbf Z[\omega]$, tức $(p)$ có thể viết thành tích của hai ideal nguyên tố liên hợp khác nhau trong $\mathbf Z[\omega]$;
3.  $p$ **phân nhánh** (ramify) trong $\mathbf Z[\omega]$, tức $(p)$ có thể viết thành bình phương của một ideal nguyên tố nào đó trong $\mathbf Z[\omega]$.

Hơn nữa, có thể chứng minh rằng để xác định một số nguyên tố $p$ rơi vào trường hợp nào trong ba trường hợp trên, chỉ cần tính [ký hiệu Kronecker](https://en.wikipedia.org/wiki/Kronecker_symbol) $\left(\dfrac{D}{p}\right)$ đối với biệt thức $D$ của trường bậc hai chứa $\mathbf Z[\omega]$ và số nguyên tố $p$ đó. Ba trường hợp này lần lượt tương ứng với ba giá trị của ký hiệu Kronecker: $-1$, $+1$ và $0$. Khi $p$ là số nguyên tố lẻ, ký hiệu Kronecker chính là [ký hiệu Legendre](./quad-residue.md#ký-hiệu-legendre), ba trường hợp lần lượt tương ứng với $D$ là [bất thặng dư bậc hai](./quad-residue.md) modulo $p$, $D$ là [thặng dư bậc hai](./quad-residue.md) modulo $p$, và $p$ chia hết $D$. Khi $p=2$, ba trường hợp lần lượt tương ứng với $D\equiv \pm 3\pmod 8$, $D\equiv \pm 1\pmod 8$ và $2$ chia hết $D$.

## Số nguyên Gauss

Trong mục này, đặt $\mathrm{i}=\sqrt{-1}$ biểu thị đơn vị ảo. Trường bậc hai $\mathbf Q(\mathrm{i})$ còn được gọi là trường Gauss, nó cũng là [trường chia đường tròn](../algebra/field-theory.md#trường-chia-đường-tròn) bậc $4$. Vành số nguyên bậc hai tương ứng $\mathbf Z[\mathrm{i}]$ còn được gọi là vành số nguyên Gauss, các phần tử trong đó gọi là **số nguyên Gauss** (Gaussian integer). Số nguyên Gauss có tổng cộng bốn đơn vị, là $\pm 1$ và $\pm\mathrm{i}$, do đó mỗi số nguyên Gauss khác $0$ có bốn phần tử liên kết (tính cả chính nó). Trên mặt phẳng phức, các số nguyên Gauss biểu diễn toàn bộ các điểm nguyên, còn chuẩn của số nguyên Gauss $N(a+b\mathrm{i})=a^2+b^2$ chính là bình phương môđun trên mặt phẳng phức.

![](./images/gaussian-integer.svg)

Trên tập số nguyên Gauss có thể thực hiện phép chia có dư: với hai số nguyên Gauss $a$ và $b\neq 0$, luôn tồn tại các số nguyên Gauss $q$ và $r$ sao cho $a=bq+r$ và $N(r)<N(b)$. Để tính phép chia có dư như vậy, trước hết có thể tính $\dfrac{a}{b}$ trong $\mathbf Q(\mathrm{i})$, sau đó tìm điểm nguyên gần nhất trên mặt phẳng phức làm $q$, rồi tính $r=a-bq$; số dư thu được theo cách này luôn thỏa mãn $N(r)\le\dfrac{1}{2}N(b)$. Sử dụng phép chia có dư, có thể chuyển thuật toán Euclid và định lý Bezout,... sang số nguyên Gauss, từ đó thiết lập định lý phân tích duy nhất.

### Số nguyên tố Gauss

Sử dụng kết luận của mục trước có thể tìm được các phần tử nguyên tố trong số nguyên Gauss (còn gọi là số nguyên tố Gauss). Vì biệt thức của vành số nguyên Gauss là $-4$, mà ký hiệu Kronecker $\left(\dfrac{-4}{n}\right)$ nhận giá trị $0$ với $n$ chẵn, và với $n$ lẻ nhận giá trị bằng $\left(\dfrac{-1}{n}\right)=(-1)^{(n-1)/2}$, nên ta có

$$
\left(\dfrac{-4}{n}\right) = \begin{cases}
+1,& n\equiv 1\pmod 4,\\
-1,& n\equiv 3\pmod 4,\\
0,& 2\mid n.
\end{cases}
$$

Do đó, số nguyên tố Gauss gồm ba loại sau:

1.  Các số nguyên tố dạng $4k+3$ trong tập số nguyên;
2.  Hai nhân tử nguyên tố Gauss liên hợp của các số nguyên tố dạng $4k+1$ trong tập số nguyên;
3.  Nhân tử $1+\mathrm{i}$ của số nguyên tố $2$, liên hợp của nó liên kết với chính nó.

Ví dụ trong $\mathbf Z[\mathrm{i}]$, có phân tích $60=2^2\times 3\times 5=-(1+\mathrm{i})^4\times 3\times(2+\mathrm{i})\times(2-\mathrm{i})$.

Việc thảo luận xem số nguyên tố $p$ có thể phân tích tiếp trong $\mathbf Z[\mathrm{i}]$ hay không thực chất tương đương với việc thảo luận xem số nguyên tố $p$ có thể viết dưới dạng tổng hai bình phương số nguyên $a^2+b^2$ hay không. Vì vậy, từ kết luận ở đây có thể suy ra rằng số nguyên tố $p$ viết được dưới dạng tổng hai bình phương khi và chỉ khi $p=2$ hoặc $p\equiv 1\pmod 4$. Đây chính là [định lý Fermat về tổng hai bình phương](https://en.wikipedia.org/wiki/Fermat%27s_theorem_on_sums_of_two_squares).

### Bài toán điểm nguyên trên đường tròn

Trên mặt phẳng phức, số nguyên Gauss biểu diễn mọi điểm nguyên. Chuẩn của số nguyên Gauss chính là bình phương khoảng cách Euclid từ điểm lưới đến gốc tọa độ. Do đó, các số nguyên bậc hai có cùng chuẩn tương ứng với các điểm nguyên trên đường tròn tâm tại gốc tọa độ trên mặt phẳng phức. Nghĩa là, số lượng điểm nguyên trên đường tròn $x^2+y^2=n$ chính là số lượng số nguyên Gauss $x+y\mathrm{i}$ có chuẩn bằng $n$.

Để giải phương trình $N(x+y\mathrm{i})=n$, có thể xét phép phân tích số nguyên Gauss $x+y\mathrm{i}$ thành các nhân tử nguyên tố, khi đó tích các chuẩn của những nhân tử nguyên tố này sẽ bằng $n$. Do đó, chỉ cần trước hết có được phân tích thừa số của $n$, ta có thể dựa vào các ước nguyên tố của $n$ để xác định các nhân tử nguyên tố mà $x+y\mathrm{i}$ có thể có. Giả sử phân tích thừa số nguyên tố của số nguyên $n$ là

$$
n=2^kp_1^{r_1}\cdots p_\ell^{r_\ell}q_1^{s_1}\cdots q_{m}^{s_m},
$$

trong đó $p_1,\cdots,p_\ell$ là các ước nguyên tố dạng $4k+1$, còn $q_1,\cdots,q_m$ là các ước nguyên tố dạng $4k+3$.

Trước hết, phương trình $N(x+y\mathrm{i})=n$ có nghiệm khi và chỉ khi số mũ $s_1,\cdots,s_m$ của các ước nguyên tố dạng $4k+3$ của $n$ đều là số chẵn; điều này là vì $q_1,\cdots,q_m$ cũng là các số nguyên tố Gauss, chuẩn của chúng bằng bình phương của chính chúng, nên trong phân tích thừa số nguyên tố của chuẩn chúng tất yếu phải xuất hiện theo cặp.

Bây giờ giả sử phương trình có nghiệm. Khi đó, nghiệm của phương trình tất yếu có dạng

$$
u(1+\mathrm{i})^k(a_1+b_1\mathrm{i})^{r_{1}^+}(a_1-b_1\mathrm{i})^{r_{1}^-}\cdots(a_\ell+ b_\ell\mathrm{i})^{r_\ell^+}(a_\ell-b_\ell\mathrm{i})^{r_\ell^-}q_1^{s_1/2}\cdots q_{m}^{s_m/2},
$$

trong đó $u$ là đơn vị, $a_j\pm b_j\mathrm{i}$ là các nhân tử nguyên tố liên hợp của $p_j$ trong vành số nguyên Gauss, và $r_j^++r_j^-=r_j$. Do đó, số nghiệm của phương trình bằng

$$
4(1+r_1)\cdots(1+r_\ell).
$$

Gọi $f(n)$ là số nghiệm nguyên của phương trình $x^2+y^2=n$. Khi phương trình có nghiệm, $f(n)$ được cho bởi biểu thức trên; ngược lại, $f(n)=0$. Dễ dàng kiểm chứng $\dfrac14f(n)$ là một [hàm nhân tính](./basic.md#hàm-nhân-tính). Giá trị của hàm nhân tính được xác định bởi giá trị của nó tại các lũy thừa nguyên tố. Dựa vào biểu thức của $f(n)$ có thể xác định giá trị của $\dfrac14f(n)$ tại lũy thừa nguyên tố $p^k$ như sau:

1.  Nếu $p$ là số nguyên tố dạng $4k+3$, thì $\dfrac14f(1)=1,\dfrac14f(p)=0,\dfrac14f(p^2)=1,\dfrac14f(p^3)=0,\cdots$;
2.  Nếu $p$ là số nguyên tố dạng $4k+1$, thì $\dfrac14f(p^k)=k+1$;
3.  Nếu $p=2$, thì $\dfrac14f(2^k)=1$.

Dễ dàng kiểm chứng cả ba trường hợp này đều có thể viết là

$$
\dfrac14f(p^k) = \sum_{j=0}^k\left(\dfrac{-4}{p}\right)^j = \sum_{j=0}^k\left(\dfrac{-4}{p^j}\right) = \sum_{d\mid p^k}\left(\dfrac{-4}{d}\right).
$$

Vì ký hiệu Kronecker $\left(\dfrac{-4}{n}\right)$ là hàm nhân tính hoàn toàn, ta thu được

$$
f(n) = 4\sum_{d\mid n}\left(\dfrac{-4}{d}\right)=4\sum_{d\mid n}\chi_{4,3}(d).
$$

Ký hiệu ở tổng ngoài cùng bên phải sử dụng sự thật rằng ký hiệu Kronecker $\left(\dfrac{-4}{n}\right)$ là một [đặc trưng Dirichlet](https://en.wikipedia.org/wiki/Dirichlet_character) thực modulo $4$.

### Phương trình Pythagoras

Sử dụng số nguyên Gauss có thể tìm ra nghiệm tổng quát của phương trình Pythagoras. Phương trình Pythagoras chỉ phương trình vô định bậc hai sau:

$$
x^2+y^2=z^2.
$$

Đối chiếu với nội dung mục trước, điều này tương đương với việc giải phương trình $N(x+y\mathrm{i})=z^2$. Giả sử $z$ có phân tích thừa số nguyên tố trong $\mathbf Z$ là

$$
z=2^kp_1^{r_1}\cdots p_\ell^{r_\ell}q_1^{s_1}\cdots q_{m}^{s_m},
$$

do đó nghiệm $x+y\mathrm{i}$ của nó có phân tích thừa số nguyên tố trong $\mathbf Z[\mathrm{i}]$ là

$$
x+y\mathrm{i} = u(1+\mathrm{i})^{2k}(a_1+b_1\mathrm{i})^{r_{1}^+}(a_1-b_1\mathrm{i})^{r_{1}^-}\cdots(a_\ell+ b_\ell\mathrm{i})^{r_\ell^+}(a_\ell-b_\ell\mathrm{i})^{r_\ell^-}q_1^{s_1}\cdots q_{m}^{s_m}
$$

và $r_j^++r_j^-=2r_j$. Có thể tính ước chung lớn nhất của $x+y\mathrm{i}$ và $z$, thu được số nguyên sau:

$$
\kappa = 2^kp_1^{\min\{r_1^+,r_1^-\}}\cdots p_\ell^{\min\{r_\ell^+,r_\ell^-\}}q_1^{s_1}\cdots q_m^{s_m}.
$$

Khử ước chung này đi, thì $\kappa^{-1}(x+y\mathrm{i})$ chỉ chứa các nhân tử nguyên tố dạng $a_j\pm b_j\mathrm{i}$, các nhân tử liên hợp sẽ không xuất hiện theo cặp, và số mũ $|r_j^+-r_j^-|$ của các nhân tử này tất yếu là số chẵn (vì tổng $2r_j$ của chúng là số chẵn). Do đó, $\kappa^{-1}(x+y\mathrm{i})$ là bình phương của một số nguyên bậc hai $u+v\mathrm{i}$ nào đó. Từ đây, thu được phương trình sau:

$$
x+y\mathrm{i} = \kappa(u+v\mathrm{i})^2,\ z=\kappa N(u+v\mathrm{i}).
$$

Trong tập số nguyên $\mathbf Z$, điều này tương đương với hệ phương trình sau:

$$
x = \kappa(u^2-v^2),\ y = 2\kappa uv,\ z = \kappa(u^2+v^2).
$$

Ngược lại, với mọi số nguyên $u$ và $v$, bộ $(x,y,z)$ thu được từ biểu thức trên đều thỏa mãn phương trình Pythagoras. Do đó, đây chính là nghiệm tổng quát của phương trình Pythagoras.

Dựa theo quá trình trên có thể thấy, trong bộ ba Pythagoras nguyên thủy $(x,y,z)$ (tức $x,y,z$ có ước chung bằng $1$), hai số $x,y$ tất yếu một chẵn một lẻ, $z$ là số lẻ và chỉ chứa các ước nguyên tố dạng $4k+1$.

Sử dụng phương pháp tương tự còn có thể tìm ra nghiệm tổng quát của phương trình $x^2+y^2=z^3$, hoặc chứng minh phương trình $x^4+y^4=z^4$ vô nghiệm. Tất nhiên, sử dụng nghiệm tổng quát của phương trình Pythagoras và phương pháp xuống thang vô hạn, có thể chứng minh kết luận mạnh hơn, đó là phương trình $x^4+y^4=z^2$ vô nghiệm.

## Số nguyên Eisenstein

Trong mục này, đặt $\omega=\dfrac{-1+\sqrt{3}\mathrm{i}}{2}=e^{2\pi\mathrm{i}/3}$.[^omega] Trường bậc hai $\mathbf Q(\sqrt{3}\mathrm{i})$ là [trường chia đường tròn](../algebra/field-theory.md#trường-chia-đường-tròn) bậc $3$ và bậc $6$, các số nguyên đại số trong đó gọi là số nguyên Eisenstein. Vành $\mathbf Z[\omega]$ gồm toàn bộ các số nguyên Eisenstein gọi là vành số nguyên Eisenstein. Vành số nguyên Eisenstein có tổng cộng sáu đơn vị, lần lượt là $\pm 1$, $\pm\omega$ và $\pm\omega^2$. Trên mặt phẳng phức, toàn bộ các số nguyên Eisenstein tạo thành các điểm lưới tam giác. Khác với số nguyên Gauss, các điểm lưới ở đây nhìn chung không phải là điểm nguyên.

![](./images/eisenstein-integer.svg)

Chuẩn của số nguyên Eisenstein là

$$
N(a+b\omega) = a^2-ab+b^2,
$$

nó cũng là bình phương khoảng cách từ điểm lưới nói trên đến gốc tọa độ trên mặt phẳng phức.

Số nguyên Eisenstein cũng rất giống với số nguyên Gauss. Trên tập số nguyên Eisenstein ta cũng có thể dùng chuẩn $N(\cdot)$ để định nghĩa phép chia có dư, và thiết lập các kết luận như thuật toán Euclid, định lý Bezout, định lý phân tích duy nhất,... Tương tự như trên, có thể suy ra các nhân tử của số nguyên tố trong vành số nguyên Eisenstein. Để làm điều này, chú ý rằng biệt thức của $\mathbf Z[\omega]$ là $-3$, còn ký hiệu Kronecker

$$
\left(\dfrac{-3}{n}\right) = \begin{cases}
+1, & n\equiv 1\pmod 3,\\
-1, & n\equiv 2\pmod 3,\\
0,  & 3\mid n,
\end{cases}
$$

do đó, các phần tử nguyên tố trong vành số nguyên Eisenstein, tức số nguyên tố Eisenstein, có ba loại sau:

1.  Các số nguyên tố dạng $3k+2$ trong tập số nguyên, tức $2$ và các số nguyên tố dạng $6k+5$;
2.  Hai nhân tử nguyên tố Eisenstein liên hợp của các số nguyên tố dạng $3k+1$ (tức các số nguyên tố dạng $6k+1$) trong tập số nguyên;
3.  Nhân tử $(3+\sqrt{3}\mathrm{i})/2$ của số nguyên tố $3$, liên hợp của nó liên kết với chính nó.

Sử dụng phương pháp ở mục trước, có thể tính được số lượng số nguyên Eisenstein có chuẩn bằng $n$. Đặt số lượng này là $f(n)$, thì nó bằng

$$
f(n)=6\sum_{d\mid n}\left(\dfrac{-3}{d}\right)=6\sum_{d\mid n}\chi_{3,2}(d). 
$$

Trong đó, $\chi_{3,2}(n)=\left(\dfrac{-3}{n}\right)$ là đặc trưng Dirichlet thực modulo $3$. Biểu thức này cho thấy số nguyên Eisenstein như vậy tồn tại khi và chỉ khi số mũ của toàn bộ các ước nguyên tố dạng $3k+2$ của $n$ đều là số chẵn.

Sử dụng công thức chuẩn ở trên, $f(n)$ cũng chính là số nghiệm nguyên của phương trình vô định $x^2-xy+y^2=n$ hoặc phương trình vô định $x^2+xy+y^2=n$. Ý nghĩa hình học tương ứng của nó là số điểm nguyên trên đường elip xiên $x^2\pm xy+y^2=n$.

Liên quan mật thiết đến các phương trình này là một phương trình vô định khác $x^2+3y^2=n$, các nghiệm nguyên của nó tương ứng với các điểm nguyên trên đường elip chuẩn. Thực hiện phép đổi biến $x=(u+v)/2$ và $y=(u-v)/2$ có thể chuyển nó về phương trình đã giải là $u^2-uv+v^2=n$. Tuy nhiên, mặc dù nghiệm nguyên của $x^2+3y^2=n$ luôn tương ứng với nghiệm nguyên của $u^2-uv+v^2=n$, điều ngược lại chưa chắc đã đúng. Nếu $n$ chẵn, thì $u$ và $v$ tất yếu đều chẵn, điều này có nghĩa $x$ và $y$ tất yếu là số nguyên, lúc này số nghiệm nguyên của $x^2+3y^2=n$ vẫn là $f(n)$. Nhưng nếu $n$ lẻ, thì $u$ và $v$ có thể một chẵn một lẻ, cũng có thể cùng lẻ, do đó $x$ và $y$ tương ứng có thể cùng là số bán nguyên hoặc cùng là số nguyên. Trường hợp này cần thảo luận kỹ hơn.

Khi đã biết một nghiệm nguyên $(u,v)$ của phương trình $u^2-uv+v^2=n$, các nghiệm nguyên tương ứng với các số nguyên Eisenstein liên kết với $u+v\omega$ (tính cả chính nó) lần lượt là

$$
(u,v),(u-v,u),(-v,u-v),(-u,-v),(v-u,-u),(v,v-u).
$$

Vì ba số nguyên $u,v,u-v$ hễ không cùng chẵn thì tất yếu có hai số lẻ và một số chẵn, nên trong sáu bộ nghiệm nguyên này tất yếu có hai bộ toàn số lẻ, bốn bộ một chẵn một lẻ. Điều này cho thấy khi $n$ lẻ, trong các nghiệm nguyên của phương trình $u^2-uv+v^2=n$ chỉ có $\dfrac13$ là toàn số lẻ, lúc đó nó mới có thể tương ứng với nghiệm nguyên của $x^2+3y^2=n$. Do đó, khi $n$ lẻ, số nghiệm nguyên của $x^2+3y^2=n$ là $\dfrac13f(n)$.

Cuối cùng, tương tự như phương pháp giải phương trình Pythagoras, có thể sử dụng số nguyên Eisenstein để giải các phương trình vô định sau:

$$
x^2-xy+y^2=z^2
$$

$$
x^2+xy+y^2=z^2
$$

$$
x^2+3y^2=z^2
$$

$$
x^2+3y^2=z^3
$$

Nghiệm tổng quát của chúng xin không đi sâu ở đây. Phương pháp tương tự còn có thể dùng để chứng minh $x^3+y^3=z^3$ vô nghiệm.

## Tài liệu tham khảo và chú thích

-   [Quadratic field - Wikipedia](https://en.wikipedia.org/wiki/Quadratic_field)
-   [Quadratic integer - Wikipedia](https://en.wikipedia.org/wiki/Quadratic_integer)
-   [Gaussian integer - Wikipedia](https://en.wikipedia.org/wiki/Gaussian_integer)
-   [Eisenstein integer - Wikipedia](https://en.wikipedia.org/wiki/Eisenstein_integer)
-   [Kronecker symbol - Wolfram MathWorld](https://mathworld.wolfram.com/KroneckerSymbol.html)
-   [Dirichlet character - Wikipedia](https://en.wikipedia.org/wiki/Dirichlet_character)
-   [Theodorus J. Dekker's Notes on Primes in Quadratic Fields](https://staff.science.uva.nl/t.j.dekker/PrimesPaper/Primes.pdf)
-   [Franz Lemmermeyer's Notes on Ideals in Quadratic Number Fields](http://www.fen.bilkent.edu.tr/~franz/ant/ant02.pdf)
-   [J.S. Milne - Algebraic Number Theory](https://www.jmilne.org/math/CourseNotes/ANT301.pdf)

[^omega]: Chú ý rằng việc chọn $\omega$ ở đây không giống với việc chọn ở phần trên. Theo thông lệ, khi thảo luận về vành số nguyên bậc hai tổng quát người ta thường quy ước $\omega=(1+\sqrt{d})/2$ (khi $d\equiv 1\pmod4$), còn đối với vành số nguyên Eisenstein lại thường quy ước $\omega=(-1+\sqrt{-3})/2$. Sự khác biệt này không có ảnh hưởng thực chất nào, nhưng có thể làm thay đổi dạng của một số biểu thức. Chú ý, không nên viết vành số nguyên Eisenstein là $\mathbf Z[\sqrt{-3}]$.
