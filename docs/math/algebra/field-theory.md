Kiến thức tiên quyết: [Khái niệm cơ bản về Đại số trừu tượng](./basic.md), [Lý thuyết nhóm](./group-theory.md), [Lý thuyết vành](./ring-theory.md)

## Giới thiệu

**Lý thuyết trường** (field theory) là lý thuyết nghiên cứu về trường.

Lý thuyết trường được đề cập trong bài viết này chủ yếu là lý thuyết mở rộng trường. Trường là một cấu trúc đại số đóng đối với các phép cộng, trừ, nhân, chia; trong lập trình thi đấu thường xuyên cần lấy modulo cho số nguyên tố $p$, điều này tương đương với việc thực hiện các phép toán trên trường hữu hạn $\mathbf F_p$. Tương tự như trường hợp của trường số thực $\mathbf R$, một số bài toán sẽ thuận tiện hơn khi tính toán trên một trường lớn hơn (tức trường số phức $\mathbf C$), chẳng hạn như sử dụng [Biến đổi Fourier nhanh](../poly/fft.md) để tăng tốc phép nhân đa thức hệ số thực. Đối với trường hữu hạn cũng có thể thực hiện thao tác tương tự. Phần lớn người đọc còn tương đối xa lạ với mở rộng của trường hữu hạn, do đó việc tìm hiểu lý thuyết mở rộng trên trường tổng quát là rất hữu ích. Cuối bài viết sẽ đưa ra một số ứng dụng thuật toán cần đến mở rộng trường hữu hạn, đồng thời thảo luận ngắn gọn về mở rộng trên vành số nguyên có thể cần dùng trong một số ứng dụng.

Gắn liền mật thiết với lý thuyết trường là lý thuyết Galois. Lý thuyết này liên hệ mở rộng trường với nhóm tự đẳng cấu của nó, từ đó có thể dùng công cụ lý thuyết nhóm để hiểu các tính chất của mở rộng trường. Mặc dù lý thuyết này thường là nội dung cốt lõi của các khóa học đại số liên quan, nhưng nó khá xa vời với nội dung lập trình thi đấu, do đó bài viết này sẽ không đi sâu giới thiệu. Bạn đọc quan tâm nên tham khảo các sách chuyên khảo liên quan.

???+ info "Ký hiệu"
    Khi không gây nhầm lẫn, bài viết này có thể lược bỏ ký hiệu phép nhân của vành và trường, đồng thời viết vành $(R,+,\cdot)$ là vành $R$, viết trường $(F,+,\cdot)$ là trường $F$. Phần tử đơn vị cộng của vành và trường được gọi là phần tử không, phần tử đơn vị nhân được gọi là phần tử đơn vị. Hơn nữa, trong bài viết này $p$ luôn là số nguyên tố, còn $q$ luôn là lũy thừa của số nguyên tố và có thể viết dưới dạng $p^n$, trong đó $n$ là số nguyên dương.

## Mở rộng trường

Tương tự trường hợp nhóm và vành, có thể xây dựng khái niệm trường con và đồng cấu trường.

???+ abstract "Trường con"
    Đối với trường $F$, nếu vành con $E$ của nó cũng là một trường, thì $E$ được gọi là **trường con** (subfield) của trường $F$.

Trong đó, bất kể định nghĩa về vành và vành con xử lý phần tử đơn vị như thế nào, trường con $E$ tất yếu phải chứa phần tử đơn vị của trường $F$[^subfield-one].

???+ abstract "Đồng cấu trường"
    Đồng cấu vành $\varphi:F\rightarrow E$ từ trường $F$ vào trường $E$ cũng được gọi là **đồng cấu trường** (field homomorphism) từ trường $F$ vào trường $E$.

??? info "Cách xử lý phần tử đơn vị trong đồng cấu trường"
    Nếu khác với định nghĩa trong bài viết này, đồng cấu vành yêu cầu phần tử đơn vị ánh xạ tới phần tử đơn vị, thì đồng cấu trường đương nhiên cũng yêu cầu phần tử đơn vị ánh xạ tới phần tử đơn vị. Ngược lại, phần tử đơn vị cũng có thể ánh xạ tới phần tử không.

Vì trường chỉ có các ideal tầm thường, nên đồng cấu trường hoặc là ánh xạ toàn bộ trường tới phần tử không, hoặc tất yếu phải là ánh xạ nhúng. Điều này cho thấy việc thảo luận về đồng cấu trường có thể quy về thảo luận về trường con.

Trong trường hợp của trường, thường thì trường nhỏ hơn là trường quen thuộc hơn, vì vậy người ta thường lấy trường con làm điểm tựa để khảo sát trường lớn hơn. Đó chính là khái niệm mở rộng trường.

???+ abstract "Mở rộng trường"
    Đối với trường $F$, nếu $F$ là trường con của $E$, thì trường $E$ được gọi là **mở rộng** (extension) của trường $F$, hay **trường mở rộng**, ký hiệu là $E/F$.

???+ info "Ký hiệu mở rộng trường"
    Mặc dù giống nhau về mặt hình thức, khái niệm mở rộng trường không liên quan gì đến vành thương, không nên nhầm lẫn.

???+ example "Ví dụ"
    Trường số phức $\mathbf C$ là mở rộng của trường số thực $\mathbf R$, còn trường số thực $\mathbf R$ lại là mở rộng của trường số hữu tỷ $\mathbf Q$.

### Bậc của mở rộng trường

Đối với mở rộng trường $E/F$, trường $E$ luôn là một [không gian tuyến tính](../linear-algebra/vector-space.md) trên trường $F$. Số chiều của không gian tuyến tính này chính là bậc của mở rộng trường.

???+ abstract "Bậc của mở rộng trường"
    **Bậc** (degree) của mở rộng trường $E/F$ là số chiều khi coi $E$ như một không gian tuyến tính trên trường $F$, tức là $\dim_F(E)$, ký hiệu là $[E:F]$. Nếu bậc của mở rộng trường là hữu hạn, thì mở rộng trường được gọi là **mở rộng hữu hạn** (finite extension), ngược lại gọi là **mở rộng vô hạn** (infinite extension).

???+ example "Ví dụ"
    Bậc của mở rộng trường $\mathbf C/\mathbf R$ là $[\mathbf C:\mathbf R]$ bằng $2$, nên là mở rộng hữu hạn. Mở rộng trường $\mathbf R/\mathbf Q$ là mở rộng vô hạn.

Bậc của mở rộng trường thỏa mãn quy tắc nhân.

???+ note "Định lý"
    Giả sử $F\subseteq K\subseteq E$ đều là các trường, khi đó bậc mở rộng giữa chúng thỏa mãn $[E:F]=[E:K][K:F]$.

??? note "Chứng minh"
    Đối với trường hợp bậc mở rộng là vô hạn, điều này là hiển nhiên; ngược lại, nếu $\{\alpha_i\}$ là một cơ sở của $E$ như không gian tuyến tính trên $K$, và $\{\beta_j\}$ là một cơ sở của $K$ như không gian tuyến tính trên $F$, thì có thể kiểm chứng rằng $\{\alpha_i\beta_j\}$ là một cơ sở của $E$ như không gian tuyến tính trên $F$.

Các trường hợp được thảo luận trong bài viết này chủ yếu là mở rộng hữu hạn của trường.

### Đặc số của trường

Nghiên cứu về mở rộng trường có một điểm xuất phát tự nhiên, đó là trường con nhỏ nhất chứa phần tử đơn vị của trường $F$; trường này còn được gọi là **trường con nguyên tố** (prime subfield) của trường $F$.

Cấu trúc của trường con nguyên tố được xác định duy nhất bởi tính chất của phần tử đơn vị của trường. Đặc số của trường khái quát hóa tính chất đó.

???+ abstract "Đặc số của trường"
    **Đặc số** (characteristic) của trường $F$ là số nguyên dương $n$ nhỏ nhất sao cho $n\cdot 1=0$; nếu không tồn tại $n$ như vậy, thì nói đặc số của trường $F$ là $0$. Trong đó, $n\cdot 1$ chỉ kết quả cộng $n$ phần tử đơn vị $1$ với nhau. Nếu đặc số của trường $F$ khác $0$, thì trường $F$ được gọi là **có đặc số hữu hạn** (finite characteristic).

Đặc số của trường có thể được hiểu thông qua đồng cấu vành. Vành số nguyên $\mathbf Z$ chính là cấu trúc đóng thu được bằng cách xuất phát từ $0$ và $1$, lặp đi lặp lại các phép cộng, trừ, nhân. Nó có thể được xem như một dạng «nguyên mẫu», mọi vành chứa phần tử đơn vị đều phải «kế thừa» một phần cấu trúc của vành số nguyên[^initial-object-ring]. Do đó, đối với trường $F$, có thể xét đồng cấu vành $\varphi:\mathbf Z\rightarrow F$ và yêu cầu $\varphi(1)=1$. Đồng cấu vành như vậy được xác định duy nhất, nó ánh xạ $n\in\mathbf N_+$ tới $n\cdot 1$, tức là tổng của $n$ phần tử đơn vị $1$. Ảnh $\varphi(\mathbf Z)$ của đồng cấu này được nhúng vào trường $F$, tất yếu có đơn vị, giao hoán, không có ước của không, do đó là một miền nguyên. Vì vậy, hạt nhân $\ker\varphi$ của đồng cấu tất yếu phải là ideal nguyên tố. Ideal nguyên tố của vành số nguyên $\mathbf Z$ chỉ có thể có dạng $(n)$, trong đó $n=0$ hoặc $n$ là số nguyên tố. Số $n$ thu được như vậy chính là đặc số của trường đó.

Đặc số của trường xác định cấu trúc của trường con nguyên tố:

1.  Khi đặc số là $0$, đồng cấu $\varphi$ là đơn ánh, vành số nguyên $\mathbf Z$ được nhúng vào trường $F$. Trường số hữu tỷ $\mathbf Q$, với tư cách là trường nhỏ nhất chứa vành số nguyên, tất yếu cũng có thể nhúng vào trường $F$, nó chính là trường con nguyên tố của trường $F$;
2.  Khi đặc số là số nguyên tố $p$, ảnh $\mathbf Z/p\mathbf Z$ của đồng cấu $\varphi$ được nhúng vào trường $F$. Lúc này, $\mathbf Z/p\mathbf Z$ đã là một trường, ký hiệu là $\mathbf F_p$, nó chính là trường con nguyên tố của trường $F$.

Những thảo luận này thực chất đã chứng minh kết luận sau:

???+ note "Định lý"
    Đặc số của trường $F$ chỉ có thể là $0$ hoặc số nguyên tố $p$. Trường con nguyên tố tương ứng với trường có đặc số $0$ là $\mathbf Q$, còn trường con nguyên tố tương ứng với trường có đặc số nguyên tố $p$ là $\mathbf F_p$.

Các trường $\mathbf Q$ và $\mathbf F_p$ trong định lý cũng được gọi là **trường nguyên tố** (prime field), tức là trường chỉ có trường con là chính nó. Trường hữu hạn tất yếu có đặc số hữu hạn, vì trường có đặc số $0$ ít nhất phải chứa trường con $\mathbf Q$.

Trường có đặc số hữu hạn và trường có đặc số không thường có tính chất khác nhau. Chẳng hạn, trường có đặc số hữu hạn có các tính chất sau:

