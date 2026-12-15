## Giới thiệu

Chỉnh hợp và tổ hợp là kiến thức nền tảng trong toán học tổ hợp. Chỉnh hợp là việc chọn ra một số lượng phần tử nhất định từ một tập hợp cho trước và sắp xếp chúng theo thứ tự; còn tổ hợp chỉ là việc chọn ra một số lượng phần tử nhất định mà không xét đến thứ tự. Bài toán trung tâm của chỉnh hợp và tổ hợp là tính tổng số chỉnh hợp và tổ hợp thỏa mãn các điều kiện cho trước. Chỉnh hợp và tổ hợp có mối liên hệ mật thiết với lý thuyết xác suất cổ điển.

Trong toán học sơ cấp ở bậc trung học phổ thông, các bài toán chỉnh hợp và tổ hợp thường được giải bằng cách lập bảng, liệt kê, v.v.

## Quy tắc cộng & Quy tắc nhân

### Quy tắc cộng

Để hoàn thành một công việc có $n$ phương án thực hiện, với $a_i(1 \le i \le n)$ là số cách thực hiện của phương án thứ $i$. Khi đó, tổng số cách khác nhau để hoàn thành công việc này là $S=a_1+a_2+\cdots +a_n$.

### Quy tắc nhân

Để hoàn thành một công việc cần thực hiện qua $n$ bước, với $a_i(1 \le i \le n)$ là số cách khác nhau để thực hiện bước thứ $i$. Khi đó, tổng số cách khác nhau để hoàn thành công việc này là $S = a_1 \times a_2 \times \cdots \times a_n$.

## Cơ bản về Chỉnh hợp và Tổ hợp

### Số chỉnh hợp

Từ $n$ phần tử khác nhau, lấy ra $m$ phần tử bất kỳ ($m\leq n$, $m$ và $n$ đều là số tự nhiên, tương tự cho các phần sau) và sắp xếp thành một hàng theo một thứ tự nhất định được gọi là một chỉnh hợp chập $m$ của $n$ phần tử; số lượng tất cả các chỉnh hợp chập $m$ của $n$ phần tử ($m\leq n$) được gọi là số chỉnh hợp chập $m$ của $n$ phần tử, ký hiệu là $\mathrm A_n^m$ (hoặc $\mathrm P_n^m$).

Công thức tính chỉnh hợp như sau:

$$
\mathrm A_n^m = n(n-1)(n-2) \cdots (n-m+1) = \frac{n!}{(n - m)!}
$$

$n!$ biểu thị giai thừa của $n$, ví dụ $6! = 1 \times 2 \times 3 \times 4 \times 5 \times 6$.

Công thức trên có thể hiểu như sau: chọn $m$ người trong $n$ người để xếp hàng ($m \le n$). Vị trí thứ nhất có $n$ cách chọn, vị trí thứ hai có $n-1$ cách chọn, cứ tiếp tục như vậy, vị trí thứ $m$ (vị trí cuối cùng) có $n-m+1$ cách chọn, ta thu được:

$$
\mathrm A_n^m = n(n-1)(n-2) \cdots (n-m+1) = \frac{n!}{(n - m)!}
$$

Hoán vị: toàn bộ $n$ người cùng xếp thành một hàng có độ dài $n$. Vị trí thứ nhất có $n$ cách chọn, vị trí thứ hai có $n-1$ cách chọn, cứ thế suy ra:

$$
\mathrm A_n^n = n(n-1)(n-2) \cdots 3 \times 2 \times 1 = n!
$$

Hoán vị là một trường hợp đặc biệt của chỉnh hợp.

### Số tổ hợp

Từ $n$ phần tử khác nhau, lấy ra $m \leq n$ phần tử bất kỳ để tạo thành một tập hợp được gọi là một tổ hợp chập $m$ của $n$ phần tử; số lượng tất cả các tổ hợp chập $m$ của $n$ phần tử ($m \leq n$) được gọi là số tổ hợp chập $m$ của $n$ phần tử, ký hiệu là $\dbinom{n}{m}$, đọc là «tổ hợp chập $m$ của $n$» (hoặc «$n$ chọn $m$»).

Công thức tính số tổ hợp:

