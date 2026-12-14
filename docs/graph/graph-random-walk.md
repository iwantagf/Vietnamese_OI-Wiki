Trang này giới thiệu bài toán bước đi ngẫu nhiên (random walk) trên đồ thị. Nội dung chủ yếu trình bày các phương pháp giải từ ba góc độ: đồ thị lưới, đồ thị thưa và đồ thị tổng quát, đồng thời so sánh ưu nhược điểm của từng phương pháp.

## Định nghĩa

Cho một đơn đồ thị có hướng $G=(V, E)(V=\{v_1, v_2, \cdots, v_{|V|}\})$, đỉnh xuất phát $s \in V$ và đỉnh đích $t \in V$. Mỗi cạnh $e=\left(x, y\right)$ có trọng số dương $w_e$, thỏa mãn $\forall x \in V \backslash\left\{t\right\}$, $\sum_{\left(x, y\right) \in E} w_{\left(x, y\right)}=1$, và với mọi đỉnh $x$ đều tồn tại ít nhất một đường đi từ $x$ đến $t$. Có một quân cờ xuất phát từ đỉnh bắt đầu; mỗi giây, từ đỉnh hiện tại $x$, quân cờ chọn cạnh đi ra $\left(x, y\right)$ với xác suất $w_{(x, y)}$ và di chuyển đến $y$, dừng lại khi đến đích. Hãy tính thời gian kỳ vọng cần thiết.

Thực tế, bài toán này cũng có thể được viết dưới dạng ma trận. Định nghĩa ma trận $P$:

$$
P_{x, y}=
\begin{cases}
w_{(x, y)} & \text{if } (x, y) \in E \text{ and } x \neq t \\
0 & \text{if } (x, y) \notin E \text{ or } x=t \\
\end{cases}
$$

Đáp án cần tìm chính là:

$$
\sum_{k \geq 0} k \times\left(P^k\right)_{s, t}
$$

Trong đó $\left(P^k\right)_{s, t}$ biểu thị xác suất đi đúng $k$ bước để lần đầu tiên đến được đích. Khi đồ thị hữu hạn và mọi đỉnh đều có thể đi tới đích, từ định nghĩa của $P$ có thể chứng minh được mô-đun của các giá trị riêng của nó đều nhỏ hơn $1$, do đó đáp án chắc chắn hội tụ.

Để thuận tiện trình bày, trong trang này nếu không có giải thích gì thêm, ta luôn dùng $n$ để chỉ $|V|$ và $m$ để chỉ $|E|$.

Ngoài ra, trong trang này, đồ thị thưa (sparse graph) chỉ đồ thị có số cạnh và số đỉnh cùng bậc.

## Đồ thị lưới

???+ note "Bài tập ví dụ 1 [Circles of Waiting](https://codeforces.com/problemset/problem/963/E)"
    Có một quân cờ ban đầu được đặt tại điểm $(0,0)$ trên hệ trục tọa độ Đề-các. Mỗi giây quân cờ sẽ di chuyển ngẫu nhiên. Giả sử hiện tại nó đang ở $(x, y)$, ở giây tiếp theo nó có xác suất $p_1$ di chuyển đến $(x-1, y)$, xác suất $p_2$ di chuyển đến $(x, y-1)$, xác suất $p_3$ di chuyển đến $(x+1, y)$, và xác suất $p_4$ di chuyển đến $(x, y+1)$. Đảm bảo $p_1+p_2+p_3+p_4=1$.
    Tính thời gian kỳ vọng để quân cờ di chuyển tới một vị trí có khoảng cách Euclid tới gốc tọa độ lớn hơn $R$. $0 \leq R \leq 50$, $p_1, p_2, p_3, p_4>0$, đáp án lấy phần dư khi chia cho $10^9+7$.

### Cách làm cơ bản

Gọi $f(i, j)$ là thời gian kỳ vọng để quân cờ khi đang ở $(i, j)$ di chuyển tới một vị trí có khoảng cách Euclid tới gốc tọa độ lớn hơn $R$. Phương trình chuyển trạng thái là:

