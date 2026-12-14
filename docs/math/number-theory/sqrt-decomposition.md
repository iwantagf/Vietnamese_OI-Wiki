Chia khối số học (Sqrt Decomposition in Number Theory) có thể tính nhanh một số tổng có dạng

$$
\sum_{i=1}^nf(i)g\left(\left\lfloor\dfrac ni\right\rfloor\right).
$$

Nếu có thể tính $\sum_{i=l}^{r}f(i)$ trong thời gian $O(1)$ hoặc đã tiền xử lý mảng cộng dồn (Prefix Sum) của $f$, chia khối số học có thể tính giá trị của tổng trên trong thời gian $O(\sqrt{n})$.

Chia khối số học thường được kết hợp sử dụng với các kỹ thuật như [Nghịch đảo Möbius](./mobius.md).

## Ý tưởng

Trước tiên, ta dùng một ví dụ đơn giản để minh họa ý tưởng của chia khối số học. Giả sử cần tính số lượng điểm nguyên nằm dưới đường hyperbol như hình vẽ dưới đây:

![Các điểm nguyên dưới đường hyperbol](./images/sqrt-decomposition.svg)

Điều này tương đương với việc tính tổng:

$$
\sum_{i=1}^{11}\left\lfloor\dfrac{11}{i}\right\rfloor.
$$

Đây là trường hợp đặc biệt của tổng đã nêu ở trên khi $f(k)=1,~g(k)=k$.

Cách làm đơn giản nhất đương nhiên là tính từng cột rồi cộng lại, nhưng làm vậy sẽ phải tính số điểm nguyên ở mỗi cột $i=1,2,\cdots,11$. Quan sát hình vẽ có thể thấy, các cột điểm nguyên này có thể chia thành $5$ khối, trong mỗi khối chiều cao của các cột điểm là giống nhau, tạo thành một lưới điểm hình chữ nhật. Vì vậy, chỉ cần biết được chiều rộng của các khối này, ta có thể nhanh chóng hoàn thành việc thống kê thông qua việc tính kích thước của các khối hình chữ nhật đó.

Đây chính là ý tưởng cơ bản của chia khối số học.

## Tính chất

Phần này thảo luận một số kết luận về việc chia khối các điểm nguyên dưới đường hyperbol $y = \dfrac{n}{x}$. Cụ thể, ta cần chia các số nguyên từ $1\sim n$ thành nhiều khối dựa theo giá trị của $\left\lfloor\dfrac{n}{i}\right\rfloor$. Đặt

$$
D(n) = \left\{\left\lfloor\dfrac{n}{i}\right\rfloor : 1 \le i \le n,~i\in\mathbf N_+\right\}.
$$

Đây là tập hợp tất cả các giá trị có thể có của $\left\lfloor\dfrac{n}{i}\right\rfloor$.

Trước hết, chỉ có $O(\sqrt{n})$ giá trị khác nhau như vậy. Do đó, số lượng khối thu được từ chia khối số học chỉ là $O(\sqrt{n})$.

???+ note "Tính chất 1"
    $|D(n)|\le 2\sqrt{n}$.

??? note "Chứng minh"
    Xét hai trường hợp:
    
    -   Khi $i\le\sqrt{n}$, $i$ có tối đa $\sqrt{n}$ giá trị, nên $\left\lfloor\dfrac{n}{i}\right\rfloor$ cũng chỉ có tối đa $\sqrt{n}$ giá trị.
    -   Khi $i>\sqrt{n}$, $\left\lfloor\dfrac{n}{i}\right\rfloor \le\dfrac{n}{i} < \sqrt{n}$ cũng chỉ có tối đa $\sqrt{n}$ giá trị.
    
    Vì vậy, tổng số lượng các giá trị có thể có là $|D(n)|\le 2\sqrt{n}$.

Thông qua phân tích kỹ hơn, thực tế ta có thể mô tả chính xác tập hợp $D(n)$ và kích thước của nó.

???+ note "Tính chất 2"
    Đặt $s = \lfloor\sqrt{n}\rfloor$. Các phần tử trong tập hợp $D(n)$ theo thứ tự từ nhỏ đến lớn lần lượt là
    
    $$
    1 < 2 < \cdots < s-1 < s \le \left\lfloor\dfrac{n}{s}\right\rfloor < \left\lfloor\dfrac{n}{s-1}\right\rfloor < \cdots < \left\lfloor\dfrac{n}{2}\right\rfloor < \left\lfloor\dfrac{n}{1}\right\rfloor = n.
    $$
    
    Hơn nữa, $|D(n)| = \lfloor \sqrt{4n+1}\rfloor - 1$.