$$
\dbinom{n}{m} = \frac{\mathrm A_n^m}{m!} = \frac{n!}{m!(n - m)!}
$$

Làm thế nào để hiểu công thức trên? Ta xét việc chọn $m$ người trong $n$ người ($m \le n$), không xếp hàng, không quan tâm đến thứ tự. Nếu quan tâm đến thứ tự thì số cách là $\mathrm A_n^m$; nếu không quan tâm thì phải chia cho số lần lặp lại. Vậy đã lặp lại bao nhiêu lần? Với cùng $m$ người được chọn ra đó, ta có thể «hoán vị» họ theo $m!$ cách, do đó ta có:

$$
\begin{aligned}
\dbinom{n}{m} \times m! &= \mathrm A_n^m\\
\dbinom{n}{m} &= \frac{\mathrm A_n^m}{m!} = \frac{n!}{m!(n-m)!}
\end{aligned}
$$

Số tổ hợp cũng thường được ký hiệu là $\mathrm C_n^m$, tức là $\displaystyle \mathrm C_n^m=\binom{n}{m}$. Hiện nay giới toán học thường sử dụng ký hiệu $\dbinom{n}{m}$ hơn là $\mathrm C_n^m$.

Số tổ hợp còn được gọi là «hệ số nhị thức», phần Định lý nhị thức bên dưới sẽ giải thích mối liên hệ này.

Đặc biệt, quy ước rằng khi $m>n$ thì $\mathrm A_n^m=\dbinom{n}{m}=0$.

## Phương pháp vách ngăn

Phương pháp vách ngăn (Stars and bars) là một kỹ thuật dùng để tính số cách chia nhóm cho các phần tử giống hệt nhau, đồng thời cũng có thể dùng để đếm số bộ nghiệm của một lớp phương trình nghiệm nguyên tuyến tính.

### Số cách chia tổng nguyên dương

Bài toán 1: Hiện có $n$ phần tử **hoàn toàn giống nhau**, yêu cầu chia chúng thành $k$ nhóm sao cho mỗi nhóm có ít nhất một phần tử. Hỏi có tất cả bao nhiêu cách chia?

Xét việc lấy $k - 1$ tấm vách ngăn chèn vào $n - 1$ khoảng trống giữa $n$ phần tử đứng liền kề nhau.

Vì các phần tử hoàn toàn giống nhau nên đáp án chính là $\dbinom{n - 1}{k - 1}$.

Về bản chất, đây là bài toán tìm số bộ nghiệm nguyên dương của phương trình $x_1+x_2+\cdots+x_k=n$.

### Số cách chia tổng nguyên không âm

Bài toán 2: Nếu bài toán thay đổi một chút, cho phép có nhóm rỗng thì sao?

Lúc này không thể trực tiếp đặt vách ngăn, vì nhiều vách ngăn có thể cùng rơi vào một khoảng trống, rất khó đếm.

Ta nghĩ cách tạo điều kiện để đưa về Bài toán 1 có ràng buộc: trước tiên mượn thêm $k$ phần tử, rồi đặt vách ngăn vào $n + k - 1$ khoảng trống tạo bởi $n + k$ phần tử này, đáp án là:

$$
\binom{n + k - 1}{k - 1} = \binom{n + k - 1}{n}
$$

Mặc dù không phải giải trực tiếp bài toán ban đầu, nhưng biểu thức này chính là đáp án của bài toán ban đầu, có thể hiểu như sau:

Ban đầu ta mượn thêm $k$ phần tử để đảm bảo mỗi nhóm có ít nhất một phần tử; sau khi đặt vách ngăn xong, ta lấy lại $k$ phần tử đã mượn đó ra khỏi $k$ nhóm. Do các phần tử giống nhau, các cách chia trước và sau khi biến đổi tương ứng 1-1 với nhau nên đáp án bằng nhau.

Từ đó suy ra công thức của phương pháp vách ngăn: $\dbinom{n + k - 1}{n}$.

Về bản chất, đây là bài toán tìm số bộ nghiệm nguyên không âm của phương trình $x_1+x_2+\cdots+x_k=n$ (tức là yêu cầu $x_i \ge 0$).

### Số cách chia tổng nguyên với cận dưới khác nhau