$$
f(i, j)=
\begin{cases}
p_1 f(i-1, j) + p_2 f(i, j-1) + p_3 f(i+1, j) + p_4 f(i, j+1) + 1 & i^2 + j^2 \leq R^2 \\
0 & i^2 + j^2 > R^2
\end{cases}
$$

Do phép chuyển trạng thái không có thứ tự Topo, ta cần sử dụng khử Gauss để giải. Độ phức tạp thời gian là $O\left(R^6\right)$, không thể qua được bài này.

### Phương pháp khử trực tiếp

Nhận thấy phần lớn hệ số trong các phương trình cần khử đều bằng $0$; khi khử, chỉ cần tính toán tại các vị trí có giá trị khác $0$ là có thể giảm độ phức tạp.

Xét quá trình khử: ta thực hiện khử các phương trình theo thứ tự từ trên xuống dưới trong hệ tọa độ, và từ trái sang phải trên cùng một hàng. Tô màu vàng các phương trình đã được khử, tô màu xanh lục các điểm kề với điểm màu vàng, và các điểm còn lại tô màu đen, như hình dưới đây:

![graph-random-walk-1](images/graph-random-walk-1.svg)

Tiếp theo cần khử phương trình tương ứng với ô màu xanh lục kế tiếp. Trong phương trình này, chỉ có hệ số biến tương ứng với các ô màu xanh lục và ô màu đen đầu tiên ngay bên dưới nó có thể khác $0$; đồng thời, chỉ trong các phương trình tương ứng với các ô màu xanh lục và ô màu đen đầu tiên bên dưới nó thì hệ số biến tương ứng với ô hiện tại mới có thể khác $0$.

Nhận thấy chỉ có $O(R)$ ô màu xanh lục, nên độ phức tạp thời gian để khử một phương trình đơn lẻ là $O\left(R^2\right)$. Tổng cộng chỉ có $O\left(R^2\right)$ phương trình, do đó độ phức tạp thời gian giảm xuống còn $O\left(R^4\right)$, đủ để qua bài này.

### Phương pháp biến chính

Có $O\left(R^2\right)$ phương trình và $O\left(R^2\right)$ biến; nếu có thể thu nhỏ quy mô xuống còn $O(R)$, thì khử Gauss cơ bản cũng có thể qua được.

Đặt biến tương ứng với ô đầu tiên từ trái sang phải của mỗi hàng làm biến chính (pivot/main variable), tổng cộng có $2R+1$ biến, và tìm cách biểu diễn các biến tương ứng với những ô khác dưới dạng hàm tuyến tính theo các biến chính này. Xét lần lượt từng cột từ trái sang phải; với mỗi ô $(i, j)$ ở cột hiện tại, nhận thấy $f(i, j), f(i-1, j), f(i, j-1), f(i, j+1)$ đều đã là các hàm tuyến tính biết trước theo các biến chính. Chuyển vế phương trình chuyển trạng thái, ta có:

$$
f(i+1, j)=\frac{f(i, j)-p_1 f(i-1, j)-p_2 f(i, j-1)-p_4 f(i, j+1)-1}{p_3}
$$

Nhờ đó ta có thể thu được biểu diễn hàm tuyến tính của $f(i+1, j)$ theo các biến chính. Nếu $(i+1, j)$ đã có khoảng cách Euclid tới gốc tọa độ vượt quá $R$, ta thu được một phương trình: $f(i+1, j)=0$. Cuối cùng, ta sẽ thu được $2R+1$ phương trình và chỉ cần dùng khử Gauss để giải hệ phương trình này.

Trong giai đoạn truy hồi các hàm tuyến tính theo biến chính, có tổng cộng $O\left(R^2\right)$ biến, việc truy hồi một biến tốn $O(R)$ thời gian; sau đó, quy mô bài toán được thu gọn về $O(R)$. Độ phức tạp thời gian của cả hai phần đều là $O\left(R^3\right)$, nên tổng độ phức tạp thời gian cũng là $O\left(R^3\right)$, có thể qua được bài này.

### So sánh hai phương pháp

Dưới đây là so sánh hai phương pháp trên nhiều khía cạnh:

