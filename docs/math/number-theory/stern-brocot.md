## Giới thiệu

Bài viết này giới thiệu cấu trúc dữ liệu lưu trữ các phân số tối giản cùng các khái niệm liên quan khác. Chúng có mối liên hệ chặt chẽ với [liên phân số](./continued-fraction.md), có thể dùng để giải quyết hàng loạt bài toán số học trong lập trình thi đấu và có thể xuất hiện như bối cảnh ẩn của một số bài toán.

## Cây Stern–Brocot

Cây Stern–Brocot là một cấu trúc thanh lịch dùng để duy trì các phân số, bao gồm tất cả các số hữu tỉ dương phân biệt. Cấu trúc này được phát hiện độc lập bởi Moritz Stern vào năm 1858 và Achille Brocot vào năm 1861.

### Cách dựng

#### Dựng theo từng tầng

Cây Stern–Brocot có thể thu được trong quá trình xây dựng lặp dãy Stern–Brocot bậc $k$ (Stern–Brocot sequence of order $k$). Dãy Stern–Brocot bậc $0$ gồm hai phân số đơn giản:

$$
\frac{0}{1},\ \frac{1}{0}.
$$

Ở đây $\dfrac{1}{0}$ xét một cách chặt chẽ không phải là phân số hữu tỉ, có thể hiểu là phân số tối giản biểu diễn $\infty$.

Trong dãy Stern–Brocot bậc $k$, chèn vào giữa hai phân số kề nhau $\dfrac{a}{b}$ và $\dfrac{c}{d}$ phân số trung gian (mediant)[^mediant] của chúng là $\dfrac{a+c}{b+d}$, ta sẽ thu được dãy Stern–Brocot bậc $k+1$. Mặc dù định nghĩa phân số trung gian cho phép rút gọn phân số, nhưng trong quá trình dựng cây Stern–Brocot, ta chỉ cần cộng trực tiếp tử số với tử số và mẫu số với mẫu số mà không cần lo lắng về việc rút gọn. Bằng cách này, ta có thể xây dựng lặp dãy Stern–Brocot ở mọi bậc. Kết quả của vài lần lặp đầu tiên như sau:

$$
\begin{array}{ccccccccc}
&&&\dfrac{0}{1}, & \dfrac{1}{1}, & \dfrac{1}{0} &&&\\\\
&&\dfrac{0}{1}, & \dfrac{1}{2}, & \dfrac{1}{1}, & \dfrac{2}{1}, & \dfrac{1}{0} &&\\\\
\dfrac{0}{1}, & \dfrac{1}{3}, & \dfrac{1}{2}, & \dfrac{2}{3}, & \dfrac{1}{1}, & \dfrac{3}{2}, & \dfrac{2}{1}, & \dfrac{3}{1}, & \dfrac{1}{0}
\end{array}
$$

Nối các phân số mới được thêm vào ở mỗi lần lặp thành cấu trúc cây, ta thu được cây Stern–Brocot. Như hình dưới đây:

![](./images/stern-brocot-tree.svg)

Dãy Stern–Brocot bậc $k$, không tính hai đầu mút trái và phải, chính là thứ tự duyệt trung thứ tự (in-order traversal) của cây Stern–Brocot có độ sâu $k-1$.

#### Dựng bằng bộ ba

Một cách dựng tương đương khác là lấy bộ ba

$$
\left(\dfrac{0}{1},\dfrac{1}{1},\dfrac{1}{0}\right)
$$

làm nút gốc, và ở mỗi nút

$$
\left(\dfrac{a}{b},\dfrac{p}{q},\dfrac{c}{d}\right)
$$

ta lần lượt thêm

$$
\left(\dfrac{a}{b},\dfrac{a+p}{b+q},\dfrac{p}{q}\right),\ \left(\dfrac{p}{q},\dfrac{p+c}{q+d},\dfrac{c}{d}\right)
$$

làm nút con trái và nút con phải, từ đó có thể dựng được toàn bộ cây Stern–Brocot. Trong bộ ba được ghi lại ở mỗi nút của cây Stern–Brocot, phân số thực sự được lưu trữ là phân số nằm ở giữa bộ ba $\dfrac{p}{q}$, còn hai phân số bên trái và bên phải $\dfrac{a}{b}$ và $\dfrac{c}{d}$ là các phân số đã xuất hiện từ trước đó. Hơn nữa, xét cách dựng trước đó ta sẽ thấy phân số $\dfrac{p}{q}$ chính là phân số thu được bằng cách chèn phân số trung gian của $\dfrac{a}{b}$ và $\dfrac{c}{d}$.

#### Biểu diễn ma trận và Hệ số Stern–Brocot

Cách dựng bằng bộ ba đồng nghĩa với việc mỗi nút trên cây Stern–Brocot đều tương ứng với một ma trận

$$
S = \begin{pmatrix}
b & d\\
a & c
\end{pmatrix}.
$$

Nút gốc của cây Stern–Brocot là ma trận đơn vị $I$, còn việc di chuyển sang nút con trái và nút con phải lần lượt tương ứng với việc nhân bên phải ma trận của nút hiện tại với ma trận

$$
L=\begin{pmatrix}
1 & 1 \\
0 & 1
\end{pmatrix},~
R=\begin{pmatrix}
1 & 0 \\
1 & 1
\end{pmatrix}.
$$

Phân số thực sự tương ứng với mỗi nút chính là $f(S)=\dfrac{a+c}{b+d}$. Ma trận $S$ của mỗi nút đều có thể viết thành tích của một chuỗi các ma trận $L$ và $R$; điều này cũng có thể hiểu là một xâu gồm các ký tự $L$ và $R$, biểu diễn đường đi từ nút gốc đến nó. Việc biểu diễn duy nhất mọi số hữu tỉ dương dưới dạng một xâu như vậy có thể coi là một cách biểu diễn số hữu tỉ dương, do đó còn được gọi là **Hệ số Stern–Brocot** (Stern–Brocot number system).

