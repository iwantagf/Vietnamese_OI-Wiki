author: Ir1d, YZircon, huhaoo, QAQAutoMaton, Enter-tainer, Marcythm, sshwy, partychicken, Konano, H-J-Granger, baker221, isdanni, ksyx

## Giới thiệu

Quy hoạch tuyến tính (linear programming, LP) là tên gọi chung cho các phương pháp nghiên cứu bài toán tìm cực trị của hàm mục tiêu tuyến tính dưới các điều kiện ràng buộc tuyến tính; đây là một nhánh của vận trù học và có ứng dụng trong nhiều lĩnh vực. Một số trường hợp đặc biệt của quy hoạch tuyến tính, chẳng hạn như luồng trên mạng hay luồng đa hàng hóa, có thể xuất hiện trong các kỳ thi lập trình thi đấu. Trong lập trình thi đấu hiếm khi xuất hiện bài toán chỉ có thể giải bằng thuật toán quy hoạch tuyến tính; phần lớn các bài toán dạng này đều có thể giải hiệu quả hơn thông qua mô hình hóa bằng luồng trên mạng và các phương pháp tương tự.

### Một ví dụ đơn giản

Để một bài toán có thể viết dưới dạng quy hoạch tuyến tính, nó vừa phải có một số điều kiện ràng buộc tuyến tính, vừa phải có hàm mục tiêu tuyến tính.

Xét ví dụ dưới đây:

???+ example "Ví dụ"
    Mỗi ngày, một thợ làm đồ ăn sáng có thể làm ra một số lượng nhất định bánh bao và quẩy; hai món ăn sáng này rất được thực khách ưa chuộng. Để tối đa hóa lợi nhuận, người thợ muốn làm nhiều đồ ăn sáng nhất có thể, nhưng trong thực tế lại bị giới hạn bởi nhiều nguồn lực như nguyên liệu và thời gian. Vì vậy, người thợ đã thống kê lượng nguyên liệu cần thiết, thời gian chế biến và lợi nhuận tương ứng cho mỗi phần ăn sáng như bảng dưới đây:
    
    | Đồ ăn sáng | Dầu thực vật | Bột mì | Thời gian | Lợi nhuận |
    | :--------: | :----------: | :----: | :-------: | :-------: |
    |  Bánh bao  |      $4$     |   $7$  |    $8$    |    $5$    |
    |    Quẩy    |      $7$     |   $3$  |    $6$    |    $6$    |
    
    Giả sử mỗi ngày người thợ có thể mua tối đa $66$ đơn vị dầu thực vật và $60$ đơn vị bột mì, đồng thời có thể dành tối đa $96$ đơn vị thời gian chế biến. Vậy người thợ nên sắp xếp số lượng sản xuất bánh bao và quẩy như thế nào để lợi nhuận mỗi ngày là lớn nhất?

Mô tả bằng ngôn ngữ toán học, ta có thể đặt $x_1$ và $x_2$ lần lượt là số lượng bánh bao và quẩy mà người thợ làm ra. Khi đó, "tổng lượng dầu thực vật cần dùng không vượt quá $66$ đơn vị" có thể được biểu diễn là

$$
4x_1 + 7x_2 \le 66.
$$

Tương tự, "tổng lượng bột mì cần dùng không vượt quá $60$ đơn vị" và "tổng thời gian cần thiết không vượt quá $96$ đơn vị" có thể được biểu diễn là

$$
\begin{aligned}
7x_1 + 3x_2 &\le 60,\\
8x_1 + 6x_2 &\le 96.
\end{aligned}
$$

Ngoài ra, người thợ không thể sản xuất số đơn vị đồ ăn sáng âm, nên còn có điều kiện

$$
x_1,x_2\ge 0.
$$

Mục tiêu của người thợ là tối đa hóa lợi nhuận dưới các ràng buộc này:

$$
z = 5x_1 + 6x_2.
$$

Đây là một bài toán quy hoạch tuyến tính điển hình. Hàm mục tiêu của nó là hàm tuyến tính theo các biến quyết định, còn các điều kiện ràng buộc gồm các đẳng thức hoặc bất đẳng thức tuyến tính tạo bởi các biến quyết định.

### Phương pháp đồ thị

Khi chỉ có hai biến quyết định, ta có thể giải bài toán quy hoạch tuyến tính một cách trực quan bằng phương pháp đồ thị.

Xét hình ảnh hình học tương ứng với bài toán ở mục này

$$
\begin{aligned}
\max_{x_1,x_2}\;& z = 5x_1 + 6x_2 \\
\text{subject to } & 4x_1 + 7x_2 \le 66,\\
& 7x_1 + 3x_2 \le 60,\\
& 8x_1 + 6x_2 \le 96,\\
& x_1,x_2\ge 0
\end{aligned}
$$

Ràng buộc ở dòng cuối biểu thị các điểm $(x_1,x_2)$ có thể chọn đều nằm trong góc phần tư thứ nhất; ba ràng buộc còn lại biểu thị điểm có thể chọn nhất định phải nằm phía dưới các đường thẳng $4x_1 + 7x_2 = 66$, $7x_1 + 3x_2 = 60$ và $8x_1 + 6x_2 = 96$. Giao của các miền này (như phần màu xanh lục trong hình dưới) chính là tập hợp tất cả các điểm có thể lựa chọn:

![](images/linear-programming.svg)

Tiếp theo cần tối đa hóa giá trị của $z=5x_1+6x_2$. Nếu coi đẳng thức này là phương trình đường thẳng $5x_1+6x_2=z$, thì khi $z$ thay đổi, ta thu được một họ các đường thẳng song song, và $z$ càng lớn thì đường thẳng càng tiến về phía trên bên phải. Do đó, ta chỉ cần dịch chuyển dần đường thẳng cho tới một vị trí tới hạn sao cho nếu dịch thêm một chút nữa về phía trên bên phải thì đường thẳng sẽ không còn giao với miền trên hình vẽ; khi đó giá trị $z$ tương ứng với đường thẳng chính là giá trị lớn nhất cần tìm.

Như minh họa trên hình, tình huống này xảy ra tại vị trí điểm màu đỏ. Đó là giao điểm của đường thẳng $4x_1 + 7x_2 = 66$ và đường thẳng $7x_1 + 3x_2 = 60$. Giải hệ phương trình hai đường thẳng này, ta biết được tọa độ của nó là $(6,6)$. Đây là nghiệm tối ưu duy nhất của bài toán. Lợi nhuận tối đa của người thợ làm đồ ăn sáng là $z=66$.

Khi bài toán có nhiều hơn hai biến quyết định, phương pháp đồ thị không còn áp dụng được nữa. Tuy nhiên, một số nhận xét trong ví dụ ở mục này vẫn còn đúng. Mỗi ràng buộc bất đẳng thức trong bài toán quy hoạch tuyến tính đều mô tả một "nửa mặt phẳng", tập hợp tất cả các nghiệm khả thi là giao của các "nửa mặt phẳng" này, do đó luôn là một "đa giác lồi". Nghiệm tối ưu của bài toán quy hoạch luôn có thể đạt được tại một "đỉnh" nào đó của "đa giác lồi" này. Tọa độ của các "đỉnh" này có thể tìm được bằng cách giải hệ phương trình các "biên" của các "nửa mặt phẳng" đó. Mở rộng những nhận xét này sang không gian nhiều chiều đã dẫn đến một phương pháp hiệu quả để giải bài toán quy hoạch tuyến tính — phương pháp đơn hình (simplex method). Đây cũng là phương pháp được áp dụng phổ biến nhất trong lập trình thi đấu.

Một vấn đề đáng lưu ý khác là về mặt nguyên tắc, số lượng bánh bao và quẩy mà người thợ làm ra đều không thể chia nhỏ vô hạn mà phải là một số nguyên. Mặc dù trong quá trình giải bài toán này ta không đặt rõ ràng ràng buộc đó, nhưng vì nghiệm tối ưu cuối cùng thực sự là số nguyên nên ngay cả khi thêm ràng buộc nguyên thì đáp án của bài toán vẫn khả thi. Tuy nhiên, đối với nhiều bài toán quy hoạch khác, nghiệm tối ưu có thể không đạt được tại điểm nguyên; những bài toán như vậy thực chất thuộc lớp bài toán quy hoạch nguyên, chứ không phải quy hoạch tuyến tính đơn thuần. Phần cuối bài viết sẽ thảo luận ngắn gọn về lớp bài toán này.