??? note "Chứng minh"
    Trước tiên, với $1 \le i \le s$, có thể chứng minh $\left\lfloor\dfrac{n}{\lfloor n/i\rfloor}\right\rfloor = i$. Đặt $d = \left\lfloor\dfrac{n}{i}\right\rfloor$, cần chứng minh $\left\lfloor\dfrac{n}{d}\right\rfloor = i$. Viết dưới dạng bất đẳng thức, điều này tương đương với việc đã biết $d \le \dfrac{n}{i} < d + 1$, cần chứng minh $i \le \dfrac{n}{d} < i + 1$. Điều kiện đã biết có thể viết thành $i\le\dfrac{n}{d} < i + \dfrac{i}{d}$, do đó chỉ cần chứng minh $\dfrac{i}{d} \le 1$, tức là $i \le d = \left\lfloor\dfrac{n}{i}\right\rfloor$. Điều này tương đương với $i \le \dfrac{n}{i}$, luôn đúng với mọi $1 \le i \le s \le \sqrt{n}$.
    
    Kết quả này thực chất cho thấy ánh xạ $i \mapsto \left\lfloor\dfrac{n}{i}\right\rfloor$ tạo thành một song ánh giữa tập $\{i:1\le i \le s\}$ và tập $\left\{\left\lfloor\dfrac{n}{i}\right\rfloor: 1\le i\le s\right\}$. Vì các giá trị $i$ đôi một khác nhau nên $\left\lfloor\dfrac{n}{i}\right\rfloor$ cũng đôi một khác nhau. Phần tử duy nhất có khả năng trùng nhau giữa hai tập hợp chính là $s$ và $\left\lfloor\dfrac{n}{s}\right\rfloor$. Do đó, $|D(n)|=2s - \left[s = \lfloor n/s\rfloor\right]$.
    
    Để có được biểu thức cuối cùng của $|D(n)|$, ta cần xét khi nào đẳng thức $s = \left\lfloor\dfrac{n}{s}\right\rfloor$ xảy ra.
    
    -   Khi $s = \left\lfloor\dfrac{n}{s}\right\rfloor$, luôn có $s \le \dfrac{n}{s} < s + 1$, tức là $s^2 \le n < s^2+s$. Lúc này, ta có $4s^2 + 1 \le 4n + 1 < 4s^2+4s+1 = (2s+1)^2$. Hơn nữa vì $4n+1$ chắc chắn là số lẻ, vế trái có thể nới lỏng tương đương xuống $4s^2$, nên điều kiện này tương đương với $2s \le \sqrt{4n+1} < 2s+1$, tức là $\lfloor \sqrt{4n+1}\rfloor = 2s$.
    -   Khi $s < \left\lfloor\dfrac{n}{s}\right\rfloor$, luôn có $s + 1 \le \dfrac{n}{s}$, tức là $s^2 + s\le n$. Lại có $n < (s+1)^2$, suy ra $s^2 + s\le n < (s+1)^2$. Điều này tương đương với $(2s+1)^2\le 4n+1 < 4(s+1)^2+1$. Một lần nữa sử dụng tính chất $4n+1$ là số lẻ, vế phải có thể thu hẹp tương đương về $4(s+1)^2$, nên điều kiện này tương đương với $2s+1\le\sqrt{4n+1} < 2s+2$, tức là $\lfloor \sqrt{4n+1}\rfloor = 2s+1$.
    
    Tổng hợp cả hai trường hợp, ta thu được $|D(n)| = \lfloor \sqrt{4n+1}\rfloor - 1$.

Tiếp theo, hai đầu mút trái và phải của một khối đơn lẻ đều rất dễ xác định.

???+ note "Tính chất 3"
    Với $d\in D(n)$, khoảng giá trị của tất cả các số nguyên $i$ thỏa mãn $\left\lfloor\dfrac{n}{i}\right\rfloor=d$ là
    
    $$
    \left\lfloor\dfrac{n}{d+1}\right\rfloor + 1\le i \le \left\lfloor\dfrac{n}{d}\right\rfloor.
    $$