Bài toán 3: Nếu mở rộng thêm một bước nữa, yêu cầu nhóm thứ $i$ phải nhận được ít nhất $a_i$ phần tử, với $\sum a_i \le n$, thì sao?

Về bản chất, đây là bài toán tìm số nghiệm của phương trình $x_1+x_2+\cdots+x_k=n$, trong đó $x_i \ge a_i$.

Tương tự trường hợp không giới hạn, ta mượn thêm $\sum a_i$ phần tử (hoặc bù trước) để đảm bảo nhóm thứ $i$ có ít nhất $a_i$ phần tử. Tức là đặt:

$$
x_i^{\prime}=x_i-a_i
$$

Ta thu được phương trình mới:

$$
\begin{aligned}
(x_1^{\prime}+a_1)+(x_2^{\prime}+a_2)+\cdots+(x_k^{\prime}+a_k)&=n\\
x_1^{\prime}+x_2^{\prime}+\cdots+x_k^{\prime}&=n-a_1-a_2-\cdots-a_k\\
x_1^{\prime}+x_2^{\prime}+\cdots+x_k^{\prime}&=n-\sum a_i
\end{aligned}
$$

trong đó

$$
x_i^{\prime}\ge 0
$$

Khi đó Bài toán 3 đã được quy về Bài toán 2, áp dụng trực tiếp công thức vách ngăn ta được đáp án là:

$$
\binom{n - \sum a_i + k - 1}{n - \sum a_i}
$$

### Chọn các phần tử không liền kề

Trong $n$ số tự nhiên từ $1 \sim n$, chọn ra $k$ số sao cho không có hai số nào trong $k$ số đó đứng liền kề nhau, số tổ hợp thỏa mãn là $\dbinom {n-k+1}{k}$.

## Định lý nhị thức

Trước khi bước vào phần Chỉnh hợp và Tổ hợp nâng cao, chúng ta sẽ giới thiệu một định lý có liên hệ mật thiết với số tổ hợp — Định lý nhị thức.

Định lý nhị thức cho biết hệ số của một khai triển:

$$
(a+b)^n=\sum_{i=0}^n\binom{n}{i}a^{n-i}b^i
$$

Có thể chứng minh bằng phương pháp quy nạp toán học, sử dụng công thức $\dbinom{n}{k}+\dbinom{n}{k-1}=\dbinom{n+1}{k}$ để quy nạp.

Định lý nhị thức cũng dễ dàng mở rộng sang dạng đa thức:

Cho $n$ là số nguyên dương, $x_i$ là các số thực,

$$
(x_1 + x_2 + \cdots + x_t)^n = \sum_{\text{nghiệm nguyên không âm } n_1 + \cdots + n_t=n} \binom{n}{n_1,n_2,\cdots,n_t} x_1^{n_1}x_2^{n_2}\cdots x_t^{n_t}
$$

trong đó $\dbinom{n}{n_1,n_2,\cdots,n_t}$ là hệ số đa thức (multinomial coefficient), tính chất của nó cũng rất tương tự:

$$
\sum{\binom{n}{n_1,n_2,\cdots,n_t}} = t^n
$$

## Chỉnh hợp và Tổ hợp nâng cao

Tiếp theo, chúng ta sẽ giới thiệu một số biến thể của chỉnh hợp và tổ hợp.

### Hoán vị của đa tập hợp | Hệ số đa thức

Các bạn nhất định phải phân biệt rõ **Hệ số đa thức (tổ hợp lặp có thứ tự / hoán vị đa tập)** và **Tổ hợp của đa tập hợp**! Đây là hai khái niệm hoàn toàn khác nhau!

Đa tập hợp (multiset) là tập hợp tổng quát có chứa các phần tử lặp lại. Cho $S=\{n_1\cdot a_1,n_2\cdot a_2,\cdots,n_k\cdot a_k\}$ biểu thị đa tập hợp gồm $n_1$ phần tử $a_1$, $n_2$ phần tử $a_2$, …, $n_k$ phần tử $a_k$, số lượng hoán vị toàn phần của $S$ là:

$$
\frac{n!}{\prod_{i=1}^kn_i!}=\frac{n!}{n_1!n_2!\cdots n_k!}
$$