#### Cài đặt dựng cây

Thuật toán dựng cây chỉ cần mô phỏng quá trình trên. Dưới đây là mã nguồn duyệt trung thứ tự cây Stern–Brocot cho $n$ tầng đầu tiên.

???+ example "Dựng cây"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/stern-brocot/tree-build.cpp:core"
        ```
    
    === "Python"
        ```py
        --8<-- "docs/math/code/stern-brocot/tree-build.py:core"
        ```

Độ phức tạp của thuật toán dựng cây là $O(2^n)$.

### Tính chất

Tiếp theo ta thảo luận về các tính chất của cây Stern–Brocot. Nói ngắn gọn, cây Stern–Brocot là một [cây tìm kiếm nhị phân](../../ds/bst.md) chứa tất cả các phân số hữu tỉ dương tối giản; nó cũng là một [heap](../../ds/binary-heap.md) theo tử số và mẫu số, và cũng là một [Cartesian Tree](../../ds/cartesian-tree.md) của cặp giá trị gồm mẫu số và tử số. Nếu xét đoạn tạo bởi hai đầu mút trái phải trong cách dựng bằng bộ ba ở trên, thì cây Stern–Brocot cũng có thể xem như một [Cây phân đoạn (Segment Tree)](../../ds/seg.md) trên $[0,\infty]$. Những khẳng định này có thể suy ra từ ba tính chất cơ bản sau đây:

#### Tính đơn điệu

Trong cách dựng trên, các phân số ở mỗi tầng đều tăng dần một cách chặt chẽ. Để chứng minh điều này chỉ cần dùng quy nạp. Bởi vì nếu $\dfrac{a}{b} < \dfrac{c}{d}$, thì tất yếu có

$$
\dfrac{a}{b} < \dfrac{a+c}{b+d} < \dfrac{c}{d}.
$$

Điều này có thể suy ra bằng cách khử mẫu của bất đẳng thức. Điểm khởi đầu quy nạp là $\dfrac{0}{1} < \dfrac{1}{0}$, tính đơn điệu hiển nhiên thỏa mãn.

#### Tính tối giản

Trong cách dựng trên, mọi phân số đều là phân số tối giản. Để chứng minh, ta cũng cần chứng minh bằng quy nạp rằng ở mỗi tầng trong cách dựng trên, hai phân số kề nhau $\dfrac{a}{b}$ và $\dfrac{c}{d}$ đều thỏa mãn đẳng thức

$$
bc-ad = \det\begin{pmatrix}
b & d\\
a & c
\end{pmatrix} = 1.
$$

Tại nút gốc là ma trận đơn vị, điều này hiển nhiên đúng. Khi đi xuống, các ma trận $L$ và $R$ được nhân vào đều có định thức bằng $1$; theo tính chất của [định thức](../linear-algebra/determinant.md), ở tầng tiếp theo cũng thỏa mãn

$$
\det\begin{pmatrix}b & b+d \\ a & a+c \end{pmatrix} = \det\begin{pmatrix}b+d & d \\ a+c & c\end{pmatrix} = 1.
$$

Đối với điểm khởi đầu quy nạp $\dfrac{0}{1}$ và $\dfrac{1}{0}$, điều này cũng hiển nhiên. Từ đó, theo [định lý Bézout](./bezouts.md), tất yếu suy ra tử số và mẫu số của mỗi phân số đều nguyên tố cùng nhau, tức là mọi phân số đều tối giản.

#### Tính đầy đủ

Cuối cùng, cần chứng minh cây Stern–Brocot bao gồm tất cả các phân số dương tối giản. Vì hai tính chất trước đã chỉ ra cây Stern–Brocot là cây tìm kiếm nhị phân, mà mọi phân số dương tối giản $\dfrac{p}{q}$ tất yếu nằm giữa $\dfrac{0}{1}$ và $\dfrac{1}{0}$, nên theo phương pháp tìm kiếm trên cây tìm kiếm nhị phân, khả năng duy nhất để cây không chứa $\dfrac{p}{q}$ là quá trình tìm kiếm kéo dài vô hạn. Dưới đây sẽ chứng minh rằng, với mọi số hữu tỉ dương $\dfrac{p}{q}$, quá trình tìm kiếm dài vô hạn là không thể xảy ra.

Giả sử cận dưới của $\dfrac{p}{q}$ thu được trong quá trình tìm kiếm là $\dfrac{a}{b}$ và cận trên là $\dfrac{c}{d}$. Cận dưới ban đầu là $\dfrac{0}{1}$, cận trên ban đầu là $\dfrac{1}{0}$, sau đó hai cận được điều chỉnh dần dựa trên kết quả so sánh giữa $\dfrac{a+c}{b+d}$ và $\dfrac{p}{q}$. Nếu quá trình tìm kiếm kéo dài vô hạn, thì ở mọi bước đều có

$$
\dfrac{a}{b} < \dfrac{p}{q} < \dfrac{c}{d},
$$

do đó trong vô hạn bước tất yếu đều có

$$
bp-aq \ge 1,\ cq-dp \ge 1.
$$

Nhân hai bất đẳng thức này lần lượt với $(c+d)$ và $(a+b)$, ta thu được

$$
(c+d)(bp-aq) + (a+b)(cq-dp) \ge a+b+c+d.
$$

Sử dụng đẳng thức $bc-ad=1$ đã chứng minh ở trên, có thể rút gọn biểu thức trên thành

$$
p+q \ge a+b+c+d.
$$

Tuy nhiên, mỗi khi tìm kiếm đi sâu thêm một tầng, vế phải của bất đẳng thức đều tăng chặt, trong khi vế trái giữ nguyên, nên điều kiện trên không thể thỏa mãn trong vô hạn bước. Vì vậy, quá trình tìm kiếm sẽ dừng lại sau hữu hạn bước.

### Tìm kiếm phân số

Khi ứng dụng thực tế cây Stern–Brocot, ta thường xuyên cần truy vấn vị trí của một phân số cho trước trên cây.

#### Thuật toán ngây thơ

Vì cây Stern–Brocot là cây tìm kiếm nhị phân, chỉ cần thông qua việc so sánh quan hệ lớn nhỏ giữa phân số hiện tại và phân số cần tìm, ta có thể xác định được đường đi từ nút gốc đến phân số đã cho. Ký hiệu bước di chuyển sang nút con trái và nút con phải trên đường đi lần lượt là $L$ và $R$, khi đó mỗi đường đi tương ứng với một xâu gồm $L$ và $R$, đây chính là biểu diễn của số hữu tỉ trong hệ số Stern–Brocot đã đề cập ở trên. Quá trình tìm đường đi đến một số hữu tỉ chính là tìm biểu diễn của số hữu tỉ đó trong hệ số Stern–Brocot.

Cài đặt thuật toán tìm kiếm phân số ngây thơ như sau:

???+ example "Tìm kiếm phân số ngây thơ"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/stern-brocot/fraction-finding-1.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/stern-brocot/fraction-finding-1.py:core"
        ```