Về mặt độ phức tạp thời gian, độ phức tạp thời gian trong trường hợp xấu nhất của phương pháp biến chính trên đồ thị lưới là $O(n \sqrt{n})$ (đạt mức cao nhất khi cả chiều dài và chiều rộng của đồ thị lưới đều ở mức $O(\sqrt{n})$), trong khi độ phức tạp thời gian xấu nhất của phương pháp khử trực tiếp trên đồ thị lưới là $O\left(n^2\right)$, nên phương pháp biến chính tốt hơn.

Về mặt độ chính xác, đối với một số bài toán yêu cầu tính toán số thực thay vì lấy modulo, độ chính xác của phương pháp khử trực tiếp tốt hơn phương pháp biến chính.

Về mặt khả năng áp dụng, hai phương pháp phù hợp với các tình huống khác nhau.

Khi trong đồ thị lưới có chướng ngại vật hoặc xác suất đi qua một số cạnh bằng $0$, với mỗi chướng ngại vật hoặc cạnh có xác suất bằng $0$, phương pháp biến chính cần thêm một biến chính mới. Khi số lượng chướng ngại vật hoặc cạnh có xác suất bằng $0$ nhiều hơn $O(R)$, độ phức tạp thời gian của phương pháp biến chính sẽ tăng lên, trong khi độ phức tạp thời gian của phương pháp khử trực tiếp vẫn không đổi.

Tuy nhiên, phương pháp biến chính còn có thể thực hiện việc khử cho các phương trình chuyển trạng thái tương tự đồ thị lưới, ví dụ như $f(i, j)=p_1 f(i+1, j)+p_2 f(i, j+1)+p_3 f(\operatorname{pre}(i, j))+1$, trong đó $\operatorname{pre}(i, j)=(x, y)(x \leq i, y \leq j)$ là giá trị cho trước của bài toán, còn cách phân tích độ phức tạp của phương pháp khử trực tiếp lại không áp dụng được cho mô hình này.

Ngoài ra, việc tính định thức của ma trận kề trên đồ thị lưới cũng không thể dùng phương pháp biến chính, mà chỉ có thể dùng phương pháp khử trực tiếp để tối ưu độ phức tạp thời gian.

Tóm lại, mỗi phương pháp đều có thế mạnh riêng, cần phân tích bài toán cụ thể để lựa chọn phương pháp phù hợp.

## Đồ thị thưa

???+ note "Bài tập ví dụ 2 Expected Value"
    Cho một đơn đồ thị vô hướng liên thông thưa $G=(V, E)$, có một quân cờ ban đầu được đặt tại $v_1$. Mỗi giây quân cờ sẽ chọn ngẫu nhiên đều một cạnh nối với đỉnh hiện tại để đi tới đỉnh ở đầu kia của cạnh đó. Tính thời gian kỳ vọng để đến được $v_n$. $n \leq 2000$, đáp án lấy phần dư khi chia cho $p$, với $p$ là một số nguyên tố được sinh ngẫu nhiên trong đoạn $\left[10^9, 1.01 \times 10^9\right]$.

### Kiến thức cơ bản

**Định nghĩa 4.1.** Mọi đa thức $p(\lambda)$ thỏa mãn $p(A) = 0$ được gọi là đa thức triệt tiêu của ma trận $A$.

**Định nghĩa 4.2.** Ký hiệu $I_n$ là ma trận đơn vị cấp $n$, định nghĩa đa thức đặc trưng của một ma trận $A$ kích thước $n \times n$ là $p(\lambda) = \det(\lambda I_n - A)$, trong đó $\det$ biểu thị định thức của một ma trận.
Không khó để nhận thấy bậc của đa thức đặc trưng của một ma trận $A$ cấp $n$ không vượt quá $n$.

**Định lý 4.2.** (Định lý Cayley–Hamilton) Đa thức đặc trưng của bất kỳ ma trận nào cũng là đa thức triệt tiêu của chính nó.

Do đó, bậc của đa thức triệt tiêu có bậc nhỏ nhất của một ma trận cấp $n$ cũng không vượt quá $n$.

### Giải bài toán gốc

Nhận thấy thời gian đi kỳ vọng là $E(t)=\sum_{i\geq 0}\Pr[t>i]$; nếu ta tính được xác suất đã đi $i$ bước mà vẫn chưa kết thúc, thì lấy tổng với mọi $i \geq 0$ chính là đáp án.

