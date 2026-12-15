## Giới thiệu

**Bảng Young** (Young tableau), còn gọi là ma trận Young, là một đối tượng tổ hợp thường được sử dụng trong lý thuyết biểu diễn và phép tính Schubert.

Bảng Young là một loại ma trận đặc biệt, giúp thuận tiện cho việc nghiên cứu biểu diễn nhóm và các tính chất của nhóm đối xứng cũng như nhóm tuyến tính tổng quát. Bảng Young được nhà toán học Alfred Young thuộc Đại học Cambridge đề xuất lần đầu vào năm 1900. Năm 1903, nhà toán học người Đức Ferdinand Georg Frobenius đã áp dụng nó vào nghiên cứu nhóm đối xứng.

???+ note "Chú thích"
    **Lý thuyết biểu diễn** (Representation theory) là một nhánh của toán học, nghiên cứu các cấu trúc đại số trừu tượng bằng cách biểu diễn các phần tử của chúng dưới dạng biến đổi tuyến tính của không gian vectơ. **Phép tính Schubert** (Schubert calculus) là một nhánh của hình học đại số, được Hermann Schubert đưa ra vào thế kỷ 19 nhằm giải quyết các bài toán đếm trong hình học xạ ảnh.

## Định nghĩa

### Biểu đồ Young