Độ phức tạp của thuật toán là $O(p+q)$, do đó không thực tế trong lập trình thi đấu.

Trong hệ số Stern–Brocot, mỗi số vô tỉ dương đều tương ứng với một xâu dài vô hạn duy nhất. Có thể sử dụng chính thuật toán tương tự để xây dựng xâu này. Mỗi tiền tố của xâu dài vô hạn này đều tương ứng với một phân số hữu tỉ tối giản. Xếp các phân số tối giản này thành một dãy, mẫu số của các phân số trong dãy tăng chặt, và giới hạn của dãy chính là số vô tỉ đó. Vì vậy, cây Stern–Brocot có thể dùng để tìm xấp xỉ hữu tỉ với độ chính xác tùy ý cho một số vô tỉ. Tuy nhiên, cần lưu ý rằng khoảng cách giữa dãy số hữu tỉ này và số vô tỉ không giảm chặt. Về lý thuyết chặt chẽ của xấp xỉ hữu tỉ, nên tham khảo mục [Xấp xỉ Diophantine](./continued-fraction.md#xấp-xỉ-diophantine) trong trang liên phân số. Khi ứng dụng thực tế cây Stern–Brocot để tìm xấp xỉ tốt nhất của một số thực với mẫu số không vượt quá một phạm vi nào đó, cuối cùng cần chú ý so sánh khoảng cách từ hai đầu mút trái và phải của đoạn đến số thực đó.

#### Thuật toán nhanh

Thuật toán ngây thơ để tìm kiếm phân số có hiệu suất không cao, nhưng chỉ qua một tối ưu đơn giản là có thể thu được thuật toán tìm kiếm nhanh với độ phức tạp $O(\log(p+q))$. Điểm mấu chốt của tối ưu là gộp các bước $L$ và $R$ liên tiếp để xử lý cùng lúc.

Nếu phân số cần tìm $\dfrac{p}{q}$ rơi vào giữa $\dfrac{a}{b}$ và $\dfrac{c}{d}$, thì khi di chuyển sang phải $t$ lần liên tiếp, biên bên phải giữ nguyên, còn biên bên trái dịch chuyển tới $\dfrac{a+tc}{b+td}$; ngược lại, khi di chuyển sang trái $t$ lần liên tiếp, biên bên trái giữ nguyên, còn biên bên phải dịch chuyển tới $\dfrac{ta+c}{tb+d}$. Vì vậy, có thể xác định trực tiếp số lần di chuyển sang phải và sang trái thông qua $\dfrac{a+tc}{b+td}<\dfrac{p}{q}$ hoặc $\dfrac{p}{q}<\dfrac{ta+c}{tb+d}$. Ở đây lấy dấu bất đẳng thức chặt, vì thuật toán dịch chuyển hai đầu mút trái phải, còn phân số cần tìm sẽ xuất hiện dưới dạng phân số trung gian của hai đầu mút thu được ở bước cuối cùng.

???+ example "Tìm kiếm phân số nhanh"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/stern-brocot/fraction-finding-2.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/stern-brocot/fraction-finding-2.py:core"
        ```

Thuật toán tìm kiếm hiện tại yêu cầu phân số $\dfrac{p}{q}$ đã biết trước. Nếu phân số mục tiêu chưa biết, thông thường ở mỗi lần di chuyển sang phải hoặc sang trái cần sử dụng nâng nhị phân (binary lifting) hoặc tìm kiếm nhị phân để tìm số lần di chuyển. Khi đó, độ phức tạp của thuật toán tìm kiếm phân số là $O(\log^2(p+q))$.

#### Thuật toán dựa trên liên phân số

Đối với trường hợp đã biết phân số, có thể sử dụng liên phân số để đưa ra thuật toán đơn giản hơn. Không mất tính tổng quát, giả sử nhóm bước di chuyển đầu tiên là sang phải; nếu không phải, đặt số lần di chuyển sang phải của nhóm đầu tiên bằng $0$. Dịch chuyển luân phiên sang phải và sang trái hai đầu mút, sắp xếp vị trí đầu mút sau mỗi nhóm di chuyển như sau:

$$
\dfrac{p_0}{q_0},~\dfrac{p_1}{q_1},~\dfrac{p_2}{q_2},~\cdots,~\dfrac{p_{n-2}}{q_{n-2}},~\dfrac{p_{n-1}}{q_{n-1}},~\dfrac{p_n}{q_n}.
$$

Trong đó, các nhóm di chuyển chỉ số chẵn là sang phải, do đó ghi lại vị trí của đầu mút trái; các nhóm di chuyển chỉ số lẻ là sang trái, do đó ghi lại vị trí của đầu mút phải. Thêm vào trước dãy đầu mút này hai đầu mút nữa là

$$
\dfrac{p_{-2}}{q_{-2}}=\dfrac{0}{1},~\dfrac{p_{-1}}{q_{-1}}=\dfrac{1}{0}.
$$

Giả sử số lần di chuyển của nhóm thứ $k$ là $t_k$, khi đó theo quan hệ giữa số lần di chuyển và vị trí đầu mút thu được ở trên ta có

$$
\dfrac{p_k}{q_k} = \dfrac{t_kp_{k-1}+p_{k-2}}{t_kq_{k-1}+q_{k-2}}.
$$

Theo [hệ thức truy hồi](./continued-fraction.md#quan-hệ-truy-hồi) của liên phân số, ta biết được đầu mút

$$
\dfrac{p_k}{q_k} = [t_0,t_1,\cdots,t_k].
$$

Liên phân số cuối cùng thu được là

$$
\dfrac{p}{q} = \dfrac{p_n+p_{n-1}}{q_n+q_{n-1}} = [t_0,t_1,\cdots,t_{n-1},t_n,1].
$$

Vì vậy, trong [biểu diễn liên phân số](./continued-fraction.md#liên-phân-số-đơn-giản) có phần tử cuối bằng một của phân số mục tiêu, bỏ qua số một ở cuối, các số hạng phía trước mã hóa đường đi từ nút gốc đến nút hiện tại trên cây Stern–Brocot. Trong đó, các số hạng ở vị trí chẵn (chỉ số bắt đầu từ $0$) là các cạnh đi sang nút con phải, còn các số hạng ở vị trí lẻ là các cạnh đi sang nút con trái.

Biểu diễn liên phân số của số hữu tỉ có thể tìm được bằng thuật toán Euclid (chia lấy dư liên tiếp), do đó độ phức tạp của thuật toán tìm kiếm phân số dựa trên biểu diễn liên phân số là $O(\log\min\{p,q\})$.

???+ example "Tìm kiếm phân số dựa trên liên phân số"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/stern-brocot/fraction-finding-3.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/stern-brocot/fraction-finding-3.py:core"
        ```

Sử dụng biểu diễn liên phân số, có thể biểu diễn một cách đơn giản nút cha và hai nút con của một nút bất kỳ. Đối với nút $[t_0,t_1,\cdots,t_n,1]$, nút cha của nó chính là nút đi ít hơn một bước theo hướng di chuyển cuối cùng: khi $t_n>1$, nút cha là $[t_0,t_1,\cdots,t_n - 1,1]$; ngược lại, nút cha là $[t_0,t_1,\cdots,t_{n-1},1]$. Hai nút con của nó lần lượt là $[t_0,t_1,\cdots,t_n+1,1]$ và $[t_0,t_1,\cdots,t_n,1,1]$; trong hai nút này nút nào là con trái, nút nào là con phải cần căn cứ vào tính chẵn lẻ của $n$ để xác định.

## Cây Calkin–Wilf

Một cấu trúc đơn giản hơn nữa để lưu trữ các phân số hữu tỉ dương là cây Calkin–Wilf. Nó thường được biểu diễn như sau:

![pic](./images/calkin-wilf-tree.svg)

Nút gốc của cây là $\dfrac{1}{1}$. Sau đó, đối với nút chứa phân số $\dfrac{p}{q}$, hai nút con trái và phải của nó lần lượt là $\dfrac{p}{p+q}$ và $\dfrac{p+q}{q}$. Tương tự cây Stern–Brocot, mọi phân số của nó đều là phân số tối giản, và chứa toàn bộ các phân số dương tối giản mỗi phân số đúng một lần.

### Mối liên hệ với liên phân số

Khác với cây Stern–Brocot, cây Calkin–Wilf không phải là cây tìm kiếm nhị phân, do đó không thể dùng để tìm kiếm nhị phân số hữu tỉ.

Trong cây Calkin–Wilf, khi $p>q$, nút cha của phân số $\dfrac{p}{q}$ là $\dfrac{p-q}{q}$; khi $p<q$, nút cha là $\dfrac{p}{q-p}$. Với trường hợp thứ nhất, xuất phát từ $\dfrac{p}{q}$, nó là con phải của nút cha, có thể đi ngược lên liên tiếp qua phía bên phải của nút cha cho đến khi tử số không còn lớn hơn mẫu số nữa; khi đó phân số lưu ở nút là $\dfrac{p\bmod q}{q}$, số lần di chuyển trong nhóm này là $\left\lfloor\dfrac{p}{q}\right\rfloor$. Với trường hợp thứ hai, nó là con trái của nút cha, có thể đi ngược lên liên tiếp qua phía bên trái của nút cha cho đến khi mẫu số không còn lớn hơn tử số nữa; khi đó phân số lưu ở nút là $\dfrac{p}{q\bmod p}$, số lần di chuyển trong nhóm này là $\left\lfloor\dfrac{q}{p}\right\rfloor$.

Sử dụng ngôn ngữ của liên phân số, giả sử nút hiện tại lưu trữ phần dư thương (complete quotient) $s_k$ của một liên phân số, thì khi đi lên qua phía bên phải của nút cha $\lfloor s_k\rfloor$ lần, ta đến được phân số $\dfrac{1}{s_{k+1}}$, sau đó đi lên qua phía bên trái của nút cha $\lfloor s_{k+1}\rfloor$ lần, ta đến được phân số $s_{k+2}$. Do đó, đường đi từ nút $s_0=\dfrac{p}{q}$ đi ngược lên đến nút gốc $\dfrac{1}{1}$ được mã hóa bởi liên phân số $[t_0,t_1,\cdots,t_n,1]$: bỏ qua số $1$ ở cuối, các số hạng ở vị trí chẵn (chỉ số bắt đầu từ $0$) biểu thị số lần di chuyển lên qua phía bên phải của nút cha, còn các số hạng ở vị trí lẻ biểu thị số lần di chuyển lên qua phía bên trái của nút cha.

Đối với nút chứa phân số $\dfrac{p}{q}=[t_0,t_1,\cdots,t_n,1]$, nút cha của nó có biểu diễn như sau:

1.  Khi $t_0>0$, nút cha của nó là $\dfrac{p-q}{q}=[t_0 - 1, t_1, \cdots, t_n,1]$;
2.  Khi $t_0=0$ và $t_1>1$, nút cha của nó là $\dfrac{p}{q-p} = [0, t_1 - 1, t_2, \cdots, t_n,1]$;
3.  Khi $t_0=0$ và $t_1=1$, nút cha của nó là $\dfrac{p}{q-p} = [t_2, t_3, \cdots, t_n,1]$.

Ngược lại, hai nút con của nó lần lượt là $\dfrac{p+q}{q}=[t_0+1,t_1,\cdots,t_n,1]$ và $\dfrac{p}{p+q}=[0,1,t_0,t_1,\cdots,t_n,1]$. Đối với biểu diễn liên phân số của nút con thứ hai, khi $t_0=0$, cần hiểu là $[0,1+t_1,t_2,\cdots,t_n,1]$.

### Mối liên hệ với cây Stern–Brocot

Cùng thiết lập mối liên hệ với liên phân số, các nút trên đường đi trong cây Stern–Brocot thể hiện quan hệ đệ quy của phân số tiệm cận (convergent), còn các nút trên đường đi trong cây Calkin–Wilf thể hiện quan hệ đệ quy của phần dư thương. Biểu diễn liên phân số của cùng một phân số là cố định, do đó mã hóa của đường đi từ nó lên nút gốc trên cây Calkin–Wilf và đường đi từ nút gốc đến nó trên cây Stern–Brocot là hoàn toàn giống nhau. Tuy nhiên, vì hướng của đường đi ngược nhau, nên mặc dù cùng một tầng của cây Stern–Brocot và cây Calkin–Wilf lưu trữ tập hợp các phân số giống hệt nhau, nhưng vị trí của chúng lại khác nhau.

Nếu thực hiện [duyệt theo chiều rộng (BFS)](../../graph/bfs.md) trên cả hai cây và đánh số thứ tự lần lượt cho các nút với nút gốc được đánh số $1$, thì hai nút con trái và phải của nút có số thứ tự $v$ lần lượt là $2v$ và $2v+1$. Nhìn từ biểu diễn nhị phân của số thứ tự, bỏ đi bit $1$ mở đầu, từ bit cao đến bit thấp mỗi bit $1$ biểu thị di chuyển sang nút con phải, mỗi bit $0$ biểu thị di chuyển sang nút con trái. Trên cây Calkin–Wilf, số thứ tự của nút chứa số hữu tỉ được biểu diễn bởi liên phân số $[t_0,t_1,\cdots,t_n,1]$ là

$$
1\cdots \underbrace{0\cdots 0}_{t_3}\underbrace{1\cdots 1}_{t_2}\underbrace{0\cdots 0}_{t_1}\underbrace{1\cdots 1}_{t_0}.
$$

Tương ứng, trên cây Stern–Brocot, số thứ tự của nút chứa số hữu tỉ được biểu diễn bởi liên phân số $[t_0,t_1,\cdots,t_n,1]$ là

$$
1\underbrace{1\cdots 1}_{t_0}\underbrace{0\cdots 0}_{t_1}\underbrace{1\cdots 1}_{t_2}\underbrace{0\cdots 0}_{t_3}\cdots.
$$

Xóa đi bit $1$ đầu tiên, các bit nhị phân còn lại tạo thành số thứ tự chính là chỉ số của các đỉnh trên cùng một tầng tính từ trái sang phải (bắt đầu từ $0$). Suy luận ở đây cho thấy, hoán vị các phân số ở cùng một tầng trong cây Stern–Brocot và cây Calkin–Wilf là hoán vị đảo bit (bit-reversal permutation) của nhau, tức là hoán vị trên $0\sim (2^k-1)$ thu được bằng cách đảo ngược các bit nhị phân của chỉ số (có điền đầy các bit $0$ ở đầu).

Chính vì vậy, các nút trên cây Stern–Brocot đôi khi được đánh số theo nút tương ứng trên cây Calkin–Wilf, cách đánh số thu được như hình dưới đây:

![pic](./images/stern-brocot-index.svg)

Cách đánh số này có thể dựng một cách đệ quy: nút gốc đánh số $1$; mỗi khi di chuyển sang nút con trái thì thay bit $1$ ở đầu số thứ tự thành $10$, còn khi di chuyển sang nút con phải thì thay bit $1$ ở đầu số thứ tự thành $11$. Đọc số thứ tự này từ phải sang trái sẽ thu được đường đi từ nút gốc đến nút đó.

### Dãy nhị nguyên tử Stern

Sắp xếp tất cả các phân số trong cây Calkin–Wilf theo thứ tự đánh số duyệt theo chiều rộng, hoặc sắp xếp tất cả các phân số trong cây Stern–Brocot theo cách đánh số ở hình trên, ta thu được dãy sau:

$$
\dfrac{1}{1},~\dfrac{1}{2},~\dfrac{2}{1},~\dfrac{1}{3},~\dfrac{3}{2},~\dfrac{2}{3},~\dfrac{3}{1},~\dfrac{1}{4},~\dfrac{4}{3},~\dfrac{3}{5},~\dfrac{5}{2},\cdots.
$$

Sử dụng quá trình dựng cây Calkin–Wilf, có thể chứng minh rằng với hai phân số kề nhau trong dãy này, mẫu số của phân số đứng trước tất yếu bằng tử số của phân số đứng sau. Tách riêng các tử số ra, ta thu được dãy nhị nguyên tử Stern (Stern diatomic sequence, [OEIS A002487](https://oeis.org/A002487)), còn gọi là dãy Stern–Brocot (Stern–Brocot sequence). Dãy trên được đánh số từ $1$, và quy ước bổ sung phần tử thứ $0$ là $0$.

Giả sử $a_n$ là số thứ $n$ trong dãy nhị nguyên tử Stern, khi đó nó thỏa mãn hệ thức đệ quy sau:

$$
\begin{aligned}
a_{2n} &= a_n,\\
a_{2n+1} &= a_n + a_{n+1}. 
\end{aligned}
$$

Điểm khởi đầu đệ quy là $a_0=0$ và $a_1=1$. Để tính giá trị $a_n$ trong dãy nhị nguyên tử Stern, nếu dùng trực tiếp hệ thức đệ quy thì độ phức tạp là $O(\log^2n)$, chưa tối ưu. Cách làm tốt hơn là xem nó như tử số của phân số được đánh số $n$ trên cây Calkin–Wilf, rồi sử dụng quan hệ đệ quy dựa trên liên phân số mô tả ở trên để giải, độ phức tạp là $O(\log n)$.

## Dãy Farey

Dãy Farey có những đặc trưng cực kỳ tương đồng với cây Stern–Brocot. Ký hiệu **dãy Farey bậc $n$** (Farey sequence of order $n$) là $F_n$. Nó biểu thị dãy tạo bởi tất cả các phân số tối giản nằm trong $[0,1]$ có mẫu số nhỏ hơn hoặc bằng $n$, được sắp xếp theo thứ tự tăng dần:

$$
\begin{array}{lllllllllllll}
F_1=\bigg\{&\dfrac{0}{1},&&&&&&&&&&\dfrac{1}{1}&\bigg\}\\\\
F_2=\bigg\{&\dfrac{0}{1},&&&&&\dfrac{1}{2},&&&&&\dfrac{1}{1}&\bigg\}\\\\
F_3=\bigg\{&\dfrac{0}{1},&&&\dfrac{1}{3},&&\dfrac{1}{2},&&\dfrac{2}{3},&&&\dfrac{1}{1}&\bigg\}\\\\
F_4=\bigg\{&\dfrac{0}{1},&&\dfrac{1}{4},&\dfrac{1}{3},&&\dfrac{1}{2},&&\dfrac{2}{3},&\dfrac{3}{4},&&\dfrac{1}{1}&\bigg\}\\\\
F_5=\bigg\{&\dfrac{0}{1},&\dfrac{1}{5},&\dfrac{1}{4},&\dfrac{1}{3},&\dfrac{2}{5},&\dfrac{1}{2},&\dfrac{3}{5},&\dfrac{2}{3},&\dfrac{3}{4},&\dfrac{4}{5},&\dfrac{1}{1}&\bigg\}
\end{array}
$$

Theo định nghĩa của dãy Farey, nó hiển nhiên thỏa mãn tính đơn điệu, tính tối giản và tính đầy đủ. Như đã chỉ ra ở trên, các phân số mới được thêm vào của $F_k$ so với $F_{k-1}$ luôn là phân số trung gian của các phân số kề nhau trong $F_{k-1}$.

Thuật toán dựng cây Stern–Brocot ở trên cũng áp dụng được để dựng dãy Farey. Vì cây Stern–Brocot bao gồm tất cả các phân số tối giản, nên chỉ cần sửa điều kiện biên thành giới hạn đối với mẫu số là có thể thu được mã nguồn dựng dãy Farey. Có thể xem dãy Farey bậc $n$ $F_n$ là một dãy con của dãy Stern–Brocot bậc $n$.

???+ example "Xây dựng dãy Farey"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/stern-brocot/farey-build.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/stern-brocot/farey-build.py:core"
        ```

Độ phức tạp của việc xây dựng trực tiếp dãy Farey là $O(|F_n|)=O(n^2)$.

### Độ dài dãy và tìm kiếm phân số

Độ dài của dãy Farey có thể tính bằng đệ quy. So với $F_{n-1}$, các phân số tăng thêm trong dãy $F_n$ đều có mẫu số là $n$, còn tử số không vượt quá $n$ và nguyên tố cùng nhau với $n$, do đó ta có:

$$
\begin{aligned}
|F_n| &= |F_{n-1}| + \varphi(n) = 1 + \sum_{k=1}^n\varphi(k).
\end{aligned}
$$

Ở đây $\varphi(n)$ là [hàm Euler](./euler-totient.md). Biểu thức này dùng [sàng tuyến tính](./sieve.md#sàng-hàm-phi-euler) có thể tính trong $O(n)$, còn dùng [sàng Đỗ Giáo](./hyperbola.md#sàng-dujiao) có thể giảm độ phức tạp xuống $O(n^{2/3})$.

So với việc tính trực tiếp độ dài dãy, tình huống phổ biến hơn là cần tìm vị trí (chỉ số) của một phân số $r=\dfrac{p}{q}$ nào đó trong dãy $F_n$. Điều này tương đương với tính giá trị

$$
1 + \sum_{k = 1}^n\sum_{i=1}^{\lfloor rk\rfloor}[i\perp k] = 1 + \sum_{d=1}^n\mu(d)\sum_{j=1}^{\lfloor n/d\rfloor}\lfloor rj\rfloor.
$$

Để thu được vế phải, ta áp dụng [nghịch đảo Möbius](./mobius.md). Kết hợp sàng tuyến tính và duyệt ước số, có thể đạt được tiền xử lý $O(n)$ và truy vấn $O(n\log n)$; kết hợp sàng Đỗ Giáo và [thuật toán tựa Euclid](./euclidean.md), có thể đạt được tiền xử lý $O(n^{2/3})$ và truy vấn $O(\sqrt n\log n)$.

Ngược lại, biết chỉ số tìm phân số cần thực hiện tìm kiếm nhị phân trên số thực trong $[0,1]$, hoặc [tìm kiếm nhị phân](#thuật-toán-nhanh) trên cây Stern–Brocot. Cách trước có thể bị giới hạn bởi độ chính xác số thực dấu phẩy động, số lần truy vấn chỉ số phân số là $O(\log V)$, trong đó $V$ là phạm vi độ chính xác; cách sau không bị giới hạn bởi độ chính xác số thực dấu phẩy động, nhưng số lần truy vấn chỉ số phân số là $O(\log^2n)$.

### Cặp số hạng kề Farey

Nếu hai phân số $\dfrac{a}{b}$ và $\dfrac{c}{d}$ đứng kề nhau trong một dãy Farey nào đó, chúng được gọi là **cặp số hạng kề Farey** (Farey neighbors), hay còn gọi là cặp Farey (Farey pair).

Giả sử $\dfrac{a}{b}<\dfrac{c}{d}$. Từ quá trình xây dựng dãy Farey ta thấy, trong hai phân số kề nhau thì phân số được thêm vào sau tất yếu là phân số trung gian của phân số kia với số hạng kề trước đó của nó, do đó cặp số hạng kề Farey cũng kề nhau trong một dãy Stern–Brocot bậc nào đó; theo kết luận đã chứng minh ở mục [Tính tối giản](#tính-tối-giản), tất yếu cũng có

$$
bc-ad=1.
$$

Ngược lại, đây cũng là điều kiện đủ để hai phân số thực sự tối giản trở thành cặp số hạng kề Farey. Bây giờ ta sẽ chứng minh điều này. Không mất tính tổng quát, giả sử $\dfrac{a}{b}$ là phân số có mẫu số lớn hơn trong hai phân số, khi đó cả hai phân số đều sẽ xuất hiện trong $F_b$. Giả sử $\dfrac{e}{f}$ là số hạng đứng ngay bên phải $\dfrac{a}{b}$ trong dãy $F_b$, theo điều kiện cần đã chứng minh thì $be-af=1$. Tuy nhiên, [phương trình đồng dư tuyến tính](./linear-equation.md) $bx-ay=1$ chỉ có duy nhất một nghiệm nguyên dương thỏa mãn $y\le b$, do đó tất yếu phải có $(e,f)=(c,d)$.

Thực ra, vì phân số tối giản tiếp theo sẽ xuất hiện giữa hai phân số này tất yếu là $\dfrac{a+c}{b+d}$, nên $\dfrac{a}{b}$ và $\dfrac{c}{d}$ đứng kề nhau trong mọi dãy Farey từ bậc $\max\{b,d\}$ đến bậc $(b+d-1)$.

Quan hệ cặp số hạng kề Farey với mẫu số không vượt quá $9$ được minh họa như hình dưới đây:

![](./images/farey-diagram-ford-circle.svg)

Các đường tròn trong hình được gọi là [đường tròn Ford](https://en.wikipedia.org/wiki/Ford_circle): với mỗi phân số tối giản $\dfrac{p}{q}$ trong $[0,1]$, ta vẽ một đường tròn có tâm $\left(\dfrac{p}{q},\dfrac{1}{2q^2}\right)$ và bán kính $\dfrac{1}{2q^2}$. Hình vẽ minh họa rằng hai đường tròn Ford tương ứng với hai phân số chỉ có thể tiếp xúc ngoài hoặc rời nhau, và hai đường tròn tiếp xúc nhau khi và chỉ khi hai phân số đó là cặp số hạng kề Farey. Hơn nữa, với bất kỳ hai đường tròn nào tiếp xúc nhau trong hình, luôn tồn tại duy nhất một đường tròn thứ ba tiếp xúc với cả hai đường tròn đó. Phân số tương ứng với đường tròn thứ ba này chính là phân số trung gian của hai phân số tương ứng với hai đường tròn ban đầu.

Để kiểm chứng rằng các đường tròn tiếp xúc nhau luôn tương ứng với cặp số hạng kề Farey, có thể tính trực tiếp khoảng cách giữa hai tâm đường tròn:

$$
\left(\dfrac{a}{b}-\dfrac{c}{d}\right)^2 + \left(\dfrac{1}{2b^2}-\dfrac{1}{2d^2}\right)^2 = \left(\dfrac{1}{2b^2}+\dfrac{1}{2d^2}\right)^2+\frac{(bc-ad)^2-1}{b^2d^2}.
$$

Vì hai phân số tối giản là khác nhau nên $|bc-ad|\ge 1$, do đó hai đường tròn chỉ có thể tiếp xúc nhau hoặc rời nhau. Hơn nữa, hai đường tròn tiếp xúc nhau khi và chỉ khi $|bc-ad|=1$, điều này tương đương với việc hai phân số là cặp số hạng kề Farey.

Cuối cùng, ta tính số lượng cặp số hạng kề Farey. Ngoại trừ $\left(\dfrac{0}{1},\dfrac{1}{1}\right)$, các cặp số hạng kề Farey còn lại đều có mẫu số khác nhau. Không mất tính tổng quát, giả sử $\dfrac{p}{q}$ là phân số có mẫu số lớn hơn trong cặp, khi đó phân số còn lại tất yếu có thể giải được từ phương trình Diophantine bậc nhất hai ẩn

$$
qx-py=\pm 1
$$

Mỗi phương trình trong hai phương trình trên có đúng một nghiệm nguyên dương thỏa mãn $y<q$, lần lượt tương ứng với số hạng kề nằm bên trái và bên phải của $\dfrac{p}{q}$. Do đó, mỗi phân số thực sự nằm trong $(0,1)$ đều có hai số hạng kề Farey có mẫu số nhỏ hơn mẫu số của nó; cộng thêm $\dfrac{0}{1}$ và $\dfrac{1}{1}$, điều này cho thấy trong dãy $F_n$ có tổng cộng $(2|F_n|-3)$ cặp số hạng kề Farey.

Tất nhiên, các phân số $\dfrac{a}{b}<\dfrac{c}{d}$ tìm được trong quá trình này chính là hai số hạng kề trái phải của $\dfrac{p}{q}$ khi chèn $\dfrac{p}{q}$ vào dãy. Vì vậy, bản thân chúng là cặp số hạng kề Farey và $\dfrac{p}{q}$ là phân số trung gian của chúng. Giả sử $\dfrac{p}{q}=[t_0,t_1,\cdots,t_n,1]$, thì hai số hạng kề Farey có mẫu số nhỏ hơn này lần lượt là $[t_0,t_1,\cdots,t_n]$ và $[t_0,t_1,\cdots,t_{n-1}]$.

Để tính các số hạng kề Farey khác của phân số hiện tại $\dfrac{p}{q}$, chỉ cần dùng [thuật toán Euclid mở rộng](./bezouts.md#trường-hợp-hai-biến) để tìm tất cả các nghiệm thỏa mãn điều kiện là được.

### Hệ thức truy hồi

Dãy Farey có một hệ thức truy hồi súc tích, có thể tính lần lượt từ trái sang phải toàn bộ các phân số của dãy Farey bậc $n$.

Trước hết, phân tích ở trên chỉ ra rằng trong $F_n$, các số hạng mới thêm vào $\dfrac{p}{n}$ luôn là phân số trung gian của hai phân số đứng kề bên trái và bên phải. Thực ra, quan hệ này đúng với mọi phân số trong $F_n$ (ngoại trừ hai đầu mút). Giả sử $\dfrac{a}{b}<\dfrac{p}{q}<\dfrac{c}{d}$, theo điều kiện cần và đủ của cặp số hạng kề Farey, ta luôn có

$$
bp-aq = 1 = cq-dp \iff \frac{p}{q} = \dfrac{a+c}{b+d}.
$$

Tuy nhiên, đối với trường hợp tổng quát, phân số $\dfrac{a+c}{b+d}$ có thể cần phải rút gọn.

Sử dụng nhận xét này, ta có thể xây dựng hệ thức truy hồi sau. Giả sử $\dfrac{a}{b}$ và $\dfrac{p}{q}$ đã biết, cần tìm giá trị của phân số thứ ba $\dfrac{c}{d}$. Lúc này, tồn tại $k$ sao cho

$$
a+c = kp,\ b+d=kq
$$

thỏa mãn. Vì hiệu số

$$
\frac{kp-a}{kq-b} - \dfrac{p}{q} = \dfrac{bp-aq}{q(kq-b)} = \dfrac{1}{q(kq-b)}
$$

giảm dần khi $k$ tăng, và phân số đứng sát ngay sau $\dfrac{p}{q}$ phải là phân số có hiệu số này nhỏ nhất trong tất cả các phân số thỏa mãn $kq-b\le n$, do đó tất yếu phải có

$$
k = \left\lfloor\dfrac{n+b}{q}\right\rfloor.
$$

Có thể kiểm chứng phân số thu được theo cách này tất yếu nằm trong $F_n$. Vì vậy, tử số và mẫu số của các phân số trong $F_n$ thỏa mãn hệ thức truy hồi:

$$
\begin{aligned}
p_k &= \left\lfloor\frac{n + q_{k-2}}{q_{k-1}}\right\rfloor p_{k-1} - p_{k-2},\\
q_k &= \left\lfloor\frac{n + q_{k-2}}{q_{k-1}}\right\rfloor q_{k-1} - q_{k-2}.
\end{aligned}
$$

Điểm khởi đầu truy hồi là $(p_0,q_0)=(0,1)$ và $(p_1,q_1)=(1,n)$.

## Bài tập

Các bài toán lấy bối cảnh từ nội dung bài viết này:

-   [LOJ 6685. 迷宫](https://loj.ac/p/6685)
-   [UVa 10077. The Stern-Brocot Number System](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=33&page=show_problem&problem=1018)
-   [Luogu P8058. \[BalkanOI2003\] Farey 序列](https://www.luogu.com.cn/problem/P8058)
-   [UVa 12995. Farey Sequence](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=862&page=show_problem&problem=4878)
-   [UVa 10408. Farey Sequences](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=16&page=show_problem&problem=1349)
-   [UVa 12438. Farey Polygon](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=279&page=show_problem&problem=3869)
-   [AtCoder ARC123F. Insert Addition](https://atcoder.jp/contests/arc123/tasks/arc123_f)

Các bài toán cần tìm kiếm nhị phân trên cây Stern–Brocot:

-   [AtCoder ABC333G. Nearest Fraction](https://atcoder.jp/contests/abc333/tasks/abc333_g)
-   [SPOJ DIVCNT1 - Counting Divisors](https://www.spoj.com/problems/DIVCNT1/)
-   [SPOJ AFS3 - Amazing Factor Sequence (hard)](https://www.spoj.com/problems/AFS3/)

## Tài liệu tham khảo và chú thích

-   [Stern–Brocot tree - Wikipedia](https://en.wikipedia.org/wiki/Stern%E2%80%93Brocot_tree)
-   [Calkin–Wilf tree - Wikipedia](https://en.wikipedia.org/wiki/Calkin%E2%80%93Wilf_tree)
-   [Farey sequence - Wikipedia](https://en.wikipedia.org/wiki/Farey_sequence)

**Một phần nội dung của trang này được dịch từ bài viết [Дерево Штерна-Броко. Ряд Фарея](http://e-maxx.ru/algo/stern_brocot_farey) và bản dịch tiếng Anh của nó là [The Stern-Brocot Tree and Farey Sequences](https://cp-algorithms.com/others/stern_brocot_tree_farey_sequences.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0. Một phần nội dung khác của trang này được dịch từ bài viết [Continued fractions](https://cp-algorithms.com/algebra/continued-fractions.html) với giấy phép bản quyền là CC-BY-SA 4.0. Nội dung đều đã được chỉnh sửa.**

[^mediant]: Tên gọi tiếng Trung trong bản gốc lấy từ bản dịch cuốn *Concrete Mathematics* (《具体数学》), mục 4.5 của Trương Minh Nghiêu và Trương Phàm.