Gọi $f(i, j)$ là xác suất sau khi đi $i$ bước, hiện đang dừng tại $j$ và chưa từng đi qua $n$, khi đó ta có:

$$
f(i,j)=\sum_{(k,j)\in E}\frac{f(i-1,k)}{\deg_k}(j\neq n)
$$

Trong đó $\deg_k$ biểu thị bậc của đỉnh $k$.

Nhận thấy phép chuyển trạng thái của $f$ không phụ thuộc vào $i$, có thể coi một lần chuyển trạng thái là phép nhân với một ma trận, tức là $f_{i+1}=f_i M$. Do bậc của đa thức triệt tiêu nhỏ nhất của $M$ không vượt quá $n$, nên độ dài công thức truy hồi ngắn nhất của $f$ cũng không vượt quá $n$, suy ra độ dài công thức truy hồi ngắn nhất của $\Pr[t>i]=\sum_{j=1}^{n-1}f(i,j)$ cũng không vượt quá $n$. Ta có thể tính $\Pr[t>0],\Pr[t>1],\cdots,\Pr[t>3n]$ trong thời gian $O(nm)$, sau đó sử dụng thuật toán *Berlekamp–Massey* để tìm công thức truy hồi ngắn nhất của $\Pr[t > i]$ trong thời gian $O(n^2)$.

Xét việc tìm hàm sinh của một dãy truy hồi tuyến tính bậc $k$ là $a$. Giả sử với $i \geq i_0$ thì $a_i=\sum_{j=1}^k c_j a_{i-j}$. Ký hiệu hàm sinh của $a$ và $c$ lần lượt là $A(x)$ và $C(x)$, khi đó $A(x)=A(x)C(x)+A_0(x)$, trong đó $A_0(x)$ được quyết định bởi các số hạng có $i < i_0$.

Quay lại bài toán gốc, sau khi tìm được công thức truy hồi ngắn nhất của $\Pr[t > i]$, ta có thể tính được $C(x)$ và $A_0(x)$ (định nghĩa giống như đoạn trên), chuyển vế thu được $A(x)=\frac{A_0(x)}{1-C(x)}$. Thứ chúng ta cần tìm là $\sum_{i\geq 0}[x^i]A(x)$; không khó nhận ra giá trị này chính bằng $A(1)$, chỉ cần thay $x = 1$ vào bài toán gốc để tính. Vì modulo là một số nguyên tố ngẫu nhiên nên có thể coi mẫu số sẽ không bằng $0$.

Như vậy, chúng ta đã giải quyết được bài toán này trong độ phức tạp thời gian $O(nm+n^2)$. Nếu số đỉnh và số cạnh của đồ thị $G$ cùng bậc, có thể coi độ phức tạp thời gian trong bài toán này là $O(n^2)$.

## Đồ thị tổng quát

???+ note "Bài tập ví dụ 3 Frank"
    Cho một đơn đồ thị có hướng liên thông mạnh $G = (V, E)$. Với mọi $1 \leq s \leq n$, $1 \leq t \leq n$, $s \neq t$, hãy trả lời câu hỏi sau:
    Có một quân cờ ban đầu được đặt tại $v_s$. Mỗi giây quân cờ sẽ chọn ngẫu nhiên đều một cạnh đi ra từ đỉnh hiện tại để đi tới đỉnh mà cạnh đó hướng tới. Tính thời gian kỳ vọng để đến được $v_t$. $3 \leq n \leq 400$.

### Phân tích và chuyển đổi

Gọi $p_{i, j}$ là xác suất khi quân cờ ở $i$ chọn cạnh đi ra $(i, j)$ để đi tới $j$; đặc biệt, khi không tồn tại cạnh đi ra thì xác suất bằng $0$. Gọi $f_{i,j}$ là thời gian kỳ vọng để đi ngẫu nhiên từ $i$ đến $j$; đặc biệt, $f_{i,i} = 0$. Khi $i \neq j$, phương trình chuyển trạng thái là:

$$
f_{i,j}=1+\sum_{1\leq k\leq n}p_{i,k}f_{k,j}
$$

