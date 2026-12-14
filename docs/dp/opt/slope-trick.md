## Giới thiệu

Đối với một lớp các bài toán Quy hoạch động (DP) hai chiều, nếu hàm giá trị $f(i,x)$ của nó với mỗi $i$ cố định đều là hàm lồi theo $x$, thì việc coi toàn bộ hàm $f(i,\cdot)$ như trạng thái tại $i$ và duy trì sai phân (hoặc độ dốc) của nó

$$
\Delta f(i,x) = f(i,x+1)-f(i,x)
$$

thay vì chính hàm đó, thường có thể giúp tối ưu hóa quá trình chuyển trạng thái. Tư tưởng tối ưu hóa DP này được gọi là Slope Trick.

???+ info "«Độ dốc»"
    Vì các hàm xuất hiện trong phần lớn bài toán chỉ nhận giá trị tại các điểm nguyên, nên gọi là sai phân hay độ dốc không có sự khác biệt về bản chất; bài viết này thống nhất gọi là độ dốc (slope) theo tên gọi Slope Trick.

Trong các bài toán cụ thể, cách duy trì độ dốc có thể khác nhau. Nếu phạm vi giá trị của độ dốc khá hẹp, việc duy trì các điểm mà độ dốc thay đổi (tức các điểm gãy) sẽ thuận tiện hơn; còn nếu miền xác định của hàm khá hẹp, việc duy trì trực tiếp dãy độ dốc có thể thuận tiện hơn. Trong những trường hợp phức tạp hơn, có thể cần duy trì đồng thời giá trị độ dốc của mỗi đoạn và độ dài của đoạn đó. Dù cách duy trì cụ thể là gì, bản chất của lớp bài toán này đều là tận dụng việc dãy độ dốc thay đổi rất ít trong quá trình chuyển trạng thái để đơn giản hóa phép chuyển. Do đó, tất cả chúng đều có thể được gọi là Slope Trick.

## Hàm lồi

Trước khi thảo luận các bài toán cụ thể, cần tìm hiểu các tính chất cơ bản của hàm lồi, cũng như cách độ dốc của hàm lồi thay đổi khi thực hiện các phép biến đổi khác nhau trên nó.

### Hàm lồi trên trục số thực

Định nghĩa tổng quát hơn của hàm lồi được đưa ra trên $\mathbf R$.

![](../images/slope-trick/epigraph-convex-def.svg)

???+ abstract "Hàm lồi trên $\mathbf R$"
    Nếu hàm $f:\mathbf R\rightarrow\mathbf R\cup\{\pm\infty\}$ thỏa mãn
    
    $$
    f(\alpha x+(1-\alpha)y) \le \alpha f(x)+(1-\alpha)f(y)
    $$
    
    với mọi $x,y\in\mathbf R$ và $\alpha\in(0,1)$, thì hàm $f$ được gọi là **hàm lồi** (convex function), trong đó quy tắc tính toán với $\pm\infty$ được quy định là $\pm\infty$ nhân với bất kỳ số thực dương nào hoặc cộng với bất kỳ số thực nào đều bằng chính nó, và với mọi số thực $x\in\mathbf R$ đều có $-\infty<x<+\infty$.

Tất nhiên, nếu đổi dấu bất đẳng thức thành $\ge$, ta tương ứng gọi nó là hàm lõm[^convex-def]. Vì với hàm lõm $f$, ta luôn có $-f$ là hàm lồi, nên mục này chỉ xét hàm lồi.

???+ info "Bài viết này chỉ xét hàm lồi chuẩn"
    Để tránh phải thảo luận giá trị của $\infty-\infty$ và các phân tích phức tạp không cần thiết, khi bàn về các khái niệm liên quan đến hàm lồi, bài viết này luôn mặc định hàm không nhận giá trị $-\infty$, và không phải lúc nào cũng bằng $+\infty$. Một hàm lồi như vậy được gọi là **hàm lồi chuẩn** (proper convex function). Điều này đã đủ để hiểu các nội dung liên quan trong lập trình thi đấu.

Tất nhiên, hàm $f$ thường không được xác định trên mọi số thực. Nếu miền xác định của hàm $f$ chỉ là một tập con của $\mathbf R$, ta có thể mở rộng nó thành hàm trên $\mathbf R$:

$$
\tilde f(x) = \begin{cases} f(x), & x\in\operatorname{dom}f,\\ +\infty,& x\notin\operatorname{dom}f.\end{cases}
$$

Khi đó, $f$ được gọi là hàm lồi khi và chỉ khi hàm $\tilde f$ tương ứng thỏa mãn định nghĩa hàm lồi ở trên. Do đó, nếu không có chỉ dẫn đặc biệt, miền xác định của các hàm lồi được đề cập trong bài viết này đều là tập số thực $\mathbf R$. Hiển nhiên, hàm lồi $f$ chỉ có thể nhận giá trị hữu hạn trên một khoảng (tức là một tập con lồi của $\mathbf R$).

???+ example "Ví dụ đơn giản"
    Các ví dụ phổ biến về hàm lồi bao gồm:
    
    1.  Hàm hằng: $f(x)=c$, với $c\in\mathbf R$;
    2.  Hàm bậc nhất: $f(x)=kx+b$, với $k,b\in\mathbf R$ và $k\neq 0$;
    3.  Hàm giá trị tuyệt đối: $f(x)=|x-a|$, với $a\in\mathbf R$;
    4.  Kết quả của việc thu hẹp bất kỳ hàm lồi nào lên một khoảng, ví dụ $0_{[a,b]}(x)$ (trong ngữ cảnh giải tích lồi còn gọi là hàm chỉ thị của $[a,b]$).

Tất nhiên, ta có thể kết hợp ra những hàm lồi phức tạp hơn thông qua các phép biến đổi bảo toàn tính lồi được đề cập ở phần sau.

### Hàm lồi trên tập điểm rời rạc

Trong lập trình thi đấu, nhiều hàm chỉ được xác định tại một số giá trị nguyên. Trong trường hợp tổng quát, chúng không phải là hàm lồi (theo định nghĩa ở trên), vì miền xác định của chúng không còn là tập lồi nữa. Để xử lý trường hợp này, cần định nghĩa riêng tính lồi của hàm trên tập điểm rời rạc. Nói một cách đơn giản, trước tiên cần nội suy tuyến tính cho hàm để mở rộng miền xác định của nó ra một khoảng, sau đó mới xét tính lồi của nó.

![](../images/slope-trick/epigraph-convex-discrete.svg)

???+ abstract "Hàm lồi trên tập điểm rời rạc"
    Giả sử $S\subset\mathbf R$ là một tập điểm rời rạc, tức là với mọi đoạn đóng $[a,b]$, $S\cap[a,b]$ đều là tập hữu hạn. Với hàm $f:S\rightarrow\mathbf R\cup\{\pm\infty\}$, ta có thể định nghĩa hàm $\tilde f:\mathbf R\rightarrow\mathbf R\cup\{\pm\infty\}$ sao cho:
    
    -   Khi $x\in S$, $\tilde f(x)=f(x)$,
    -   Khi $x\in(\inf S,\sup S)\setminus S$, đặt $s_-=\max\{s\in S:s\le x\}$, $s_+=\min\{s\in S:s\ge x\}$, thì
    
        $$
        \tilde f(x) = \dfrac{s_+-x}{s_+-s_-}f(s_-)+\dfrac{x-s_-}{s_+-s_-}f(s_+),
        $$
    -   Khi $x\notin[\inf S,\sup S]$, $\tilde f(x)=+\infty$.
    
    Khi đó, nếu $\tilde f(x)$ là hàm lồi trên $\mathbf R$, ta gọi $f(x)$ là **hàm lồi** trên $S$.

