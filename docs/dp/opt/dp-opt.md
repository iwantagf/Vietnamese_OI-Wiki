## Giới thiệu

Trang này liệt kê một số phương pháp tối ưu hóa quy hoạch động (dynamic programming, DP) phổ biến. Khái niệm tối ưu hóa DP dùng để chỉ việc nhiều bài toán quy hoạch động tuy dễ dàng lập được công thức chuyển trạng thái ngây thơ, nhưng việc tính toán trực tiếp thường có hiệu suất thấp, do đó cần nhờ đến một số kỹ thuật để giảm độ phức tạp thời gian.

Các phương pháp này có mối liên hệ chặt chẽ với nhau, thường chứa đựng những tư tưởng tương đồng và hay cần kết hợp nhiều kỹ thuật cùng lúc. Vì vậy, bài viết này chỉ phân loại một cách tương đối và tập trung giới thiệu những ý tưởng cơ bản nhất.

## Tối ưu hóa bằng các kỹ thuật phổ biến

Phép chuyển trạng thái của nhiều bài toán quy hoạch động có thể được tối ưu bằng các thuật toán và cấu trúc dữ liệu phổ biến.

Dạng kỹ thuật này có hai trường hợp thường gặp. Trong trường hợp thứ nhất, bài toán DP có công thức chuyển trạng thái như sau:

$$
f(i) = F(a_i,\{f(j) : j < i\}).
$$

Trong đó, việc tính toán trạng thái hiện tại $f(i)$ phụ thuộc vào đầu vào hiện tại $a_i$ và toàn bộ trạng thái của dãy trước đó $\{f(j):j < i\}$. Do đó, ta có thể duy trì một cấu trúc dữ liệu, xem mỗi lần tính $f(i)$ như một thao tác truy vấn; và sau khi thu được trạng thái hiện tại $f(i)$, ta thực hiện thêm một thao tác cập nhật để cập nhật cấu trúc dữ liệu đó phục vụ cho các phép chuyển trạng thái về sau.

Trong trường hợp thứ hai, bài toán DP có công thức chuyển trạng thái như sau:

$$
f(i,\cdot) = F(a_i,f(i-1,\cdot)).
$$

Trong đó, mỗi $f(i,\cdot)$ là một mảng hoặc một đối tượng phức tạp hơn. Do đó, mặc dù $f(i,\cdot)$ chỉ phụ thuộc vào một trạng thái duy nhất trước đó, nhưng độ phức tạp của mỗi lần chuyển trạng thái lại rất cao, cần phải dùng cấu trúc dữ liệu và các kỹ thuật khác để tối ưu.

### Tối ưu hóa DP bằng mảng cộng dồn