Tương đương với việc chia đi số hoán vị của các phần tử giống nhau. Cụ thể, giả sử có $k$ loại bóng khác nhau, số lượng bóng của mỗi loại lần lượt là $n_1,n_2,\cdots,n_k$, và $n=n_1+n_2+\ldots+n_k$. Số hoán vị của $n$ quả bóng này chính là **số hoán vị của đa tập hợp**. Số hoán vị của đa tập hợp thường được gọi là **hệ số đa thức (multinomial coefficient)**. Ta có thể dùng ký hiệu hệ số đa thức để biểu diễn công thức trên:

$$
\binom{n}{n_1,n_2,\cdots,n_k}=\frac{n!}{\prod_{i=1}^kn_i!}
$$

Có thể thấy, $\dbinom{n}{m}$ tương đương với $\dbinom{n}{m,n-m}$, chỉ là cách viết sau hơi rườm rà nên không được dùng.

### Tổ hợp của đa tập hợp 1

Cho $S=\{n_1\cdot a_1,n_2\cdot a_2,\cdots,n_k\cdot a_k\}$ biểu thị đa tập hợp gồm $n_1$ phần tử $a_1$, $n_2$ phần tử $a_2$, …, $n_k$ phần tử $a_k$. Khi đó với số nguyên $r(r<n_i,\forall i\in[1,k])$, số cách chọn $r$ phần tử từ $S$ để tạo thành một đa tập hợp chính là **tổ hợp của đa tập hợp**. Bài toán này tương đương với số nghiệm nguyên không âm của phương trình $x_1+x_2+\cdots+x_k=r$, có thể giải bằng phương pháp vách ngăn, đáp án là:

$$
\binom{r+k-1}{k-1}
$$

### Tổ hợp của đa tập hợp 2

Xét bài toán sau: Cho $S=\{n_1\cdot a_1,n_2\cdot a_2,\cdots,n_k\cdot a_k,\}$ biểu thị đa tập hợp gồm $n_1$ phần tử $a_1$, $n_2$ phần tử $a_2$, …, $n_k$ phần tử $a_k$. Khi đó với số nguyên dương $r$, tìm số cách chọn $r$ phần tử từ $S$ để tạo thành một đa tập hợp.

Lúc này số lượng được chọn của mỗi loại phần tử bị giới hạn. Tương tự, ta có thể chuyển bài toán này thành bài toán giải phương trình tuyến tính có ràng buộc:

$$
\forall i\in [1,k],\ x_i\le n_i,\ \sum_{i=1}^kx_i=r
$$

Do đó rất tự nhiên ta nghĩ đến nguyên lý bao hàm - loại trừ. Mô hình bao hàm - loại trừ như sau:

1.  Tập vũ trụ: Các nghiệm nguyên không âm của $\displaystyle \sum_{i=1}^kx_i=r$.
2.  Tính chất: $x_i\le n_i$.

Khi đó gọi tập hợp thỏa mãn tính chất $i$ là $S_i$, còn $\overline{S_i}$ biểu thị tập hợp không thỏa mãn tính chất $i$, tức là tập hợp thỏa mãn $x_i\ge n_i+1$ (quy về Bài toán 3 của phương pháp vách ngăn ở trên). Vậy đáp án chính là:

$$
\left|\bigcap_{i=1}^kS_i\right|=|U|-\left|\bigcup_{i=1}^k\overline{S_i}\right|
$$

Theo nguyên lý bao hàm - loại trừ, ta có:

$$
\begin{aligned}
\left|\bigcup_{i=1}^k\overline{S_i}\right|
=&\sum_i\left|\overline{S_i}\right|
-\sum_{i,j}\left|\overline{S_i}\cap\overline{S_j}\right|
+\sum_{i,j,k}\left|\overline{S_i}\cap\overline{S_j}\cap\overline{S_k}\right|
-\cdots\\
&+(-1)^{k-1}\left|\bigcap_{i=1}^k\overline{S_i}\right|\\
=&\sum_i\binom{k+r-n_i-2}{k-1}
-\sum_{i,j}\binom{k+r-n_i-n_j-3}{k-1}+\sum_{i,j,k}\binom{k+r-n_i-n_j-n_k-4}{k-1}
-\cdots\\
&+(-1)^{k-1}\binom{k+r-\sum_{i=1}^kn_i-k-1}{k-1}
\end{aligned}
$$