Vì xử lý hàm lồi trên $\mathbf R$ thuận tiện hơn, nên khi bài viết này nhắc đến hàm lồi mà không giải thích gì thêm thì đều chỉ hàm lồi trên $\mathbf R$. Nếu một hàm trong bài viết chỉ cho giá trị tại một số điểm nguyên, thì giá trị của nó tại các số thực khác được xác định bởi $\tilde f$ trong định nghĩa, tức là tương đương với việc thảo luận trực tiếp hàm tuyến tính từng khúc $\tilde f$ tương ứng.

Hàm lồi trên tập số nguyên $\mathbf Z$ có một định nghĩa tương đương trực quan hơn:

???+ note "Định nghĩa tương đương của hàm lồi trên $\mathbf Z$"
    Hàm $f:\mathbf Z\rightarrow\mathbf R\cup\{\pm\infty\}$ là hàm lồi khi và chỉ khi
    
    $$
    f(x)-f(x-1)\le f(x+1)-f(x)
    $$
    
    đúng với mọi $x\in\mathbf Z$.

??? note "Chứng minh"
    Mệnh đề này là hệ quả đơn giản từ đặc trưng độ dốc của hàm lồi.
    
    Nếu $f$ là hàm lồi trên $\mathbf Z$, thì theo tính không giảm của độ dốc, ta có
    
    $$
    \Delta f(x-1,x)\le \Delta f(x-1,x+1) \le\Delta f(x,x+1).
    $$
    
    Đây chính là điều kiện nêu trên.
    
    Ngược lại, nếu điều kiện trên thỏa mãn, thì với mọi $x_1<x_2$, ta đều có
    
    $$
    \Delta f(x_1,x_2) = \dfrac{1}{x_2-x_1}\sum_{i=x_1}^{x_2-1}\left(f(i+1)-f(i)\right).
    $$
    
    Điều này tương đương với trung bình cộng của tất cả các sai phân thỏa mãn $x_1\le i<x_2$. Nếu $x_2$ tăng thêm một, tương đương với việc chèn thêm một sai phân lớn hơn; nếu $x_1$ tăng thêm một, tương đương với việc loại bỏ một sai phân nhỏ nhất. Cả hai thao tác này đều làm giá trị trung bình không giảm. Điều đó chứng tỏ độ dốc $\Delta f(x_1,x_2)$ không giảm, tức là $f$ là hàm lồi trên $\mathbf Z$.

Nói cách khác, chỉ cần độ dốc (sai phân) đơn điệu không giảm, dãy số này có thể được xem như một hàm lồi trên $\mathbf Z$.

### Hai đặc trưng của hàm lồi

Thực ra, cách đặc trưng hàm lồi bằng độ dốc cũng có thể mở rộng cho trường hợp tổng quát.

???+ note "Đặc trưng độ dốc của hàm lồi"
    Giả sử $S$ là $\mathbf R$ hoặc một tập con rời rạc của nó, thì hàm $f:S\rightarrow\mathbf R\cup\{\pm\infty\}$ là hàm lồi khi và chỉ khi độ dốc
    
    $$
    \Delta f(x_1,x_2) = \dfrac{f(x_2)-f(x_1)}{x_2-x_1}
    $$
    
    với mọi $x_1,x_2\in S$ và $x_1<x_2$ đều là hàm không giảm theo cả $x_1$ và $x_2$.

??? note "Chứng minh"
    Với hàm $f(x)$ trên $\mathbf R$ và $x_1<x_2$, với $\alpha\in(0,1)$, đặt $x_3=\alpha x_1+(1-\alpha)x_2$, khi đó
    
    $$
    \Delta f(x_1,x_3) \le \Delta f(x_1,x_2) \le \Delta f(x_3,x_2)
    $$
    
    tương đương với
    
    $$
    \dfrac{f(x_3)-f(x_1)}{1-\alpha} \le f(x_2)-f(x_1) \le \dfrac{f(x_2)-f(x_3)}{\alpha}.
    $$
    
    Cả hai bất đẳng thức ở hai phía đều tương đương với $f(x_3)\le\alpha f(x_1)+(1-\alpha)f(x_2)$, tức tính lồi của hàm $f(x)$.
    
    Với hàm $f(x)$ trên tập con rời rạc $S$ của $\mathbf R$, điều kiện cần của tính không giảm của độ dốc có thể suy ra từ tính lồi của $\tilde f(x)$. Bây giờ ta cần chứng minh điều kiện đủ, tức chỉ cần chứng minh $\Delta\tilde f(x_1,x_2)$ cũng không giảm. Giả sử $S=\{s_i\}$ với $s_i$ tăng ngặt theo $i$, và giả sử $s_{i_1}\le x_1\le s_{i_1+1}$ và $s_{i_2}\le x_2\le s_{i_2+1}$, hiển nhiên $i_1\le i_2$. Đặt $\Delta_i=\Delta f(s_i,s_{i+1})$, khi đó ta có thể chứng minh $\Delta_{i_1}\le\Delta\tilde f(x_1,x_2)\le\Delta_{i_2}$.
    
    Chia làm hai trường hợp. Nếu $i_1=i_2$, thì $\Delta_{i_1}=\Delta\tilde f(x_1,x_2)=\Delta_{i_2}$, bất đẳng thức hiển nhiên đúng. Ngược lại, ta có
    
    $$
    \Delta\tilde f(x_1,x_2) = \dfrac{1}{x_2-x_1}\left((s_{i_1+1}-x_1)\Delta_{i_1}+(x_2-s_{i_2})\Delta_{i_2}+\sum_{j=i_1+1}^{i_2-1}(s_{j+1}-s_j)\Delta_j\right).
    $$
    
    Theo tính tăng của độ dốc trên $S$, $\Delta_i$ tăng theo $i$, nên $\Delta_{i_1}\le\Delta\tilde f(x_1,x_2)\le\Delta_{i_2}$.
    
    Sử dụng kết luận này, với $x_1<x_2$ và $\alpha\in(0,1)$, đặt $x_3=\alpha x_1+(1-\alpha)x_2$, và chọn $i_3$ sao cho $s_{i_3}\le x_3\le s_{i_3+1}$, ta có
    
    $$
    \Delta\tilde f(x_1,x_3) \le \Delta_{i_3} \le \Delta\tilde f(x_3,x_2).
    $$
    
    Thay biểu thức của $x_3$ vào, ta thu được tính lồi của $\tilde f(x)$.