??? note "Chứng minh"
    Vì $\left\lfloor\dfrac{n}{i}\right\rfloor=d$ tương đương với bất đẳng thức
    
    $$
    d\le \dfrac{n}{i} < d+1.
    $$
    
    Điều này tiếp tục tương đương với
    
    $$
    \dfrac{n}{d+1} < i\le \dfrac{n}{d}.
    $$
    
    Sử dụng điều kiện $i\in\mathbf N_+$, ta có thể lấy phần nguyên cho bất đẳng thức này, và nó tương đương với
    
    $$
    \left\lfloor\dfrac{n}{d+1}\right\rfloor + 1 \le i\le \left\lfloor\dfrac{n}{d}\right\rfloor.
    $$

Tính chất này cũng thể hiện tính đối xứng của đồ thị: tập hợp các đầu mút phải của mỗi khối (các điểm màu xanh lá trong hình trước) chính là $D(n)$. Điều này rất dễ hiểu, vì toàn bộ đồ thị đối xứng qua đường thẳng $y=x$.

Ngoài những tính chất này ra, tập hợp $D(n)$ còn có tính chất đệ quy rất tốt:

???+ note "Tính chất 4"
    Với $m\in D(n)$, ta có $D(m)\subseteq D(n)$.

??? note "Chứng minh"
    Đặt $m = \left\lfloor\dfrac{n}{k}\right\rfloor$, khi đó, vì với mọi $i\in\mathbf N_+$, ta đều có
    
    $$
    \left\lfloor\dfrac{m}{i}\right\rfloor = \left\lfloor\dfrac{\lfloor n/k\rfloor}{i}\right\rfloor = \left\lfloor\dfrac{n}{ki}\right\rfloor \in D(n),
    $$
    
    nên $D(m)\subseteq D(n)$. Trong đó, dấu bằng thứ hai đã sử dụng tính chất về phân thức lồng nhau của [hàm phần nguyên](./basic.md#hàm-làm-tròn).

Như đã đề cập ở trên, $D(n)$ vừa là tập hợp giá trị của $\left\lfloor\dfrac{n}{i}\right\rfloor$ trong mỗi khối, vừa là tập hợp đầu mút phải của mỗi khối. Điều này có nghĩa là nếu cần áp dụng đệ quy chia khối số học (tức là giá trị của hàm tại $n$ phụ thuộc vào giá trị của nó tại $m\in D(n)\setminus\{n\}$), thì trong suốt quá trình tính toán, tập hợp các giá trị và tập hợp các đầu mút phải liên quan thực chất đều là $D(n)$. Một ví dụ điển hình là [Sàng Đỗ Giáo](./hyperbola.md#sàng-dujiao).

## Quy trình

Sử dụng các kết luận đã trình bày ở phần trước, ta thu được quy trình cụ thể của chia khối số học.

Để tính giá trị của tổng

$$
\sum_{i=1}^nf(i)g\left(\left\lfloor\dfrac ni\right\rfloor\right),
$$

ta có thể chia các chỉ số $i=1,2,\cdots,n$ thành các khối dựa trên giá trị của $\left\lfloor\dfrac ni\right\rfloor$. Vì các chỉ số có cùng giá trị $\left\lfloor\dfrac ni\right\rfloor$ tạo thành một đoạn số nguyên liên tiếp $[l,r]$, nên giá trị của tổng trong khối đó là

$$
\left(\sum_{i=l}^rf(i)\right)\cdot g\left(\left\lfloor\dfrac nl\right\rfloor\right).
$$

Để tính nhanh tổng này, thông thường cần có khả năng tính nhanh tổng vế trái liên quan đến $f$. Đôi khi biểu thức của tổng này đã biết trước và có thể tính mỗi lần trong thời gian $O(1)$; đôi khi có thể tiền xử lý mảng cộng dồn (Prefix Sum) của nó, vẫn cho phép truy vấn mỗi lần trong thời gian $O(1)$.

Khi tính tuần tự đầu mút trái và phải của mỗi khối, đầu mút trái $l$ của khối hiện tại bằng đầu mút phải của khối trước cộng thêm $1$, còn đầu mút phải của khối hiện tại bằng $\left\lfloor\dfrac n{\lfloor n/l\rfloor}\right\rfloor$. Từ đó, ta thu được mã giả sau:

$$
\begin{array}{l}
\textbf{Algorithm }\text{Sum}(f,g,n):\\
\textbf{Input. }n,~s(k)=\sum_{i=1}^kf(i),~g(k).\\
\textbf{Output. }S(n) = \sum_{i=1}^nf(i)g(\lfloor n/i\rfloor).\\
\textbf{Method.}\\
\begin{array}{ll}
1 & l \gets 1\\
2 & \textit{result} \gets 0 \\
3 & \textbf{while } l \leq n \textbf{ do}\\
4 & \qquad r \gets \left\lfloor \dfrac{n}{\lfloor n/l \rfloor} \right\rfloor\\
5 & \qquad \textit{result} \gets \textit{result} + (s(r)-s(l-1))\cdot g\left(\left\lfloor \dfrac{n}{l} \right\rfloor\right)\\
6 & \qquad l \gets r+1\\
7 & \textbf{end while}\\
8 & \textbf{return }\textit{result}
\end{array}
\end{array}
$$

Giả sử độ phức tạp thời gian của mỗi lần tính $s(\cdot)$ là $O(1)$, thì độ phức tạp thời gian của toàn bộ quá trình là $O(\sqrt{n})$.

## Mở rộng

Phần trên đã thảo luận dạng phổ biến nhất và cơ bản nhất của chia khối số học. Phần này tiếp tục thảo luận các dạng mở rộng của chia khối số học.

### Chia khối số học làm tròn lên

Chia khối số học có thể được dùng để tính các tổng có chứa phép làm tròn lên (hàm trần):

$$
\sum_{i=1}^nf(i)g\left(\left\lceil\dfrac ni\right\rceil\right).
$$

Vì $\left\lceil\dfrac ni\right\rceil = \left\lfloor\dfrac {n-1}i\right\rfloor + 1$, tổng này có thể được chuyển về dạng làm tròn xuống:

$$
f(n)g(1) + \sum_{i=1}^{n-1}f(i)g\left(\left\lfloor\dfrac {n-1}i\right\rfloor + 1\right).
$$

Lưu ý rằng cận trên của tổng đã thay đổi, đồng thời có thêm một số hạng riêng lẻ khi $i=n$.

### Chia khối số học đa chiều

Chia khối số học cũng có thể được dùng để xử lý các tổng chứa nhiều hơn một biểu thức phần nguyên:

$$
\sum_{i=1}^{n}f(i)g\left(\left\lfloor\dfrac {n_1}i\right\rfloor,\left\lfloor\dfrac {n_2}i\right\rfloor,\cdots,\left\lfloor\dfrac {n_m}i\right\rfloor\right).
$$

Trong đó, thường có $n\le\min\{n_1,n_2,\cdots,n_m\}$, nếu không thì cần xử lý riêng trường hợp có một $\lfloor n_j/i\rfloor=0$ nào đó. Để áp dụng tư tưởng chia khối số học, cần đảm bảo trong mỗi khối, giá trị của tất cả các biểu thức phần nguyên $\left\lfloor\dfrac {n_1}i\right\rfloor,\left\lfloor\dfrac {n_2}i\right\rfloor,\cdots,\left\lfloor\dfrac {n_m}i\right\rfloor$ đều không thay đổi; nói cách khác, khối đa chiều phải là giao của tất cả các khối một chiều. Vì vậy, với đầu mút trái $l$ đã biết, đầu mút phải tương ứng là

$$
\min\left\{\left\lfloor\dfrac {n_1}{\lfloor n_1/l\rfloor}\right\rfloor,\left\lfloor\dfrac {n_2}{\lfloor n_2/l\rfloor}\right\rfloor,\cdots,\left\lfloor\dfrac {n_m}{\lfloor n_m/l\rfloor}\right\rfloor\right\}.
$$

Nghĩa là, lấy giá trị nhỏ nhất trong số các đầu mút phải của tất cả các chia khối một chiều làm đầu mút phải của chia khối đa chiều. Có thể hình dung qua hình vẽ sau:

![Minh họa chia khối số học đa chiều](./images/n-dimension-sqrt-decomposition.svg)

Thường gặp hơn là dạng hai chiều, lúc này có thể thay dòng $r \gets \left\lfloor \dfrac{n}{\lfloor n/l \rfloor}\right\rfloor$ trong mã giả trước thành

$$
r \gets \min\left\{\left\lfloor \dfrac{n_1}{\lfloor n_1/l \rfloor}\right\rfloor,\left\lfloor \dfrac{n_2}{\lfloor n_2/l \rfloor}\right\rfloor\right\}.
$$

### Chia khối số học với số mũ tùy ý

Chia khối số học có thể được dùng để tính tổng chứa biểu thức phần nguyên với số mũ tùy ý:

$$
\sum_{i=1}^{\lfloor n^{\alpha/\beta}\rfloor}f(i)g\left(\left\lfloor\dfrac {n^\alpha}{i^\beta}\right\rfloor\right).
$$

Trong đó, $\alpha,\beta$ là các số thực dương. Trong dạng cơ bản thảo luận ở bài viết này, $\alpha=\beta=1$.

???+ note "Tính chất"
    Với số nguyên dương $n$ và các số thực dương $\alpha, \beta$, đặt
    
    $$
    D(n,\alpha,\beta) = \left\{\left\lfloor\dfrac{n^\alpha}{i^\beta}\right\rfloor: i=1,2,\cdots,\lfloor n^{\alpha/\beta}\rfloor\right\}.
    $$
    
    Khi đó, ta có
    
    1.  $|D(n,\alpha,\beta)|\le 2n^{\alpha/(1+\beta)}$.
    2.  Với $d\in D(n,\alpha,\beta)$, khoảng giá trị của $i$ sao cho $\left\lfloor\dfrac{n^\alpha}{i^\beta}\right\rfloor=d$ là
    
        $$
        \left\lfloor\dfrac{n^{\alpha/\beta}}{(d+1)^{1/\beta}}\right\rfloor + 1\le i \le \left\lfloor\dfrac{n^{\alpha/\beta}}{d^{1/\beta}}\right\rfloor.
        $$

??? note "Chứng minh"
    Với ý thứ nhất, xét hai trường hợp:
    
    -   Khi $i\le \dfrac{n^\alpha}{i^\beta}$, ta có $i\le n^{\alpha/(1+\beta)}$, nên $\left\lfloor\dfrac{n^\alpha}{i^\beta}\right\rfloor$ có tối đa $n^{\alpha/(1+\beta)}$ giá trị.
    -   Khi $i > \dfrac{n^\alpha}{i^\beta}$, ta có $i> n^{\alpha/(1+\beta)}$, kéo theo $\dfrac{n^\alpha}{i^\beta} < n^{\alpha/(1+\beta)}$, nên $\left\lfloor\dfrac{n^\alpha}{i^\beta}\right\rfloor$ cũng chỉ có tối đa $n^{\alpha/(1+\beta)}$ giá trị.
    
    Tổng hợp hai trường hợp, ta có $|D(n,\alpha,\beta)|\le 2n^{\alpha/(1+\beta)}$.
    
    Với ý thứ hai, $\left\lfloor\dfrac{n^\alpha}{i^\beta}\right\rfloor=d$ tương đương với
    
    $$
    d \le \dfrac{n^\alpha}{i^\beta} < d+1 \iff \dfrac{n^{\alpha/\beta}}{(d+1)^{1/\beta}} < i \le \dfrac{n^{\alpha/\beta}}{d^{1/\beta}}.
    $$
    
    Lấy phần nguyên cho bất đẳng thức này, ta thu được mệnh đề thứ hai.

Sử dụng các tính chất này, ta có thể thực hiện chia khối số học với số mũ tùy ý trong độ phức tạp thời gian $O(n^{\alpha/(1+\beta)})$.

???+ example "Ví dụ"
    Chẳng hạn, đối với tổng sau khi $\alpha=\beta=1/2$:
    
    $$
    \sum_{i=1}^nf(i)g\left(\left\lfloor\sqrt{\dfrac {n}{i}}\right\rfloor\right),
    $$
    
    có thể giải quyết trong thời gian $O(n^{1/3})$ bằng chia khối số học. Khi biết đầu mút trái của khối là $l$, có thể tính đầu mút phải là $r=\left\lfloor\dfrac{n}{\lfloor\sqrt{n/l}\rfloor^2}\right\rfloor$.

## Bài tập ví dụ

???+ example "[UVa11526 H(n)](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=27&page=show_problem&problem=2521)"
    Có $T$ bộ test, mỗi bộ test gồm một số nguyên $n$. Với mỗi bộ test, in ra $\sum_{i=1}^n\left\lfloor\dfrac ni\right\rfloor$.

??? note "Lời giải"
    Theo phân tích ở trên, có thể tính gộp cho từng khối có cùng giá trị $\left\lfloor\dfrac ni\right\rfloor$. Độ phức tạp thời gian là $O(T\sqrt n)$.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/sqrt-decomposition/sqrt-decomposition_1.cpp"
    ```

???+ example "[Codeforces 1954E Chain Reaction](https://codeforces.com/contest/1954/problem/E)"
    Có một hàng gồm $n$ con quái vật, máu ban đầu của mỗi con là $a_i$. Một đòn tấn công sẽ làm giảm $k$ máu của một đoạn liên tiếp các con quái vật còn sống, máu không lớn hơn $0$ được coi là đã chết. Với mọi $k$, hãy tìm số đòn tấn công cần thiết để tiêu diệt toàn bộ quái vật. Trong đó, $n,a_i\leq 10^5$.

??? note "Lời giải"
    Đặt $a_0=0$. Giả sử để tiêu diệt toàn bộ $(i-1)$ con quái vật đầu tiên cần $T(k,i-1)$ đòn tấn công, và con quái vật thứ $i$ có máu là $a_i$. Vì khi tiêu diệt con quái vật thứ $(i-1)$, cần tấn công nó $\lceil a_{i-1}/k\rceil$ lần, tất cả các đòn tấn công này đều có thể lan sang con quái vật thứ $i$. Do đó, để tiêu diệt con quái vật thứ $i$, chỉ cần tấn công thêm $\max\{0,\lceil a_i/k\rceil-\lceil a_{i-1}/k\rceil\}$ lần. Từ đó, tổng số đòn tấn công là
    
    $$
    T(k,n)=\sum_{i=1}^n\max\left\{0,\left\lceil\dfrac{a_i}{k}\right\rceil-\left\lceil\dfrac{a_{i-1}}{k}\right\rceil\right\}.
    $$
    
    Vì $n,k$ trong bài đều khá lớn, việc tính riêng tổng này cho từng $k$ là không khả thi. Có thể xét việc duy trì dãy số $\{T(k,i)\}_k$ với mỗi $i=1,2,\cdots,n$. Ban đầu, đặt $T(k,0)\equiv 0$. Giả sử dãy $\{T(k,i-1)\}_k$ đã biết, xét xem cần chỉnh sửa nó như thế nào để thu được dãy $\{T(k,i)\}_k$. Theo phân tích ở trên, chỉ cần cộng thêm $\max\left\{0,\left\lceil\dfrac{a_i}{k}\right\rceil-\left\lceil\dfrac{a_{i-1}}{k}\right\rceil\right\}$ vào phần tử thứ $k$ của dãy là được. Sử dụng chia khối số học hai chiều, có thể tách thao tác chỉnh sửa này thành $O(\sqrt{a_{i-1}}+\sqrt{a_i})$ thao tác cập nhật cộng trên đoạn, và giá trị cộng thêm trên mỗi đoạn là cố định. Dãy $\{T(k,n)\}_k$ thu được cuối cùng chính là đáp án.
    
    Vì bài toán liên quan đến một loạt các thao tác cộng trên đoạn, và truy vấn chỉ diễn ra sau khi mọi chỉnh sửa đã hoàn tất, nên có thể duy trì mảng hiệu (Difference Array) để thực hiện các thao tác cộng trên đoạn, cuối cùng tính mảng cộng dồn để thu được dãy số cần tìm. Tổng độ phức tạp thời gian là $O(\max_i a_i+\sum_i\sqrt{a_i})$. Bài toán này cũng có các cách giải khác.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/sqrt-decomposition/sqrt-decomposition_2.cpp"
    ```

## Bài tập luyện tập

-   [UVa11526 H(n)](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=27&page=show_problem&problem=2521)
-   [Luogu P2261 CQOI2007 余数求和](https://www.luogu.com.cn/problem/P2261)
-   [Luogu P3455 POI2007 ZAP-Queries](https://www.luogu.com.cn/problem/P3455)

## Tài liệu tham khảo và chú thích

-   [杜教筛的时空复杂度分析 by riteme](https://riteme.site/blog/2018-9-11/time-space-complexity-dyh-algo.html)