Lấy tập vũ trụ $\displaystyle |U|=\binom{k+r-1}{k-1}$ trừ đi biểu thức trên, ta thu được số tổ hợp của đa tập hợp:

$$
Ans=\sum_{p=0}^k(-1)^p\sum_{A}\binom{k+r-1-\sum_{A} n_{A_i}-p}{k-1}
$$

trong đó $A$ đóng vai trò duyệt tập con, thỏa mãn $|A|=p,\ A_i<A_{i+1}$.

### Hoán vị vòng tròn

$n$ người cùng xếp thành một vòng tròn, số tất cả các cách sắp xếp ký hiệu là $\mathrm Q_n^n$. Xét một vòng tròn đã xếp xong, cắt ra tại các vị trí khác nhau sẽ tạo thành các hàng thẳng khác nhau.
Do đó ta có:

$$
\mathrm Q_n^n \times n = \mathrm A_n^n \Longrightarrow \mathrm Q_n = \frac{\mathrm A_n^n}{n} = (n-1)!
$$

Từ đó suy ra công thức chỉnh hợp vòng tròn (hoán vị vòng tròn chọn $r$ phần tử):

$$
\mathrm Q_n^r = \frac{\mathrm A_n^r}{r} = \frac{n!}{r \times (n-r)!}
$$

## Tính chất số tổ hợp | Hệ quả nhị thức

Vì số tổ hợp rất quan trọng trong OI nên ở đây chúng tôi xin giới thiệu một số tính chất của số tổ hợp.

$$
\binom{n}{m}=\binom{n}{n-m}\tag{1}
$$

Tương đương với việc lấy phần bù của tập được chọn đối với tập vũ trụ, nên giá trị không đổi. (Tính đối xứng)

$$
\binom{n}{k} = \frac{n}{k} \binom{n-1}{k-1}\tag{2}
$$

Công thức truy hồi suy ra từ định nghĩa.

$$
\binom{n}{m}=\binom{n-1}{m}+\binom{n-1}{m-1}\tag{3}
$$

Công thức truy hồi của số tổ hợp (biểu thức công thức của tam giác Pascal). Ta có thể sử dụng công thức này để tính các số tổ hợp với độ phức tạp $O(n^2)$.

$$
\binom{n}{0}+\binom{n}{1}+\cdots+\binom{n}{n}=\sum_{i=0}^n\binom{n}{i}=2^n\tag{4}
$$

Đây là trường hợp đặc biệt của định lý nhị thức. Thay $a=b=1$ ta sẽ thu được công thức trên.

$$
\sum_{i=0}^n(-1)^i\binom{n}{i}=[n=0]\tag{5}
$$

Một trường hợp đặc biệt khác của định lý nhị thức, có thể thay $a=1, b=-1$. Trường hợp đặc biệt của biểu thức là khi $n=0$ thì đáp án là $1$.

$$
\sum_{i=0}^k \binom{n}{i}\binom{m}{k-i} = \binom{m+n}{k}\tag{6}
$$

