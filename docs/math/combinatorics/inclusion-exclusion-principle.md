## Giới thiệu

???+ note "Ví dụ mở đầu"
    Giả sử trong lớp có $10$ học sinh thích Toán, $15$ học sinh thích Ngữ văn, $21$ học sinh thích Lập trình. Hỏi trong lớp có bao nhiêu học sinh thích ít nhất một môn học?

Có phải là $10+15+21=46$ học sinh không? Không phải, vì có những học sinh có thể thích cả Toán và Ngữ văn, hoặc Ngữ văn và Lập trình, thậm chí có thể thích cả ba môn.

Để thuận tiện trình bày, ta gọi tập hợp các học sinh thích Ngữ văn, Toán, Lập trình lần lượt là $A,B,C$, khi đó tổng số học sinh cần tìm bằng $|A\cup B\cup C|$. Như đã nói ở trên, nếu cộng trực tiếp số phần tử của ba tập hợp $|A|,|B|,|C|$ lại với nhau, sẽ có một số phần tử bị đếm lặp, do đó cần trừ đi $|A\cap B|,|B\cap C|,|C\cap A|$. Nhưng làm như vậy thì lại có một phần nhỏ bị trừ dư, nên cần cộng bù lại, tức là cộng thêm $|A\cap B\cap C|$. Tức là:

$$
|A\cup B\cup C|=|A|+|B|+|C|-|A\cap B|-|B\cap C|-|C\cap A|+|A\cap B\cap C|
$$

![Nguyên lý bao hàm - loại trừ - minh họa biểu đồ Venn](./images/incexcp.svg)

Mở rộng bài toán trên ra trường hợp tổng quát chính là nguyên lý bao hàm - loại trừ mà chúng ta đã quen thuộc.

## Định nghĩa

Giả sử các phần tử trong tập vũ trụ U có n tính chất khác nhau, tính chất thứ i được gọi là $P_i$, và các phần tử có tính chất $P_i$ tạo thành tập hợp $S_i$, khi đó:

$$
\begin{aligned}
\left|\bigcup_{i=1}^{n}S_i\right|=&\sum_{i}|S_i|-\sum_{i<j}|S_i\cap S_j|+\sum_{i<j<k}|S_i\cap S_j\cap S_k|-\cdots\\
&+(-1)^{m-1}\sum_{a_i<a_{i+1} }\left|\bigcap_{i=1}^{m}S_{a_i}\right|+\cdots+(-1)^{n-1}|S_1\cap\cdots\cap S_n|
\end{aligned}
$$

Tức là:

$$
\left|\bigcup_{i=1}^{n}S_i\right|=\sum_{m=1}^n(-1)^{m-1}\sum_{a_i<a_{i+1} }\left|\bigcap_{i=1}^mS_{a_i}\right|
$$

### Chứng minh

Sử dụng định lý nhị thức để tính số lần xuất hiện của mỗi phần tử. Đối với phần tử x, giả sử nó xuất hiện trong các tập hợp $T_1,T_2,\cdots,T_m$, khi đó số lần xuất hiện của nó là:

$$
\begin{aligned}
Cnt=&|\{T_i\}|-|\{T_i\cap T_j|i<j\}|+\cdots+(-1)^{k-1}\left|\left\{\bigcap_{i=1}^{k}T_{a_i}|a_i<a_{i+1}\right\}\right|\\
&+\cdots+(-1)^{m-1}|\{T_1\cap\cdots\cap T_m\}|\\
=&\dbinom{m}{1}-\dbinom{m}{2}+\cdots+(-1)^{m-1}\dbinom{m}{m}\\
=&\dbinom{m}{0}-\sum_{i=0}^m(-1)^i\dbinom{m}{i}\\
=&1-(1-1)^m=1
\end{aligned}
$$

Như vậy mỗi phần tử đều xuất hiện đúng 1 lần, nên khi gộp lại sẽ thu được đúng hợp của các tập hợp. Điều phải chứng minh.

### Phần bù

Đối với **hợp của các tập hợp** trong tập vũ trụ U, ta có thể dùng nguyên lý bao hàm - loại trừ để tính; còn giao của các tập hợp thì được tính bằng cách lấy tập vũ trụ trừ đi **hợp của các phần bù**:

$$
\left|\bigcap_{i=1}^{n}S_i\right|=|U|-\left|\bigcup_{i=1}^n\overline{S_i}\right|
$$

Vế phải chỉ cần áp dụng bao hàm - loại trừ là được.

Có lẽ những độc giả từng tiếp xúc với nguyên lý bao hàm - loại trừ đều đã nắm rõ các nội dung trên, và điều mọi người quan tâm hơn là ứng dụng của nó.

Tiếp theo, chúng tôi sẽ đưa ra 3 bài toán ví dụ ở các cấp độ khác nhau để minh họa ứng dụng của nguyên lý bao hàm - loại trừ.

## Đếm số nghiệm nguyên không âm của phương trình vô định

???+ note "Đếm số nghiệm nguyên không âm của phương trình vô định"
    Cho phương trình vô định $\sum_{i=1}^nx_i=m$ và $n$ điều kiện ràng buộc $x_i\leq b_i$, trong đó $m,b_i \in \mathbb{N}$. Tìm số nghiệm nguyên không âm của phương trình.