## Khái niệm cơ bản

Mục này giới thiệu các khái niệm cơ bản của bài toán quy hoạch tuyến tính.

### Bài toán quy hoạch tuyến tính

Một bài toán quy hoạch tuyến tính $P$ thường gồm hai phần sau:

-   Hàm mục tiêu tuyến tính, tức là hàm có dạng

    $$
    f(x_1,x_2,\cdots,x_n)=c_1x_1+c_2x_2+\cdots+c_nx_n
    $$

    trong đó $c_i\in\mathbf R$ là các hằng số;

-   Các ràng buộc tuyến tính, tức là các ràng buộc bất đẳng thức hoặc đẳng thức có dạng

    $$
    g_j(x_1,x_2,\cdots,x_n)=a_{j1}x_1+a_{j2}x_2+\cdots+a_{jn}x_n \le (=,\ge) b_j
    $$

    trong đó $a_{ji},b_j\in\mathbf R$ đều là các hằng số.

Bài toán quy hoạch tuyến tính yêu cầu tối đa hóa hoặc tối thiểu hóa hàm mục tiêu với điều kiện thỏa mãn các ràng buộc đã cho. Nghiệm $(x_1,x_2,\cdots,x_n)\in\mathbf R^n$ thỏa mãn các ràng buộc đã cho được gọi là **nghiệm khả thi** (feasible solution); trong tất cả các nghiệm khả thi, nghiệm làm cho hàm mục tiêu đạt cực trị được gọi là **nghiệm tối ưu** (optimal solution).

### Dạng chuẩn

Để thuận tiện cho việc mô tả và xử lý tiếp theo, người ta thường quy định một dạng chuẩn cho bài toán quy hoạch tuyến tính. Các tài liệu khác nhau có thể có quy ước khác nhau; bài viết này quy định dạng chuẩn của quy hoạch tuyến tính như sau:

$$
\begin{aligned}
\min_{\{x_i\}}\;& \sum_{i=1}^n c_ix_i \\
\text{subject to }& \sum_{i=1}^n a_{ji}x_i = b_j \ge 0,~j=1,\cdots,m,\\
& x_i \ge 0,~i = 1,\cdots,n.
\end{aligned}
$$

Nói cách khác, bài toán quy hoạch tuyến tính là bài toán cực tiểu hóa, mọi biến quyết định đều có ràng buộc không âm, và ngoài ra chỉ gồm các ràng buộc đẳng thức có hằng số vế phải không âm. Sử dụng [ma trận](./linear-algebra/matrix.md), ta có thể biểu diễn bài toán này một cách ngắn gọn hơn:

$$
\min\{c^Tx : Ax = b \ge 0,~ x\ge 0\}.
$$

Trong đó, $x=(x_i)\in\mathbf R^n$ là các biến quyết định, $b=(b_j)\in\mathbf R^m$ và $A=(a_{ji})\in\mathbf R^{m\times n}$ là các hằng số xuất hiện trong ràng buộc. Kích thước của bài toán quy hoạch tuyến tính là số lượng biến quyết định và số lượng ràng buộc của nó.