**Biểu đồ Young** (Young diagram, khi biểu diễn bằng các dấu chấm còn gọi là [biểu đồ Ferrers](https://en.wikipedia.org/wiki/Partition_%28number_theory%29#Ferrers_diagram), được giới thiệu trong mục [Số phân hoạch](./combinatorics/partition.md#biểu-đồ-ferrers)) là một tập hợp hữu hạn các ô vuông hoặc ô lưới được căn lề trái, với độ dài các hàng sắp xếp theo thứ tự không tăng. Nếu liệt kê số lượng ô vuông trên mỗi hàng của biểu đồ Young, ta thu được một **phân hoạch số nguyên** (integer partition) $\lambda$ của một số nguyên không âm $n$ (tổng số ô vuông). Do đó, ta có thể coi hình dạng của biểu đồ Young là $\lambda$, vì nó mang thông tin giống hệt như phân hoạch số nguyên tương ứng.

Quan hệ bao hàm giữa các biểu đồ Young định nghĩa một quan hệ [thứ tự bộ phận](../math/order-theory.md#tập-sắp-thứ-tự-bộ-phận) trên tập các phân hoạch số nguyên; quan hệ này có cấu trúc của một [dàn](../math/order-theory.md#tập-có-hướng-và-dàn), gọi là **dàn Young** (Young's lattice). Nếu liệt kê số ô vuông trên mỗi cột của biểu đồ Young, ta sẽ thu được «phân hoạch liên hợp» (hay «phân hoạch chuyển vị») của phân hoạch $\lambda$, và biểu đồ Young tương ứng với nó có thể nhận được bằng cách lấy đối xứng gương biểu đồ Young ban đầu qua đường chéo chính.

Vị trí của mỗi ô vuông trong biểu đồ Young được xác định bởi hai tọa độ đại diện cho **chỉ số hàng** và **chỉ số cột**. Thứ tự cột đi từ trái sang phải, còn thứ tự hàng đi theo chiều số lượng ô vuông giảm dần. Ở đây cần lưu ý rằng, tùy theo thói quen mà có hai cách vẽ biểu đồ Young khác nhau: cách thứ nhất xếp các hàng có ít ô hơn ở phía dưới các hàng có nhiều ô hơn, cách thứ hai xếp các hàng từ lớn đến nhỏ chồng dần lên trên. Do các nước nói tiếng Anh chủ yếu dùng cách vẽ thứ nhất, còn các nước nói tiếng Pháp thường dùng cách thứ hai, nên theo thói quen ta gọi chúng lần lượt là cách vẽ kiểu Anh và cách vẽ kiểu Pháp.

Dưới đây là các cách vẽ khác nhau của biểu đồ Young tương ứng với phân hoạch số nguyên $(5,4,1)$:

-   Cách vẽ kiểu Anh: ![](./images/young-diagram-1.svg)
-   Cách vẽ kiểu Pháp: ![](./images/young-diagram-2.svg)

### Bảng Young

#### Định nghĩa

**Bảng Young** (Young tableau) thu được bằng cách điền các ký hiệu lấy từ một bảng chữ cái nào đó vào các ô của biểu đồ Young; tập ký hiệu này thường cần là một tập có thứ tự toàn phần. Các phần tử được điền vào viết là $x_{1}$,$x_{2}$,$x_{3}$,$\ldots$. Tuy nhiên, để thuận tiện, người ta thường điền trực tiếp các số nguyên dương.

Khi bảng Young mới được áp dụng vào lý thuyết biểu diễn nhóm đối xứng, người ta cho phép điền tùy ý các số nguyên dương phân biệt từ $1$ đến $n$ vào $n$ ô của biểu đồ Young. Nhưng các nghiên cứu hiện nay đa phần sử dụng bảng Young «chuẩn» (standard), tức là trong điều kiện trên, các số ở mỗi hàng và mỗi cột đều tăng nghiêm ngặt. Số lượng bảng Young chuẩn gồm $n$ ô tạo thành dãy [số đối hợp](https://en.wikipedia.org/wiki/Telephone_number_%28mathematics%29):

???+ note "Chú thích"
    **Số đối hợp** (involution number / telephone number) trong toán học là một dãy số nguyên dùng để đếm số cách kết nối $n$ đường dây điện thoại sao cho mỗi đường dây chỉ có thể kết nối với tối đa một đường dây khác. Nó cũng có thể dùng để mô tả số cặp ghép trên đồ thị đầy đủ $n$ đỉnh, số hoán vị gồm $n$ phần tử đối hợp, tổng giá trị tuyệt đối các hệ số của đa thức Hermite, số lượng bảng Young chuẩn có $n$ ô, và tổng bậc của các biểu diễn bất khả quy của nhóm đối xứng.

$1, 1, 2, 4, 10, 26, 76, 232, 764, 2620, 9496, \ldots$ (dãy số [A000085](https://oeis.org/A000085) trong [OEIS](https://en.wikipedia.org/wiki/On-Line_Encyclopedia_of_Integer_Sequences))

Trong các ứng dụng khác, người ta cũng có thể điền các số giống nhau vào biểu đồ Young. Nếu cách điền có các số trên cùng một cột tăng nghiêm ngặt và các số trên cùng một hàng tăng đơn điệu (không giảm), thì bảng Young đó được gọi là **bán chuẩn** (Semistandard Young Tableaux, đôi khi gọi là cột nghiêm ngặt). Dãy ghi lại số lần xuất hiện của mỗi số trong bảng Young gọi là **trọng số** (weight) của bảng Young. Do đó, trọng số của bảng Young chuẩn chắc chắn là $(1,1,\ldots,1)$, vì trong bảng Young chuẩn, mỗi số nguyên dương từ $1$ đến $n$ xuất hiện đúng một lần.

#### Thuật toán chèn cho bảng Young chuẩn

Bảng Young có thể thể hiện trực quan các tính chất của hoán vị. **Thuật toán chèn RSK** cung cấp cầu nối liên hệ giữa bảng Young và hoán vị. Thuật toán này do Robinson, Schensted và Knuth đề xuất.

Gọi $S$ là một bảng Young, định nghĩa $S \leftarrow x$ biểu thị việc chèn $x$ vào bảng Young bắt đầu từ hàng đầu tiên, cụ thể như sau:

1.  Trong hàng hiện tại, tìm số $y$ nhỏ nhất lớn hơn $x$.
2.  Nếu tìm thấy, dùng $x$ thay thế cho $y$, chuyển xuống hàng tiếp theo, gán $x \leftarrow y$ và lặp lại bước 1.
3.  Nếu không tìm thấy, đặt $x$ vào cuối hàng đó và kết thúc. Giả sử $x$ nằm ở hàng $s$ cột $t$, khi đó $(s, t)$ chắc chắn là một ô góc (corner). Một ô $(s, t)$ là ô góc khi và chỉ khi cả $(s + 1, t)$ và $(s, t + 1)$ đều không tồn tại ô nào.

Ví dụ, các bước chèn $3$ vào bảng Young $(2, 5, 9)(6, 7)(8)$ là:

![](./images/young-tableau-insert.svg)

### Các biến thể

Bảng Young không hoàn toàn chuẩn nghiêm ngặt có nhiều biến thể (Variations). Chẳng hạn, bảng Young hàng nghiêm ngặt yêu cầu các số trên cùng một hàng tăng nghiêm ngặt và các số trên cùng một cột tăng đơn điệu, tức là liên hợp của bảng Young cột nghiêm ngặt. Ngoài ra, trong lý thuyết phân hoạch phẳng (plane partitions), người ta thường đổi điều kiện tăng trong các định nghĩa trên thành giảm. Các biến thể khác như bảng Young dạng dải (ribbon tableaux) sẽ gom một số ô thành từng nhóm trước, rồi yêu cầu các ô trong cùng một nhóm phải điền cùng một số.

### Bảng Young lệch

Cho hai biểu đồ Young $\lambda = (\lambda_{1}, \lambda_{2}, \ldots)$ và $\mu = (\mu_{1}, \mu_{2},\ldots)$ thỏa mãn $\lambda$ chứa $\mu$, tức là $\mu_{i} \leq \lambda_{i}$ với mọi $i$. Định nghĩa «biểu đồ Young lệch» $\lambda/\mu$ là tập hợp tất cả các ô trong $\lambda$ trừ đi các ô trong $\mu$, tức là hiệu tập hợp $\lambda \setminus \mu$. Điền các phần tử vào các ô của biểu đồ Young lệch sẽ tạo thành **bảng Young lệch** (Skew tableaux).

Ví dụ, hình dưới đây là một bảng Young lệch chuẩn có hình dạng $(5,4,2,2)/(2,1)$:

![](./images/skew-tableau.svg)

Tương tự, nếu thỏa mãn các số trên cùng một cột tăng nghiêm ngặt và các số trên cùng một hàng tăng đơn điệu, bảng Young lệch đó gọi là **bảng Young lệch bán chuẩn**; nếu bảng Young lệch bán chuẩn thỏa mãn các ô được điền không trùng lặp các số từ $1$ đến $n$ (tổng số ô), thì gọi là **bảng Young lệch chuẩn**. Lưu ý rằng, các cặp $\lambda$ và $\mu$ khác nhau có thể tạo ra cùng một $\lambda/\mu$. Mặc dù phần lớn tính chất của bảng Young lệch chỉ phụ thuộc vào các ô còn lại sau khi lấy hiệu, nhưng vẫn có một số phép toán phụ thuộc vào cách chọn $\lambda$ và $\mu$. Vì vậy, cần xem $\lambda/\mu$ là thông tin bao gồm cả hai phần tử: $\lambda$ và $\mu$. Khi $\mu$ là phân hoạch rỗng (phân hoạch duy nhất của $0$), bảng Young lệch $\lambda/\mu$ trở thành bảng Young $\lambda$.

## Ứng dụng

Bảng Young thường được dùng trong tổ hợp, lý thuyết biểu diễn và hình học đại số để tìm định nghĩa của hàm Schur và các đồng nhất thức liên quan thông qua nhiều phương pháp đếm số lượng bảng Young. Trong các kỳ thi Tin học, thường có các bài toán kiểm tra công thức độ dài móc của bảng Young.

### Độ dài móc

Cho một bảng Young $\pi_{\lambda}$ có tổng cộng $n$ ô, điền $n$ số từ $1$ đến $n$ vào bảng Young sao cho mỗi hàng từ trái sang phải, mỗi cột từ trên xuống dưới đều tăng dần. Ký hiệu $dim_{\pi_{\lambda}}$ là số cách điền thỏa mãn điều kiện này.

Đối với một ô $v$ trong bảng Young, định nghĩa **độ dài móc** (hook length) $\mathrm{hook}(v)$ bằng số ô bên phải cùng hàng cộng với số ô bên dưới cùng cột, rồi cộng thêm 1 (tức chính ô đó).

### Công thức độ dài móc

Nếu dùng $dim_{\lambda}$ để ký hiệu số cách điền như vậy, **công thức độ dài móc** phát biểu rằng số cách điền bằng $n!$ chia cho tích độ dài móc của tất cả các ô.

$$
\dim \pi _{\lambda}={\frac {n!}{\prod_{{x\in Y(\lambda)}}{\mathrm {hook}}(x)}}.
$$

![](./images/young-tableau-2.svg)

Vì vậy, đối với bảng Young của phân hoạch số nguyên $10 = 5 + 4 + 1$ như hình trên, ta có:

$$
\dim \pi _{\lambda }={\frac  {10!}{7\cdot 5\cdot 4\cdot 3\cdot 1\cdot 5\cdot 3\cdot 2\cdot 1\cdot 1}}=288.
$$

cách.

## Bài tập ví dụ

### Bài toán dãy con

Đối với bảng Young $P$, định nghĩa cho một hoán vị $X = x_{1}, \ldots , x_{n}$ từ $1$ đến $n$:

1.  Độ dài hàng đầu tiên trong $P_{X}$ chính là độ dài **dãy con tăng dài nhất (LIS)** của hoán vị $X$. Lưu ý rằng hàng đầu tiên của $P$ không nhất thiết là chính dãy LIS đó, vì vậy không thể dùng trực tiếp tính chất bảng Young để giải các bài toán kiểu như «phân hoạch LIS».

2.  Với một hoán vị $X$ và bảng Young $P_{X}$ do nó tạo ra, nếu $X^R$ là đảo ngược của $X$, thì bảng Young $P_{X^R}$ do $X^R$ tạo ra chính là bảng thu được bằng cách hoán đổi hàng và cột (chuyển vị) của $P_{X}$.

    Ví dụ, với hoán vị $X = 1, 5, 7, 2, 8, 6, 3, 4$ và $X^R = 4, 3, 6, 8, 2, 7, 5, 1$, ta thu được bảng Young $P_{X}$ như sau:

    ![](./images/young-tableau-LIS.svg)

3.  Độ dài cột đầu tiên trong bảng Young $P_{X}$ chính là độ dài **dãy con giảm dài nhất (LDS)** của hoán vị $X$.

Định nghĩa $k-LIS$ và $k-LDS$ là độ dài của dãy con có $LIS/LDS$ không vượt quá $k$, dạng bài toán này cũng có thể giải bằng bảng Young. Với $1-LIS$, hiển nhiên dãy con $1-LIS$ dài nhất chính là $LDS$ của dãy đó, cũng chính là cột đầu tiên của bảng Young; tương tự, tổng độ dài $k$ cột đầu tiên của bảng Young chính là độ dài dãy con $k-LIS$ dài nhất. Chứng minh như sau:

Với một hoán vị $X$ và bảng Young $P$ gồm $m$ hàng của nó, đặt hoán vị $X^∗$ là $(P_{m,1}\ldots,P_{m,λ_{m}},P_{m−1,1}\ldots,P_{1,1}\ldots P_{1,λ_{1}})$ (tức viết lần lượt từng hàng của bảng Young từ dưới lên trên nối tiếp nhau). Khi đó $X$ chắc chắn có thể biến đổi thành $X^*$ thông qua các phép hoán đổi.

Do đó, độ dài dãy con $k-LIS$ dài nhất có thể biểu diễn thành $F(k)=\sum_{i=1}^{m} \min(k,\lambda_{i})$, tức tổng độ dài của $k$ cột đầu tiên.

???+ note "[CTSC2017 Dãy con tăng dài nhất](https://uoj.ac/problem/301)"
    Cho một dãy số $b$ có độ dài $n$. Với dãy $B_{m} = (b_{1}, b_{2},\ldots, b_{m})$, gọi $C$ là một dãy con của $B_{m}$ sao cho độ dài dãy con tăng dài nhất của $C$ không vượt quá $k$. Hỏi độ dài lớn nhất có thể của $C$.

??? note "Ý tưởng giải"
    Nhiều truy vấn có thể xử lý bằng đường quét (Sweep Line), cần duy trì bảng Young cho mỗi tiền tố. Theo kết luận trên, bài toán quy về việc duy trì nhanh tổng độ dài $k$ cột đầu tiên của bảng Young. Nếu duy trì trực tiếp, độ phức tạp là $O(n^2 \log n)$ không thể chấp nhận được. Xét việc duy trì $\sqrt{n}$ cột đầu tiên và $\sqrt{n}$ hàng đầu tiên.
    
    Có thể thấy bảng Young chắc chắn không thể phủ kín hình chữ nhật kích thước $W \times H$ này. Nếu $K \leq W$, ta có thể lấy trực tiếp đáp án; nếu $K > W$, thì phần lớn hơn $W$ chắc chắn nằm trong $H$ hàng đầu tiên. Vì vậy ta có thể xét cách duy trì đồng thời $\sqrt{n}$ cột đầu tiên và $\sqrt{n}$ hàng đầu tiên. Đảo ngược hoán vị này sẽ thu được chuyển vị của bảng Young, nên chỉ cần duy trì thêm $-A_{i}$ cùng lúc là được, độ phức tạp là $O(n \sqrt{n} \log n)$.

???+ note "[BJWC2018 Dãy con tăng dài nhất](https://www.luogu.com.cn/problem/P4484)"
    Cho một hoán vị ngẫu nhiên có độ dài $n$, tính kỳ vọng độ dài dãy con tăng dài nhất của nó.

???+ note "[CF1268B Domino trên biểu đồ Young](https://codeforces.com/problemset/problem/1268/B)"
    Cho một biểu đồ cột có $n$ cột với độ dài $a_{1} ,a_{2},\ldots,a_{n}\,(a_{1} \geq a_{2} \geq \ldots \geq a_{n} \geq 1)$ (biểu đồ Young của $a=[3,2,2,2,1]$). Hãy tìm số lượng tối đa các quân domino ($1 \times 2$ hoặc $2 \times 1$) không chồng lấn có thể đặt vào trong biểu đồ này.

## Tài liệu tham khảo và đọc thêm

1.  [Young Tableau - from Wolfram MathWorld](https://mathworld.wolfram.com/YoungTableau.html)
2.  [Young tableau - Wikipedia](https://en.wikipedia.org/wiki/Young_tableau)
3.  [Hook length formula - Wikipedia](https://en.wikipedia.org/wiki/Hook_length_formula)
4.  Viên Phương Chu (Yuan Fangzhou), [《Bàn sơ lược về ứng dụng của bảng Young trong các kỳ thi Tin học》IOI2019](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2019%E8%AE%BA%E6%96%87%E9%9B%86.pdf), Tuyển tập luận văn Đội dự tuyển Quốc gia Trung Quốc, tr. 202-229