Khi $i = j$, gọi $g_i$ là thời gian kỳ vọng bắt đầu đi ngẫu nhiên từ $i$ và quay trở lại $i$ lần đầu tiên, khi đó:

$$
f_{i,i}=1-g_i+\sum_{1\le k\le n}p_{i,k}f_{k,i}
$$

Để thuận tiện quan sát, ta viết phương trình chuyển trạng thái dưới dạng ma trận. Gọi $P$ là ma trận chuyển trạng thái của đồ thị này, $F$ là ma trận đáp án, $I$ là ma trận đơn vị cấp $n$, $J$ là ma trận toàn $1$ cấp $n$, và $G$ là một ma trận cấp $n$ thỏa mãn $G_{i,i} = g_i$, các vị trí khác bằng $0$, thì:

$$
F=J-G+PF
$$

Nếu chúng ta có thể tính được $G$, thì chỉ cần giải phương trình:

$$
(I - P)F = J - G
$$

### Cách tính $G$

**Định nghĩa 5.1.** Định nghĩa phân phối dừng (stationary distribution) của một ma trận chuyển trạng thái $P$ cấp $n$ là một vector $n$ chiều $\pi$, thỏa mãn $\sum_{i=1}^{n}\pi_{i}=1$ và $\pi P = \pi$. Trong đó, giá trị mỗi chiều của $\pi$ đều nằm trong đoạn $[0,1]$.

Chúng ta dễ dàng nhận ra ý nghĩa thực tế của phân phối dừng. Nếu tại một thời điểm nào đó quân cờ có xác suất $\pi_i$ dừng tại $v_i$, thì ở bất kỳ thời điểm nào sau đó, quân cờ vẫn thỏa mãn phân phối xác suất này. Ta có thể giải phương trình bằng khử Gauss trong thời gian $O(n^3)$ để tìm $\pi$; vậy $\pi$ và $G$ có mối quan hệ gì?

**Định lý 5.1.** Với mọi $1 \leq i \leq n$, ta có $\pi_i g_i = 1$.

???+ note "Chứng minh"
    Từ $F = J - G + PF$, chuyển vế ta được:
    
    $$
    G = PF + J - F
    $$
    
    Nhân cả hai vế bên trái với $\pi$, ta có:
    
    $$
    \pi G = \pi PF + \pi J - \pi F
    $$
    
    Theo định nghĩa của $\pi$ ta có $\pi P = \pi$, do đó:
    
    $$
    \pi G = \pi J
    $$
    
    Suy ra:
    
    $$
    \pi_i g_i = \sum_{j=1}^n \pi_j = 1  
    $$

Mệnh đề ban đầu được chứng minh.

Do đó, thông qua việc đưa vào phân phối dừng, chúng ta có thể tính được $G$ trong thời gian $O(n^3)$.

### Giải bài toán gốc

Khi giải phương trình có một vấn đề: $(I - P)$ không đủ hạng (not full rank), nên không thể nhân với ma trận nghịch đảo để giải.

**Định nghĩa 5.2.** Định nghĩa một cây khung có hướng gốc $r \in V$ của đồ thị có hướng $G = (V,E)$ là một đồ thị con $T = (V,A)$ của $G$ thỏa mãn:

1.  Với mọi $i \neq r$, bậc ra của $i$ bằng $1$.
2.  Bậc ra của $r$ bằng $0$.
3.  Trong $T$ không tồn tại chu trình.

**Bổ đề 5.1.** (Định lý Ma trận–Cây trên đồ thị có hướng) Đối với một đồ thị có hướng $G$, gọi $D$ là ma trận bậc ra của nó, tức là $D_{i,i} = d_i$, $D_{i,j} = 0\ (i \neq j)$, trong đó $d_i$ là bậc ra của $i$; gọi $A$ là ma trận kề của nó, thì số lượng cây khung có hướng gốc $r$ của $G$ bằng định thức của $D - A$ sau khi bỏ đi hàng thứ $r$ và cột thứ $r$.

**Định lý 5.2.** Đối với ma trận chuyển trạng thái $P$ của một đồ thị liên thông mạnh $G = (V,E)$, hạng của $(I - P)$ là $n - 1$.

