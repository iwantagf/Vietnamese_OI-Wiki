## Giới thiệu

Bài viết này giới thiệu phương pháp sử dụng WQS Binary Search để tối ưu hóa các bài toán Quy hoạch động (DP). Trong các tài liệu khác nhau, phương pháp này còn thường được gọi là tìm kiếm nhị phân có trọng số (带权二分), DP tối ưu lồi (凸优化 DP), DP đơn điệu lồi hoàn toàn (凸完全单调性 DP), phương pháp nhân tử Lagrange, v.v., và ở nước ngoài thường được gọi là Aliens Trick. Phương pháp này được tổng kết lần đầu tiên bởi Vương Khâm Thạch (王钦石) trong bài viết *«Phân tích sơ bộ một lớp phương pháp tìm kiếm nhị phân»* (《浅析一类二分方法》).

WQS Binary Search thường được dùng để giải quyết một lớp các bài toán tối ưu hóa như sau: chúng có ràng buộc về số lượng khiến việc giải trực tiếp có chi phí cao; nhưng một khi loại bỏ ràng buộc này, bản thân bài toán lại trở nên dễ dàng hơn nhiều.

Ví dụ, giả sử bài toán cần giải là chọn $m$ vật phẩm từ $n$ vật phẩm, và tối ưu hóa một hàm mục tiêu khá phức tạp nào đó. Nếu đặt $f(i,j)$ là giá trị tối ưu của hàm mục tiêu khi chọn $j$ vật phẩm từ $i$ vật phẩm đầu tiên, thì đáp án của bài toán gốc là $f(n,m)$. Trong loại bài toán này, công thức chuyển trạng thái thường có dạng hai chiều. Việc cài đặt trực tiếp công thức chuyển trạng thái này có độ phức tạp thời gian là $O(nm)$, khó có thể chấp nhận được.

Giả sử thêm rằng bài toán tối ưu hóa khi không có ràng buộc về số lượng rất dễ giải quyết. Tuy nhiên, số lượng vật phẩm tối ưu được chọn chưa chắc đã thỏa mãn ràng buộc số lượng của bài toán gốc. Giả sử số vật phẩm được chọn quá nhiều. Khi đó, ta có thể cân nhắc việc gắn thêm một mức phạt có kích thước cố định $k$ cho mỗi vật phẩm được chọn (chính là «trọng số» trong «tìm kiếm nhị phân có trọng số»), rồi vẫn giải bài toán tối ưu hóa không có ràng buộc số lượng. Tùy thuộc vào giá trị của $k$, số lượng vật phẩm tối ưu được chọn cũng sẽ khác nhau; hơn nữa, khi $k$ thay đổi, số lượng tối ưu được chọn cũng thay đổi đơn điệu. Do đó, ta có thể thông qua tìm kiếm nhị phân để tìm ra $k$ sao cho số lượng tối ưu được chọn đúng bằng $m$. Giả sử giá trị tối ưu của hàm mục tiêu lúc này là $f_k(n)$, khi đó chỉ cần loại bỏ tổn thất giá trị do mức phạt gắn thêm gây ra là có thể thu được đáp án của bài toán gốc $f(n,m)=f_k(n)-km$. Giả sử độ phức tạp cho một lần giải bài toán có gắn mức phạt là $O(T(n))$, thì độ phức tạp tổng thể của thuật toán được giảm xuống còn $O(T(n)\log L)$, trong đó $O(\log L)$ là số lần cần thiết để tìm kiếm nhị phân $k$.

Đây chính là ý tưởng cơ bản của WQS Binary Search. Tuy nhiên, điều kiện tiên quyết để ý tưởng này hoạt động là $f(n,m)$ phải là hàm lồi theo $m$. Nếu không, có thể sẽ không tồn tại mức phạt cộng thêm $k$ nào làm cho số lượng tối ưu được chọn đúng bằng $m$. Đây cũng là lý do phương pháp tối ưu DP này thường được gọi là «DP tối ưu lồi» hoặc «DP đơn điệu lồi hoàn toàn».

## Phương pháp truyền thống

Cho tập khác rỗng $X$ là không gian quyết định (hữu hạn), $f:X\rightarrow\mathbf R$ là hàm mục tiêu, và có một hàm khác $g:X\rightarrow\mathbf R^d$ dùng để áp đặt ràng buộc. Bài toán cần giải có thể được xem là tính giá trị của hàm giá trị $v(y)$ của bài toán tối ưu hóa sau tại một điểm nào đó:

$$
\begin{aligned}
v(y)=\min_{x\in X}\;&f(x)\\
\text{subject to }&g(x)=y.
\end{aligned}
$$

Ví dụ, đối với bài toán giới hạn số lượng đã đề cập ở trên, $X$ có thể hiểu là họ các tập con của tập hợp tất cả các vật phẩm, $x\in X$ là một tập con cụ thể, $f(x)$ là hàm giá trị của tập con đó, và $g(x)$ là số lượng phần tử trong tập con $x$. Tất nhiên, $g(x)$ không chỉ giới hạn ở ràng buộc số lượng; phần sau sẽ cung cấp các ví dụ về điều kiện ràng buộc tổng quát hơn.

???+ info "Quy ước"
    Để thuận tiện cho việc trình bày, bài viết này chỉ thảo luận bài toán cực tiểu hóa hàm mục tiêu. Bài toán cực đại hóa hàm mục tiêu cũng tương tự, chỉ cần thay thế hàm lồi (lồi dưới) trong bài viết này bằng hàm lõm (hoặc gọi là lồi trên) tương ứng. Hoặc, có thể thêm dấu trừ để chuyển bài toán cực đại hóa hàm mục tiêu thành bài toán cực tiểu hóa số đối của nó.

### Trực quan hình học

Vì đa số các bài toán gặp phải trong lập trình thi đấu đều là bài toán tối ưu hóa tổ hợp, không gian quyết định $X$ thường không có cấu trúc tốt, nên ta có thể chuyển sang khảo sát tập hợp

$$
\mathcal D = \{(g(x),f(x))\in\mathbf R^d\times\mathbf R:x\in X\}.
$$

Phương pháp truyền thống chủ yếu giải quyết được trường hợp $d=1$, tức là trường hợp chỉ có một ràng buộc. Hình dưới đây cung cấp một minh họa khả dĩ cho tập điểm $\mathcal D$ lúc này.

![](../images/wqs-binary-search/wqs-f-g-space.svg)

Các điểm đỏ và điểm xanh trong hình là tập hợp $\mathcal D$ thu được khi chiếu tất cả các lựa chọn khả dĩ trong $X$ lên mặt phẳng $(g(x),f(x))$. Khi đó, cái mà bài toán gốc yêu cầu chính là giá trị nhỏ nhất $v(y)$ của tung độ trong số các điểm có hoành độ bằng $y$. Khi $y$ thay đổi, tất cả các điểm $(y,v(y))$ như vậy tạo thành tập hợp các điểm đỏ trong hình.

Để tìm tung độ của điểm $(y,v(y))$, ta có thể xét việc dùng một đường thẳng có hệ số góc $\lambda\in\mathbf R$ để tiếp xúc với tập hợp $\mathcal D$. Như minh họa trên hình, khi chọn hệ số góc của đường thẳng một cách thích hợp, đường thẳng đi qua điểm $(y,v(y))$ sẽ là đường thẳng có tung độ gốc $f(x)-\lambda g(x)$ nhỏ nhất trong tất cả các đường thẳng có hệ số góc $\lambda$ đi qua ít nhất một điểm trong tập $\mathcal D$. Ký hiệu giá trị nhỏ nhất này là

$$
h(\lambda) = \min_{x\in X}f(x)-\lambda g(x).
$$

Khi đó, vì $(y,v(y))$ cũng nằm trên đường thẳng đó, ta có thể thu được nghiệm của bài toán gốc:

$$
v(y) = h(\lambda) + \lambda y.
$$

Giả sử với mọi $\lambda$ trong phạm vi hợp lý, hàm $h(\lambda)$ nêu trên đều dễ tính. Điều này thường đúng trong lập trình thi đấu, vì nó đã loại bỏ điều kiện ràng buộc trong bài toán gốc. Vậy hai vấn đề quan trọng nhất hiện tại là:

1.  Liệu có tồn tại hệ số góc $\lambda$ của đường thẳng sao cho tung độ gốc nhỏ nhất của nó đạt được đúng tại điểm $(y,v(y))$ hay không, và
2.  Nếu tồn tại, làm thế nào để tìm được hệ số góc $\lambda$ như vậy.