### Khi không có ràng buộc

Nếu không có ràng buộc $x_i\leq b_i$, thì số nghiệm nguyên không âm của phương trình vô định $\sum_{i=1}^nx_i=m$ là $\dbinom{m+n-1}{n-1}$.

Chứng minh vắn tắt: Phương pháp vách ngăn (Stars and bars).

Tương đương với việc bạn có $m$ quả bóng cần chia vào $n$ chiếc hộp, cho phép có hộp rỗng. Bài toán này không thể giải trực tiếp bằng tổ hợp.

Do đó ta thêm vào $n-1$ quả bóng nữa, bài toán trở thành chọn $n-1$ quả bóng trong một dãy gồm $m+n-1$ quả bóng, khi đó $n-1$ quả bóng này sẽ chia dãy thành $n$ phần, vừa khít tương ứng 1-1 để đặt vào $n$ chiếc hộp. Vậy số cách chọn $n-1$ quả bóng trong $m+n-1$ quả bóng chính là $\dbinom{m+n-1}{n-1}$.

### Mô hình bao hàm - loại trừ

Tiếp theo ta thử trừu tượng hóa mô hình nguyên lý bao hàm - loại trừ:

1.  Tập vũ trụ U: Các nghiệm nguyên không âm của phương trình vô định $\sum_{i=1}^nx_i=m$.
2.  Phần tử: Các biến $x_i$.
3.  Tính chất: Tính chất của $x_i$ là điều kiện mà $x_i$ thỏa mãn, tức là điều kiện $x_i\leq b_i$.

Mục tiêu: Kích thước của tập hợp khi tất cả các biến đều thỏa mãn tính chất tương ứng, tức là $|\bigcap_{i=1}^nS_i|$.

Đại lượng này có thể tính bằng $\left|\bigcap_{i=1}^{n}S_i\right|=|U|-\left|\bigcup_{i=1}^n\overline{S_i}\right|$. $|U|$ có thể tính bằng số tổ hợp, còn phần sau tự nhiên khai triển theo nguyên lý bao hàm - loại trừ.

Khi đó bài toán trở thành tìm kích thước giao của một số tập $\overline{S_{a_i}}$. Xét ý nghĩa của $\overline{S_{a_i} }$, nó biểu thị số nghiệm thỏa mãn $x_{a_i}\geq b_{a_i}+1$. Còn giao biểu thị việc đồng thời thỏa mãn các điều kiện này. Do đó trong phương trình vô định tương ứng với giao này, có một số biến có **ràng buộc cận dưới**, còn một số biến thì không có ràng buộc.

Làm thế nào để loại bỏ các ràng buộc cận dưới này? Vì ta đang tìm nghiệm nguyên không âm, mà cận dưới của một số biến lại lớn hơn $0$, nên ta chỉ cần **trừ đi cận dưới đó**, thì cận dưới của các biến này sẽ trở thành $0$, tức là không còn cận dưới nữa. Do đó đối với

$$
\left|\bigcap_{a_i<a_{i+1} }^{1\leq i\leq k}\overline{S_{a_i}}\right|
$$

dạng phương trình vô định tương ứng là:

$$
\sum_{i=1}^nx_i=m-\sum_{i=1}^k(b_{a_i}+1)
$$

Vậy cái này cũng có thể tính bằng số tổ hợp rồi. Mảng $a$ có độ dài $k$ này tương đương với việc duyệt tập con.

## HAOI2008 Mua sắm bằng tiền xu

???+ note "HAOI2008 Mua sắm bằng tiền xu"
    Có 4 loại mệnh giá tiền xu, mệnh giá của loại thứ i là $C_i$. Có $n$ truy vấn, mỗi truy vấn cho số lượng của từng loại tiền xu là $D_i$ và một mức giá $S$, hỏi có bao nhiêu cách trả tiền.
    
    $n\leq 10^3,S\leq 10^5$.

Nếu dùng quy hoạch động cái túi thì độ phức tạp là $O(4nS)$, không thể đáp ứng được. Đặc điểm rõ ràng nhất của bài này là tổng cộng chỉ có bốn loại tiền xu. Trừu tượng hóa mô hình, thực chất bài toán yêu cầu tìm số nghiệm nguyên không âm của phương trình $\sum_{i=1}^4C_ix_i=S,x_i\leq D_i$.

Áp dụng cách làm bao hàm - loại trừ tương tự, tính chất của $x_i$ là $x_i\leq D_i$. Áp dụng công thức nguyên lý bao hàm - loại trừ, cuối cùng ta cần giải:

$$
\sum_{i=1}^4C_ix_i=S-\sum_{i=1}^kC_{a_i}(D_{a_i}+1)
$$

