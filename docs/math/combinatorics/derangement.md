## Hoán vị mất trật tự

### Định nghĩa

Hoán vị mất trật tự (derangement) là hoán vị không có phần tử nào xuất hiện ở đúng vị trí theo thứ tự của nó. Nghĩa là, đối với một hoán vị $P$ của $1\sim n$, nếu thỏa mãn $P_i\neq i$, thì $P$ được gọi là hoán vị mất trật tự của $n$.

Ví dụ, các hoán vị mất trật tự bậc $3$ gồm $\{2,3,1\}$ và $\{3,1,2\}$. Các hoán vị mất trật tự bậc $4$ gồm $\{2,1,4,3\}$, $\{2,3,4,1\}$, $\{2,4,1,3\}$, $\{3,1,4,2\}$, $\{3,4,1,2\}$, $\{3,4,2,1\}$, $\{4,1,2,3\}$, $\{4,3,1,2\}$ và $\{4,3,2,1\}$. Hoán vị mất trật tự là hoán vị không có điểm cố định, tức là không có chu trình độ dài 1.

### Tính bằng nguyên lý bù trừ

Tập vũ trụ $U$ chính là tập các hoán vị của $1\sim n$, $|U|=n!$; gọi $S_i$ là tập các hoán vị trong đó thỏa mãn $P_i\neq i$. Vận dụng kiến thức về phần bù và [nguyên lý bù trừ](./inclusion-exclusion-principle.md), bài toán trở thành tính:

$$
\begin{aligned}
\left|\bigcap_{i=1}^n S_i\right|
&=|U|-\left|\bigcup_{i=1}^n\overline{S_i}\right|\\
&=n!-\sum_{k=1}^n(-1)^{k-1}\sum_{a_i<a_{i+1}}\left|\bigcap_{i=1}^{k}\overline{S_{a_i}}\right|
\end{aligned}
$$

Trong đó, ý nghĩa của tổng là chọn ra $a_1, a_2, \cdots, a_k$ từ $1, 2, \cdots, n$ sao cho $a_i<a_{i+1}$. Khi đó

$$
\left|\bigcap_{i=1}^{k}\overline{S_{a_i}}\right|
$$

biểu thị số hoán vị có $k$ phần tử $a_1,a_2,\cdots,a_k$ thỏa mãn $P_{a_i}=a_i$, còn $n-k$ phần tử còn lại có vị trí tùy ý, do đó:

$$
\left|\bigcap_{i=1}^{k}\overline{S_{a_i}}\right|=(n-k)!
$$

Có tổng cộng $\dbinom{n}{k}$ cách chọn $k$ số này, lấy tổng theo chúng ta có:

$$
\begin{aligned}
&\sum_{k=1}^n(-1)^{k-1}\sum_{a_i<a_{i+1}}\left|\bigcap_{i=1}^{k}\overline{S_{a_i}}\right|\\
=&\sum_{k=1}^n(-1)^{k-1}\dbinom{n}{k}(n-k)!\\
=&\sum_{k=1}^n(-1)^{k-1}\frac{n!}{k!}\\
=&n!\sum_{k=1}^n\frac{(-1)^{k-1} }{k!}
\end{aligned}
$$

Do đó, số hoán vị mất trật tự của $n$ phần tử là:

$$
D_n=n!-n!\sum_{k=1}^n\frac{(-1)^{k-1} }{k!}=n!\sum_{k=0}^n\frac{(-1)^k}{k!}
$$

Một vài số hạng đầu tiên của dãy số hoán vị mất trật tự là $0,1,2,9,44,265$ ([OEIS A000166](http://oeis.org/A000166)).

### Tính bằng truy hồi

Cụ thể hóa bài toán hoán vị mất trật tự, xét bài toán sau:

Có $5$ lá thư khác nhau được đánh số lần lượt là $1,2,3,4,5$, bây giờ cần bỏ năm lá thư này vào các phong bì được đánh số $1,2,3,4,5$, yêu cầu số của phong bì phải khác số của lá thư. Hỏi có bao nhiêu cách bỏ thư khác nhau?

Giả sử xét đến phong bì thứ $n$, ban đầu tạm thời đặt lá thư thứ $n$ vào phong bì thứ $n$, sau đó xét hai trường hợp truy hồi:

-   $n-1$ phong bì đầu tiên đều bỏ sai hết;
-   Trong $n-1$ phong bì đầu tiên có một phong bì bỏ đúng và các phong bì còn lại đều bỏ sai.

Đối với trường hợp thứ nhất, $n-1$ phong bì đầu tiên đều bỏ sai hết: vì $n-1$ phong bì đầu đã bỏ sai hết rồi, nên lá thư thứ $n$ chỉ cần đổi chỗ với bất kỳ vị trí nào trong số đó, tổng cộng có $D_{n-1}\times (n-1)$ trường hợp.

Đối với trường hợp thứ hai, trong $n-1$ phong bì đầu tiên có một phong bì bỏ đúng và các phong bì còn lại đều bỏ sai: mục đích xét trường hợp này là nếu trong $n-1$ phong bì có một phong bì bỏ đúng, thì chỉ cần đổi chỗ phong bì đúng đó với $n$, ta sẽ thu được một hoán vị mất trật tự hoàn toàn.

Các trường hợp khác không thể biến thành một hoán vị mất trật tự độ dài $n$ chỉ bằng một thao tác.

Từ đó suy ra, số hoán vị mất trật tự thỏa mãn hệ thức truy hồi:

$$
D_n=(n-1)(D_{n-1}+D_{n-2})
$$

Ở đây cũng đưa ra một hệ thức truy hồi khác:

$$
D_n=nD_{n-1}+{(-1)}^n
$$

### Các hệ thức khác

Số hoán vị mất trật tự có một biểu thức làm tròn đơn giản, tốc độ tăng trưởng chỉ sai khác một hằng số so với giai thừa:

$$
D_n=\left\lfloor\frac{n!}{\mathrm{e}} + \frac{1}{2}\right\rfloor
$$

Khi số lượng phần tử tăng lên, xác suất P tạo thành một hoán vị mất trật tự tiến gần tới:

$$
P=\lim_{n\to\infty}\frac{D_n}{n!}=\frac{1}{\mathrm{e}}
$$
