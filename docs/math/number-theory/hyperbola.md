author: Backl1ght, c-forrest, Enter-tainer, Great-designer, Henry-ZHR, huayucaiji, hsfzLZH1, Ir1d, kenlig, ksyx, Marcythm, MegaOwIer, Menci, Nanarikom, nanmenyangde, ouuan, purple-vine, shawlleyw, sshwy, StudyingFather, Tiphereth-A, Xeonacid

Kiến thức tiên quyết: [Tích chập Dirichlet](./dirichlet.md), [Phân khối số học](./sqrt-decomposition.md)

Bài viết này giới thiệu phương pháp hyperbol Dirichlet, dùng để tính tổng tiền tố của tích chập Dirichlet của hai hàm số học trong độ phức tạp thời gian dưới tuyến tính. Thông qua việc phân tích thuật toán này, ta có thể dẫn ra khái niệm sàng khối; từ đó, bài viết sẽ tiếp tục trình bày phương pháp tính nhanh tích chập sàng khối. Cuối cùng, bài viết sẽ giới thiệu sàng Dujiao, dùng để tính tổng tiền tố của thương của hai hàm số học theo nghĩa tích chập Dirichlet.

## Phương pháp hyperbol Dirichlet

Phương pháp hyperbol Dirichlet có thể được dùng để tính tổng tiền tố của tích chập Dirichlet của hai hàm số học.

Giả sử $f,g,h$ là các hàm số học, và $h = f\ast g$. Khi đó, theo định nghĩa tích chập Dirichlet, tổng tiền tố của $h$ là

$$
H(n) = \sum_{k=1}^nh(k) = \sum_{k=1}^n\sum_{xy=k}f(x)g(y).
$$

Tập các điểm mà tổng này duyệt qua chính là tập các điểm nguyên nằm dưới đường hyperbol $xy=n$ trong góc phần tư thứ nhất (không tính các trục tọa độ). Gọi trọng số của điểm nguyên $(x,y)$ là $f(x)g(y)$, thì $H(n)$ chính là tổng các trọng số này.

![](./images/dirichlet-hyperbola.svg)

Như minh họa trong hình, tổng trọng số này có thể được tính bằng nguyên lý bù trừ:

$$
H(n) = \sum_{x=1}^{\lfloor x_0\rfloor}f(x)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right) + \sum_{y=1}^{\lfloor y_0\rfloor}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) - F(\lfloor x_0\rfloor)G(\lfloor y_0\rfloor).
$$

Trong đó, $F,G$ lần lượt là hàm tổng tiền tố của $f,g$, và $(x_0,y_0)$ là một điểm bất kỳ trên đường hyperbol $xy=n$. Trong biểu thức trên, số hạng thứ nhất biểu thị tổng trọng số của vùng màu xanh lá trong hình, số hạng thứ hai biểu thị tổng trọng số của vùng màu cam, còn số hạng thứ ba biểu thị tổng trọng số của phần giao nhau giữa hai vùng. Biểu thức này chỉ chứa $\lfloor x_0\rfloor + \lfloor y_0\rfloor + 1$ số hạng. Với việc chọn $(x_0,y_0)$ hợp lý, độ phức tạp tính toán của nó vượt trội hơn hẳn so với việc tính trực tiếp tổng tiền tố của $h(n)$. Đây chính là **phương pháp hyperbol Dirichlet** (Dirichlet hyperbola method).

### Tính giá trị tại điểm của tổng tiền tố tích chập

Ứng dụng cơ bản nhất của phương pháp hyperbol Dirichlet là tính giá trị tại điểm $H(n)$ của hàm tổng tiền tố.

Nếu các giá trị tại điểm của $F,G$ đã biết (hoặc có thể tính trong thời gian $O(1)$), và từ đó các giá trị tại điểm của $f,g$ cũng đã biết, thì mỗi số hạng trong biểu thức của phương pháp hyperbol Dirichlet đều có thể tính trong thời gian $O(1)$, nên tổng độ phức tạp thời gian là $O(x_0+y_0)$. Vì $x_0y_0=n$, theo bất đẳng thức AM-GM, khi $x_0=y_0=\sqrt{n}$ ta đạt được độ phức tạp thời gian nhỏ nhất là $O(\sqrt{n})$.

Đây không phải là một kết quả mới. Trong biểu thức của phương pháp hyperbol Dirichlet, đặt $x_0 > n$, ta thu được

$$
H(n) = \sum_{x=1}^nf(x)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right).
$$

Sử dụng kỹ thuật [Phân khối số học](./sqrt-decomposition.md), khi đã biết các giá trị tại điểm của $F,G$, biểu thức này có thể được tính trong thời gian $O(\sqrt{n})$. Trên thực tế, điều này gần như tương đương với thuật toán thu được trong mục này: hai phương pháp cần thông tin đã biết về cơ bản giống nhau, và biểu thức tính toán cũng gần như tương đồng.

