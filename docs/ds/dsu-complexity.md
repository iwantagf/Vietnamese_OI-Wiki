author: orzAtalod

Nội dung phần này được trích dẫn và chỉnh sửa từ [时间复杂度 - 势能分析浅谈](https://www.luogu.com.cn/blog/Atalod/shi-jian-fu-za-du-shi-neng-fen-xi-qian-tan) (tiếng Trung), đã được sự đồng ý và ủy quyền của tác giả gốc.

## Định nghĩa

### Hàm Ackermann

Ở đây, trước tiên ta đưa ra định nghĩa của $\alpha(n)$. Để đưa ra định nghĩa này, trước hết ta định nghĩa $A_k(j)$.

Định nghĩa $A_k(j)$ như sau:

$$
A_k(j)=\left\{
\begin{aligned}
&j+1& &k=0&\\
&A_{k-1}^{(j+1)}(j)& &k\geq1&
\end{aligned}
\right.
$$

tức là hàm Ackermann.

Trong đó, $f^i(x)$ biểu thị việc áp dụng hàm $f$ liên tiếp lên $x$ đúng $i$ lần, tức là $f^0(x)=x$, $f^i(x)=f(f^{i-1}(x))$.

Tiếp theo, định nghĩa $\alpha(n)$ là giá trị nguyên nhỏ nhất sao cho $A_{\alpha(n)}(1)\geq n$. Lưu ý rằng trước đây ta từng mô tả nó là $A_{\alpha(n)}(\alpha(n))\geq n$, nhưng dù thế nào thì tốc độ tăng của chúng đều rất chậm, giá trị đều không vượt quá 4.

### Định nghĩa cơ bản

Mỗi nút đều có một giá trị rank. Ở đây rank không phải là số lượng nút mà là chiều cao. Giá trị rank ban đầu của một nút là 0; khi hợp nhất, nếu hai nút có rank khác nhau thì gộp nút có rank nhỏ hơn vào nút có rank lớn hơn, và không cập nhật giá trị rank của nút lớn hơn. Ngược lại, gộp ngẫu nhiên một nút vào nút còn lại và tăng giá trị rank của nút gốc lên 1. Ở đây rank của nút gốc cho biết chiều cao của cây đó. Ký hiệu rank của x là $rnk(x)$, tương tự, ký hiệu nút cha của x là $fa(x)$. Ta luôn có $rnk(x)+1\leq rnk(fa(x))$.

Để định nghĩa hàm thế năng, cần định nghĩa trước một hàm phụ trợ $level(x)$. Trong đó, $level(x)=\max(k:rnk(fa(x))\geq A_k(rnk(x)))$. Khi $rnk(x)\geq1$, định nghĩa thêm một hàm phụ trợ $iter(x)=\max(i:rnk(fa(x))\geq A_{level(x)}^i(rnk(x)))$. Các nút $x$ được định nghĩa bởi những hàm này đều thỏa mãn $rnk(x)>0$ và $x$ không phải là gốc của một cây nào đó.

Những định nghĩa trên có thể khiến bạn hơi rối. Hãy hệ thống lại một chút: với một $x$ và $fa(x)$, nếu $rnk(x)>0$, ta luôn có thể tìm được một cặp $i,k$ sao cho $rnk(fa(x))\geq A_k^i(rnk(x))$, khi đó $level(x)=\max(k)$, và dưới tiền đề đó, $iter(x)=\max(i)$. $level$ mô tả cấp lặp lớn nhất của $A$, còn $iter$ mô tả số lần lặp lớn nhất tại cấp lặp lớn nhất đó.

Đối với hai hàm này, trong quá trình thực hiện thao tác, $level(x)$ chỉ tăng hoặc giữ nguyên; nếu $level(x)$ không tăng thì $iter(x)$ cũng chỉ tăng hoặc giữ nguyên. Hơn nữa, chúng luôn thỏa mãn hai bất đẳng thức sau:

$$
0\leq level(x)<\alpha(n)
$$

$$
1\leq iter(x)\leq rnk(x)
$$

Xét định nghĩa của $level(x)$, $iter(x)$ và $A_k^j$, các tính chất này rất dễ chứng minh, xin dành lại cho bạn đọc tự kiểm chứng để làm quen với định nghĩa.

Định nghĩa hàm thế năng $\Phi(S)=\sum\limits_{x\in S}\Phi(x)$, trong đó $S$ biểu thị toàn bộ một DSU, còn $x$ là một nút trong DSU đó. Định nghĩa $\Phi(x)$ là:

$$
\Phi(x)=
\begin{cases}
\alpha(n)\times \mathit{rnk}(x)& \mathit{rnk}(x)=0\ \text{hoặc}\ x\ \text{là nút gốc của một cây nào đó}\\
(\alpha(n)-\mathit{level}(x))\times \mathit{rnk}(x)-iter(x)& \text{otherwise}
\end{cases}
$$

Tiếp theo là chứng minh độ phức tạp thời gian khấu hao (amortized) là $\Theta(\alpha(n))$ thông qua sự thay đổi thế năng do các thao tác gây ra. Lưu ý rằng thao tác $union(x,y)$ mà ta xét ở đây đảm bảo $x$ và $y$ đều là gốc của một cây nào đó, do đó không cần thực hiện thêm $find(x)$ và $find(y)$.

Thế năng luôn không âm. Ban đầu, thế năng của DSU bằng $0$.

## Chứng minh

### Thao tác union(x,y)

Thời gian tiêu tốn của thao tác này là $\Theta(1)$, do đó ta xét sự thay đổi thế năng mà nó gây ra.

Ở đây, ta giả sử $rnk(x)\leq rnk(y)$, tức là $x$ được nối vào $y$. Khi đó, các nút có khả năng tăng thế năng chỉ gồm $x$ (từ nút gốc trở thành nút không phải gốc), $y$ (rank có thể tăng) và các nút con của $y$ trước thao tác (rank của nút cha có thể tăng). Trước tiên, ta chứng minh thế năng của nút con $c$ của $y$ trước thao tác không thể tăng, và nếu giảm thì giảm ít nhất $1$.

Gọi thế năng của $c$ trước thao tác là $\Phi(c)$ và sau thao tác là $\Phi(c')$; ở đây $c$ có thể là một nút không phải gốc bất kỳ có $rnk(c)>0$, thao tác có thể là thao tác bất kỳ, bao gồm cả thao tác find bên dưới. Ta chia làm ba trường hợp để xét.

1.  $iter(c)$ và $level(c)$ không tăng. Hiển nhiên có $\Phi(c)=\Phi(c')$.
2.  $iter(c)$ tăng, $level(c)$ không tăng. Ở đây $iter(c)$ tăng ít nhất 1, tức là $\Phi(c')\leq \Phi(c)-1$, hàm thế năng giảm đi và giảm ít nhất 1.
3.  $level(c)$ tăng, $iter(c)$ có thể giảm. Nhưng do $0<iter(c)\leq rnk(c)$, $iter(c)$ giảm nhiều nhất $rnk(c)-1$, trong khi $level(c)$ tăng ít nhất $1$. Từ định nghĩa $\Phi(c)=(\alpha(n)-level(c))\times rnk(c)-iter(c)$, ta suy ra $\Phi(c')\leq\Phi(c)-1$.
4.  Các trường hợp khác. Do $rnk(c)$ không đổi và $rnk(fa(c))$ không giảm nên không tồn tại.

Do đó, nút có thế năng tăng chỉ có thể là $x$ hoặc $y$. Còn $x$ từ nút gốc trở thành nút không phải gốc; nếu $rnk(x)=0$ thì luôn có $\Phi(x)=\Phi(x')=0$. Ngược lại, chắc chắn có $\alpha(n)\times rnk(x)\geq(\alpha(n)-level(x))\times rnk(x)-iter(x)$, tức là $\Phi(x')\leq \Phi(x)$.

Vì vậy, nút duy nhất có thể tăng thế năng chính là $y$. Mà thế năng của $y$ tăng nhiều nhất $\alpha(n)$. Do đó, ta thu được độ phức tạp thời gian khấu hao của thao tác $union$ là $\Theta(\alpha(n))$.

### Thao tác find(a)

Nếu đường đi tìm kiếm chứa $\Theta(s)$ nút, hiển nhiên độ phức tạp thời gian tìm kiếm là $\Theta(s)$. Nếu do thao tác tìm kiếm mà không có nút nào tăng thế năng, đồng thời có ít nhất $s-\alpha(n)$ nút giảm thế năng ít nhất $1$, thì có thể chứng minh độ phức tạp thời gian của thao tác $find(a)$ là $\Theta(\alpha(n))$. Để tránh nhầm lẫn, ở đây dùng $a$ làm tham số, còn $x$ xuất hiện đều dùng để chỉ chung một nút nào đó trong DSU.

Trước tiên chứng minh không có nút nào tăng thế năng. Rất hiển nhiên, ở trên ta đã chứng minh thế năng của mọi nút không phải gốc đều không tăng, còn $rnk$ của nút gốc không thay đổi, nên không có nút nào tăng thế năng.

Tiếp theo chứng minh có ít nhất $s-\alpha(n)$ nút có thế năng giảm ít nhất $1$. Ở trên ta đã chứng minh rằng nếu $level(x)$ hoặc $iter(x)$ thay đổi thì thế năng của chúng giảm ít nhất $1$. Vì vậy, chỉ cần chứng minh có ít nhất $s-\alpha(n)$ nút có $level(x)$ hoặc $iter(x)$ thay đổi là đủ.

Hãy nhớ lại định nghĩa thế năng của nút không phải gốc: $\Phi(x)=(\alpha(n)-level(x))\times rnk(x)-iter(x)$, trong đó $level(x)$ và $iter(x)$ là các số lớn nhất thỏa mãn $rnk(fa(x))\geq A_{level(x)}^{iter(x)}(rnk(x))$.

Do đó, nếu $root_x$ đại diện cho nút gốc của cây chứa $x$, ta chỉ cần chứng minh $rnk(root_x)\geq A_{level(x)}^{iter(x)+1}(rnk(x))$ là được. Theo định nghĩa của $A_k^i$, $A_{level(x)}^{iter(x)+1}(rnk(x))=A_{level(x)}(A_{level(x)}^{iter(x)}(rnk(x)))$.

Lưu ý rằng ta có thể dùng $k(x)$ đại diện cho $level(x)$, $i(x)$ đại diện cho $iter(x)$ để tránh biểu thức quá dài dòng. Ở đây, biểu thức trở thành $rnk(root_x)\geq A_{k(x)}(A_{k(x)}^{i(x)}(rnk(x)))$.

Khi đọc đến đây, có thể bạn sẽ có cảm giác «cái quái gì thế này». Điều này có nghĩa là bạn có thể cần đọc lại vài lần, hoặc tạm bỏ qua một số nội dung để xem lại sau.

Ở đây, ta cần một hàm $A_{k(x)}$ bọc bên ngoài, đồng nghĩa với việc ta có thể cần tìm thêm một nút $y$. Gọi $y$ là nút nằm sau $x$ trên đường đi tìm kiếm thỏa mãn $k(y)=k(x)$, trong đó «nằm sau trên đường đi tìm kiếm» tương đương với «là tổ tiên của $x$». Hiển nhiên không phải mọi $x$ đều có một nút $y$ như vậy. Rất dễ chứng minh số lượng nút $x$ không có $y$ như vậy không vượt quá $\alpha(n)+2$. Bởi vì chỉ có nút $x$ cuối cùng ứng với mỗi giá trị $k$, cùng với $a$ và $root_a$ là không có $y$ như vậy.

Ta nhấn mạnh lại một lần nữa: $fa(x)$ chỉ nút cha của $x$ **trước** khi nén đường (path compression), còn nút cha của $x$ **sau** khi nén đường đều được ký hiệu thống nhất là $root_x$. Với mỗi $x$ tồn tại $y$, luôn có $rnk(y)\geq rnk(fa(x))$. Đồng thời, ta có $rnk(fa(x))\geq A_{k(x)}^{i(x)}(rnk(x))$. Do $k(x)=k(y)$, ta dùng chung ký hiệu $k$, tức là $rnk(fa(x))\geq A_k^{i(x)}(rnk(x))$. Ta cần tạo ra một $A_k$, nên có thể không cần quan tâm đến giá trị của $iter(y)$ mà dùng trực tiếp dạng làm yếu $rnk(fa(y))\geq A_k(rnk(y))$.

Nếu ta kết hợp các bất đẳng thức lại, điều kỳ diệu sẽ xảy ra. Ta thấy rằng $rnk(fa(y))\geq A_k^{i(x)+1}(rnk(x))$. Nghĩa là để lặp từ $rnk(x)$ tới $rnk(fa(y))$, ta có thể lặp $A_k$ không ít hơn $i(x)+1$ lần mà vẫn không vượt quá $rnk(fa(y))$.

Hiển nhiên có $rnk(root_y)\geq rnk(fa(y))$, và $rnk(x)$ không đổi khi nén đường. Do đó, ta có thể suy ra $rnk(root_x)\geq A_k^{i(x)+1}(rnk(x))$, nghĩa là giá trị của $iter(x)$ tăng ít nhất 1; nếu $iter(x)$ không tăng thì chắc chắn $level(x)$ đã tăng.

Vậy nên $\Phi(x)$ giảm ít nhất 1. Vì có ít nhất $s-\alpha(n)-2$ nút $x$ như vậy, nên cuối cùng $\Phi(S)$ giảm ít nhất $s-\alpha(n)-2$, và độ phức tạp thời gian khấu hao thu được chính là $\Theta(\alpha(n)+2)=\Theta(\alpha(n))$.

## Vì sao DSU có thể bị làm chậm

Câu hỏi này cũng chính là hỏi rằng: nếu ta không thực hiện gộp theo hạng (union by rank), những tính chất nào sẽ bị phá vỡ dẫn đến độ phức tạp thời gian của DSU không còn được đảm bảo là $\Theta(m\alpha(n))$ nữa.

Nếu khi hợp nhất, nút có $rnk$ lớn hơn bị gộp vào nút có $rnk$ nhỏ hơn, ta sẽ gán giá trị $rnk$ của nút nhỏ hơn đó bằng giá trị $rnk$ của nút kia cộng thêm 1. Như vậy, ta vẫn đảm bảo được $rnk(fa(x))\geq rnk(x)+1$, tránh việc hàng loạt tính chất không còn thỏa mãn giống như lỗi biên dịch tràn lan vậy.

Hiển nhiên, nếu làm như vậy thì thứ ta phá vỡ chính là khẳng định «thế năng của $y$ tăng nhiều nhất $\alpha(n)$» trong hàm $union(x,y)$.

Tồn tại một cấu trúc có thể làm độ phức tạp thời gian của DSU chỉ dùng nén đường tăng lên $\Omega(m\log_{1+\frac{m}{n}}n)$, được định nghĩa như sau:

Cây nhị thức (thực tế hơi khác với cây nhị thức thông thường), trong đó $j$ là hằng số, $T_k$ gồm một cây $T_{k-1}$ cộng thêm một cây $T_{k-j}$ làm con của nút gốc.

![Cây nhị thức](./images/dsu-complexity.svg)

Điều kiện biên: từ $T_1$ đến $T_j$ đều là một nút đơn lẻ.

Đặt $rnk(T_k)=r_k$, ở đây ta có $r_k=(k-1)/j$ (lược bỏ chứng minh). Ở mỗi lượt thao tác, ta nối nó vào một nút đơn lẻ, rồi truy vấn $j$ nút ở đáy. Nghĩa là khi nối vào nút đơn lẻ, thế năng của nút đơn lẻ đó tăng thêm $(k-1)/j+1$. Khi $j=\lfloor\frac{m}{n}\rfloor$, $i=\lfloor\log_{j+1}\frac{n}{2}\rfloor$, $k=ij$, lượng thế năng tăng thêm là:

$$
\alpha(n)\times((ij-1)/j+1)=\alpha(n)\times((\lfloor\log_{\lfloor\frac{m}{n}\rfloor+1}\frac{n}{2}\rfloor\times \lfloor\frac{m}{n}\rfloor-1)/\lfloor\frac{m}{n}\rfloor+1)
$$

Biến đổi một chút và bỏ toàn bộ dấu làm tròn xuống, ta có thể suy ra lượng thế năng tăng thêm $\geq \alpha(n)\times(\log_{1+\frac{m}{n}}n-\frac{n}{m})$, với $m$ thao tác sẽ là $\Omega(m\log_{1+\frac{m}{n}}n-n)=\Omega(m\log_{1+\frac{m}{n}}n)$.

## Về gộp theo kích thước (Union by Size)

Do gộp theo hạng (union by rank) khó viết hơn gộp theo kích thước (union by size / small-to-large), nên nhiều cao thủ thường chọn dùng gộp theo kích thước để cài đặt DSU. Cụ thể là duy trì một giá trị $size(x)$ cho mỗi nút gốc, mỗi lần gộp gốc có $size$ nhỏ hơn vào gốc có $size$ lớn hơn.

Vậy thì gộp theo kích thước có bị làm chậm (TLE) không?

Trước tiên, có thể giải thích từ các tính chất mà rank tham gia vào chứng minh. Nếu $size$ có thể thay thế vai trò của $rnk$, thì có thể sử dụng gộp theo kích thước. Tóm tắt nhanh các tính chất mà rank tham gia chứng minh gồm ba điều sau:

1.  Mỗi lần hợp nhất, có nhiều nhất một nút tăng rank, và tăng nhiều nhất 1.
2.  Luôn có $rnk(fa(x))\geq rnk(x)+1$.
3.  Rank của một nút không giảm.

Đối với điều thứ hai và thứ ba, $siz$ hiển nhiên thỏa mãn, tuy nhiên điều thứ nhất không thỏa mãn: nếu gộp $x$ vào $y$, thì $siz(y)$ sẽ tăng thêm một lượng bằng $siz(x)$.

Do đó, có thể cân nhắc sử dụng $\log_2 siz(x)$ thay cho $rnk(x)$.

Đối với tính chất thứ nhất, vì $siz$ của nút tăng tối đa gấp đôi, nên $\log_2 siz(x)$ tăng nhiều nhất 1. Đối với tính chất thứ hai và thứ ba, kết luận khá hiển nhiên nên xin lược bỏ chứng minh ở đây.

Nói tóm lại, nếu không muốn viết gộp theo hạng thì cứ viết gộp theo kích thước là được, độ phức tạp thời gian vẫn là $\Theta(m\alpha(n))$.