???+ note "Chứng minh"
    Vì nhân một hàng của ma trận với một hằng số khác $0$ không làm thay đổi hạng của nó, nên ta nhân hàng thứ $i$ của $(I - P)$ với bậc ra của $v_i$ để thu được ma trận mới $L$, và chỉ cần chứng minh hạng của $L$ bằng $n - 1$ là đủ.  
    Do tổng mỗi hàng của $L$ đều bằng $0$, nếu cộng tất cả các vector cột của $L$ lại sẽ thu được vector $0$, tức là các vector này phụ thuộc tuyến tính, suy ra hạng của $L$ không thể bằng $n$.  
    Không khó nhận thấy $L$ bằng ma trận bậc ra của đồ thị $G$ trừ đi ma trận kề của nó; theo Bổ đề 5.1, định thức của $L$ sau khi bỏ hàng thứ $i$ và cột thứ $i$ biểu thị số lượng cây khung có hướng gốc $v_i$.  
    Vì $G$ liên thông mạnh nên số lượng cây khung có hướng gốc tại bất kỳ đỉnh nào cũng đều khác $0$, tức là $L$ sau khi bỏ hàng thứ $i$ và cột thứ $i$ vẫn đủ hạng.  
    Vì thêm vào một cột không làm giảm hạng, nên tất cả các vector hàng của $L$ sau khi bỏ hàng thứ $i$ đều độc lập tuyến tính. Do đó hạng của $L$ bằng $n - 1$.  
    Quay lại bài toán gốc, xét việc giải phương trình trong bài toán. Để thuận tiện, ta viết phương trình dưới dạng $AX = B$, trong đó $A$ và $B$ đã biết, cần giải tìm $X$. Do $A$ không đủ hạng nên có vô số nghiệm, trước tiên ta tìm một nghiệm riêng.  
    Thực hiện khử Gauss đồng thời trên $A$ và $B$. Biến đổi $n - 1$ hàng đầu của $A$ về dạng chỉ có đường chéo chính và cột thứ $n$ có giá trị, còn hàng cuối cùng khử về toàn $0$, tức là dạng sau:
    
    $$
    \begin{bmatrix}
    1 & 0 & 0 & \cdots & 0 & a_1 \\0&1&0&\cdots&0&a_2\\0&0&1&\cdots&0&a_3\\
    \vdots&\vdots&\vdots&\ddots&\vdots&\vdots
    \\0&0&0&\cdots&1&a_{n-1}\\0&0&0&\cdots&0&0
    \end{bmatrix}
    X=
    \begin{bmatrix}
    b_{1,1}&b_{1,2}&b_{1,3}&\cdots&b_{1,n-1}&b_{1,n}
    \\b_{2,1}&b_{2,2}&b_{2,3}&\cdots&b_{2,n-1}&b_{2,n}
    \\b_{3,1}&b_{3,2}&b_{3,3}&\cdots&b_{3,n-1}&b_{3,n}
    \\\vdots&\vdots&\vdots&\ddots&\vdots&\vdots
    \\b_{n-1,1}&b_{n-1,2}&b_{n-1,3}&\cdots&b_{n-1,n-1}&b_{n-1,n}
    \\0&0&0&\cdots&0&0
    \end{bmatrix}
    $$
    
    Đặt $X_{n,i} = 0$, ta có thể giải ra một nghiệm riêng, ký hiệu là $Y$. Tiếp theo ta điều chỉnh nghiệm riêng này thành nghiệm thực sự.  
    Nhận thấy $X_{n,i} = 0$, xét ý nghĩa tổ hợp ta có $Y_{i,j} = 1 + Y_{j,j} + P_{i,k}X_{k,j}$, từ đó không khó để giải ra $X_{i,j} = Y_{i,j} - Y_{j,j}$.  
    Cuối cùng bài toán được giải quyết trong độ phức tạp thời gian $O(n^3)$.

## Tham khảo

1.  浅谈图模型上的随机游走问题 (Bàn về bài toán bước đi ngẫu nhiên trên mô hình đồ thị). Tuyển tập bài báo Đội tuyển dự bị Quốc gia Trung Quốc IOI 2019 (pp. 17-26)