Độ dốc đơn điệu không giảm có thể được xem là một định nghĩa tương đương của hàm lồi. Chính vì độ dốc của hàm lồi có tính đơn điệu, nên khi duy trì độ dốc, ta thường cần chọn các cấu trúc dữ liệu như [Heap (Hàng đợi ưu tiên)](../../ds/heap.md) hoặc [Cây tìm kiếm nhị phân cân bằng](../../ds/bst.md).

Bài viết này cũng sẽ sử dụng một đặc trưng tương đương khác của hàm lồi. Với hàm $f:\mathbf R\rightarrow\mathbf R\cup\{\pm\infty\}$, ta có thể xét vùng nằm phía trên đồ thị của hàm trong mặt phẳng, tức là

$$
\operatorname{epi} f = \{(x,y)\in\mathbf R^2 : y\ge f(x)\}.
$$

Vùng này còn được gọi là **epigraph** (tập trên đồ thị) của hàm $f$. Tính lồi của hàm tương đương với tính lồi của epigraph của nó:

???+ note "Đặc trưng epigraph của hàm lồi"
    Hàm $f:\mathbf R\rightarrow\mathbf R\cup\{\pm\infty\}$ là hàm lồi khi và chỉ khi $\operatorname{epi}f$ là một tập lồi trong $\mathbf R^2$.

??? note "Chứng minh"
    Nếu $f$ là hàm lồi, thì với $(x_1,y_1),(x_2,y_2)\in\operatorname{epi}f$ và $\alpha\in(0,1)$ bất kỳ, ta có
    
    $$
    \alpha y_1+(1-\alpha)y_2 \ge \alpha f(x_1)+(1-\alpha)f(x_2) \ge f(\alpha x_1+(1-\alpha) x_2).
    $$
    
    Do đó, $\alpha(x_1,y_1)+(1-\alpha)(x_2,y_2)\in\operatorname{epi}f$.
    
    Ngược lại, nếu $\operatorname{epi}f$ là tập lồi, thì với mọi $x_1<x_2$ và $\alpha\in(0,1)$, ta có
    
    $$
    \alpha(x_1,f(x_1))+(1-\alpha)(x_2,f(x_2)) \in \operatorname{epi}f.
    $$
    
    Điều này tương đương với $\alpha f(x_1)+(1-\alpha)f(x_2)\ge f\left(\alpha x_1+(1-\alpha)x_2\right)$, tức tính lồi của $f$.

Lát nữa ta sẽ thấy, bằng cách sử dụng epigraph, có thể liên hệ tích chập cận dưới (infimal convolution) của hàm lồi với tổng Minkowski của tập lồi.

## Các phép biến đổi trên hàm lồi

Tiếp theo, bài viết giới thiệu một số phép biến đổi bảo toàn tính lồi thường gặp trong Slope Trick.

### Tổ hợp tuyến tính không âm

Với các hàm lồi $f$, $g$ và các số thực không âm $\alpha,\beta\ge0$, hàm $\alpha f+\beta g$ cũng là hàm lồi. Hơn nữa,

$$
\Delta(\alpha f+\beta g) = \alpha\Delta f + \beta\Delta g.
$$

Do đó, nếu đã duy trì độ dốc của các hàm lồi $f$ và $g$, để thu được độ dốc của tổ hợp tuyến tính không âm $\alpha f+\beta g$, ta chỉ cần tính từng đoạn một.

Trong các bài toán duy trì độ dốc, thường có một hàm có dạng khá đơn giản; khi đó có thể dùng đánh dấu lười (lazy tag) để giảm độ phức tạp chỉnh sửa. Trong các bài toán duy trì điểm gãy, để tính các điểm gãy độ dốc của $f+g$, chỉ cần gộp các điểm gãy độ dốc của $f$ và $g$ lại với nhau.

### Tích chập cận dưới (Tổng Minkowski)

Một thao tác phổ biến khác trên hàm lồi là tích chập cận dưới. Với hai hàm $f$ và $g$, hàm

$$
h(x) = \inf_{y\in\mathbf R}f(y)+g(x-y)
$$

được gọi là **tích chập cận dưới**[^inf-conv] (infimal convolution) của $f$ và $g$. Nếu $f$ và $g$ đều là hàm lồi, thì tích chập cận dưới của chúng cũng là hàm lồi.

![](../images/slope-trick/epigraph-convex-minkowski.svg)

??? example "Giải thích hình minh họa"
    Như minh họa trong hình, để tìm tích chập cận dưới $h$ của $f$ và $g$, ta có thể coi mỗi điểm trên đồ thị của $f$ (đường nét đứt màu đỏ ở hình thứ ba) như gốc tọa độ, và vẽ đồ thị của $g$ (đường nét đứt màu xanh ở hình thứ ba) trong hệ tọa độ tương ứng. Khi gốc tọa độ di chuyển dọc theo đồ thị của $f$, đường bao quỹ đạo di chuyển của đồ thị (epigraph) của $g$ (tức bao lồi dưới) chính là đồ thị của $h$. Có thể thấy, mỗi đoạn độ dốc của $h$ đều hoặc là một đoạn độ dốc của $f$, hoặc là một đoạn độ dốc của $g$: chúng chỉ được sắp xếp lại theo thứ tự độ lớn của độ dốc. Trong quá trình này, vai trò của $f$ và $g$ có thể hoán đổi cho nhau, tức là cho đồ thị của $f$ di chuyển dọc theo đồ thị của $g$ thì kết quả thu được vẫn nhất quán.