Trang liên quan: [Mảng cộng dồn (Prefix Sum)](../../basic/prefix-sum.md#mảng-cộng-dồn-prefix-sum)

Nếu việc tính toán trạng thái hiện tại phụ thuộc vào tổng đoạn con của các trạng thái trước đó, thì ta có thể duy trì mảng cộng dồn (Prefix Sum) để tăng tốc độ tính toán. Trong đó, một lớp bài toán liên quan đến mảng cộng dồn nhiều chiều còn được gọi là [SOS DP](../../basic/prefix-sum.md#trường-hợp-đặc-biệt-quy-hoạch-động-tổng-tập-con-sos-dp).

Bài tập:

-   [Luogu P2513 \[HAOI2009\] 逆序对数列](https://www.luogu.com.cn/problem/P2513)
-   [AtCoder Educational DP Contest M - Candies](https://atcoder.jp/contests/dp/tasks/dp_m)

### Tối ưu hóa DP bằng hàng đợi đơn điệu / ngăn xếp đơn điệu

Trang chính: [Tối ưu hóa bằng hàng đợi đơn điệu / ngăn xếp đơn điệu](./monotonic-queue-stack.md)

Nếu trạng thái hiện tại phụ thuộc vào giá trị lớn nhất/nhỏ nhất trên đoạn hoặc các thông tin tương tự của trạng thái trước đó, ta có thể duy trì hàng đợi đơn điệu hoặc ngăn xếp đơn điệu để tăng tốc độ tính toán.

### Tối ưu hóa DP bằng Segment Tree / Fenwick Tree { #tối-ưu-hóa-dp-bằng-cây-phân-đoạn--cây-chỉ-số-nhị-phân }

Trang liên quan: [Segment Tree](../../ds/seg.md), [Fenwick Tree (BIT)](../../ds/fenwick.md)

Nếu mỗi lần chuyển trạng thái, thao tác truy vấn là tính tổng, giá trị lớn nhất/nhỏ nhất trên một đoạn nào đó, hoặc thao tác cập nhật liên quan đến cập nhật trên đoạn, ta có thể duy trì Segment Tree hoặc Fenwick Tree (BIT) để tăng tốc độ tính toán.

Bài tập:

-   [AtCoder Educational DP Contest Q - Flowers](https://atcoder.jp/contests/dp/tasks/dp_q)
-   [AtCoder Educational DP Contest W - Intervals](https://atcoder.jp/contests/dp/tasks/dp_w)
-   [Codeforces 115 E. Linear Kingdom Races](https://codeforces.com/problemset/problem/115/E)

### Tối ưu hóa DP bằng CDQ

Trang chính: [Tối ưu hóa DP bằng CDQ](../../misc/cdq-divide.md#chia-để-trị-cdq-tối-ưu-hóa-chuyển-trạng-thái-quy-hoạch-động-1d1d)

Tương tự như phần trước, ta xem toàn bộ quá trình DP như một chuỗi các thao tác truy vấn và cập nhật. Đối với một số bài toán, việc tính toán tuần tự có độ phức tạp quá cao; ta có thể xử lý ngoại tuyến (offline) toàn bộ quá trình truy vấn và cập nhật, sử dụng chia để trị CDQ để tăng tốc độ tính toán.

Tối ưu hóa DP bằng CDQ cũng thường gặp trong các dạng bài toán sau:

-   [Tối ưu hóa DP bằng bao lồi dựa trên CDQ](./slope.md#tối-ưu-hóa-dp-bằng-tìm-kiếm-nhị-phân--cdq--cây-cân-bằng)
-   [Tối ưu hóa DP có tính đơn điệu điểm quyết định bằng chia để trị](./quadrangle.md#chia-để-trị)

### Tối ưu hóa DP bằng Binary Lifting { #tối-ưu-hóa-dp-bằng-nâng-nhị-phân }

Trang liên quan: [Binary Lifting](../../basic/binary-lifting.md)

Trong một số bài toán, ta cần đặt trạng thái $f(i)$ là kết quả thu được khi thực hiện $2^i$ lần chuyển trạng thái kể từ trạng thái ban đầu. Kỹ thuật này sử dụng tư tưởng Binary Lifting để chuyển đổi bài toán gốc, nên thường được gọi là tối ưu hóa DP bằng Binary Lifting.

Đôi khi, những bài toán DP có công thức chuyển trạng thái tương tự như

$$
f(i,j) = f(i-1,f(i-1,j))
$$

cũng được gọi là DP Binary Lifting (hoặc tối ưu hóa DP bằng Binary Lifting).

Bài tập:

-   [Luogu P1081 \[NOIP 2012 提高组\] 开车旅行](https://www.luogu.com.cn/problem/P1081)
-   [Luogu P1613 跑路](https://www.luogu.com.cn/problem/P1613)
-   [Luogu P4739 \[CERC2017\] Donut Drone](https://www.luogu.com.cn/problem/P4739)

## Tối ưu hóa bằng cấu trúc bài toán

Nhiều bài toán quy hoạch động sở hữu các tính chất cấu trúc như tính lồi, tính đơn điệu,... Khai thác hợp lý các tính chất này giúp giải quyết bài toán một cách nhanh chóng.

### Tối ưu hóa DP bằng bao lồi (Convex Hull Trick)

Trang chính: [Tối ưu hóa bằng bao lồi](./slope.md)

Tương tự phương pháp tối ưu đã giới thiệu ở mục trước, bằng cách tận dụng tính lồi của bài toán, ta có thể duy trì bao lồi để tăng tốc mỗi lần chuyển trạng thái.

### Tối ưu hóa DP bằng bất đẳng thức tứ giác

Trang chính: [Tối ưu hóa bất đẳng thức tứ giác](./quadrangle.md)

Các bài toán DP có hàm chi phí thỏa mãn bất đẳng thức tứ giác thường thỏa mãn một dạng tính đơn điệu của điểm quyết định nào đó. Tận dụng đặc tính này, có rất nhiều phương pháp chuyên biệt giúp giảm độ phức tạp tính toán. Các dạng bài toán phổ biến bao gồm bài toán tính đơn điệu điểm quyết định một chiều, bài toán chia đoạn, bài toán gộp đoạn,...

### Tối ưu hóa DP bằng Slope Trick

Trang chính: [Slope Trick](./slope-trick.md)

Trong một số bài toán, hiệu phân (tức hệ số góc) của hàm trạng thái dễ duy trì hơn trong quá trình chuyển trạng thái. Kỹ thuật tối ưu này cũng thường đòi hỏi bài toán có tính lồi.

### Tối ưu hóa DP bằng WQS Binary Search / Tối ưu hóa lồi

Trang chính: [WQS Binary Search](./wqs-binary-search.md)

Đối với các bài toán DP tối ưu hóa có ràng buộc về số lượng, nếu khi bỏ qua ràng buộc số lượng thì bài toán dễ giải hơn, đồng thời giá trị tối ưu là một hàm lồi theo ràng buộc đó, thì ta có thể dùng WQS Binary Search để đơn giản hóa việc tính toán.

## Tối ưu hóa bằng phương pháp toán học

Phép chuyển trạng thái của nhiều bài toán quy hoạch động có thể được tăng tốc thông qua các công cụ toán học.

### Tối ưu hóa DP bằng lũy thừa nhanh ma trận

Trang liên quan: [Lũy thừa nhanh](../../math/binary-exponentiation.md)

Nếu công thức chuyển trạng thái của bài toán DP có thể viết dưới dạng tự trị (autonomous)

$$
f(i) = F(f(i-1)),
$$

tức là trạng thái hiện tại $f(i)$ chỉ phụ thuộc vào trạng thái ngay trước đó $f(i-1)$ mà không phụ thuộc vào các đầu vào khác, thì ta có thể dùng trực tiếp lũy thừa nhanh để tăng tốc tính toán

$$
f(n) = F^n(f(0))
$$

nhằm thu được đáp án cuối cùng. Do thao tác đơn lẻ $F$ thường có thể viết dưới dạng ma trận, nên phương pháp tối ưu này thường được gọi là tối ưu hóa DP bằng lũy thừa nhanh ma trận. Thực tế, bất kỳ phép biến đổi nào thỏa mãn tính chất kết hợp (tức là bất kỳ phần tử nào trong một [vị nhóm (Monoid)](../../math/algebra/basic.md#nhóm)) đều có thể áp dụng phương pháp này để tăng tốc.

Bài tập:

-   [Luogu P1397 \[NOI2013\] 矩阵游戏](https://www.luogu.com.cn/problem/P1397)
-   [Luogu P3176 \[HAOI2015\] 数字串拆分](https://www.luogu.com.cn/problem/P3176)
-   [Codeforces 576 D. Flights for Regular Customers](https://codeforces.com/problemset/problem/576/D)
-   [Luogu P6772 \[NOI2020\] 美食家](https://www.luogu.com.cn/problem/P6772)

### Tối ưu hóa DP bằng FFT

Trang liên quan: [FFT](../../math/poly/fft.md)

Nếu công thức chuyển trạng thái của bài toán DP có dạng tích chập (convolution), thì ta có thể cân nhắc dùng FFT để tăng tốc chuyển trạng thái. Tất nhiên, tùy vào từng bài toán cụ thể, ta cũng có thể phải sử dụng thêm các kỹ thuật đa thức khác.

Bài tập:

-   [Codeforces 553 E. Kyoya and Train](https://codeforces.com/contest/553/problem/E)
-   [Codeforces 1784 D. Wooden Spoon](https://codeforces.com/problemset/problem/1784/D)

### Tối ưu hóa DP bằng nội suy Lagrange

Trang liên quan: [Nội suy Lagrange](../../math/numerical/interp.md#phương-pháp-nội-suy-lagrange)

Hàm trạng thái $f(i,j)$ của một số bài toán DP là một hàm đa thức bậc $k$ theo $j$. Khi đó, ta có thể tính trực tiếp giá trị của nó tại $k+1$ điểm bằng cách vét cạn, rồi thông qua nội suy Lagrange để tìm ra biểu thức của $f(i,\cdot)$, từ đó tối ưu phép chuyển trạng thái hoặc thậm chí thu được ngay đáp án.

Bài tập:

-   [Luogu P5223 Function](https://www.luogu.com.cn/problem/P5223)
-   [Luogu P4463 \[集训队互测 2012\] calc](https://www.luogu.com.cn/problem/P4463)
-   [Luogu P5469 \[NOI2019\] 机器人](https://www.luogu.com.cn/problem/P5469)

## Tối ưu hóa thông qua đơn giản hóa trạng thái

Ngoài việc tối ưu phép chuyển trạng thái, ta còn có thể giảm độ phức tạp tính toán bằng cách đơn giản hóa trạng thái.

### DP of DP và tối tiểu hóa DFA { #dp-lồng-dp-và-tối-tiểu-hóa-dfa }

Trang chính: [DP of DP](../dp-of-dp.md), [Tối tiểu hóa DFA](../../misc/fsm.md#tối-thiểu-hóa-dfa)

Hàm trạng thái của một số bài toán DP có thể viết dưới dạng $f(i,x)$, nhưng phép chuyển trạng thái của bản thân $x$ lại khá phức tạp, thậm chí có thể phụ thuộc vào một bài toán DP khác. Đối với dạng bài toán này, trước tiên ta có thể xây dựng automaton cho phép chuyển của trạng thái $x$, dùng tối tiểu hóa DFA để giảm số lượng trạng thái, sau đó mới thực hiện DP ở tầng ngoài.

### Tối ưu hóa thiết kế trạng thái DP

Trang chính: [Tối ưu hóa thiết kế trạng thái](./state.md)

Một số bài toán đặc biệt có thể giảm đáng kể số lượng trạng thái nhờ cách thiết kế trạng thái khéo léo.

## Đọc thêm

-   [DP 优化方法大杂烩 by Alex Wei](https://www.cnblogs.com/alex-wei/p/DP_Involution.html)