???+ tip "Bất đẳng thức vectơ"
    Trong bài viết này sẽ nhiều lần xuất hiện các bất đẳng thức vectơ như $b \ge 0$. Tổng quát, đối với hai vectơ $x,y\in\mathbf R^n$, bất đẳng thức $x\le y$ có nghĩa là $\forall i(x_i\le y_i)$, tức là so sánh theo nghĩa số thực trên từng chiều. Quan hệ này là một [quan hệ thứ tự bộ phận](./order-theory.md#quan-hệ-hai-ngôi) trên không gian vectơ, nghĩa là tồn tại trường hợp hai vectơ không thể so sánh được với nhau.

Việc chọn dạng chuẩn chỉ nhằm thuận tiện cho trình bày chứ không có gì đặc biệt, bởi mọi bài toán quy hoạch tuyến tính đều có thể viết tương đương dưới một trong sáu dạng sau:

$$
\begin{aligned}
&\min\{c^Tx : Ax = b,~ x\ge 0\},\\
&\min\{c^Tx : Ax \ge b\},\\
&\min\{c^Tx : Ax \ge b,~ x\ge 0\},\\
&\max\{c^Tx : Ax = b,~ x\ge 0\}, \\
&\max\{c^Tx : Ax \le b\},\\
&\max\{c^Tx : Ax \le b,~ x\ge 0\}.\\
\end{aligned}
$$

Các phép biến đổi sau đây có thể đưa mọi bài toán quy hoạch tuyến tính về dạng tương đương thuộc một trong sáu dạng trên:

1.  Bằng cách thêm dấu âm, tức là đổi $c$ thành $-c$, có thể chuyển đổi qua lại giữa bài toán tối đa hóa và bài toán tối thiểu hóa.
2.  Bằng cách thêm dấu âm, tức là thay $a_j^Tx \lesseqqgtr b_j$ thành $-a_j^Tx \gtreqqless -b_j$, có thể chuyển đổi qua lại giữa hai chiều của ràng buộc bất đẳng thức, hoặc biến hằng số vế phải của ràng buộc đẳng thức thành số không âm.
3.  Mọi ràng buộc đẳng thức $a_j^Tx = b_j$ đều có thể thay thế bằng hai ràng buộc bất đẳng thức ngược chiều nhau là $a_j^Tx \ge b_j$ và $a_j^Tx \le b_j$.
4.  Mọi ràng buộc bất đẳng thức $a_j^Tx \le(\ge) b_j$ đều có thể chuyển thành ràng buộc đẳng thức $a_j^Tx +(-) s_j = b_j$ cùng với ràng buộc không âm tương ứng $s_j\ge 0$ bằng cách thêm biến bù không âm $s_j$.
5.  Nếu một biến quyết định $x_i$ nào đó không có ràng buộc không âm, ta có thể thay thế nó bằng hiệu của hai biến không âm, tức là $x_i = x^+_i - x^-_i$ với $x^+_i,x^-_i \ge 0$.

Kích thước của bài toán quy hoạch tuyến tính thu được qua các phép biến đổi này không vượt quá hai lần kích thước bài toán ban đầu, hơn nữa nghiệm khả thi và nghiệm tối ưu của các bài toán này rất dễ chuyển đổi qua lại cho nhau. Vì vậy, với một bài toán quy hoạch tuyến tính dạng tổng quát, ta luôn có thể chuyển nó về dạng chuẩn (hoặc một trong sáu dạng nêu trên) trước rồi mới tiến hành giải.

??? example "Ví dụ"
    Xét bài toán quy hoạch tuyến tính
    
    $$
    \begin{aligned}
    \max\;& 3x_1 - 2x_2 + x_3 \\
    \text{subject to }& 2x_1 + 3x_2 + 4x_3 \ge 1,\\
    & 3x_1 + 4x_2 \le 5,\\
    & 5x_2 - x_3 = -1, \\
    & x_1, x_2 \ge 0.
    \end{aligned}
    $$
    
    Thông qua các phép biến đổi 1, 2 và 3, ta có thể đưa bài toán về dạng $\min\{c^Tx : Ax \ge b\}$, tức là
    
    $$
    \begin{aligned}
    \min\;& -3x_1 + 2x_2 - x_3 \\
    \text{subject to }& 2x_1 + 3x_2 + 4x_3 \ge 1,\\
    & -3x_1 - 4x_2 \ge -5,\\
    & 5x_2 - x_3 \ge -1, \\
    & -5x_2 + x_3 \ge 1, \\
    & x_1 \ge 0,\\
    & x_2 \ge 0.
    \end{aligned}
    $$
    
    Thông qua các phép biến đổi 4 và 5, ta có thể đưa bài toán về dạng $\max\{c^Tx : Ax = b,~ x\ge 0\}$, tức là
    
    $$
    \begin{aligned}
    \max\;& 3x_1 - 2x_2 + x^+_3 - x^-_3 \\
    \text{subject to }& 2x_1 + 3x_2 + 4x^+_3 - 4x^-_3 - x_4 = 1,\\
    & 3x_1 + 4x_2 + x_5 = 5,\\
    & 5x_2 - x^+_3 + x^-_3 = -1, \\
    & x_1, x_2, x^+_3, x^-_3, x_4, x_5 \ge 0.
    \end{aligned}
    $$

### Miền khả thi và nghiệm của bài toán

Tập hợp tất cả các nghiệm khả thi $\mathcal D\subseteq\mathbf R^n$ được gọi là **miền khả thi** (feasible region) của bài toán quy hoạch tuyến tính $P$. Xét về mặt hình học, mỗi ràng buộc bất đẳng thức $a_j^T x \le b_j$ mô tả một nửa không gian $\{x\in\mathbf R^n:a_j^T x \le b_j\}$, mỗi ràng buộc đẳng thức $a^T_jx = b_j$ mô tả một siêu phẳng $\{x\in\mathbf R^n:a_j^Tx=b_j\}$, do đó miền khả thi nhất định là giao của hữu hạn các nửa không gian và siêu phẳng. Trong lĩnh vực tối ưu hóa[^poly-names], hình thể hình học như vậy thường được gọi là **đa diện** (polyhedron) trong $\mathbf R^n$. Đa diện luôn là tập lồi đóng, nhưng chưa chắc bị chặn. Đa diện bị chặn còn được gọi là **đa bào** (polytope). Đa bào có thể xem là sự mở rộng của đa giác trên mặt phẳng lên không gian nhiều chiều, còn đa diện tiếp tục mở rộng nó sang trường hợp có thể không bị chặn.

???+ example "Ví dụ về đa diện"
    Dưới đây liệt kê một số đa diện thường gặp:
    
    1.  Tập rỗng $\varnothing$, còn gọi là **không bào** (nullitope), có số chiều quy ước là $-1$.
    2.  **Không gian con afin** (affine subspace), tức là giao của một số siêu phẳng $\{x\in\mathbf R^n:Ax = b\}$. Nó tương ứng với tập nghiệm của hệ phương trình tuyến tính $Ax = b$: khi hệ phương trình vô nghiệm, nó là tập rỗng; ngược lại, nó luôn có thể viết dưới dạng $x_0+V$, trong đó $x_0\in\mathbf R^n$ và $V\subseteq\mathbf R^n$ là không gian con tuyến tính có số chiều $n-\operatorname{rank}A$. Đặc biệt, siêu phẳng cũng là không gian con afin.
    3.  **Nón đa diện** (polyhedral cone), tức là tập hợp tất cả các tổ hợp tuyến tính không âm $\{\sum_i\alpha_ix_i:\alpha_i\ge 0\}$ của hữu hạn điểm $\{x_i\}$ trong không gian. Đó là một nón lồi có đỉnh đặt tại gốc tọa độ. Một cách tương đương, nó có thể xem là đa diện được bao bởi một số siêu phẳng đi qua gốc tọa độ, tức là $\{x\in\mathbf R^n : Ax\le 0\}$. Đặc biệt, nửa không gian cũng là nón đa diện.
    4.  Đa bào, tức là đa diện bị chặn. Đặc biệt, các đa bào $-1$, $0$, $1$, $2$, $3$ chiều chính là tập rỗng, điểm, đoạn thẳng, đa giác và đa diện (theo nghĩa thông thường). Một tập hợp là đa bào khi và chỉ khi nó là bao lồi $\{\sum_i\alpha_ix_i:\alpha_i\ge 0,~\sum_i\alpha_i=1\}$ của hữu hạn điểm $\{x_i\}$. Một đa bào $k$ chiều được sinh bởi bao lồi của ít nhất $k+1$ điểm.
    5.  **Đơn hình** (simplex), tức là đa bào $k$ chiều được sinh bởi đúng $k+1$ điểm. Đây là đa bào $k$ chiều đơn giản nhất. Đặc biệt, các đơn hình $-1$, $0$, $1$, $2$, $3$ chiều lần lượt là tập rỗng, điểm, đoạn thẳng, tam giác và tứ diện. Ví dụ đơn giản nhất của đơn hình $k$ chiều chính là $\{x\in\mathbf R^{k+1}:x_i\ge 0,~\sum_ix_i=1\}$. Thực chất, mọi đơn hình $k$ chiều đều có thể đưa về trường hợp đặc biệt này thông qua phép biến đổi afin (tức phép tịnh tiến và phép co giãn). Cần lưu ý rằng phương pháp đơn hình không thực sự chạy trên một đơn hình.
    
    Mọi đa diện đều có thể xem là [tổng Minkowski](../geometry/convex-hull.md#tổng-minkowski) của một nón đa diện và một đa bào: thành phần thứ nhất mô tả phần không bị chặn của đa diện, còn thành phần thứ hai mô tả hình dạng phần bị chặn của đa diện. Nón đa diện này là duy nhất: nón đa diện thu được khi phân tích đa diện $\{x\in\mathbf R^n:Ax\le b\}$ nhất định là $\{x\in\mathbf R^n:Ax\le 0\}$.

Nghiệm của bài toán quy hoạch tuyến tính gắn bó chặt chẽ với cấu trúc của đa diện. Với đa diện $\mathcal D\subseteq\mathbf R^n$ và vectơ $c\in\mathbf R^n\setminus\{0\}$, xét bài toán quy hoạch tuyến tính $P$ sau (trường hợp cực tiểu hóa có thể bàn luận tương tự):

$$
\max\{c^Tx:x\in\mathcal D\}.
$$

Xét về mặt hình học, điều này tương đương với việc tịnh tiến siêu phẳng $H:c^Tx = z$ theo hướng vectơ $c$ sao cho $z$ lớn nhất có thể, với điều kiện siêu phẳng $H$ và miền khả thi $\mathcal{D}$ có ít nhất một giao điểm. Có ba khả năng xảy ra:

-   Miền khả thi $\mathcal D$ là tập rỗng. Điều này cho thấy bài toán $P$ không có nghiệm khả thi, một số ràng buộc của nó mâu thuẫn với nhau. Khi đó, bài toán $P$ được gọi là **không khả thi** (infeasible), và giá trị tối ưu của nó được quy ước là $-\infty$.

-   Miền khả thi $\mathcal D$ khác rỗng, nhưng chứa một tia có vectơ chỉ phương $d$ thỏa mãn $c^Td>0$, tức là tồn tại $x_0\in\mathbf R^n$ sao cho $x_0+td\in\mathcal D$ đúng với mọi $t\ge 0$. Vì ta có thể liên tục tịnh tiến siêu phẳng $H$ theo hướng vectơ $c$, và trong quá trình tịnh tiến đó tập $H\cap\mathcal D$ luôn chứa ít nhất một điểm thuộc tia này nên chắc chắn khác rỗng, hàm mục tiêu $c^Tx = c^Tx_0 + tc^Td$ có thể nhận giá trị lớn tùy ý. Khi đó, bài toán $P$ được gọi là **không bị chặn** (unbounded), và giá trị tối ưu của nó được quy ước là $+\infty$.

-   Miền khả thi $\mathcal D$ khác rỗng và không chứa bất kỳ tia nào như vậy. Khi đó, bài toán $P$ được gọi là **bị chặn** (bounded). Ký hiệu $z^*\in\mathbf R$ là giá trị tối ưu của bài toán $P$. Siêu phẳng $H^*:c^Tx = z^*$ nằm ở một vị trí tới hạn: nó giao với đa diện $\mathcal D$, và $\mathcal D$ nằm hoàn toàn trong nửa không gian $\{x:c^Tx\le z^*\}$. Siêu phẳng như vậy được gọi là một **siêu phẳng tựa** (supporting hyperplane) của đa diện $\mathcal D$. Tập nghiệm tối ưu của bài toán $P$ chính là $H^*\cap\mathcal D$. Là giao của siêu phẳng tựa và đa diện, tập $H^*\cap\mathcal D$ nhất định là một đa diện và nằm trên biên của $\mathcal D$. Nó được gọi là một **mặt** (face) của đa diện $\mathcal D$. Nói một cách hình ảnh, đa diện được bao bởi các mặt này. Ngoài các mặt được tạo thành từ giao của siêu phẳng tựa và đa diện, nói chung đa diện còn có hai mặt nữa: tập rỗng và chính đa diện đó. Tất cả các mặt của đa diện dưới quan hệ bao hàm tập hợp tạo thành cấu trúc [dàn](../math/order-theory.md#tập-có-hướng-và-dàn) (lattice).

    Số chiều của một mặt của đa diện $d$ chiều nhất định là một số nguyên nằm giữa $-1$ và $d$. Mặt có số chiều $0$ (tức là một điểm) được gọi là **đỉnh** (vertex) hoặc **điểm góc** (corner point) của đa diện $\mathcal D$, mặt có số chiều $1$ được gọi là **cạnh** (edge) của đa diện $\mathcal D$, còn mặt có số chiều $d-1$ được gọi là **mặt cực đại** (facet) của đa diện $\mathcal D$. Tuy nhiên, không phải mọi đa diện đều có đỉnh. Vì mặt của một mặt của đa diện vẫn là mặt của đa diện, và chỉ có không gian con afin mới không có mặt khác rỗng nhỏ hơn ngặt, nên mọi mặt cực tiểu của đa diện $\mathcal D$ đều là không gian con afin. Hơn nữa, các mặt cực tiểu của cùng một đa diện có cùng số chiều; đặc biệt, số chiều các mặt cực tiểu của đa diện $\mathcal D=\{x\in\mathbf R^n:Ax\le b\}$ là $n-\operatorname{rank}A$.

    Vì các mặt của đa diện chính là tập nghiệm của các bài toán quy hoạch tuyến tính bị chặn, nên ta cần làm rõ cách xác định phương trình các mặt của đa diện. Giả sử đa diện $\mathcal D$ được mô tả bởi một số ràng buộc $a_j^Tx \lesseqqgtr b_j$, và $F$ là một mặt của $\mathcal D$. Nếu một ràng buộc nào đó đạt dấu bằng tại mọi $x\in F$, thì ta nói ràng buộc đó **chặt** (tight) trên mặt $F$. Các điểm trên mặt $F$ hiển nhiên thỏa mãn hệ phương trình thu được khi cho các ràng buộc chặt này đạt dấu bằng, và giao của không gian con afin xác định bởi hệ phương trình này với đa diện $\mathcal D$ chính là mặt $F$. Ngược lại, chọn tùy ý một tập con các ràng buộc của đa diện $\mathcal D$, cho các ràng buộc đó đạt dấu bằng, lập hệ và giải ra không gian con afin rồi lấy giao với đa diện thì sẽ thu được một mặt của $\mathcal D$. Hơn nữa, chọn càng nhiều ràng buộc chặt thì mặt thu được (theo nghĩa bao hàm) càng nhỏ.

    Đặc biệt, ma trận hệ số $\begin{pmatrix}A\\ I\end{pmatrix}$ của miền khả thi $\mathcal D=\{x\in\mathbf R^n:Ax=b,~x\ge 0\}$ ở dạng chuẩn của quy hoạch tuyến tính có hạng bằng $n$, do đó các mặt cực tiểu của nó chính là các đỉnh của nó. Nói cách khác, nếu bài toán bị chặn thì nghiệm tối ưu của nó luôn có thể chọn là một đỉnh nào đó. Hơn nữa, đỉnh này có thể thu được bằng cách chọn $n$ ràng buộc chặt độc lập tuyến tính và giải hệ phương trình tương ứng. Đây chính là điểm thuận tiện của dạng chuẩn quy hoạch tuyến tính.

???+ example "Ví dụ"
    Trong hình dưới đây, $\mathcal D$ là miền khả thi. Khi vectơ hệ số trong hàm mục tiêu là $c_1,c_2,c_3$, chúng lần lượt tương ứng với ba trường hợp: nghiệm tối ưu duy nhất, vô số nghiệm tối ưu và không bị chặn. Với hai trường hợp đầu, đường thẳng màu đỏ nét liền đậm tương ứng chính là (một trong các) siêu phẳng tựa ứng với tập nghiệm, và tập nghiệm tối ưu lần lượt là đỉnh $B$ và cạnh $\overline{CD}$ của đa diện $\mathcal D$. Với trường hợp thứ ba, vì miền khả thi $\mathcal D$ chứa tia có hướng $c_3$, nên siêu phẳng có vectơ pháp tuyến $c_3$ có thể liên tục dịch chuyển theo hướng $c_3$, do đó bài toán không bị chặn.
    
    ![](./images/lp-feasible.svg)

Những thảo luận trên đã bỏ qua trường hợp $c=0$. Khi đó, bài toán quy hoạch tuyến tính hiển nhiên không thể không bị chặn, nên hoặc bản thân bài toán không khả thi, hoặc giá trị tối ưu bằng $0$ và tập nghiệm tối ưu chính là $\mathcal D$. Dạng quy hoạch tuyến tính đặc biệt này còn được gọi là **quy hoạch tuyến tính kiểm tra tính khả thi** (feasibility linear programming).

Cần lưu ý rằng các bài toán như xác định bài toán quy hoạch tuyến tính có khả thi hay không, có bị chặn hay không, và tìm nghiệm khả thi của hệ bất đẳng thức đều có độ khó tương đương với chính việc giải bài toán quy hoạch tuyến tính[^reducible]. Chẳng hạn, phần chứng minh định lý đối ngẫu mạnh dưới đây cho thấy giải một bài toán quy hoạch tuyến tính bị chặn tương đương với việc tìm một nghiệm khả thi của một hệ bất đẳng thức. Vì vậy, để thực hiện các tác vụ như kiểm tra hệ bất đẳng thức có nghiệm hay hệ phương trình có nghiệm không âm hay không, cách hiệu quả nhất chính là giải bài toán quy hoạch tuyến tính kiểm tra tính khả thi tương ứng[^other-methods].

Ngoài ra, nếu một ràng buộc của bài toán quy hoạch tuyến tính không chặt trên bất kỳ mặt nào của miền khả thi, thì ràng buộc đó được gọi là **dư thừa** (redundant). Trong ví dụ về người thợ làm đồ ăn sáng ở đầu bài, ràng buộc về thời gian làm việc chính là một ràng buộc dư thừa. Bài toán xác định xem một bất đẳng thức $a_j^Tx\le b_j$ trong hệ bất đẳng thức cho trước có dư thừa hay không có thể giải quyết bằng cách giải bài toán quy hoạch tuyến tính $\max\{a_j^Tx:x\in\mathcal D\}$ rồi so sánh kết quả với $b_j$.

## Các thuật toán phổ biến

Trong lập trình thi đấu, hiếm khi có bài toán chỉ giải được bằng thuật toán quy hoạch tuyến tính. Đa số các bài tập có thể giải bằng phương pháp quy hoạch tuyến tính thường cũng có thể giải bằng các thuật toán chuyên biệt và hiệu quả hơn như luồng trên mạng.

Các thuật toán phổ biến để giải bài toán quy hoạch tuyến tính gồm:

-   [Phương pháp đơn hình](./simplex.md)
-   Phương pháp ellipsoid
-   Phương pháp điểm trong (interior-point method)

Mặc dù độ phức tạp trong trường hợp xấu nhất của phương pháp đơn hình là hàm mũ, còn độ phức tạp của phương pháp điểm trong là đa thức, nhưng cả hai lớp thuật toán này đều hoạt động rất xuất sắc trong hầu hết các bài toán thực tế. Ngược lại, tuy độ phức tạp lý thuyết của phương pháp ellipsoid ở mức đa thức, nhưng thông thường nó chạy khá chậm và không thực dụng.

Hiện nay vẫn chưa rõ liệu bài toán quy hoạch tuyến tính có tồn tại thuật toán với độ phức tạp đa thức mạnh hay không.

## Bài toán đối ngẫu

Mỗi bài toán quy hoạch tuyến tính đều tương ứng với một bài toán đối ngẫu. Nghiệm của bài toán gốc và bài toán đối ngẫu có mối liên hệ chặt chẽ với nhau. Thông qua bài toán đối ngẫu, ta không chỉ hiểu sâu hơn về cấu trúc bài toán mà thường còn có thể nâng cao hiệu quả giải bài toán gốc.

Đối với bài toán quy hoạch tuyến tính $P$ (các biến chữ thường liên quan đều là vectơ)

$$
\begin{aligned}
\min_{x_1,x_2,x_3}\;& c_1^Tx_1 + c_2^Tx_2 + c_3^Tx_3 \\
\text{subject to }& A_{11}x_1 + A_{12}x_2 + A_{13}x_3 \ge b_1,\\
& A_{21}x_1 + A_{22}x_2 + A_{23}x_3 = b_2,\\
& A_{31}x_1 + A_{32}x_2 + A_{33}x_3 \le b_3,\\
& x_1\ge 0,~ x_3\le 0,
\end{aligned}
$$

bài toán đối ngẫu $D$ của nó là bài toán quy hoạch tuyến tính

$$
\begin{aligned}
\max_{y_1,y_2,y_3}\;&b_1^Ty_1+b_2^Ty_2+b_3^Ty_3 \\
\text{subject to }&A_{11}^Ty_1 + A_{21}^Ty_2 + A_{31}^Ty_3\le c_1,\\
&A_{12}^Ty_1 + A_{22}^Ty_2 + A_{32}^Ty_3 = c_2,\\
&A_{13}^Ty_1 + A_{23}^Ty_2 + A_{33}^Ty_3 \ge c_3,\\
&y_1\ge 0,~ y_3\le 0.
\end{aligned}
$$

Trong đó, các biến quyết định $y_1,y_2,y_3$ của bài toán đối ngẫu lần lượt là các nhân tử Lagrange ứng với ba loại ràng buộc của bài toán gốc; ngược lại, các biến quyết định $x_1,x_2,x_3$ của bài toán gốc cũng lần lượt là các nhân tử Lagrange ứng với ba loại ràng buộc của bài toán đối ngẫu. Dễ dàng kiểm chứng rằng bài toán đối ngẫu của bài toán đối ngẫu chính là bài toán gốc.

Quan hệ tương ứng giữa bài toán gốc $P$ và bài toán đối ngẫu $D$ như sau:

|    Bài toán cực tiểu hóa    |     Bài toán cực đại hóa    |
| :-------------------------: | :-------------------------: |
| Ràng buộc lớn hơn hoặc bằng |        Biến không âm        |
| Ràng buộc nhỏ hơn hoặc bằng |       Biến không dương      |
|     Ràng buộc đẳng thức     |     Biến không ràng buộc    |
|        Biến không âm        | Ràng buộc nhỏ hơn hoặc bằng |
|       Biến không dương      | Ràng buộc lớn hơn hoặc bằng |
|     Biến không ràng buộc    |     Ràng buộc đẳng thức     |
|      Hệ số hàm mục tiêu     |  Hằng số vế phải ràng buộc  |
|  Hằng số vế phải ràng buộc  |      Hệ số hàm mục tiêu     |

Đặc biệt, bài toán đối ngẫu của bài toán quy hoạch tuyến tính dạng chuẩn

$$
\min\{c^Tx:Ax=b,~x\ge 0\}
$$

là

$$
\max\{b^Ty:A^Ty\le c\}.
$$

### Nguyên lý đối ngẫu

Bài toán gốc và bài toán đối ngẫu không chỉ đối xứng nhau về mặt hình thức, mà nghiệm của chúng cũng liên hệ mật thiết với nhau. Điều này được gọi là **nguyên lý đối ngẫu** (duality principle). Để thuận tiện cho việc trình bày, khi phát biểu và chứng minh các định lý trong mục này, ta sẽ sử dụng bài toán gốc ở dạng chuẩn.

Trước hết, **định lý đối ngẫu yếu** (weak duality theorem) chỉ ra rằng giá trị lớn nhất của bài toán đối ngẫu không vượt quá giá trị nhỏ nhất của bài toán gốc.

???+ note "Định lý đối ngẫu yếu"
    Với mọi $A\in\mathbf R^{m\times n}$, $b\in\mathbf R^m$ và $c\in\mathbf R^n$, ta luôn có
    
    $$
    \max\{b^Ty:A^Ty\le c\} \le \min\{c^Tx:Ax=b,~x\ge 0\}.
    $$

??? note "Chứng minh"
    Nếu một trong hai bài toán gốc hoặc bài toán đối ngẫu không khả thi, thì bất đẳng thức này hiển nhiên đúng. Giả sử cả hai bài toán đều khả thi. Khi đó, với mọi $x$ và $y$ khả thi, ta đều có
    
    $$
    b^Ty = x^TA^Ty \le x^Tc.
    $$
    
    Do đó, lấy cực trị ở hai vế, ta thu được định lý đối ngẫu yếu.

Để thảo luận sâu hơn về mối quan hệ giữa nghiệm của bài toán gốc và bài toán đối ngẫu, ta còn cần đến bổ đề Farkas (và các biến thể của nó). Nó đưa ra điều kiện cần và đủ để một hệ phương trình tuyến tính tồn tại nghiệm không âm.

???+ note "Bổ đề Farkas"
    Với $A\in\mathbf R^{m\times n}$ và $b\in\mathbf R^m$, đúng một trong hai trường hợp sau xảy ra:
    
    1.  Tồn tại $x\in\mathbf R^n$ sao cho $Ax=b$ và $x\ge 0$;
    2.  Tồn tại $y\in\mathbf R^m$ sao cho $A^T y\ge 0$ và $b^Ty<0$.

??? note "Chứng minh"
    Nếu cả hai trường hợp cùng xảy ra, thì ta có $0\le (A^Ty)^Tx = y^T(Ax) = b^Ty<0$, vô lý. Vậy nhiều nhất chỉ có một trường hợp xảy ra. Tiếp theo ta chứng minh có ít nhất một trường hợp xảy ra. Ký hiệu $C=\{Ax:x\ge 0\}$ là nón đa diện sinh bởi các vectơ cột của $A$. Nếu $b\in C$, thì trường hợp 1 xảy ra; ngược lại, ta cần chứng minh trường hợp 2 xảy ra. Vì nón đa diện $C$ cũng có thể viết thành giao của hữu hạn các nửa không gian đi qua gốc tọa độ nên nó là tập lồi đóng. Lại vì $b\notin C$, theo định lý tách siêu phẳng, tồn tại $y\in\mathbf R^m$ và $\alpha\in\mathbf R$ sao cho $b^Ty<\alpha$, đồng thời với mọi $z\in C$ đều có $z^Ty>\alpha$. Vì $0\in C$, nên $\alpha<0$, suy ra $b^Ty<0$. Lại vì với mọi $x\ge 0$ và $t>0$ đều có $t(A^Ty)^Tx>\alpha$, cho $t\to+\infty$ ta suy ra $(A^Ty)^Tx\ge 0$ đúng với mọi $x\ge 0$, tức là $A^Ty\ge 0$. Đây chính là trường hợp 2.

Xét về mặt hình học, trường hợp 1 nói rằng điểm $b$ nằm trong nón đa diện $C$ sinh bởi các vectơ cột của $A$; còn trường hợp 2 nói rằng tồn tại siêu phẳng $H:y^Tx = 0$ đi qua gốc tọa độ với vectơ pháp tuyến $y$ tách ngặt điểm $b$ và nón đa diện $C$. Do đó, bổ đề Farkas tương đương với một dạng của [định lý tách siêu phẳng](https://en.wikipedia.org/wiki/Hyperplane_separation_theorem).

Sử dụng bổ đề Farkas, ta có thể thu được cách xác định tính không bị chặn của bài toán gốc dựa trên tính khả thi của bài toán gốc và bài toán đối ngẫu.

???+ note "Hệ quả"
    Bài toán quy hoạch tuyến tính không bị chặn khi và chỉ khi nó khả thi và bài toán đối ngẫu của nó không khả thi.

??? note "Chứng minh"
    Ta vẫn xét bài toán gốc ở dạng chuẩn làm ví dụ. Đối với bài toán quy hoạch tuyến tính dạng tổng quát, chỉ cần đưa nó về dạng chuẩn trước là được, vì các phép biến đổi nêu ở [phần trước](#dạng-chuẩn) không làm thay đổi tính khả thi và tính bị chặn của bài toán cũng như bài toán đối ngẫu của nó.
    
    Một mặt, nếu bài toán gốc không bị chặn thì hiển nhiên nó khả thi và giá trị tối ưu của nó là $-\infty$. Khi đó, bài toán đối ngẫu nhất định không khả thi, nếu không thì giá trị tối ưu của nó sẽ không nhỏ hơn một số thực nào đó, mâu thuẫn với định lý đối ngẫu yếu.
    
    Mặt khác, giả sử bài toán gốc khả thi và bài toán đối ngẫu không khả thi. Viết các biến tự do trong ràng buộc $A^Ty\le c$ thành hiệu của hai biến không âm $y=y^+-y^-$, và thêm biến bù không âm $s$, ràng buộc đó tương đương với $Mz=c$ và $z\ge 0$, trong đó $M=(A^T,-A^T,I)$ và $z=(y^+,y^-,s)$. Vì $M^Td=(Ad,-Ad,d)$, nên áp dụng bổ đề Farkas cho $M$ và $c$ ta suy ra hoặc tồn tại $y$ sao cho $A^Ty\le c$, hoặc tồn tại $d\ge 0$ sao cho $Ad=0$ và $c^Td<0$, chỉ một trong hai điều này xảy ra. Theo giả thiết, điều thứ hai xảy ra. Khi đó, lấy một nghiệm khả thi bất kỳ $x_0$ của bài toán gốc, ta có $A(x_0+td)=b$ và $x_0+td\ge 0$ đúng với mọi $t\ge 0$, trong khi $c^T(x_0+td)=c^Tx_0+tc^Td\to-\infty~(t\to+\infty)$. Điều này chứng tỏ bài toán gốc không bị chặn.

Kết hợp định lý đối ngẫu yếu và hệ quả này, trạng thái nghiệm của bài toán gốc và bài toán đối ngẫu chỉ có thể rơi vào bốn trường hợp sau:

1.  Cả bài toán gốc và bài toán đối ngẫu đều không khả thi, tức là $-\infty\le+\infty$;
2.  Bài toán gốc không khả thi, bài toán đối ngẫu không bị chặn, tức là $+\infty\le+\infty$;
3.  Bài toán gốc không bị chặn, bài toán đối ngẫu không khả thi, tức là $-\infty\le-\infty$;
4.  Cả bài toán gốc và bài toán đối ngẫu đều bị chặn.

Đối với trường hợp thứ tư nêu trên, ta có một kết luận mạnh hơn: giá trị tối ưu của bài toán gốc và bài toán đối ngẫu bằng nhau. Gộp ba trường hợp sau lại, ta thu được **định lý đối ngẫu mạnh** (strong duality theorem): chỉ cần một trong hai bài toán gốc hoặc đối ngẫu khả thi, thì giá trị tối ưu của chúng chắc chắn bằng nhau.

???+ note "Định lý đối ngẫu mạnh"
    Với mọi $A\in\mathbf R^{m\times n}$, $b\in\mathbf R^m$ và $c\in\mathbf R^n$, ta đều có
    
    $$
    \max\{b^Ty:A^Ty\le c\} = \min\{c^Tx:Ax=b,~x\ge 0\}.
    $$
    
    miễn là một trong hai tập hợp khác rỗng.

??? note "Chứng minh"
    Trong các thảo luận trước, trường hợp duy nhất chưa xác định được giá trị tối ưu là khi cả bài toán gốc và bài toán đối ngẫu đều khả thi. Khi đó, xét bài toán quy hoạch tuyến tính kiểm tra tính khả thi $Q$ sau:
    
    $$
    \max\{0:c^Tx \le b^Ty,~Ax=b,~x\ge 0,~A^Ty\le c\}.
    $$
    
    Nếu bài toán $Q$ có nghiệm khả thi $(x^*,y^*)\in\mathbf R^n\times\mathbf R^m$, thì theo định lý đối ngẫu yếu và tính tối ưu, ta có
    
    $$
    b^Ty^* \le \max\{b^Ty:A^Ty\le c\} \le \min\{c^Tx:Ax=b,~x\ge 0\} \le c^Tx^*,
    $$
    
    nhưng $c^Tx^*\le b^Ty^*$, nên tất cả các bất đẳng thức trên đều phải đạt dấu bằng; điều đó có nghĩa là không chỉ đối ngẫu mạnh đúng, mà $x^*$ và $y^*$ còn lần lượt là nghiệm tối ưu của bài toán gốc và bài toán đối ngẫu.
    
    Do đó, ta chỉ cần chứng minh bài toán $Q$ khả thi. Giả sử ngược lại. Tương tự chứng minh hệ quả trên, ta có thể xét bài toán đối ngẫu $DQ$ của bài toán $Q$:
    
    $$
    \min\{c^T\mu - b^T\lambda : ct - A^T\lambda \ge 0,~ -bt + A\mu = 0,~t\ge 0,~\mu\ge 0\}.
    $$
    
    Vì $(t,\lambda,\mu)=(0,0,0)$ là một nghiệm khả thi của bài toán đối ngẫu $DQ$, nên theo hệ quả trên, việc bài toán $Q$ không khả thi có nghĩa là bài toán đối ngẫu $DQ$ không bị chặn, tức là tồn tại một bộ $(t^*,\lambda^*,\mu^*)$ sao cho
    
    $$
    c^T\mu^* - b^T\lambda^* <0,~ ct^* - A^T\lambda^* \ge 0,~ -bt^* + A\mu^* = 0,~t^*\ge 0,~\mu^*\ge 0.
    $$
    
    Khi đó, nếu $t^*>0$, thì các bất đẳng thức này thực chất chỉ ra $(x,y)=(\mu^*/t^*,\lambda^*/t^*)$ là một nghiệm khả thi của bài toán ban đầu, mâu thuẫn với giả thiết. Vậy chỉ có thể có $t^*=0$. Điều này suy ra
    
    $$
    c^T\mu^* < b^T\lambda^*,~ A^T\lambda^*\le 0,~ A\mu^*=0,~\mu^*\ge 0.
    $$
    
    Tuy nhiên, vì đã giả thiết cả bài toán gốc và bài toán đối ngẫu trong định lý đều khả thi, tức là tồn tại $(x_0,y_0)$ sao cho
    
    $$
    Ax_0 = b,~ x_0\ge 0,~ A^Ty_0\le c
    $$
    
    đúng, nên ta có
    
    $$
    0 = (A\mu^*)^Ty_0 = (A^Ty_0)^T\mu^* \le c^T\mu^* < b^T\lambda^* = x_0^TA^T\lambda^* \le 0.
    $$
    
    Điều này rõ ràng mâu thuẫn. Mâu thuẫn này chứng tỏ bài toán $Q$ khả thi, từ đó suy ra đối ngẫu mạnh đúng.

Từ quá trình chứng minh định lý đối ngẫu mạnh còn thu được hệ quả sau:

???+ note "Hệ quả"
    Giả sử một cặp nghiệm khả thi $x^*$ và $y^*$ của bài toán gốc và bài toán đối ngẫu thỏa mãn tính đối ngẫu mạnh, tức là $c^Tx^* = b^Ty^*$. Khi đó, chúng cũng lần lượt là nghiệm tối ưu của bài toán gốc và bài toán đối ngẫu.

Định lý đối ngẫu mạnh chỉ ra rằng, đối với một bài toán quy hoạch tuyến tính khả thi, ta chỉ cần giải bài toán đối ngẫu của nó là có thể thu được giá trị tối ưu của bài toán gốc.

### Điều kiện bù lỏng

Giống như các bài toán tối ưu hóa khác, điều kiện bù lỏng là một phần trong các điều kiện tối ưu của bài toán quy hoạch tuyến tính. Hơn nữa, vì hàm mục tiêu là tuyến tính nên đối với bài toán quy hoạch tuyến tính, điều kiện bù lỏng là điều kiện cần và đủ để nghiệm khả thi trở thành nghiệm tối ưu.

Cái gọi là điều kiện **bù lỏng** (complementary slackness) có nghĩa là chỉ khi ràng buộc trong bài toán gốc (hoặc bài toán đối ngẫu) đạt dấu bằng (tức ràng buộc đó chặt), thì biến tương ứng với nó trong bài toán đối ngẫu (hoặc bài toán gốc) mới có thể nhận giá trị khác không. Nếu coi việc biến nhận giá trị khác không cũng là một ràng buộc bị lỏng, thì điều này tương đương với việc nói rằng: biến và ràng buộc tương ứng với nhau trong bài toán gốc và bài toán đối ngẫu không thể đồng thời bị lỏng. Vì vậy, điều kiện này được gọi là điều kiện bù lỏng.

Lấy bài toán quy hoạch tuyến tính dạng chuẩn làm ví dụ, kết luận sau đây đúng:

???+ note "Định lý"
    Giả sử $x^*$ và $y^*$ lần lượt là nghiệm khả thi của bài toán gốc $\min\{c^Tx:Ax=b,~x\ge 0\}$ và bài toán đối ngẫu $\max\{b^Ty:A^Ty\le c\}$. Khi đó, $x^*$ và $y^*$ lần lượt là nghiệm tối ưu của bài toán gốc và bài toán đối ngẫu khi và chỉ khi điều kiện bù lỏng thỏa mãn, tức là
    
    $$
    (x^*)^T(A^Ty^*-c) = 0.
    $$

??? note "Chứng minh"
    Vì $x^*$ và $y^*$ đều là nghiệm khả thi, nên ta có
    
    $$
    b^Ty^* - c^Tx^* = (x^*)^T(A^T y^* - c).
    $$
    
    Do đó, điều kiện bù lỏng thỏa mãn khi và chỉ khi $b^Ty^* = c^Tx^*$. Theo hệ quả của định lý đối ngẫu mạnh, điều kiện này thỏa mãn khi và chỉ khi $x^*$ và $y^*$ lần lượt là nghiệm tối ưu của bài toán gốc và bài toán đối ngẫu.

Dạng chuẩn có thể hơi quá đặc biệt. Dạng tổng quát hơn một chút của định lý này như sau:

???+ note "Định lý"
    Giả sử $x^*$ và $y^*$ lần lượt là nghiệm khả thi của bài toán gốc $\min\{c^Tx:Ax\ge b,~x\ge 0\}$ và bài toán đối ngẫu $\max\{b^Ty:A^Ty\le c,~y\ge 0\}$. Khi đó, $x^*$ và $y^*$ lần lượt là nghiệm tối ưu của bài toán gốc và bài toán đối ngẫu khi và chỉ khi điều kiện bù lỏng thỏa mãn, tức là
    
    $$
    (x^*)^T(A^Ty^*-c) = (y^*)^T(Ax^*-b) = 0.
    $$

??? note "Chứng minh"
    Chứng minh về cơ bản giống như trên, chỉ khác là lần này viết hiệu hai giá trị thành
    
    $$
    b^Ty^* - c^Tx^* = (x^*)^T(A^T y^* - c) - (y^*)^T(Ax^*-b).
    $$

Điều kiện bù lỏng cung cấp một điều kiện đơn giản để kiểm tra tính tối ưu của các nghiệm khả thi trong bài toán quy hoạch tuyến tính.

### Phương pháp gốc‑đối ngẫu

Bài toán đối ngẫu có thể hỗ trợ việc giải bài toán gốc. Khi giải bài toán quy hoạch tuyến tính, một phương pháp thường được sử dụng là **phương pháp gốc‑đối ngẫu** (primal-dual method). Nó giải một loạt bài toán phụ tương đối đơn giản để từng bước cải thiện nghiệm của bài toán đối ngẫu, từ đó thu được nghiệm tối ưu của bài toán gốc.

Đối với bài toán gốc dạng chuẩn

$$
(P)\qquad\min\{c^Tx : Ax=b\ge 0,~ x\ge 0\}
$$

và bài toán đối ngẫu của nó

$$
(D)\qquad\max\{b^Ty : A^Ty\le c\},
$$

mục trước đã chỉ ra rằng, để tìm nghiệm tối ưu của chúng, ta chỉ cần tìm một cặp nghiệm khả thi của bài toán $(P)$ và $(D)$ sao cho chúng thỏa mãn điều kiện bù lỏng $x^T(A^Ty-c)=0$. Vậy có thể xét quy trình sau:

1.  Xuất phát từ một nghiệm khả thi $y$ của bài toán đối ngẫu $(D)$, tính tập các ràng buộc chặt của bài toán đối ngẫu

    $$
    I = \{i : (A^Ty - c)_i = 0\}.
    $$

2.  Theo điều kiện bù lỏng, nếu tồn tại nghiệm khả thi $x$ của bài toán $(P)$ sao cho $x_i>0$ chỉ xảy ra trên $i\in I$, thì có nghĩa là đã tìm được một cặp nghiệm tối ưu. Do đó, xét bài toán quy hoạch tuyến tính

    $$
    (RP)\qquad
    \begin{aligned}
    \min_{x,s}\;& 1^Ts \\
    \text{subject to } & Ax + s = b, \\
    & x_i \ge 0,~\forall i \in I,\\
    & x_i = 0,~\forall i \notin I,\\
    & s \ge 0.
    \end{aligned}
    $$

3.  Nếu giá trị nhỏ nhất của bài toán $(RP)$ là $0$, thì $x^*$ trong nghiệm tối ưu $(x^*,0)$ chính là nghiệm tối ưu của bài toán gốc $(P)$. Ngược lại, ta có thể tìm nghiệm $\bar y$ của bài toán đối ngẫu $(DRP)$ của nó:

    $$
    (DRP)\qquad
    \begin{aligned}
    \max_{y}\;& b^Ty \\
    \text{subject to }& \sum_{j}a_{ji}y_j \le 0,~\forall i\in I,\\
    & y \le 1.
    \end{aligned}
    $$

    Theo định lý đối ngẫu mạnh, ta biết $b^T\bar y = 1^Ts^*>0$.

4.  Cải thiện nghiệm khả thi của bài toán đối ngẫu $(D)$ dựa vào nghiệm của bài toán $(DRP)$. Đặt $y' = y + \varepsilon \bar y$, trong đó $\varepsilon>0$, thì chắc chắn có $b^Ty' = b^Ty + \varepsilon b^T\bar y > b^Ty$. Do đó, chỉ cần đảm bảo $y'$ vẫn là nghiệm khả thi của bài toán đối ngẫu $(D)$, ta cần chọn giá trị $\varepsilon$ lớn nhất có thể.

    Với $i\in I$, ta có

    $$
    \sum_ja_{ji}y'_j = \sum_ja_{ji}y_j + \varepsilon \sum_ja_{ji}\bar y_j \le c_i,
    $$

    nên các ràng buộc này của bài toán $(D)$ luôn được thỏa mãn.

    Với các ràng buộc còn lại, tức là khi $i\notin I$, chỉ cần chọn

    $$
    \varepsilon = \min\left\{\dfrac{c_i - \sum_{j}a_{ji}y_j}{\sum_{j}a_{ji}\bar y_j}:i\notin I,~\textstyle\sum_{j}a_{ji}\bar y_j>0\right\}
    $$

    là có thể cải thiện nghiệm của bài toán đối ngẫu lớn nhất có thể trong khi vẫn đảm bảo tính khả thi, rồi quay lại bước 1 để tiếp tục lặp. Đặc biệt, nếu tập hợp trong biểu thức trên là tập rỗng, tức là $\varepsilon=+\infty$, thì bài toán đối ngẫu $(D)$ không bị chặn và bài toán gốc $(P)$ không khả thi.

Trong quá trình này, thực chất chỉ có bài toán $(DRP)$ là thực sự cần giải; nó liên hệ với bài toán $(RP)$ thông qua định lý đối ngẫu mạnh. Bài toán $(DRP)$ cung cấp một hướng để cải thiện nghiệm của bài toán đối ngẫu, hơn nữa so với chính bài toán đối ngẫu $(D)$, dạng của bài toán $(DRP)$ đơn giản hơn nhiều. Bài toán $(DRP)$ luôn khả thi ($y=0$ là một nghiệm khả thi), còn ràng buộc $y\le 1$ chỉ là một điều kiện chuẩn hóa giúp đảm bảo bài toán $(DRP)$ bị chặn.

Trong lập trình thi đấu, phương pháp gốc‑đối ngẫu được ứng dụng rộng rãi cho nhiều bài toán tối ưu tổ hợp. Chẳng hạn như [thuật toán Hungary](../graph/graph-matching/bigraph-weight-match.md#hungarian-algorithm-kuhnmunkres-algorithm) cho bài toán cặp ghép cực đại có trọng số trên đồ thị hai phía, [thuật toán triệt tiêu chu trình âm](../graph/flow/min-cost.md) và [thuật toán SSP (thuật toán gốc‑đối ngẫu)](../graph/flow/min-cost.md#thuật-toán-ssp) cho luồng cực đại chi phí cực tiểu, [thuật toán Dijkstra](../graph/shortest-path.md#thuật-toán-dijkstra) cho đường đi ngắn nhất, [thuật toán đường tăng luồng Ford–Fulkerson](../graph/flow/max-flow.md#tăng-luồng-fordfulkerson) cho luồng cực đại, v.v. đều có thể xem là ứng dụng trực tiếp của phương pháp gốc‑đối ngẫu.

## Quy hoạch nguyên

**Quy hoạch nguyên** (integer programming) thường chỉ **quy hoạch tuyến tính nguyên** (integer linear programming, ILP). Dạng chuẩn của quy hoạch tuyến tính nguyên như sau:

$$
\begin{aligned}
\min_{x}\; & c^Tx \\
\text{subject to } & Ax = b \ge 0,\\
& x \ge 0,\\
& x \in \mathbf Z^n,
\end{aligned}
$$

trong đó $A\in\mathbf R^{m\times n}$, $b\in\mathbf R^m$, $c\in\mathbf R^n$. Nói cách khác, quy hoạch tuyến tính nguyên là bài toán thu được khi thêm điều kiện ràng buộc các biến quyết định phải là số nguyên vào bài toán quy hoạch tuyến tính.

Ràng buộc nguyên làm tăng đáng kể độ phức tạp của bài toán quy hoạch nguyên. Nhiều bài toán tối ưu tổ hợp, chẳng hạn như bài toán Knapsack, bài toán thỏa mãn tính đúng sai (SAT) và rất nhiều bài toán tối ưu trong lý thuyết đồ thị, đều có thể biểu diễn dưới dạng mô hình quy hoạch nguyên, và đa số các bài toán này đã được chứng minh là NP-khó.

### Ma trận hoàn toàn đơn mô-đun

Chính vì vậy, đối với nhiều bài toán tối ưu nguyên quy mô lớn, đôi khi người ta sẽ cân nhắc nới lỏng ràng buộc nguyên của nó để chuyển sang giải một bài toán quy hoạch tuyến tính. Thông thường, giá trị tối ưu của bài toán quy hoạch tuyến tính sau khi nới lỏng chỉ là một cận dưới ước lượng cho bài toán quy hoạch nguyên ban đầu (giả sử bài toán là cực tiểu hóa). Tuy nhiên, nếu nghiệm tối ưu của bài toán quy hoạch tuyến tính sau khi nới lỏng tình cờ lại là nghiệm nguyên, thì nó cũng chắc chắn là nghiệm tối ưu của bài toán quy hoạch nguyên ban đầu.

Một câu hỏi tự nhiên được đặt ra là: liệu có tồn tại điều kiện nào đảm bảo mọi nghiệm tối ưu của bài toán quy hoạch tuyến tính đều là nghiệm nguyên hay không? Khái niệm ma trận hoàn toàn đơn mô-đun cung cấp một điều kiện như vậy.

???+ abstract "Ma trận hoàn toàn đơn mô-đun"
    Nếu định thức của mọi ma trận con vuông của ma trận $A\in\mathbf R^{m\times n}$ đều bằng $0$ hoặc $\pm 1$, thì ma trận $A$ được gọi là một **ma trận hoàn toàn đơn mô-đun** (totally unimodular matrix).

Đặc biệt, mọi phần tử của ma trận hoàn toàn đơn mô-đun đều bằng $0$ hoặc $\pm 1$. Sử dụng khái niệm ma trận hoàn toàn đơn mô-đun, ta có thể phát biểu kết luận sau:

???+ note "Định lý"
    Đối với ma trận hoàn toàn đơn mô-đun $A\in\mathbf Z^{m\times n}$, $b\in\mathbf Z^{m}$ và $c\in\mathbf Z^n$, bài toán quy hoạch tuyến tính và bài toán đối ngẫu của nó
    
    $$
    \min\{c^Tx : Ax=b,x\ge 0\} = \max\{b^Ty: A^Ty\le c\}
    $$
    
    đều có nghiệm tối ưu nguyên, miễn là chúng đều bị chặn.

??? note "Chứng minh"
    Phần trước đã chỉ ra rằng tập nghiệm tối ưu của bài toán quy hoạch tuyến tính có thể lấy là một mặt cực tiểu của nó, mà mặt cực tiểu lại là nghiệm của hệ phương trình thu được khi lập hệ từ một số ràng buộc chặt độc lập tuyến tính dưới dạng đẳng thức:
    
    $$
    \{x\in\mathbf R^n : a_j^Tx = b_j,~\forall j\in J\}.
    $$
    
    Ký hiệu hệ phương trình này là $A_Jx=b_J$, và $A_J=(A_1,A_2)$, trong đó $A_1$ là ma trận vuông đủ hạng có định thức bằng $\pm 1$. Khi đó, theo quy tắc Cramer, nghiệm
    
    $$
    x = \begin{pmatrix}A_1^{-1}b_J \\ 0\end{pmatrix}
    $$
    
    chính là một nghiệm nguyên nằm trên mặt cực tiểu đó.

Trong các mô hình lý thuyết đồ thị phổ biến, ma trận hệ số của bài toán quy hoạch tuyến tính tương ứng với luồng trên mạng, đường đi ngắn nhất, đồ thị hai phía, v.v. đều là ma trận hoàn toàn đơn mô-đun. Do đó, chỉ cần các bài toán này chỉ chứa tham số nguyên, thì nghiệm tối ưu của chúng luôn có thể lấy là số nguyên, mà không cần lo lắng nghiệm của bài toán quy hoạch tuyến tính ứng với luồng phân số hay cặp ghép phân số. Vì vậy, các bài toán như [luồng cực đại](../graph/flow/max-flow.md), [lát cắt cực tiểu](../graph/flow/min-cut.md), [luồng cực đại chi phí cực tiểu](../graph/flow/min-cost.md), [đường đi ngắn nhất](../graph/shortest-path.md), [hệ bất đẳng thức sai phân](../graph/diff-constraints.md), [cặp ghép cực đại (có trọng số) và tập phủ đỉnh cực tiểu trên đồ thị hai phía](../graph/graph-matching/bigraph-match.md#dạng-quy-hoạch-tuyến-tính) đều có thể quy về bài toán quy hoạch tuyến tính để giải. Hơn nữa, luồng cực đại và lát cắt cực tiểu, đường đi ngắn nhất và hệ bất đẳng thức sai phân, cặp ghép cực đại và tập phủ đỉnh cực tiểu trên đồ thị hai phía từng cặp một là bài toán đối ngẫu của nhau.

Ngoài ra, còn có một số mô hình đồ thị phổ biến mà tập tất cả các nghiệm khả thi của chúng tình cờ chính là toàn bộ các đỉnh của một đa bào có mọi đỉnh đều là điểm nguyên. Do đó, ta có thể khéo léo lựa chọn các ràng buộc sao cho nghiệm của bài toán tối ưu tổ hợp tương ứng chính là nghiệm tối ưu của một bài toán quy hoạch tuyến tính nào đó. Chẳng hạn, các mô hình đồ thị như cặp ghép trên đồ thị tổng quát và cây khung đều thuộc trường hợp này, vì vậy các bài toán như [cặp ghép cực đại (có trọng số) trên đồ thị tổng quát](../graph/graph-matching/general-weight-match.md) và [cây khung nhỏ nhất](../graph/mst.md) cũng có thể quy về bài toán quy hoạch tuyến tính.

## Tài liệu tham khảo và chú thích

-   Schrijver, Alexander. Theory of linear and integer programming. John Wiley & Sons, 1998.
-   Papadimitriou, Christos H., and Kenneth Steiglitz. Combinatorial optimization: algorithms and complexity. Courier Corporation, 1998.
-   [Duality in linear programming. Part 1—definition and construction. by adamant - Codeforces blog](https://codeforces.com/blog/entry/105049)
-   [Duality in linear programming. Part 2—in competitive programming. by adamant - Codeforces blog](https://codeforces.com/blog/entry/105789)

[^poly-names]: Các tài liệu khác nhau có thể định nghĩa hai thuật ngữ này khác nhau: một số tài liệu gọi trường hợp bị chặn là "đa diện" (polyhedron) và trường hợp không bị chặn là "đa bào" (polytope); một số tài liệu không giả định chúng nhất định phải là tập lồi; một số tài liệu dùng "đa diện" để chỉ đa bào trong không gian ba chiều. Bài viết này sử dụng định nghĩa thống nhất với các tài liệu như Schrijver (1998) và Boyd and Vandenberghe (2004).

[^reducible]: Phát biểu chặt chẽ hơn là chúng có thể quy giảm lẫn nhau trong thời gian đa thức.

[^other-methods]: Các phương pháp khác dùng để giải hệ bất đẳng thức còn bao gồm phương pháp khử Fourier–Motzkin và phương pháp nới lỏng Agmon–Motzkin–Schoenberg, v.v. Chúng trực tiếp hơn nhưng hiệu quả thường không cao.