Đây chính là bài toán cái túi vô hạn. Bài toán này có thể tiền xử lý, tính cả các truy vấn thì tổng độ phức tạp là $O(4S+2^4n)$.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/inclusion-exclusion-principle/inclusion-exclusion-principle_1.cpp"
    ```

## Bài toán tô màu đồ thị con của đồ thị đầy đủ

Ba bài toán trước đều là ứng dụng xuôi của nguyên lý bao hàm - loại trừ, bài toán này sẽ cần đến phân tích ngược của nguyên lý bao hàm - loại trừ.

???+ note "Bài toán tô màu đồ thị con của đồ thị đầy đủ"
    A và B thích tô màu cho đồ thị (không nhất thiết liên thông), với quy tắc là các đỉnh kề nhau phải tô cùng một màu. Hôm nay A và B chơi trò chơi trên **đồ thị đầy đủ** $n$ đỉnh $G=(V,E)$. Họ định nghĩa một hàm đánh giá $F(S)$, trong đó S là tập cạnh khác rỗng, $\varnothing\neq S\subseteq E$. Giá trị của $F(S)$ là tổng số cách tô màu đồ thị $G'=(V,S)$ bằng $m$ màu. Một quy tắc khác của họ là nếu $|S|$ lẻ thì điểm của A tăng thêm $F(S)$, ngược lại điểm của B tăng thêm $F(S)$. Hỏi hiệu số điểm giữa A và B.

### Dạng toán học

Thoạt nhìn, hướng thuật toán của bài toán này không rõ ràng, do đó với những bài hóc búa, trước tiên cần trừu tượng hóa về dạng toán học. Hiệu số điểm chính là hiệu đối xứng chẵn lẻ, có thể dùng lũy thừa của -1 làm hệ số. Đại lượng cần tìm là:

$$
Ans=\sum_{\varnothing\neq S\subseteq E}(-1)^{|S|-1}F(S)
$$

### Mô hình bao hàm - loại trừ

Các đỉnh kề nhau tô cùng một màu, ta coi đó là một tính chất. Ở đây trước tiên ta không tuân theo quy tắc tô màu, giả sử ta dùng trực tiếp m màu để tô cho đồ thị. Đối với đồ thị $G'=(V,S)$, ta coi nó là **phần tử**. **Tính chất** $x_i=x_j$ có nghĩa là đỉnh i, j được tô cùng màu (lưu ý, không yêu cầu giữa i, j có cạnh nối).

Còn **tập hợp** tương ứng với tính chất $x_i=x_j$ được định nghĩa là $Q_{i,j}$, ý nghĩa của nó là tất cả các cách tô màu đồ thị $G'$ thỏa mãn tính chất này; kích thước của tập hợp chính là số cách tô màu thỏa mãn tính chất đó, các phần tử trong tập hợp tương ứng với tất cả các đồ thị tô màu của $G'$ thỏa mãn tính chất này.

Quay lại đề bài, «các đỉnh kề nhau phải tô cùng một màu» có thể hiểu là giao của một số tập hợp $Q$. Do đó có thể viết:

$$
F(S)=\left|\bigcap_{(i,j)\in S}Q_{i,j}\right|
$$

Ý nghĩa của vế phải biểu thức trên là số cách tô màu thỏa mãn $x_i=x_j$ với mọi cạnh $(i,j)$ nằm trong S, chính là $F(S)$.

Đã thấy rất có dáng dấp của bao hàm - loại trừ rồi phải không? Vì bản thân nguyên lý bao hàm - loại trừ không có dạng cặp hai phần tử, nên ta ánh xạ **tất cả** các cạnh $(i,j)$ lên $T=\frac{n(n-1)}{2}$ số nguyên, giả sử ánh xạ $(i,j)$ thành $k,1\leq k\leq T$, đồng thời $Q_{i,j}$ ánh xạ thành $Q_k$. Khi đó tính chất $x_i=x_j$ được định nghĩa là $P_k$.

Đồng thời S có thể biểu diễn thành tập hợp gồm một số k, tức là $S\iff K=\{k_1,k_2,\cdots,k_m\}$ (nói cách khác, ta đã thiết lập quan hệ tương đương giữa tập cạnh và tập số).

Còn E tương ứng với tập hợp $M=\left\{1,2,\cdots,\frac{n(n-1)}{2}\right\}$. Thế thì:

$$
F(S)\iff F(\{ {k_i}\})=\left|\bigcap_{k_i}Q_{k_i}\right|
$$

### Phân tích ngược

Khi đó khai triển biểu thức cần tìm:

$$
\begin{aligned}
Ans &= \sum_{\varnothing\neq K\subseteq M}(-1)^{|K|-1}\left|\bigcap_{k_i\in K}Q_{k_i}\right|\\
    &= \sum_{i}|Q_i|-\sum_{i<j}|Q_i\cap Q_j|+\sum_{i<j<k}|Q_i\cap Q_j\cap Q_k|-\cdots+(-1)^{T-1}\left|\bigcap_{i=1}^TQ_i\right|
\end{aligned}
$$

Thế là xuất hiện dạng khai triển của nguyên lý bao hàm - loại trừ, do đó suy ngược lại từ biểu thức này:

$$
Ans=\left|\bigcup_{i=1}^TQ_i\right|
$$

Xét tiếp ý nghĩa của vế phải, chỉ cần thỏa mãn bất kỳ điều kiện nào trong $1\sim T$ là được, tức là số cách tô màu sao cho tồn tại hai đỉnh cùng màu (không nhất thiết kề nhau)! Mà ta biết tập vũ trụ của các cách tô màu là $U$, hiển nhiên $|U|=m^n$. Chuyển sang phần bù, chính là tìm số cách tô màu sao cho các đỉnh đôi một khác màu, tức là $A_m^n=\frac{m!}{(m-n)!}$. Do đó:

$$
Ans=m^n-A_m^n
$$

Để giải bài toán này, trước tiên ta trừu tượng hóa dạng toán học của đề bài, sau đó bắt đầu từ điều kiện chứa nhiều thông tin nhất trong đề là định nghĩa hàm $F(S)$, chuyển đổi nó thành giao, hợp, bù của các tập hợp. Tiếp theo đưa biểu thức về dạng của nguyên lý bao hàm - loại trừ và **suy ngược lại** để ra kết quả cuối cùng. Bài toán này thể hiện chính xác việc sử dụng ngược nguyên lý bao hàm - loại trừ.

## Bao hàm - loại trừ trong Lý thuyết số

Nguyên lý bao hàm - loại trừ có thể giải quyết khéo léo một số bài toán lý thuyết số.

### Dùng nguyên lý bao hàm - loại trừ đếm số cặp có ước chung lớn nhất bằng k

Xét bài toán sau:

???+ note "Đếm số cặp có ước chung lớn nhất bằng $k$"
    Cho $1 \le x, y \le N$, $f(k)$ biểu thị số cặp có thứ tự $(x, y)$ có ước chung lớn nhất bằng $k$, tìm giá trị từ $f(1)$ đến $f(N)$.

Bài toán này cũng có thể giải bằng hàm Euler hoặc nghịch đảo Möbius, nhưng đều không đơn giản bằng nguyên lý bao hàm - loại trừ.

Từ nguyên lý bao hàm - loại trừ có thể thấy, trước tiên tìm tất cả các cặp có $k$ là **ước chung**, sau đó loại bỏ tất cả các cặp có bội của $k$ là **ước chung**, những cặp còn lại chính là các cặp có $k$ là **ước chung lớn nhất**. Tức là $f(k)=$ số cặp có $k$ là **ước chung** $-$ số cặp có bội của $k$ là **ước chung**.

Hơn nữa có thể thấy, số cặp có bội của $k$ là **ước chung** bằng tổng số cặp có bội của $k$ là **ước chung lớn nhất**. Do đó, có thể viết biểu thức sau:

$$
f(k)= \lfloor (N/k) \rfloor ^2 - \sum_{i=2}^{i*k \le N} f(i*k)
$$

Vì khi $k>N/2$ có thể tính trực tiếp $f(k)= \lfloor (N/k) \rfloor ^2$, nên có thể tính ngược từ $f(N)$ về $f(1)$. Vậy là ta đã hoàn thành bài toán bằng nguyên lý bao hàm - loại trừ.

```cpp
for (long long k = N; k >= 1; k--) {
  f[k] = (N / k) * (N / k);
  for (long long i = k + k; i <= N; i += k) f[k] -= f[i];
}
```

Độ phức tạp thời gian của phương pháp trên là $O( \sum_{i=1}^{N} N/i)=O(N \sum_{i=1}^{N} 1/i)=O(N \log N)$.

Tặng kèm 3 bài tương tự để mọi người luyện tập:

-   [Luogu P2398 GCD SUM](https://www.luogu.com.cn/problem/P2398)
-   [Luogu P2158\[SDOI2008\] 仪仗队](https://www.luogu.com.cn/problem/P2158)
-   [Luogu P1447\[NOI2010\] 能量采集](https://www.luogu.com.cn/problem/P1447)

### Dùng nguyên lý bao hàm - loại trừ suy ra công thức hàm Euler

Xét bài toán sau:

???+ note "Công thức hàm Euler"
    Tìm hàm Euler $\varphi(n)$. Trong đó $\varphi(n)=|\{1\leq x\leq n|\gcd(x,n)=1\}|$.

Tính trực tiếp mất $O(n\log n)$, dùng sàng tuyến tính là $O(n)$, dùng sàng Du là $O(n^{\frac{2}{3}})$ (mà nói chứ một bài nhập môn lý thuyết số giải bằng bao hàm - loại trừ sao lại lôi cả sàng Du vào đây nhỉ). Tiếp theo ta xét việc dùng bao hàm - loại trừ để suy ra công thức của hàm Euler.

Để kiểm tra hai số có nguyên tố cùng nhau hay không, trước tiên phân tích thừa số nguyên tố:

$$
n=\prod_{i=1}^k{p_i}^{c_i}
$$

Khi đó yêu cầu với mọi $p_i$, $x$ đều không phải là bội của $p_i$, tức là $p_i\nmid x$. Coi đây là tính chất, tập hợp tương ứng là $S_i$, do đó ta có:

$$
\varphi(n)=\left|\bigcap_{i=1}^kS_i\right|=|U|-\left|\bigcup_{i=1}^k\overline{S_i}\right|
$$

Kích thước tập vũ trụ $|U|=n$, còn $\overline{S_i}$ biểu thị tập hợp các số thỏa mãn $p_i\mid x$, hiển nhiên $|\overline{S_i}|=\frac{n}{p_i}$, từ đó suy ra:

$$
\left|\bigcap_{a_i<a_{i+1}}\overline{S_{a_i}}\right|=\frac{n}{\prod p_{a_i}}
$$

Do đó thu được:

$$
\begin{aligned}
\varphi(n)&=n-\sum_{i}\frac{n}{p_i}+\sum_{i<j}\frac{n}{p_ip_j}-\cdots+(-1)^k\frac{n}{p_1p_2 \cdots p_k}\\
&=n\left(1-\frac{1}{p_1}\right)\left(1-\frac{1}{p_2}\right)\cdots\left(1-\frac{1}{p_k}\right)\\
&=n\prod_{i=1}^k\left(1-\frac{1}{p_i}\right)
\end{aligned}
$$

Đây chính là biểu diễn toán học của hàm Euler.

## Tổng quát hóa nguyên lý bao hàm - loại trừ

Nguyên lý bao hàm - loại trừ thường được dùng cho các bài toán đếm trên tập hợp. Đối với hai hàm trên tập hợp $f(S),g(S)$, nếu

$$
f(S)=\sum_{T\subseteq S}g(T)
$$

thì sẽ có:

$$
g(S)=\sum_{T\subseteq S}(-1)^{|S|-|T|}f(T)
$$

### Chứng minh

Tiếp theo ta chứng minh ngắn gọn. Ta bắt đầu biến đổi từ vế phải của đẳng thức:

$$
\begin{aligned}
&\sum_{T\subseteq S}(-1)^{|S|-|T|}f(T)\\
=&\sum_{T\subseteq S}(-1)^{|S|-|T|}\sum_{Q\subseteq T}g(Q)\\
=&\sum_{Q}g(Q)\sum_{Q\subseteq T\subseteq S}(-1)^{|S|-|T|}\\
\end{aligned}
$$

Ta thấy tổng ở phần sau không liên quan đến $Q$, do đó tách $Q$ ra khỏi phần sau:

$$
=\sum_{Q}g(Q)\sum_{T\subseteq (S\setminus Q)}(-1)^{|S\setminus Q|-|T|}
$$

Đặt hàm $F(P)=\sum_{T\subseteq P}(-1)^{|P|-|T|}$ theo tập hợp $P$, và rút gọn hàm này:

$$
\begin{aligned}
F(P)&=\sum_{T\subseteq P}(-1)^{|P|-|T|}\\
&=\sum_{i=0}^{|P|}\dbinom{|P|}{i}(-1)^{|P|-i}=\sum_{i=0}^{|P|}\dbinom{|P|}{i}1^i(-1)^{|P|-i}\\
&=(1-1)^{|P|}=0^{|P|}
\end{aligned}
$$

Do đó giá trị của biểu thức ban đầu là:

$$
\sum_{Q}g(Q)\sum_{T\subseteq (S\setminus Q)}(-1)^{|S\setminus Q|-|T|}=\sum_{Q}g(Q)F(S\setminus Q)=\sum_{Q}g(Q)\cdot 0^{|S\setminus Q|}
$$

Phân tích cho thấy, chỉ khi $|S\setminus Q|=0$ mới có $0^0=1$, lúc này $Q=S$, đóng góp vào đáp án chính là $g(S)$; các trường hợp khác $0^{|S\setminus Q|}=0$, không đóng góp vào đáp án. Vậy ta thu được:

$$
\sum_{Q}g(Q)\cdot 0^{|S\setminus Q|}=g(S)
$$

Tổng hợp lại, điều phải chứng minh.

### Hệ quả

Dạng này còn có một hệ quả như sau. Trong tập vũ trụ $U$, đối với các hàm $f(S),g(S)$, nếu

$$
f(S)=\sum_{S\subseteq T}g(T)
$$

thì

$$
g(S)=\sum_{S\subseteq T}(-1)^{|T|-|S|}f(T)
$$

Hệ quả này thực chất là dạng phần bù, cách chứng minh tương tự.

## Đếm DAG

???+ note "Đếm DAG"
    Đếm số đồ thị có hướng không chu trình (DAG) có gắn nhãn gồm $n$ đỉnh, lấy phần dư cho $10^9+7$. $n\leq 5\times 10^3$.

### Quy hoạch động trực tiếp

Xét quy hoạch động (DP), định nghĩa $f[i,j]$ là số DAG gồm $i$ đỉnh có đúng $j$ đỉnh bậc vào bằng $0$. Giả sử sau khi bỏ đi $j$ đỉnh này, có $k$ đỉnh bậc vào bằng $0$, thì trước khi bỏ đi, $k$ đỉnh này ít nhất phải có cạnh nối từ một vài đỉnh trong $j$ đỉnh kia, tức là $2^j-1$ trường hợp; còn $j$ đỉnh này ngoài việc nối cạnh tới $k$ đỉnh kia, còn có thể nối cạnh tùy ý tới các đỉnh còn lại, có $2^{i-j-k}$ trường hợp (với mỗi đỉnh trong $k$ đỉnh và mỗi đỉnh còn lại). Do đó công thức truy hồi như sau:

$$
f[i,j]=\binom{i}{j}\sum_{k=1}^{i-j}(2^j-1)^k2^{(i-j-k)j}f[i-j,k]
$$

Độ phức tạp để tính biểu thức trên là $O(n^3)$.

### Nới lỏng ràng buộc

Định nghĩa DP ở trên là có đúng $j$ đỉnh bậc vào bằng $0$, quá khắt khe, ta có thể nới lỏng thành có ít nhất $j$ đỉnh bậc vào bằng $0$. Định nghĩa trực tiếp $f[i]$ là số DAG gồm $i$ đỉnh. Có thể dùng bao hàm - loại trừ trực tiếp. Xét $j$ đỉnh được chọn, $j$ đỉnh này có thể có cạnh nối tùy ý tới $i-j$ đỉnh còn lại, tức là $\left(2^{i-j}\right)^j=2^{(i-j)j}$ trường hợp:

$$
f[i]=\sum_{j=1}^i(-1)^{j-1}\binom{i}{j}2^{(i-j)j}f[i-j]
$$

Độ phức tạp để tính biểu thức trên là $O(n^2)$.

## Bao hàm - loại trừ Min-max

Đối với dãy $\{x_i\}$ thỏa mãn quan hệ [thứ tự toàn phần](../order-theory.md#tập-sắp-thứ-tự-bộ-phận) và các phần tử trong đó có tính cộng trừ được, đặt độ dài của dãy là $n$, và đặt $S=\{1,2,3,\cdots,n\}$, khi đó ta có:

$$
\max_{i\in S}{x_i}=\sum_{T\subseteq S}{(-1)^{|T|-1}\min_{j\in T}{x_j}}
$$

$$
\min_{i\in S}{x_i}=\sum_{T\subseteq S}{(-1)^{|T|-1}\max_{j\in T}{x_j}}
$$

**Chứng minh:** Xét một phép ánh xạ về nguyên lý bao hàm - loại trừ thông thường. Với $x\in S$, giả sử $x$ là phần tử nhỏ thứ $k$. Ta định nghĩa ánh xạ $f:x\mapsto \{1,2,\cdots,k\}$. Hiển nhiên đây là một song ánh.

Khi đó dễ thấy, với $x,y\in S$, $f(\min(x,y))=f(x)\cap f(y)$ và $f(\max(x,y))=f(x)\cup f(y)$. Do đó ta thu được:

$$
\begin{aligned}
\left|f\left(\max_{i\in S}{x_i}\right)\right|
&= \left| \bigcup_{i\in S} f(x_i) \right|\\
&= \sum_{T\subseteq S}(-1)^{|T|-1} \left|\bigcap_{j\in T}f(x_j)\right|\\
&= \sum_{T\subseteq S}(-1)^{|T|-1} \left|f\left(\min_{j\in T}{x_j}\right)\right|\\
\end{aligned}
$$

Sau đó ánh xạ ngược $\left|f\left(\max_{i\in S}{x_i}\right)\right|$ về $\max_{i\in S}{x_i}$, và đối với $\min$ cũng chứng minh tương tự.

Điều phải chứng minh.

Tuy nhiên bạn có thể thấy công thức này khá ngớ ngẩn, vì giá trị lớn nhất rõ ràng có thể tìm trực tiếp. Sở dĩ bao hàm - loại trừ min-max quan trọng như vậy là vì nó cũng đúng trên kỳ vọng, tức là:

$$
E\left(\max_{i\in S}{x_i}\right)=\sum_{T\subseteq S}{(-1)^{|T|-1}E\left(\min_{j\in T}{x_j} \right)}
$$

$$
E\left(\min_{i\in S}{x_i}\right)=\sum_{T\subseteq S}{(-1)^{|T|-1}E\left(\max_{j\in T}{x_j} \right)}
$$

**Chứng minh:** Ta xét một cách tính kỳ vọng:

$$
E\left(\max_{i\in S}{x_i}\right)=\sum_{y}{P(y=x)\max_{j\in S}{y_j}}
$$

trong đó $y$ là một dãy có độ dài $n$.

Áp dụng công thức trước đó cho $\max$ ở phía sau:

$$
\begin{aligned}E\left(\max_{i\in S}{x_i}\right)&=\sum_{y}{P(y=x)\max_{j\in S}{y_j}}\\
&=\sum_{y}{P(y=x)\sum_{T\subseteq S}{(-1)^{|T|-1}\min_{j\in T}{y_j}}} \end{aligned}
$$

Đổi thứ tự lấy tổng:

$$
\begin{aligned}E\left(\max_{i\in S}{x_i}\right)
&=\sum_{y}{P(y=x)\sum_{T\subseteq S}{(-1)^{|T|-1}\min_{j\in T}{y_j}}}\\
&=\sum_{T\subseteq S}{(-1)^{|T|-1}\sum_y{P(y=x)\min_{j\in T}{y_j}}}\\
&=\sum_{T\subseteq S}{(-1)^{|T|-1}E\left(\min_{j\in T}{y_j}\right)} \end{aligned}
$$

Đối với $\min$ cũng chứng minh tương tự.

Điều phải chứng minh.

Còn có dạng tổng quát mạnh hơn:

$$
\underset{i\in S}{\operatorname{kthmax}{x_i}}=\sum_{T\subseteq S}{(-1)^{|T|-k}\dbinom {|T|-1}{k-1}\min_{j\in T}{x_j}}
$$

$$
\underset{i\in S}{\operatorname{kthmin}{x_i}}=\sum_{T\subseteq S}{(-1)^{|T|-k}\dbinom {|T|-1}{k-1}\max_{j\in T}{x_j}}
$$

$$
E\left(\underset{i\in S}{\operatorname{kthmax}{x_i}}\right)=\sum_{T\subseteq S}{(-1)^{|T|-k}\dbinom {|T|-1}{k-1}E\left(\min_{j\in T}{x_j}\right)}
$$

$$
E\left(\underset{i\in S}{\operatorname{kthmin}{x_i}}\right)=\sum_{T\subseteq S}{(-1)^{|T|-k}\dbinom {|T|-1}{k-1}E\left(\max_{j\in T}{x_j}\right)}
$$

Quy ước nếu $n< m$ thì $\dbinom nm=0$.

**Chứng minh:** Không mất tính tổng quát, giả sử $\forall 1\le i<n,x_i\le x_{i+1}$. Khi đó ta có:

$$
\begin{aligned}
\sum_{T\subseteq S}{(-1)^{|T|-k}\dbinom {|T|-1}{k-1}\min_{j\in T}{x_j}}
&=\sum_{i\in S}{x_i\sum_{T\subseteq S}{(-1)^{|T|-k}\dbinom {|T|-1}{k-1}\left[x_i=\min_{j\in T}{x_j} \right]}}\\
&=\sum_{i\in S}{x_i\sum_{j=k}^n{\dbinom {n-i}{j-1}\dbinom {j-1}{k-1}(-1)^{j-k}}}
\end{aligned}
$$

Lại có đồng nhất thức tổ hợp: $\dbinom ab\dbinom bc=\dbinom ac\dbinom {a-c}{b-c}$, nên ta có:

$$
\begin{aligned}
\sum_{T\subseteq S}{(-1)^{|T|-k}\dbinom {|T|-1}{k-1}\min_{j\in T}{x_j}}
&=\sum_{i\in S}{x_i\sum_{j=k}^n{\dbinom {n-i}{j-1}\dbinom {j-1}{k-1}(-1)^{j-k}}}\\
&=\sum_{i\in S}{x_i\sum_{j=k}^n{\dbinom {n-i}{k-1}\dbinom {n-i-k+1}{j-k}(-1)^{j-k}}}\\
&=\sum_{i\in S}{\dbinom {n-i}{k-1}x_i\sum_{j=k}^n{\dbinom {n-i-k+1}{j-k}(-1)^{j-k}}}\\
&=\sum_{i\in S}{\dbinom {n-i}{k-1}x_i\sum_{j=0}^{n-i-k+1}{\dbinom {n-i-k+1}j(-1)^{j}}}
\end{aligned}
$$

Khi $i=n-k+1$:

$$
\dbinom {n-i}{k-1}\sum_{j=0}^{n-i-k+1}{\dbinom {n-i-k+1}j(-1)^{j}}=1
$$

Ngược lại:

$$
\dbinom {n-i}{k-1}\sum_{j=0}^{n-i-k+1}{\dbinom {n-i-k+1}j(-1)^{j}}=0
$$

Suy ra:

$$
\sum_{i\in S}{\dbinom {n-i}{k-1}x_i\sum_{j=0}^{n-i-k+1}{\dbinom {n-i-k+1}j(-1)^{j}}}=\underset{i\in S}{\operatorname{kthmax}}{x_i}
$$

Ba công thức còn lại chứng minh tương tự.

Điều phải chứng minh.

Dựa theo bao hàm - loại trừ min-max, ta còn có thể suy ra công thức sau:

$$
\underset{i\in S}{\operatorname{lcm}}{x_i}=\prod_{T\subseteq S}{\left(\gcd_{j\in T}{x_j} \right)^{(-1)^{|T|-1}}}
$$

Bởi vì $\operatorname{lcm},\gcd,a^{1},a^{-1}$ lần lượt tương ứng với $\max,\min,+,-$, tức là tương đương với việc thực hiện bao hàm - loại trừ min-max trên số mũ, nên tất nhiên là đúng.

## PKUWC2018 Bước đi ngẫu nhiên

???+ note "[PKUWC2018 Bước đi ngẫu nhiên](https://loj.ac/problem/2542)"
    Cho một cây gồm $n$ đỉnh, bạn xuất phát từ $x$, mỗi lần chọn ngẫu nhiên với xác suất như nhau một cạnh kề với đỉnh hiện tại để đi sang.
    
    Có $Q$ truy vấn. Mỗi truy vấn cho một tập $S$, hỏi nếu xuất phát từ $x$ và bước đi ngẫu nhiên liên tục cho đến khi mọi đỉnh trong tập $S$ đều được đi qua ít nhất một lần, thì kỳ vọng số bước đi là bao nhiêu.
    
    Đặc biệt, quy ước rằng ngay từ đầu đã đi qua đỉnh $x$ (tức điểm xuất phát) một lần.
    
    Lấy phần dư cho $998244353$.
    
    $1\le n\le 18,1\le Q\le 5000,1\le |S|\le n$.

Kỳ vọng số bước đi cũng chính là thời gian đi. Vậy đặt biến ngẫu nhiên $x_i$ biểu thị thời điểm lần đầu tiên đi tới đỉnh $i$. Khi đó đại lượng ta cần tìm là:

$$
E\left(\max_{i\in S}x_i\right)
$$

Sử dụng bao hàm - loại trừ min-max, ta thu được:

$$
E\left(\max_{i\in S}x_i\right)
=E\left(\sum_{T\subseteq S}(-1)^{|T|-1}\min_{i\in T}x_i\right)
=\sum_{T\subseteq S}(-1)^{|T|-1}E\left(\min_{i\in T}x_i\right)
$$

Đối với một tập hợp $T\in[n]$, xét cách tính $F(T)=E(\min_{i\in T}x_i)$.

Xét ý nghĩa của $E(\min_{i\in T}x_i)$, đó là thời gian kỳ vọng để lần đầu tiên đi tới một đỉnh nào đó trong $T$. Đặt $f(i)$ biểu thị thời gian kỳ vọng để xuất phát từ đỉnh $i$ và lần đầu tiên đi tới một đỉnh nào đó trong $T$.

-   Với $i\in T$, có $f(i)=0$.
-   Với $i\notin T$, có $f(i)=1+\frac{1}{\text{deg}(i)}\sum_{(i,j)\in E}f(j)$.

Nếu khử Gauss trực tiếp, độ phức tạp là $O(n^3)$. Khi đó nếu tính $F(T)$ cho mọi $T$ thì tổng độ phức tạp sẽ là $O(2^nn^3)$, không thể chấp nhận được. Ta sử dụng kỹ thuật khử trên cây.

Giả sử gốc của cây là $1$, cha của đỉnh $u$ là $p_u$. Đối với đỉnh lá $i$, $f(i)$ chỉ liên quan đến cha của $i$ (cũng có thể $f(i)=0$, như vậy càng tốt). Do đó ta có thể biểu diễn $f(i)$ dưới dạng $f(i)=A_i+B_if(p_i)$, trong đó $A_i,B_i$ có thể tính nhanh.

Đối với đỉnh không phải lá $i$, xét dãy các con của nó là $j_1,\cdots,j_k$. Vì $f(j_e)=A_{j_e}+B_{j_e}f(i)$ nên có thể thu được:

$$
f(i)=1+\frac{1}{\deg(i)}\sum_{e=1}^k\left(A_{j_e}+B_{j_e}f(i)\right)+\frac{f(p_i)}{\deg(i)}
$$

Biến đổi một chút ta thu được:

$$
f(i)=\frac{\deg(i)+\sum_{e=1}^kA_{j_e}}{\deg(i)-\sum_{e=1}^kB_{j_e}}+
\frac{f(p_i)}{\deg(i)-\sum_{e=1}^kB_{j_e}}
$$

Như vậy ta cũng viết được $f(i)$ dưới dạng $A_i+B_if(p_i)$. Cứ thế suy ngược lên tới tận đỉnh gốc. Mà đỉnh gốc thì không có cha. Tức là:

$$
f(1)=\frac{\deg(1)+\sum_{e=1}^kA_{j_e}}{\deg(1)-\sum_{e=1}^kB_{j_e}}
$$

Giải phương trình này ta tìm được $f(1)$, rồi suy ngược từ trên xuống một lần nữa là có được $f(i)$ của mọi đỉnh. Khi đó $F(T)=f(x)$. Độ phức tạp thời gian là $O(n)$.

Như vậy ta có thể tính $F(T)$ cho mọi $T$ với độ phức tạp thời gian $O(2^nn)$.

Quay lại phần bao hàm - loại trừ, ta biết $E(\max_{i\in S}x_i)=\sum_{T\subseteq S}(-1)^{|T|-1}F(T)$.

Đặt $F'(T)=(-1)^{|T|-1}F(T)$, khi đó ta có tiếp $E(\max_{i\in S}x_i)=\sum_{T\subseteq S}F'(T)$. Do đó có thể dùng FMT (còn gọi là tổng tiền tố tập con, hoặc biến đổi FWT OR) để tính $E(\max_{i\in S}x_i)$ cho mọi $S$ trong thời gian $O(2^nn)$, từ đó có thể trả lời các truy vấn trong $O(1)$.

### Bài tập

-   [ABC331- G - Collect Them All](https://atcoder.jp/contests/abc331/tasks/abc331_g)
-   [Luogu P4707 重返现世](https://www.luogu.com.cn/problem/P4707)

## Tài liệu tham khảo

[浅探容斥原理 - 王迪](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2013%E8%AE%BA%E6%96%87%E9%9B%86.pdf), Tuyển tập bài viết của các thành viên dự tuyển đội tuyển quốc gia Olympic Tin học Trung Quốc năm 2013

[有标号的 DAG 计数系列问题 - Cyhlnj](https://www.cnblogs.com/cjoieryl/p/10078167.html)

[Total order - Wikipedia](https://en.wikipedia.org/wiki/Total_order)