Công thức tách số tổ hợp, sẽ được dùng khi xử lý một số bài toán cấu trúc dữ liệu. Công thức này được gọi là [Đẳng thức Vandermonde](https://en.wikipedia.org/wiki/Vandermonde%27s_identity).

$$
\sum_{i=0}^n\binom{n}{i}^2=\binom{2n}{n}\tag{7}
$$

Đây là trường hợp đặc biệt của $(6)$, chỉ cần chọn $n=k=m$ là được.

$$
\sum_{i=0}^ni\binom{n}{i}=n2^{n-1}\tag{8}
$$

Một công thức tính tổng có trọng số, có thể chứng minh bằng cách lấy đạo hàm hàm đa thức tương ứng với $(4)$.

$$
\sum_{i=0}^ni^2\binom{n}{i}=n(n+1)2^{n-2}\tag{9}
$$

Tương tự công thức trên, có thể chứng minh bằng cách lấy đạo hàm hàm đa thức.

$$
\sum_{l=0}^n\binom{l}{k} = \binom{n+1}{k+1}\tag{10}
$$

Có thể chứng minh bằng phân tích tổ hợp khi xét từng tập con $k+1$ phần tử của $S=\{a_1, a_2, \cdots, a_{n+1}\}$, khá thường dùng trong chứng minh các đẳng thức. Công thức này được gọi là [Đẳng thức Chu Thế Kiệt (Hockey-stick identity)](https://en.wikipedia.org/wiki/Hockey-stick_identity).

$$
\binom{n}{r}\binom{r}{k} = \binom{n}{k}\binom{n-k}{r-k}\tag{11}
$$

Có thể chứng minh qua định nghĩa.

$$
\sum_{i=0}^n\binom{n-i}{i}=F_{n+1}\tag{12}
$$

trong đó $F$ là dãy số Fibonacci.

$$
\binom{n+k}{k}^2=\sum_{j=0}^k\binom{k}{j}^2\binom{n+2k-j}{2k}\tag{13}
$$

Có thể chứng minh thông qua $(6)$. Công thức này được gọi là [Đẳng thức Lý Thiện Lan](https://en.wikipedia.org/wiki/Li_Shanlan_identity).

## Nghịch đảo nhị thức

Ký hiệu $f_n$ biểu thị số cách tạo thành một cấu trúc nhất định sử dụng **đúng** $n$ phần tử khác nhau, và $g_n$ biểu thị tổng số cách chọn ra $i \geq 0$ phần tử từ $n$ phần tử khác nhau để tạo thành cấu trúc đó.

Nếu biết $f_n$ và cần tìm $g_n$, thì hiển nhiên ta có:

$$
g_n = \sum_{i = 0}^{n} \binom{n}{i} f_i
$$

Nếu biết $g_n$ và cần tìm $f_n$, thì ta có:

$$
f_n = \sum_{i = 0}^{n} \binom{n}{i} (-1)^{n-i} g_i
$$

Quá trình tìm $f_n$ khi biết $g_n$ như trên được gọi là **Nghịch đảo nhị thức** (Binomial Inversion).

### Chứng minh

Khai triển $g_i$ trong công thức nghịch đảo ta được:

$$
\begin{aligned}
f_n &= \sum_{i = 0}^{n} \binom{n}{i} (-1)^{n-i} \left[\sum_{j = 0}^{i} \binom{i}{j} f_j\right] \\
&= \sum_{i = 0}^{n}\sum_{j = 0}^{i}\binom{n}{i}\binom{i}{j} (-1)^{n-i}f_j
\end{aligned}
$$

Duyệt $j$ trước rồi mới duyệt $i$, ta thu được:

$$
\begin{aligned}
f_n &= \sum_{j = 0}^{n}\sum_{i = j}^{n}\binom{n}{i}\binom{i}{j} (-1)^{n-i}f_j \\
&= \sum_{j = 0}^{n}f_j\sum_{i = j}^{n}\binom{n}{i}\binom{i}{j} (-1)^{n-i}
\end{aligned}
$$

Sử dụng công thức (11) trong [«Tính chất số tổ hợp | Hệ quả nhị thức»](#tính-chất-số-tổ-hợp--hệ-quả-nhị-thức) ta được:

$$
\begin{aligned}
f_n &= \sum_{j = 0}^{n}f_j\sum_{i = j}^{n}\binom{n}{j}\binom{n - j}{i - j} (-1)^{n-i} \\
&= \sum_{j = 0}^{n}\binom{n}{j}f_j\sum_{i = j}^{n}\binom{n - j}{i - j} (-1)^{n-i}
\end{aligned}
$$

Đặt $k = i - j$. Khi đó $i = k + j$, biểu thức trên chuyển thành:

$$
f_n = \sum_{j = 0}^{n}\binom{n}{j}f_j\sum_{k = 0}^{n - j}\binom{n - j}{k} (-1)^{n-j-k}1^{k}
$$

Sử dụng công thức (5) trong [«Tính chất số tổ hợp | Hệ quả nhị thức»](#tính-chất-số-tổ-hợp--hệ-quả-nhị-thức) ta được:

$$
f_n = \sum_{j = 0}^{n}\binom{n}{j}f_j[n = j] = f_n
$$

Điều phải chứng minh.