???+ note "Định lý"
    Giả sử $F$ có đặc số $p$, khi đó:
    
    1.  Trong nhóm cộng của trường $F$, cấp của mọi phần tử khác không đều là $p$, tức là với mọi $x\in F$ đều có $px=0$;
    2.  «Giấc mơ của sinh viên năm nhất» (freshman's dream), tức là với mọi $x,y\in F$ đều có $(x+y)^p=x^p+y^p$. Hơn nữa, ánh xạ $x\mapsto x^p$ là một đơn tự đồng cấu trên $F$, được gọi là **tự đồng cấu Frobenius** (Frobenius endomorphism).

??? note "Chứng minh"
    Đối với tính chất thứ nhất, chỉ cần nhận thấy $px=(p1)x=0x=0$ là được. Đối với tính chất thứ hai, chỉ cần nhận thấy trong khai triển nhị thức của $(x+y)^p$, hệ số của tất cả các số hạng khác ngoài $x^p$ và $y^p$ đều là bội của $p$, do đó theo tính chất thứ nhất ta có $(x+y)^p=x^p+y^p$. Về việc kiểm chứng $x\mapsto x^p$ là tự đồng cấu, chỉ cần kiểm chứng thêm $(xy)^p=x^py^p$, điều này đúng vì phép nhân của trường thỏa mãn tính giao hoán. Cuối cùng, đồng cấu vành giữa các trường ánh xạ phần tử đơn vị tới phần tử đơn vị thì tất yếu là đơn ánh.

Đương nhiên, đối với trường hữu hạn, tự đồng cấu Frobenius tất yếu cũng là toàn ánh, do đó là tự đẳng cấu của trường.

### Mở rộng đơn

Tương tự như trường hợp mở rộng trường số thực thành trường số phức, nhiều mở rộng có thể được thực hiện bằng cách thêm các phần tử mới vào trường và quy định tính chất phép toán của chúng. Trong trường hợp tổng quát, để tránh rắc rối phát sinh khi quy định tính chất phép toán, có thể xét trường hợp trong mở rộng trường $E/F$, ta gắn thêm các phần tử thuộc $E\setminus F$ vào $F$; khi đó quy tắc phép toán của những phần tử thêm vào này với các phần tử trong trường $F$ đã được xác định sẵn trong trường lớn hơn $E$.

???+ abstract "Mở rộng trường sinh bởi một tập con"
    Giả sử $E/F$ là mở rộng trường, $S\subseteq E$, khi đó **mở rộng trên trường $F$ sinh bởi $S$** (extension generated by $S$ over $F$) là trường con nhỏ nhất của $E$ đồng thời chứa $F$ và $S$, ký hiệu là $F(S)$.

Trường hợp đơn giản nhất đương nhiên là khi tập $S$ có rất ít phần tử.

???+ abstract "Mở rộng hữu hạn sinh"
    Giả sử $E/F$ là mở rộng trường, nếu tồn tại tập hữu hạn $S=\{\alpha_1,\cdots,\alpha_n\}\subseteq E$ sao cho $E=F(S)$, thì $E$ được gọi là **mở rộng hữu hạn sinh** (finitely generated extension) của trường $F$, cũng ký hiệu là $F(\alpha_1,\cdots,\alpha_n)$.

???+ abstract "Mở rộng đơn"
    Giả sử $E/F$ là mở rộng trường, nếu tồn tại $\alpha\in E$ sao cho $E=F(\alpha)$, thì trường $E$ được gọi là **mở rộng đơn** (simple extension) của trường $F$. Trong đó, phần tử $\alpha$ được gọi là **phần tử nguyên thủy** (primitive element) của mở rộng đơn này.

???+ example "Ví dụ"
    Các ví dụ sau đây đều thu được bằng cách thêm các phần tử trong $\mathbf C$ vào $\mathbf Q$.
    
    1.  Đối với số nguyên không chứa thừa số chính phương $D\neq 0,1$, trường bậc hai $\mathbf Q(\sqrt D)$ là mở rộng đơn thu được khi thêm $\sqrt D\in\mathbf C\setminus\mathbf Q$ vào trường $\mathbf Q$. Bậc mở rộng của nó là $2$, vì $\{1,\sqrt D\}$ tạo thành một cơ sở.
    2.  Trường $\mathbf Q(\sqrt 2,\sqrt 3)$ là mở rộng thu được khi thêm $\sqrt 2$ và $\sqrt 3$ vào trường $\mathbf Q$. Đương nhiên $\mathbf Q(\sqrt 2,\sqrt 3)=\mathbf Q(\sqrt 2)(\sqrt 3)=\mathbf Q(\sqrt 3)(\sqrt 2)$, tức là mở rộng cuối cùng không phụ thuộc vào thứ tự và cách thức thêm phần tử. Đây cũng là mở rộng đơn, vì $\mathbf Q(\sqrt 2,\sqrt 3)=\mathbf Q(\sqrt 2+\sqrt 3)$. Bậc mở rộng của nó là $4$, vì $\{1,\sqrt 2,\sqrt 3,\sqrt 6\}$ tạo thành một cơ sở.
    3.  Trường $\mathbf Q(\pi)$ cũng là mở rộng đơn, trong đó $\pi$ là số pi. Nó là mở rộng vô hạn, vì $\mathbf Q[\pi]\subseteq \mathbf Q(\pi)$ đã có một cơ sở là $\{1,\pi,\pi^2,\cdots\}$.
    4.  Mở rộng hữu hạn sinh chưa chắc là mở rộng đơn. Ví dụ, giả sử $x,y$ là hai bất định, khi đó trường phân thức hữu tỷ $\mathbf Q(x,y)$ là mở rộng hữu hạn sinh của $\mathbf Q$, nhưng bậc siêu việt của nó là $2$, do đó không phải là mở rộng đơn.

Các ví dụ này cho thấy tính chất của mở rộng đơn có thể khác nhau rất lớn. Điều này phụ thuộc vào tính chất của phần tử được thêm vào.

### Mở rộng đại số

Để phân tích mọi trường hợp có thể xảy ra khi thêm phần tử vào trường, hãy mô phỏng cách thảo luận về đặc số của trường ở trên, khảo sát đồng cấu vành từ vành đa thức $F[x]$ vào mở rộng $E/F$. Ở đây $F[x]$ đóng vai trò của vành số nguyên $\mathbf Z$ ở phần trước: nó chính là «nguyên mẫu» của cấu trúc thu được sau khi thêm bất định $x$ vào trường $F$ và đóng đối với phép cộng, trừ, nhân[^polynomial-universal].

Giả sử đồng cấu vành $\varphi:F[x]\rightarrow E$ thỏa mãn $\varphi$ hạn chế trên $F$ là ánh xạ đồng nhất, và $\varphi(x)=\alpha$, tức là ánh xạ bất định tới một phần tử nào đó trong mở rộng $E$. Lúc này, vì ảnh $\varphi(F[x])=F[\alpha]$ tất yếu là miền nguyên, hạt nhân $\ker\varphi$ của đồng cấu tất yếu là ideal nguyên tố của vành đa thức $F[x]$. Vành đa thức trên một trường là miền ideal chính, do đó nó tất yếu có dạng $(f(x))$, trong đó $f(x)=0$ hoặc $f(x)$ là phần tử bất khả quy trong $F[x]$. Đối với điều này có phân tích sau:

1.  Khi hạt nhân đồng cấu $\ker\varphi=\{0\}$, vành đa thức $F[x]$ được nhúng vào $E$, ảnh $F[\alpha]$ của nó là miền nguyên. Do đó, trường nhỏ nhất trong $E$ đồng thời chứa $F$ và $\alpha$ chính là trường phân thức của $F[\alpha]$, tức là $F(\alpha)$. Ký hiệu này vừa có thể hiểu là kết quả thay $\alpha$ vào bất định trong trường phân thức hữu tỷ $F(x)$, vừa có thể hiểu là mở rộng đơn trên trường $F$ sinh bởi $\alpha$: hai cách hiểu này cho kết quả nhất quán trong ngữ cảnh này;

2.  Khi hạt nhân đồng cấu $\ker\varphi=(f(x))$, với $f(x)$ là phần tử bất khả quy, thì ta có $\varphi(f(x))=f(\alpha)=0$, tức là $\alpha\in E$ là nghiệm của đa thức $f(x)$ trên $F$. Vì $F$ là trường, có thể giả sử $f(x)$ là đa thức monic (hệ số cao nhất bằng $1$). Lúc này ảnh của đồng cấu $\varphi$ là trường $F(\alpha)$, do đó có

    $$
    F[x]/(f(x))\cong F(\alpha).
    $$

    Lúc này lại có thể chia thành hai trường hợp:

    1.  Nếu $f(x)$ là đa thức bậc nhất, tức là $f(x)=x-\alpha$, thì có $\alpha\in F$, do đó mở rộng $F(\alpha)=F$ là tầm thường;
    2.  Trong các trường hợp còn lại, $f(x)$ là đa thức bất khả quy bậc lớn hơn $1$, và $\alpha\in E\setminus F$, lúc này ảnh $F[\alpha]$ đã là trường chứa $F$ và $\alpha$, do đó nó chính là $F(\alpha)$, tức mở rộng trên $F$ sinh bởi $\alpha$, và $F(\alpha)\supset F$ không phải là tầm thường.

Những thảo luận này gợi mở các định nghĩa sau:

???+ abstract "Phần tử đại số và phần tử siêu việt"
    Đối với mở rộng $E/F$, nếu phần tử $\alpha\in E$ là nghiệm của một đa thức khác không $f(x)$ nào đó trên $F$, thì $\alpha$ được gọi là **phần tử đại số** (algebraic element) trên $F$; ngược lại, phần tử $\alpha$ được gọi là **phần tử siêu việt** (transcendental element) trên $F$.

???+ abstract "Đa thức tối tiểu"
    Đối với phần tử đại số $\alpha$ trên trường $F$, đa thức monic $f(x)$ có bậc nhỏ nhất nhận $\alpha$ làm nghiệm được gọi là **đa thức tối tiểu** (minimal polynomial) của nó.

Đa thức tối tiểu ở đây chính là đa thức bất khả quy $f(x)$ trong phân tích ở trên. Đương nhiên, cũng có thể chứng minh trực tiếp rằng đa thức tối tiểu đều là bất khả quy. Tính tối tiểu của đa thức tối tiểu $f(x)$ có nghĩa là bất kỳ đa thức nào trên trường $F$ nhận $\alpha$ làm nghiệm đều tất yếu phân tích được nhân tử $f(x)$.

???+ example "Ví dụ"
    1.  $\sqrt 2$ là phần tử đại số trên $\mathbf Q$, đa thức tối tiểu là $x^2-2$.
    2.  $\sqrt 2$ là phần tử đại số trên $\mathbf R$, đa thức tối tiểu là $x-\sqrt 2$.
    3.  $\pi$ là phần tử siêu việt trên $\mathbf Q$.
    4.  Tổng quát hơn, phần tử đại số trên $\mathbf Q$ được gọi là **số đại số** (algebraic number), còn phần tử siêu việt được gọi là **số siêu việt** (transcendental number). Đặc biệt, nếu đa thức tối tiểu của một số đại số là đa thức hệ số nguyên, nó được gọi là **số nguyên đại số** (algebraic integer). Toàn bộ các số nguyên đại số trong một mở rộng đại số tạo thành một vành. Ví dụ, các số nguyên đại số trong trường bậc hai $\mathbf Q(\sqrt{D})$ tạo thành vành số nguyên bậc hai $\mathbf Z[\omega]$. Ý nghĩa ký hiệu ở đây xem tại trang [Vành số nguyên bậc hai](./ring-theory.md#ví-dụ-vành-số-nguyên-bậc-hai).

???+ abstract "Mở rộng đại số và mở rộng siêu việt"
    Đối với mở rộng $E/F$, nếu mọi phần tử của trường $E$ đều là phần tử đại số trên $F$, thì trường $E$ được gọi là **mở rộng đại số** (algebraic extension) trên $F$; ngược lại, trường $E$ được gọi là **mở rộng siêu việt** (transcendental extension) trên $F$.

Kết quả của mở rộng đơn, tùy thuộc vào tính chất của phần tử được thêm vào, có thể chia làm hai loại. Khi phần tử thêm vào là phần tử siêu việt, mở rộng đơn luôn đẳng cấu với trường phân thức hữu tỷ. Lúc này, không có khả năng rút gọn thêm nữa. Nhưng khi phần tử thêm vào là phần tử đại số, mở rộng đơn thực chất chính là $F[\alpha]$, tức là kết quả thu được bằng cách thay trực tiếp $\alpha$ vào bất định $x$ trong vành đa thức $F[x]$. Từ góc độ sơ cấp, so với trường hợp phần tử siêu việt, lúc này các phần tử trong trường mở rộng có thể không có mẫu số; điều này có nghĩa là quá trình tương tự như «trục căn thức ở mẫu» trong số học sơ cấp luôn khả thi trong mở rộng đơn của phần tử đại số. Vì trường mở rộng gặp trong lập trình thi đấu chủ yếu là mở rộng đại số đơn, phần tiếp theo sẽ thảo luận chi tiết hơn về cách tính toán trên nó.

Tầm quan trọng của mở rộng đại số đơn cũng được phản ánh trong định lý sau:

???+ note "Định lý"
    Mở rộng trường là mở rộng hữu hạn khi và chỉ khi nó là mở rộng đại số hữu hạn sinh.

??? note "Chứng minh"
    Giả sử $F$ là trường, $E=F(\alpha_1,\cdots,\alpha_n)$ là mở rộng đại số hữu hạn sinh trên trường $F$, tức các $\alpha_i$ đều là phần tử đại số trên $F$. Đặt $E_i=F(\alpha_1,\cdots,\alpha_i)$, khi đó $E_0=F$ và $E_n=E$. Chú ý rằng $\alpha_i$ tất yếu là phần tử đại số trên $E_{i-1}$, vì đa thức tối tiểu của $\alpha_i$ trên trường $F$ cũng là đa thức trên $E_{i-1}$; hơn nữa bậc của đa thức tối tiểu của $\alpha_i$ trên $E_{i-1}$ tất yếu không vượt quá bậc của đa thức tối tiểu của $\alpha_i$ trên trường $F$. Do đó, $[E_i:E_{i-1}]$ tất yếu hữu hạn, theo quy tắc nhân của bậc mở rộng trường thì $[E:F]=\prod_{i=1}^n[E_i:E_{i-1}]$ cũng hữu hạn. Ngược lại, bắt đầu từ $E_0=F$, đối với $E_i$ đã xây dựng, mỗi lần đều có thể chọn phần tử $\alpha_{i+1}$ trong $E\setminus E_i$ thêm vào $E_i$, thu được trường mở rộng $E_{i+1}=E_i(\alpha_{i+1})$, cho đến khi $E_n=E$. Vì bậc mở rộng liên tục giảm xuống, quá trình này tất yếu dừng sau hữu hạn bước. Do đó, mở rộng hữu hạn tất yếu là mở rộng đại số hữu hạn sinh.

Điều này có nghĩa là, để hiểu tính chất của mở rộng hữu hạn, chỉ cần hiểu mở rộng đại số đơn là đủ. Bởi vì mở rộng hữu hạn luôn có thể thu được thông qua hữu hạn lần mở rộng đại số đơn.

### Cấu trúc và tính toán của mở rộng đại số đơn

Trong phần này, giả sử $F$ là trường, $E$ là trường mở rộng của nó, và $\alpha\in E\setminus F$ là phần tử đại số trên trường $F$. Giả sử đa thức tối tiểu của $\alpha$ là $f(x)$, và đa thức $f(x)$ là đa thức monic bậc $n$, tức là

$$
f(x)=x^n+a_{n-1}x^{n-1}+\cdots+a_1x+a_0,
$$

trong đó $a_0,a_1,\cdots,a_{n-1}\in F$ và $f(x)$ bất khả quy trên $F$.

Quan hệ đẳng cấu $F(\alpha)\cong F[x]/(f(x))$ chỉ ra rằng các phép toán trong trường mở rộng $F(\alpha)$ chính là phép tính đa thức modulo $f(x)$. Theo phép chia có dư của đa thức, chỉ cần xét các lớp đồng dư của tất cả các đa thức có bậc nhỏ hơn $n=\deg f(x)$ là đủ. Đối với các đa thức này, một cơ sở tự nhiên chính là $\{1,\alpha,\cdots,\alpha^{n-1}\}$. Do đó, ta có kết luận sau:

???+ note "Định lý"
    Dưới các giả thiết của phần này, trường mở rộng $F(\alpha)$ có thể viết là
    
    $$
    F(\alpha)=\{\lambda(\alpha)=\lambda_0+\lambda_1\alpha+\cdots+\lambda_{n-1}\alpha^{n-1}:\lambda_0,\lambda_1,\cdots,\lambda_{n-1}\in F\}.
    $$
    
    Trong đó $\lambda(x)$ duyệt qua toàn bộ các đa thức có bậc nhỏ hơn $n$. Do đó, bậc mở rộng $[F(\alpha):F]=n$, chính là bậc của đa thức tối tiểu của $\alpha$. Trong trường mở rộng, phép cộng hai phần tử $\lambda(\alpha)$ và $\mu(\alpha)$ chính là phép cộng đa thức, tức cộng các hệ số ở vị trí tương ứng; phép nhân hai phần tử $\lambda(\alpha)$ và $\mu(\alpha)$ cho kết quả có thể viết là $\rho(\alpha)$, trong đó $\rho(x)$ là phần dư khi chia tích $\lambda(x)\mu(x)$ cho $f(x)$.

Đương nhiên, với tư cách là một trường, ta cũng có thể tính phép chia các phần tử trong $F(\alpha)$. Theo quá trình nhân mô tả trong định lý, điều này tương đương với việc giải [phương trình đồng dư tuyến tính](../number-theory/linear-equation.md) trên vành đa thức. Tương tự cách làm với số nguyên, để tính thương $\lambda(\alpha)/\mu(\alpha)$, trước tiên có thể xác định phần tử nghịch đảo nhân của $\mu(\alpha)$, sau đó nhân với $\lambda(\alpha)$. Để tính phần tử nghịch đảo nhân của $\mu(\alpha)$, chỉ cần giải phương trình đồng dư $\mu(x)\xi(x)\equiv 1\pmod{f(x)}$. Điều này có thể thực hiện bằng thuật toán Euclid mở rộng.

Dưới đây, hãy hiểu chi tiết tính toán thông qua một vài ví dụ cụ thể.

???+ example "Ví dụ"
    Xét trường mở rộng $\mathbf Q(\alpha)$, trong đó $\alpha$ là một nghiệm của phương trình $x^3-2x-2=0$. Cần tính giá trị của
    
    $$
    \frac{1+\alpha}{1+\alpha+\alpha^2}.
    $$
    
    Bước đầu tiên là tính phần tử nghịch đảo của $1+\alpha+\alpha^2$, tức là cần tính nghiệm của phương trình đồng dư
    
    $$
    (x^2+x+1)\xi(x)+(x^3-2x-2)\nu(x)=1.
    $$
    
    Áp dụng thuật toán Euclid mở rộng cho phương trình này. Trước tiên thực hiện phép chia Euclid liên tiếp, ta có quá trình sau:
    
    $$
    \begin{aligned}
    x^3-2x-2 &= (x-1)(x^2+x+1)+(-2x-1),\\
    x^2+x+1 &= \left(-\frac12x-\frac14\right)(-2x-1)+\frac34,\\
    -2x-1 &= \left(-\frac{8}{3}x-\frac{4}{3}\right)\frac{3}{4}.
    \end{aligned}
    $$
    
    Sau đó tính các hệ số trong phương trình đồng dư, ta có
    
    $$
    \begin{aligned}
    \frac{3}{4}
    &=(x^2+x+1)+\left(\frac12x+\frac14\right)(-2x-1)\\
    &=(x^2+x+1)+\left(\frac12x+\frac14\right)\left((x^3-2x-2)-(x-1)(x^2+x+1)\right)\\
    &=\left(-\frac12x^2+\frac14x+\frac54\right)(x^2+x+1)+\left(\frac12x+\frac14\right)(x^3-2x-2).
    \end{aligned}
    $$
    
    Do đó, nghiệm của phương trình là
    
    $$
    \xi(x)=-\frac23x^2+\frac13x+\frac53,\ \nu(x)=\frac23x+\frac13.
    $$
    
    Điều này cho thấy phần tử nghịch đảo của $1+\alpha+\alpha^2$ là
    
    $$
    -\frac23\alpha^2+\frac13\alpha+\frac53.
    $$
    
    Bước thứ hai là tính tích của phần tử nghịch đảo và $1+\alpha$. Ta có
    
    $$
    \begin{aligned}
    (1+\alpha)\left(-\frac23\alpha^2+\frac13\alpha+\frac53\right)
    &=-\frac23\alpha^3-\frac13\alpha^2+2\alpha+\frac53\\
    &=-\frac23(2\alpha+2)-\frac13\alpha^2+2\alpha+\frac53\\
    &=-\frac13\alpha^2+\frac23\alpha+\frac13.
    \end{aligned}
    $$
    
    Đây chính là đáp án cuối cùng.

Trong ví dụ chỉ sử dụng điều kiện $\alpha$ là một nghiệm của phương trình, mà không hề chỉ định cụ thể nó là nghiệm nào. Đa thức $x^3-2x-2=0$ trong trường số phức $\mathbf C$ có một nghiệm thực và một cặp nghiệm phức liên hợp; trường mở rộng thu được khi thêm bất kỳ nghiệm nào trong số chúng vào trường số hữu tỷ $\mathbf Q$ đều đẳng cấu với nhau. Nói cách khác, ba nghiệm phân biệt này không có sự khác biệt về mặt đại số.

Tổng quát, đối với đa thức bất khả quy $f(x)$ trên trường $F$, các nghiệm phân biệt $\alpha\neq\beta$ trong trường mở rộng thể hiện tính chất đại số giống hệt nhau khi thực hiện mở rộng đơn trên trường $F$; các nghiệm này được gọi là **liên hợp** (conjugate) của nhau. Khái niệm liên hợp thông thường trên trường số phức chính là trường hợp đặc biệt của khái niệm này trên mở rộng trường $\mathbf C/\mathbf R$.

???+ example "Ví dụ"
    Xét trường mở rộng $\mathbf F_2(\alpha)$, trong đó $\alpha$ là một nghiệm của phương trình $x^2+x+1=0$. Tổng quát, đối với $a+b\alpha$ và $c+d\alpha$, ta có quy tắc phép toán
    
    $$
    \begin{aligned}
    (a+b\alpha)+(c+d\alpha)&=(a+c)+(b+d)\alpha,\\
    (a+b\alpha)(c+d\alpha)&=ac+(ad+bc)\alpha+bd\alpha^2\\
    &=(ac+bd)+(ad+bc+bd)\alpha.
    \end{aligned}
    $$
    
    Điều này cung cấp quy tắc phép toán tương tự như trên trường số phức. Phần lớn người đọc có lẽ khá xa lạ với nghiệm $\alpha$ như vậy, nhưng điều đó không cản trở việc tính toán trong một trường như thế. Thực tế, ta có $[\mathbf F_2(\alpha):\mathbf F_2]=2$, do đó, với tư cách là không gian tuyến tính thì $|\mathbf F_2(\alpha)|=4$, tức kết quả thu được là trường hữu hạn kích thước $4$. Lát nữa ta sẽ thấy mọi trường hữu hạn đều được xây dựng theo cách này.

Khi tính toán với quy mô nhỏ, phép toán lấy modulo đa thức monic $f(x)$ thường có thể thực hiện bằng cách thế

$$
x^n=-a_{n-1}x^{n-1}-\cdots-a_1x-a_0
$$

để hạ bậc đa thức mục tiêu. Hơn nữa, đối với mở rộng bậc thấp, thường có thể tính trực tiếp quy tắc phép toán của các hệ số, sử dụng cách cài đặt tương tự như lớp số phức mà không cần phải tính phép chia lấy dư mỗi lần.

Để xem ví dụ cụ thể về mở rộng đại số đơn, bạn có thể tham khảo phần [Cài đặt tham khảo](#cài-đặt-tham-khảo) của trường hữu hạn ở bên dưới.

Các thuật toán mô tả ở đây trong thực tế đều chỉ xử lý được trường hợp bậc mở rộng tương đối thấp, điều này là đủ cho đại đa số ứng dụng trong lập trình thi đấu. Đối với trường hợp bậc mở rộng cao đến mức trở thành nút thắt cổ chai về độ phức tạp, cần áp dụng các kỹ thuật đa thức thích hợp ([Biến đổi Fourier nhanh](../poly/fft.md), [Biến đổi số học nhanh](../poly/ntt.md), [Chia đa thức lấy dư nhanh](../poly/elementary-func.md#chia-đa-thức--chia-lấy-dư), [Thuật toán Euclid cho đa thức](../poly/intro.md#phân-tích-nhân-tử-và-thuật-toán-euclid), v.v.) để tăng tốc tính toán.

### Trường tách

Phần trên đã thảo luận chi tiết về cấu trúc của mở rộng đại số đơn. Tuy nhiên, một mở rộng như vậy thường là chưa đủ:

???+ example "Ví dụ"
    Xét mở rộng $\mathbf Q(\sqrt[3]{2})/\mathbf Q$. Đa thức tối tiểu của phần tử đại số $\sqrt[3]{2}$ trên trường $\mathbf Q$ là $x^3-2$. Trong trường số phức $\mathbf C$, đa thức $x^3-2$ có ba nghiệm là $\sqrt[3]{2},\sqrt[3]{2}\omega,\sqrt[3]{2}\omega^2$, trong đó $\omega=\mathrm{e}^{2\pi\mathrm{i}/3}$ là căn đơn vị nguyên thủy bậc ba của $1$. Mặc dù $\mathbf Q(\sqrt[3]{2})\cong\mathbf Q(\sqrt[3]{2}\omega)\cong\mathbf Q(\sqrt[3]{2}\omega^2)$, nhưng trong $\mathbf Q(\sqrt[3]{2})$ không hề có hai nghiệm còn lại, khiến cho ngay cả phép tính như $\sqrt[3]{2}+\sqrt[3]{2}\omega$ cũng không thể thực hiện được. Nếu muốn khảo sát trọn vẹn cả ba nghiệm này, cần phải mở rộng thêm trường $\mathbf Q(\sqrt[3]{2})$ lên thành $\mathbf Q(\sqrt[3]{2},\sqrt[3]{2}\omega,\sqrt[3]{2}\omega^2)$.
    
    Phần trên đã chỉ ra rằng, để thực hiện mở rộng như vậy, chỉ cần thực hiện mở rộng đơn lần lượt cho từng phần tử là được. Cần lưu ý rằng đa thức tối tiểu của $\sqrt[3]{2}\omega$ trong trường $\mathbf Q$ và trong trường $\mathbf Q(\sqrt[3]{2})$ là không giống nhau: ở trường trước là $x^3-2\in\mathbf Q[x]$, còn ở trường sau là $x^2+\sqrt[3]{2}x+\sqrt[3]{4}\in \mathbf Q(\sqrt[3]{2})[x]$, bởi vì
    
    $$
    x^3-2 = (x-\sqrt[3]{2})(x^2+\sqrt[3]{2}x+\sqrt[3]{4}).
    $$
    
    Đa thức tối tiểu ban đầu sau khi mở rộng trường đã tách ra một nhân tử bậc nhất, do đó bậc của đa thức tối tiểu của các nghiệm còn lại sẽ thấp hơn đa thức tối tiểu trên trường ban đầu. Quá trình trường không ngừng mở rộng chính là quá trình đa thức không ngừng «tách» ra. Vì vậy, mỗi lần mở rộng đơn đều cần xác định lại đa thức tối tiểu.

Khi thêm toàn bộ các nghiệm của đa thức vào trường, ta thu được trường tách của đa thức đó.

???+ abstract "Tách"
    Giả sử $F$ là trường. Nếu đa thức $f(x)$ trong $F[x]$ có thể phân tích thành tích của một loạt các nhân tử bậc nhất, thì nói đa thức $f(x)$ **tách** (split) trong trường $F$.

???+ abstract "Trường tách"
    Đối với đa thức $f(x)$ trên trường $F$, nếu mở rộng $E/F$ thỏa mãn $f(x)$ tách trong trường $E$ nhưng không tách trong bất kỳ trường con thực sự nào của $E$, thì trường $E$ được gọi là **trường tách** (splitting field) của đa thức $f(x)$.

Có thể chứng minh rằng, giống như mở rộng đơn, trường tách của một đa thức cho trước được xác định duy nhất sai khác một đẳng cấu, không phụ thuộc vào cách xây dựng cụ thể. Trường tách luôn là mở rộng hữu hạn.

???+ abstract "Mở rộng chuẩn tắc"
    Đối với mở rộng đại số $E/F$, nếu với mọi $\alpha\in E$ đa thức tối tiểu của $\alpha$ đều tách trong $E$, thì trường $E$ được gọi là **mở rộng chuẩn tắc** (normal extension) của trường $F$.

Mở rộng chuẩn tắc đóng vai trò nền tảng trong lý thuyết Galois.

### Trường đóng đại số

Phần lớn các khái niệm mở rộng được đề cập ở trên về nguyên tắc cần được thực hiện bên trong một trường lớn hơn mở rộng đó. Mặc dù đối với trường hợp mở rộng đơn, thông qua vành đa thức có thể xây dựng được mở rộng trường mà không phụ thuộc vào một trường lớn hơn, nhưng đối với trường hợp tổng quát thì không có công cụ như vậy. Đối với trường số hữu tỷ $\mathbf Q$ và trường số thực $\mathbf R$, ta luôn có thể giả sử mở rộng đại số nằm bên trong trường số phức $\mathbf C$. Đối với trường hữu hạn, không có trường đã biết nào tương tự như vậy. Thực ra, đối với mọi trường đều tồn tại bao đóng đại số, khiến cho mọi mở rộng đại số trên trường đó đều có thể giả sử được thực hiện bên trong bao đóng đại số. Điều này giải quyết triệt để vấn đề trên.

???+ abstract "Bao đóng đại số"
    Đối với trường $F$, nếu trường $\overline F$ là mở rộng đại số của trường $F$, và mọi $f(x)\in F[x]$ đều tách trong $\overline F$, thì trường $\overline F$ được gọi là **bao đóng đại số** (algebraic closure) của trường $F$.

Bao đóng đại số là mở rộng chuẩn tắc trên trường đó. Cách xây dựng nó về cơ bản cũng là thêm toàn bộ nghiệm của mọi đa thức có thể vào trường. Và giống như trường tách, bao đóng đại số của một trường cũng là duy nhất sai khác một đẳng cấu.

???+ note "Định lý"
    Mọi trường $F$ đều có bao đóng đại số.

??? note "Chứng minh"
    Khó khăn của phép chứng minh đến từ lý thuyết tập hợp. Ở đây trích dẫn một chứng minh của Artin.
    
    Phần thứ nhất của chứng minh xuất phát từ $F$, xây dựng mở rộng $K_1/F$ sao cho mọi đa thức trên $F$ đều có ít nhất một nghiệm trong $K_1$. Đối với trường $F$, xét vành đa thức nhiều biến[^multi-poly-ring] $R=F[\cdots,x_f,\cdots]$, trong đó chỉ số của các bất định $x_f$ chạy qua toàn bộ các đa thức monic trên $F$. Lúc này, ideal sinh bởi tất cả các $f(x_f)$ được ký hiệu là $I$. Trước tiên, $I\neq R$, do đó tồn tại ideal cực đại $M\supseteq I$. Ngược lại, nếu $1\in I$, tất yếu tồn tại hữu hạn các đa thức monic $f_i$ trên trường $F$ và các phần tử tương ứng $g_i$ trong vành $R$ sao cho $g_1f_1(x_{f_1})+\cdots+g_kf_k(x_{f_k})=1$. Giả sử $F(\alpha_1,\cdots,\alpha_k)$ là mở rộng đại số thu được sau khi thêm nghiệm $\alpha_i$ của $f_i(x)$ vào $F$, khi đó trong $F(\alpha_1,\cdots,\alpha_k)$ cho $x_{f_i}$ trong đồng nhất thức thu được ở trên đều thay bằng $\alpha_i$, còn các bất định $x_f$ khác xuất hiện trong từng $g_i$ đều thay bằng $0$, thì thu được đẳng thức $0=1$ trên $F(\alpha_1,\cdots,\alpha_k)$, điều này mâu thuẫn. Do đó, $I\neq R$, việc xây dựng ideal cực đại $M$ là hợp lệ. Lúc này vành thương $R/M$ là một trường, ký hiệu là $K_1$, và bất kỳ đa thức monic $f(x)$ nào trên $F$ đều có nghiệm $\overline{x_f}$ trong $K_1$.
    
    Phần thứ hai của chứng minh thu được bằng quy nạp một trường đóng đại số $K$ chứa $F$ (định nghĩa xem bên dưới). Lặp lại cách xây dựng trên, dựa trên trường $K_i$ có thể xây dựng trường $K_{i+1}$ sao cho đa thức của $K_i$ đều có ít nhất một nghiệm trong $K_{i+1}$. Hơn nữa, $K_i$ được nhúng một cách tự nhiên vào $K_{i+1}$, nên có thể định nghĩa hợp của chúng $K=\bigcup_{i=1}^\infty K_i$. Dễ dàng kiểm chứng đây cũng là một trường, hơn nữa các hệ số của bất kỳ đa thức nào trên $K$ tất yếu đều nằm gọn trong một $K_i$ nào đó, do đó một nghiệm của nó tất yếu xuất hiện trong $K_{i+1}\subseteq K$. Điều này chứng tỏ mọi đa thức trên $K$ đều có ít nhất một nghiệm trên $K$, vậy $K$ là trường đóng đại số.
    
    Cuối cùng, ký hiệu tập hợp gồm tất cả các phần tử đại số trên $F$ nằm trong $K$ là $\overline F$. Nó hiển nhiên là một trường; vì với mọi $\alpha,\beta\in\overline F$, đều có $\alpha\pm\beta,\alpha\beta,\alpha/\beta\in F(\alpha,\beta)\subseteq\overline F$. Nó cũng là mở rộng đại số của $F$, vì các phần tử của nó đều là phần tử đại số trên $F$. Đối với đa thức $f(x)$ trên $F$, mọi nghiệm của nó đều là phần tử đại số trên $F$, do đó cũng nằm trong $\overline F$, nên tất yếu có thể tách thành tích các nhân tử bậc nhất. Điều này chứng tỏ $\overline F$ là bao đóng đại số trên $F$.

???+ example "Ví dụ"
    1.  Bao đóng đại số của trường số thực $\mathbf R$ là trường số phức $\mathbf C$.
    2.  Bao đóng đại số của trường số hữu tỷ $\mathbf Q$ là tập hợp toàn bộ các số đại số (tức các phần tử đại số trong mở rộng trường $\mathbf C/\mathbf Q$), ký hiệu là $\overline{\mathbf Q}$.

Mọi mở rộng đại số của bao đóng đại số đều tầm thường. Trường như vậy được gọi là trường đóng đại số.

???+ abstract "Trường đóng đại số"
    Nếu mọi đa thức khác hằng $f(x)$ trên trường $F$ đều có ít nhất một nghiệm $\alpha\in F$, thì trường $F$ được gọi là một **trường đóng đại số** (algebraically closed field).

Thực tế, nó có các định nghĩa tương đương sau:

???+ note "Định lý"
    Đối với trường $F$, các tính chất sau đây đều tương đương:
    
    1.  Trường $F$ là trường đóng đại số;
    2.  Mọi đa thức $f(x)$ trên trường $F$ đều tách;
    3.  Các đa thức bất khả quy trên trường $F$ chỉ có đa thức bậc nhất;
    4.  Trường $F$ không có mở rộng đại số không tầm thường;
    5.  Trường $F$ không có mở rộng hữu hạn không tầm thường;
    6.  Trường $F$ là bao đóng đại số của một trường nào đó.

??? note "Chứng minh"
    Tính tương đương của năm tính chất đầu là hiển nhiên, chỉ cần xét định nghĩa là được. Đối với tính chất thứ sáu, trường đóng đại số hiển nhiên là bao đóng đại số của chính nó, vì nó không có mở rộng đại số không tầm thường; ngược lại, cần chứng minh bao đóng đại số của trường $F$ tất yếu là trường đóng đại số. Giả sử $\overline F$ là bao đóng đại số của trường $F$, và $f(x)$ là đa thức trên $\overline F$. Giả sử $\alpha$ là một nghiệm của $f(x)$ trong trường tách của $f(x)$, và tập hợp các hệ số khác không của $f(x)$ là $S\subseteq\overline F$. Khi đó, vì $F(S)(\alpha)=F(S\cup\{\alpha\})$ là mở rộng hữu hạn, $\alpha$ tất yếu cũng là phần tử đại số trên $F$, do đó theo định nghĩa bao đóng đại số, đa thức tối tiểu của $\alpha$ trên $F$ tách trong trường $\overline F$, suy ra $\alpha\in\overline F$. Điều này chứng tỏ mọi đa thức trên $\overline F$ đều có ít nhất một nghiệm.

Cuối cùng, [Định lý cơ bản của Đại số](../poly/fundamental.md)[^fundamental-algebra] chỉ ra rằng $\mathbf C$ là trường đóng đại số. Đa thức bất khả quy trên trường số thực $\mathbf R$ tối đa là bậc hai, hay nói cách khác một cách tương đương, mở rộng đại số trên nó tối đa là mở rộng bậc hai, chính là vì trường lớn nhất có thể thu được thông qua mở rộng đại số là $\mathbf C$.

### Mở rộng tách được

Khái niệm trường tách đảm bảo rằng đối với đa thức trên bất kỳ trường nào, luôn có trường mở rộng chứa tất cả các nghiệm của nó, và trường tách đưa ra chính xác trường mở rộng nhỏ nhất như vậy. Tính chất của đa thức và tính chất của trường tách của nó liên hệ chặt chẽ với nhau. Tuy nhiên, nếu muốn nghiên cứu tính chất của đa thức thông qua trường tách của nó, một vấn đề đầu tiên phải đối mặt là trường tách của đa thức không phụ thuộc vào số bội của các nghiệm của đa thức. Do đó, nếu có thể, nên xét một dạng «biểu diễn tối giản» theo một nghĩa nào đó của đa thức. Lấy cảm hứng từ đây, đa thức không có nghiệm bội ngay cả trong bao đóng đại số của trường được gọi là đa thức tách được.

???+ abstract "Đa thức tách được"
    Đối với đa thức $f(x)$ trên trường $F$, nếu $f(x)$ không có nghiệm bội trong bao đóng đại số $\overline F$ của $F$, tức là khi phân tích thành tích các nhân tử bậc nhất không có nhân tử lặp lại, thì $f(x)$ được gọi là **tách được** (separable).

Vì luôn mở rộng lên bao đóng đại số của trường $F$ để thảo luận, việc phán đoán đa thức tách được thực chất không phụ thuộc vào việc chọn trường $F$. Tuy nhiên, do các hệ số của đa thức nằm trong $F$, nên cần đưa ra một phương pháp phán đoán sao cho có thể kiểm tra đa thức có tách được hay không ngay trên trường $F$ mà không cần xây dựng tường minh trường mở rộng của nó.

Bạn đọc quen thuộc với giải tích đều biết, việc hàm đa thức có nghiệm bội hay không có thể phán đoán thông qua đạo hàm của nó: nghiệm bội của hàm đa thức cũng là nghiệm của đạo hàm của nó. Mặc dù đa thức và hàm đa thức không phải là khái niệm đồng nhất, nhưng phương pháp phán đoán nghiệm bội của hàm đa thức có thể chuyển sang đa thức một cách tương tự. Đạo hàm của đa thức có thể định nghĩa một cách hình thức như sau:

???+ abstract "Đạo hàm hình thức"
    **Đạo hàm (hình thức)** (derivative) của đa thức trên trường $F$
    
    $$
    f(x)=a_0+a_1x+a_2x^2+\cdots+a_{n-1}x^{n-1}+a_nx^n=\sum_{i=0}^na_ix^i,
    $$
    
    ký hiệu là $Df(x)$, được định nghĩa là đa thức
    
    $$
    Df(x)=a_1+2a_2x+\cdots+(n-1)a_{n-1}x^{n-2}+na_nx^{n-1}=\sum_{i=1}^nia_ix^{i-1}.
    $$

Định nghĩa này áp dụng cho đa thức trên mọi trường, không phụ thuộc vào bất kỳ cấu trúc tôpô nào; toán tử đạo hàm $D$ ở đây chỉ ánh xạ một đa thức sang một đa thức khác. Hơn nữa, có thể kiểm chứng bằng cách đối chiếu hệ số rằng các quy tắc tính đạo hàm quen thuộc, chẳng hạn như $D(f(x)g(x))=(Df(x))g(x)+f(x)(Dg(x))$, v.v., vẫn đúng đối với đạo hàm hình thức.

Hơn thế nữa, để kiểm tra xem đa thức $f(x)$ và đạo hàm $Df(x)$ của nó có nghiệm chung trong trường tách hay không, ta có thể không cần xây dựng tường minh trường tách này, mà phán đoán thông qua ước chung lớn nhất của chúng; điều này là do nghiệm của đa thức luôn xuất hiện trong đa thức tối tiểu của nó, nghiệm lặp lại đồng nghĩa với việc nhân tử đa thức tối tiểu tương ứng cũng lặp lại. Do đó, ta có quy tắc phán đoán nghiệm bội như sau:

???+ note "Định lý"
    Đối với đa thức $f(x)$ trên trường $F$, nếu $f(x)$ có nghiệm bội $\alpha$, thì đạo hàm $Df(x)$ cũng có cùng nghiệm $\alpha$ đó. Hơn nữa, điều kiện cần và đủ để đa thức $f(x)$ tách được là $f(x)$ và đạo hàm $Df(x)$ của nó nguyên tố cùng nhau, tức là $\gcd(f(x),Df(x))=1$.

??? note "Chứng minh"
    Trước tiên, vì phép chia có dư vẫn được bảo toàn trong trường mở rộng, kết quả của thuật toán Euclid cũng không phụ thuộc vào việc chọn trường mở rộng, nên chỉ cần thảo luận ước chung của chúng trong trường tách là được. Từ đó, giả sử $\alpha$ là nghiệm bội $k>1$ của $f(x)$, khi đó trong trường tách có phân tích $f(x)=(x-\alpha)^kg(x)$, suy ra đạo hàm $Df(x)=k(x-\alpha)^{k-1}g(x)+(x-\alpha)^kDg(x)$ tất yếu cũng có nghiệm $\alpha$. Ngược lại, nếu $f(x)$ và $Df(x)$ đều có nghiệm $\alpha$, thì với phân tích $f(x)=(x-\alpha)g(x)$ trong trường tách, ta có $Df(x)=(x-\alpha)Dg(x)+g(x)$, do đó $\alpha$ cũng là nghiệm của $g(x)$, suy ra $\alpha$ là nghiệm bội của $f(x)$. Điều này chứng minh phần thứ nhất của định lý. Hơn nữa, đa thức $f(x)$ có nghiệm bội $\alpha$ tương đương với việc $x-\alpha$ là ước của $\gcd(f(x),Df(x))$. Vì vậy, đa thức $f(x)$ không tách được tương đương với $\gcd(f(x),Df(x))$ có bậc lớn hơn hoặc bằng một.

Đa thức trên trường luôn có thể phân tích thành tích của một số đa thức bất khả quy. Vì các đa thức bất khả quy khác nhau (theo nghĩa liên kết) luôn có các nghiệm khác nhau, sự lặp lại của nghiệm tự nhiên liên hệ đến sự lặp lại của nhân tử đa thức tương ứng. Vậy nếu trong phân tích của đa thức không có nhân tử bất khả quy lặp lại, liệu có thể kết luận đa thức đó tách được không? Nói cách khác, mọi đa thức bất khả quy có đều tách được không? Rất tiếc, trong trường hợp tổng quát, ta không thể có câu trả lời khẳng định. Vấn đề nằm ở trường có đặc số hữu hạn.

Đối với đa thức bất khả quy $f(x)$ trên trường $F$, đa thức $\gcd(f(x),Df(x))$ với tư cách là ước của $f(x)$ chỉ có thể rơi vào hai trường hợp là $1$ hoặc $f(x)$. Đối với trường hợp đầu, đa thức $f(x)$ tự nhiên là tách được; vấn đề nằm ở trường hợp sau. Tuy nhiên, do định nghĩa đạo hàm đã đảm bảo $Df(x)=0$ hoặc $\deg Df(x)<\deg f(x)$, việc đa thức $f(x)$ trở thành ước của $Df(x)$ chỉ có thể chứng tỏ $Df(x)=0$. Điều này là có thể xảy ra trong trường có đặc số hữu hạn.

Đối với trường $F$ có đặc số $p$, nếu $Df(x)=0$, thì mọi hệ số khác không của đa thức chỉ có thể xuất hiện ở các số hạng có bậc đúng bằng bội của $p$, tức là đa thức $f(x)$ có thể viết thành

$$
f(x)=a_0+a_px^p+a_{2p}x^{2p}+\cdots+a_{(k-1)p}x^{(k-1)p}+a_{kp}x^{kp}.
$$

Nếu thực sự tồn tại đa thức $f(x)$ trên trường $F$ vừa bất khả quy vừa không tách được, thì nó chỉ có thể có dạng này. Tuy nhiên, nếu mọi phần tử trong trường $F$ đều luôn có căn bậc $p$, tức là với mỗi hệ số $a_{jp}$ đều tồn tại $b_j\in F$ sao cho $a_{jp}$ có thể viết dưới dạng $b_j^p$, khi đó theo tự đồng cấu Frobenius, ta luôn có

$$
\begin{aligned}
f(x)&=a_0+a_px^p+a_{2p}x^{2p}+\cdots+a_{(k-1)p}x^{(k-1)p}+a_{kp}x^{kp}\\
&=b_0^p+b_1^px^p+b_2^px^{2p}+\cdots+b_{k-1}^px^{(k-1)p}+b_k^px^{kp}\\
&=\left(b_0+b_1x+b_2x^2+\cdots+b_{k-1}x^{k-1}+b_kx^k\right)^p.
\end{aligned}
$$

Do đó, trên một trường $F$ như vậy không hề tồn tại đa thức bất khả quy dạng này. Vì vậy, trên trường như thế, mọi đa thức bất khả quy đều tách được. Trường như vậy được gọi là trường hoàn hảo.

???+ abstract "Trường hoàn hảo"
    Nếu mọi đa thức bất khả quy trên trường $F$ đều là đa thức tách được, thì nó được gọi là **trường hoàn hảo** (perfect field).

Đối với trường hoàn hảo, khái niệm đa thức tách được và khái niệm đa thức không chứa nhân tử bình phương trong phân tích duy nhất là đồng nhất.

???+ note "Định lý"
    Giả sử trường $F$ là trường hoàn hảo, khi đó đa thức trên $F$ tách được khi và chỉ khi nó có thể viết thành tích của một số đa thức bất khả quy khác nhau (theo nghĩa liên kết).

Thảo luận trong phần này thực chất đã đủ để đưa ra phương pháp loại bỏ các nhân tử lặp lại trong đa thức, đó là bước then chốt trong thuật toán phân tích nhân tử đa thức. Nhưng điều này vượt ra ngoài phạm vi bài viết, bạn đọc quan tâm có thể tham khảo tài liệu liên quan ở cuối bài.

Những thảo luận này thực chất cũng đưa ra đặc trưng của trường hoàn hảo:

???+ note "Định lý"
    Trường $F$ là trường hoàn hảo khi và chỉ khi đặc số của trường $F$ bằng không, hoặc đặc số của trường $F$ là $p$ và mọi phần tử $x\in F$ đều có căn bậc $p$ (tức tự đồng cấu Frobenius cũng là tự đẳng cấu).

Trường số hữu tỷ $\mathbf Q$ và trường hữu hạn $\mathbf F_q$ sẽ thảo luận ở bên dưới đều là trường hoàn hảo.

Đối với trường hợp trường không phải là trường hoàn hảo, quả thực tồn tại đa thức bất khả quy không tách được.

??? example "Ví dụ"
    Xét đa thức $x^2-t$ trên trường phân thức hữu tỷ $\mathbf F_2(t)$ của $\mathbf F_2$. Vì $\mathbf F_2(t)$ là trường phân thức của miền phân tích duy nhất $\mathbf F_2[t]$, và $t$ là phần tử nguyên tố trong $\mathbf F_2[t]$, nên áp dụng tiêu chuẩn Eisenstein cho phần tử nguyên tố $t$ ta thấy $x^2-t$ bất khả quy trong $\mathbf F_2[t]$, do đó cũng bất khả quy trong $\mathbf F_2(t)$. Tuy nhiên, đạo hàm của nó bằng $0$, nên $x^2-t$ không tách được. Thực tế, trong trường mở rộng $\mathbf F_2(t)(\sqrt t)$, nó có nghiệm kép $\sqrt t$.

Cuối cùng quay lại thảo luận về mở rộng trường.

???+ abstract "Mở rộng tách được"
    Đối với mở rộng đại số $E/F$, nếu với mọi $\alpha\in E$ đa thức tối tiểu của $\alpha$ đều là đa thức tách được, thì trường $E$ được gọi là **mở rộng tách được** (separable extension) của trường $F$.

Mọi mở rộng đại số trên trường hoàn hảo đều là mở rộng tách được. Điều này cũng có thể dùng làm định nghĩa tương đương của trường hoàn hảo.

Nếu một mở rộng đại số vừa là mở rộng chuẩn tắc, vừa là mở rộng tách được, thì nó cũng được gọi là mở rộng Galois. Trong mở rộng Galois, bất kỳ đa thức bất khả quy nào cũng không có nghiệm bội, và số lượng nghiệm đều đúng bằng bậc của đa thức, do đó các phép hoán vị trên các nghiệm có thể phản ánh đầy đủ tính chất của mở rộng trường và đa thức. Một mở rộng như vậy cung cấp nền tảng để xây dựng lý thuyết Galois. Bạn đọc quan tâm có thể tham khảo tài liệu liên quan ở cuối bài.

## Trường chia đường tròn

Làm ví dụ đơn giản cho mở rộng trường, phần này thảo luận về trường chia đường tròn. Một ví dụ đơn giản khác về mở rộng trường là [trường bậc hai](../number-theory/quadratic.md).

### Nhóm căn đơn vị

Trong trường số phức $\mathbf C$, nghiệm của đa thức $x^n-1$ được gọi là **căn đơn vị bậc $n$** ($n$-th root of unity). Ký hiệu $\zeta_n=\mathrm{e}^{2\pi\mathrm{i}/n}$. Khi đó, toàn bộ các căn đơn vị bậc $n$ chính là tập hợp $C_n=\{\zeta_n^k:k\in\mathbf Z\}$. Dưới phép toán nhân, $C_n$ tạo thành nhóm cyclic cấp $n$, có thể ký hiệu là $\langle\zeta_n\rangle$, gọi là nhóm căn đơn vị bậc $n$. Các phần tử sinh của nhóm $C_n$, tức là những phần tử có cấp đúng bằng $n$, được gọi là **căn đơn vị nguyên thủy bậc $n$** (primitive $n$-th root of unity). Tập hợp các căn đơn vị nguyên thủy bậc $n$ là $P_n=\{\zeta_n^k:k\in\mathbf Z,k\perp n\}$, có đúng $\varphi(n)$ phần tử; trong đó $\varphi(n)$ là [hàm phi Euler](../number-theory/euler-totient.md). Phân loại các phần tử của nhóm căn đơn vị $C_n$ theo cấp của chúng, ta thu được phân hoạch sau:

$$
C_n=\bigcup_{d|n}P_d.
$$

Đếm số phần tử ở hai vế, ta thu được đồng nhất thức $n=\sum_{d\mid n}\varphi(d)$.

### Trường chia đường tròn

Trường chia đường tròn là trường mở rộng thu được bằng cách thêm căn đơn vị vào trường số hữu tỷ.

???+ abstract "Trường chia đường tròn"
    Trường mở rộng $\mathbf Q(\zeta_n)$ thu được khi thêm căn đơn vị phức bậc $n$ là $\zeta_n=\mathrm{e}^{2\pi\mathrm{i}/n}$ vào trường số hữu tỷ $\mathbf Q$ được gọi là **trường chia đường tròn bậc $n$** ($n$-th cyclotomic field).

Vì toàn bộ các căn đơn vị bậc $n$ tạo thành nhóm cyclic $\langle\zeta_n\rangle$ dưới phép toán nhân, trường chia đường tròn $\mathbf Q(\zeta_n)$ cũng bao gồm tất cả các căn đơn vị bậc $n$ này. Thực chất, $\mathbf Q(\zeta_n)$ chính là trường tách của đa thức $x^n-1$ trên trường $\mathbf Q$.

???+ note "Định lý"
    Trường chia đường tròn $\mathbf Q(\zeta_n)$ là trường tách của đa thức $x^n-1$ trên trường số hữu tỷ $\mathbf Q$.

??? note "Chứng minh"
    Giả sử $F$ là trường tách của đa thức $x^n-1$ trên trường số hữu tỷ $\mathbf Q$. Vì trên $\mathbf Q(\zeta_n)$ có toàn bộ các nghiệm phức của đa thức $x^n-1$, nên $F\subseteq\mathbf Q(\zeta_n)$. Ngược lại, vì $\zeta_n\in F$, nên tất yếu có $\mathbf Q(\zeta_n)=F$. Điều này chứng tỏ $F=\mathbf Q(\zeta_n)$.

Điều này có thể dùng làm định nghĩa tương đương của trường chia đường tròn. Thực ra, thêm bất kỳ căn đơn vị nguyên thủy bậc $n$ nào cũng đều thu được $\mathbf Q(\zeta_n)$.

### Đa thức chia đường tròn

Trường chia đường tròn $\mathbf Q(\zeta_n)$ là mở rộng đại số đơn trên trường số hữu tỷ $\mathbf Q$. Theo phân tích ở trên, một trường như vậy luôn đẳng cấu với vành thương của một vành đa thức nào đó. Để có được đẳng cấu như vậy, cần phân tích đa thức tối tiểu $f(x)$ của $\zeta_n$. Vì $\zeta_n$ là nghiệm của $x^n-1$, nên $f(x)$ tất yếu là một ước của $x^n-1$. Điều này cho thấy cần khảo sát sự phân tích nhân tử của đa thức $x^n-1$ trong $\mathbf Q[x]$. Theo bổ đề Gauss, nó tất yếu có thể phân tích trong $\mathbf Z[x]$ thành tích của một số đa thức monic bất khả quy.

Vì $\mathbf Q(\zeta_n)$ là trường tách, đa thức $x^n-1$ có phân tích:

$$
x^n-1=\prod_{\zeta\in C_n}(x-\zeta)=\prod_{d\mid n}\prod_{\zeta\in P_d}(x-\zeta).
$$

Vì các căn đơn vị có cấp khác nhau có tính chất đại số khác nhau, chúng tất yếu không thể là nghiệm của cùng một đa thức bất khả quy. Do đó, để khảo sát đa thức tối tiểu của $\zeta_n$, chỉ cần xét nhân tử

$$
\Phi_n(x)=\prod_{\zeta\in P_n}(x-\zeta)
$$

trong phân tích trên là đủ. Đa thức tối tiểu của căn đơn vị $\zeta_n$ tất yếu là ước của $\Phi_n(x)$. Hơn nữa, $\Phi_n(x)$ được định nghĩa như vậy có tính chất sau:

???+ note "Định lý"
    $\Phi_n(x)$ là đa thức monic hệ số nguyên, và bất khả quy trong $\mathbf Z[x]$.

??? note "Chứng minh"
    Theo định nghĩa, $\Phi_n(x)$ hiển nhiên là đa thức monic. Trước tiên, cần chứng minh $\Phi_n(x)\in\mathbf Z[x]$. Theo bổ đề Gauss, đa thức $x^n-1$ có cùng phân tích trong $\mathbf Z[x]$ và $\mathbf Q[x]$, và mỗi nhân tử đều là đa thức monic hệ số nguyên. Trong phân tích này, mỗi nhân tử $f(x)$ đều bất khả quy trên $\mathbf Q[x]$, và tách trong $\mathbf Q(\zeta_n)$; mọi nghiệm của nó đều là căn đơn vị bậc $n$ và tất yếu có cùng cấp, nên các nghiệm này tất yếu đều thuộc về một $P_d$ nào đó chứ không thể nằm rải rác ở các $P_d$ khác nhau. Điều này có nghĩa là mỗi nhân tử $f(x)$ đều là ước của một $\Phi_d(x)$ nào đó. Do đó, $\Phi_n(x)$ có thể viết thành tích của một số đa thức monic hệ số nguyên, nên tất yếu cũng là đa thức monic hệ số nguyên.
    
    Tiếp theo, cần chứng minh $\Phi_n(x)$ bất khả quy trong $\mathbf Z[x]$. Giả sử nó có phân tích $f(x)g(x)$, với $f(x)$ bất khả quy trong $\mathbf Z[x]$, khi đó chỉ cần chứng minh $f(x)$ chứa tất cả các căn đơn vị nguyên thủy bậc $n$ là đủ. Nói cách khác, giả sử $\zeta$ là một nghiệm của $f(x)$, cần chứng minh với mọi $k\perp n$ thì $\zeta^k$ cũng là nghiệm của $f(x)$; do $k$ luôn có thể phân tích thành tích các số nguyên tố, nên chỉ cần chứng minh với mọi số nguyên tố $p\perp n$, $\zeta^p$ là nghiệm của $f(x)$ là được. Giả sử ngược lại, $\zeta^p$ là nghiệm của $g(x)$. Do đó, $\zeta$ là nghiệm chung của các đa thức $f(x)$ và $g(x^p)$ trong $\mathbf Z[x]$. Vì $f(x)$ là đa thức tối tiểu của $\zeta$ trên $\mathbf Q$, tất yếu $f(x)$ chia hết $g(x^p)$; tức tồn tại $h(x)\in\mathbf Z[x]$ sao cho $g(x^p)=f(x)h(x)$. Lấy modulo $p$ ở cả hai vế của đẳng thức, thu được đẳng thức trên $\mathbf F_p[x]$ là $\overline{g}(x^p)=\overline{f}(x)\overline{h}(x)$. Sử dụng tự đồng cấu Frobenius ta biết $\overline{g}(x)^p=\overline{f}(x)\overline{h}(x)$. Vì $\mathbf F_p[x]$ cũng là miền phân tích duy nhất, $\overline{g}(x)$ và $\overline{f}(x)$ tất yếu có ước chung không tầm thường, do đó $x^n-\overline 1=\overline{f}(x)\overline{g}(x)$ không tách được trên $\mathbf F_p$. Tuy nhiên, vì $p\perp n$, đạo hàm hình thức $nx^{n-1}$ của nó nguyên tố cùng nhau với chính nó, điều này mâu thuẫn với việc nó không tách được. Do đó, có thể chứng minh $\zeta^p$ tất yếu vẫn là nghiệm của $f(x)$, suy ra $f(x)$ chứa tất cả các căn đơn vị nguyên thủy bậc $n$, nó chính là $\Phi_n(x)$.

Điều này chứng tỏ rằng nó chính là đa thức tối tiểu của $\zeta_n$, cũng được gọi là **đa thức chia đường tròn bậc $n$** ($n$-th cyclotomic polynomial). Công thức định nghĩa ở trên chỉ ra rằng nó có $\varphi(n)$ nghiệm phức, và các nghiệm phức này chính là toàn bộ các căn đơn vị nguyên thủy bậc $n$; trong đó $\varphi(n)$ là [hàm phi Euler](../number-theory/euler-totient.md). Điều này cũng cho thấy $\mathbf Q(\zeta_n)/\mathbf Q$ là mở rộng bậc $\varphi(n)$.

Vành số nguyên đại số trong trường chia đường tròn $\mathbf Q(\zeta_n)$ là $\mathbf Z[\zeta_n]$. Ngoài ra, khi $\varphi(n)=2$, trường chia đường tròn là [mở rộng bậc hai](../number-theory/quadratic.md). Cụ thể, $\mathbf Q(\zeta_4)$ là trường bậc hai $\mathbf Q(\sqrt{-1})$; $\mathbf Q(\zeta_3)$ và $\mathbf Q(\zeta_6)$ giống nhau, đều là trường bậc hai $\mathbf Q(\sqrt{-3})$.

Sử dụng đa thức chia đường tròn, đa thức $x^n-1$ trong $\mathbf Z[x]$ có phân tích duy nhất

$$
x^n-1=\prod_{d\mid n}\Phi_d(x).
$$

Do đó, $(x^d-1)\mid(x^n-1)$ khi và chỉ khi $d\mid n$. Hơn nữa, áp dụng [Nghịch đảo Möbius](../number-theory/mobius.md) cho công thức này ta được

$$
\Phi_n(x)=\prod_{d\mid n}(x^d-1)^{\mu(n/d)}.
$$

Sử dụng biểu thức này, có thể tính đệ quy toàn bộ các đa thức chia đường tròn. Ở đây đưa ra ví dụ về vài đa thức chia đường tròn đầu tiên để bạn đọc làm quen.

???+ example "Đa thức chia đường tròn"
    $10$ đa thức chia đường tròn đầu tiên như sau:
    
    $$
    \begin{aligned}
    \Phi_1(x) &= x-1,\\
    \Phi_2(x) &= x+1,\\
    \Phi_3(x) &= x^2+x+1,\\
    \Phi_4(x) &= x^2+1,\\
    \Phi_5(x) &= x^4+x^3+x^2+x+1,\\
    \Phi_6(x) &= x^2-x+1,\\
    \Phi_7(x) &= x^6+x^5+x^4+x^3+x^2+x+1,\\
    \Phi_8(x) &= x^4+1,\\
    \Phi_9(x) &= x^6+x^3+1,\\
    \Phi_{10}(x) &= x^4-x^3+x^2-x+1.
    \end{aligned}
    $$
    
    Một sự thật thú vị là, mặc dù có vẻ như hệ số của các đa thức chia đường tròn này chỉ có thể là $0$ và $\pm1$, nhưng đối với $n$ tổng quát, kết luận này là sai. Phản ví dụ đầu tiên xuất hiện ở $\Phi_{105}(x)$, hơn nữa có thể chứng minh rằng khi $n$ tăng lên, hệ số của nó có thể nhận giá trị lớn tùy ý.

Sử dụng công thức nghịch đảo Möbius ở trên, có thể tổng kết các tính chất sau để đơn giản hóa việc tính $\Phi_n(x)$:

???+ note "Tính chất"
    Đối với đa thức chia đường tròn $\Phi_n(x)$, ta có:
    
    1.  Nếu số nguyên tố $p\mid n$, thì $\Phi_{pn}(x)=\Phi_n(x^p)$;
    2.  Nếu số nguyên tố $p\perp n$, thì $\Phi_{pn}(x)=\dfrac{\Phi_n(x^p)}{\Phi_n(x)}$;
    3.  Đặc biệt, nếu $n>1$ là số lẻ, thì $\Phi_{2n}(x)=\Phi_n(-x)$;
    4.  Đối với số nguyên tố $p$, ta có $\Phi_{p}(x)=1+x+\cdots+x^{p-1}$;
    5.  Đặc biệt, $\Phi_{2^k}(x)=x^{2^{k-1}}+1$.

Những tính chất này cho thấy, trọng tâm của việc tính đa thức chia đường tròn nằm ở trường hợp bậc là số lẻ không chứa thừa số chính phương. Mà đối với trường hợp này, có thể dùng tính chất hai để thêm lần lượt từng ước nguyên tố; mỗi lần thêm một ước nguyên tố, chỉ cần thực hiện một phép chia đa thức.

Đa thức chia đường tròn còn rất nhiều tính chất khác.

???+ note "Định lý"
    Giả sử $\Phi_n(x)$ là đa thức chia đường tròn bậc $n>1$, và bậc của đa thức là $\varphi(n)$. Khi đó, ta có:
    
    1.  Đa thức $\Phi_n(x)$ là đa thức đối xứng (palindrome), hệ số bậc $j$ và hệ số bậc $\varphi(n)-j$ của nó bằng nhau, tức là $\Phi_n(x)=x^{\varphi(n)}\Phi_n(1/x)$;
    2.  Hệ số bậc $\varphi(n)-1$ của đa thức bằng hàm Möbius $-\mu(n)$;
    3.  Nếu $n$ là lũy thừa của số nguyên tố $p^k$, thì $\Phi_n(1)=p$; ngược lại, $\Phi_n(1)=1$;
    4.  Giả sử $b>1$ và $p$ là ước nguyên tố của $\Phi_n(b)$, khi đó $p\mid n$, hoặc $n$ là cấp của $b$ trong nhóm nhân $(\mathbf Z/p\mathbf Z)^\times$, và hai trường hợp này không thể xảy ra đồng thời.

??? note "Chứng minh"
    Đối với ba tính chất đầu, chỉ cần sử dụng nghịch đảo Möbius là đủ. Đối với 1, xét trực tiếp dạng nghịch đảo Möbius của $\Phi_n(x)$, tức $\Phi_n(x)=\prod_{d\mid n}(x^d-1)^{\mu(n/d)}$; đối với 2, đặt hệ số bậc $\varphi(n)-1$ của $\Phi_n(x)$ là $f(n)$, so sánh hệ số bậc $n-1$ ở hai vế của đẳng thức $x^n-1=\prod_{d\mid n}\Phi_d(x)$ ta thấy $\sum_{d\mid n}f(d)=-[n=1]$, sau đó thực hiện nghịch đảo Möbius; đối với 3, chia cả hai vế của $x^n-1=\prod_{d\mid n}\Phi_d(x)$ cho $\Phi_1(x)=x-1$, rồi thay $x=1$, ta có $n=\prod_{d\mid n,d\neq 1}\Phi_d(1)$, sau đó thực hiện nghịch đảo Möbius.
    
    Dưới đây chứng minh tính chất thứ tư. Trước tiên, nếu $n$ là cấp của $b$ trong nhóm nhân $(\mathbf Z/p\mathbf Z)^\times$, thì $n$ là số nguyên dương nhỏ nhất thỏa mãn $p\mid b^n-1$, do đó $p\mid\Phi_n(b)$. Ngược lại, nếu $p\mid\Phi_n(b)$, thì có $b^n\equiv 1\pmod p$; nhưng nếu $n$ không phải là cấp của $b$ trong nhóm nhân $(\mathbf Z/p\mathbf Z)^\times$, đặt cấp của nó là $k$, tất yếu có $k\mid n$ và $p\mid\Phi_k(b)$. Lúc này, $\Phi_k(x)$ và $\Phi_n(x)$ có nghiệm chung $b$ trong trường $\mathbf F_p$, điều này chứng tỏ $x^n-1$ có nghiệm bội $b$. Điều này chứng tỏ $p\mid n$; nếu không, $x^n-1$ nguyên tố cùng nhau với đạo hàm của nó, nên tách được trên $\mathbf F_p$, không thể có nghiệm bội. Do đó, ước nguyên tố $p$ của $\Phi_n(b)$ chỉ có hai trường hợp: $p\mid n$, hoặc $n$ là cấp của $b$ trong nhóm nhân $(\mathbf Z/p\mathbf Z)^\times$. Hai trường hợp này loại trừ lẫn nhau, vì trường hợp sau suy ra $n\mid p-1$.

Đa thức chia đường tròn cũng có thể dùng để giải quyết một số bài toán số học và đại số. Chẳng hạn như độ dài chu kỳ tuần hoàn của phân số khi viết dưới dạng số thập phân ở một cơ số nào đó có liên hệ mật thiết với đa thức chia đường tròn. Đối với những ứng dụng cụ thể này, bạn đọc quan tâm có thể tham khảo tài liệu ở cuối bài.

## Trường hữu hạn

**Trường hữu hạn** (finite field), còn gọi là **trường Galois** (Galois field), là trường chỉ có hữu hạn phần tử. Cấu trúc của trường hữu hạn được xác định duy nhất bởi số lượng phần tử của nó, và số lượng phần tử của nó tất yếu phải là lũy thừa của một số nguyên tố.

???+ note "Định lý"
    Trường có kích thước $q$ tồn tại khi và chỉ khi $q$ có dạng lũy thừa số nguyên tố $p^n$. Hơn nữa, trường như vậy là duy nhất sai khác một đẳng cấu, ký hiệu là $\mathbf F_q$. Số nguyên tố $p$ là đặc số của trường $\mathbf F_q$, số nguyên dương $n$ là bậc của mở rộng trường $\mathbf F_q/\mathbf F_p$. Cuối cùng, $\mathbf F_q$ là trường tách của đa thức $x^q-x$ trên $\mathbf F_p$, và chứa đúng $q$ nghiệm phân biệt của $x^q-x$.

??? note "Chứng minh"
    Giả sử trường $F$ là trường hữu hạn. Đặc số của trường $F$ tất yếu hữu hạn, ký hiệu là $p$; do đó, trường $F$ có trường con nguyên tố $\mathbf F_p$. Hơn nữa, trường $F$ tất yếu là mở rộng hữu hạn trên $\mathbf F_p$, ký hiệu bậc mở rộng là $n$. Với tư cách là không gian vector $n$ chiều trên $\mathbf F_p$, trường $F$ có $q=p^n$ phần tử. Toàn bộ các phần tử khác không của trường $F$ tạo thành nhóm $F^\times$, cấp của nó là $q-1$, nên có $x^{q-1}=1$. Do đó, mọi phần tử của $F=F^\times\cup\{0\}$ đều thỏa mãn $x^q=x$, tức chúng là $q$ nghiệm phân biệt của đa thức $x^q-x$. Vì vậy, trong trường $F$ đa thức $x^q-x$ có ước $\prod_{\alpha\in F}(x-\alpha)$, nhưng bậc của ước này đã là $q$ và hệ số bậc cao nhất bằng $1$, nên $x^q-x=\prod_{\alpha\in F}(x-\alpha)$. Điều này chứng tỏ $x^q-x$ tách trong $F$. Đối với bất kỳ trường nào có thể làm cho $x^q-x$ tách, do $x^q-x$ có $q$ nghiệm phân biệt nên tất yếu phải có ít nhất $q$ phần tử. Điều này chứng tỏ $F$ là trường nhỏ nhất làm cho $x^q-x$ tách được, tức là trường tách của $x^q-x$. Tóm lại, trường hữu hạn kích thước $q$ tất yếu là trường tách của đa thức $x^q-x$ trên trường con nguyên tố của nó. Vì trường tách là duy nhất sai khác một đẳng cấu, nên trường kích thước $q$ tất yếu cũng duy nhất.
    
    Ngược lại, cho trước số nguyên tố $p$ và lũy thừa $q=p^n$ của nó, cần chứng minh trường tách của đa thức $x^q-x$ trên $\mathbf F_p$ có đúng $q$ phần tử, mới có thể khẳng định tồn tại trường cấp $q$ với mọi lũy thừa số nguyên tố $q$. Vì trường tách của đa thức $x^q-x$ trên $\mathbf F_p$ luôn tồn tại, nên có thể đặt tập hợp gồm tất cả các nghiệm của đa thức $x^q-x$ trong trường tách đó là $F$. Bây giờ cần chứng minh $F$ là một trường, từ đó nó chính là bản thân trường tách của đa thức $x^q-x$. Nhưng bằng cách lặp $n$ lần tự đồng cấu Frobenius có thể thấy $x\mapsto x^q$ cũng là tự đồng cấu, do đó với mọi $\alpha,\beta\in F$ đều có $(\alpha\pm\beta)^q=\alpha^q\pm\beta^q$, $(\alpha\beta)^q=\alpha^q\beta^q$ và $(\alpha^{-1})^q=(\alpha^q)^{-1}$. Vì vậy, tập $F$ đóng đối với phép cộng, trừ, nhân, chia, nó là một trường. Điều này chứng tỏ $F$ chính là trường tách của đa thức $x^q-x$ trên $\mathbf F_p$.

???+ note "Hệ quả"
    Trong trường hữu hạn $\mathbf F_q$ ($q>2$), tổng của toàn bộ các phần tử khác không là $0$, tích của chúng là $-1$.

??? note "Chứng minh"
    Toàn bộ các phần tử khác không của trường hữu hạn chính là $q-1$ nghiệm của đa thức $x^{q-1}-1$, áp dụng định lý Viète là được.

Trong trường nguyên tố $\mathbf F_p$, kết luận về tích của hệ quả này chính là (một phần của) [Định lý Wilson](../number-theory/factorial.md#định-lý-wilson) trong số học.

### Cấu trúc phép nhân

Nhóm nhân $\mathbf F_q^\times=\mathbf F_q\setminus\{0\}$ của trường hữu hạn chắc chắn là nhóm cyclic.

???+ note "Định lý"
    Nhóm con hữu hạn của nhóm nhân của trường $F$ chắc chắn là nhóm cyclic.

??? note "Chứng minh"
    Giả sử $G$ là nhóm con của nhóm nhân của trường $F$ và $|G|=n$. Do đó, $G$ là nhóm Abel hữu hạn. Theo định lý cơ bản về nhóm Abel hữu hạn, nhóm $G$ có phân tích nhân tử bất biến $C_{n_1}\times\cdots\times C_{n_s}$ với $n_1\mid\cdots\mid n_s$. Vì vậy, với mọi phần tử $x$ trong $G$, đều có $x^{n_s}=1$. Nói cách khác, các phần tử trong nhóm $G$ đều là nghiệm của đa thức $x^{n_s}-1$ trên trường $F$. Tuy nhiên, đa thức $x^{n_s}-1$ có tối đa $n_s$ nghiệm phân biệt, tức là $n\le n_s$. Nhưng $n_s\le n$, nên thực chất phải có $n_s=n$. Điều này chứng tỏ $G\cong C_{n_s}$, tức nhóm $G$ là nhóm cyclic.

???+ note "Hệ quả"
    Nhóm nhân của trường hữu hạn $\mathbf F_q$ thỏa mãn $\mathbf F_q^\times\cong C_{q-1}$.

Nhóm cyclic $\mathbf F_q^\times$ có $\varphi(q-1)$ phần tử sinh, chúng được gọi là phần tử nguyên thủy của trường hữu hạn; trong đó $\varphi(n)$ là [hàm phi Euler](../number-theory/euler-totient.md).

???+ abstract "Phần tử nguyên thủy"
    Phần tử sinh của nhóm nhân của trường hữu hạn $\mathbf F_q$ được gọi là **phần tử nguyên thủy** (primitive element) của $\mathbf F_q$.

??? warning "Phần tử nguyên thủy trong mở rộng đơn và phần tử nguyên thủy trong trường hữu hạn không giống nhau"
    Mặc dù tên gọi của phần tử nguyên thủy trong mở rộng đơn và phần tử nguyên thủy trong trường hữu hạn giống nhau, hai khái niệm này không giống nhau. Phần tử nguyên thủy trong mở rộng đơn là phần tử sinh của mở rộng đơn tương ứng, còn phần tử nguyên thủy trong trường hữu hạn là phần tử sinh của nhóm nhân tương ứng (với tư cách là nhóm cyclic). Phần tử nguyên thủy của trường hữu hạn với tư cách là mở rộng đơn của trường con nguyên tố của nó, chưa chắc đã là phần tử nguyên thủy của bản thân trường hữu hạn đó. Ví dụ, trong $\mathbf F_{25}\cong\mathbf F_5[x]/(x^2+x+1)$, $\overline x$ là phần tử nguyên thủy của mở rộng trường, nhưng không phải là phần tử nguyên thủy của trường $\mathbf F_{25}$, vì cấp của nó là $3$.

??? warning "Phần tử nguyên thủy trong $\mathbf F_{q}$ và căn nguyên thủy modulo $q$ cũng không giống nhau"
    Đối với trường hữu hạn $\mathbf F_{q}$ có đặc số lẻ, luôn tồn tại [căn nguyên thủy](./ring-theory.md#ứng-dụng-nhóm-nhân-các-lớp-đồng-dư-số-nguyên) (primitive root) modulo $q$. Tuy nhiên, không nên nhầm lẫn nó với phần tử nguyên thủy (primitive element) trong trường hữu hạn $\mathbf F_{q}$. Mặc dù chúng đều là phần tử sinh của cấu trúc nhân tương ứng khi coi là nhóm cyclic, nhưng $(\mathbf Z/q\mathbf Z)^\times$ và $\mathbf F_q$ không giống nhau trong trường hợp bản thân $q$ không phải là số nguyên tố. Chẳng hạn, cấp của nhóm trước là $\varphi(q)$ còn cấp của nhóm sau là $q-1$, kích thước của hai nhóm nhân này đã không giống nhau.

Giả sử $\alpha$ là một phần tử nguyên thủy của trường hữu hạn $\mathbf F_q$. Khi đó, với mọi phần tử khác không $x\in\mathbf F_q^\times$ đều tồn tại duy nhất số tự nhiên $k<q-1$ sao cho $x=\alpha^k$; số $k$ này được gọi là **logarit rời rạc** (discrete logarithm) của phần tử $x$ theo cơ số $\alpha$ trên $\mathbf F_q$. Tương tự như trường hợp trên $\mathbf F_p$, độ phức tạp của [thuật toán logarit rời rạc](../number-theory/discrete-logarithm.md) đều tương đối cao.

Thông qua phép toán nhân, phần tử nguyên thủy đã có thể sinh ra toàn bộ các phần tử khác không của trường. Điều này cho thấy trường hữu hạn với tư cách là mở rộng của trường con của nó, chắc chắn là mở rộng đơn.

???+ note "Định lý"
    Đối với trường hữu hạn $\mathbf F_q$, giả sử $F$ là trường con của $\mathbf F_q$, khi đó $\mathbf F_q$ là mở rộng đại số đơn trên $F$; hơn nữa giả sử $\alpha$ là phần tử nguyên thủy của $\mathbf F_q$, khi đó $\mathbf F_q=F(\alpha)$.

Đa thức tối tiểu của phần tử nguyên thủy là đa thức bất khả quy trên trường con của trường hữu hạn.

### Quan hệ bao hàm

Trường con của trường hữu hạn cũng là trường hữu hạn. Quan hệ bao hàm giữa các trường hữu hạn cũng được quyết định hoàn toàn bởi cấp của chúng.

???+ note "Định lý"
    Giả sử $\mathbf F_q$ và $\mathbf F_r$ là các trường hữu hạn, khi đó $\mathbf F_r$ là trường con của $\mathbf F_q$ khi và chỉ khi tồn tại $k$ sao cho $q=r^k$. Nói cách khác, $\mathbf F_{p^d}$ là trường con của $\mathbf F_{p^n}$ khi và chỉ khi $d\mid n$.

??? note "Chứng minh"
    Nếu $\mathbf F_r$ là trường con của $\mathbf F_q$, thì cả hai tất yếu có cùng đặc số $p$. Các mở rộng trường $\mathbf F_q/\mathbf F_r$, $\mathbf F_r/\mathbf F_p$ và $\mathbf F_q/\mathbf F_p$ đều là mở rộng đại số đơn; ký hiệu bậc mở rộng của chúng lần lượt là $k,d,n$, thì bậc mở rộng tất yếu thỏa mãn $n=kd$. Hơn nữa, $r=p^d$ và $q=p^n$, đồng thời có $q=p^n=p^{kd}=(p^d)^k=r^k$.
    
    Ngược lại, cần chứng minh với mọi $d\mid n$, $\mathbf F_{p^d}$ đều là trường con của $\mathbf F_{p^n}$. Đặt $r=p^d$ và $q=p^n$. Giả sử $F$ là tập hợp toàn bộ các nghiệm của phương trình $x^r-x=0$ trong trường hữu hạn $\mathbf F_q$. Thông qua tự đồng cấu Frobenius có thể chứng minh tập $F$ tất yếu tạo thành một trường; điểm mấu chốt là phải chứng minh có đúng $r$ nghiệm như vậy, từ đó mới có $F\cong\mathbf F_r$. Vì $d\mid n$, nên $(p^d-1)\mid(p^n-1)$, suy ra $(x^{p^d-1}-1)\mid(x^{p^n-1}-1)$, tức là $(x^r-x)\mid (x^q-x)$. Vì vậy, $x^r-x$ tách trên $\mathbf F_q$, do đó có $r$ nghiệm phân biệt trong $\mathbf F_q$. Điều này chứng tỏ $F\cong\mathbf F_r$ là trường con của $\mathbf F_q$.

Định lý này chỉ ra rằng quan hệ bao hàm của các trường hữu hạn $\mathbf F_{p^n}$ tương ứng với quan hệ chia hết giữa các số mũ $n$ trong cấp $p^n$ của trường. Dàn (lattice) được tạo thành bởi tất cả các trường hữu hạn $\mathbf F_{p^n}$ có đặc số $p$ cũng đẳng cấu với dàn được tạo thành bởi các số nguyên $n$ dưới quan hệ chia hết. Đương nhiên, để các phép toán như giao giữa các trường hữu hạn $\mathbf F_{p^n}$ có ý nghĩa, cần nhúng tất cả các trường có đặc số $p$ vào bao đóng đại số của $\mathbf F_p$.

???+ note "Định lý"
    Giả sử $F$ là bao đóng đại số của $\mathbf F_p$, khi đó tập hợp các nghiệm của đa thức $x^{p^n}-x$ trong trường $F$ tạo thành trường hữu hạn $\mathbf F_{p^n}$. Khi đó, ta có:
    
    1.  $F=\bigcup_{n=1}^\infty\mathbf F_{p^n}$, tức là bao đóng đại số của $\mathbf F_p$ chính là hợp của tất cả các trường hữu hạn có đặc số $p$;
    2.  Dàn được tạo thành bởi toàn bộ các trường hữu hạn $\mathbf F_{p^n}$ có đặc số $p$ dưới quan hệ bao hàm đẳng cấu với dàn được tạo thành bởi các số nguyên $n$ dưới quan hệ chia hết. Đặc biệt, giao của $\mathbf F_{p^n}$ và $\mathbf F_{p^m}$ là $\mathbf F_{p^n}\cap\mathbf F_{p^m}=\mathbf F_{p^{\gcd(n,m)}}$, còn trường nhỏ nhất đồng thời chứa $\mathbf F_{p^n}$ và $\mathbf F_{p^m}$ là $\mathbf F_{p^n}\mathbf F_{p^m}=\mathbf F_{p^{\operatorname{lcm}(n,m)}}$.

??? note "Chứng minh"
    Điểm mấu chốt nằm ở việc chứng minh phần thứ nhất, tức là $\bigcup_{n=1}^\infty\mathbf F_{p^n}$ là bao đóng đại số của $\mathbf F_p$. Phần thứ hai là hệ quả đơn giản từ định lý về trường con của trường hữu hạn ở trên.
    
    Chú ý rằng, lấy bất kỳ $\alpha\in\bigcup_{n=1}^\infty\mathbf F_{p^n}$, tất yếu tồn tại $n\in\mathbf N_+$ sao cho $\alpha\in\mathbf F_{p^n}$, do đó $\alpha$ là phần tử đại số trên $\mathbf F_p$; vì vậy $\bigcup_{n=1}^\infty\mathbf F_{p^n}$ là mở rộng đại số của $\mathbf F_p$. Đối với bất kỳ đa thức bậc $m$ nào $f(x)$ trên $\mathbf F_p$, nó có tối đa $m$ nghiệm phân biệt $\{\alpha_i\}_{i=1}^m$ trong bao đóng đại số $F$. Đặt bậc của đa thức tối tiểu của nghiệm $\alpha_i$ là $n_i$, khi đó $\alpha_i$ tất yếu nằm trong trường $\mathbf F_{p^{n_i}}$; do đó, mọi nghiệm của $f(x)$ đều nằm trong $\bigcup_{n=1}^\infty\mathbf F_{p^n}$, tức là $f(x)$ tách trên $\bigcup_{n=1}^\infty\mathbf F_{p^n}$. Theo định nghĩa bao đóng đại số, $\bigcup_{n=1}^\infty\mathbf F_{p^n}$ chính là bao đóng đại số của $\mathbf F_p$.

### Nhóm tự đẳng cấu

Các trường con trên trường hữu hạn $\mathbf F_q$ đều là tập nghiệm của đa thức có dạng $x^r-x$. Nói cách khác, chúng đều là tập điểm bất động của một ánh xạ $x\mapsto x^r$ nào đó. Điều này thực chất hé lộ mối liên hệ sâu sắc giữa các trường con của trường hữu hạn và các nhóm con của nhóm tự đẳng cấu.

Trên trường có đặc số $p$ đều có tự đồng cấu Frobenius $\sigma_p:x\mapsto x^p$. Đối với trường hợp trường hữu hạn $\mathbf F_q$, đây cũng là tự đẳng cấu; điều này chứng tỏ các trường hữu hạn $\mathbf F_q$ đều là trường hoàn hảo. Nhóm tự đẳng cấu của trường $\mathbf F_q$ chính là nhóm cyclic cấp $n$ là $\langle \sigma_p\rangle$, với một phần tử sinh chính là tự đồng cấu Frobenius $\sigma_p$.

???+ note "Định lý"
    Nhóm tự đẳng cấu $\operatorname{Aut}(\mathbf F_q)=\langle\sigma_p\rangle$ của trường hữu hạn $\mathbf F_q$ là nhóm cyclic cấp $n$, và phần tử sinh $\sigma_p$ là tự đồng cấu Frobenius $x\mapsto x^p$.

??? note "Chứng minh"
    Trước tiên, tự đồng cấu Frobenius $\sigma_p$ là tự đẳng cấu trên trường hữu hạn $\mathbf F_q$, vì đơn ánh trên tập hữu hạn tất yếu cũng là toàn ánh. Do đó, $\sigma_p\in\operatorname{Aut}(\mathbf F_q)$.
    
    Tiếp theo, cấp của $\sigma_p$ là $n$. Điều này là do với mọi $x\in\mathbf F_q$ đều có $\sigma_p^n(x)=x^{p^n}=x$, nên $\sigma_p^n$ là ánh xạ đồng nhất; hơn nữa với bất kỳ $k<n$ nào thì $\sigma_p^k$ đều không phải ánh xạ đồng nhất, nếu không mọi phần tử của $\mathbf F_q$ đều phải là nghiệm của $x^{p^k}-x$, điều này không thể xảy ra.
    
    Cuối cùng, $\operatorname{Aut}(\mathbf F_q)$ có tối đa $n$ phần tử. Giả sử $\alpha$ là một phần tử nguyên thủy của $\mathbf F_q$, khi đó tự đẳng cấu $\sigma\in \operatorname{Aut}(\mathbf F_q)$ được xác định duy nhất bởi giá trị $\sigma(\alpha)$ của nó tại $\alpha$. Tuy nhiên, $\sigma$ bắt buộc phải ánh xạ $\alpha$ tới phần tử liên hợp của nó; nếu không, $\alpha$ và $\sigma(\alpha)$ không còn là nghiệm của cùng một đa thức tối tiểu nữa. Chỉ có $n$ phần tử liên hợp như vậy, điều này chứng tỏ $\operatorname{Aut}(\mathbf F_q)$ cũng có tối đa $n$ phần tử.
    
    Do đó, $n$ phần tử trong $\operatorname{Aut}(\mathbf F_q)$ chính là $\langle\sigma_p\rangle$. Định lý được chứng minh.

Các nhóm con của nhóm tự đẳng cấu $\operatorname{Aut}(\mathbf F_q)$ tương ứng một-một với các trường con trên trường hữu hạn $\mathbf F_q$.

???+ note "Định lý"
    Giả sử $\mathbf F_q$ là trường hữu hạn, $\mathcal F$ là tập toàn bộ các trường con của nó, $\mathcal G$ là tập toàn bộ các nhóm con của nhóm tự đẳng cấu $\operatorname{Aut}(\mathbf F_q)$ của nó. Khi đó, ta có:
    
    1.  Đối với $F\in\mathcal F$, đặt $\operatorname{Aut}(\mathbf F_q/F)$ là tập hợp các tự đẳng cấu trong $\operatorname{Aut}(\mathbf F_q)$ giữ nguyên $F$, tức $\operatorname{Aut}(\mathbf F_q/F)=\{\sigma\in\operatorname{Aut}(\mathbf F_q):\forall x\in F(\sigma(x)=x)\}$, khi đó $\operatorname{Aut}(\mathbf F_q/F)\le\operatorname{Aut}(\mathbf F_q)$;
    2.  Đối với $G\in\mathcal G$, đặt $F^G$ là giao của các tập điểm bất động của mọi tự đẳng cấu trong $G$, tức $F^G=\{x\in\mathbf F_q:\forall\sigma\in G(\sigma(x)=x)\}$, khi đó $F^G$ là trường con của $\mathbf F_q$;
    3.  Ánh xạ $F\rightarrow\operatorname{Aut}(\mathbf F_q/F)$ và ánh xạ $G\rightarrow F^G$ là ánh xạ ngược của nhau, và là một tương ứng một-một giữa $\mathcal F$ và $\mathcal G$;
    4.  Tương ứng một-một này ánh xạ quan hệ mở rộng giữa các trường con thành quan hệ bao hàm giữa các nhóm con, tức là với mọi $F_1\subseteq F_2$, đều có $\operatorname{Aut}(\mathbf F_q/F_2)\le\operatorname{Aut}(\mathbf F_q/F_1)$.

Kết luận này là trường hợp đặc biệt của định lý cơ bản của lý thuyết Galois tổng quát; nó liên hệ mở rộng trường với nội dung của lý thuyết nhóm, từ đó có thể giải quyết bài toán mở rộng trường bằng phương pháp lý thuyết nhóm.

### Đa thức bất khả quy

Đa thức bất khả quy trên trường hữu hạn $\mathbf F_q$ rất dễ xác định. Vì mỗi đa thức bất khả quy bậc $n$ trên trường hữu hạn $\mathbf F_q$ đều tương ứng với một mở rộng đại số bậc $n$, mà mở rộng như vậy là duy nhất, nên nghiệm của mọi đa thức bất khả quy bậc $n$ đều có thể tìm thấy trong $\mathbf F_{q^n}$. Điều này chứng tỏ đa thức bất khả quy bậc $n$ trên $\mathbf F_q$ tất yếu là ước của $x^{q^n}-x$. Để xác định tất cả các đa thức bất khả quy bậc $n$ trên trường hữu hạn $\mathbf F_q$, cần khảo sát sự phân tích nhân tử của $x^{q^n}-x$ trên $\mathbf F_q$. Điều này rất giống với trường hợp của đa thức chia đường tròn.

Các phần tử đại số trên trường hữu hạn $\mathbf F_q$ có thể phân loại theo bậc của đa thức tối tiểu của chúng. Đặt $P_n$ là tập hợp các phần tử đại số có bậc đa thức tối tiểu đúng bằng $n$, khi đó

$$
\mathbf F_{q^n} = \bigcup_{d\mid n}P_d.
$$

Điều này tương ứng với phân tích nhân tử

$$
x^{q^n}-x = \prod_{d|n}\prod_{\zeta\in P_d}(x-\zeta).
$$

Vì đa thức bất khả quy bậc $n$ có $n$ nghiệm, hơn nữa bậc đa thức tối tiểu của các nghiệm này đều là $n$, nên đa thức bất khả quy bậc $n$ tất yếu là ước của đa thức

$$
\prod_{\zeta\in P_n}(x-\zeta) = \prod_{d\mid n}\left(x^{q^d}-x\right)^{\mu(n/d)};
$$

biểu thức này thu được bằng cách áp dụng [Nghịch đảo Möbius](../number-theory/mobius.md) cho phân tích nhân tử ở trên. Vì bậc của đa thức này là

$$
\sum_{d\mid n}\mu(d)q^{n/d},
$$

nên trên $\mathbf F_q$ có tổng cộng

$$
\frac1n\sum_{d\mid n}\mu(d)q^{n/d}
$$

đa thức monic bất khả quy bậc $n$. Đây chính là số lượng vòng cổ phi tuần hoàn độ dài $n$ có thể string từ các hạt có $q$ màu khi không tính phép xoay ([Chứng minh](../combinatorics/polya.md#nhóm-cyclic)), nên còn được gọi là đa thức vòng cổ (necklace polynomial).

???+ note "Định lý"
    Trên trường hữu hạn $\mathbf F_q$ tồn tại đa thức bất khả quy với bậc tùy ý.

Vì đa thức bất khả quy trên trường hữu hạn có cấu trúc đơn giản, điều này khiến việc phân tích nhân tử đa thức trên trường hữu hạn trở nên rất dễ dàng. Chẳng hạn, để xác định toàn bộ các nhân tử bất khả quy bậc $n$ của một đa thức cho trước, chỉ cần tìm ước chung lớn nhất của đa thức đã cho với $x^{q^n}-x$ là được[^ddf]. Tương tự, chỉ cần đa thức bậc $n$ nguyên tố cùng nhau với đa thức $x^{q^k}-x$ với mọi $k<n$, thì có thể khẳng định đa thức bậc $n$ đó bất khả quy trên $\mathbf F_q$.

Phần trên đã chỉ ra rằng, nghiệm của đa thức bất khả quy trên trường hữu hạn chưa chắc đã là phần tử nguyên thủy của trường mở rộng tương ứng với tư cách trường hữu hạn. Đa thức tối tiểu của phần tử nguyên thủy của trường hữu hạn $\mathbf F_q$ trên trường con nguyên tố $\mathbf F_p$ của nó cũng được gọi là **đa thức nguyên thủy**[^prim-poly] (primitive polynomial) trên trường $\mathbf F_p$. Dùng đa thức như vậy để cài đặt trường mở rộng thì có thể đảm bảo $\overline x$ chắc chắn là phần tử nguyên thủy trong trường mở rộng. Đa thức nguyên thủy bậc $n$ trên trường $\mathbf F_p$ có thể thu được bằng cách phân tích nhân tử đa thức chia đường tròn $\Phi_{p^n-1}(x)$ trên $\mathbf F_p$.

???+ note "Định lý"
    Giả sử $p$ là số nguyên tố, $n$ là số nguyên dương, và $p\perp n$. Lại giả sử $d$ là cấp của phần tử $p$ trong nhóm nhân $(\mathbf Z/n\mathbf Z)^\times$. Khi đó, đa thức chia đường tròn $\Phi_n(x)$ trên trường $\mathbf F_p$ có thể phân tích thành tích của $\dfrac{\varphi(n)}{d}$ đa thức bất khả quy bậc $d$ trên $\mathbf F_p$; hơn nữa, khi và chỉ khi $n=p^d-1$, các nhân tử này là đa thức nguyên thủy. Đặc biệt, đa thức chia đường tròn $\Phi_n(x)$ bất khả quy trên trường $\mathbf F_p$ khi và chỉ khi $p$ là căn nguyên thủy modulo $n$.

??? note "Chứng minh"
    Nếu nhận thấy nghiệm của đa thức chia đường tròn bậc $n$ là tất cả các căn đơn vị nguyên thủy bậc $n$ của $\mathbf F_p$, mà bậc $d$ của đa thức tối tiểu của căn đơn vị nguyên thủy bậc $n$ chính là số lượng liên hợp của nó (bao gồm chính nó), tức bằng độ dài quỹ đạo của nó dưới tác động của nhóm tự đẳng cấu $\langle\sigma_p\rangle$, khi đó có thể thấy $d$ là độ dài quỹ đạo của nhóm con cyclic dưới ánh xạ $\zeta^i\mapsto\zeta^{ip}$ trong $\{\zeta^i:i\perp n\}$, tức là cấp của phần tử $p$ trong nhóm nhân $(\mathbf Z/n\mathbf Z)^\times$. Nếu không muốn phụ thuộc vào lý thuyết Galois, cũng có thể chứng minh điều này bằng cách chỉ ra $d$ là số nguyên dương nhỏ nhất sao cho $(x^n-1)\mid(x^{p^d-1}-1)$. Các kết luận còn lại là hiển nhiên.

Mặc dù đa thức bất khả quy rất quan trọng đối với việc cài đặt trường hữu hạn, nhưng để tìm một đa thức bất khả quy bậc $n$ trên trường hữu hạn $\mathbf F_q$ lại không có phương pháp tất định nào tốt. Thông thường có thể sinh ngẫu nhiên một đa thức bất khả quy như vậy. Vì trong tất cả các đa thức monic bậc $n$, tỷ lệ đa thức bất khả quy chiếm $\Theta(1/n)$, nên trước tiên có thể sinh ngẫu nhiên một đa thức monic bậc $n$ rồi kiểm tra xem nó có khả quy hay không. Làm như vậy có thể tìm thấy một đa thức bất khả quy sau khi sinh kỳ vọng $\Theta(n)$ đa thức monic. Đương nhiên, đa thức bất khả quy sinh theo cách này chưa chắc là đa thức nguyên thủy, hệ số cũng chưa chắc đơn giản. Trong thực tế, nếu kích thước của trường hữu hạn được cho trước, thường có thể tra bảng[^list-prim-poly] để tìm đa thức nguyên thủy có hệ số đơn giản, thuận tiện cho việc tính toán về sau.

### Cài đặt tham khảo

Phần này cung cấp một cài đặt naive cho trường hữu hạn, chỉ mang tính chất tham khảo. Trong code có cài đặt phương pháp sinh ngẫu nhiên đa thức bất khả quy.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/finite-field/finite-field_1.cpp"
    ```

Trong mật mã học, loại được sử dụng nhiều nhất là trường hữu hạn có đặc số $2$. Đối với loại trường hữu hạn này, có thể lưu trữ các phần tử trong trường dưới dạng string nhị phân 01, và dùng các phép toán thao tác bit để cài đặt các phép toán trong trường.

## Ứng dụng

Phần này liệt kê một số ứng dụng của mở rộng trường trong lập trình thi đấu. Trường hợp chủ yếu nhất là khi tính biểu thức số học trên một trường, trong quá trình trung gian cần đưa vào một số phần tử vốn không tồn tại trong trường ban đầu, từ đó làm cho việc tính toán trực tiếp trở nên khả thi. Bạn đọc hẳn đã quen thuộc với trường hợp dùng số phức để giải bài toán số thực, đó chính là ví dụ về mở rộng trên trường số thực; điều bạn đọc có thể còn tương đối xa lạ là mở rộng trên trường hữu hạn. Vì vậy, ở đây chủ yếu thảo luận về mở rộng trên trường hữu hạn, đặc biệt là mở rộng trên trường nguyên tố $\mathbf F_p$.

Trong một số trường hợp, mở rộng trường có thể làm giảm độ phức tạp tính toán, do đó là cần thiết, ví dụ như [Biến đổi Fourier nhanh](../poly/fft.md) trên trường số thực; trong một số trường hợp, mở rộng trường chỉ là một trong nhiều phương pháp giải quyết vấn đề, và thường có phương pháp với độ phức tạp tương tự có thể tránh sử dụng mở rộng trường, ví dụ như việc tính dãy số Fibonacci sắp đề cập ngay sau đây. Khi tìm hiểu các ứng dụng này, bạn đọc nên so sánh ưu nhược điểm của các phương pháp khác nhau, từ đó có thể lựa chọn phương pháp phù hợp khi giải quyết bài toán.

### Dãy số Fibonacci

Đối với việc tính [Dãy số Fibonacci](../combinatorics/fibonacci.md), các phương pháp phổ biến có quy hoạch động/truy hồi tuyến tính $O(n)$ và nhân ma trận nhanh $O(\log n)$. Thực chất, nó cũng có thể được giải quyết bằng phương pháp mở rộng trường, độ phức tạp thời gian cũng là $O(\log n)$. Dãy số Fibonacci có công thức tổng quát:

$$
f(n) = \frac{1}{\sqrt{5}}\left(\left(\frac{1+\sqrt{5}}{2}\right)^n-\left(\frac{1-\sqrt{5}}{2}\right)^n\right).
$$

Bây giờ cần tính giá trị của $f(n)$ theo modulo nguyên tố $p\neq 5$[^fib-p5]. Chuyển bài toán này thành tính toán trên trường hữu hạn $\mathbf F_p$, việc đầu tiên cần giải quyết chính là ý nghĩa của $\sqrt 5$ trong $\mathbf F_p$. Từ góc độ đại số, nó chính là căn bậc hai của phần tử $5$. Do đó, nếu trong $\mathbf F_p$ tồn tại căn bậc hai của $5$, tức là khi $5$ là thặng dư bậc hai modulo $p$, có thể tính trực tiếp thặng dư bậc hai của nó rồi thay vào tính; ngược lại, cần thực hiện tính toán trên trường mở rộng $\mathbf F_p(\sqrt 5)\cong\mathbf F_p[x]/(x^2-5)$.

Đương nhiên, khi tính toán trong trường mở rộng, không nhất thiết phải thêm $\sqrt 5$. Chẳng hạn, đối với dãy số Fibonacci, cũng có thể đặt $\phi$ là nghiệm của đa thức $x^2-x-1$, khi đó $f(n)$ có thể viết thành

$$
f(n)=\frac{\phi^n-(-\phi)^{-n}}{2\phi-1}=\frac{\phi^n-(1-\phi)^n}{2\phi-1}.
$$

Nếu $5$ không phải là thặng dư bậc hai modulo $p$, đa thức $x^2-x-1$ là bất khả quy. Lúc này, có thể thực hiện tính toán trên trường mở rộng $\mathbf F_p(\phi)\cong\mathbf F_p[x]/(x^2-x-1)$, sẽ thu được kết quả nhất quán với phần trên.

Phương pháp tính dãy số Fibonacci đương nhiên có thể mở rộng sang các trường hợp khác. Tuy nhiên, có một điểm cần chú ý: tính bất khả quy của đa thức trên trường hữu hạn và trên trường số hữu tỷ không giống nhau. Ví dụ như $x^4-10x^2+1$, nó bất khả quy trên $\mathbf Q$, trường tách tương ứng là $\mathbf Q(\sqrt 2+\sqrt 3)=\mathbf Q(\sqrt 2,\sqrt 3)$; nhưng trong $\mathbf F_p$, nếu cả $2$ và $3$ đều không phải là thặng dư bậc hai modulo $p$, thì nó là tích của hai đa thức bất khả quy, tức là ngay trong trường mở rộng $\mathbf F_p(\sqrt 2)$ đã tồn tại căn bậc hai $\sqrt{3}$ mà không cần phải mở rộng thêm nữa.

### Mở rộng sang «mở rộng» trên vành

Như đã chỉ ra ở phần trước, mở rộng trường có nhiều hạn chế. Đối với việc tính dãy số Fibonacci, nếu chỉ dùng phương pháp trường mở rộng thì chỉ giải được trường hợp modulo $p$ là số nguyên tố và $5$ không phải là thặng dư bậc hai của $p$. Tuy nhiên cần chú ý rằng, lập luận trong phần [Mở rộng đại số](#mở-rộng-đại-số) chỉ ra rằng, nếu không yêu cầu thực hiện phép chia trong cấu trúc sau khi mở rộng, thì có thể thực hiện mở rộng đối với vành[^ring-extension]. Phần này lấy việc tính dãy số Fibonacci theo modulo $m$ bất kỳ làm ví dụ để thảo luận ngắn gọn về phương pháp này. Các tình huống phổ biến khác không liên quan đến quá nhiều phép chia, bao gồm tính định thức, biến đổi Fourier nhanh, v.v., khi cần thiết đều có thể thử áp dụng phương pháp này.

Giả sử $m$ là số nguyên dương bất kỳ, $f(n)$ là số hạng thứ $n$ của dãy số Fibonacci. Bài toán là cần tính giá trị của $f(n)\bmod m$. Về nguyên tắc, cần thực hiện tính toán trên $\mathbf Z/m\mathbf Z$. Tuy nhiên, như đã chỉ ra ở phần trên, dưới các modulo khác nhau, tính khả quy và việc có nghiệm bội hay không của đa thức $x^2-x-1$ không giống nhau, nên công thức tổng quát của dãy Fibonacci có thể khác nhau rất xa. Hơn nữa, nếu bản thân $\mathbf Z/m\mathbf Z$ không phải là trường, thì các phần tử sau khi mở rộng cũng thường không có nghịch đảo hợp lệ (chẳng hạn khi modulo $5$, mẫu số $\sqrt 5$ bằng không luôn). Mặc dù có nhiều vấn đề như vậy, nhưng thực chất dưới điều kiện các hệ số lấy modulo $m$, chỉ cần tính số hạng tự do của phần dư

$$
(1-x)^n-x^n\mod{x^2-x-1}
$$

là được. Đối chiếu với công thức tổng quát ở trên, tính hợp lý của cách làm này là hiển nhiên: điều này dường như chính là tính giá trị của

$$
f(n)=\frac{(1-\phi)^n-\phi^n}{1-2\phi}
$$

trong «mở rộng» $(\mathbf Z/m\mathbf Z)[x]/(x^2-x-1)$, với $\phi$ là nghiệm của $x^2-x-1$.

Mặc dù không quá hiển nhiên, nhưng cách làm này cũng hợp lệ. Chú ý rằng, trong mở rộng $\mathbf Q(\phi)\cong\mathbf Q[x]/(x^2-x-1)$ của trường số hữu tỷ, công thức tổng quát đúng. Điều này chứng tỏ, trong $\mathbf Q[x]$,

$$
(1-x)^n-x^n \equiv f(n)(1-2x) \pmod{x^2-x-1}
$$

là đúng. Điều này chỉ liên quan đến đa thức hệ số nguyên, do đó cũng đúng trong $\mathbf Z[x]$. Viết dưới dạng phép chia có dư, lấy modulo $m$ các hệ số ở cả hai vế đẳng thức, ta thu được đồng nhất thức trên $(\mathbf Z/m\mathbf Z)[x]$. Kết luận này đúng với mọi $m$.

Trong trường hợp tổng quát, nếu một biểu thức nào đó có thể tính được trên mở rộng của trường số hữu tỷ $\mathbf Q$, thì chắc chắn có thể khử mẫu số để thu được kết luận trên $\mathbf Z[x]$, sau đó lấy modulo $m$ để thu được kết luận trên $(\mathbf Z/m\mathbf Z)[x]$. Chìa khóa để hướng tiếp cận này hoạt động được nằm ở chỗ bước khử mẫu số không được gây ra hậu quả «không thể cứu vãn». Chẳng hạn, đối với việc tính dãy số Fibonacci, nếu không dùng hệ số của số hạng tự do mà dùng hệ số của số hạng bậc nhất, thì vì hệ số có nhân tử $2$, nên $2$ trong trường hợp modulo $m$ là số chẵn sẽ không có phần tử nghịch đảo, không có cách nào khôi phục giá trị của $f(n)$; lại ví dụ, vẫn là tính dãy số Fibonacci, nếu sử dụng công thức tổng quát có chứa số hạng $(-\phi)^{-n}$, thì bước khử mẫu số sẽ đưa vào các nhân tử khó xử lý, từ đó không thể rút ra kết luận từ kết quả sau khi lấy dư. Do đó, lựa chọn quá trình tính toán phù hợp là chìa khóa để áp dụng kỹ thuật này.

### Thuật toán Cipolla

Đây là ví dụ điển hình của việc sử dụng trường mở rộng của trường hữu hạn để tính toán. Đối với thặng dư bậc hai $a$ modulo $p\neq 2$, cần tìm căn bậc hai của nó, tức là $x$ sao cho $x^2\equiv a\pmod p$. Mặc dù đây là bài toán trên $\mathbf F_p$, nhưng [Thuật toán Cipolla](../number-theory/quad-residue.md#thuật-toán-cipolla) thực hiện tính toán trên trường hữu hạn $\mathbf F_{p^2}$. Phần này giải thích thuật toán này bằng ngôn ngữ lý thuyết trường. Chứng minh bằng số học sơ cấp có thể tham khảo liên kết đã cho.

Cụ thể, thuật toán Cipolla trước tiên chọn $r$ sao cho $r^2-a$ là bất thặng dư bậc hai modulo $p$, điều này có nghĩa là $x^2-(r^2-a)$ là đa thức bất khả quy. Do đó, đặt $u=r^2-a$, có thể xét trường mở rộng $\mathbf F_p(\sqrt u)$. Vì tự đồng cấu Frobenius chỉ có thể ánh xạ phần tử tới phần tử liên hợp của nó, mà phần tử liên hợp như vậy trong mở rộng bậc hai là duy nhất, tức có $(r-\sqrt u)^p=r+\sqrt u$. Do đó, $(r-\sqrt u)^{p+1}=(r+\sqrt u)(r-\sqrt u)=r^2-u=a$. Vì vậy, để xác định căn bậc hai, chỉ cần tính $(r-\sqrt u)^{(p+1)/2}$ là xong. Giá trị này tất yếu nằm trong $\mathbf F_p$, vì trường tách của $x^2-a$ chính là bản thân $\mathbf F_p$.

## Bài tập

Cuối cùng, liệt kê một số bài toán áp dụng trực tiếp nội dung của bài viết này để giúp hiểu sâu hơn. Tuy nhiên cần lưu ý rằng nhiều nội dung không phải là trọng tâm thi đấu thường gặp trong lập trình thi đấu.

-   Đa thức chia đường tròn:
    -   [Luogu P1520 因式分解](https://www.luogu.com.cn/problem/P1520)
    -   [Gym102114C Call It What You Want](https://codeforces.com/gym/102114/problem/C)
-   Trường hữu hạn:
    -   [Luogu P3923 大学数学题](https://www.luogu.com.cn/problem/P3923)
    -   [\[COTS 2021\] 菜 Jelo](https://www.luogu.com.cn/problem/P11192)
    -   [CF1310F. Bad Cryptography](https://codeforces.com/problemset/problem/1310/F)
    -   [LOJ 178. 多项式求根](https://loj.ac/p/178)
-   Mở rộng trường:
    -   [\[Oleksandr Kulkov Contest 2\] Problem A. Square Root Partitioning](https://codeforces.com/gym/102354/problem/A)
    -   [CF1103E. Radix Sum](https://codeforces.com/problemset/problem/1103/E)

## Tài liệu tham khảo và chú thích

-   Dummit, D.S. and Foote, R.M. (2004) Abstract Algebra. 3rd Edition, John Wiley & Sons, Inc.
-   [Milne, J.S. Fields and Galois Theory.](https://www.jmilne.org/math/CourseNotes/FT.pdf)
-   [Factorization of polynomials - Wikipedia](https://en.wikipedia.org/wiki/Factorization_of_polynomials)
-   [Factorization of polynomials over finite fields - Wikipedia](https://en.wikipedia.org/wiki/Factorization_of_polynomials_over_finite_fields)
-   [Cyclotomic Polynomial - Wikipedia](https://en.wikipedia.org/wiki/Cyclotomic_polynomial)
-   [Brett Porter's Notes on Cyclotomic Polynomials](https://www.whitman.edu/documents/academics/majors/mathematics/2015/Final%20Project%20-%20Porter%2C%20Brett.pdf)
-   [Jordan Bell's Notes on Cyclotomic Polynomials](https://jordanbell.info/LaTeX/mathematics/cyclotomic/cyclotomic.pdf)
-   [Michel Waldschmidt. An introduction to the theory of finite fields](https://webusers.imj-prg.fr/~michel.waldschmidt/articles/pdf/FiniteFields.pdf)
-   [Finite Field Arithmetic - Wikipedia](https://en.wikipedia.org/wiki/Finite_field_arithmetic)

[^subfield-one]: Điều này là do phần tử đơn vị $1_E$ của trường $E$ tất yếu thỏa mãn quan hệ $x^2-x=0$ trên $F$, mà phương trình này trong trường $F$ chỉ có hai nghiệm là $0_F$ và $1_F$; vì định nghĩa của trường yêu cầu $1_E\neq 0_E$, nên tất yếu phải có $1_E=1_F$ và $0_E=0_F$.

[^initial-object-ring]: Nói bằng ngôn ngữ lý thuyết phạm trù, $\mathbf Z$ là [vật khởi đầu](https://en.wikipedia.org/wiki/Initial_and_terminal_objects) của phạm trù vành có đơn vị.

[^polynomial-universal]: Nói một cách chặt chẽ, ở đây chỉ [tính chất phổ dụng](https://en.wikipedia.org/wiki/Polynomial_ring#Polynomial_evaluation) (universal property) của vành đa thức $R[x]$.

[^multi-poly-ring]: Vành đa thức ở đây có vô hạn bất định. Để định nghĩa một vành đa thức như vậy, trước tiên cần định nghĩa đơn thức. Giả sử tập hợp các bất định là $X$, khi đó đơn thức trên nó là toàn bộ các hàm $\alpha:X\rightarrow\mathbf N$ chỉ nhận giá trị khác không tại hữu hạn bất định, có thể ký hiệu là $x_{i_1}^{\alpha(i_1)}\cdots x_{i_k}^{\alpha(i_k)}$, trong đó $i_1,\cdots,i_k$ là chỉ số của tất cả các bất định mà $\alpha$ nhận giá trị khác không. Đa thức là tổ hợp tuyến tính của hữu hạn các đơn thức. Chúng trở thành vành dưới phép cộng và phép nhân được định nghĩa tương ứng. Đối với trường hợp hữu hạn bất định, có thể chứng minh định nghĩa này cho kết quả nhất quán với định nghĩa đệ quy trong phần [Vành đa thức nhiều biến](./ring-theory.md#vành-đa-thức-nhiều-biến).

[^fundamental-algebra]: Mặc dù tên gọi là Định lý cơ bản của Đại số, kết luận này không phải là thuần túy đại số, điều này là do việc xây dựng trường số thực cần thông qua cấu trúc tôpô.

[^ddf]: Cách nói như vậy có phần thiếu chặt chẽ, vì còn thu được cả các nhân tử bất khả quy có bậc $d\mid n$. Tuy nhiên, do khi cài đặt thuật toán thường sẽ bắt đầu tách từ các nhân tử có bậc nhỏ hơn, nên khi tách các nhân tử đa thức bất khả quy bậc $n$, các nhân tử bậc nhỏ hơn hẳn đã được tách xong hết rồi, vì vậy cách nói này cũng có thể chấp nhận được.

[^prim-poly]: Đừng nhầm lẫn tên gọi ở đây với đa thức nguyên thủy trong lý thuyết đa thức (tức đa thức có ước chung lớn nhất của mọi hệ số bằng một).

[^list-prim-poly]: Chẳng hạn, phần phụ lục của [Hansen, T., & Mullen, G. L. (1992). Primitive polynomials over finite fields. Mathematics of computation, 59(200), 639-643](https://www.ams.org/journals/mcom/1992-59-200/S0025-5718-1992-1134730-7/S0025-5718-1992-1134730-7.pdf) có cung cấp danh sách như vậy.

[^fib-p5]: Khi $p=5$, phương trình đặc trưng $x^2-x-1=0$ của dãy số Fibonacci có nghiệm kép $x=3$, do đó trong $\mathbf F_5$, công thức tổng quát của dãy số Fibonacci là $f(n)=n3^{n-1}$.

[^ring-extension]: Cái gọi là mở rộng trên vành thường có hai nghĩa: một là [mở rộng của khái niệm mở rộng nhóm](https://en.wikipedia.org/wiki/Algebra_extension), một là [mở rộng của khái niệm mở rộng trường](https://en.wikipedia.org/wiki/Subring#Ring_extensions). Bài viết này chỉ nghĩa thứ hai. Cụ thể hơn, các mở rộng được đề cập trong phần này đều là [mở rộng nguyên](https://en.wikipedia.org/wiki/Integral_element#Integral_extensions) trên vành giao hoán có đơn vị, đó là sự tổng quát hóa khái niệm mở rộng đại số trên trường sang vành giao hoán có đơn vị.