Vấn đề thứ nhất tương đối dễ giải quyết. Bởi vì khi hệ số góc $\lambda$ thay đổi, tập hợp được cắt ra bởi tất cả các đường thẳng này (tức là giao của các nửa mặt phẳng trên tương ứng của chúng) chắc chắn là một tập lồi. Do đó, các đường thẳng này có thể đi qua một điểm nào đó khi và chỉ khi điểm đó nằm trên bao lồi dưới của tập lồi này. Điều này tương đương với việc nói rằng hàm $v(y)$ là một [hàm lồi](./slope-trick.md#hàm-lồi-trên-tập-điểm-rời-rạc).

Vấn đề thứ hai tinh tế hơn. Vì đã biết hoành độ của điểm cần tìm là $y$, nên một ý tưởng tự nhiên là khi tính $h(\lambda)$, ta tiện thể tính luôn giá trị của hàm ràng buộc $g(x)$ tại nghiệm tối ưu hiện tại $x_\lambda$. Ví dụ, trong bài toán đã nêu ở phần trước, khi giải bài toán có mức phạt, ta có thể ghi lại số lượng vật phẩm được chọn khi hàm mục tiêu có mức phạt đạt giá trị tối ưu. Sau đó, so sánh $g(x_\lambda)$ với $y$ mong muốn, và điều chỉnh giá trị của $\lambda$ cho lần tính tiếp theo một cách tương ứng. Đây chính là phương pháp WQS Binary Search truyền thống.

Tóm lại, quy trình cơ bản của WQS Binary Search truyền thống như sau:

1.  Ban đầu, chọn một khoảng hợp lý cho $\lambda$;
2.  Chọn một giá trị $\lambda$ trong khoảng hiện tại;
3.  Giải bài toán có mức phạt $h(\lambda)=\min_{x\in X}f(x)-\lambda g(x)$, và ghi lại giá trị $g(x_\lambda)$ của $g(x)$ tại nghiệm tối ưu $x_\lambda$ của nó;
4.  Nếu $g(x_\lambda)=y$, ta thu được giá trị tối ưu của bài toán gốc là $v(y)=h(\lambda)+\lambda y$, kết thúc thuật toán ngay lập tức;
5.  Ngược lại, dựa vào quan hệ lớn nhỏ giữa $g(x_\lambda)$ và $y$, điều chỉnh khoảng của $\lambda$, rồi quay lại bước 2.

Quy trình cơ bản này đã đủ để giải quyết một số bài toán, nhưng vẫn chưa hoàn thiện. Tiếp theo, bài viết này sẽ thảo luận về các cải tiến đối với quy trình cơ bản này.

### Xử lý trường hợp thẳng hàng

Khi áp dụng quy trình cơ bản, vấn đề đầu tiên gặp phải là không thể xử lý đúng trường hợp các điểm thẳng hàng.

Nếu trên bao lồi dưới của tập điểm $\mathcal D$ có từ ba điểm đỏ trở lên thẳng hàng, thì trong quy trình cơ bản nêu trên, có thể không phán đoán đúng được quan hệ lớn nhỏ giữa $g(x_\lambda)$ và $y$. Ví dụ, giả sử hoành độ của ba điểm đỏ thẳng hàng lần lượt là $y_1,y_2,y_3$, và hệ số góc của đường thẳng đi qua chúng là $\lambda^*$. Khi đó, để giải đúng $v(y_2)$, bắt buộc phải đảm bảo rằng khi thuật toán kết thúc, bài toán được tính cuối cùng là $h(\lambda^*)$, vì $\lambda^*$ là hệ số góc duy nhất mà khi cực tiểu hóa tung độ gốc có thể đi qua điểm $(y_2,v(y_2))$. Tuy nhiên, trong quá trình giải $h(\lambda^*)$, giá trị $g(x_{\lambda^*})$ được ghi lại có thể là bất kỳ giá trị nào trong $y_1,y_2,y_3$. Nếu giá trị $g(x_{\lambda^*})$ ghi được không bằng $y_2$, thuật toán sẽ tiếp tục chạy một cách sai lầm, điều chỉnh khoảng của $\lambda$ theo hướng đi chệch khỏi $y_2$, và cuối cùng sẽ thu được kết quả sai.

Để giải quyết trường hợp thẳng hàng, một cách xử lý là khi ghi lại $g(x_\lambda)$ tương ứng với nghiệm tối ưu $x_\lambda$, luôn làm cho nó lớn nhất có thể (hoặc nhỏ nhất có thể). Đồng thời, đổi điều kiện dừng trong tìm kiếm nhị phân từ việc tìm $\lambda$ thỏa mãn đúng $g(x_\lambda)=y$ thành tìm $\lambda$ nhỏ nhất (hoặc lớn nhất) thỏa mãn $g(x_\lambda)\ge y$ (hoặc $g(x_\lambda)\le y$). Trong ví dụ ở đoạn trước, điều này tương đương với việc khi tính bài toán $h(\lambda^*)$, giá trị $g(x_{\lambda^*})$ xuất ra là $y_3$. Điều này đảm bảo rằng khi thuật toán kết thúc, bài toán được tính cuối cùng chính là $h(\lambda^*)$. Khi cài đặt phương pháp này, cần chú ý rằng kết quả cuối cùng xuất ra không phải là $h(\lambda)+\lambda g(x_{\lambda})$ mà là $h(\lambda)+\lambda y$, vì giá trị $g(x_\lambda)$ ghi lại chưa chắc đã bằng ràng buộc thực tế $y$.

Một cách xử lý khác là tìm kiếm nhị phân trên số thực. Nếu các con số liên quan đến bài toán đều là số nguyên, hiển nhiên hệ số góc trong WQS Binary Search cũng là số nguyên. Việc đưa số thực vào tìm kiếm nhị phân là để đảm bảo rằng khi loại bỏ nhầm phương án đúng $\lambda^*$, ta vẫn có thể điều chỉnh lại thông qua phần thập phân, cuối cùng tiệm cận đến đáp án đúng $\lambda^*$. Ví dụ, trong trường hợp trên, nếu khi tính bài toán $h(\lambda^*)$, giá trị $g(x_{\lambda^*})$ ghi được là $y_1$, nhỏ hơn $y_2$ mong muốn, thì thuật toán sẽ chuyển sang xét khoảng $(\lambda^*,\lambda_r]$, trong đó $\lambda_r$ là đầu mút phải của khoảng chứa $\lambda$. Đối với trường hợp số nguyên, khoảng này thực chất phải viết là $[\lambda^*+1,\lambda_r]$, điều này loại bỏ hoàn toàn khả năng tiệm cận đến đáp án đúng $\lambda^*$ trong các bước tiếp theo. Tuy nhiên, khi tìm kiếm nhị phân trên số thực, khoảng được xét vẫn là $(\lambda^*,\lambda_r]$, và đối với mọi $\lambda$ trong khoảng này, $g(x_\lambda)$ ghi được khi giải $h(\lambda)$ luôn không nhỏ hơn $y_3$, do đó lớn hơn hẳn $y_2$. Vì vậy, khi thuật toán tiếp tục chạy, nửa khoảng bên phải sẽ liên tục bị loại bỏ, từ đó phạm vi của $\lambda$ thu được cuối cùng có thể đảm bảo nằm gần $\lambda^*$. Tất nhiên, vì đã biết hệ số góc cần tìm là một số nguyên, độ chính xác khi dừng tìm kiếm nhị phân số thực không cần quá cao, chỉ cần đảm bảo trong khoảng tìm kiếm nhị phân chỉ chứa duy nhất một số nguyên là được; số nguyên đó chính là $\lambda^*$ cần tìm.

Sau khi xử lý đúng trường hợp thẳng hàng, WQS Binary Search đã đủ để giải quyết phần lớn các bài toán WQS Binary Search gặp phải trong lập trình thi đấu. Tuy nhiên, phương pháp này vẫn còn một số hạn chế: nó không thể xử lý trường hợp khó ghi lại $g(x_\lambda)$, và cũng không thể xử lý trường hợp nhiều điểm đồng phẳng trong WQS Binary Search nhiều chiều. Bài viết này sẽ khảo sát sâu hơn các tính chất của bài toán tối ưu hóa $v(y)$ và đưa ra phương pháp xử lý tổng quát hơn.

## Phương pháp đối ngẫu

Mục này giới thiệu một cách cài đặt WQS Binary Search chỉ yêu cầu rằng với mọi $\lambda\in\mathbf R^d$, có thể tính hiệu quả giá trị của

$$
h(\lambda) = \min_{x\in X}f(x)-\lambda\cdot g(x)
$$

và giá trị tối ưu $v(y)$ của bài toán gốc là hàm lồi theo $y\in\mathbf R^d$[^high-d-convex]. Tóm gọn trong một câu, mục này sẽ chứng minh hàm giá trị $v(y)$ của bài toán gốc chính bằng giá trị tối ưu của bài toán đối ngẫu của nó:

$$
v^\star(y) = \sup_{\lambda\in\mathbf R^d} h(\lambda)+\lambda\cdot y,
$$

trong khi hàm mục tiêu của bài toán đối ngẫu là hàm lõm theo $\lambda\in\mathbf R^d$, do đó là hàm đơn cực (unimodal function), có thể giải hiệu quả bằng [tìm kiếm tam phân](../../basic/binary.md#tìm-kiếm-tam-phân) hoặc [phương pháp chia tỷ lệ vàng](../../basic/binary.md#tối-ưu-phương-pháp-tỷ-lệ-vàng), với độ phức tạp vẫn là $O(T(n)\log^d L)$. Điều này giải quyết hoàn toàn các vấn đề có thể phát sinh khi ghi lại giá trị $g(x_\lambda)$ trong phương pháp WQS Binary Search truyền thống, đồng thời cho phép áp dụng tư tưởng WQS Binary Search vào không gian nhiều chiều.

Ngoài ra, mục này cũng chỉ ra rằng phạm vi của $g(x_\lambda)$ có thể tìm được thông qua $h(\lambda)$ mà không cần ghi lại thêm trong quá trình giải $h(\lambda)$. Ví dụ, đối với trường hợp $d=1$ và bài toán chỉ liên quan đến số nguyên, có thể chứng minh miền giá trị của $g(x_\lambda)$ chính xác là

$$
[h(\lambda-1)-h(\lambda),h(\lambda)-h(\lambda+1)].
$$

Điều này thực chất cũng cung cấp thêm một cách giải quyết vấn đề thẳng hàng cho những bài toán bắt buộc phải áp dụng quy trình tìm kiếm nhị phân đã nêu ở phần trước.

Tiếp theo, mục này sẽ dùng lý thuyết giải tích lồi để chứng minh các kết luận này đúng. Về ứng dụng cụ thể của các phương pháp này, có thể tham khảo mục [Bài tập ví dụ](#bài-tập-ví-dụ).

### Đối ngẫu Lagrange

Xét việc sử dụng [phương pháp nhân tử Lagrange](https://en.wikipedia.org/wiki/Lagrange_multiplier) để giải bài toán này. Đưa vào nhân tử Lagrange $\lambda\in\mathbf R^d$, khi đó hàm Lagrangian có thể viết là

$$
L(x,\lambda,y) = f(x) - \lambda\cdot g(x)+\lambda\cdot y.
$$

Vì chỉ cần $g(x)-y$ có một thành phần khác không, ta có thể cho thành phần tương ứng của $\lambda$ tiến tới vô cùng (dương hoặc âm), nên ta có

$$
\sup_{\lambda\in\mathbf R^d}L(x,\lambda,y)
= \begin{cases}
f(x),&g(x)=y,\\
+\infty,&\text{otherwise}.
\end{cases}
$$

Điều này cho thấy bài toán gốc có thể viết thành

$$
\begin{aligned}
v(y) &= \min_{x\in X}\sup_{\lambda\in\mathbf R^d}L(x,\lambda,y).
\end{aligned}
$$

Hoán đổi hai phép lấy cực trị, ta thu được [bài toán đối ngẫu](https://en.wikipedia.org/wiki/Duality_%28optimization%29) của nó:

$$
\begin{aligned}
v^\star(y)&=\sup_{\lambda\in\mathbf R^d}\min_{x\in X}L(x,\lambda,y)\\
&=\sup_{\lambda\in\mathbf R^d}h(\lambda)+\lambda\cdot y.
\end{aligned}
$$

Điều sắp được chứng minh ngay sau đây là với điều kiện $v(y)$ là hàm lồi theo $y$, tính đối ngẫu mạnh (strong duality) đúng, tức là $v^\star(y)=v(y)$.

### Liên hợp lồi

Để chứng minh tính đối ngẫu mạnh đúng, cần đưa vào khái niệm liên hợp lồi.

???+ abstract "Liên hợp lồi"
    Đối với hàm $f:\mathbf R^d\rightarrow\mathbf R\cup\{\pm\infty\}$, **liên hợp lồi** (convex conjugate) của nó, hay còn gọi là **biến đổi Legendre–Fenchel** (Legendre–Fenchel transformation), là hàm
    
    $$
    f^*(x^*) = \sup_{x\in\mathbf R^d}x^*\cdot x - f(x).
    $$

Xét từ góc độ biến $x^*$, $f^*(x^*)$ là cận trên đúng (supremum) của một họ các hàm tuyến tính, nên chắc chắn là hàm lồi trên $\mathbf R^d$.

???+ info "«Vector hệ số góc» và «tung độ gốc» của siêu phẳng"
    Phương trình của các siêu phẳng trong không gian vector $\mathbf R^{d+1}$ được thảo luận trong bài viết này đều có dạng
    
    $$
    y = k\cdot x + b.
    $$
    
    Nói cách khác, bài viết này sẽ không đề cập đến các siêu phẳng song song với trục $y$. Để thuận tiện diễn đạt, bài viết này gọi một cách không quá chặt chẽ $k$ là «vector hệ số góc» của siêu phẳng đó, và $b$ là «tung độ gốc» của siêu phẳng đó. Viết phương trình siêu phẳng này dưới dạng chuẩn tắc hơn, ta được
    
    $$
    k\cdot x - y = -b.
    $$
    
    Một vector pháp tuyến của nó là $(k,-1)$. Do đó, cái gọi là vector hệ số góc thực chất là $d$ thành phần đầu tiên của vector pháp tuyến thu được khi chuẩn hóa vector pháp tuyến của siêu phẳng sao cho thành phần cuối cùng của nó bằng $-1$.

Về mặt trực quan hình học, liên hợp lồi của hàm $f(x)$ mô tả rằng: đối với tất cả các siêu phẳng có vector hệ số góc là $x^*$ và giao với trên đồ thị (epigraph) của hàm $f(x)$

$$
\operatorname{epi}f = \{(x,y)\in\mathbf R^d\times\mathbf R:f(x)\le y\},
$$

giá trị nhỏ nhất của tung độ gốc $f(x)-x^*\cdot x$ chính là $-f^*(x^*)$. Nói cách khác, hàm $f(x)$ luôn nằm phía trên siêu phẳng $y = x^*\cdot x-f^*(x^*)$, và tiếp xúc với mặt phẳng đó tại điểm $(x_0,f(x_0))$; tất nhiên có thể tồn tại các tiếp điểm khác. Siêu phẳng như vậy được gọi là **siêu phẳng tựa** (supporting hyperplane) của $f(x)$ tại $x_0$. Tung độ gốc của một siêu phẳng tựa của hàm $f(x)$ được xác định duy nhất bởi vector hệ số góc của nó, và liên hợp lồi cung cấp ánh xạ từ vector hệ số góc đến tung độ gốc này.

Việc cực tiểu hóa $f(x)-\lambda\cdot g(x)$ trên tập $X$ tương đương với việc cực tiểu hóa $v(y)-\lambda\cdot y$ trên tập $\{(y,v(y))\}$:

$$
\begin{aligned}
\min_x f(x)-\lambda\cdot g(x) &= \min_{y\in g(X)}\left(\min_{x\in X:g(x)=y} f(x) - \lambda\cdot g(x)\right)\\
&= \min_{y\in g(X)}\left(\min_{x\in X:g(x)=y} f(x)\right) - \lambda\cdot y \\
&= \min_{y\in g(X)}v(y) - \lambda\cdot y.
\end{aligned}
$$

Do đó, ta có

$$
h(\lambda) = \min_{y\in g(X)}v(y) - \lambda\cdot y = -v^*(\lambda).
$$

Điều này cho thấy $h(\lambda)$ là hàm lõm theo $\lambda\in\mathbf R^d$. Hơn nữa, ta có

$$
v^\star(y) = \sup_{\lambda\in\mathbf R^d}\lambda\cdot y-v^*(\lambda) = v^{**}(y).
$$

Nói cách khác, hàm giá trị $v^{\star}(y)$ của bài toán đối ngẫu là liên hợp lồi hai lần của hàm giá trị $v(y)$ của bài toán gốc, còn gọi là **song liên hợp** (biconjugate).

Vì vậy, bài toán quy về: những hàm $v(y)$ nào thỏa mãn song liên hợp của nó bằng chính nó? Câu trả lời cho vấn đề này được cho bởi định lý sau:

???+ note "Định lý (Fenchel–Moreau)"
    Đối với hàm $f:\mathbf R^d\rightarrow\mathbf R\cup\{\pm\infty\}$, song liên hợp của nó bằng chính nó, tức là $f^{**}=f$, khi và chỉ khi một trong ba điều kiện sau thỏa mãn:
    
    1.  $f(x)$ là hàm lồi chính quy và [nửa liên tục dưới](https://en.wikipedia.org/wiki/Semi-continuity),
    2.  $f(x)\equiv+\infty$, hoặc
    3.  $f(x)\equiv-\infty$.

??? note "Chứng minh"
    Một hàm là chính quy (proper) khi và chỉ khi nó không bao giờ nhận giá trị $-\infty$, và không luôn nhận giá trị $+\infty$.
    
    Đối với trường hợp hàm không chính quy, có thể kiểm chứng rằng $f(x)\equiv+\infty$ và $f(x)\equiv-\infty$ là liên hợp của nhau. Ngoài ra, chỉ cần $f(x)$ nhận giá trị $-\infty$ tại bất kỳ điểm nào, chắc chắn sẽ có $f^*(x^*)\equiv+\infty$. Vì vậy, các hàm không chính quy thỏa mãn $f^{**}=f$ chỉ có hai trường hợp này. Thảo luận dưới đây chỉ giới hạn ở các hàm chính quy. Đối với hàm chính quy, điều kiện nửa liên tục dưới và lồi tương đương với việc trên đồ thị của nó là tập lồi đóng.
    
    Tính cần của điều kiện này là dễ thấy. Vì $f=f^{**}$ là liên hợp lồi của $f^*$, với tư cách là cận trên đúng của một họ các hàm tuyến tính, trên đồ thị của nó chắc chắn là giao của một họ các tập lồi đóng, nên chắc chắn là tập lồi đóng. Điều này chứng tỏ hàm chính quy thỏa mãn $f^{**}=f$ chắc chắn phải nửa liên tục dưới và lồi.
    
    Ngược lại, các điều kiện này cũng là đủ. Giống như chứng minh của các định lý đối ngẫu mạnh khác, phép chứng minh có thể chia làm hai bước.
    
    Bước thứ nhất, chứng minh đối ngẫu yếu đúng, tức là $f(x)\ge f^{**}(x)$. Theo định nghĩa liên hợp lồi, với mọi $x,x^*\in\mathbf R^d$, ta đều có
    
    $$
    f^*(x^*) \ge x^*\cdot x-f(x).
    $$
    
    Điều này cho thấy với mọi $x,x^*\in\mathbf R^d$, ta cũng có
    
    $$
    f(x) \ge x^*\cdot x-f^*(x^*).
    $$
    
    Lấy cận trên đúng theo $x^*$ ở vế phải của bất đẳng thức, ta được $f(x)\ge f^{**}(x)$.
    
    Bước thứ hai, sử dụng [Định lý tách siêu phẳng](https://en.wikipedia.org/wiki/Hyperplane_separation_theorem) để chứng minh $f(x)\le f^{**}(x)$. Giả sử điều này không đúng, tồn tại $x_0\in\mathbf R^d$ sao cho $f(x_0)>f^{**}(x_0)$. Vì trên đồ thị $\operatorname{epi}(f)$ của $f(x)$ là tập lồi đóng, hơn nữa tập một điểm $\{(x_0,f^{**}(x_0))\}$ là tập lồi compact, nên theo định lý tách siêu phẳng, tồn tại $(\lambda,t)\in\mathbf R^d\times\mathbf R$ và $\alpha\in\mathbf R$ sao cho với mọi $x\in\operatorname{dom} f:=\{x\in\mathbf R^d:f(x)<+\infty\}$ và mọi $y\ge f(x)$ đều có
    
    $$
    \lambda\cdot x-ty <\alpha <\lambda\cdot x_0 - tf^{**}(x_0).
    $$
    
    Vì $y$ có thể chọn lớn tùy ý, nên bắt buộc phải có $t\ge 0$. Điều này lại có thể chia thành hai trường hợp.
    
    Trước hết, xét trường hợp $t>0$. Lúc này, chia cả hai vế của bất đẳng thức cho $t$, và đặt $\lambda'=t^{-1}\lambda$ và $\alpha'=t^{-1}\alpha$, ta thu được
    
    $$
    \lambda'\cdot x-y < \alpha'< \lambda'\cdot x_0-f^{**}(x_0).
    $$
    
    Với mọi $x\in\operatorname{dom} f$, cho $y=f(x)$, đều thỏa mãn
    
    $$
    \alpha' > \lambda'\cdot x - f(x).
    $$
    
    Do đó, lấy cận trên đúng theo $x$ ở vế phải dấu bất đẳng thức, ta có
    
    $$
    \alpha' \ge \sup_{x\in\mathbf R^d}\lambda'\cdot x - f(x) = f^*(\lambda').
    $$
    
    Suy ra ta có
    
    $$
    f^{**}(x_0) < \lambda'\cdot x_0-f^*(\lambda') \le \sup_{x^*\in\mathbf R^d}x^*\cdot x_0-f^*(x^*) = f^{**}(x_0).
    $$
    
    Mâu thuẫn này chứng tỏ trường hợp $t>0$ không xảy ra.
    
    Cuối cùng, xét trường hợp $t=0$. Thực tế, điều sắp chỉ ra là ta có thể dùng nhiễu loạn nhỏ để đưa nó về trường hợp $t>0$. Lấy bất kỳ $\lambda_0\in\operatorname{dom}f^*$, theo định nghĩa liên hợp lồi, với mọi $x\in\operatorname{dom}f$ và $y\ge f(x)$ đều có
    
    $$
    \lambda_0\cdot x-y\le f^*(\lambda_0).
    $$
    
    Do đó, với mọi $\varepsilon>0$, ta đều có
    
    $$
    (\lambda+\varepsilon\lambda_0)\cdot x - \varepsilon y<\alpha+\varepsilon f^*(\lambda_0).
    $$
    
    Đồng thời, vì $\alpha<\lambda\cdot x_0$, nên với $\varepsilon>0$ đủ nhỏ, ta lại có
    
    $$
    \alpha+\varepsilon f^*(\lambda_0) < (\lambda+\varepsilon\lambda_0)\cdot x_0 - \varepsilon f^{**}(x_0).
    $$
    
    Do đó, nếu chọn $\lambda'=\lambda+\varepsilon\lambda_0$, $t'=\varepsilon$ và $\alpha'=\alpha+\varepsilon f^*(\lambda_0)$, thì ta có
    
    $$
    \lambda'\cdot x-t'y <\alpha' <\lambda'\cdot x_0 - t'f^{**}(x_0).
    $$
    
    Điều này lại quay về trường hợp trước đó, và vẫn dẫn đến mâu thuẫn.
    
    Mâu thuẫn này chứng tỏ không tồn tại điểm $x_0\in\mathbf R^d$ nào thỏa mãn $f(x_0)>f^{**}(x_0)$. Vậy luôn có $f(x_0)\le f^{**}(x_0)$.
    
    Kết hợp kết quả chứng minh của hai bước này, ta thu được $f^{**}(x)=f(x)$.

Do đó, tính đối ngẫu mạnh đúng khi và chỉ khi $v(y)$ là hàm lồi theo $y\in\mathbf R^d$[^other-conditions].

### Dưới gradient

Phần trước đã chứng minh rằng hàm giá trị $h(\lambda)$ của bài toán có mức phạt là số đối của liên hợp lồi của hàm giá trị $v(y)$ của bài toán gốc. Vì định nghĩa liên hợp lồi thực chất là một bài toán tối ưu hóa có tham số, nên nó cũng thỏa mãn kết luận tương tự [Định lý đường bao](https://en.wikipedia.org/wiki/Envelope_theorem). Tuy nhiên, do hàm lồi không khả vi ở mọi nơi, nên trước tiên cần mở rộng định nghĩa đạo hàm sang trường hợp hàm lồi. Điều này dẫn đến khái niệm dưới gradient.

???+ abstract "Dưới gradient"
    Đối với hàm lồi $f:\mathbf R^d\rightarrow\mathbf R\cup\{\pm\infty\}$ và $x_0\in\operatorname{dom}f$, nếu vector $x^*\in\mathbf R^d$ thỏa mãn với mọi $x\in\mathbf R^d$ đều có
    
    $$
    f(x) \ge f(x_0)+x^*\cdot(x-x_0),
    $$
    
    thì $x^*$ được gọi là một **dưới gradient** (subgradient) của $f(x)$ tại $x_0$. Tập hợp tất cả các dưới gradient của hàm $f(x)$ tại $x_0$ được gọi là **dưới vi phân** (subdifferential) của nó tại điểm đó, ký hiệu là $\partial f(x_0)$.

Về mặt trực quan hình học, dưới vi phân của hàm lồi $f(x)$ tại $x_0$ chính là tập hợp các vector hệ số góc của tất cả các siêu phẳng tựa của nó tại điểm đó. Đối với trường hợp một chiều, dưới vi phân là

$$
\partial f(x_0) = [\partial_-f(x_0),\partial_+f(x_0)],
$$

trong đó $\partial_-f(x_0)$ và $\partial_+f(x_0)$ lần lượt là đạo hàm trái và đạo hàm phải của hàm $f(x)$ tại $x_0$. Xa hơn nữa, đối với hàm $\tilde f(x)$ được mở rộng từ hàm lồi trên tập số nguyên $f:\mathbf Z\rightarrow\mathbf R\cup\{\pm\infty\}$, đạo hàm trái và phải của nó tại điểm nguyên $x=k$ chính là sai phân bậc nhất bên trái và bên phải:

$$
\partial\tilde f(k) = [f(k)-f(k-1),f(k+1)-f(k)]. 
$$

Hiển nhiên, hàm lồi $f(x)$ khả vi tại điểm $x_0$ khi và chỉ khi dưới vi phân $\partial f(x_0)$ của nó tại điểm đó là tập chỉ có một phần tử.

Vì liên hợp lồi cung cấp ánh xạ từ vector hệ số góc của siêu phẳng tựa đến tung độ gốc của nó, nên bằng cách sử dụng liên hợp lồi, ta có thể phán đoán một vector hệ số góc $x^*$ có phải là một dưới gradient của hàm lồi $f(x)$ tại điểm $x$ cho trước hay không.

???+ note "Định lý (Liên hợp lồi và Dưới gradient)"
    Đối với hàm lồi chính quy $f:\mathbf R^d\rightarrow\mathbf R\cup\{\pm\infty\}$ và mọi $x,x^*\in\mathbf R^d$, ta đều có
    
    $$
    x^*\in\partial f(x) \iff x^*\cdot x = f(x) + f^*(x^*).
    $$
    
    Hơn nữa, nếu $f$ còn nửa liên tục dưới, thì cả hai điều kiện này đều tương đương với $x\in\partial f^*(x^*)$.

??? note "Chứng minh"
    Theo định nghĩa dưới gradient, $x^*\in\partial f(x)$ khi và chỉ khi
    
    $$
    f(x') \ge f(x) + x^*\cdot(x'-x),~\forall x'\in\mathbf R^d.
    $$
    
    Điều này tương đương với
    
    $$
    x^*\cdot x - f(x) \ge x^*\cdot x'-f(x'),~\forall x'\in\mathbf R^d.
    $$
    
    Điều này lại tương đương với
    
    $$
    x^*\cdot x - f(x) \ge \sup_{x'\in\mathbf R^d}x^*\cdot x'-f(x') = f^*(x^*).
    $$
    
    Tuy nhiên, theo định nghĩa liên hợp lồi, luôn có
    
    $$
    x^*\cdot x - f(x) \le f^*(x^*).
    $$
    
    Do đó, dấu lớn hơn hoặc bằng ở biểu thức trước thực chất tương đương với dấu bằng, tức là tương đương với biểu thức sau:
    
    $$
    x^*\cdot x = f(x) + f^*(x^*).
    $$
    
    Điều này hoàn thành phần chứng minh thứ nhất.
    
    Đối với trường hợp $f$ là hàm lồi chính quy nửa liên tục dưới, theo định lý Fenchel–Moreau, ta có $f^{**}=f$. Do đó, hai điều kiện này tương đương với
    
    $$
    x^*\cdot x = f^*(x^*) + f^{**}(x).
    $$
    
    Áp dụng lại kết luận của phần thứ nhất, chúng cũng tương đương với $x\in\partial f^*(x^*)$.

Kết luận này chỉ ra rằng, nếu $f^{**}=f$, thì dưới vi phân $\partial f^{*}(x^*)$ của liên hợp lồi $f^*$ tại $x^*$ chính xác là tập hợp các thành phần $x$ của giao điểm giữa siêu phẳng tựa có vector hệ số góc $x^*$ với trên đồ thị $\operatorname{epi}f$.

???+ note "Hệ quả"
    Đối với hàm lồi chính quy nửa liên tục dưới $f:\mathbf R^d\rightarrow\mathbf R\cup\{\pm\infty\}$ và mọi $x,x^*\in\mathbf R^d$, ta đều có
    
    $$
    \begin{aligned}
    \partial f(x) &= \arg\max_{y^*\in\mathbf R^d} x\cdot y^* - f^*(y^*),\\
    \partial f^*(x^*) &= \arg\max_{y\in\mathbf R^d} x^*\cdot y - f(y).
    \end{aligned}
    $$

??? note "Chứng minh"
    Dưới đây, ta chứng minh đẳng thức thứ hai. Chứng minh đẳng thức thứ nhất hoàn toàn tương tự.
    
    Theo định nghĩa liên hợp lồi, ta có
    
    $$
    f^*(x^*) = \sup_{y\in\mathbf R^d} x^*\cdot y - f(y),
    $$
    
    vì vậy,
    
    $$
    x \in \arg\max_{y\in\mathbf R^d} x^*\cdot y - f(y)
    $$
    
    khi và chỉ khi $f^*(x^*) = x^*\cdot x - f(x)$, mà đẳng thức này đúng lại khi và chỉ khi $x\in\partial f^*(x^*)$. Điều này chứng tỏ hai tập hợp là bằng nhau.

Áp dụng vào bối cảnh của bài viết này, kết luận này chỉ ra rằng khi giải bài toán

$$
h(\lambda) = \min_{x\in X}f(x)-\lambda\cdot g(x) = \min_{y\in g(X)}v(y) - \lambda\cdot y,
$$

giá trị của hàm ràng buộc $g(x)$ trên tập các quyết định tối ưu chính xác là $\partial(-h(\lambda))$. Đối với trường hợp $d=1$ và bài toán chỉ liên quan đến số nguyên, tập hợp này chính là đoạn

$$
[h(\lambda-1)-h(\lambda),h(\lambda)-h(\lambda+1)].
$$

Với các số nguyên $\lambda$ liên tiếp, các đoạn này nối tiếp nhau đầu cuối, do đó nếu dùng cho tìm kiếm nhị phân, chỉ cần tính một đầu mút là đủ.

## Chứng minh tính lồi

Điều kiện tiên quyết để áp dụng WQS Binary Search là tính lồi của hàm giá trị. Trong lập trình thi đấu, ta có thể phỏng đoán tính lồi bằng cách in bảng (打表), cảm nhận trực quan, v.v. Tuy nhiên, việc chứng minh chặt chẽ tính lồi thường không hề dễ dàng. Mục này kết hợp bài toán kinh điển sau để giới thiệu các phương pháp chứng minh tính lồi thường gặp trong lập trình thi đấu.

???+ example "Bài toán trồng cây"
    Có $n$ hố cây, cần trồng $m$ cây. Cây không thể trồng ở hai hố liền kề nhau. Cho dãy $\{a_i\}$ độ dài $n$ biểu thị lợi nhuận khi trồng cây ở mỗi hố, lợi nhuận có thể dương hoặc âm. Tìm tổng lợi nhuận lớn nhất có thể khi trồng xong $m$ cây này.
    
    Nói ngắn gọn, đây là bài toán tìm tập độc lập có trọng số lớn nhất kích thước $m$ trên một xích độ dài $n$.

Các phương pháp này có thể chia đại khái thành bốn loại:

-   Quy về tính lồi theo tham số của hàm giá trị của bài toán tối ưu hóa lồi (bao gồm [Quy hoạch tuyến tính](../../math/linear-programming.md), v.v.), điều này bao gồm các phương pháp như xây dựng mô hình [Luồng chi phí cực tiểu](../../graph/flow/min-cost.md);
-   Sử dụng công thức chuyển trạng thái cũng có thể chứng minh quy nạp tính lồi, trong quá trình đó có thể sử dụng một số [phép biến đổi bảo toàn tính lồi](./slope-trick.md#các-phép-biến-đổi-trên-hàm-lồi);
-   Đối với các bài toán dạng phân hoạch đoạn, có thể kiểm chứng hàm chi phí của mỗi đoạn thỏa mãn [bất đẳng thức tứ giác](./quadrangle.md);
-   Cuối cùng, đối với các bài toán đặc thù, cũng có thể dùng lập luận hoán đổi (exchange argument) để chứng minh trực tiếp tính lồi.

Bản thân các phương pháp chứng minh này thường gắn liền với một cách giải nào đó của bài toán.

### Quy về tối ưu hóa lồi có tham số

Xét bài toán tối ưu hóa lồi có tham số dạng sau:

$$
v(y)=\inf_{x\in\mathcal D(y)} f(x,y).
$$

Trong đó, hàm mục tiêu $f:\mathbf R^m\times\mathbf R^d\rightarrow\mathbf R\cup\{\pm\infty\}$ với mỗi $y\in\mathbf R^d$ đều là hàm lồi theo $x\in\mathbf R^m$, còn miền khả thi $\mathcal D:\mathbf R^d\rightarrow \mathcal P(\mathbf R^m)$ là hàm giá trị tập hợp trên $\mathbf R^d$, và với mỗi $y\in\mathbf R^d$, tập $\mathcal D(y)$ đều là tập lồi. Những điều kiện này đảm bảo rằng với mọi tham số $y\in\mathbf R^d$, đây đều là một bài toán tối ưu hóa lồi.

???+ note "Định lý"
    Giả sử bài toán tối ưu hóa lồi có tham số nêu trên thỏa mãn các điều kiện sau:
    
    1.  Hàm mục tiêu $f(x,y)$ là hàm lồi theo $(x,y)$;
    2.  Đồ thị $\{(x,y):x\in\mathcal D(y)\}$ của ánh xạ miền khả thi $y\mapsto\mathcal D(y)$ là tập lồi.
    
    Nếu với mọi $y\in\mathbf R^d$ đều có $v(y)>-\infty$, thì hàm giá trị $v(y)$ là hàm lồi chính quy theo $y$.

??? note "Chứng minh"
    Với mọi $y_1,y_2\in\mathbf R^d$ và $\alpha\in(0,1)$, cần chứng minh
    
    $$
    v(\alpha y_1+(1-\alpha)y_2) \le \alpha v(y_1) + (1-\alpha) v(y_2).
    $$
    
    Nếu $v(y_1)=+\infty$ hoặc $v(y_2)=+\infty$, thì vế phải của bất đẳng thức là $+\infty$, bất đẳng thức hiển nhiên đúng. Ngược lại, $v(y_1)$ và $v(y_2)$ đều là các giá trị hữu hạn. Với mọi $\varepsilon>0$ và $i=1,2$, đều tồn tại $x_i\in\mathcal D(y_i)$ sao cho $f(x_i,y_i)< v(y_i)+\varepsilon$. Sử dụng tính lồi của đồ thị ánh xạ $\mathcal D$, ta có
    
    $$
    \alpha x_1+(1-\alpha)x_2 \in \mathcal D(\alpha y_1+(1-\alpha)y_2).
    $$
    
    Nói cách khác, $\alpha x_1+(1-\alpha)x_2$ là một nghiệm khả thi của bài toán tối ưu hóa với tham số $\alpha y_1+(1-\alpha)y_2$. Sử dụng điều kiện tối ưu và tính lồi của hàm mục tiêu, ta có
    
    $$
    \begin{aligned}
    v(\alpha y_1+(1-\alpha)y_2)
    &\le f(\alpha x_1+(1-\alpha)x_2,\alpha y_1+(1-\alpha)y_2) \\
    &\le \alpha f(x_1,y_1) + (1-\alpha)f(x_2,y_2) \\
    &< \alpha v(y_1) + (1-\alpha) v(y_2) + \varepsilon.
    \end{aligned}
    $$
    
    Vì việc chọn $\varepsilon$ là tùy ý, cho $\varepsilon\rightarrow 0$, ta thu được
    
    $$
    v(\alpha y_1+(1-\alpha)y_2) \le \alpha v(y_1) + (1-\alpha) v(y_2).
    $$
    
    Do đó, tính lồi của hàm giá trị $v(y)$ được chứng minh.

Trong lập trình thi đấu, bài toán tối ưu hóa lồi phổ biến nhất chính là bài toán quy hoạch tuyến tính (LP).

???+ note "Hệ quả"
    Cho $c\in\mathbf R^n$, $A_1\in\mathbf R^{d_1\times n}$, $A_2\in\mathbf R^{d_2\times n}$, $y_1\in\mathbf R^{d_1}$, $y_2\in\mathbf R^{d_2}$. Xét bài toán quy hoạch tuyến tính có tham số sau:
    
    $$
    v(y_1,y_2)=\min_{x\in\mathbf R^n} c\cdot x \text{ subject to }A_1x\le y_1,A_2x=y_2,x\ge 0.
    $$
    
    Khi đó, hàm giá trị $v(y_1,y_2)$ là hàm lồi theo $(y_1,y_2)$.

Bất kể là ràng buộc bất đẳng thức hay ràng buộc đẳng thức, hàm giá trị của quy hoạch tuyến tính đều là hàm lồi theo các tham số của điều kiện ràng buộc.

Rất nhiều bài toán lý thuyết đồ thị đều có thể viết dưới dạng bài toán quy hoạch tuyến tính:

-   Các bài toán luồng trên mạng: luồng cực đại, lát cắt cực tiểu, luồng chi phí cực tiểu;
-   Bài toán đường đi ngắn nhất không có chu trình âm;
-   Các bài toán cặp ghép (có trọng số) cực đại, tập phủ đỉnh cực tiểu trên đồ thị hai phía;
-   Bài toán cặp ghép (có trọng số) cực đại trên đồ thị tổng quát;
-   Bài toán cây khung nhỏ nhất[^mst].

Do đó, hàm giá trị của các bài toán này đều là hàm lồi (lõm) theo các tham số của chúng.

???+ warning "Ràng buộc số nguyên"
    Khi sử dụng mô hình lý thuyết đồ thị để mô hình hóa bài toán thực tế, thường có các ràng buộc số nguyên ẩn, ví dụ như một cạnh chỉ có thể chọn hoặc không chọn, luồng chỉ có thể là số nguyên, v.v. Do đó, chúng chỉ có thể chuyển thành bài toán quy hoạch tuyến tính nguyên (integer linear programming, ILP) chứ không phải bài toán quy hoạch tuyến tính (LP). Vì bài toán ILP không phải là bài toán tối ưu hóa lồi, nên hàm giá trị của nó chưa chắc đã là hàm lồi theo tham số của bài toán. Sau khi nới lỏng ràng buộc số nguyên trong một bài toán ILP, ta thu được một bài toán LP, nhưng bài toán sau chưa chắc đã tồn tại nghiệm tối ưu thỏa mãn ràng buộc số nguyên. Do đó, giá trị tối ưu của LP thu được sau khi nới lỏng ràng buộc số nguyên có thể tốt hơn hẳn bài toán ILP tương ứng, và hai bài toán này chưa chắc đã tương đương nhau.
    
    Các bài toán lý thuyết đồ thị được liệt kê ở trên đều có thể viết thành một bài toán LP mà không cần áp đặt ràng buộc số nguyên; nhưng đối với một số bài toán khác, ví dụ như bài toán tập độc lập cực đại trên đồ thị tổng quát, ràng buộc số nguyên là bắt buộc. Ngoài ra, ngay cả khi một bài toán lý thuyết đồ thị có thể viết dưới dạng LP, sau khi đưa thêm các điều kiện ràng buộc tuyến tính bổ sung vào bài toán đó, vẫn có khả năng phá vỡ tính tương đương giữa bài toán ILP và LP tương ứng, khiến cho bài toán đồ thị có ràng buộc này không còn có thể viết dưới dạng quy hoạch tuyến tính được nữa.

Ví dụ, trong ngữ cảnh của luồng chi phí cực tiểu, có kết luận quen thuộc sau:

???+ note "Hệ quả"
    Trong [mô hình luồng chi phí cực tiểu](../../graph/flow/min-cost.md), chi phí nhỏ nhất $v(m)$ là hàm lồi theo lưu lượng $m$.

??? note "Chứng minh"
    Cho đồ thị có hướng $G=(V,E)$, cạnh $(i,j)$ có sức chứa là $c_{ij}$, chi phí trên mỗi đơn vị luồng là $w_{ij}$, đỉnh nguồn và đỉnh đích lần lượt là $s$ và $t$. Ký hiệu các biến quyết định là $\{f_{ij}\}$, trong đó $f_{ij}$ là luồng trên cạnh $(i,j)\in E$. Khi đó, luồng chi phí cực tiểu có thể viết thành bài toán quy hoạch tuyến tính sau:
    
    $$
    \begin{aligned}
    v(m)=\min_{\{f_{ij}\}}\;&\sum_{(i,j)\in E}w_{ij}f_{ij}\\
    \text{subject to }&\sum_{(j,i)\in E}f_{ji} - \sum_{(i,j)\in E}f_{ij} = 
    \begin{cases}
    -m, & i=s,\\
    m,  & i=t,\\
    0,  & \text{otherwise},
    \end{cases}
    ~\forall i\in V,\\
    &0\le f_{ij}\le c_{ij},~\forall (i,j)\in E.
    \end{aligned}
    $$
    
    Do đó, chi phí nhỏ nhất $v(m)$ là hàm lồi theo tham số $m$.

Rất nhiều bài toán trong lập trình thi đấu có thể quy về các bài toán đồ thị như luồng trên mạng, từ đó đều có thể thiết lập tính lồi của hàm giá trị theo cách tương tự.

Sử dụng phương pháp này, ta có thể thu được cách chứng minh tính lồi thứ nhất cho bài toán trồng cây:

??? example "Chứng minh tính lồi 1"
    Lợi nhuận lớn nhất của bài toán trồng cây thực chất có thể thu được thông qua mô hình luồng cực đại chi phí cực đại sau:
    
    -   Từ đỉnh nguồn $s$, nối đến đỉnh $r$ một cạnh có sức chứa $m$ và chi phí $0$;
    -   Từ đỉnh $r$, nối đến mỗi đỉnh lẻ $i=1,3,\cdots,2\lceil n/2\rceil-1$ một cạnh có sức chứa $1$ và chi phí $0$;
    -   Từ mỗi đỉnh chẵn $i=0,2,\cdots,2\lfloor n/2\rfloor$, nối đến đỉnh đích $t$ một cạnh có sức chứa $1$ và chi phí $0$;
    -   Với mỗi $i=1,\cdots,n$, từ đỉnh lẻ trong hai đỉnh $i-1$ và $i$, nối đến đỉnh chẵn một cạnh có sức chứa $1$ và chi phí $a_i$.
    
    Đáp án cuối cùng chính là chi phí lớn nhất tìm được. Chuyển mô hình đồ thị này thành bài toán quy hoạch tuyến tính tương ứng (chi tiết xem chứng minh của hệ quả trên), khi đó tổng lưu lượng $m$ sẽ xuất hiện trong bất đẳng thức biểu thị giới hạn luồng của cạnh $(s,r)$. Theo hệ quả, chi phí lớn nhất $v(m)$ là hàm lõm theo lưu lượng $m$.
    
    Sử dụng mô hình luồng chi phí này, ta có thể giải quyết bài toán trong độ phức tạp $O(n\log n)$ bằng phương pháp mô phỏng luồng chi phí hoặc [tham lam hoàn tác](../../basic/greedy.md#cách-giải-tham-lam-hối-hận-regret-greedy).

### Sử dụng công thức chuyển trạng thái

Mặc dù công thức chuyển trạng thái không thể cung cấp cách tính hiệu quả, nhưng nó thường có thể dùng để chứng minh hàm trạng thái $f(i,j)$ có tính lồi theo tham số $j$. Cụ thể, bằng cách coi hàm $f(i,\cdot)$ là trạng thái tại $i$, ta có thể xem công thức chuyển trạng thái của $f(i,j)$ như một hệ thức truy hồi theo $f(i,\cdot)$, từ đó chứng minh quy nạp rằng mỗi $f(i,\cdot)$ đều là hàm lồi. Kiểu chứng minh tính lồi này phổ biến hơn trong ngữ cảnh của [Slope Trick tối ưu DP](./slope-trick.md), trang đó cũng thảo luận các phép biến đổi bảo toàn tính lồi thường gặp.

Phương pháp này cũng có thể dùng để chứng minh tính lồi của bài toán trồng cây:

??? example "Chứng minh tính lồi 2"
    Đặt $f(i,j)$ là lợi nhuận lớn nhất khi trồng $j$ cây trong $i$ hố đầu tiên. Khảo sát công thức chuyển trạng thái sau:
    
    $$
    f(i,j) = \max\{f(i-1,j),f(i-2,j-1)+a_i\}.
    $$
    
    Xem công thức chuyển trạng thái này như hệ thức truy hồi của hàm $f(i,\cdot)$. Vì bên trong phép lấy cực đại liên quan đến hai hàm khác nhau, nên không thể biểu diễn dưới dạng cận trên đúng của tích chập. Tuy nhiên, vẫn có thể dùng phương pháp quy nạp để chứng minh hàm $f(i,\cdot)$ là hàm lõm.
    
    Thực tế, ta cần chứng minh quy nạp hai điều sau:
    
    -   $f(i,j)-f(i-2,j-1)$ giảm dần theo $j$;
    -   $f(i,j)-f(i-1,j)$ tăng dần theo $j$.
    
    Cơ sở quy nạp là tầm thường. Giả sử chúng đúng với mọi số tự nhiên đến $i-1$, bây giờ chứng minh nó cũng đúng với $i$. Chỉ cần kiểm tra trực tiếp là được.
    
    Trước hết, theo giả thiết quy nạp, ta có
    
    $$
    f(i-1,j) - f(i-2,j-1) = (f(i-1,j)-f(i-3,j-1)) - (f(i-2,j-1)-f(i-3,j-1))
    $$
    
    giảm dần theo $j$. Do đó, ta có
    
    $$
    f(i,j) - f(i-2,j-1) = \max\{f(i-1,j) - f(i-2,j-1), a_i\}
    $$
    
    giảm dần theo $j$, và
    
    $$
    f(i,j) - f(i-1,j) = \max\{0,a_i-(f(i-1,j) - f(i-2,j-1))\}
    $$
    
    tăng dần theo $j$. Điều này hoàn thành phép quy nạp.
    
    Hơn nữa, ta có
    
    $$
    f(i,j) - f(i,j-1) = (f(i,j)-f(i-2,j-1)) - (f(i,j-1) - f(i-1,j-1)) - (f(i-1,j-1) - f(i-2,j-1))
    $$
    
    giảm dần theo $j$. Điều này chứng tỏ $f(i,j)$ là hàm lõm theo $j$, từ đó hàm giá trị $v(m)=f(n,m)$ là hàm lõm theo $m$.
    
    Một hệ quả phụ của chứng minh này là với mọi $i$, đều tồn tại $p_i$ sao cho
    
    $$
    f(i,j) =
    \begin{cases}
    f(i-1,j), & j\le p_i,\\
    f(i-2,j-1) + a_i, & j> p_i.
    \end{cases}
    $$
    
    Điều này cho thấy có thể dùng cây cân bằng để duy trì trực tiếp dãy $f(i,\cdot)$ với độ phức tạp $O(n\log^2n)$. Tuy nhiên, ưu điểm là có thể xử lý trường hợp tổng quát với khoảng cách trồng cây tùy ý, và thu được toàn bộ các giá trị $v(m)$ chỉ trong một lần.

### Bất đẳng thức tứ giác

Trong lập trình thi đấu, một lớp bài toán khác thường có tính lồi là [bài toán phân hoạch đoạn](./quadrangle.md#bài-toán-phân-hoạch-đoạn). Trang đó đã chứng minh rằng nếu hàm chi phí của một đoạn đơn lẻ thỏa mãn bất đẳng thức tứ giác, thì chi phí nhỏ nhất của bài toán phân hoạch đoạn có giới hạn số đoạn là hàm lồi theo số đoạn. Trang đó cũng cung cấp một số phương pháp kiểm tra xem một hàm $w(l,r)$ có thỏa mãn bất đẳng thức tứ giác hay không. Phương pháp trực tiếp nhất là tính sai phân hỗn hợp bậc hai của nó:

$$
\begin{aligned}
\Delta_l \Delta_r w(l,r) &= \Delta_l(w(l,r+1)-w(l,r)) \\
&= w(l+1,r+1)-w(l+1,r)-w(l,r+1)+w(l,r).
\end{aligned}
$$

Hàm $w(l,r)$ thỏa mãn bất đẳng thức tứ giác khi và chỉ khi $\Delta_l \Delta_r w(l,r)$ không dương. Về mặt trực quan, hàm thỏa mãn bất đẳng thức tứ giác thường có nghĩa là việc mở rộng đoạn về hai phía — tức là dịch chuyển đầu mút trái sang trái và đầu mút phải sang phải — có một hiệu ứng hiệp đồng (synergy) nào đó.

Bài toán trồng cây cũng có thể được xem là một bài toán phân hoạch đoạn, và có thể chứng minh bằng cách kiểm chứng bất đẳng thức tứ giác.

??? example "Chứng minh tính lồi 3"
    Thêm một phần tử $a_0$ vào trước dãy lợi nhuận trồng cây, nó có thể là bất kỳ giá trị nào. Sau đó, bài toán trồng cây tương đương với bài toán phân hoạch đoạn chia dãy $\{a_0,a_1,\cdots,a_n\}$ thành $m$ đoạn, với hàm lợi nhuận của mỗi đoạn là
    
    $$
    w(l,r) = \max_{i\in[l+1,r]} a_i.
    $$
    
    Nói cách khác, lợi nhuận của mỗi đoạn là giá trị lớn nhất của lợi nhuận các cây còn lại trừ cây đầu tiên — điều này đảm bảo việc trồng cây cách quãng.
    
    Vì đây là bài toán cực đại hóa, cần kiểm chứng «chéo lớn hơn bao hàm», tức là với mọi $a<b<c<d$ đều thỏa mãn
    
    $$
    w(a,c)+w(b,d) \ge w(a,d)+w(b,c).
    $$
    
    Thay biểu thức của hàm lợi nhuận vào, và đặt
    
    $$
    A = \max_{i\in[a+1,b]} a_i,~ B = \max_{i\in[b+1,c]} a_i,~ C = \max_{i\in[c+1,d]}a_i,
    $$
    
    thì bất đẳng thức cần chứng minh có thể viết thành
    
    $$
    \max\{A,B\} + \max\{B,C\} \ge \max\{A,B,C\} + B.
    $$
    
    Để ý rằng trong hai số hạng $\max\{A,B\}$ và $\max\{B,C\}$ ở vế trái, số hạng lớn hơn chính bằng $\max\{A,B,C\}$, còn số hạng nhỏ hơn luôn không nhỏ hơn $B$, do đó bất đẳng thức này đúng.
    
    Sau khi chuyển bài toán trồng cây thành bài toán phân hoạch đoạn, chỉ cần tiền xử lý cực trị trên đoạn bằng các cách như Sparse Table để có thể tính chi phí của một đoạn trong $O(1)$ mỗi lần, là có thể áp dụng thuật toán cho bài toán phân hoạch đoạn để giải quyết trong độ phức tạp thời gian $O(n\log n\log L)$ hoặc $O(n(n+m))$. Phương pháp này cũng có thể xử lý bài toán với khoảng cách trồng cây tùy ý.

### Lập luận hoán đổi

Trong các bài toán tối ưu hóa tổ hợp, việc chứng minh tính lồi của hàm giá trị thường sử dụng lập luận hoán đổi (exchange argument). Cụ thể, xuất phát từ nghiệm tối ưu của các bài toán có tham số $m-1$ và $m+1$, thông qua việc hoán đổi một phần các phần tử, ta xây dựng ra hai nghiệm khả thi có tham số $m$ với tổng giá trị không vượt quá $v(m-1)+v(m+1)$ (tức trung bình không vượt quá $(v(m-1)+v(m+1))/2$), từ đó dựa vào tính tối ưu của $v(m)$ để chứng minh tính lồi. So với trường hợp tối ưu hóa lồi, trong bài toán tối ưu hóa tổ hợp không tồn tại cách tự nhiên để xây dựng «trạng thái trung gian» của hai nghiệm, do đó việc áp dụng lập luận hoán đổi thường đòi hỏi một sự khéo léo nhất định.

???+ warning "«Chi phí biên tăng dần» không nhất thiết dẫn đến tính lồi"
    Trong các bài toán tối ưu hóa tổ hợp, hàm mục tiêu thường có một số tính chất «chi phí biên tăng dần», nhưng điều này không tất yếu dẫn đến tính lồi. Một ví dụ điển hình là [\[IOI 2005\] Riv](https://www.luogu.com.cn/problem/P3354), phiên bản trên xích của bài toán này thỏa mãn bất đẳng thức tứ giác nên có tính lồi, nhưng phiên bản trên cây tồn tại phản ví dụ không có tính lồi.
    
    Một tính chất phổ biến dùng để mô tả «chi phí biên tăng dần» là tính siêu mô-đun (supermodularity) của hàm. Đối với hàm $f:\mathcal PX\rightarrow\mathbf R$ trên họ các tập con $\mathcal PX$ của tập hữu hạn $X$, nếu nó thỏa mãn một trong hai tính chất tương đương sau:
    
    1.  (Chéo nhỏ hơn bao hàm) Với mọi tập con $A,B\subseteq X$, đều có $f(A)+f(B) \le f(A\cup B) + f(A\cap B)$;
    2.  (Chi phí biên tăng dần) Với mọi tập con $A\subseteq B\subseteq X$ và $x\in X\setminus B$, đều có $f(A\cup\{x\})-f(A)\le f(B\cup\{x\})-f(B)$;
    
    thì hàm $f$ được gọi là **siêu mô-đun** (supermodular). Tuy nhiên, trong bài toán tối ưu hóa lấy hàm siêu mô-đun làm hàm mục tiêu, hàm giá trị
    
    $$
    v(m) = \min_{A\subseteq X} f(A) \text{ subject to }|A|=m
    $$
    
    **chưa chắc** là hàm lồi theo $m$. Nguyên nhân sâu xa là từ các nghiệm tối ưu có kích thước tập con lần lượt là $m-1$ và $m+1$, nói chung không thể xây dựng được nghiệm khả thi có kích thước tập con bằng $m$ thỏa mãn quan hệ lớn nhỏ nêu trên của hàm giá trị.

Lập luận hoán đổi cung cấp thêm một cách chứng minh tính lồi cho bài toán trồng cây.

??? example "Chứng minh tính lồi 4"
    Sử dụng lập luận hoán đổi. Giả sử phương án tối ưu khi trồng $m-1$ cây và trồng $m+1$ cây lần lượt được cho bởi $\{x_i^{(m-1)}\}\in\{0,1\}^n$ và $\{x_i^{(m+1)}\}\in\{0,1\}^n$, trong đó giá trị $1$ biểu thị hố đó có trồng cây, và giá trị $0$ biểu thị hố đó không trồng cây. Định nghĩa dãy $\{z_i\}\in\{0,\pm 1\}^n$ thỏa mãn
    
    $$
    z_i = x_i^{(m+1)} - x_i^{(m-1)},~i=1,\cdots,n.
    $$
    
    Dãy này đánh dấu sự khác biệt giữa hai phương án trồng cây. Các vị trí có giá trị $0$ trong dãy này biểu thị hố đó hoặc đều được trồng cây trong cả hai phương án, hoặc đều không được trồng cây trong cả hai phương án; còn các vị trí có giá trị $-1$ và $+1$ lần lượt biểu thị hố đó chỉ được trồng cây trong phương án $x^{(m-1)}$ hoặc chỉ được trồng cây trong phương án $x^{(m+1)}$. Vì trong bất kỳ phương án nào cũng không thể trồng cây ở hai hố liền kề, nên có các nhận xét sau:
    
    -   Trong một đoạn con khác không liên tiếp, giá trị của $z_i$ chắc chắn đan xen qua lại giữa $\pm 1$;
    -   Các số $0$ ở hai bên trái và phải của một đoạn con khác không liên tiếp cực đại chắc chắn biểu thị việc không trồng cây trong cả hai phương án.
    
    Do đó, nếu trong một đoạn con khác không liên tiếp cực đại nào đó, tổng của các $z_i$ đúng bằng $+1$, tức là trong đoạn hố cây đó, phương án $x^{(m+1)}$ trồng nhiều hơn phương án $x^{(m-1)}$ đúng một cây, thì ta có thể hoán đổi vị trí trồng cây của hai phương án trong đoạn đó. Như vậy, ta thu được hai phương án khả thi đều trồng $m$ cây. Vì không làm thay đổi tổng vị trí và số lượng cây trồng của hai phương án mà chỉ phân phối lại chúng, nên tổng lợi nhuận không đổi, vẫn là $v(m-1)+v(m+1)$. Tuy nhiên, hai phương án trồng $m$ cây này chưa chắc đã là tối ưu, do đó lợi nhuận của mỗi phương án không thể vượt quá $v(m)$. Điều này chứng minh rằng
    
    $$
    v(m-1) + v(m+1) \le 2v(m),
    $$
    
    tức là $v(m)$ là hàm lõm theo $m$.
    
    Bây giờ chỉ còn một câu hỏi duy nhất, đó là liệu có tồn tại đoạn con khác không liên tiếp cực đại có tổng đúng bằng $+1$ hay không. Vì là tổng của một số lượng các số $\pm 1$ đan xen nhau, tổng của một đoạn con khác không liên tiếp chỉ có thể là $0$ hoặc $\pm 1$. Hơn nữa, vì tổng của tất cả các đoạn con khác không liên tiếp cực đại này bằng $2$, nên chắc chắn phải tồn tại ít nhất hai đoạn con khác không liên tiếp cực đại có tổng đúng bằng $+1$. Điều này hoàn thành chứng minh.

## Bài tập ví dụ

Mục này giới thiệu một số bài tập ví dụ áp dụng phương pháp WQS Binary Search trong các bối cảnh khác nhau.

### Bài toán mẫu

???+ example "[Luogu P1484 种树](https://www.luogu.com.cn/problem/P1484)"
    Có $n$ hố cây, trồng **tối đa** $m$ cây. Cây không thể trồng ở hai hố liền kề nhau. Cho dãy $\{a_i\}$ độ dài $n$ biểu thị lợi nhuận khi trồng cây ở mỗi hố, lợi nhuận có thể dương hoặc âm. Tìm tổng lợi nhuận lớn nhất có thể.

??? note "Lời giải"
    Hơi khác một chút so với bài toán trồng cây đã thảo luận ở trên, bài này yêu cầu trồng tối đa $m$ cây, chứ không phải trồng đúng $m$ cây. Vẫn dùng $v(m)$ để biểu thị hàm giá trị của bài toán trồng cây đã thảo luận ở trên, đáp án của bài toán này thực chất là $\tilde v(m)=\max_{k\le m}v(k)$. Vì $v(m)$ là hàm lõm, tức là một hàm đơn cực, đáp án của bài toán này tương đương với việc chỉ giữ lại phần tăng lên đến đỉnh của $v(m)$, sau đó hàm sẽ giữ nguyên tại đỉnh; điều này tương đương với việc chỉ giữ lại phần có hệ số góc tiếp tuyến không âm. Do đó, điểm khác biệt duy nhất giữa bài toán này và bài toán đã thảo luận ở trên là khi chạy WQS Binary Search, phạm vi hệ số góc ban đầu là $[0,\max_ia_i]$ thay vì $[\min_ia_i,\max_ia_i]$.
    
    Sau khi áp dụng phương pháp WQS Binary Search để loại bỏ giới hạn số lượng, bài toán chuyển thành tính tập độc lập có trọng số lớn nhất trên xích, chỉ khác là lợi nhuận ban đầu $\{a_i\}$ được thay bằng $\{a_i+k\}$. Đây là một bài toán Quy hoạch động kinh điển. Có thể đặt $f(i,j)$ là lợi nhuận lớn nhất của bài toán con với $i$ hố cây đầu tiên khi hố thứ $i$ chọn trồng cây ($j=1$) hoặc không trồng cây ($j=0$). Từ đó, có thể viết công thức chuyển trạng thái là
    
    $$
    \begin{aligned}
    f(i,0) &= \max\{f(i-1,0),f(i-1,1)\},\\
    f(i,1) &= f(i-1,0) + a_i + k.
    \end{aligned}
    $$
    
    Điều kiện khởi tạo là $f(0,0)=0$ và $f(0,1)=-\infty$, đáp án cuối cùng là $\max\{f(n,0),f(n,1)\}$. Độ phức tạp cho một lần tính là $O(n)$, độ phức tạp thời gian tổng thể là $O(n\log L)$, trong đó $L=\max_i|a_i|$.
    
    Cài đặt tham khảo như sau:
    
    === "Phương pháp truyền thống"
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/plant-tree-1.cpp"
        ```
    
    === "Phương pháp đối ngẫu"
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/plant-tree-2.cpp"
        ```

???+ example "[Luogu P2619 \[国家集训队\] Tree I](https://www.luogu.com.cn/problem/P2619)"
    Cho một đồ thị vô hướng liên thông có trọng số, mỗi cạnh có màu đen hoặc trắng. Tìm trọng số nhỏ nhất của cây khung có đúng $m$ cạnh trắng.

??? note "Lời giải"
    Trước hết, thông qua lập luận hoán đổi có thể chứng minh $v(m)$ là hàm lồi. Có thể giả sử trọng số của tất cả các cạnh đều đôi một khác nhau: những trường hợp tồn tại hai cạnh có trọng số bằng nhau có thể dùng nhiễu loạn nhỏ để đưa về trường hợp trọng số các cạnh đôi một khác nhau; sau đó chỉ cần cho biên độ nhiễu loạn tiến tới không, là có thể chứng minh tính lồi của hàm ở trường hợp giới hạn — tức là trường hợp tồn tại hai cạnh có trọng số bằng nhau — vẫn đúng. Điểm mấu chốt của chứng minh nằm ở bổ đề sau:[^edge-swap]
    
    ???+ note "Bổ đề"
        Cho $S$ và $T$ là hai cây khung của đồ thị vô hướng liên thông $G=(V,E)$. Với mọi $e\in S\setminus T$, đều tồn tại ít nhất một cạnh $f\in T\setminus S$ sao cho $S-e+f$ và $T-f+e$ đều là cây khung của đồ thị $G$.
    
    ??? note "Chứng minh"
        Đặt $e=(u,v)$, và $P$ là đường đi duy nhất nối $u$ và $v$ trong cây $T$. Vì $P+e$ là chu trình duy nhất trong đồ thị $T+e$, nên việc xóa đi bất kỳ cạnh $f$ nào trong $P$ đều có thể làm cho $T-f+e$ trở thành một cây khung. Đồng thời, đồ thị $S-e$ là một rừng có hai thành phần liên thông, tập đỉnh của chúng lần lượt ký hiệu là $V_1$ và $V_2$, do đó chỉ cần chọn cạnh $f\in P$ sao cho $f$ nối $V_1$ và $V_2$, là có thể đảm bảo $S-e+f$ là một cây khung. Cạnh $f$ như vậy luôn tồn tại, vì $u$ và $v$ lần lượt thuộc $V_1$ và $V_2$, còn $P$ nối $u$ và $v$. Hơn nữa, $f\notin S$, vì trong đồ thị $S-e$, $V_1$ và $V_2$ không liên thông với nhau. Điều này hoàn thành chứng minh.
    
    Cho $T_{m-1}$ và $T_{m+1}$ là các cây khung nhỏ nhất có số cạnh trắng lần lượt là $m-1$ và $m+1$. Cho $e$ là một cạnh trắng trong $T_{m+1}\setminus T_{m-1}$, áp dụng bổ đề trên cho nó, ta biết tồn tại cạnh $f\in T_{m-1}\setminus T_{m+1}$ sao cho $T'=T_{m+1}-e+f$ và $T''=T_{m-1}+e-f$ đều là cây khung. Vì chỉ hoán đổi một cặp cạnh, nên tổng trọng số của cây $T'$ và cây $T''$ vẫn là $v(m-1)+v(m+1)$. Tiếp theo, xét hai trường hợp:
    
    -   Nếu $f$ là một cạnh đen, thì số cạnh trắng trong $T'$ và $T''$ đều là $m$. Tổng trọng số của mỗi cây đều không nhỏ hơn $v(m)$. Điều này chứng minh $2v(m)\le v(m-1)+v(m+1)$, do đó $v(m)$ là hàm lồi theo $m$.
    -   Nếu $f$ là một cạnh trắng, thì số cạnh trắng của $T'$ và $T''$ lần lượt là $m+1$ và $m-1$, nên tổng trọng số của chúng lần lượt không nhỏ hơn $v(m+1)$ và $v(m-1)$. Tuy nhiên, như đã chỉ ra ở trên, tổng trọng số của chúng cộng lại đúng bằng $v(m-1)+v(m+1)$. Điều này có nghĩa là tổng trọng số của $T'$ đúng bằng $v(m+1)$. So sánh $T'$ với $T_{m+1}$ cho thấy trọng số của $e$ và $f$ chắc chắn phải bằng nhau. Điều này mâu thuẫn với giả thiết, nên trường hợp này không xảy ra.
    
    Điều này chứng minh $v(m)$ là hàm lồi theo $m$.
    
    Sau khi thiết lập được tính lồi của hàm $v(m)$, có thể dùng WQS Binary Search để giải bài toán này. Loại bỏ giới hạn số lượng và trừ đi $k$ vào trọng số của mỗi cạnh trắng, rồi giải bài toán cây khung nhỏ nhất. Để làm điều này, có thể áp dụng [thuật toán Kruskal](../../graph/mst.md#thuật-toán-kruskal). Sử dụng DSU để duy trì tính liên thông, độ phức tạp của thuật toán là $O(E\log E+E\alpha(V))$, trong đó $E$ và $V$ lần lượt là số cạnh và số đỉnh, $\alpha(\cdot)$ là hàm Ackermann ngược. Phần chính của độ phức tạp là $O(E\log E)$ cho việc sắp xếp các cạnh, điều này có thể tối ưu thêm trong bài toán này. Mặc dù trong quá trình WQS Binary Search cần tính cây khung nhỏ nhất nhiều lần, nhưng mỗi lần chỉ có trọng số của các cạnh trắng được cộng hoặc trừ cùng một số. Vì vậy, khi tiền xử lý có thể sắp xếp riêng các cạnh trắng và cạnh đen, sau đó mỗi lần tính cây khung nhỏ nhất, chỉ cần trộn (merge) các cạnh trắng đã điều chỉnh trọng số với các cạnh đen lại với nhau là được. Như vậy, độ phức tạp tổng thể giảm xuống còn $O(E\log E+E\alpha(V)\log L)$, trong đó $L$ là độ dài miền giá trị của trọng số cạnh.
    
    Cài đặt tham khảo như sau:
    
    === "Phương pháp truyền thống"
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/black-white-mst-1.cpp"
        ```
    
    === "Phương pháp đối ngẫu"
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/black-white-mst-2.cpp"
        ```

### Bài toán phân hoạch đoạn

???+ example "[Luogu P6246 \[IOI 2000\] 邮局 加强版 加强版](https://www.luogu.com.cn/problem/P6246)"
    Cho dãy số nguyên dương tăng dần $\{a_i\}$ độ dài $n$ biểu thị vị trí của $n$ ngôi làng dọc theo một đường cao tốc, cần xây dựng $m$ bưu điện. Việc chọn vị trí xây dựng bưu điện cần cực tiểu hóa tổng khoảng cách từ tất cả các ngôi làng đến bưu điện gần nhất của chúng. Tìm giá trị nhỏ nhất này.

??? note "Lời giải"
    Đây là [bài toán phân hoạch đoạn](./quadrangle.md#bài-toán-phân-hoạch-đoạn) điển hình. Chi tiết cài đặt hàng đợi nhị phân (二分队列) vui lòng tham khảo trang đó.
    
    Mỗi bưu điện phục vụ các ngôi làng gần nó nhất, khi đó các ngôi làng này chắc chắn là một số ngôi làng liên tiếp dọc theo đường cao tốc. Vì vậy, xây dựng $m$ bưu điện tương đương với việc chia tất cả các ngôi làng thành $m$ đoạn liên tiếp, và xây dựng một bưu điện có chi phí thấp nhất cho mỗi đoạn làng. Như mọi người đều biết, bưu điện nên được xây dựng tại vị trí trung vị của các vị trí ngôi làng. Từ đó, có thể viết hàm chi phí của đoạn $[l,r]$ là
    
    $$
    w(l,r) = \sum_{i=l}^r|a_i-a_{\lfloor(l+r)/2\rfloor}|.
    $$
    
    Nó thỏa mãn bất đẳng thức tứ giác, vì sai phân hỗn hợp bậc hai của nó không dương:
    
    $$
    \Delta_l\Delta_r w(l,r)
    = \Delta_l(a_{r+1} - a_{\lfloor(l+r+1)/2\rfloor})
    = a_{\lfloor(l+r+1)/2\rfloor}-a_{\lfloor(l+r+2)/2\rfloor} \le 0.
    $$
    
    Điều này cho thấy có thể giải quyết bài toán trong độ phức tạp $O(n\log n\log L)$ bằng phương pháp hàng đợi nhị phân kết hợp với WQS Binary Search.
    
    Cài đặt tham khảo như sau:
    
    === "Phương pháp truyền thống"
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/post-office-1.cpp"
        ```
    
    === "Phương pháp đối ngẫu"
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/post-office-2.cpp"
        ```

### Điều kiện ràng buộc hai chiều

???+ example "[Codeforces 739 E. Gosha is hunting](https://codeforces.com/problemset/problem/739/E)"
    Có $n$ con Pokémon, các dãy $\{p_i\}$ và $\{q_i\}$ lần lượt biểu thị xác suất bắt được con Pokémon thứ $i$ bằng Poké Ball và Great Ball. Có thể ném một quả Poké Ball vào một con Pokémon, hoặc ném một quả Great Ball, hoặc ném mỗi loại một quả, hoặc không ném quả nào. Hiện có $m_1$ quả Poké Ball và $m_2$ quả Great Ball, cần phân bổ hợp lý và ném ra cùng lúc. Tìm giá trị lớn nhất của số lượng Pokémon kỳ vọng bắt được. Việc một lần bắt có thành công hay không độc lập với kết quả của các lần bắt khác.
    
    Tổng quát hơn, có thể trừu tượng hóa thành bài toán sau:
    
    Cho ba dãy số thực dương $\{A_i\},\{B_i\},\{C_i\}$ độ dài $n$, hơn nữa với mọi $i=1,\cdots,n$ đều có $C_i\le A_i+B_i$. Tìm các tập chỉ số tối ưu $X$ và $Y$ thỏa mãn $|X|=m_1$ và $|Y|=m_2$ sao cho cực đại hóa
    
    $$
    \sum_{i\in X\setminus Y}A_i + \sum_{i\in Y\setminus X}B_i + \sum_{i\in X\cap Y}C_i.
    $$

??? note "Lời giải"
    Bài toán gốc có thể xem là trường hợp đặc biệt của bài toán tổng quát hơn này khi
    
    $$
    A_i = p_i,~ B_i = q_i,~ C_i = p_i+q_i-p_iq_i.
    $$
    
    Do đó, chỉ cần thảo luận phương án giải cho bài toán tổng quát hơn là được.
    
    Dùng $v(m_1,m_2)$ biểu thị hàm giá trị của bài toán này, cần chứng minh nó là hàm lõm theo $(m_1,m_2)$. Xét mô hình luồng chi phí sau:
    
    -   Từ đỉnh nguồn $s$, nối lần lượt đến đỉnh $x$ và $y$ một cạnh, sức chứa lần lượt là $m_1$ và $m_2$, chi phí đều bằng $0$;
    -   Với mọi $i=1,\cdots,n$, từ đỉnh $x$ và $y$ nối lần lượt đến đỉnh $i$ một cạnh, sức chứa đều là $1$, chi phí lần lượt là $A_i$ và $B_i$;
    -   Với mọi $i=1,\cdots,n$, từ đỉnh $i$ nối đến đỉnh đích $t$ hai cạnh, sức chứa đều là $1$, chi phí lần lượt là $0$ và $C_i-A_i-B_i$.
    
    Đáp án của bài toán chính là luồng cực đại chi phí cực đại của mô hình luồng chi phí này. Điều kiện $C_i-A_i-B_i\le 0$ đảm bảo rằng khi lưu lượng chảy qua đỉnh $i$ bằng $1$, nó sẽ ưu tiên chọn cạnh có chi phí bằng $0$ để chảy ra. Viết mô hình luồng chi phí này thành bài toán quy hoạch tuyến tính, khi đó $m_1$ và $m_2$ sẽ xuất hiện lần lượt trong các bất đẳng thức biểu thị giới hạn luồng của cạnh $(s,x)$ và cạnh $(s,y)$. Do đó, $v(m_1,m_2)$ thực sự là hàm lõm theo $(m_1,m_2)$.
    
    Để áp dụng WQS Binary Search, cần xét bài toán tối ưu hóa sau khi loại bỏ giới hạn số lượng. Đặt $k_1$ và $k_2$ lần lượt là phần thưởng thêm nhận được khi đưa một chỉ số vào tập $X$ và $Y$. Sau khi không còn giới hạn số lượng, quyết định đối với mỗi chỉ số là độc lập với nhau, do đó ta có
    
    $$
    h(k_1,k_2) = \sum_{i=1}^n\max\{0,A_i+k_1,B_i+k_2,C_i+k_1+k_2\}.
    $$
    
    Đáp án của bài toán gốc được cho bởi
    
    $$
    v(m_1,m_2) = \min_{k_1,k_2} h(k_1,k_2) - k_1m_1 - k_2m_2.
    $$
    
    Độ phức tạp thời gian tổng thể là $O(n\log^2L)$, trong đó $O(\log L)$ là số lần tìm kiếm nhị phân trên một chiều đơn lẻ.
    
    Cài đặt tham khảo cho bài toán bắt Pokémon như sau:
    
    ```cpp
    --8<-- "docs/dp/code/opt/wqs-binary-search/gosha-is-hunting.cpp"
    ```

### Điều kiện ràng buộc tổng quát hơn

???+ example "[Codeforces 1661 F. Teleporters](https://codeforces.com/problemset/problem/1661/F)"
    Có $n$ đoạn thẳng, độ dài của chúng được cho bởi dãy $\{a_i\}$. Có thể cắt chúng tùy ý thành một số đoạn thẳng có độ dài nguyên, mục tiêu là cực tiểu hóa tổng bình phương độ dài của tất cả các đoạn thẳng. Tìm số lần cắt ít nhất để tổng bình phương này giảm xuống không vượt quá $V$.

??? note "Lời giải"
    Đặt $f(a,m)$ là tổng bình phương nhỏ nhất có thể thu được khi cắt đoạn thẳng độ dài $a$ đúng $m$ lần. Do bất đẳng thức trung bình, khi tổng hai số cố định, hiệu của hai số càng nhỏ thì tổng bình phương của hai số cũng càng nhỏ. Vì vậy, độ dài các đoạn thẳng thu được sau khi cắt càng đồng đều, tổng bình phương độ dài cũng càng nhỏ. Nhưng do tồn tại ràng buộc số nguyên, trường hợp đồng đều nhất là thu được $a\bmod (m+1)$ đoạn có độ dài $\lceil a/(m+1)\rceil$ và $m+1-(a\bmod (m+1))$ đoạn có độ dài $\lfloor a/(m+1)\rfloor$. Do đó, ta có biểu thức sau:
    
    $$
    \begin{aligned}
    f(a,m) &= (a\bmod (m+1))\left\lceil\dfrac{a}{m+1}\right\rceil^2 + (m+1-(a\bmod (m+1)))\left\lfloor\dfrac{a}{m+1}\right\rfloor^2 \\
    &= (a\bmod (m+1))\left(\left\lfloor\dfrac{a}{m+1}\right\rfloor+1\right)^2 + (m+1-(a\bmod (m+1)))\left\lfloor\dfrac{a}{m+1}\right\rfloor^2.
    \end{aligned}
    $$
    
    Dấu bằng ở bước thứ hai đúng vì $\lceil a/(m+1)\rceil \neq \lfloor a/(m+1)\rfloor + 1$ khi và chỉ khi $a\bmod (m+1) = 0$.
    
    Có thể chứng minh hàm $f(a,m)$ là hàm lồi theo $m$. Để làm điều này, cần mở rộng nó ra trường hợp $m\in\mathbf R_{+}$. Khi $\lfloor a/(m+1)\rfloor = q$, ta có
    
    $$
    \begin{aligned}
    f(a,m) &= (a-(m+1)q)(q+1)^2 + ((m+1)(q+1)-a)q^2 \\
    &= a(2q+1) - q(q+1)(m+1).
    \end{aligned}
    $$
    
    Đây là đường thẳng có hệ số góc $-q(q+1)$. Do đó, $f(a,m)$ là hàm tuyến tính từng khúc, và hệ số góc tăng dần theo sự gia tăng của $m$. Điều này chứng tỏ $f(a,m)$ là hàm lồi, và khi giới hạn trên các điểm nguyên nó đương nhiên cũng là hàm lồi[^conv-int].
    
    Sử dụng $f(\cdot,\cdot)$, có thể viết tổng bình phương nhỏ nhất thu được khi cắt tất cả các đoạn thẳng tổng cộng $m$ lần thành hàm giá trị của bài toán tối ưu hóa sau:
    
    $$
    v(m) = \min_{\{m_i\}}\sum_i f(a_i,m_i)\text{ subject to }\sum_i m_i=m,~m_i\in\mathbf N.
    $$
    
    Đây là [cận dưới đúng của tích chập](./slope-trick.md#tích-chập-cận-dưới-tổng-minkowski) của một số hàm lồi, nên cũng là hàm lồi. Nếu đề bài yêu cầu $v(m)$, thì có thể dùng phương pháp tương tự như các bài tập ví dụ trước để giải, với độ phức tạp thời gian là $O(n\log^2L)$; nhưng bài này yêu cầu tìm $m$ nhỏ nhất thỏa mãn $v(m)\le V$. Cách làm dùng WQS Binary Search để tính $v(m)$ rồi tìm kiếm nhị phân theo $m$ là không khả thi, độ phức tạp của nó lên tới $O(n\log^3L)$. Đối với bài toán này, có hai cách xử lý sau.
    
    **Cách một**: Vẫn tìm kiếm nhị phân hệ số góc $k$, nhưng căn cứ để tìm kiếm nhị phân là ước lượng cận trên và cận dưới của $v(m)$.
    
    Trong phương pháp WQS Binary Search truyền thống, với hệ số góc $k$ cho trước, có thể tính ra miền giá trị của $m$ tối ưu tương ứng. Vì các điểm $(m,v(m))$ này thẳng hàng, nên điều này tương đương với việc xác định được miền giá trị của $v(m)$. Do đó, có thể trực tiếp tìm kiếm nhị phân hệ số góc $k$. Sau khi có được hệ số góc $k$, có thể sử dụng phương trình đường thẳng
    
    $$
    v(m) = h(k) + km
    $$
    
    để tính ra $m$ nhỏ nhất. Độ phức tạp tổng thể là $O(n\log^2L)$.
    
    Để xác định miền giá trị của $v(m)$, cần xác định miền giá trị của $m$. Một cách làm là khi tính $h(k)$, ghi lại nghiệm tối ưu lớn nhất tương ứng, dùng nó để tính cận dưới tương ứng của $v(m)$; một cách làm khác là dùng $h(k)-h(k-1)$ để thu được cận trên tương ứng của $m$, từ đó thu được cận dưới tương ứng của $v(m)$. Trong cài đặt tham khảo, cách làm thứ hai được sử dụng; nó không phụ thuộc vào cấu trúc cụ thể của bài toán và không cần xử lý đặc biệt.
    
    **Cách hai**: Viết lại bài toán tối ưu hóa sao cho hàm giá trị của bài toán đối ngẫu chính là lời giải của bài toán này.
    
    Bài toán này có thể xem trực tiếp là bài toán tối ưu hóa sau:
    
    $$
    m(V) = \min_{\{m_i\}} \sum_i m_i \text{ subject to }\sum_i f(a_i,m_i) \le V.
    $$
    
    Phân tích trong bài viết này vẫn áp dụng được cho bài toán này. Do đó, có thể sử dụng bài toán đối ngẫu của nó để giải tìm $m(V)$ cần tìm:
    
    $$
    m(V) = \max_{\lambda} \sum_i\min_{m_i}(m_i - \lambda f(a_i,m_i)) + \lambda V.
    $$
    
    Độ phức tạp thuật toán tổng thể vẫn là $O(n\log^2L)$.
    
    Mã nguồn tham khảo như sau:
    
    === "Cách một"
        Mã nguồn chỉ mang tính minh họa, để vượt qua giới hạn dữ liệu của bài toán gốc, cần dùng số nguyên 128-bit và điều chỉnh khoảng tìm kiếm nhị phân ban đầu thành $[0,10^{60}]$.
        
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/teleporters-1.cpp"
        ```
    
    === "Cách hai"
        Mã nguồn chỉ mang tính minh họa, do vấn đề sai số dấu phẩy động nên không thể vượt qua giới hạn dữ liệu của bài toán gốc.
        
        ```cpp
        --8<-- "docs/dp/code/opt/wqs-binary-search/teleporters-2.cpp"
        ```

## Bài tập luyện tập

Cuối cùng, liệt kê một số bài tập có thể giải bằng WQS Binary Search để luyện tập:

-   [Luogu P1484 种树](https://www.luogu.com.cn/problem/P1484)
-   [Luogu P1792 \[国家集训队\] 种树](https://www.luogu.com.cn/problem/P1792)
-   [Luogu P2619 \[国家集训队\] Tree I](https://www.luogu.com.cn/problem/P2619)
-   [Luogu P3620 \[APIO/CTSC2007\] 数据备份](https://www.luogu.com.cn/problem/P3620)
-   [Luogu P4072 \[SDOI2016\] 征途](https://www.luogu.com.cn/problem/P4072)
-   [Luogu P4383 \[八省联考 2018\] 林克卡特树](https://www.luogu.com.cn/problem/P4383)
-   [Luogu P4983 忘情](https://www.luogu.com.cn/problem/P4983)
-   [Luogu P5308 \[COCI 2018/2019 #4\] Akvizna](https://www.luogu.com.cn/problem/P5308)
-   [Luogu P5633 最小度限制生成树](https://www.luogu.com.cn/problem/P5633)
-   [Luogu P5896 \[IOI 2016\] aliens](https://www.luogu.com.cn/problem/P5896)
-   [Luogu P6246 \[IOI 2000\] 邮局 加强版 加强版](https://www.luogu.com.cn/problem/P6246)
-   [AtCoder Beginner Contest 218 H - Red and Blue Lamps](https://atcoder.jp/contests/abc218/tasks/abc218_h)
-   [AtCoder Beginner Contest 305 Ex - Shojin](https://atcoder.jp/contests/abc305/tasks/abc305_h)
-   [AtCoder Regular Contest 164 E - Segment-Tree Optimization](https://atcoder.jp/contests/arc164/tasks/arc164_e)
-   [Codeforces 125 E. MST Company](https://codeforces.com/problemset/problem/125/E)
-   [Codeforces 321 E. Ciel and Gondolas](https://codeforces.com/problemset/problem/321/E)
-   [Codeforces 739 E. Gosha is hunting](https://codeforces.com/problemset/problem/739/E)
-   [Codeforces 802 O. April Fools' Problem (hard)](https://codeforces.com/contest/802/problem/O)
-   [Codeforces 958 E2. Guard Duty (medium)](https://codeforces.com/problemset/problem/958/E2)
-   [Codeforces 1279 F. New Year and Handle Change](https://codeforces.com/problemset/problem/1279/F)
-   [Codeforces 1661 F. Teleporters](https://codeforces.com/problemset/problem/1661/F)
-   [Codeforces 1799 F. Halve or Subtract](https://codeforces.com/problemset/problem/1799/F)
-   [2019 Summer Petrozavodsk Camp H. Honorable Mention](https://codeforces.com/gym/102331/problem/H)

## Tài liệu tham khảo và chú thích

-   [王钦石《浅析一类二分方法》](https://github.com/hzwer/shareOI/blob/master/%E5%9F%BA%E7%A1%80%E7%AE%97%E6%B3%95/%E6%B5%85%E6%9E%90%E4%B8%80%E7%B1%BB%E4%BA%8C%E5%88%86%E6%96%B9%E6%B3%95_%E7%8E%8B%E9%92%A6%E7%9F%B3.pdf)
-   [Theoretical grounds of lambda optimization by adamant - Codeforces blog](https://codeforces.com/blog/entry/98334)
-   [严谨的 WQS 二分方法 by YeahPotato - 洛谷博客](https://www.luogu.com.cn/article/vsffwrc3)
-   [【学习笔记】WQS 二分详解及常见理解误区解释 by ikrvxt - CSDN 博客](https://blog.csdn.net/Emm_Titan/article/details/124035796)
-   [Convex conjugate - Wikipedia](https://en.wikipedia.org/wiki/Convex_conjugate)
-   [Fenchel–Moreau theorem - Wikipedia](https://en.wikipedia.org/wiki/Fenchel%E2%80%93Moreau_theorem)
-   [Subderivative - Wikipedia](https://en.wikipedia.org/wiki/Subderivative)
-   [Boyd, Stephen P., and Lieven Vandenberghe. Convex optimization. Cambridge university press, 2004.](https://web.stanford.edu/~boyd/cvxbook/bv_cvxbook.pdf)
-   Papadimitriou, Christos H., and Kenneth Steiglitz. Combinatorial optimization: algorithms and complexity. Courier Corporation, 1998.
-   Conforti, Michele, Gérard Cornuéjols, and Giacomo Zambelli. Integer programming. Springer International Publishing, 2014.
-   Schrijver, Alexander. Combinatorial optimization: polyhedra and efficiency. Vol. 24, no. 2. Berlin: Springer, 2003.

[^high-d-convex]: Trong các bài toán thực tế, $y$ có thể chỉ nhận hữu hạn các điểm lưới trong $\mathbf R^d$. Điều kiện thực sự cần ở đây là lời giải $v(y)$ của bài toán gốc có thể mở rộng thành một hàm lồi $\tilde v:\mathbf R^d\rightarrow \mathbf R\cup\{\pm\infty\}$ trên $\mathbf R^d$, tức là $v(y)$ **có thể mở rộng lồi** (convex-extensible). Để thuận tiện cho việc trình bày, trong phần chính văn vẫn dùng $v(y)$ để biểu thị hàm sau khi đã mở rộng. Về mặt trực quan hình học, điều này tương đương với việc nói tập điểm $\{(y,v(y))\}$ đều nằm hoàn toàn trên bao lồi dưới của bao lồi của chúng. Đối với trường hợp một chiều, điều kiện này [rất dễ mô tả](./slope-trick.md#hàm-lồi-trên-tập-điểm-rời-rạc) bằng ngôn ngữ đại số; tuy nhiên, đối với trường hợp nhiều chiều, điều này hơi phức tạp một chút, [bài giảng này](https://kzmurota.fpark.tmu.ac.jp/paper/HIMSummerSchool15Murota.pdf) cung cấp một số điều kiện đủ đơn giản.

[^other-conditions]: Điều kiện được cung cấp trong định lý có vẻ mạnh hơn một chút so với hàm lồi, nhưng đối với các trường hợp có thể gặp trong lập trình thi đấu, đặc biệt là khi $X$ là tập hữu hạn, chỉ cần nhấn mạnh hàm lồi là đã đủ. Hàm $\tilde v$ được mở rộng từ hàm lồi chính quy $v$ trên tập rời rạc chắc chắn là hàm lồi nửa liên tục dưới, vì bao lồi của hữu hạn điểm chắc chắn là tập lồi đóng, mà cái gọi là hàm lồi nửa liên tục dưới tương đương với việc trên đồ thị của nó là tập lồi đóng. Còn về từ «chính quy» trong hàm lồi chính quy, chỉ cần $v(y)$ nhận giá trị hữu hạn tại ít nhất một điểm và là hàm lồi thì có thể đảm bảo.

[^mst]: Bài toán cây khung nhỏ nhất có hai [cách viết](https://math.arizona.edu/~glickenstein/math443f14/golari.pdf) phổ biến dưới dạng bài toán quy hoạch tuyến tính: mô hình khử chu trình con (subtour-elimination formulation) và mô hình dựa trên lát cắt (cut-based formulation). Chỉ có cách mô hình hóa đầu tiên mới có thể đảm bảo bài toán quy hoạch tuyến tính thu được tương đương với bài toán gốc.

[^edge-swap]: Bổ đề này cũng đúng đối với [matroid](../../math/matroid.md) tổng quát. Nó được gọi là **tính chất trao đổi cơ sở đối xứng** (symmetric base-exchange property), tài liệu liên quan có thể tham khảo [trang Wikipedia](https://en.wikipedia.org/wiki/Basis_of_a_matroid). Do đó, kết luận về tính lồi của bài toán này có thể mở rộng ra trên matroid tổng quát.

[^conv-int]: Tất nhiên, bao lồi của $f(a,m)$ và của hàm thu được khi giới hạn nó trên các điểm nguyên là không giống nhau, vì $f(a,m)$ có thể tồn tại các điểm cực trị tại vị trí không nguyên. Điều này cho thấy không thể trực tiếp sử dụng hàm $f(a,m)$ có miền xác định là số thực vào bài toán tối ưu hóa của bài này.
