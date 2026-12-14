Kiến thức tiền đề: [Cơ sở quy hoạch tuyến tính](./linear-programming.md)

## Giới thiệu

Trong lập trình thi đấu, phương pháp đơn hình thường được sử dụng để giải các bài toán quy hoạch tuyến tính. Tuy nhiên, vì phần lớn các bài toán quy hoạch tuyến tính gặp trong lập trình thi đấu có cấu trúc đặc biệt hơn và thường có thể quy về bài toán luồng trên mạng, nên phương pháp đơn hình không quá phổ biến và hiệu quả cũng không bằng các thuật toán được thiết kế chuyên biệt cho bài toán luồng trên mạng.

## Khái niệm cơ bản

Giả sử cần giải bài toán quy hoạch tuyến tính ở [dạng chuẩn](./linear-programming.md#dạng-chuẩn) sau đây với $n$ biến quyết định và $m+n$ ràng buộc:

$$
\begin{aligned}
\min_{x}\; & z = c^Tx \\
\text{subject to }& Ax = b, \\
& x \ge 0.
\end{aligned}
$$

Không mất tính tổng quát, giả sử hệ phương trình tuyến tính xác định bởi $m$ ràng buộc đẳng thức này có nghiệm và $A$ đủ hạng, khi đó $\operatorname{rank}A = m \le n$.

### Một ví dụ

Trước khi trình bày chặt chẽ các bước của phương pháp đơn hình, phần này xét một ví dụ cụ thể để dễ hình dung.

???+ example "Ví dụ"
    Xét bài toán quy hoạch tuyến tính
    
    $$
    \begin{aligned}
    \max\; & 10 x_1 + 12 x_2 + 12 x_3 \\
    \text{subject to } & x_1 + 2 x_2 + 2x_3 \le 20, \\
    & 2x_1 + x_2 + 2x_3 \le 20, \\
    & 2x_1 + 2x_2 + x_3 \le 20,\\
    & x_1,x_2,x_3 \ge 0.
    \end{aligned}
    $$
    
    Bằng cách thêm các biến bù, ta thu được dạng chuẩn của nó:
    
    $$
    \begin{aligned}
    \min\; & -10 x_1 - 12 x_2 - 12 x_3 \\
    \text{subject to } & x_1 + 2 x_2 + 2x_3 + x_4 = 20, \\
    & 2x_1 + x_2 + 2x_3 + x_5 = 20, \\
    & 2x_1 + 2x_2 + x_3 + x_6 = 20,\\
    & x_1,x_2,x_3,x_4,x_5,x_6 \ge 0.
    \end{aligned}
    $$
    
    Quan sát các ràng buộc đẳng thức của bài toán, thực chất chúng tương đương với việc biểu diễn các biến $x_4,x_5,x_6$ theo các biến $x_1,x_2,x_3$. Sắp xếp lại bài toán ban đầu một chút, ta có
    
    $$
    \begin{array}{rrrrrr}
    \min_{x_i\ge 0}  &  z  = &  0 &  -10x_1 &  -12x_2 &  -12x_3\;\\
    \text{subject to}& x_4 = & 20 &    -x_1 &   -2x_2 &   -2x_3, \\
                & x_5 = & 20 &   -2x_1 &    -x_2 &   -2x_3, \\
                & x_6 = & 20 &   -2x_1 &   -2x_2 &    -x_3. \\
    \end{array}
    $$
    
    Từ dạng này, có thể thấy rõ rằng nếu đặt $x_1=x_2=x_3=0$, ta sẽ thu được một nghiệm chấp nhận được của bài toán ban đầu là
    
    $$
    x = (0,0,0,20,20,20)^T.
    $$
    
    Và giá trị tương ứng của nó là $z=0$. Để thuận tiện cho việc trình bày, ta gọi các biến được đặt bằng không $x_1,x_2,x_3$ là biến phi cơ sở, và các biến còn lại $x_4,x_5,x_6$ là biến cơ sở.
    
    Nghiệm chấp nhận được này hiển nhiên chưa phải là nghiệm tối ưu. Chỉ cần tăng giá trị của $x_1,x_2,x_3$ một cách thích hợp sao cho $x_4,x_5,x_6$ vẫn là các số không âm, ta vẫn giữ được nghiệm chấp nhận được. Hơn nữa, vì trong hàm mục tiêu, hệ số của $x_1,x_2,x_3$ đều là số âm thực sự, nên việc tăng giá trị của chúng chắc chắn sẽ làm giảm giá trị hàm mục tiêu. Chẳng hạn, có thể chọn tăng giá trị của $x_1$. Để giảm giá trị hàm mục tiêu nhiều nhất có thể, cần tăng giá trị của $x_1$ nhiều nhất có thể. Tuy nhiên, để đảm bảo nghiệm vẫn chấp nhận được, cần đảm bảo $x_4,x_5,x_6\ge 0$. Do đó, $x_1$ có thể tăng tối đa đến
    
    $$
    \min\left\{\dfrac{20}{1},\dfrac{20}{2},\dfrac{20}{2}\right\} = 10.
    $$
    
    Khi đó, nghiệm chấp nhận được trở thành
    
    $$
    x = (10,0,0,10,0,0)^T.
    $$
    
    Vì $x_1$ đã trở thành biến cơ sở, để quay lại trạng thái ban đầu (tức là ba biến cơ sở được biểu diễn theo ba biến phi cơ sở), cần chọn một biến phi cơ sở mới. Vì $x_5,x_6$ đều bằng không, nên có thể chọn bất kỳ biến nào trong hai biến này làm biến phi cơ sở và đặt bằng không. Chẳng hạn chọn $x_5$ làm biến phi cơ sở. Hơn nữa, thay
    
    $$
    x_1 = 10 - 0.5x_5 - 0.5x_2 - x_3
    $$
    
    vào bài toán ban đầu, ta có thể viết lại bài toán ban đầu thành
    
    $$
    \begin{array}{rrrrrr}
    \min_{x_i\ge 0}  &   z = &-100&   +5x_5 &   -7x_2 &   -2x_3\;\\
    \text{subject to}& x_4 = & 10 & +0.5x_5 & -1.5x_2 &    -x_3, \\
                & x_1 = & 10 & -0.5x_5 & -0.5x_2 &    -x_3, \\
                & x_6 = &  0 &    +x_5 &    -x_2 &    +x_3. \\
    \end{array}
    $$
    
    Như vậy đã quay lại trạng thái ban đầu.
    
    Tiếp tục quan sát hàm mục tiêu hiện tại. Hệ số của biến phi cơ sở $x_3$ vẫn là số âm. Có thể xem xét tăng giá trị của $x_3$. Để đảm bảo $x_4,x_1,x_6\ge 0$, biến $x_3$ chỉ có thể tăng tối đa đến
    
    $$
    \min\left\{\dfrac{10}{1},\dfrac{10}{1}\right\} = 10.
    $$
    
    Lưu ý rằng vì trong biểu thức của $x_6$, hệ số của $x_3$ là số dương, nên dù tăng giá trị của $x_3$ thế nào cũng không làm $x_6$ trở thành số âm. Đây là lý do trong dấu ngoặc nhọn lần này chỉ có hai hạng tử. Vì khi $x_3$ tăng đến $10$, cả $x_1,x_4$ đều bằng không, nên có thể tùy ý chọn một trong hai biến làm biến phi cơ sở mới. Chẳng hạn chọn $x_4$. Khi đó có thể thay
    
    $$
    x_3 = 10 + 0.5x_5 - 1.5x_2 - x_4
    $$
    
    vào bài toán trên, bài toán biến đổi thành
    
    $$
    \begin{array}{rrrrrr}
    \min_{x_i\ge 0}  &   z = &-120&   +4x_5 &   -4x_2 &   +2x_4\;\\
    \text{subject to}& x_3 = & 10 & +0.5x_5 & -1.5x_2 &    -x_4, \\
                & x_1 = &  0 &    -x_5 &    +x_2 &    +x_4, \\
                & x_6 = & 10 & +1.5x_5 & -2.5x_2 &    -x_4. \\
    \end{array}
    $$
    
    Chỉ cần thay $x_5=x_2=x_4=0$, ta có thể đọc ngay được từ dạng này rằng nghiệm chấp nhận được hiện tại là
    
    $$
    x = (0,0,10,0,0,10)^T,
    $$
    
    và giá trị tương ứng của nó là $z=-120$.
    
    Lặp lại thao tác trước đó. Vì hệ số của $x_2$ là số âm, có thể tăng giá trị của nó; nhưng để giữ cho $x_3,x_6$ vẫn là các số không âm, chỉ có thể tăng đến
    
    $$
    \min\left\{\dfrac{10}{1.5},\dfrac{10}{2.5}\right\} = 4.
    $$
    
    Vì giá trị nhỏ nhất trong dấu ngoặc nhọn xuất hiện ở biểu thức của biến $x_6$, nên nó sẽ bằng không khi $x_2=4$. Thay biểu thức
    
    $$
    x_2 = 4 + 0.6x_5 - 0.4x_6 - 0.4x_4
    $$
    
    vào bài toán trên, ta có thể viết lại bài toán ban đầu thành
    
    $$
    \begin{array}{rrrrrr}
    \min_{x_i\ge 0}  &   z = &-136& +1.6x_5 & +1.6x_6 & +3.6x_4\;\\
    \text{subject to}& x_3 = &  4 & -0.4x_5 & +0.6x_6 & -0.4x_4, \\
                & x_1 = &  4 & -0.4x_5 & -0.4x_6 & +0.6x_4, \\
                & x_2 = &  4 & +0.6x_5 & -0.4x_6 & -0.4x_4. \\
    \end{array}
    $$
    
    Vẫn đặt các biến phi cơ sở $x_5,x_6,x_4$ bằng không, ta thu được nghiệm chấp nhận được hiện tại là
    
    $$
    x = (4,4,4,0,0,0)^T.
    $$
    
    Giá trị tương ứng là $z=-136$.
    
    Vì hệ số của tất cả các biến phi cơ sở trong hàm mục tiêu đều là số dương, không thể tiếp tục quá trình nêu trên để cải thiện hàm mục tiêu, nên nghiệm chấp nhận được hiện tại chính là nghiệm tối ưu. Thuật toán kết thúc.

Trong ví dụ này, thuật toán xuất phát từ một nghiệm chấp nhận được, liên tục cải thiện hàm mục tiêu cho đến khi không thể cải thiện thêm nữa. Đây chính là tư tưởng cơ bản của phương pháp đơn hình.

### Nghiệm cơ sở chấp nhận được

Vì $A$ đủ hạng, nên luôn có thể chọn tập con $B\subseteq\{1,2,\cdots,n\}$ có kích thước $m$ sao cho $A_B$ là ma trận vuông khả nghịch. Từ đó, có thể biểu diễn $x_B$ theo các biến còn lại $x_N$:

$$
x_B = A_B^{-1}b - A_B^{-1}A_Nx_N.
$$

Trong đó, $N=\{1,2,\cdots,n\}\setminus B$, các ma trận $A_B,A_N$ lần lượt là các ma trận con gồm các cột có chỉ số $i\in B$ và các cột có chỉ số $i\in N$ trong ma trận $A$, còn các vector $x_B,x_N$ lần lượt là các vector con gồm các thành phần có chỉ số $i\in B$ và $i\in N$ trong vector $x$. Nếu $i\in B$, thì $x_i$ được gọi là **biến cơ sở** (basic variable); ngược lại, $x_i$ được gọi là **biến phi cơ sở** (non-basic variable). Toàn bộ các biến cơ sở hợp thành một **cơ sở** (basis), bài viết này dùng tập hợp chỉ số tương ứng $B$ để biểu thị một cơ sở.

???+ tip "«Cơ sở»"
    Tên gọi «cơ sở» có thể được hiểu từ góc độ đại số tuyến tính. Gọi không gian tuyến tính sinh bởi toàn bộ các vector cột của $A$ là $V$. Khi đó, các vector cột tương ứng với cơ sở $B$ chính là một cơ sở của không gian $V$.

Trong biểu thức của các biến cơ sở $x_B$, đặt $x_N=0$, ta thu được một nghiệm của toàn bộ các ràng buộc đẳng thức[^notation]

$$
x = (x_B,x_N) = (A_B^{-1}b,0).
$$

Nghiệm thu được như vậy gọi là một **nghiệm cơ sở** (basic solution) của bài toán quy hoạch tuyến tính. Nếu nó còn thỏa mãn mọi ràng buộc không âm, tức là $x\ge 0$, thì nó cũng là một nghiệm chấp nhận được của bài toán ban đầu, còn được gọi là **nghiệm cơ sở chấp nhận được** (basic feasible solution, BFS). Trong quá trình lặp của phương pháp đơn hình, cần luôn duy trì nghiệm hiện tại là một nghiệm cơ sở chấp nhận được.

### Xoay trục

Mỗi lần lặp của phương pháp đơn hình được gọi là một lần **xoay trục** (pivoting). Nhìn từ kết quả, mỗi lần xoay trục luôn loại bỏ một biến cơ sở cũ và thêm vào một biến cơ sở mới, qua đó cải thiện giá trị của hàm mục tiêu.

???+ tip "«Xoay trục»"
    Tên gọi «xoay trục» cũng có thể được hiểu từ góc độ đại số tuyến tính. Như đã nêu ở trên, các vector cột tương ứng với cơ sở $B$ là một cơ sở của không gian $V$, và chúng cũng tương ứng với một hệ trục tọa độ của không gian $V$ dưới biểu diễn của cơ sở tương ứng. Do đó, quá trình xoay trục chính là quá trình xoay một trục tọa độ nào đó sang vị trí mới.

Để xác định biến cơ sở cần thêm vào, có thể biểu diễn hàm mục tiêu theo các biến phi cơ sở dưới dạng

$$
\begin{aligned}
c^Tx &= c^T_Bx_B + c^T_Nx_N \\
&= c_B^TA_B^{-1}b + (c_N^T - c_B^TA_B^{-1}A_N)x_N.
\end{aligned}
$$

Đặt $x_N=0$, ta thu được giá trị của hàm mục tiêu tại nghiệm cơ sở chấp nhận được hiện tại là $z=c_B^TA_B^{-1}b$. Hệ số của hạng tử thứ hai trong biểu thức biểu thị độ biến thiên của hàm mục tiêu khi $x_N$ thay đổi:

$$
\tilde c_N = \dfrac{\partial z}{\partial x_N} = c_N - A_N^T(A_B^{-1})^Tc_B.
$$

Lưu ý rằng $c_B - A_B^T(A_B^{-1})^Tc_B = 0$, nên có thể ký hiệu vector

$$
\tilde c = (\tilde c_B^T,\tilde c_N^T)^T = c - A^T(A_B^{-1})^Tc_B
$$

là **chi phí rút gọn** (reduced cost) của bài toán quy hoạch tuyến tính tại nghiệm cơ sở chấp nhận được $x$. Thành phần $\tilde c_i<0$ cho thấy việc tăng giá trị của biến $x_i$ có thể cải thiện hàm mục tiêu của bài toán ban đầu. Biến như vậy chỉ có thể là một biến phi cơ sở, và nó được gọi là **biến vào cơ sở** (entering variable) của lần xoay trục này. Bởi vì sau khi xoay trục, $x_i$ sẽ trở thành biến cơ sở và không còn luôn bằng không nữa (nhưng vẫn có khả năng bằng không).

Sau khi chọn xong biến vào cơ sở, còn cần chọn biến cơ sở cũ cần loại bỏ. Để làm điều này, chỉ cần xác định trong quá trình tăng $x_i$, biến cơ sở hiện có nào bằng không đầu tiên. Thay $x_N=(x_i,x_{N\setminus\{i\}})=(x_i,0)$ vào biểu thức của $x_B$, ta có

$$
x_B = A_B^{-1}b - A_B^{-1}A_ix_i.
$$

Do đó, lượng tối đa mà $x_i$ có thể tăng lên bằng

$$
\theta = \min\left\{\dfrac{(A_B^{-1}b)_j}{(A_B^{-1}A_i)_j}:(A_B^{-1}A_i)_j>0\right\}.
$$

Biến bằng không đầu tiên chính là biến cơ sở $x_{B_j}$ tương ứng với chỉ số $j$ làm cho biểu thức này đạt giá trị nhỏ nhất. Nó cũng là «điểm nghẽn» trong quá trình tăng $x_i$ — tiếp tục tăng $x_i$ sẽ làm cho $x_{B_j}$ trở thành giá trị âm. Biến này chính là **biến ra khỏi cơ sở** (leaving variable) của lần xoay trục này. Phương pháp xác định biến ra khỏi cơ sở gọi là **kiểm tra tỷ số nhỏ nhất** (minimum ratio test).

Giả sử biến vào cơ sở là $x_i$, biến ra khỏi cơ sở là $x_{i'}$. Sau khi xoay trục, các biến cơ sở là $x_{B\setminus\{i'\}\cup\{i\}}$, còn các biến phi cơ sở là $x_{N\setminus\{i\}\cup\{i'\}}$.

### Điều kiện dừng

Phương pháp đơn hình là quá trình xuất phát từ một nghiệm cơ sở chấp nhận được rồi liên tục thực hiện xoay trục. Thảo luận về xoay trục ở phần trước chưa đầy đủ vì đã bỏ qua một số trường hợp đặc biệt. Một số trường hợp đặc biệt tương ứng với việc thuật toán dừng lại, còn một số khác cần xử lý bổ sung.

Thứ nhất, biến vào cơ sở có thể không tồn tại, tức là $\tilde c\ge 0$. Khi đó, không còn cách nào cải thiện giá trị tối ưu thêm nữa, điều này chứng tỏ nghiệm cơ sở chấp nhận được hiện tại chính là nghiệm tối ưu và thuật toán kết thúc. Để chứng minh chặt chẽ điều này, cần sử dụng [điều kiện bù lỏng](./linear-programming.md#điều-kiện-bù-lỏng). Đặt $y=(A_B^{-1})^Tc_B$. Lưu ý rằng trong suốt quá trình thuật toán, luôn duy trì $x$ là nghiệm chấp nhận được và điều kiện bù lỏng luôn thỏa mãn, tức là

$$
x^T(c-A^Ty) = \tilde c^Tx = \tilde c_B^Tx_B + \tilde c_N^Tx_N = 0.
$$

Do đó, chỉ cần $y$ là nghiệm chấp nhận được của bài toán đối ngẫu, tức là $A^Ty\le c$, ta có thể suy ra kết luận rằng $x$ và $y$ lần lượt là nghiệm tối ưu của bài toán gốc và bài toán đối ngẫu. Điều kiện này chính là $\tilde c\ge 0$, tức không tồn tại biến vào cơ sở.

???+ tip "«Giá bóng»"
    Vector $y=(A_B^{-1})^Tc_B$ thường được gọi là **vector đối ngẫu** (dual vector). Khi nghiệm cơ sở chấp nhận được tương ứng với $B$ là nghiệm tối ưu của bài toán gốc, vector $y$ là nghiệm tối ưu của bài toán đối ngẫu. Vì vậy, khi dùng phương pháp đơn hình để giải tìm nghiệm tối ưu của bài toán gốc, ta cũng thu được nghiệm tối ưu của bài toán đối ngẫu. Do vector $y$ là đạo hàm riêng của giá trị hiện tại theo hằng số ràng buộc, tức là
    
    $$
    \dfrac{\partial(c^Tx)}{\partial b} = (A_B^{-1})^Tc_B = y,
    $$
    
    nên nó còn được gọi là **giá bóng** (shadow price).

Thứ hai, biến ra khỏi cơ sở có thể không tồn tại, tức là $A_B^{-1}A_i\le 0$. Khi đó, quá trình xoay trục không tồn tại bất kỳ «điểm nghẽn» nào, nói cách khác, có thể liên tục cải thiện hàm mục tiêu bằng cách tăng giá trị của $x_i$, khiến nó tiến tới $-\infty$. Điều này cho thấy bài toán quy hoạch tuyến tính đã cho không bị chặn, và thuật toán kết thúc.

Cuối cùng, việc chọn biến vào cơ sở và biến ra khỏi cơ sở có thể không duy nhất. Cách chọn không phù hợp có thể dẫn đến quá nhiều lần xoay trục, thậm chí khiến thuật toán rơi vào vòng lặp vô hạn và không thể kết thúc bình thường. Việc xử lý các trường hợp này phức tạp hơn một chút, cần áp dụng một số [quy tắc xoay trục](#quy-tắc-xoay-trục) để tránh rơi vào vòng lặp và giảm số lần xoay trục.

### Bảng đơn hình

Khi cài đặt cụ thể quá trình xoay trục, chỉ cần duy trì ma trận hệ số của bài toán quy hoạch tuyến tính sau mỗi lần xoay trục:

$$
\tilde T_B = 
\begin{pmatrix}
-z_B & \tilde c^T_N \\
x_B & A_B^{-1}A_N
\end{pmatrix}
=
\begin{pmatrix}
-c_B^TA_B^{-1}b & c_N^T - c_B^TA_B^{-1}A_N \\
A_B^{-1}b & A_B^{-1}A_N 
\end{pmatrix}.
$$

Ma trận này tương ứng với bài toán quy hoạch tuyến tính:

$$
\begin{array}{rrrr}
\min_{x\ge 0}    &       & c_B^TA_B^{-1}b & + \tilde c_N^Tx_N\; \\
\text{subject to}& x_B = & A_B^{-1}b      & - A_B^{-1}A_Nx_N.
\end{array}
$$

Ma trận $\tilde T_B$ được gọi là **bảng đơn hình thu gọn** (condensed simplex tableau) của bài toán quy hoạch tuyến tính đối với cơ sở $B$. Phần tử ở góc trên bên trái $(\tilde T_B)_{00}$ là (số đối của) giá trị nghiệm hiện tại, phần tử ở hàng $0$, cột $i$ là $(\tilde T_B)_{0i}$ chính là chi phí rút gọn của biến phi cơ sở thứ $i$ là $x_{N_i}$, phần tử ở hàng $j$, cột $0$ là $(\tilde T_B)_{j0}$ chính là giá trị của biến cơ sở thứ $j$ là $x_{B_j}$, còn $A_B^{-1}A_N$ là các hệ số trong biểu thức biểu diễn các biến cơ sở $x_B$ theo các biến phi cơ sở $x_N$.

Dễ thấy, mọi thông tin cần thiết cho việc xoay trục đều có thể lấy trực tiếp từ bảng đơn hình thu gọn. Cụ thể, sử dụng bảng đơn hình thu gọn, một lần xoay trục bao gồm các thao tác sau:

1.  Chọn cột $i=1,\cdots,n-m$ sao cho $(\tilde T_B)_{0i}<0$. Nếu không tồn tại $i$ như vậy, thì nghiệm hiện tại là nghiệm tối ưu, và đại lượng $-(\tilde T_B)_{00}$ là giá trị tối ưu.
2.  Chọn hàng $j=1,\cdots,m$ sao cho $(\tilde T_B)_{ji}>0$ và $(\tilde T_B)_{j0}/(\tilde T_B)_{ji}$ nhỏ nhất. Nếu không tồn tại $j$ như vậy, thì bài toán ban đầu không bị chặn.
3.  Cho biến $x_{N_i}$ vào cơ sở, biến $x_{B_j}$ ra khỏi cơ sở, rồi cập nhật bảng đơn hình.

Bây giờ, ta thảo luận chi tiết cách cập nhật bảng đơn hình. Trước khi cập nhật bảng đơn hình, hàng thứ $j$ biểu thị đẳng thức

$$
x_{B_j} = (\tilde T_B)_{j0} - \sum_{i=1}^{n-m}(\tilde T_B)_{ji}x_{N_i}.
$$

Để cập nhật bảng đơn hình, cần biểu diễn $x_{N_i}$ theo $x_{N\setminus\{N_i\}\cup\{B_j\}}$, tức là:

$$
x_{N_i} = \dfrac{(\tilde T_B)_{j0}}{(\tilde T_B)_{ji}} - \dfrac{1}{(\tilde T_B)_{ji}}x_{B_j} - \sum_{i'\neq i}\dfrac{(\tilde T_B)_{ji'}}{(\tilde T_B)_{ji}}x_{N_{i'}}.
$$

Thay biểu thức này vào các phương trình còn lại, ta thu được

$$
x_{B_{j'}} = \left((\tilde T_B)_{j'0} - (\tilde T_B)_{j'i}\dfrac{(\tilde T_B)_{j0}}{(\tilde T_B)_{ji}}\right) + \dfrac{(\tilde T_B)_{j'i}}{(\tilde T_B)_{ji}}x_{B_j} - \sum_{i'\neq i}\left((\tilde T_B)_{j'i'}-(\tilde T_B)_{j'i}\dfrac{(\tilde T_B)_{ji'}}{(\tilde T_B)_{ji}}\right)x_{N_{i'}}.
$$

Hàng $0$ cũng tương tự, chỉ khác là vế trái trở thành $-z_B$. Mặc dù công thức trông phức tạp, nhưng khi cài đặt chỉ cần chia làm hai bước:

1.  Cập nhật hàng $j$: đặt $\alpha=(\tilde T_B)_{ji}$, đặt giá trị ở cột $i$ thành $1$, sau đó chia tất cả các số trên cả hàng đó cho $\alpha$;
2.  Cập nhật hàng $j'\neq j$: đặt $\beta=(\tilde T_B)_{j'i}$, đặt giá trị ở cột $i$ thành $0$, sau đó trừ đi $\beta$ lần các số ở hàng $j$ khỏi các số trên cả hàng đó.

???+ tip "«Bảng đơn hình»"
    **Bảng đơn hình** (simplex tableau) chỉ ma trận
    
    $$
    T_B = 
    \begin{pmatrix}
    -z_B & \tilde c^T \\
    x_B & A_B^{-1}A 
    \end{pmatrix}
    =
    \begin{pmatrix}
    -c_B^TA_B^{-1}b & c^T - c_B^TA_B^{-1}A \\
    A_B^{-1}b & A_B^{-1}A 
    \end{pmatrix}.
    $$
    
    So với bảng đơn hình thu gọn, nó có thêm $m$ cột, tương ứng lần lượt với $m$ biến cơ sở; hơn nữa, cột tương ứng với biến cơ sở thứ $j$ chắc chắn là $e_j$, tức là vector này chỉ nhận giá trị $1$ tại hàng $j$, còn tất cả các hàng khác đều bằng $0$. Vì các cột này không cung cấp thêm thông tin dư thừa nào, nên khi cài đặt phương pháp đơn hình, người ta thường lược bỏ các cột này, từ đó thu được bảng đơn hình thu gọn.
    
    Sử dụng bảng đơn hình giúp hiểu các bước cập nhật bảng đơn hình dễ dàng hơn. Bởi vì mọi bảng đơn hình $T_B$ đều có thể thu được bằng cách nhân bên trái cùng một ma trận $T_0$ với một ma trận khả nghịch $L_B$ phụ thuộc vào cơ sở, tức là
    
    $$
    T_B=
    \begin{pmatrix}
    -c_B^TA_B^{-1}b & c^T - c_B^TA_B^{-1}A \\
    A_B^{-1}b & A_B^{-1}A 
    \end{pmatrix}
    =
    \begin{pmatrix}
    1 & -c_B^TA_B^{-1} \\
    O & A_B^{-1}
    \end{pmatrix}
    \begin{pmatrix}
    0 & c^T \\
    b & A 
    \end{pmatrix}=L_BT_0,
    $$
    
    nên các bảng đơn hình này và $T_0$ có thể chuyển đổi qua lại thông qua một số phép [biến đổi sơ cấp theo hàng](./linear-algebra/elementary-operations.md). Do đó, khi cập nhật bảng đơn hình, chỉ cần thực hiện các phép biến đổi sơ cấp theo hàng sao cho cột tương ứng với biến vào cơ sở trở thành $e_j$. Từ đó, khi chuyển các thao tác cần thiết này sang bảng đơn hình thu gọn, ta thu được đúng các bước đã nêu ở trên.

Cài đặt tham khảo cho việc cập nhật bảng đơn hình thu gọn như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/simplex/simplex_0.cpp:pivot"
    ```

Từ cài đặt này có thể thấy, độ phức tạp thời gian của một lần cập nhật bảng đơn hình là $O(mn)$. Khi thảo luận về [quy tắc xoay trục](#quy-tắc-xoay-trục) ở phần sau sẽ giải thích rằng độ phức tạp để xác định biến ra khỏi cơ sở và biến vào cơ sở cũng không vượt quá $O(mn)$, do đó độ phức tạp thời gian của một lần xoay trục chính là $O(mn)$.

Để dễ hiểu hơn, dưới đây liệt kê chi tiết các bước tính toán bằng bảng đơn hình thu gọn trong ví dụ đã xét ở trên.

???+ example "Ví dụ (tiếp)"
    Ban đầu, bảng đơn hình thu gọn như sau:
    
    $$
    \begin{array}{|l|c|ccc|}
    \hline
        &    & x_1 & x_2 & x_3 \\
    \hline
        & 0  & -10 & -12 & -12 \\
    \hline
    x_4= & 20 &   1 & 2   &   2 \\
    x_5= & 20 &   2 & 1   &   2 \\
    x_6= & 20 &   2 & 2   &   1 \\
    \hline
    \end{array}
    $$
    
    Dựa vào chi phí rút gọn ở hàng $0$, có thể chọn $x_1,x_2,x_3$ vào cơ sở. Cho $x_1$ vào cơ sở. Tiếp theo dựa vào kiểm tra tỷ số nhỏ nhất, có thể chọn $x_5,x_6$ ra khỏi cơ sở. Cho $x_5$ ra khỏi cơ sở. Tương ứng, cập nhật bảng đơn hình thu gọn như sau:
    
    $$
    \begin{array}{|l|c|ccc|}
    \hline
        &    & x_5 & x_2 & x_3 \\
    \hline
        &100 & 5   & -7  & -2  \\
    \hline
    x_4= & 10 &-0.5 & 1.5 &   1 \\
    x_1= & 10 & 0.5 & 0.5 &   1 \\
    x_6= &  0 & -1  & 1   &  -1 \\
    \hline
    \end{array}
    $$
    
    Dựa vào chi phí rút gọn ở hàng $0$, có thể chọn $x_2,x_3$ vào cơ sở. Cho $x_3$ vào cơ sở. Tiếp theo dựa vào kiểm tra tỷ số nhỏ nhất, có thể chọn $x_4,x_1$ ra khỏi cơ sở. Cho $x_4$ ra khỏi cơ sở. Tương ứng, cập nhật bảng đơn hình thu gọn như sau:
    
    $$
    \begin{array}{|l|c|ccc|}
    \hline
        &    & x_5 & x_2 & x_4 \\
    \hline
        &120 & 4   & -4  & 2   \\
    \hline
    x_3= & 10 &-0.5 & 1.5 &  1  \\
    x_1= &  0 &  1  & -1  & -1  \\
    x_6= & 10 & -1.5& 2.5 &  1  \\
    \hline
    \end{array}
    $$
    
    Dựa vào chi phí rút gọn ở hàng $0$, chỉ có thể chọn $x_2$ vào cơ sở. Cho $x_2$ vào cơ sở. Tiếp theo dựa vào kiểm tra tỷ số nhỏ nhất, chỉ có thể chọn $x_6$ ra khỏi cơ sở. Cho $x_6$ ra khỏi cơ sở. Sử dụng phép biến đổi sơ cấp theo hàng đã nêu để cập nhật bảng đơn hình như sau:
    
    $$
    \begin{array}{|l|c|ccc|}
    \hline
        &    & x_5 & x_6  & x_4 \\
    \hline
        &136 & 1.6 & 1.6 & 3.6 \\
    \hline
    x_3= & 4  & 0.4 &-0.6 & 0.4 \\
    x_1= &  4 & 0.4 & 0.4 &-0.6 \\
    x_2= &  4 & -0.6& 0.4 & 0.4 \\
    \hline
    \end{array}
    $$
    
    Dựa vào chi phí rút gọn ở hàng $0$, không tồn tại biến vào cơ sở. Do đó, nghiệm hiện tại
    
    $$
    x=(4,4,4,0,0,0)^T
    $$
    
    chính là nghiệm tối ưu, giá trị tối ưu (của bài toán cực tiểu hóa) là $-136$.

Ngoài việc sử dụng bảng đơn hình để cài đặt phương pháp đơn hình, còn có thể sử dụng phương pháp đơn hình hiệu chỉnh (revised simplex method). Nó cải thiện độ phức tạp thời gian và không gian của thuật toán, giảm độ phức tạp của một lần cập nhật xuống còn $O(m^2)$, đặc biệt hiệu quả trong trường hợp $m\ll n$ hoặc $A$ là ma trận thưa.

## Cơ sở hình học

Phần này giới thiệu cơ sở hình học của phương pháp đơn hình.

[Phân tích](./linear-programming.md#miền-khả-thi-và-nghiệm-của-bài-toán) về miền chấp nhận được của bài toán quy hoạch tuyến tính

$$
\mathcal D = \{x\in\mathbf R^n : Ax = b,~ x\ge 0\}
$$

chỉ ra rằng:

-   Nghiệm tối ưu của bài toán quy hoạch tuyến tính (nếu tồn tại) tất yếu có thể được chọn là một đỉnh của miền chấp nhận được $\mathcal D$. Giải bài toán quy hoạch tuyến tính quy về việc tìm trong tất cả các nghiệm đỉnh nghiệm nào có hàm mục tiêu tối ưu nhất.
-   Tọa độ của mỗi đỉnh đều có thể thu được bằng cách giải hệ phương trình gồm $n$ ràng buộc chặt ghép lại. Đối với các ràng buộc ở dạng chuẩn, toàn bộ $m$ ràng buộc đẳng thức chắc chắn là chặt, $n-m$ ràng buộc còn lại chỉ có thể chọn từ các ràng buộc không âm. Việc chọn các ràng buộc không âm này làm ràng buộc chặt tương đương với việc đặt các biến quyết định tương ứng $x_N$ bằng $0$; tương ứng, hệ phương trình $Ax = b$ suy biến thành hệ phương trình tuyến tính $A_Bx_B = b$ đối với $m$ biến quyết định còn lại $x_B$. Chỉ cần $A_B$ khả nghịch, ta có thể giải ra $x_B = A_B^{-1}b$. Điều này cho ta một nghiệm $(x_B,x_N)=(A_B^{-1}b,0)$; nếu $x_B\ge 0$, đây chính là tọa độ của một đỉnh thuộc $\mathcal D$.

Dễ thấy, khái niệm nghiệm đỉnh hoàn toàn trùng khớp với nghiệm cơ sở chấp nhận được đã định nghĩa ở trên. Vì vậy, chỉ cần tìm nghiệm tối ưu nhất trong tất cả các nghiệm cơ sở chấp nhận được, ta sẽ thu được nghiệm tối ưu của bài toán ban đầu. Mặc dù điều này đơn giản hóa bài toán đi rất nhiều, nhưng số lượng đỉnh của miền chấp nhận được có thể là cấp số mũ, nên việc duyệt vét cạn là không thực tế.

Để khắc phục khó khăn này, có thể xem xét di chuyển dọc theo các [cạnh](./linear-programming.md#miền-khả-thi-và-nghiệm-của-bài-toán) của miền chấp nhận được, đi từ một đỉnh sang một đỉnh kề với nó. Vì hai đỉnh kề nhau chắc chắn nằm trên cùng một cạnh, nên chúng thỏa mãn chung ít nhất $n-1$ ràng buộc chặt giống nhau. Nói cách khác, các ràng buộc chặt tương ứng với hai đỉnh kề nhau có thể và chỉ có thể khác nhau đúng một ràng buộc. Do đó, đối với một nghiệm cơ sở chấp nhận được $x$, chỉ cần đổi một biến cơ sở của nó thành một biến phi cơ sở, ta sẽ thu được một nghiệm cơ sở chấp nhận được **kề** (adjacent) là $x'$. Đây chính là thao tác xoay trục.

Vì vậy, việc phương pháp đơn hình xuất phát từ một nghiệm cơ sở chấp nhận được rồi liên tục xoay trục để cải thiện hàm mục tiêu tương đương với việc trên miền chấp nhận được, xuất phát từ đỉnh tương ứng và liên tục di chuyển sang các đỉnh kề để cải thiện hàm mục tiêu.

???+ example "Ví dụ (tiếp)"
    Trong ví dụ được thảo luận ở bài viết này, miền chấp nhận được là một khối đa diện ba chiều có năm đỉnh, như hình dưới đây:
    
    ![](./images/simplex-geo.svg)
    
    Quá trình giải ở trên, nhìn từ trực quan hình học, tương ứng với đường đi sau đây giữa các đỉnh của khối đa diện:
    
    $$
    (0,0,0) \rightarrow (10,0,0) \rightarrow (0,0,10) \rightarrow (4,4,4).
    $$

## Chi tiết cài đặt

Sử dụng bảng đơn hình đã có thể giải được nhiều bài toán quy hoạch tuyến tính. Tuy nhiên, đối với trường hợp tổng quát nhất, vẫn còn nhiều chi tiết trong phương pháp đơn hình đáng được đi sâu tìm hiểu.

### Dạng bù

[Phương pháp](./linear-programming.md#dạng-chuẩn) chuyển bài toán quy hoạch tuyến tính dạng tổng quát về dạng chuẩn đã được thảo luận trước đó. Tuy nhiên, để thuận tiện cho việc giải bằng phương pháp đơn hình, còn cần đảm bảo ma trận hệ số $A$ đủ hạng. Mặc dù cách chuyển sang dạng chuẩn trước rồi khử các ràng buộc phụ thuộc tuyến tính vẫn khả thi, nhưng để giải đơn giản hơn, người ta thường áp dụng chiến lược sau:

1.  Chuyển bài toán quy hoạch tuyến tính về **dạng bất đẳng thức** (inequality form), tức là dạng $\min\{c^Tx : Ax \le b,~ x \ge 0\}$;
2.  Bằng cách thêm các biến bù $s$, chuyển bài toán về dạng chuẩn: $\min\{c^Tx : Ax + s = b,~ x\ge 0,~ s \ge 0\}$.

Lợi ích của cách làm này là ma trận hệ số $(A,I)$ của dạng chuẩn thu được cuối cùng luôn đủ hạng, và luôn tồn tại một nghiệm cơ sở (chưa chắc chấp nhận được) là $(x,s)=(0,b)$. Dạng chuẩn đặc biệt này còn được gọi là **dạng bù** (slack form).

### Nghiệm cơ sở chấp nhận được ban đầu

Phương pháp đơn hình mô tả ở trên luôn giả định đã biết trước một nghiệm cơ sở chấp nhận được. Đôi khi, rất dễ tìm được một nghiệm cơ sở chấp nhận được. Ví dụ, nếu trong dạng bù nêu trên có $b\ge 0$, thì $(x,s)=(0,b)$ chính là một nghiệm cơ sở chấp nhận được. Đây chính là trường hợp gặp phải trong ví dụ số học ở trên.

Đối với trường hợp tổng quát, có thể áp dụng **phương pháp hai pha** (two-phase method). Trong phương pháp hai pha, cần chạy phương pháp đơn hình hai lần. Pha thứ nhất giải một bài toán quy hoạch tuyến tính kiểm tra tính chấp nhận được để thu được một nghiệm cơ sở chấp nhận được của bài toán gốc. Pha thứ hai xuất phát từ nghiệm cơ sở chấp nhận được này, áp dụng phương pháp đơn hình để giải bài toán gốc.

Giả sử có bài toán dạng chuẩn $\min\{c^Tx : Ax = b \ge 0,~ x\ge 0\}$. Trong pha thứ nhất, cần giải bài toán

$$
\min\{1^Tx_a : Ax + x_a = b,~ x\ge 0,~ x_a\ge 0\}.
$$

Về bản chất, đây là bài toán quy hoạch tuyến tính kiểm tra tính chấp nhận được, trong đó các biến mới thêm vào $x_a$ còn được gọi là **biến giả** (artificial variable). Nó chắc chắn có nghiệm cơ sở chấp nhận được là $(x,x_a)=(0,b)$, nên có thể giải trực tiếp bằng phương pháp đơn hình. Nếu giá trị tối ưu của bài toán này lớn hơn hẳn $0$, thì không tồn tại $x\ge 0$ sao cho $Ax=b$, tức là bài toán gốc vô nghiệm (không chấp nhận được). Nếu giá trị tối ưu của bài toán này bằng $0$, thì trong nghiệm tối ưu của nó, các biến giả chỉ có thể bằng không. Nếu vẫn còn một số biến giả là biến cơ sở, có thể đưa chúng ra khỏi cơ sở bằng một vài lần xoay trục. Cuối cùng, khi tất cả các biến giả đều là biến phi cơ sở, nghiệm cơ sở thu được ở pha thứ nhất có thể dùng làm nghiệm cơ sở chấp nhận được ban đầu cho pha thứ hai.

???+ note "Cài đặt pha thứ nhất không cần đưa biến giả vào một cách tường minh"
    Khi cài đặt pha thứ nhất, không nhất thiết phải đưa biến giả vào một cách tường minh. Với một cơ sở ban đầu $B$ được chọn tùy ý, ta có
    
    $$
    x_B + A_B^{-1}A_Nx_N = A_B^{-1}b.
    $$
    
    Nếu $(A_B^{-1}b)_j\ge 0$, thì không cần thêm biến giả; ngược lại, cần thêm biến giả $x^{-}_{B_j}$, tức là
    
    $$
    x_{B_j} - x^-_{B_j} + (A_B^{-1}A_N)_{(j)}x_N = (A_B^{-1}b)_j.
    $$
    
    Ký hiệu tập chỉ số $L:=\{j:(A_B^{-1}b)_j<0\}$, khi đó bảng đơn hình ở pha một đều thu được từ bảng đơn hình sau đây thông qua một số phép biến đổi sơ cấp theo hàng:
    
    $$
    \begin{array}{|r|c|cccc|}
    \hline
                    &                       & x_N                      & x_{B_{\sim L}} & x_{B_L}  &x_{B_{L}}^- \\  
    \hline
                    & 0                     & 0^T                      & 0^T            & 0^T      & 1^T        \\
    \hline
    x_{B_{\sim L}}=  & (A_B^{-1}b)_{\sim L}  & (A_B^{-1}A_N)_{(\sim L)} & I              &  O       &  O         \\
    x_{B_{L}}^-=     & (A_B^{-1}b)_L         & (A_B^{-1}A_N)_{(L)}      & O              &  I       & -I         \\
    \hline
    \end{array}
    $$
    
    Tương tự như việc rút gọn bảng đơn hình thành bảng đơn hình thu gọn, có thể rút gọn nó một cách thích hợp: (nhân bên trái hàng $x_{B_{L}}^-$ với $1^T$ rồi cộng vào hàng $0$, sau đó lược bỏ ba cột cuối)
    
    $$
    \begin{array}{|r|c|cccc|}
    \hline
                    &                      & x_N                      \\  
    \hline
                    & 1^T(A_B^{-1}b)_L     & 1^T(A_B^{-1}A_N)_{(L)}   \\
    \hline
    x_{B_{\sim L}}= & (A_B^{-1}b)_{\sim L} & (A_B^{-1}A_N)_{(\sim L)} \\
    -x_{B_{L}}=     & (A_B^{-1}b)_L        & (A_B^{-1}A_N)_{(L)}      \\
    \hline
    \end{array}
    $$
    
    Bảng này về cơ bản giống với bảng đơn hình thu gọn thông thường, chỉ khác là các biến ở các hàng cuối được đánh dấu trừ, biểu thị hàng đó vẫn chứa biến giả, tức là biến bù ban đầu vẫn chưa chấp nhận được. Sử dụng bảng này, quá trình xoay trục như sau:
    
    1.  Nếu $L=\varnothing$, thuật toán kết thúc.
    2.  Ngược lại, chọn biến vào cơ sở $x_{N_i}$ theo điều kiện chi phí rút gọn ở hàng $0$ là âm. Nếu không tồn tại, bài toán gốc vô nghiệm và thuật toán kết thúc.
    3.  Tiếp theo chọn biến ra khỏi cơ sở $x_{B_j}$ dựa vào cột thứ $i$. Vẫn dùng kiểm tra tỷ số nhỏ nhất, nhưng yêu cầu đồng thời đảm bảo các biến đang chấp nhận được vẫn chấp nhận được và các biến đang không chấp nhận được vẫn không chấp nhận được, tức là chọn
    
        $$
        \arg\min_{j}\left\{\dfrac{(\tilde T_B)_{j0}}{(\tilde T_B)_{ji}}:(j\notin L\land(\tilde T_B)_{ji}>0)\lor(j\in L\land(\tilde T_B)_{ji}<0)\right\}
        $$
    
        làm hàng chứa biến ra khỏi cơ sở. Nếu tồn tại nhiều biến ra khỏi cơ sở như vậy, ưu tiên chọn biến ra khỏi cơ sở đang không chấp nhận được.
    4.  Cho $x_{N_i}$ vào cơ sở, $x_{B_j}$ ra khỏi cơ sở, và cập nhật bảng đơn hình.
    5.  Nếu $j\in L$, thì loại $j$ khỏi $L$ (tức là bỏ dấu trừ đánh dấu ở hàng đó), đồng thời cộng thêm $1$ vào $(\tilde T_B)_{0i}$.
    
    Sở dĩ có thể lược bỏ các cột chứa biến giả là vì nếu chúng vẫn là biến cơ sở, thì cột tương ứng của chúng chính là $e_j$, không cần lưu; còn nếu chúng không còn là biến cơ sở, thì chúng sẽ không bao giờ vào lại cơ sở nữa, cũng không cần lưu. Khi biến giả ra khỏi cơ sở, cần thay thế nó bằng biến không phải biến giả tương ứng, đây chính là mục đích của bước cuối cùng trong quá trình nêu trên.
    
    Cài đặt tham khảo như sau:
    
    ??? example "Cài đặt tham khảo"
        ```cpp
        --8<-- "docs/math/code/simplex/simplex_0.cpp:initialize"
        ```
    
    Trước khi bắt đầu pha một, thêm một hàng phụ để lưu hàm mục tiêu của pha một. Khi xoay trục, thực hiện xoay trục trên toàn bộ bảng, bao gồm cả hàm mục tiêu của pha hai. Như vậy, khi pha một kết thúc, hàm mục tiêu của pha hai cũng được cập nhật tương ứng theo, có thể bắt đầu ngay phương pháp đơn hình của pha hai.

Phương pháp hai pha cũng có thể được cài đặt thông qua một lần chạy phương pháp đơn hình. Chỉ cần lấy một số dương $M$ đủ lớn, ta có thể thu được nghiệm tối ưu của bài toán gốc bằng cách giải trực tiếp bài toán

$$
\min\{c^Tx + M1^Tx_a : Ax + x_a = b,~ x\ge 0,~ x_a\ge 0\}.
$$

Khi cài đặt, người ta không gán cho $M$ một giá trị số cụ thể, mà coi nó như một số dương chưa biết đủ lớn để tính toán. Phương pháp này được gọi là **phương pháp $M$ lớn** (big $M$ method).

???+ warning "Hiệu quả thực tế của thuật toán ngây thơ là cấp số mũ"
    Vì dạng bù luôn tồn tại nghiệm cơ sở ban đầu, chỉ là chưa chắc chấp nhận được, nên một ý tưởng đơn giản để tìm nghiệm cơ sở chấp nhận được ban đầu là xuất phát từ một nghiệm cơ sở không chấp nhận được, lặp đi lặp lại thao tác xoay trục để đưa biến cơ sở không chấp nhận được ra khỏi cơ sở, đồng thời chọn biến phi cơ sở ở cột tương ứng với một số cũng âm trên hàng đó vào cơ sở, cho đến khi mọi biến cơ sở đều là số không âm. Cài đặt tham khảo như sau:
    
    ??? example "Cài đặt tham khảo"
        ```cpp
        --8<-- "docs/math/code/simplex/simplex_2.cpp:initialize"
        ```
    
    Cách làm này tuy đơn giản, nhưng so với phương pháp hai pha, nó không có một hàm mục tiêu mô tả mức độ không chấp nhận được của cơ sở hiện tại, nên thiếu phương hướng cải thiện rõ ràng. Thực nghiệm cho thấy, so với phương pháp hai pha hoặc phương pháp $M$ lớn thường chỉ cần $O(m)$ lần xoay trục, thuật toán ngây thơ này thường cần tới $O(2^m)$ lần xoay trục, và khi $n,m$ lớn rất dễ rơi vào vòng lặp vô hạn. Dù hằng số trong số lần xoay trục của thuật toán ngây thơ rất nhỏ, nhưng nó chỉ phù hợp với trường hợp $n,m<50$.

### Quy tắc xoay trục

Khi xoay trục, nếu xuất hiện nhiều biến vào cơ sở hoặc biến ra khỏi cơ sở có thể chọn, thì cần dùng **quy tắc xoay trục** (pivot rule) để quyết định chọn biến nào vào hoặc ra khỏi cơ sở. Sử dụng bảng đơn hình, tất cả các quy tắc được thảo luận trong phần này đều có thể tìm được biến vào và biến ra khỏi cơ sở trong thời gian $O(mn)$, do đó độ phức tạp thời gian của một lần xoay trục vẫn là $O(mn)$.

Việc chọn biến vào cơ sở thường quyết định số lần xoay trục trước khi thuật toán dừng. Các quy tắc phổ biến như sau:

-   Chọn biến vào cơ sở tìm thấy đầu tiên;
-   Chọn biến vào cơ sở có chỉ số nhỏ nhất; (một phần của quy tắc Bland)
-   Chọn biến vào cơ sở có giá trị tuyệt đối chi phí rút gọn (tức $|\tilde c_i|$) lớn nhất; (quy tắc Dantzig)
-   Chọn biến vào cơ sở có mức cải thiện hàm mục tiêu trong một lần xoay trục (tức $|\tilde c_i|\theta_i$) lớn nhất;
-   Chọn biến vào cơ sở tương ứng với cạnh dốc nhất, tức là mức cải thiện hàm mục tiêu gây ra khi di chuyển một đơn vị độ dài dọc theo cạnh (tức $|\tilde c_i|/\sqrt{1+\|A_B^{-1}A_i\|^2}$) là lớn nhất;
-   Chọn ngẫu nhiên một biến vào cơ sở.

Trong thực tế, quy tắc cạnh dốc nhất cho hiệu quả cao nhất[^steepest-edge]. Thông thường người ta cho rằng một quy tắc xoay trục phù hợp có thể tìm được nghiệm tối ưu của hầu hết các bài toán trong khoảng $2m$ lần xoay trục. Tuy nhiên, đối với các quy tắc xoay trục tất định phổ biến như quy tắc Dantzig, quy tắc Bland và quy tắc cạnh dốc nhất, đều tồn tại các ví dụ được thiết kế đặc biệt[^klee-minty] có thể đẩy số lần xoay trục lên cấp số mũ. Một số quy tắc xoay trục ngẫu nhiên hóa thể hiện tốt hơn: quy tắc mặt ngẫu nhiên (random facet) do Kalai cũng như Matoušek, Sharir và Welzl đề xuất có số lần xoay trục kỳ vọng là dưới hàm mũ[^random-facet]; đồng thời, đối với loại quy tắc này cũng tồn tại cận dưới dưới hàm mũ cho số lần xoay trục kỳ vọng trong trường hợp xấu nhất[^random-facet-lb]. Hiện nay vẫn chưa biết liệu có tồn tại quy tắc nào chỉ cần số lần xoay trục đa thức hay không. Đây cũng chính là lý do phương pháp đơn hình có hiệu năng chạy trong thực tế khá xuất sắc, nhưng độ phức tạp lý thuyết trong trường hợp xấu nhất đến nay vẫn chưa có cận trên đa thức.

Việc chọn biến ra khỏi cơ sở thường quyết định thuật toán có bị rơi vào vòng lặp vô hạn hay không. Nếu tồn tại nhiều cơ sở cùng tương ứng với một nghiệm cơ sở chấp nhận được (tức là trường hợp suy biến), thì thuật toán có khả năng lặp đi lặp lại mãi giữa các cơ sở này. Các trường hợp này không phổ biến, do đó nhiều cài đặt của phương pháp đơn hình không chỉ định quy tắc chọn biến ra khỏi cơ sở. Có hai quy tắc phổ biến để tránh vòng lặp:

-   Quy tắc Bland: luôn chọn biến vào cơ sở và biến ra khỏi cơ sở có chỉ số nhỏ nhất.
-   Quy tắc thứ tự từ điển: luôn chọn biến ra khỏi cơ sở $x_{B_j}$ tương ứng với chỉ số hàng $j$ có $(A_B^{-1}A_i)_j>0$ và

    $$
    \left(\dfrac{(A_B^{-1}b)_j}{(A_B^{-1}A_i)_j},\dfrac{(A_B^{-1})_{j1}}{(A_B^{-1}A_i)_j},\cdots,\dfrac{(A_B^{-1})_{jm}}{(A_B^{-1}A_i)_j}\right)
    $$

    nhỏ nhất theo thứ tự từ điển. Việc chọn biến vào cơ sở không quan trọng.

    Lưu ý, nếu bài toán quy hoạch tuyến tính ở dạng bù, thì các đại lượng này đều có thể tìm trực tiếp từ bảng đơn hình $T_B$ ở dạng đã nêu ở trên; nếu không, sau khi tìm được một nghiệm cơ sở ban đầu (chưa chắc chấp nhận được), có thể dùng hệ số ở các cột tương ứng với các biến cơ sở trong cơ sở ban đầu này (giữ nguyên thứ tự cố định) làm các hệ số của $A_B^{-1}$.

Quy tắc Bland có hiệu quả rất thấp, vì bản thân quy tắc có cách chọn biến vào cơ sở và biến ra khỏi cơ sở giống nhau, điều này rất dễ khiến cùng một biến liên tục vào rồi lại ra khỏi cơ sở. So với nó, quy tắc thứ tự từ điển thực dụng hơn. Quy tắc thứ tự từ điển tương đương với việc gây nhiễu vi mô lên các tham số trong bài toán quy hoạch tuyến tính[^lexico], khiến cho không tồn tại nghiệm cơ sở chấp nhận được bị suy biến, do đó cũng không tồn tại khả năng lặp vô hạn.

## Cài đặt tham khảo

Phần này cung cấp cài đặt tham khảo của phương pháp đơn hình hai pha dựa trên bảng đơn hình thu gọn.

??? example "[Luogu P13337【Mẫu】Quy hoạch tuyến tính](https://www.luogu.com.cn/problem/P13337)"
    ```cpp
    --8<-- "docs/math/code/simplex/simplex_0.cpp:full-text"
    ```

## Bài tập ví dụ

???+ example "[「NOI2008」Tuyển tình nguyện viên](https://www.luogu.com.cn/problem/P3980)"
    Tổng cộng có $n$ ngày hoạt động cần tuyển tình nguyện viên, trong đó ngày thứ $i$ cần ít nhất $b_i$ tình nguyện viên. Có tất cả $m$ loại tình nguyện viên, trong đó loại tình nguyện viên thứ $j$ có thể phục vụ trong đoạn ngày liên tiếp $[l_j,r_j]$, và chi phí tuyển dụng đơn vị là $c_j$. Tìm phương án tuyển dụng tối ưu sao cho tổng chi phí tuyển tình nguyện viên là nhỏ nhất.

??? note "Lời giải"
    Gọi số lượng tình nguyện viên loại thứ $j$ được tuyển là $x_j$. Khi đó, có thể lập bài toán quy hoạch tuyến tính là
    
    $$
    \begin{align*}
    \min_{x}\; & \sum_{j=1}^mc_jx_j \\
    \text{subject to }& \sum_{j=1}^m a_{ij}x_j \ge b_i,~i=1,\cdots,n,\\
    & x_j\ge 0,~j=1,\cdots,m.
    \end{align*}
    $$
    
    Trong đó, hệ số
    
    $$
    a_{ij} = 
    \begin{cases}
    1,& l_j\le i\le r_j,\\
    0,& \text{otherwise.}
    \end{cases}
    $$
    
    Bài toán gốc không có nghiệm chấp nhận được ban đầu hiển nhiên. Do đó, có thể xét [bài toán đối ngẫu](./linear-programming.md#bài-toán-đối-ngẫu) của nó:
    
    $$
    \begin{align*}
    \max_{y}\; & \sum_{i=1}^n b_iy_i \\
    \text{subject to } & \sum_{i=1}^na_{ij}y_i \le c_j,~j=1,\cdots,m,\\
    & y_i\ge 0,~i=1,\cdots,n.
    \end{align*}
    $$
    
    Bằng cách thêm các biến bù, dễ dàng thu được một nghiệm chấp nhận được ban đầu, có thể bỏ qua trực tiếp pha một và giải bằng phương pháp đơn hình. Theo nguyên lý đối ngẫu, nghiệm thu được chính là nghiệm của bài toán gốc.
    
    ```cpp
    --8<-- "docs/math/code/simplex/simplex_1.cpp"
    ```

## Bài tập

-   [Luogu P13337【Mẫu】Quy hoạch tuyến tính](https://www.luogu.com.cn/problem/P13337)
-   [UOJ#179. Quy hoạch tuyến tính](https://uoj.ac/problem/179)
-   [Luogu P4232 Trò trốn tìm ngoài ý thức](https://www.luogu.com.cn/problem/P4232)
-   [Codeforces 1430 G. Yet Another DAG Problem](https://codeforces.com/problemset/problem/1430/G)
-   [AtCoder Beginner Contest 231 H - Minimum Coloring](https://atcoder.jp/contests/abc231/tasks/abc231_h)

## Tài liệu tham khảo

-   [Phương pháp đơn hình trong quy hoạch tuyến tính【Giải thích siêu chi tiết + Minh họa】](https://www.cnblogs.com/ECJTUACM-873284962/p/7097864.html)
-   [Luận văn Đội tuyển Quốc gia năm 2016](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2016%E8%AE%BA%E6%96%87%E9%9B%86.pdf)
-   Introduction to Algorithms (CLRS)
-   Matoušek, Jiří, and Bernd Gärtner. Understanding and using linear programming. Vol. 1. Berlin: Springer, 2007.
-   Inayatullah, Syed, Nasir Touheed, and Muhammad Imtiaz. "A streamlined artificial variable free version of simplex method." PloS one 10, no. 3 (2015): e0116156.
-   Floudas, Christodoulos A., and Panos M. Pardalos, eds. Encyclopedia of optimization. Springer Science & Business Media, 2008.

[^notation]: Về nguyên tắc, vì mọi vector mặc định là vector cột, nên $(x_B,x_N)$ phải viết là $(x_B^T,x_N^T)^T$. Tuy nhiên để đơn giản hóa ký hiệu, mọi trường hợp tương tự trong bài viết này đều viết thẳng là $(x_B,x_N)$ và lược bỏ ký hiệu chuyển vị.

[^steepest-edge]: Xem kết quả thử nghiệm tại Forrest, John J., and Donald Goldfarb. "Steepest-edge simplex algorithms for linear programming." Mathematical programming 57, no. 1 (1992): 341-374.

[^klee-minty]: Có thể xem một phản ví dụ kinh điển tại Klee, Victor, and George J. Minty. "How good is the simplex algorithm." Inequalities 3, no. 3 (1972): 159-175.

[^random-facet]: Kalai, Gil. "A subexponential randomized simplex algorithm." In Proceedings of the twenty-fourth annual ACM symposium on Theory of computing, pp. 475-482. 1992; Matoušek, Jiří, Micha Sharir, and Emo Welzl. "A subexponential bound for linear programming." Algorithmica 16, no. 4 (1996): 498-516.

[^random-facet-lb]: Friedmann, Oliver, Thomas Dueholm Hansen, and Uri Zwick. "Subexponential lower bounds for randomized pivoting rules for the simplex algorithm." In Proceedings of the forty-third annual ACM symposium on Theory of computing, pp. 283-292. 2011.

[^lexico]: Có thể xem giải thích chi tiết tại [tài liệu bài giảng này](https://misha.fish/archive/docs/3272-fall-2022/lecture8.pdf).