??? note "Giải thích về tính tương đương"
    Xem xét kỹ quá trình tính toán của phân khối số học, ta thấy biểu thức thực tế được tính là
    
    $$
    H(n) = \sum_{y\in D(n)}\left(F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)-F\left(\left\lfloor\dfrac{n}{y+1}\right\rfloor\right)\right)G(y).
    $$
    
    Trong đó, $D(n) = \left\{\left\lfloor\dfrac{n}{x}\right\rfloor : 1 \le x \le n,~x\in\mathbf N_+\right\}$ là tập các điểm mấu chốt trong phân khối số học.
    
    Theo tính chất của phân khối số học, với $x\le\sqrt{n}$, độ cao của khối tương ứng $y = \lfloor n/x\rfloor$ đôi một khác nhau, do đó độ dài của các khối này đều bằng $1$, tức là
    
    $$
    \left\lfloor\dfrac{n}{y+1}\right\rfloor + 1 = x = \left\lfloor\dfrac{n}{y}\right\rfloor.
    $$
    
    Vì vậy, tổng ứng với các khối này là
    
    $$
    I_1 = \sum_{x=1}^{\lfloor\sqrt{n}\rfloor}\left(F(x)-F(x-1)\right)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right) = \sum_{x=1}^{\lfloor\sqrt{n}\rfloor}f(x)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right).
    $$
    
    Với các khối còn lại, độ cao $y$ duyệt qua $1,2,\cdots,y^*= \left\lfloor\dfrac{n}{\lfloor\sqrt{n}\rfloor + 1}\right\rfloor$. Áp dụng [biến đổi Abel](https://en.wikipedia.org/wiki/Summation_by_parts) (tức dạng tổng của tích phân từng phần) cho phần tổng còn lại, ta thu được
    
    $$
    \begin{aligned}
    I_2 &= \sum_{y=1}^{y^*}\left(F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)-F\left(\left\lfloor\dfrac{n}{y+1}\right\rfloor\right)\right)G(y) \\
    &= \sum_{y=1}^{y^*}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) - F\left(\left\lfloor\dfrac{n}{y^*+1}\right\rfloor\right)G(y^*).
    \end{aligned}
    $$
    
    Tính chất của phân khối số học cho thấy $\lfloor n/\lfloor \sqrt{n}\rfloor\rfloor \ge \lfloor \sqrt{n}\rfloor$. Từ đó chia làm hai trường hợp:
    
    -   Khi $\lfloor n/\lfloor \sqrt{n}\rfloor\rfloor = \lfloor \sqrt{n}\rfloor$, tất yếu có $y^* < \lfloor \sqrt{n}\rfloor$. Vì nó kề với khối chứa $x = \lfloor \sqrt{n}\rfloor$, độ cao khối chỉ có thể chênh lệch đúng một đơn vị, tức $y^* = \lfloor \sqrt{n}\rfloor - 1$. Khi đó, ta có
    
        $$
        \begin{aligned}
        I_2 &= \sum_{y=1}^{\lfloor\sqrt{n}\rfloor-1}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) - F(\lfloor\sqrt{n}\rfloor)G(\lfloor\sqrt{n}\rfloor-1)\\
        &= \sum_{y=1}^{\lfloor\sqrt{n}\rfloor-1}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) -  F(\lfloor\sqrt{n}\rfloor)\left(G(\lfloor\sqrt{n}\rfloor) - g(\lfloor\sqrt{n}\rfloor)\right) \\
        &= \sum_{y=1}^{\lfloor\sqrt{n}\rfloor}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) - F(\lfloor\sqrt{n}\rfloor)G(\lfloor\sqrt{n}\rfloor).
        \end{aligned}
        $$
    
    -   Khi $\lfloor n/\lfloor \sqrt{n}\rfloor\rfloor > \lfloor \sqrt{n}\rfloor$, tất yếu có $y^* = \lfloor \sqrt{n}\rfloor$. Thay trực tiếp vào tổng, ta thu được
    
        $$
        I_2 = \sum_{y=1}^{\lfloor\sqrt{n}\rfloor}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) - F(\lfloor\sqrt{n}\rfloor)G(\lfloor\sqrt{n}\rfloor).
        $$
    
    Tổng hợp lại, ngoài một phép biến đổi Abel, quá trình tính toán của phân khối số học thực chất là tính công thức sau:
    
    $$
    H(n) = \sum_{x=1}^{\lfloor\sqrt{n}\rfloor}f(x)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right) + \sum_{y=1}^{\lfloor\sqrt{n}\rfloor}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) - F(\lfloor\sqrt{n}\rfloor)G(\lfloor\sqrt{n}\rfloor).
    $$
    
    Đây chính là biểu thức của phương pháp hyperbol Dirichlet khi $(x_0,y_0)=(\sqrt{n},\sqrt{n})$. Vì vậy có thể nói quá trình tính toán của hai thuật toán là gần như tương đương. Hơn nữa, vì phương pháp hyperbol Dirichlet tận dụng nhiều tính chất của phân khối số học hơn, tránh được các phép tính thừa trong phân khối số học ngây thơ, nên hằng số thời gian nhỏ hơn một chút.

Khi xử lý các bài toán thực tế, điều kiện biết toàn bộ giá trị tại điểm của $F,G$ có thể là quá mạnh. Tuy nhiên, phương pháp hyperbol Dirichlet (hoặc phân khối số học tương ứng) thực ra không cần toàn bộ thông tin giá trị tại điểm của $F,G$. Quan sát biểu thức tổng ta thấy, thực chất chỉ cần biết giá trị của $F$ và $G$ trên tập các điểm mấu chốt của phân khối số học

