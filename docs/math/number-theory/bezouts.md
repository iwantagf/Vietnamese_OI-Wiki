Định lý Bézout cho thấy mối liên hệ sâu sắc giữa ước chung lớn nhất và tổ hợp tuyến tính nguyên, là một trong những kết quả cơ bản và quan trọng nhất của lý thuyết số. Dựa trên định lý này, bài viết sẽ tiếp tục thảo luận về phương pháp giải phương trình Diophantine tuyến tính.

## Định lý Bézout

**Định lý Bézout** (Bézout's lemma), còn được dịch là bổ đề Bézout hoặc gọi là đẳng thức Bézout (Bézout's identity), đưa ra điều kiện cần và đủ để một số nguyên có thể biểu diễn dưới dạng tổ hợp tuyến tính với hệ số nguyên của hai số nguyên.

???+ note "Định lý Bézout"
    Cho $a,b$ là hai số nguyên không đồng thời bằng không. Khi đó, với mọi số nguyên $x,y$, luôn có $\gcd(a,b)\mid ax+by$; hơn nữa, tồn tại các số nguyên $x,y$ sao cho $ax+by=\gcd(a,b)$.

??? note "Chứng minh"
    Đặt $d=\gcd(a,b)$. Vì $d\mid a,b$, nên tồn tại các số nguyên $u,v$ sao cho $a=du,~b=dv$. Do đó, ta luôn có
    
    $$
    ax + by = d(ux+vy).
    $$
    
    Điều này chứng tỏ $d\mid ax+by$.
    
    Ngược lại, ta cần chứng minh tồn tại $x,y$ sao cho đẳng thức xảy ra. Do $\gcd(a,b)=\gcd(-a,b)=\gcd(a,-b)$, nên không mất tính tổng quát, ta có thể giả sử $a,b$ đều không âm. Nếu một trong hai số $a,b$ bằng $0$, chẳng hạn $b=0$, thì ước chung lớn nhất của chúng là $d=a$, hiển nhiên có $(x,y)=(1,0)$ thỏa mãn đẳng thức. Tiếp theo, xét trường hợp $a,b$ đều khác không, khi đó $a,b$ đều là số nguyên dương.
    
    Xét quá trình thực hiện thuật toán Euclid (chia lấy dư liên tiếp), ta có
    
    $$
    \begin{aligned}
    a   &= q_1b   + r_1, && 0\le r_1 < b,\\
    b   &= q_2r_1 + r_2, && 0\le r_2 < r_1,\\
    r_1 &= q_3r_2 + r_3, && 0\le r_3 < r_2,\\
        & \cdots \\
    r_{n-3} &= q_{n-1}r_{n-2} + r_{n-1}, && 0\le r_{n-1} < r_{n-2},\\
    r_{n-2} &= q_nr_{n-1} + r_n,         && 0\le r_n     < r_{n-1},\\
    r_{n-1} &= q_{n+1}r_n.
    \end{aligned}
    $$
    
    Vì ước chung lớn nhất là $d$, nên ở bước chia cuối cùng, chắc chắn phải có $r_n=d$. Do đó, đẳng thức áp chót có thể viết thành
    
    $$
    d = r_n = r_{n-2} - q_nr_{n-1}.
    $$
    
    Từ đẳng thức thứ ba tính từ dưới lên, ta rút ra
    
    $$
    r_{n-1} = r_{n-3} - q_{n-1}r_{n-2}
    $$
    
    Rồi thay vào biểu thức trên để khử $r_{n-1}$:
    
    $$
    \begin{aligned}
    d &= r_{n-2} - q_n(r_{n-3} - q_{n-1}r_{n-2}) \\
    &= (1 + q_nq_{n-1})r_{n-2} - q_nr_{n-3}.
    \end{aligned}
    $$
    
    Tương tự, ta có thể khử dần tất cả các số dư $r_{n-2},r_{n-3},\cdots,r_2,r_1$, cuối cùng thu được
    
    $$
    d = xa + yb.
    $$
    
    Điều này chứng minh được sự tồn tại của $x,y$ sao cho $ax+by=d$. Từ phân tích ở trên, mệnh đề ban đầu đã được chứng minh.