Về mặt trực quan hình học, $\operatorname{epi}h$ chính là [Tổng Minkowski](../../geometry/convex-hull.md#tổng-minkowski) của $\operatorname{epi}f$ và $\operatorname{epi}g$. Nếu $f$ và $g$ đều là hàm tuyến tính từng khúc, thì $h$ cũng là hàm tuyến tính từng khúc, và các đoạn độ dốc của nó có thể xem như kết quả của việc gộp (rồi sắp xếp lại) các đoạn độ dốc của $f$ và $g$.

??? note "Chứng minh"
    Giả sử $f,g$ đều là hàm lồi, $h$ là tích chập cận dưới của chúng. Giả sử $x_1<x_2$ và $\alpha\in(0,1)$. Theo định nghĩa tích chập cận dưới, với mọi $\varepsilon>0$, tồn tại $y_i,z_i\in\mathbf R$ sao cho $y_i+z_i=x_i$ và
    
    $$
    h(x_i) + \varepsilon > f(y_i) + g(z_i).
    $$
    
    Do đó, kết hợp với tính lồi của $f,g$ và định nghĩa của $h$, ta có
    
    $$
    \begin{aligned}
    \alpha h(x_1)+(1-\alpha)h(x_2) + \varepsilon 
    &> \alpha f(y_1) + (1-\alpha) f(y_2) + \alpha g(z_1) + (1-\alpha) g(z_2)\\
    &\ge f\left(\alpha y_1+(1-\alpha)y_2\right) + g\left(\alpha z_1+(1-\alpha)z_2\right)\\
    &\ge h(\alpha x_1+(1-\alpha)x_2).
    \end{aligned}
    $$
    
    Vì $\varepsilon>0$ được chọn tùy ý, nên
    
    $$
    \alpha h(x_1)+(1-\alpha)h(x_2) \ge h(\alpha x_1+(1-\alpha)x_2).
    $$
    
    Từ đó suy ra tính lồi của $h$.
    
    Tiếp theo, đối với trực quan hình học, nói một cách chặt chẽ, chỉ có thể chứng minh kết luận sau:
    
    $$
    \operatorname{epi} f + \operatorname{epi} g\subseteq \operatorname{epi}h \subseteq \operatorname{cl}(\operatorname{epi} f + \operatorname{epi} g).
    $$
    
    Trong đó, $\operatorname{cl}$ ký hiệu bao đóng.
    
    Với mọi $(x,y)\in\operatorname{epi} f + \operatorname{epi} g$, đều tồn tại $(x_1,y_1)\in\operatorname{epi} f$ và $(x_2,y_2)\in\operatorname{epi} g$ sao cho $x=x_1+x_2$ và
    
    $$
    y = y_1+y_2 \ge f(x_1)+g(x_2) \ge h(x_1+x_2)=h(x).
    $$
    
    Do đó, $(x,y)\in\operatorname{epi}h$. Điều này chứng tỏ $\operatorname{epi} f + \operatorname{epi} g\subseteq \operatorname{epi}h$.
    
    Ngược lại, với mọi $(x,y)\in\operatorname{epi}h$, ta có $y\ge h(x)$. Theo định nghĩa của $h$, với mọi $\varepsilon>0$, đều tồn tại $x_1+x_2=x$ sao cho
    
    $$
    y + \varepsilon > f(x_1) + g(x_2).
    $$
    
    Đặt $y_1=f(x_1)$ và $y_2=g(x_2)$, ta có $y+\varepsilon>y_1+y_2$. Điều này chứng tỏ với mọi $\varepsilon>0$, đều có $(x_1,y_1)+(x_2,y_2)\in\operatorname{epi} f + \operatorname{epi} g$ nằm trên đoạn thẳng nối điểm $(x,y)$ và điểm $(x,y+\varepsilon)$. Cho $\varepsilon\rightarrow 0$, ta thu được $\operatorname{epi}h \subseteq \operatorname{cl}(\operatorname{epi} f + \operatorname{epi} g)$.
    
    Vì vậy, chỉ cần $\operatorname{epi} f + \operatorname{epi} g$ là tập đóng, thì ta có $\operatorname{epi} f + \operatorname{epi} g = \operatorname{epi}h$. Một điều kiện để điều này thỏa mãn là $f$ và $g$ đều là hàm lồi chuẩn và [nửa liên tục dưới](https://en.wikipedia.org/wiki/Semi-continuity). Đối với các ứng dụng trong lập trình thi đấu, điều này là quá đủ, chẳng hạn các hàm tuyến tính từng khúc luôn thỏa mãn những điều kiện này.

Trong các bài toán thực tế, nếu một trong hai hàm $f$ và $g$ có số lượng đoạn độ dốc ít, ta có thể chèn trực tiếp các đoạn độ dốc ít hơn vào tập đoạn độ dốc nhiều hơn; ngược lại, có thể cần dùng các phương pháp như [Gộp theo kích thước (Heuristic Merge)](../../graph/dsu-on-tree.md) hoặc [Mergeable Heap](../../ds/heap.md) để giảm độ phức tạp tổng thể của việc gộp, hoặc tìm cách xử lý tương ứng tùy theo bài toán cụ thể.

### Phép lấy cực trị

Giá trị lớn nhất của hai hàm lồi vẫn là một hàm lồi, nhưng giá trị nhỏ nhất của hai hàm lồi chưa chắc đã là một hàm lồi.

Nhiều phép lấy giá trị nhỏ nhất phổ biến có thể đưa về tích chập cận dưới:

???+ example "Ví dụ"
    -   $f(x)=\min_{y\in [x+a,x+b]}g(y)$ vẫn là hàm lồi, vì nó có thể xem là tích chập cận dưới:
    
        $$
        f(x) = \min_{y\in\mathbf R}g(y) + 0_{[-b,-a]}(x-y).
        $$
    -   $f(x)=\min\{g(x-a_i)+b_i\}$ là hàm lồi trên $\mathbf Z$, miễn là $g(x)$ là hàm lồi trên $\mathbf Z$, và hàm $h:a_i\mapsto b_i$ xác định trên tập hữu hạn $\{a_i\}\subset\mathbf Z$ cũng là hàm lồi trên tập rời rạc đó. Điều này là do hàm $\tilde f(x)$ sau khi mở rộng có thể xem là tích chập cận dưới:
    
        $$
        \tilde f(x) = \min_{y\in\mathbf R}\tilde h(y)+\tilde g(x-y).
        $$
    
        Do đó, hàm $f(x)$ trước khi mở rộng cũng là hàm lồi.

Nhưng không phải mọi phép lấy giá trị nhỏ nhất đều bảo toàn tính lồi.

???+ example "Phản ví dụ"
    Giả sử $g(x)$ là hàm lồi, hàm $f(x)=\min\{g(x-1)+kx,g(x)\}$ không nhất thiết là hàm lồi.

Trong một số bài toán đặc biệt, mặc dù công thức chuyển trạng thái của quy hoạch động có thể viết dưới dạng giá trị nhỏ nhất của hai hàm lồi và khó đưa về dạng tích chập cận dưới, nhưng hàm giá trị vẫn bảo toàn được tính lồi. Khi xử lý thực tế, thường cần kết hợp viết chương trình thử nghiệm (xuất bảng giá trị) và dự đoán để tìm ra cách chuyển độ dốc hợp lý cho loại bài toán này.

Sau khi hiểu rõ hàm lồi và các phép biến đổi phổ biến của nó, ta có thể thông qua các bài toán cụ thể để hiểu phương pháp tối ưu hóa DP bằng Slope Trick. Các bài tập ví dụ trong bài viết này được chia đại khái thành hai nhóm: duy trì điểm gãy và duy trì độ dốc, nhằm giúp hiểu rõ các thao tác thường gặp và chi tiết cài đặt của hai cách duy trì này. Tuy nhiên, như đã nhấn mạnh ở trên, cách duy trì không phải là bản chất của Slope Trick; cần lựa chọn cách duy trì đoạn độ dốc phù hợp dựa trên yêu cầu của từng bài toán cụ thể.

## Duy trì điểm gãy

Nhóm bài toán này thường xuất hiện trong các bài toán cần cực tiểu hóa tổng của một số biểu thức giá trị tuyệt đối. Vì trong các bài toán này, giá trị tuyệt đối của độ dốc của hàm giá trị không lớn, nên việc duy trì các điểm gãy nơi độ dốc thay đổi sẽ thuận tiện hơn.

Duy trì điểm gãy là duy trì các điểm mà tại đó độ dốc của hàm tuyến tính từng khúc thay đổi. Tương đương với việc đối với mỗi đoạn độ dốc $[l_i,r_i]$ có độ dốc $k_i$, ta chỉ duy trì thông tin đầu mút của nó mà không cần duy trì thêm bản thân độ dốc; do đó, mỗi khi độ dốc thay đổi trong loại bài toán này, nó chỉ nên thay đổi một lượng cố định. Chẳng hạn, nếu duy trì tập điểm gãy $\xi_{-s}\le\cdots\le\xi_{-1}\le\xi_{1}\le\cdots\le\xi_{t}$, điều đó tương đương với việc nói rằng: trong khoảng $[\xi_{-1},\xi_1]$ độ dốc bằng $0$; đi sang trái qua mỗi điểm gãy, độ dốc giảm đi một; đi sang phải qua mỗi điểm gãy, độ dốc tăng thêm một; do đó, trong khoảng $[\xi_2,\xi_3]$, độ dốc là $2$, trong khoảng $[\xi_{-3},\xi_{-2}]$, độ dốc là $-2$, v.v. Biểu diễn bằng ngôn ngữ hình thức, hàm có thể được viết thông qua các điểm gãy độ dốc như sau:

$$
f(x) = f(\xi_1) + \sum_{i=-s}^{-1}\max\{\xi_i-x,0\} + \sum_{i=1}^{t}\max\{x-\xi_i,0\}.
$$

Giá trị nhỏ nhất của nó chính là $f(\xi_{-1})=f(\xi_1)$, và có thể đạt được tại bất kỳ vị trí nào trong đoạn $[\xi_{-1},\xi_1]$.

![](../images/slope-trick/epigraph-convex-kinks.svg)

### Bài tập ví dụ: Dãy tăng với chi phí nhỏ nhất

???+ example "[\[BalticOI 2004\] Sequence](https://www.luogu.com.cn/problem/P4331)"
    Cho dãy số $\{a_i\}$ có độ dài $n$, hãy tìm dãy tăng ngặt $\{b_i\}$ sao cho $\sum_i|a_i-b_i|$ nhỏ nhất, in ra giá trị nhỏ nhất và một phương án tối ưu $\{b_i\}$ bất kỳ.

??? note "Lời giải"
    Trước hết, $\{b_i\}$ tăng ngặt tương đương với $\{b'_i\}=\{b_i-i\}$ không giảm. Vì vậy, ta chỉ cần tìm dãy không giảm $\{b'_i\}=\{b_i-i\}$ có sai khác nhỏ nhất so với $\{a'_i\}=\{a_i-i\}$ rồi khôi phục lại thành dãy $\{b_i\}$.
    
    Xét lời giải DP ngây thơ. Gọi $f_i(x)$ là độ chênh lệch nhỏ nhất giữa $i$ số đầu tiên đã chọn và $i$ số đầu tiên của $\{a'_i\}$, khi đã chọn $i$ số đầu tiên của dãy $\{b'_i\}$ và số thứ $i$ không vượt quá $x$:
    
    $$
    f_i(x) = \min\sum_{j=1}^i|a'_j-b'_j|\text{ s.t. }b'_1\le b'_2\le\cdots\le b'_i\le x.
    $$
    
    Dễ dàng thu được công thức chuyển trạng thái:
    
    $$
    f_i(x) = \min_{y\le x}f_{i-1}(y)+|a'_i-y|.
    $$
    
    Trạng thái ban đầu là $f_0(x)\equiv 0$, và kết quả cuối cùng cần tìm là $\min_xf_n(x)$. Áp dụng các phép biến đổi hàm lồi đã đề cập ở trên, để chuyển từ $f_{i-1}(x)$ sang $f_i(x)$, cần thực hiện hai bước biến đổi:
    
    1.  Đầu tiên, cộng thêm $|a'_i-x|$, điều này tương đương với việc tăng thêm $-1$ vào tất cả các đoạn độ dốc trong khoảng $(-\infty,a'_i]$, và tăng thêm $1$ vào tất cả các đoạn độ dốc trong khoảng $[a'_i,+\infty)$;
    2.  Lấy giá trị nhỏ nhất của hàm thu được, biến $g(x)=f_{i-1}(x)+|a'_i-x|$ thành $f_i(x)=\min_{y\le x}g(y)$. Theo phân tích ở trên, điều này tương đương với việc lấy tích chập cận dưới của $g(x)$ và $0_{[0,+\infty)}$. Vì hàm sau chỉ có một đoạn độ dốc có độ dốc bằng $0$ kéo dài vô hạn sang phải, nên việc chèn nó vào các đoạn độ dốc của $g(x)$ tương đương với việc xóa bỏ toàn bộ các đoạn có độ dốc dương trong đó.
    
    Sau khi làm rõ các thao tác này, ta đã có thể dùng trực tiếp cây tìm kiếm nhị phân cân bằng để duy trì mọi đoạn độ dốc, nhưng mã nguồn khá phức tạp. Lưu ý rằng trong bài toán này độ dốc mỗi lần thay đổi tối đa $1$, nên giá trị tuyệt đối của mọi độ dốc đều không vượt quá $n$. Thay vì duy trì trực tiếp các đoạn độ dốc, chuyển sang duy trì các điểm gãy độ dốc sẽ thuận tiện hơn nhiều.
    
    Giả sử tập điểm gãy của $f_{i-1}(x)$ là $\xi_{-k}\le\cdots\le\xi_{-1}\le\xi_{1}\le\cdots\le\xi_{\ell}$. Khi đó, hai bước thao tác trên lần lượt tương ứng với:
    
    1.  Thêm một điểm gãy $a'_i$ của đoạn độ dốc âm và một điểm gãy $a'_i$ của đoạn độ dốc dương;
    2.  Loại bỏ toàn bộ các điểm gãy $\xi_1,\cdots,\xi_{\ell}$ của các đoạn độ dốc dương.
    
    Khi cài đặt thực tế, vì sau mỗi lần thao tác kết thúc đều không còn điểm gãy nào của đoạn độ dốc dương, tức là các điểm gãy độ dốc có dạng $\xi_{-k}\le\cdots\le\xi_{-1}$, hơn nữa thao tác luôn xảy ra tại giao điểm giữa đoạn độ dốc âm và dương, nên chỉ cần duy trì một max-heap lưu toàn bộ các điểm gãy là đủ. Hai bước thao tác lần lượt tương ứng với:
    
    1.  Chèn hai lần giá trị $a'_i$;
    2.  Lấy phần tử ở đỉnh heap ra (pop).
    
    Tất nhiên, sau mỗi lần kết thúc đều cần duy trì giá trị nhỏ nhất hiện tại của hàm. Vì sau khi kết thúc thao tác không còn đoạn độ dốc dương, giá trị nhỏ nhất của hàm chính là giá trị của nó tại đỉnh của max-heap. Giả sử đỉnh heap trước mỗi lần thao tác là $\xi_{-1}$, giá trị nhỏ nhất là $f_{i-1}(\xi_{-1})$. Vì đỉnh heap bị pop ra là điểm gãy nhỏ nhất của đoạn độ dốc dương, giá trị nhỏ nhất của hàm chính bằng giá trị của hàm tại điểm đó, nên chỉ cần tính trực tiếp giá trị của hàm tại đỉnh heap trước khi pop là được, tức là
    
    $$
    f_{i-1}(\max\{a'_i,\xi_{-1}\})+|\max\{a'_i,\xi_{-1}\}-a'_i|=f_{i-1}(\xi_{-1})+\max\{0,\xi_{-1}-a'_i\}.
    $$
    
    Trong đó, hạng tử thứ nhất bằng nhau là vì $f_{i-1}(x)$ không có đoạn độ dốc dương. Do đó, mỗi lần chỉ cần cộng dồn liên tục $\max\{0,\xi_{-1}-a'_i\}$ vào giá trị nhỏ nhất là được.
    
    Bài toán này còn yêu cầu in ra một phương án tối ưu. Vì khi kết thúc thao tác cuối cùng, nghiệm tối ưu chính là đỉnh heap, nên giá trị của $b'_n$ có thể xác định trực tiếp. Nếu đã biết nghiệm tối ưu thứ $i$ là $b'_i$, để tìm nghiệm tối ưu của $f_{i-1}(x)$ thỏa mãn $x\le b'_i$, chỉ cần lưu ý rằng vì $f_{i-1}(x)$ là hàm lồi nên càng gần điểm cực tiểu toàn cục của nó thì nghiệm càng tốt; do đó chỉ cần ghi lại điểm cực tiểu toàn cục của $f_{i-1}(x)$, rồi lấy giá trị nhỏ nhất giữa nó và $b'_i$ là sẽ thu được $b'_{i-1}$ tối ưu.
    
    Độ phức tạp thời gian là $O(n\log n)$.
    
    ```cpp
    --8<-- "docs/dp/code/opt/slope-trick/sequence.cpp"
    ```

Bài tập mẫu:

-   [Codeforces 713 C. Sonya and Problem Without a Legend](https://codeforces.com/problemset/problem/713/C)
-   [Luogu P2893 \[USACO08FEB\] Making the Grade G](https://www.luogu.com.cn/problem/P2893)
-   [Luogu P4331 \[BalticOI 2004\] Sequence 数字序列](https://www.luogu.com.cn/problem/P4331)
-   [Luogu P4597 序列 sequence](https://www.luogu.com.cn/problem/P4597)
-   [AtCoder 第 2 回 ドワンゴからの挑戦状 予選 E - 花火](https://atcoder.jp/contests/dwango2016-prelims/tasks/dwango2016qual_e)

### Bài tập ví dụ: Trường hợp chuyển trạng thái có ràng buộc

???+ example "[\[NOISG 2018 Finals\] Safety](https://www.luogu.com.cn/problem/P11598)"
    Cho dãy số $\{a_i\}$ có độ dài $n$, hãy tìm dãy số $\{b_i\}$ thỏa mãn $|b_i-b_{i-1}|\le h$ đúng với mọi $1<i\le n$, sao cho $\sum_i|a_i-b_i|$ nhỏ nhất, in ra giá trị nhỏ nhất.

??? note "Lời giải"
    Nội dung nhìn chung tương tự bài toán trước, chỉ có điều ràng buộc của dãy $\{b_i\}$ đã thay đổi. Tương tự, gọi $f_i(x)$ là tổng độ chênh lệch nhỏ nhất của $i$ số đầu tiên khi số thứ $i$ lấy giá trị $x$:
    
    $$
    f_i(x) = \min\sum_{j=1}^i|a_j-b_j|\text{ s.t. }|b_{j-1}-b_j|\le h,\forall 1<j\le i,~b_i=x.
    $$
    
    Từ đó, ta có công thức chuyển trạng thái:
    
    $$
    f_i(x) = |a_i-x| + \min_{|y-x|\le h} f_{i-1}(y). 
    $$
    
    Điều kiện ban đầu là $f_0(x)\equiv 0$. Kết quả cuối cùng cần tìm vẫn là $\min_xf_n(x)$.
    
    Phân tách bước chuyển trạng thái thành các thao tác trên hàm lồi gồm hai bước:
    
    1.  Đầu tiên lấy giá trị nhỏ nhất của $f_{i-1}(x)$, biến thành $\min_{|y-x|\le h} f_{i-1}(y)$, điều này tương đương với tích chập cận dưới của $f_{i-1}(x)$ và $0_{[-h,h]}(x)$;
    2.  Sau đó cộng hàm thu được với $|a_i-x|$.
    
    Cũng vì độ dốc mỗi lần chỉ thay đổi một, ta có thể xét việc duy trì các điểm gãy. Như vậy, hai bước thao tác này có thể mô tả thành:
    
    1.  Dịch chuyển toàn bộ các đoạn độ dốc âm sang trái $h$ đơn vị, dịch chuyển toàn bộ các đoạn độ dốc dương sang phải $h$ đơn vị;
    2.  Chèn hai lần giá trị $a_i$.
    
    Rõ ràng, đối với bài toán này, việc duy trì riêng các đoạn độ dốc âm và dương sẽ thuận tiện hơn. Vì các thao tác chủ yếu tập trung quanh đoạn có độ dốc bằng không, nên ta nghĩ đến việc sử dụng [Hai heap đối đỉnh](../../ds/binary-heap.md#cặp-heap-đối-đỉnh), tức là lần lượt dùng max-heap và min-heap để duy trì các điểm gãy của đoạn độ dốc âm và đoạn độ dốc dương. Thao tác tịnh tiến toàn bộ các điểm gãy được thực hiện bằng đánh dấu lười (lazy tag). Thao tác bước hai cần chèn một giá trị $a_i$ vào mỗi heap; hơn nữa, sau khi chèn xong, đỉnh của max-heap chưa chắc vẫn nhỏ hơn hoặc bằng đỉnh của min-heap. Lúc này, chỉ cần hoán đổi hai đỉnh heap cho đến khi quan hệ thứ tự giữa hai đỉnh được thỏa mãn.
    
    Cuối cùng, xét cách cập nhật giá trị nhỏ nhất trong quá trình thao tác. Vì thao tác tịnh tiến ở bước đầu không làm thay đổi giá trị nhỏ nhất, nên chỉ cần xét thao tác hoán đổi đỉnh heap. Giả sử $\xi_{-1}>\xi_1$, khi hoán đổi đỉnh heap $\xi_{-1}$ và $\xi_1$, hàm số chuyển từ
    
    $$
    \max\{0,\xi_{-1}-x\}+\max\{0,x-\xi_1\}
    $$
    
    thành
    
    $$
    \max\{0,\xi_{1}-x\}+\max\{0,x-\xi_{-1}\}.
    $$
    
    Trong quá trình này, hình dạng hàm số không đổi, chỉ tịnh tiến xuống dưới một đoạn $|\xi_{-1}-\xi_1|$. Do đó, để hàm số trước và sau khi hoán đổi đỉnh heap không đổi, chỉ cần cộng thêm $|\xi_{-1}-\xi_1|$ vào giá trị nhỏ nhất là được.
    
    Độ phức tạp thời gian của thuật toán vẫn là $O(n\log n)$, vì sau mỗi lần thêm phần tử, thao tác hoán đổi đỉnh heap thực hiện tối đa một lần.
    
    ```cpp
    --8<-- "docs/dp/code/opt/slope-trick/safety.cpp"
    ```

Bài tập mẫu:

-   [Luogu P4272 \[CTSC2009\] 序列变换](https://www.luogu.com.cn/problem/P4272)
-   [Luogu P11598 \[NOISG 2018 Finals\] Safety](https://www.luogu.com.cn/problem/P11598)
-   [AtCoder Beginner Contest 217 H - Snuketoon](https://atcoder.jp/contests/abc217/tasks/abc217_h)
-   [AtCoder Regular Contest 070 E - NarrowRectangles](https://atcoder.jp/contests/arc070/tasks/arc070_c)
-   [AtCoder Regular Contest 123 D - Inc, Dec - Decomposition](https://atcoder.jp/contests/arc123/tasks/arc123_d)

## Duy trì độ dốc

Còn có một số bài toán mà việc duy trì độ dốc sẽ thuận tiện hơn. Loại bài toán này thường cũng có thể giải bằng tư tưởng [Tham lam quay lui](../../basic/greedy.md#cách-giải-tham-lam-hối-hận-regret-greedy) hoặc mô phỏng luồng chi phí cực tiểu. Trong mô hình luồng chi phí cực tiểu, chi phí nhỏ nhất thường là hàm lồi của lưu lượng luồng, điều này cung cấp cơ sở cho việc sử dụng Slope Trick.

### Bài tập ví dụ: Bài toán giao dịch cổ phiếu

???+ example "[Codeforces 865 D. Buy Low Sell High](https://codeforces.com/problemset/problem/865/D)"
    Cho dãy giá cổ phiếu trong $n$ ngày $\{p_i\}$ (đều là số dương), ban đầu nắm giữ $0$ cổ phiếu, mỗi ngày có thể mua một cổ phiếu, bán một cổ phiếu hoặc không giao dịch, hãy tìm lợi nhuận tối đa sau $n$ ngày.

??? note "Lời giải"
    Trước hết xét lời giải DP ngây thơ. Gọi $f_i(x)$ là lợi nhuận tối đa khi kết thúc ngày thứ $i$ với số cổ phiếu đang nắm giữ là $x\ge 0$, khi đó
    
    $$
    f_i(x) = \max\{f_{i-1}(x-1)-p_i,f_{i-1}(x),f_{i-1}(x+1)+p_i\}.
    $$
    
    Trạng thái ban đầu là $f_0(0)=0$, và với mọi $x\neq 0$, ta có $f_0(x)=-\infty$. Đáp án của bài toán chính là $f_n(0)$.
    
    Để chuyển từ $f_{i-1}(x)$ sang $f_i(x)$, cần qua hai bước biến đổi:
    
    1.  Thực hiện tích chập cận trên giữa $f_{i-1}(x)$ và hàm tuyến tính từng khúc $\tilde h_i(x)$ (hiển nhiên là hàm lõm) tương ứng với hàm
    
        $$
        h_i(x) = \begin{cases}p_i,&x=-1,\\0,&x=0,\\-p_i,&x=1\end{cases}
        $$
    
    2.  Vì làm như vậy sẽ khiến hàm có giá trị hữu hạn trên khoảng $[-1,0)$, mâu thuẫn với yêu cầu $x\ge 0$, nên cần cắt lấy phần của hàm trên $[0,+\infty)$.
    
    Chuyển chúng thành sự thay đổi của các đoạn độ dốc, ta được hai bước như sau:
    
    1.  Chèn một đoạn độ dốc có độ dài $2$ và độ dốc $-p_i$;
    2.  Xóa đoạn có độ dốc lớn nhất và độ dài bằng $1$ trong số các đoạn có độ dốc hữu hạn.
    
    Vì độ dài của các đoạn độ dốc luôn là số tự nhiên, nên ta có thể duy trì nhiều đoạn độ dốc có độ dài bằng một, nhờ đó chỉ cần ghi lại độ dốc của mỗi đoạn là đủ. Vì chỉ cần thao tác chèn và truy cập giá trị lớn nhất, nên chỉ cần một max-heap. Thao tác gồm hai bước:
    
    1.  Chèn hai lần giá trị $-p_i$;
    2.  Lấy phần tử ở đỉnh heap ra (pop).
    
    Còn cần duy trì giá trị $f_i(0)$. Vì giá trị của hàm thu được sau bước một tại $x=-1$ chính là $f_{i-1}(0)+p_i$, nên giá trị của nó tại $x=0$ chính bằng giá trị này cộng với đỉnh heap sắp bị pop ra — nó chính là độ dốc của hàm trên đoạn $[-1,0]$. Vì việc cắt bỏ không làm thay đổi giá trị của hàm tại $x=0$, nên đây chính là $f_i(0)$.
    
    So sánh cài đặt thuật toán này với mã nguồn của [Dãy tăng với chi phí nhỏ nhất](#bài-tập-ví-dụ-dãy-tăng-với-chi-phí-nhỏ-nhất) ở trên, có thể thấy thuật toán này tương đương với việc tìm chi phí nhỏ nhất để biến giá cổ phiếu thành một dãy không tăng.
    
    Độ phức tạp thời gian là $O(n\log n)$.
    
    ```cpp
    --8<-- "docs/dp/code/opt/slope-trick/stock.cpp"
    ```

Bài tập mẫu:

-   [Codeforces 865 D. Buy Low Sell High](https://codeforces.com/problemset/problem/865/D)

### Bài tập ví dụ: Bài toán vận chuyển đất đá

???+ example "[\[USACO16OPEN\] Landscaping P](https://www.luogu.com.cn/problem/P2748)"
    Cho hai dãy $\{a_i\}$ và $\{b_i\}$ có độ dài $n$, lần lượt biểu thị lượng đất hiện có và lượng đất cần thiết của khu vườn thứ $i$ (không được thừa cũng không được thiếu). Giá mua một đơn vị đất đặt vào khu vườn bất kỳ là $X$, giá chuyển đi một đơn vị đất từ khu vườn bất kỳ là $Y$, giá vận chuyển một đơn vị đất từ khu vườn $i$ sang khu vườn $j$ là $Z|i-j|$. Tìm chi phí nhỏ nhất để đáp ứng nhu cầu của tất cả các khu vườn. ($a_i,b_i\le 10$)

??? note "Lời giải"
    Xét lời giải DP ngây thơ. Gọi $f_i(x)$ là chi phí nhỏ nhất khi đáp ứng đủ nhu cầu của $i$ khu vườn đầu tiên và còn dư ròng $x$ đơn vị đất chuyển sang các khu vườn phía sau. Nếu $x<0$, điều đó tương đương với việc thiếu hụt ròng $|x|$ đơn vị đất cần được vận chuyển từ các khu vườn phía sau tới. Khi đó, ta có thể viết công thức chuyển trạng thái:
    
    $$
    f_i(x) = \min_{y\in\mathbf R} f_{i-1}(y) + |y|Z + h((x-y)+(b_i-a_i)).
    $$
    
    Trong đó, hàm $h(\delta)$ biểu thị chi phí khi lượng đất mua ròng tại khu vườn hiện tại là $\delta$, tức là
    
    $$
    h(\delta) = \max\{0,\delta\}X + \max\{0,-\delta\}Y = \max\{\delta X,-\delta Y\}.
    $$
    
    Hàm này hiển nhiên là hàm lồi. Ý nghĩa của công thức chuyển trạng thái này là:
    
    -   Khi lượng đất dư ròng của $i-1$ khu vườn trước là $y$, chi phí nhỏ nhất là $f_{i-1}(y)$;
    -   Chi phí vận chuyển lượng đất dư ròng (hoặc thiếu hụt) giữa $i$ và $i-1$ là $|y|Z$;
    -   Thông qua việc mua bán, điều chỉnh lượng đất của khu vườn thứ $i$ từ $a_i$ thành $b_i$, đồng thời điều chỉnh lượng đất dư ròng từ $y$ thành $x$, chi phí nhỏ nhất là $h((x-y)+(b_i-a_i))$.
    
    Trạng thái ban đầu là $f_0(0)=0$, và với mọi $x\neq 0$, ta có $f_0(x)=+\infty$. Đáp án của bài toán chính là $f_n(0)$.
    
    Việc biến đổi hàm $f_{i-1}(x)$ thành $f_i(x)$ có thể chia làm ba bước:
    
    1.  Đầu tiên, cộng thêm $|x|Z$, thu được $f_{i-1}(x)+|x|Z$;
    2.  Sau đó, lấy tích chập cận dưới với $h(x)$, thu được $\min_{y\in\mathbf R}f_{i-1}(y)+|y|Z+h(x-y)$;
    3.  Cuối cùng, tịnh tiến hàm sang trái $(b_i-a_i)$ đơn vị.
    
    Chuyển thành thao tác trên các đoạn độ dốc, cũng chia làm ba bước:
    
    1.  Cộng thêm $-Z$ vào toàn bộ các đoạn độ dốc bên trái gốc tọa độ, cộng thêm $Z$ vào toàn bộ các đoạn độ dốc bên phải gốc tọa độ;
    2.  Thay thế toàn bộ các đoạn độ dốc nhỏ hơn $-Y$ thành $-Y$, thay thế toàn bộ các đoạn độ dốc lớn hơn $X$ thành $X$;
    3.  Tịnh tiến toàn bộ các đoạn độ dốc sang trái $(b_i-a_i)$ đơn vị.
    
    Trong đề bài gốc, $a_i$ và $b_i$ rất nhỏ, nên chỉ cần duy trì một số đoạn độ dốc có độ dài bằng $1$ là đủ. Tuy có vô số đoạn độ dốc, nhưng chúng có cận trên $X$ và cận dưới $-Y$, và số lượng đoạn độ dốc nằm chặt giữa hai cận này không nhiều. Vì không liên quan đến thao tác chèn vào giữa, ta có thể dùng hai ngăn xếp (stack) để duy trì các đoạn độ dốc ở hai bên gốc tọa độ, các thao tác cộng trên đoạn và lấy cực trị trên đoạn đều thực hiện bằng đánh dấu lười (lazy tag). Ba bước thao tác trên lần lượt tương ứng với:
    
    1.  Đặt lazy tag cho hai ngăn xếp trái và phải, bên trái cộng $-Z$, bên phải cộng $Z$;
    2.  Mỗi khi lấy phần tử ra khỏi ngăn xếp, đều lấy giá trị lớn nhất với $-Y$ và nhỏ nhất với $X$. Nếu ngăn xếp trái rỗng thì lấy ra $-Y$. Nếu ngăn xếp phải rỗng thì lấy ra $X$;
    3.  Lấy $(b_i-a_i)$ phần tử ở đỉnh ngăn xếp trái đẩy sang ngăn xếp phải; tất nhiên, khi $b_i-a_i<0$ thì làm ngược lại.
    
    Khi hoán đổi đỉnh ngăn xếp, cập nhật đáp án: dịch sang trái thì trừ đi độ dốc hiện tại, dịch sang phải thì cộng thêm độ dốc hiện tại.
    
    Độ phức tạp thuật toán là $O(n\max\{a_i,b_i\})$.
    
    ```cpp
    --8<-- "docs/dp/code/opt/slope-trick/landscaping.cpp"
    ```

Bài tập mẫu:

-   [Luogu P2748 \[USACO16OPEN\] Landscaping P](https://www.luogu.com.cn/problem/P2748)
-   [Kyoto University PC 2016 H - WAAAAAAAAAAAAALL](https://atcoder.jp/contests/kupc2016/tasks/kupc2016_h)
-   [JAG Practice Contest 2017 J - Farm Village](https://atcoder.jp/contests/jag2017autumn/tasks/jag2017autumn_j)

## Bài tập luyện tập

Cuối bài viết, chúng tôi cung cấp một số bài toán từng xuất hiện trong các kỳ thi lập trình thi đấu khác nhau có thể giải quyết bằng Slope Trick để bạn đọc luyện tập.

-   [Luogu P3642 \[APIO2016\] 烟火表演](https://www.luogu.com.cn/problem/P3642)
-   [Luogu P9962 \[THUPC 2024 初赛\] 一棵树](https://www.luogu.com.cn/problem/P9962)
-   [AtCoder Beginner Contest 383 G - Bar Cover](https://atcoder.jp/contests/abc383/tasks/abc383_g)
-   [Codeforces 280 D. k-Maximum Subsequence Sum](https://codeforces.com/problemset/problem/280/D)
-   [Codeforces 280 E. Sequence Transformation](https://codeforces.com/problemset/problem/280/E)
-   [Codeforces 802 O. April Fools' Problem (hard)](https://codeforces.com/contest/802/problem/O)
-   [Codeforces 1209 H. Moving Walkways](https://codeforces.com/contest/1209/problem/H)
-   [Codeforces 1229 F. Mateusz and Escape Room](https://codeforces.com/contest/1229/problem/F)
-   [Codeforces 1534 G. A New Beginning](https://codeforces.com/problemset/problem/1534/G)
-   [Codeforces 1787 H. Codeforces Scoreboard](https://codeforces.com/problemset/problem/1787/H)
-   [2019 Summer Petrozavodsk Camp H. Honorable Mention](https://codeforces.com/gym/102331/problem/H)
-   [2018 ACM-ICPC World Finals C. Conquer The World](https://codeforces.com/gym/102482/problem/C)
-   [300iq Contest 3 F. Farm of Monsters](https://codeforces.com/gym/102538/problem/F)

## Tài liệu tham khảo và chú thích

-   [\[Tutorial\] Slope Trick - zscoder](https://codeforces.com/blog/entry/47821)
-   [Slope trick explained - Kuroni](https://codeforces.com/blog/entry/77298)
-   [Slope Trick - USACO Guide](https://usaco.guide/adv/slope-trick?lang=cpp)
-   [\[Tutorial\] Intuition on Slope Trick - maomao90](https://codeforces.com/blog/entry/103222)

[^convex-def]: Các giáo trình khác nhau có thể có tên gọi khác nhau cho hàm lồi.

[^inf-conv]: Còn thường được gọi là tích chập $\min$, tích chập $\inf$ hoặc tích chập $(\min,+)$.