$$
D(n) = \left\{\left\lfloor\dfrac{n}{x}\right\rfloor : 1 \le x \le n,~x\in\mathbf N_+\right\}.
$$

Tập này vừa là tập tất cả độ cao của các khối, vừa là tập tất cả đầu mút phải của các khối. Lưu ý rằng theo [tính chất](./sqrt-decomposition.md#tính-chất) của phân khối số học, tập hợp này chứa mọi giá trị nguyên $1\le x\le\sqrt{n}$, do đó biết giá trị của $F,G$ tại $D(n)$ tương đương với biết giá trị của $f,g$ tại mọi $1\le x\le\sqrt{n}$. Kích thước của tập này là $\Theta(\sqrt{n})$, nên khi tính $H(n)$, ta chỉ cần biết giá trị của $F,G$ trên một tập thưa. Nhận xét này là chìa khóa để tối ưu hóa việc tính tổng tiền tố của hàm số học.

## Sàng khối và tích chập của nó

Đôi khi, $h=f\ast g$ không phải là hàm cần tính tổng tiền tố cuối cùng, mà chỉ là một bước trung gian. Theo phân tích ở trên, để phục vụ cho các bước tính sau, ta cần tìm giá trị của hàm tổng tiền tố $H$ trên tập $D(n)$. Tập giá trị này được gọi là **sàng khối** (block sieve) của hàm số học $h$:

$$
\mathcal S_h(n) = \left\{H(x) : x \in D(n)\right\}.
$$

Mục này thảo luận về cách tính bài toán **tích chập sàng khối**: khi đã biết sàng khối của $f,g$, hãy tìm sàng khối của tích chập Dirichlet $h = f\ast g$.

### Thuật toán naive { #thuật-toán-ngây-thơ }

Thuật toán naive coi việc tính sàng khối như $|D(n)|$ lần tính giá trị tại điểm của tổng tiền tố. Tổng độ phức tạp thời gian khi làm vậy là

$$
\begin{aligned}
O\left(\sum_{d\in D(n)}\sqrt{d}\right) &= O\left(\sum_{x=1}^{\lfloor\sqrt{n}\rfloor}\sqrt{x} + \sum_{x=1}^{\lfloor\sqrt{n}\rfloor}\sqrt{\dfrac{n}{x}}\right) \\
&= O\left(\int_1^{\sqrt{n}}\sqrt{x}\mathrm{d}x + \int_1^{\sqrt{n}}\sqrt{\dfrac{n}{x}}\mathrm{d}x\right)\\
&= O(n^{3/4}).
\end{aligned}
$$

Chính vì sàng khối thưa nên toàn bộ sàng khối có thể được tính trong thời gian dưới tuyến tính.

Tuy nhiên, thuật toán này rõ ràng quá thô sơ. Các phần tử nhỏ trong tập $D(n)$ có giá trị tương đối dày đặc, nên hai tổng tiền tố kề nhau trong sàng khối không chênh lệch nhiều; ta hoàn toàn có thể tính trực tiếp giá trị tại điểm của tích chập $h$, rồi lấy tổng tiền tố của nó. Việc này nhanh hơn so với việc tính riêng lẻ tổng tiền tố tại từng điểm. Chẳng hạn, tính riêng lẻ giá trị tổng tiền tố cho $x = 1,2,\cdots,\lfloor\sqrt{n}\rfloor$ tốn

$$
O\left(\sum_{x=1}^{\lfloor\sqrt{n}\rfloor}\sqrt{x}\right) = O(n^{3/4})
$$

thời gian; nhưng tính trực tiếp giá trị của $h$ tại các điểm này rồi cộng dồn chỉ tốn $O(n^{1/2}\log n)$ thời gian. Dù vậy, nếu chỉ biết sàng khối của $f,g$ mà không có thêm thông tin nào khác, thì hướng tiếp cận này không thể tiếp tục tối ưu độ phức tạp của thuật toán. Lý do là sàng khối chỉ chứa thông tin giá trị tại điểm với $x \le \sqrt{n}$, nên tối đa chỉ tính được giá trị của $h$ tại $1\le x\le\sqrt{n}$, còn việc tính giá trị tổng tiền tố tại các điểm còn lại vẫn tốn thời gian $O(n^{3/4})$.

### Tối ưu bằng thông tin giá trị tại điểm

Nếu thông tin đã biết ngoài sàng khối của $f,g$ còn bao gồm thêm nhiều giá trị tại điểm của chúng, thì thực sự có thể cải thiện độ phức tạp của thuật toán này. Trong thực tế, thuật toán này thường được áp dụng khi giá trị tại điểm của $f,g$ có thể được tiền xử lý nhanh chóng.

Chọn $z \ge \sqrt{n}$. Sàng khối của tích chập $h$ được chia thành hai phần:

-   Tính giá trị tại điểm của tích chập $h = f\ast g$ tại $1\le x \le z$, sau đó cộng dồn trực tiếp để thu được giá trị của $H$ tại $1\le x\le z$.
-   Với $x\in D(n)$ và $x > z$, tính giá trị của $H$ tại $x$ bằng phương pháp hyperbol Dirichlet.

Trong trường hợp tổng quát, độ phức tạp thời gian của cách làm này là

$$
\begin{aligned}
O\left(z\log z + \sum_{d\in D(n),~d\ge z}\sqrt{d}\right) &= O\left(z\log z + \sum_{x=1}^{n/z}\sqrt{\dfrac{n}{x}}\right)\\
&= O\left(z\log z + \int_1^{n/z}\sqrt{\dfrac{n}{x}}\mathrm{d}x\right)\\
&= O\left(z\log z + \dfrac{n}{\sqrt{z}}\right).
\end{aligned}
$$

Khi $z=\left(\dfrac{n}{\log n}\right)^{2/3}$, tổng độ phức tạp thời gian đạt cực tiểu là $O\left(n^{2/3}(\log n)^{1/3}\right)$.

Tất nhiên, độ phức tạp của việc [tính giá trị tại điểm](./dirichlet.md#tính-toán-tích-chập-dirichlet) tích chập Dirichlet phụ thuộc vào tính chất của $f,g,h$. Đối với các trường hợp $f,g,h$ có tính chất đặc biệt, điểm chia tối ưu và độ phức tạp có đôi chút khác biệt:

-   Nếu $f$ hoặc $g$ là hàm nhân tính, thì khi $z=\left(\dfrac{n}{\log\log n}\right)^{2/3}$, tổng độ phức tạp thời gian đạt cực tiểu là $O\left(n^{2/3}(\log\log n)^{1/3}\right)$.
-   Nếu $h$ là hàm nhân tính, thì khi $z=n^{2/3}$, tổng độ phức tạp thời gian đạt cực tiểu là $O(n^{2/3})$.

Áp dụng tối ưu này không cần toàn bộ giá trị tại điểm của $f,g$, mà chỉ cần giá trị của chúng tại $1\le x\le z$. Vì thuật toán này cũng thu được giá trị của $h$ tại $1\le x\le z$, nên khi $h$ đóng vai trò biến trung gian, ta cũng có thể tận dụng giá trị tại điểm của $h$ để tối ưu các bước tính tiếp theo. Sàng khối của một hàm số học, kết hợp thêm các giá trị tại điểm này, tạo thành một dạng sàng khối nâng cao: chúng là toàn bộ thông tin cần thiết để tính tổng tiền tố của tích chập trong thời gian $O(n^{2/3+\varepsilon})$.

### Tích chập sàng khối nhanh

Kiến thức tiên quyết: [Biến đổi Fourier nhanh](../poly/fft.md)

???+ warning "Lưu ý"
    Người mới bắt đầu có thể bỏ qua phần này.

Mục này trình bày thuật toán tích chập sàng khối nhanh do Chu Khang Dương (Zhou Kangyang) đề xuất trong luận văn đội tuyển quốc gia năm 2024. Thuật toán có thể tính giá trị của tích chập $\mathcal S_h$ từ hai sàng khối $\mathcal S_f$ và $\mathcal S_g$ trong thời gian $O(\sqrt{n}\log^2n)$. Thuật toán này không phụ thuộc vào thông tin giá trị tại điểm bổ sung hay tính nhân tính của hàm số học, nhưng cài đặt tương đối phức tạp.

Bài toán tích chập sàng khối muốn tính tổng tiền tố của

$$
h(z) = \sum_{xy=z} f(x)g(y)
$$

tại các điểm trong sàng khối $D(n) = \{\left\lfloor n / t\right\rfloor : 1\le t \le n\}$. Đối với bài toán này, một đóng góp đơn lẻ có thể được đánh dấu bởi $(x,y,t)$, tức là quá trình cộng số hạng $f(x)g(y)$ vào tổng tiền tố tại $\left\lfloor n / t\right\rfloor$. Thuật toán chia các đóng góp này thành nhiều nhóm để xử lý.

Trước hết, xét đóng góp của tất cả các điểm có $x > \sqrt{n}$ vào dãy tổng tiền tố này; các đóng góp có $y > \sqrt{n}$ được xử lý tương tự. Vì mọi đóng góp phải thỏa mãn $xy \le \lfloor n / t\rfloor$, tức $xyt \le n$, nên chỉ cần duyệt mọi cặp $(t, y)$ có thể, sử dụng kỹ thuật tổng tiền tố cùng thông tin trong sàng khối $\mathcal S_f$, ta có thể tính phần đóng góp này trong thời gian $O(\sum_{t,y: ty\le\sqrt{n}} 1) = O(\sqrt{n}\log n)$.

Tiếp theo, xét phần đóng góp thỏa mãn $\left\lfloor n / t\right\rfloor\le\sqrt{n}$. Phần này cũng có thể hoàn thành bằng cách vét cạn tất cả các cặp $(x,y)$ có thể, với độ phức tạp thời gian vẫn là $O(\sum_{x,y:xy\le\sqrt{n}}1) = O(\sqrt{n}\log n)$. Phần này thực chất thu được $\lfloor\sqrt{n}\rfloor$ giá trị đầu tiên của hàm $h$ trong $D(n)$.

Xét phần đóng góp còn lại, tức các đóng góp thỏa mãn $x,y\le\sqrt{n}$ và $\left\lfloor n / t\right\rfloor > \sqrt{n}$. Mọi đóng góp phải thỏa mãn $xyt\le n$, hay nói cách khác là $\ln x + \ln y \le \ln(n/t)$. Lấy một số dương $S$, ta có thể dùng $\lceil S\ln x\rceil + \lceil S\ln y\rceil \le S\ln(n/t)$ để xấp xỉ điều kiện này. Định nghĩa các đa thức $\sigma_f(u)$ và $\sigma_g(u)$ sao cho hệ số $[u^k]\sigma_f$ và $[u^k]\sigma_g$ của chúng lần lượt bằng tổng của $f(x)$ với $\lceil S\ln x\rceil = k$ và tổng của $g(y)$ với $\lceil S\ln y\rceil = k$ (chỉ xét phần $x,y\le\sqrt{n}$). Sử dụng biến đổi Fourier nhanh (FFT), ta thu được tích $\sigma_f\sigma_g$, trong đó hệ số $[u^k](\sigma_f\sigma_g)$ biểu thị tổng của $f(x)g(y)$ khi $\lceil S\ln x\rceil + \lceil S\ln y\rceil = k$. Từ đó, chỉ cần với mỗi $\lfloor n/t\rfloor$ còn lại trong $D(n)$ tìm giá trị $k$ lớn nhất thỏa mãn $k \le S\ln(n/t)$, ta sẽ thu được giá trị ước lượng cho phần đóng góp này.

Cuối cùng, hiệu chỉnh sai số của phần đóng góp này. Trước đó ta đã dùng điều kiện chặt hơn $\lceil S\ln x\rceil + \lceil S\ln y\rceil \le S\ln(n/t)$ để xấp xỉ $\ln x + \ln y \le \ln(n/t)$, nên có thể bỏ sót một số đóng góp. Điều này chỉ xảy ra khi $\lceil S\ln x\rceil + \lceil S\ln y\rceil > S\ln(n/t)$, do đó ta có

$$
S\ln x + 1 +  S\ln y + 1 \ge \lceil S\ln x\rceil + \lceil S\ln y\rceil >  S\ln(n/t) \ge S\ln x + S\ln y.
$$

Điều này tương đương với

$$
xyt \in (n\mathrm{e}^{-2/S},n].
$$

Đây là một đoạn có độ dài $O(n/S)$. Duyệt tất cả các đóng góp $(x,y,t)$ có thể nằm trong đoạn này và kiểm tra từng bộ xem có bị bỏ sót hay không, ta có thể hoàn tất việc hiệu chỉnh sai số. Để duyệt nhanh tất cả các đóng góp trong đoạn, trước tiên có thể sàng toàn bộ các số nguyên tố không vượt quá $\sqrt{n}$, rồi dùng các số nguyên tố này chia các số nguyên trong đoạn; thừa số còn lại chắc chắn là số nguyên tố lớn hơn $\sqrt{n}$, từ đó thu được phân tích thừa số nguyên tố của mọi số nguyên trong đoạn, và suy ra có thể duyệt nhanh tất cả các bộ $(x,y,t)$ có thể.

Xét độ phức tạp thời gian của việc tính phần đóng góp cuối cùng này. Khi ước lượng đóng góp, ta cần nhân các đa thức có độ dài $S\log n$, tốn thời gian $O(S\log n\log(S\log n))$. Khi hiệu chỉnh sai số, độ phức tạp thời gian tiền xử lý phân tích thừa số nguyên tố là $O(\sqrt{n}+(n/S)\log\log n)$, và độ phức tạp thời gian duyệt toàn bộ đóng góp trong đoạn là $O(\sum_{k\in(n\mathrm{e}^{-2/S},n]}d_3(k))$, trong đó $d_3(n)$ biểu thị số cách phân tích $n$ thành tích của ba số nguyên có thứ tự. Một kết quả trong lý thuyết số giải tích[^piltz] chỉ ra rằng:

$$
\sum_{k\le n}d_3(k) = nP(\log n) + O(n^{43/96+\varepsilon}),
$$

trong đó $P(\cdot)$ là một đa thức bậc hai. Vì hai bước đầu đã có độ phức tạp thời gian là $O(\sqrt{n}\log n)$, bỏ qua mọi số hạng $o(\sqrt{n}\log n)$, độ phức tạp thời gian của bước tính phần đóng góp cuối cùng là

$$
O\left(S\log n\log(S\log n) + \dfrac{n}{S} \log^2n\right).
$$

Chọn $S = \sqrt{n}$, ta thu được độ phức tạp thời gian là $O(\sqrt{n}\log^2n)$. Đây cũng là tổng độ phức tạp thời gian của thuật toán.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/hyperbola/fast_bs_conv.cpp:core"
    ```

## Sàng Dujiao

Phần trước đã thảo luận cách tính tổng tiền tố của tích chập Dirichlet của các hàm số học. Mục này xét quá trình nghịch đảo của nó: cho $f \ast g = h$, trong đó $f,h$ đã biết, hãy tính tổng tiền tố của $g$

$$
G(n) = \sum_{x=1}^ng(x).
$$

Nói cách khác, mục này xét việc tính tổng tiền tố của thương giữa hai hàm số học theo nghĩa tích chập Dirichlet. Trong mục này luôn giả sử $f(1)\neq 0$ để đảm bảo $f$ khả nghịch.

Để làm điều này, đặt $x_0 > n$ trong biểu thức của phương pháp hyperbol Dirichlet, ta thu được

$$
H(n) = \sum_{x=1}^{n}f(x)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right).
$$

Giải trực tiếp theo $G(n)$, ta có

$$
G(n) = \dfrac{1}{f(1)}\left(H(n)-\sum_{x=2}^nf(x)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right)\right).
$$

Đây chính là công thức của sàng Dujiao. Thực tế, với mọi $x_0 \ge 1$, ta luôn có

$$
G(n) = \dfrac{1}{f(1)}\left(H(n)-\sum_{x=2}^{\lfloor x_0\rfloor}f(x)G\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right) - \sum_{y=1}^{\lfloor y_0\rfloor}F\left(\left\lfloor\dfrac{n}{y}\right\rfloor\right)g(y) + F(\lfloor x_0\rfloor)G(\lfloor y_0\rfloor)\right).
$$

Dù ở dạng nào, đây cũng là một hệ thức truy hồi cho $G(n)$. Để tính giá trị $G(n)$, ta cần tính giá trị của $G$ tại $D(n)\setminus\{n\}$. Vì $D(n)$ có [cấu trúc đệ quy](./sqrt-decomposition.md#tính-chất), tức là với $m\in D(n)$ thì luôn có $D(m)\subseteq D(n)$, nên trong toàn bộ quá trình tính đệ quy, ta chỉ cần tính giá trị của $G$ tại mỗi phần tử thuộc $D(n)$ đúng một lần. Nói cách khác, khi tính $G(n)$, ta thực chất thu được cả sàng khối $\mathcal S_g(n)$ của $g$.

Khi cài đặt cụ thể, có thể dùng phương pháp đệ quy kết hợp ghi nhớ (memoization) để tránh tính lặp lại. Tất nhiên, cũng có thể dùng phương pháp lặp, tính lần lượt giá trị $G$ tại từng điểm trong $D(n)$ theo thứ tự tăng dần. Khi đó, các tổng trong công thức có thể tính bằng phân khối số học hoặc bằng phương pháp hyperbol Dirichlet.

Độ phức tạp của các cách cài đặt này là như nhau. Vì sàng Dujiao luôn cho ra sàng khối, độ phức tạp của sàng Dujiao thực chất tương đương với độ phức tạp tính sàng khối. Nếu thông tin đã biết chỉ là sàng khối của $F,H$, thì độ phức tạp của sàng Dujiao là $O(n^{3/4})$; nếu với một $z\ge\sqrt{n}$ nào đó, ta có thể tiền xử lý các giá trị tại điểm của $g$ tại $1\le x \le z$ trong thời gian $T_0(z)$, thì độ phức tạp của sàng Dujiao là

$$
O\left(T_0(z) + \dfrac{n}{\sqrt{z}}\right).
$$

Khi $g$ là hàm nhân tính, có thể áp dụng sàng tuyến tính, tức $T_0(z)=\Theta(z)$, do đó điểm tiền xử lý tối ưu là $z = n^{2/3}$, tổng độ phức tạp thời gian là $O(n^{2/3})$; trong trường hợp tổng quát hơn, tổng độ phức tạp thời gian là $O(n^{2/3}(\log n)^{1/3})$. Tất cả đều hoàn toàn nhất quán với phân tích ở phần sàng khối.

??? warning "Khi cài đặt đệ quy, không dùng ghi nhớ sẽ dẫn đến sai lệch độ phức tạp"
    Trong công thức sàng Dujiao, việc tính giá trị $G(n)$ phụ thuộc vào giá trị của $G$ trên $D(n)\setminus\{n\}$. Điểm mấu chốt đảm bảo độ phức tạp ở đây là nhận ra cấu trúc đệ quy của tập $D(n)$: khi $m\in D(n)$ thì $D(m)\subseteq D(n)$. Lợi dụng tính chất này, ta có thể tăng tốc tính toán bằng ghi nhớ. Sau khi dùng ghi nhớ, như đã chỉ ra ở trên, độ phức tạp của thuật toán là $O(n^{3/4})$. Điều cần lưu ý ở đây là nếu không dùng ghi nhớ, độ phức tạp thuật toán sẽ bị sai.
    
    Giả sử khi không dùng ghi nhớ, độ phức tạp để tính $G(n)$ bằng đệ quy là $T(n)$. Khi đó, ta có
    
    $$
    \begin{aligned}
    T(n) &= \Theta(\sqrt{n}) + \sum_{d\in D(n),~d\neq n}T(d)\\
    &= \Theta(\sqrt{n}) + \sum_{x=1}^{\lfloor n/\lfloor\sqrt{n}\rfloor\rfloor - 1} T(x) + \sum_{x = 2}^{\lfloor\sqrt{n}\rfloor}T\left(\left\lfloor\dfrac{n}{x}\right\rfloor\right).
    \end{aligned}
    $$
    
    Sử dụng ý tưởng chứng minh tương tự [Định lý thợ](../../basic/complexity.md#định-lý-master), có thể chỉ ra rằng số hạng cuối cùng chi phối tốc độ tăng của biểu thức này, và $T(n)\in\Theta(n^\alpha)$, trong đó $\alpha\approx 1.73$ là nghiệm của $\zeta(\alpha)=2$.

Khi áp dụng sàng Dujiao để tính tổng tiền tố của hàm số học $g$, điều quan trọng là tìm được các hàm $f,h$ thích hợp sao cho $h=f\ast g$ và sàng khối của cả $f,h$ đều dễ tính. Đôi khi, các hàm $f,h$ như vậy là hiển nhiên; đôi khi cần suy luận bằng các tính chất của tích chập Dirichlet, hoặc cũng có thể tìm phân tích tương ứng thông qua việc tính hàm sinh Dirichlet hoặc chuỗi Bell (khi thỏa mãn tính nhân tính). Các ví dụ dưới đây minh họa những trường hợp này.

## Bài tập ví dụ

Mục này giới thiệu một số bài toán tính tổng tiền tố của hàm số học.

???+ example "[AtCoder Regular Contest 116 C - Multiple Sequences](https://atcoder.jp/contests/arc116/tasks/arc116_c)"
    Cho hai số nguyên dương $N$ và $M$. Cần tính xem có bao nhiêu dãy $A$ độ dài $N$ thỏa mãn $1 \le A_i \le M$ và $A_i$ chia hết $A_{i+1}$. Đáp án lấy modulo $998244353$. Giới hạn: $1 \le N, M \le 2\times 10^5$.

??? note "Lời giải"
    Gọi số lượng dãy độ dài $n$ có $A_n=m$ là $f_n(m)$. Khi đó, đáp án cuối cùng chính là $\sum_{m=1}^M f_N(m)$. Để tính $f_n(m)$, xét phương pháp quy hoạch động (DP). Công thức truy hồi là:
    
    $$
    f_n(m) = \sum_{k\mid m}f_{n-1}(k).
    $$
    
    Sử dụng ký hiệu tích chập Dirichlet, có thể viết $f_n = f_{n-1}\ast 1$, trong đó $1$ là hàm hằng số học. Lưu ý rằng $f_1 = 1$, quy nạp ta có $f_n = 1 ^{\ast n}$. Nghĩa là $f_n$ là tích chập của $n$ hàm hằng. Đáp án cuối cùng chính là tổng tiền tố của $f_N$. Vì trong quá trình chỉ liên quan đến các hàm nhân tính, áp dụng phương pháp tính tổng tiền tố tích chập Dirichlet đã giới thiệu ở trên, mỗi lần tính tổng tiền tố của một tích chập chỉ tốn thời gian $O(M^{2/3})$; kết hợp với phương pháp [lũy thừa nhanh](../binary-exponentiation.md), chỉ cần tính $O(\log N)$ lần tổng tiền tố tích chập là thu được giá trị tổng tiền tố của $f_N$. Độ phức tạp thời gian tổng thể là $O(M^{2/3}\log N)$.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/hyperbola/hyperbola.cpp"
    ```

???+ example "[P4213 【Mẫu】Sàng Dujiao (Sum)](https://www.luogu.com.cn/problem/P4213)"
    Gọi $\mu$ và $\varphi$ lần lượt là hàm Möbius và hàm Euler. Tính giá trị của $S_1(n)= \sum_{i=1}^{n} \mu(i)$ và $S_2(n)= \sum_{i=1}^{n} \varphi(i)$. Giới hạn: $1\leq n<2^{31}$.

??? note "Lời giải"
    Chú ý các hệ thức tích chập Dirichlet:
    
    $$
    \varepsilon = \mu \ast 1,~ \operatorname{id} = \varphi \ast 1.
    $$
    
    Trong đó, $\varepsilon(n) = [n=1]$ là hàm đơn vị của tích chập Dirichlet, $\operatorname{id}(n) = n$ là hàm đồng nhất, và $1(n) = 1$ là hàm hằng. Vì tổng tiền tố của cả ba hàm này đều có thể tính trong thời gian $O(1)$ và chúng đều là hàm nhân tính, nên bằng phương pháp sàng Dujiao đã trình bày ở trên ta có thể tính được trong thời gian $O(n^{2/3})$.
    
    Đối với việc tính tổng tiền tố của hàm Euler, một cách khác là sử dụng [nghịch đảo Möbius](./mobius.md). Chú ý rằng
    
    $$
    \begin{aligned}
    S_2(n) &= \sum_{i=1}^n\varphi(i) = \sum_{i=1}^n\sum_{j=1}^i[i\perp j] \\
    &= \sum_{i=1}^n\sum_{j=1}^i\sum_d\mu(d)[d\mid i][d\mid j] \\
    &= \sum_d\mu(d)\dfrac{1}{2}\left\lfloor\dfrac{n}{d}\right\rfloor\left(\left\lfloor\dfrac{n}{d}\right\rfloor+1\right).
    \end{aligned}
    $$
    
    Trong quá trình phân khối số học, cần dùng tổng tiền tố của $\mu(d)$, và giá trị này có thể tiền xử lý bằng sàng Dujiao. Độ phức tạp thời gian vẫn là $O(n^{2/3})$.

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/du/du_1.cpp"
    ```

???+ example "[「LuoguP3768」Bài toán toán học đơn giản](https://www.luogu.com.cn/problem/P3768)"
    Cho $p,n$, tính
    
    $$
    \sum_{i=1}^n\sum_{j=1}^nij\cdot\gcd(i,j)\pmod p.
    $$
    
    Giới hạn: $n\leq 10^{10}$, $5\times 10^8\leq p\leq 1.1\times 10^9$ và $p$ là số nguyên tố.

??? note "Lời giải"
    Sử dụng tính chất của [hàm Euler](./euler-totient.md), thực hiện biến đổi nghịch đảo như sau:
    
    $$
    \begin{aligned}
    T(n) &= \sum_{i=1}^n\sum_{j=1}^nij\cdot\gcd(i,j)\\
    &= \sum_{i=1}^n\sum_{j=1}^nij\sum_d\varphi(d)[d\mid i][d\mid j]\\
    &= \sum_d\varphi(d)\left(\sum_{i=1}^{\lfloor n/d\rfloor}id\right)\left(\sum_{j=1}^{\lfloor n/d\rfloor}jd\right)\\
    &= \sum_d d^2\varphi(d) F\left(\left\lfloor\dfrac{n}{d}\right\rfloor\right)^2.
    \end{aligned}
    $$
    
    Trong đó, $F(n) = \dfrac{1}{2}n(n+1)$. Biểu thức này có thể tính bằng phân khối số học, nhưng cần tiền xử lý tổng tiền tố của $d^2\varphi(d)$.
    
    Để làm điều này, có thể sử dụng sàng Dujiao. Đặt $f(n)=(\operatorname{id}^2\varphi)(n)$ và $S(n)=\sum_{i=1}^n f(i)$. Chìa khóa để áp dụng sàng Dujiao là xây dựng hàm $g$ sao cho cả $f\ast g$ và $g$ đều có thể tính tổng nhanh chóng. Phần trên đã thảo luận cách tiền xử lý tổng tiền tố của $\varphi$ bằng sàng Dujiao, vốn chỉ cần dùng hệ thức $\operatorname{id} = \varphi\ast 1$. So với $\varphi$, hàm $f$ ở đây có thêm $\operatorname{id}^2$. Vì $\operatorname{id}$ là hàm nhân tính hoàn toàn, theo [tính chất](./dirichlet.md#tính-chất) của tích chập Dirichlet, chỉ cần nhân tương tự từng số hạng với $\operatorname{id}^2$, ta thu được
    
    $$
    \operatorname{id}^3 = f \ast \operatorname{id}^2.
    $$
    
    Vì tổng tiền tố của $\operatorname{id}^2(n)=n^2$ và $\operatorname{id}^3(n)=n^3$ đều có thể tính trong thời gian $O(1)$, tổng tiền tố của $f$ có thể được tiền xử lý trong thời gian $O(n^{2/3})$. Kết hợp với phân khối số học, tổng độ phức tạp thời gian vẫn là $O(n^{2/3})$.
    
    Một phương pháp khác để biểu diễn hàm nhân tính tương tự dưới dạng thương của hai hàm (theo nghĩa tích chập Dirichlet) là sử dụng [hàm sinh Dirichlet](./dirichlet.md#hàm-sinh-dirichlet).

??? note "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/du/du_2.cpp"
    ```

## Bài tập luyện tập

-   [AtCoder Xmas Contest 2019 D - Sum of (-1)^f(n)](https://atcoder.jp/contests/xmascon19/tasks/xmascon19_d)

## Tài liệu tham khảo và chú thích

-   Nhậm Chi Châu (Ren Zhizhou). 2016. *Các phương pháp tính tổng hàm nhân tính* (积性函数求和的几种方法). Luận văn ứng viên đội tuyển Olympic Tin học Trung Quốc năm 2016.
-   Chu Khang Dương (Zhou Kangyang). 2024. *Một số tiến triển về bài toán tính tổng hàm nhân tính* (关于积性函数求和问题的一些进展). Luận văn ứng viên đội tuyển Olympic Tin học Trung Quốc năm 2024.
-   [Dirichlet hyperbola method - Wikipedia](https://en.wikipedia.org/wiki/Dirichlet_hyperbola_method)
-   [Phân tích độ phức tạp thời gian và không gian của sàng Dujiao - riteme.site](https://riteme.site/blog/2018-9-11/time-space-complexity-dyh-algo.html)
-   [Trình bày rút gọn các phương pháp tính tổng hàm số học thường dùng trong OI - negiizhao - UOJ](https://negiizhao.blog.uoj.ac/blog/7165)
-   [Dirichlet 積と、数論関数の累積和 by maspy](https://maspypy.com/dirichlet-%e7%a9%8d%e3%81%a8%e3%80%81%e6%95%b0%e8%ab%96%e9%96%a2%e6%95%b0%e3%81%ae%e7%b4%af%e7%a9%8d%e5%92%8c)
-   [Dirichlet convolution. Part 1: Fast prefix sum computations by adamant - Codeforces](https://codeforces.com/blog/entry/117635)

[^piltz]: [Piltz divisor problem - Divisor summatory function - Wikipedia](https://en.wikipedia.org/wiki/Divisor_summatory_function#Piltz_divisor_problem)