Ở đây, chứng minh về sự tồn tại mang tính kiến thiết, đồng thời cung cấp một phương pháp tính các hệ số đó. Phương pháp tính này chính là [Thuật toán Euclid mở rộng](./gcd.md#thuật-toán-euclid-mở-rộng).

Xét trường hợp đặc biệt của định lý Bézout khi $\gcd(a,b)=1$, ta thu được hệ quả sau:

???+ note "Hệ quả"
    Hai số nguyên $a,b$ nguyên tố cùng nhau khi và chỉ khi tồn tại các số nguyên $x,y$ sao cho $ax+by=1$.

### Trường hợp nhiều số nguyên

Định lý Bézout có thể được tổng quát hóa cho trường hợp nhiều số nguyên.

???+ note "Định lý"
    Cho $a_1,a_2,\cdots,a_n$ là các số nguyên không đồng thời bằng không. Khi đó, với mọi số nguyên $x_1,x_2,\cdots,x_n$, luôn có $\gcd(a_1,a_2,\cdots,a_n)\mid a_1x_1+a_2x_2+\cdots+a_nx_n$; hơn nữa, tồn tại các số nguyên $x_1,x_2,\cdots,x_n$ sao cho $\gcd(a_1,a_2,\cdots,a_n)=a_1x_1+a_2x_2+\cdots+a_nx_n$.

??? note "Chứng minh"
    Sử dụng tính chất $\gcd(a_1,a_2,\cdots,a_n)=\gcd(\gcd(a_1,a_2,\cdots,a_{n-1}),a_n)$, ta chỉ cần quy nạp theo $n$ là được.

### Bài tập ví dụ

???+ example "[Codeforces 510 D. Fox And Jumping](https://codeforces.com/problemset/problem/510/D)"
    Cho $n\le 300$ tấm thẻ, mỗi tấm có giá trị $l_i$ và chi phí $c_i$. Trên một dải giấy dài vô hạn, bạn có thể chọn trả $c_i$ đồng để mua thẻ $i$, từ đó về sau có thể nhảy sang trái hoặc sang phải $l_i$ đơn vị bao nhiêu lần tùy ý. Hỏi bạn cần tốn ít nhất bao nhiêu tiền để có thể nhảy tới mọi vị trí trên dải giấy. Nếu không thể, hãy xuất ra $-1$.

??? note "Lời giải"
    Phân tích bài toán, ta thấy muốn nhảy được tới mọi ô thì các số được chọn $l_{i_1}, \cdots, l_{i_k}$ phải có thể cộng hoặc trừ nhiều lần để cho ra giá trị tuyệt đối bằng $1$. Tức là, tồn tại các số nguyên $x_1, \cdots, x_k$ sao cho $l_{i_1} x_1 + \cdots + l_{i_k} x_k = 1$. Theo định lý Bézout cho nhiều số nguyên, điều này tương đương với việc chọn một số phần tử từ mảng $l_1, \cdots, l_n$ sao cho ước chung lớn nhất của chúng bằng $1$, đồng thời tổng chi phí là nhỏ nhất.
    
    **Cách giải 1**: Coi việc tìm tổng chi phí nhỏ nhất là bài toán đường đi ngắn nhất, có thể giải bằng thuật toán Dijkstra. Mỗi đỉnh của đồ thị lưu trữ giá trị ước chung lớn nhất hiện tại. Đỉnh xuất phát của đồ thị là $0$, và đỉnh đích cần đến là $1$. Ở mỗi bước, từ đỉnh hiện tại $x$, ta đi theo cạnh có độ dài $c_i$ tới đỉnh $\gcd(x,l_i)$. Độ phức tạp thời gian của thuật toán này là $O(n^2\log n)$.
    
    **Cách giải 2**: Việc chọn một số phần tử từ mảng $l_1, \cdots, l_n$ thỏa mãn ước chung lớn nhất bằng $1$ và có tổng chi phí nhỏ nhất gợi liên tưởng đến bài toán cái túi 0-1 (0-1 Knapsack).
    
    Đặt $f_{i, j}$ là chi phí nhỏ nhất khi xét $i$ số đầu tiên và có ước chung lớn nhất là $j$, ta có công thức truy hồi:
    
    $$
    f_{i, j} = \min\left\{f_{i - 1, j},~\min_{\gcd(k, l_i) = j}\{f_{i - 1, k} + c_i\}\right\}.
    $$
    
    Sau khi Quy hoạch động (DP), tổng chi phí cuối cùng chính là $f_{n, 1}$.
    
    Giống như bài toán cái túi 0-1 thông thường, ta có thể tối ưu bằng mảng lăn để bỏ chiều thứ nhất. Hơn nữa, ở đây số lượng các ước chung lớn nhất $j$ có thể tạo thành từ 300 số là rất thưa, nên có thể dùng bảng băm (hash table) để lưu trữ.
    
    Thực tế, đồ thị được dựng trong Cách giải 1 chính là đồ thị chuyển trạng thái của Quy hoạch động trong Cách giải 2; Cách giải 2 tương đương với việc dùng Quy hoạch động để tìm đường đi ngắn nhất trên đồ thị có hướng không chu trình (DAG), do đó Cách giải 1 và Cách giải 2 là tương đương nhau. Tuy nhiên, Cách giải 2 không cần lưu trữ toàn bộ đồ thị, đồng thời độ phức tạp thời gian của DP là $O(n + m)$ (trong đó $m$ là số cạnh của đồ thị chuyển trạng thái), thấp hơn so với thuật toán Dijkstra, nên Cách giải 2 tối ưu hơn cả về thời gian lẫn không gian.

## Phương trình Diophantine tuyến tính

**Phương trình Diophantine tuyến tính** (linear Diophantine equation) là phương trình nghiệm nguyên có dạng

$$
a_1x_1 + a_2x_2 + \cdots + a_nx_n = b
$$

trong đó $a_1,a_2,\cdots,a_n$ đều là các số nguyên. Mục tiêu của phần này là tìm toàn bộ nghiệm nguyên của phương trình trên.

### Trường hợp hai biến

Trước hết, xét phương trình Diophantine tuyến tính hai ẩn:

$$
a_1x_1 + a_2x_2 = b.
$$

Định lý Bézout chỉ ra rằng phương trình này có nghiệm khi và chỉ khi

$$
d = \gcd(a_1,a_2) \mid b.
$$

Tiếp theo, giả sử điều kiện này thỏa mãn. Sử dụng thuật toán Euclid mở rộng, ta có thể tìm được một cặp nghiệm nguyên $(x_1^*,x_2^*)$ của phương trình $a_1x_1 + a_2x_2 = d$. Từ đó, ta thu được một nghiệm riêng của phương trình ban đầu:

$$
(x_1^\circ,x_2^\circ) = \left(\frac{b}{d}x_1^*,\frac{b}{d}x_2^*\right).
$$

Để tìm tất cả các nghiệm, ta có thể lấy phương trình ban đầu trừ đi đồng nhất thức $a_1x_1^\circ+a_2x_2^\circ = b$, khi đó thu được

$$
a_1(x_1 - x_1^\circ) + a_2(x_2 - x_2^\circ) = 0.
$$

Đây là một phương trình Diophantine tuyến tính thuần nhất đối với $(x_1-x_1^\circ,x_2-x_2^\circ)$, nó có nghiệm tổng quát là

$$
(x_1-x_1^\circ,x_2-x_2^\circ) = \left(t\dfrac{a_2}{d},-t\dfrac{a_1}{d}\right).\quad(t\in\mathbf Z)
$$

Do đó, nghiệm tổng quát của phương trình ban đầu chính là

$$
(x_1,x_2) = \left(x_1^\circ + t\dfrac{a_2}{d},x_2^\circ - t\dfrac{a_1}{d}\right).\quad(t\in\mathbf Z)
$$

Đây là một dãy các điểm nguyên phân bố cách đều nhau trên đường thẳng $a_1x_1+a_2x_2 = b$.

### Trường hợp nhiều biến

Sau khi giải quyết xong trường hợp hai ẩn, trường hợp nhiều ẩn cũng trở nên dễ dàng. Đối với phương trình Diophantine tuyến tính $n$ ẩn

$$
a_1x_1 + a_2x_2 + \cdots + a_nx_n = b,\quad (n>2)
$$

theo định lý Bézout, phương trình có nghiệm khi và chỉ khi

$$
\gcd(a_1,a_2,\cdots,a_n) \mid b.
$$

Tương tự trường hợp hai ẩn, nghiệm tổng quát của phương trình Diophantine tuyến tính nhiều ẩn cũng có thể viết dưới dạng

$$
(x_1^\circ,x_2^\circ,\cdots,x_n^\circ) + \sum_{k=1}^{n-1} t_k(x_1^{(k)},x_2^{(k)},\cdots,x_n^{(k)})
$$

trong đó, $x^\circ$ là một nghiệm riêng, và $x^{(k)}$ là $(n-1)$ nghiệm độc lập tuyến tính của phương trình thuần nhất tương ứng.

Để tìm dạng cụ thể của nghiệm tổng quát, ta có thể quy phương trình $n$ ẩn về phương trình $(n-1)$ ẩn. Đặt $d_1 = \gcd(a_1,a_2)$, khi đó theo định lý Bézout, tập hợp mọi giá trị của $a_1x_1+a_2x_2$ chính là tất cả các bội của $d_1$. Vì vậy, trước tiên ta có thể giải phương trình Diophantine tuyến tính $(n-1)$ ẩn:

$$
d_1y_1 + a_3x_3 + a_4x_4 + \cdots + a_nx_n = b.
$$

Giả sử nghiệm tổng quát thu được của nó là

$$
\begin{aligned}
y_1 &= y_1^\circ + \sum_{k=2}^{n-1}t_ky_1^{(k)}, \\
x_i &= x_i^\circ + \sum_{k=2}^{n-1}t_kx_i^{(k)},\quad i=3,\cdots,n.
\end{aligned}
$$

Gọi $(x_1^*,x_2^*)$ là một nghiệm riêng của $a_1x_1+a_2x_2=d_1$, khi đó theo thảo luận ở mục trước, nghiệm tổng quát của phương trình Diophantine tuyến tính hai ẩn $a_1x_1+a_2x_2=d_1y_1$ theo hai biến $x_1,x_2$ chính là

$$
x_1 = x_1^*y_1 + t_1\dfrac{a_2}{d_1},~x_2 = x_2^*y_1 - t_1\dfrac{a_1}{d_1}.
$$

Thay biểu thức của $y_1$ vào, ta thu được nghiệm tổng quát của phương trình ban đầu

$$
\begin{aligned}
x_1 &= x_1^*y_1^\circ + t_1\dfrac{a_2}{d_1} + \sum_{k=2}^{n-1}t_kx_1^*y_1^{(k)}, \\
x_2 &= x_2^*y_1^\circ - t_1\dfrac{a_1}{d_1} + \sum_{k=2}^{n-1}t_kx_2^*y_1^{(k)}, \\
x_i &= x_i^\circ + \sum_{k=2}^{n-1}t_kx_i^{(k)},\quad i=3,\cdots,n.
\end{aligned}
$$

## Bài toán đồng xu Frobenius

Định lý Bézout đưa ra điều kiện cần và đủ để một số nguyên có thể được biểu diễn tuyến tính bởi một số số nguyên khác. Liên quan mật thiết đến điều này là **Bài toán đồng xu Frobenius** (Frobenius coin problem):

-   Nếu có các loại đồng xu với các mệnh giá nguyên là $a_1,a_2,\cdots,a_n$ và $\gcd(a_1,a_2,\cdots,a_n)=1$, thì số nguyên lớn nhất không thể tạo thành từ các đồng xu này là bao nhiêu?

Cũng là xét xem khi nào số nguyên $k$ có thể biểu diễn dưới dạng $a_1x_1+a_2x_2+\cdots+a_nx_n$, nhưng trong định lý Bézout thì $x_i$ có thể là số nguyên bất kỳ, còn trong bài toán đồng xu Frobenius thì $x_i$ chỉ có thể là số tự nhiên.

Trường hợp chỉ có một loại đồng xu là tầm thường, vì chỉ có thể có $a_1=1$, mọi số tự nhiên đều có thể biểu diễn qua nó. Còn trường hợp $n>2$ lại quá phức tạp, vì vậy phần này chỉ thảo luận trường hợp $n=2$.

### Định lý Sylvester

Năm 1882, Sylvester đã giải quyết hoàn toàn bài toán đồng xu Frobenius khi $n = 2$:

???+ note "Định lý (Sylvester)"
    Đối với hai số nguyên dương nguyên tố cùng nhau $a_1,a_2$, số nguyên lớn nhất không thể viết dưới dạng $a_1x_1+a_2x_2~(x_1,x_2\in\mathbf N)$ là $C = a_1a_2 - a_1 - a_2$. Hơn nữa, với mọi $k\in\mathbf Z$, trong hai số nguyên $k$ và $C-k$ có đúng một số có thể viết được dưới dạng đó.

Để thuận tiện trình bày, ta gọi một số nguyên có thể viết dưới dạng $a_1x_1+a_2x_2~(x_1,x_2\in\mathbf N)$ là **biểu diễn được**.

??? note "Chứng minh 1"
    Do $a_1,a_2$ nguyên tố cùng nhau, với mọi số nguyên $k$, phương trình $a_1x_1+a_2x_2=k$ luôn có nghiệm, và nghiệm tổng quát là
    
    $$
    (x_1,x_2) = (x_1^\circ + ta_2, x_2^\circ - ta_1).\quad(t\in\mathbf Z)
    $$
    
    Chọn $t$ là thương của phép chia có dư $x_2^\circ$ cho $a_1$, khi đó số dư $x_2 = x_2^\circ-ta_1$ nằm trong khoảng từ $0$ đến $a_1-1$. Xét cặp nghiệm $(x_1,x_2)$ thu được lúc này. Vì $x_2$ là giá trị nguyên không âm nhỏ nhất mà nó có thể nhận, nên $k$ biểu diễn được khi và chỉ khi $x_1\ge 0$.
    
    **Bước 1**: Chứng minh mọi số nguyên lớn hơn $C$ đều biểu diễn được.
    
    Khi $k > C$, ta có
    
    $$
    a_1x_1 = k - a_2x_2 > C - a_2(a_1-1) = -a_1.
    $$
    
    Do đó, $x_1 > -1$, nghĩa là $x_1\ge 0$. Điều này chứng tỏ $(x_1,x_2)$ là một cặp nghiệm số tự nhiên. Khi đó, $k$ có thể viết dưới dạng yêu cầu.
    
    **Bước 2**: Chứng minh $C$ không biểu diễn được. Từ đó suy ra $C$ là số nguyên lớn nhất không biểu diễn được, và $k$ cùng $C-k$ không thể đồng thời biểu diễn được.
    
    Chứng minh bằng phản chứng. Giả sử $C$ biểu diễn được, tức là tồn tại $x_1,x_2\in\mathbf N$ sao cho $a_1x_1+a_2x_2=C$. Thay biểu thức của $C$ vào, ta có
    
    $$
    a_1a_2 = a_1(x_1+1) + a_2(x_2+1).
    $$
    
    Do đó, $a_2\mid (x_1+1)$ và $a_1\mid (x_2+1)$. Lại vì $x_1+1,x_2+1$ đều là các số dương, nên ta có
    
    $$
    a_1a_2 \ge a_1a_2 + a_2a_1 = 2a_1a_2.
    $$
    
    Mâu thuẫn. Điều này chứng tỏ $C$ không biểu diễn được. Kết hợp với Bước 1, nó chính là số nguyên lớn nhất không biểu diễn được.
    
    Nếu $k$ và $C-k$ đều biểu diễn được, thì khi cộng các hệ số trong biểu diễn của $k$ và $C-k$ lại, ta sẽ thu được các hệ số biểu diễn cho $C$, điều này mâu thuẫn với việc $C$ không biểu diễn được, vậy nên trong $k$ và $C-k$ có nhiều nhất một số biểu diễn được.
    
    **Bước 3**: Chứng minh nếu $k$ không biểu diễn được, thì $C-k$ chắc chắn biểu diễn được.
    
    Gọi $(x_1,x_2)$ là nghiệm nguyên của phương trình $a_1x_1+a_2x_2=k$ đã chọn ở trên. Khi đó, như đã chứng minh ở trên, việc $k$ không biểu diễn được tương đương với $x_1<0$. Vì vậy, ta có
    
    $$
    C - k = a_1a_2 - a_1 - a_2 - a_1x_1 - a_2x_2 = a_1(-1-x_1) + a_2(a_1-1-x_2).
    $$
    
    Trong đó, $-1-x_1$ và $a_1-1-x_2$ đều là các số nguyên không âm, nên $C-k$ biểu diễn được.

??? note "Chứng minh 2"
    Ở đây chỉ chứng minh $C=a_1a_2-a_1-a_2$ là số nguyên lớn nhất không biểu diễn được, chứng minh các phần còn lại tương tự Chứng minh 1.
    
    Xét theo modulo $a_2$, tìm số tự nhiên biểu diễn được nhỏ nhất trong mỗi lớp thặng dư. Vì các số tự nhiên khác nhau trong cùng một lớp thặng dư có thể chuyển đổi qua lại cho nhau bằng cách cộng trừ một số lần $a_2$, nên khi xét số biểu diễn được nhỏ nhất, ta chỉ cần xét khả năng cộng trừ $a_1$ là đủ. Do $a_1$ và $a_2$ nguyên tố cùng nhau, nên số tự nhiên biểu diễn được nhỏ nhất trong mỗi lớp thặng dư chính là các bội của $a_1$:
    
    $$
    0,~a_1,~2a_1,~\cdots,~(a_2-1)a_1.
    $$
    
    Do đó, số lớn nhất không biểu diễn được là
    
    $$
    \max_{0\le i < a_2} ia_1 - a_2 = (a_2-1)a_1 - a_2 = C.
    $$

### Ý nghĩa hình học

Coi phương trình $a_1x_1 + a_2x_2 = k$ là một đường thẳng. Khi đó, $k$ biểu diễn được khi và chỉ khi đường thẳng này đi qua ít nhất một điểm nguyên trong góc phần tư thứ nhất (tính cả các trục tọa độ). Khi $k < a_1a_2$, đường thẳng này đi qua nhiều nhất một điểm nguyên trong góc phần tư thứ nhất. Do đó, với $0\le k < a_1a_2$, số nguyên $k$ biểu diễn được khi và chỉ khi đường thẳng này đi qua đúng một điểm nguyên trong góc phần tư thứ nhất.

Vì vậy, với $k < a_1a_2$, số lượng các số tự nhiên nhỏ hơn hoặc bằng $k$ mà biểu diễn được chính xác bằng số lượng điểm nguyên nằm dưới đường thẳng $a_1x_1 + a_2x_2 = k$ trong góc phần tư thứ nhất (tính cả các điểm trên biên). Số lượng này bằng

$$
\sum_{i=0}^{\lfloor k / a_1 \rfloor} \left(\left\lfloor\dfrac{k-ia_1}{a_2}\right\rfloor+1\right).
$$

Đây là bài toán đếm điểm nguyên dưới đường thẳng kinh điển, có thể giải trong thời gian $O(\log\min\{a_1,a_2,k\})$ bằng [Thuật toán tựa Euclid](./euclidean.md#thuật-toán-tựa-euclid).

### Bài tập

-   [Luogu P3951 NOIP2017 Nâng cao - Nghi vấn của Tiểu Khải / Lanqiao Cup 2013 Tỉnh - Số không thể mua được](https://www.luogu.com.cn/problem/P3951)