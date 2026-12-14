## Giới thiệu

Mảng cộng dồn (Prefix Sum) và Mảng hiệu (Difference Array) là những kỹ thuật thường dùng trong lập trình thi đấu: kỹ thuật đầu dùng để tính nhanh tổng trên đoạn, kỹ thuật sau dùng để thực hiện hiệu quả các thao tác cập nhật trên đoạn.

???+ tip "Quy ước"
    Để thuận tiện cho việc trình bày, bài viết này mặc định mảng $\{a_i\}$ được đánh chỉ số từ $1$, và định nghĩa bổ sung $a_0 = 0$.

## Mảng cộng dồn (Prefix Sum)

Mảng cộng dồn có thể hiểu đơn giản là «tổng của $n$ phần tử đầu tiên trong dãy số», đây là một phương pháp tiền xử lý quan trọng.

### Mảng cộng dồn một chiều

Đối với dãy $\{a_i\}$ có độ dài $n$, nếu cần truy vấn nhiều lần tổng các số trên đoạn $[l,r]$, ta có thể nghĩ đến việc sử dụng mảng cộng dồn. Mảng cộng dồn của dãy được định nghĩa là

$$
S_{i} = \sum_{j=1}^i a_j.
$$

Nó có thể được tính lần lượt từng phần tử thông qua công thức truy hồi

$$
S_0 = 0,~ S_i = S_{i-1} + a_i
$$

Để truy vấn tổng của dãy trong đoạn $[l,r]$, ta chỉ cần tính hiệu số

$$
S([l,r]) = S_r - S_{l-1}.
$$

Như vậy, bằng cách tiền xử lý trong thời gian $O(n)$, độ phức tạp của mỗi lần truy vấn tổng đoạn được giảm xuống còn $O(1)$.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/basic/code/prefix-sum/prefix-sum_1.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/basic/code/prefix-sum/prefix-sum_1.py:core"
        ```

Trong thư viện chuẩn C++ có cài đặt sẵn hàm tính mảng cộng dồn [`std::partial_sum`](https://zh.cppreference.com/w/cpp/algorithm/partial_sum), được định nghĩa trong tệp tiêu đề `<numeric>`. Bắt đầu từ C++17, thư viện chuẩn còn cung cấp một hàm tính mảng cộng dồn có chức năng tương tự là [`std::inclusive_scan`](https://zh.cppreference.com/w/cpp/algorithm/inclusive_scan), cũng được định nghĩa trong `<numeric>`.

### Mảng cộng dồn hai chiều / nhiều chiều

Mở rộng mảng cộng dồn một chiều sang trường hợp nhiều chiều ta được mảng cộng dồn nhiều chiều. Có hai phương pháp phổ biến để tính mảng cộng dồn nhiều chiều.

#### Dựa trên Nguyên lý bao hàm - loại trừ

Phương pháp này thường được dùng cho trường hợp mảng cộng dồn hai chiều. Cho mảng hai chiều $A$ kích thước $m\times n$, yêu cầu tìm mảng cộng dồn $S$ của nó. Khi đó, $S$ cũng là một mảng hai chiều kích thước $m\times n$, và

$$
S_{i,j} = \sum_{i'\le i}\sum_{j'\le j}A_{i',j'}.
$$

Tương tự trường hợp một chiều, $S_{i,j}$ có thể được tính dựa trên $S_{i-1,j}$ hoặc $S_{i,j-1}$ để tránh tính lặp lại tổng của các phần tử phía trước. Tuy nhiên, nếu cộng trực tiếp $S_{i-1,j}$ và $S_{i,j-1}$ rồi cộng thêm $A_{i,j}$, phần giao nhau là $S_{i-1,j-1}$ sẽ bị tính trùng hai lần, do đó ta cần trừ đi phần này. Đây chính là [Nguyên lý bao hàm - loại trừ](../math/combinatorics/inclusion-exclusion-principle.md). Từ đó thu được công thức truy hồi sau:

$$
S_{i,j} = A_{i,j} + S_{i-1,j} + S_{i,j-1} - S_{i-1,j-1}. 
$$

Khi cài đặt, chỉ cần duyệt trực tiếp qua $(i,j)$ để tính tổng.

???+ note "Ví dụ"
    Xét một ví dụ cụ thể.
    
    ![Ví dụ mảng cộng dồn hai chiều](./images/prefix-sum-2d.svg)
    
    Trong đó, $S$ là mảng cộng dồn của ma trận $A$. Theo định nghĩa, $S_{3,3}$ là tổng của ma trận con nằm trong khung nét đứt ở hình bên trái. Hơn nữa, $S_{3,2}$ là tổng của ma trận con màu xanh lam, $S_{2,3}$ là tổng của ma trận con màu đỏ, và tổng phần giao nhau của chúng là $S_{2,2}$. Do đó, nếu cộng trực tiếp $S_{3,2}$ và $S_{2,3}$ thì $S_{2,2}$ sẽ bị tính lặp, nên ta có
    
    $$
    S_{3,3} = A_{3,3} + S_{2,3} + S_{3,2} - S_{2,2} = 5 + 18 + 15 - 9 = 29.
    $$

Tương tự, sau khi đã tiền xử lý mảng cộng dồn hai chiều, để truy vấn tổng của ma trận con có góc trên bên trái là $(i_1,j_1)$ và góc dưới bên phải là $(i_2,j_2)$, ta có thể tính

$$
S_{i_2,j_2} - S_{i_1-1,j_2} - S_{i_2,j_1-1} + S_{i_1-1,j_1-1}.
$$

Thao tác này hoàn thành trong thời gian $O(1)$.

Trong trường hợp hai chiều, độ phức tạp thời gian của thuật toán trên có thể coi đơn giản là $O(mn)$, tức là tuyến tính theo kích thước của mảng đã cho. Tuy nhiên, khi số chiều $k$ tăng lên, vì số lượng số hạng trong nguyên lý bao hàm - loại trừ tăng theo cấp số nhân, độ phức tạp thời gian sẽ trở thành $O(2^kN)$, trong đó $k$ là số chiều của mảng và $N$ là kích thước của mảng đã cho. Do đó, thuật toán này không còn phù hợp khi $k$ lớn.

???+ example "[Luogu P1387 Hình vuông lớn nhất](https://www.luogu.com.cn/problem/P1387)"
    Trong một ma trận kích thước $n\times m$ chỉ chứa $0$ và $1$, hãy tìm hình vuông lớn nhất không chứa số $0$ và in ra độ dài cạnh của nó.

??? note "Mã nguồn tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/basic/code/prefix-sum/prefix-sum_2.cpp:full-text"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/basic/code/prefix-sum/prefix-sum_2.py:full-text"
        ```

#### Mảng cộng dồn theo từng chiều

Trong trường hợp tổng quát, cho mảng $k$ chiều $A$ có kích thước $N$, cũng cần tìm mảng cộng dồn $S$ của nó. Ở đây,

$$
S_{i_1,\cdots,i_k} = \sum_{i'_1\le i_1}\cdots\sum_{i'_k\le i_k} A_{i'_1,\cdots,i'_k}.
$$

Từ biểu thức trên có thể thấy, mảng cộng dồn $k$ chiều chính là $k$ lần lấy tổng. Vì vậy, một thuật toán hiển nhiên là mỗi lần chỉ xét một chiều, cố định tất cả các chiều còn lại, rồi tính một số mảng cộng dồn một chiều; sau khi lấy tổng lần lượt trên cả $k$ chiều như vậy, kết quả thu được chính là mảng cộng dồn $k$ chiều.

??? example "Cài đặt tham khảo mảng cộng dồn ba chiều"
    ```cpp
    --8<-- "docs/basic/code/prefix-sum/prefix-sum_4.cpp:core"
    ```

Vì khi xử lý mỗi chiều chỉ duyệt qua toàn bộ mảng đúng một lần, độ phức tạp của thuật toán này là $O(kN)$, thường có thể chấp nhận được.

#### Trường hợp đặc biệt: Quy hoạch động tổng tập con (SOS DP)

Trường hợp số chiều lớn thường xuất hiện trong một lớp bài toán gọi là **tổng tập con** (sum over subsets, SOS). Đây là một trường hợp đặc biệt của mảng cộng dồn nhiều chiều.

Bài toán được phát biểu như sau. Xét hàm $f$ định nghĩa trên tất cả các tập con của một tập hợp có kích thước $n$, yêu cầu tìm hàm tổng tập con $g$ thỏa mãn

$$
g(S) = \sum_{T\subseteq S}f(T).
$$

Tức là $g(S)$ bằng tổng các giá trị hàm $f(T)$ trên mọi tập con $T\subseteq S$ của $S$.

Trước hết, bài toán tổng tập con có thể viết dưới dạng mảng cộng dồn nhiều chiều. Chú ý rằng bất kỳ tập con $S$ nào đều có thể biểu diễn bằng tư tưởng nén trạng thái thành một xâu 0-1 $s$ có độ dài $n$, và tập con $T$ tương ứng với xâu $t$. Coi mỗi vị trí trong xâu là một chiều của chỉ số mảng, khi đó $f$ thực chất là một mảng $n$ chiều, với chỉ số ở mỗi chiều đều nằm trong $\{0,1\}$. Đồng thời, quan hệ bao hàm giữa các tập con tương đương với quan hệ thứ tự của các chỉ số, tức là

$$
T\subseteq S \iff \forall i(t_i \le s_i). 
$$

Do đó, tính tổng trên các tập con chính là tính mảng cộng dồn của mảng $n$ chiều này.

Lúc này, ta có thể áp dụng trực tiếp phương pháp mảng cộng dồn theo từng chiều đã trình bày ở trên để tính tổng tập con. Độ phức tạp thời gian là $O(n2^n)$.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/basic/code/prefix-sum/prefix-sum_5.cpp:core"
    ```

Phép toán ngược của tổng tập con cần được thực hiện thông qua [Nguyên lý bao hàm - loại trừ](../math/combinatorics/inclusion-exclusion-principle.md). Bài toán tổng tập con cũng là một bước thiết yếu của Biến đổi Möbius nhanh (Fast Möbius Transform).

### Mảng cộng dồn trên cây

Mảng cộng dồn một chiều cũng có thể mở rộng sang trường hợp cây có gốc (với gốc là $1$). Bằng cách tiền xử lý mảng cộng dồn, ta có thể tính nhanh tổng trọng số trên một đường đi trên cây.

#### Trường hợp trọng số trên đỉnh

Trước tiên xét trường hợp trọng số được lưu tại các đỉnh. Giả sử đỉnh $x$ có trọng số $a_x$. Ta có thể dùng công thức truy hồi

$$
S_1 = a_1,~ S_{x} = S_{\operatorname{fa}(x)} + a_x
$$

để tính tổng trọng số các đỉnh trên đường đi từ đỉnh gốc đến đỉnh $x$, trong đó $\operatorname{fa}(x)$ là đỉnh cha của $x$. Sau khi tiền xử lý xong mảng cộng dồn, ta có thể tính tổng trọng số các đỉnh trên đường đi nối đỉnh $x$ và $y$ bằng công thức

$$
S_x + S_y - S_{\operatorname{lca}(x, y)} - S_{\operatorname{fa}(\operatorname{lca}(x, y))}
$$

Trong đó, $\operatorname{lca}(x, y)$ là [Tổ tiên chung gần nhất (LCA)](../graph/lca.md) của hai đỉnh $x$ và $y$.

#### Trường hợp trọng số trên cạnh

Trường hợp trọng số được lưu trên cạnh gần như có thể đưa về trường hợp trọng số trên đỉnh. Với mọi đỉnh không phải gốc $x\neq 1$, ký hiệu $\operatorname{edge}(x)$ là cạnh nối giữa đỉnh $x$ và đỉnh cha $\operatorname{fa}(x)$ của nó. Khi đó, ta có thể coi trọng số cạnh được lưu ở đỉnh xa gốc hơn, tức là tại đỉnh $x$ lưu trọng số của cạnh $\operatorname{edge}(x)$, còn trọng số lưu tại đỉnh gốc là $0$. Lúc này, thông qua công thức truy hồi đã nêu ở mục trước, ta cũng có thể tiền xử lý được $S_x$ là tổng trọng số tất cả các cạnh đi qua trên đường từ đỉnh gốc đến đỉnh $x$.

Khi đó, tổng trọng số các cạnh trên đường đi nối đỉnh $x$ và $y$ có thể truy vấn bằng

$$
S_x + S_y - 2S_{\operatorname{lca}(x, y)}
$$

Lưu ý khác với trường hợp trọng số trên đỉnh, tổng trọng số cần tìm không bao gồm giá trị lưu tại $\operatorname{lca}(x, y)$, vì cạnh mà nó lưu trọng số không nằm trên đường đi đang xét.

#### Tổng cây con

Khác với trường hợp mảng, vì hai đầu của cây không đối xứng nên kết quả tính «mảng cộng dồn» từ dưới lên trên (từ lá lên gốc) và từ trên xuống dưới (từ gốc xuống lá) không giống nhau. Thông thường, «mảng cộng dồn trên cây» chỉ mảng cộng dồn được tính từ trên xuống dưới. Để thuận tiện trình bày, bài viết này gọi «mảng cộng dồn» tính từ dưới lên trên là **tổng cây con**.

Tổng trọng số đỉnh của cây con gốc $x$, tức tổng cây con tương ứng, là

$$
T_x = \sum_{y\in\operatorname{desc}(x)} a_y.
$$

Trong đó, $\operatorname{desc}(x)$ là tập hợp tất cả các đỉnh hậu duệ của $x$ (bao gồm cả chính nó).

Khác với mảng cộng dồn trên cây, tổng cây con không dùng để tính tổng trọng số đường đi trong $O(1)$, nhưng nó có thể dùng để hiểu phần mảng hiệu trên cây bên dưới.

## Mảng hiệu (Difference Array)

Mảng hiệu là một chiến lược đối xứng với mảng cộng dồn, là phép toán ngược của mảng cộng dồn. So với việc cho một dãy và tìm mảng hiệu của nó, tình huống phổ biến hơn trong lập trình thi đấu là duy trì thông tin của mảng hiệu để thực hiện nhiều lần cập nhật trên đoạn. Sau khi kết thúc các thao tác cập nhật trên đoạn, ta có thể dùng mảng cộng dồn để khôi phục thông tin của dãy ban đầu và thực hiện truy vấn trên dãy ban đầu. Lưu ý rằng các thao tác cập nhật nhất định phải đứng trước các thao tác truy vấn.

Nếu cần hỗ trợ xen kẽ nhiều thao tác cập nhật và truy vấn, ta cần sử dụng [Cây chỉ số nhị phân (Fenwick Tree / BIT)](../ds/fenwick.md), tuy nhiên tư tưởng của chúng là tương đồng.

### Mảng hiệu một chiều

Đối với dãy $\{a_i\}$, dãy hiệu $\{D_i\}$ của nó được định nghĩa là

$$
D_i = a_i - a_{i-1},~ a_0 = 0.
$$

Trong thư viện chuẩn C++ có cài đặt sẵn hàm tính hiệu [`std::adjacent_difference`](https://zh.cppreference.com/w/cpp/algorithm/adjacent_difference), được định nghĩa trong tệp tiêu đề `<numeric>`.

Mối quan hệ giữa mảng cộng dồn và mảng hiệu như sau:

???+ note "Tính chất"
    Giả sử $\{D_i\}$ là dãy hiệu của $\{a_i\}$, khi đó ta có
    
    -   Dãy $\{a_i\}$ là mảng cộng dồn của dãy $\{D_i\}$, tức là
    
        $$
        a_i = \sum_{j=1}^i D_j.
        $$
    -   Mảng cộng dồn của dãy $\{a_i\}$ là
    
        $$
        S_i = \sum_{j=1}^i\sum_{k=1}^jD_k = \sum_{j=1}^i(i-j+1)D_j. 
        $$

Thông tin mảng hiệu thường được dùng để duy trì nhiều thao tác cộng một số vào một đoạn của dãy, sau đó truy vấn giá trị tại một vị trí nào đó của dãy một hoặc nhiều lần.

Giả sử cần cộng thêm một giá trị $v$ vào mỗi phần tử trong đoạn $[l,r]$ của dãy $\{a_i\}$. Ta có thể thực hiện thao tác sau trên dãy hiệu $\{D_i\}$ của nó:

$$
D_{l} \gets D_{l} + v,~ D_{r+1}\gets D_{r+1} - v.
$$

Sau khi tất cả các thao tác sửa đổi kết thúc, ta có thể dùng thao tác mảng cộng dồn để khôi phục giá trị $\{a_i\}$ sau khi cập nhật. Mỗi lần sửa đổi tốn $O(1)$. Khi truy vấn, cần thực hiện một lần mảng cộng dồn mất $O(n)$, sau đó mỗi lần truy vấn đều chỉ tốn $O(1)$.

???+ example "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/basic/code/prefix-sum/prefix-sum_6.cpp:core"
    ```

### Mảng hiệu hai chiều / nhiều chiều

Mảng hiệu cũng có thể mở rộng sang trường hợp nhiều chiều. Coi mảng hiệu nhiều chiều là phép toán ngược của mảng cộng dồn nhiều chiều, khi đó thao tác tìm mảng hiệu nhiều chiều tương đương với việc tìm lại mảng gốc từ mảng cộng dồn nhiều chiều. Theo thảo luận ở trên, ta có thể sử dụng Nguyên lý bao hàm - loại trừ. Ví dụ, định nghĩa của mảng hiệu hai chiều là

$$
D_{i,j} = a_{i,j} - a_{i-1,j} - a_{i,j-1} + a_{i-1,j-1}.
$$

Tuy nhiên, nếu cần tính toàn bộ mảng hiệu, cách làm đơn giản và hiệu quả hơn là tính hiệu theo từng chiều, tức là duyệt qua mọi chiều và tính mảng hiệu dọc theo từng chiều một.

Thông tin mảng hiệu hai chiều thường được dùng để duy trì nhiều lần phép cộng trên hình chữ nhật của mảng hai chiều. Ví dụ, để cộng thêm $v$ vào mọi số trong ma trận con có góc trên bên trái là $(x_1,y_1)$ và góc dưới bên phải là $(x_2,y_2)$, ta có thể thực hiện thao tác sau trên mảng hiệu $\{D_{i,j}\}$:

$$
\begin{aligned}
D_{x_1,y_1} &\gets D_{x_1,y_1} + v, \\
D_{x_1,y_2+1} &\gets D_{x_1,y_2+1} - v,\\
D_{x_2+1,y_1} &\gets D_{x_2+1,y_1} - v,\\
D_{x_2+1,y_2+1} &\gets D_{x_2+1,y_2+1} + v.
\end{aligned}
$$

Sau khi kết thúc tất cả các thao tác sửa đổi, chỉ cần thực hiện một lần mảng cộng dồn hai chiều là có thể truy vấn nhanh giá trị của mảng sau khi cập nhật.

??? example "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/basic/code/prefix-sum/prefix-sum_7.cpp:core"
    ```

Tất nhiên, tư tưởng tương tự cũng đúng với số chiều $k>2$, nhưng độ phức tạp thời gian của mỗi thao tác cập nhật là $O(2^k)$, nên khi $k$ tăng lên sẽ không còn thực tế nữa.

### Mảng hiệu trên cây

Mảng hiệu có thể mở rộng sang trường hợp cây có gốc, dùng để thực hiện thao tác cộng trên đoạn dọc theo một đường đi trên cây. Tùy vào việc thông tin cần duy trì được lưu trên đỉnh hay trên cạnh, mảng hiệu trên cây được chia thành **mảng hiệu trên đỉnh** và **mảng hiệu trên cạnh**, có đôi chút khác biệt khi cài đặt. Ngoài ra, so với thao tác mảng cộng dồn trên cây, cách thường dùng hơn là tính tổng cây con sau tất cả các thao tác cập nhật rồi mới truy vấn. Mục này sẽ trình bày trường hợp đó.

#### Mảng hiệu trên đỉnh

Nếu cần cộng thêm $v$ vào trọng số của tất cả các đỉnh trên đường đi giữa hai đỉnh $x$ và $y$, ta có thể thực hiện thao tác sau trên dãy hiệu $\{D_x\}$:

$$
\begin{aligned}
D_x &\gets D_x + v, \\
D_{\operatorname{lca}(x, y)} &\gets D_{\operatorname{lca}(x, y)} - v,\\
D_y &\gets D_y + v, \\
D_{\operatorname{fa}(\operatorname{lca}(x, y))} &\gets D_{\operatorname{fa}(\operatorname{lca}(x, y))} - v.
\end{aligned}
$$

Sau khi hoàn tất mọi thao tác cập nhật, chỉ cần tính tổng cây con một lần là có thể thu được trọng số đỉnh sau khi cập nhật.

???+ example "Ví dụ"
    Khi thực hiện thao tác cộng đoạn trên trọng số đỉnh dọc theo đường đi giữa hai đỉnh $S$ và $T$, hai biểu thức đầu trong công thức trên tương ứng với mảng hiệu một chiều trên đường đi trong khung màu xanh lam, còn hai biểu thức sau tương ứng với mảng hiệu một chiều trên đường đi trong khung màu đỏ:
    
    ![](./images/prefix-sum1.svg)
    
    Lấy tổng từ dưới lên trên tương đương với việc tính mảng cộng dồn từ dưới lên trên cho hai đoạn này. Từ đó, đối chiếu với thao tác mảng hiệu một chiều ở trên, ta có thể thấy ngay tính đúng đắn của thao tác mảng hiệu trên đỉnh.

#### Mảng hiệu trên cạnh

Nếu cần cộng thêm $v$ vào trọng số của tất cả các cạnh trên đường đi giữa hai đỉnh $x$ và $y$, ta có thể thực hiện thao tác sau trên dãy hiệu $\{D_x\}$:

$$
\begin{aligned}
D_x &\gets D_x + v, \\
D_y &\gets D_y + v, \\
D_{\operatorname{lca}(x, y)} &\gets D_{\operatorname{lca}(x, y)} - 2v.
\end{aligned}
$$

Sau khi hoàn tất mọi thao tác cập nhật, chỉ cần tính tổng cây con một lần là có thể thu được trọng số cạnh sau khi cập nhật (được lưu tại đỉnh con tương ứng của cạnh đó).

???+ example "Ví dụ"
    Như hình minh họa, thao tác mảng hiệu trên cạnh có thể dùng để giải quyết bài toán cộng đoạn trọng số cạnh trên đường đi màu đỏ.
    
    ![](./images/prefix-sum2.svg)
    
    Vì việc thực hiện mảng hiệu trực tiếp trên cạnh khá bất tiện, nên ta dồn giá trị vốn phải cộng vào cạnh màu đỏ xuống đỉnh kề ở phía dưới, khi đó thao tác sẽ trở nên thuận tiện. Đối chiếu với công thức của mảng hiệu trên đỉnh, ta có thể hiểu được công thức của mảng hiệu trên cạnh.

### Bài tập ví dụ

???+ example "[「USACO15DEC」Max Flow](https://usaco.org/index.php?page=viewproblem2&cpid=576)"
    Nông dân John (FJ) lắp đặt $N-1$ đường ống nối giữa $N(2 \le N \le 50\,000)$ ngăn chuồng bò được đánh số từ $1$ đến $N$. Tất cả các ngăn đều được kết nối thông với nhau bởi các đường ống.
    
    FJ có $K(1 \le K \le 100\,000)$ tuyến vận chuyển sữa, tuyến thứ $i$ vận chuyển từ ngăn $s_i$ đến ngăn $t_i$. Một tuyến vận chuyển sẽ tạo ra một đơn vị áp lực lên hai ngăn ở hai đầu mút cũng như tất cả các ngăn nằm trên đường đi giữa chúng. Hãy tính áp lực lớn nhất mà một ngăn phải chịu là bao nhiêu.

??? note "Ý tưởng giải"
    Cần thống kê xem mỗi đỉnh được đi qua bao nhiêu lần, vậy chỉ cần dùng mảng hiệu trên cây để cộng thêm $1$ vào các đỉnh trên đường đi của mỗi tuyến, từ đó nhanh chóng thu được số lần đi qua của mỗi đỉnh. Ở đây sử dụng phương pháp nâng nhị phân (Binary Lifting) để tính LCA, cuối cùng dùng DFS duyệt toàn bộ cây và cộng dồn mảng hiệu khi quay lui để tìm ra đáp án.

??? note "Mã nguồn tham khảo"
    ```cpp
    --8<-- "docs/basic/code/prefix-sum/prefix-sum_3.cpp"
    ```

## Bài tập luyện tập

Mảng cộng dồn:

-   [Luogu B3612【Đào sâu 1. Ví dụ 1】Tính tổng đoạn](https://www.luogu.com.cn/problem/B3612)
-   [Luogu U69096 Phép ngược của mảng cộng dồn](https://www.luogu.com.cn/problem/U69096)
-   [AtCoder joi2007ho\_a Tổng lớn nhất](https://atcoder.jp/contests/joi2007ho/tasks/joi2007ho_a)
-   [「USACO16JAN」Subsequences Summing to Sevens](https://usaco.org/index.php?page=viewproblem2&cpid=595)
-   [「USACO05JAN」Moo Volume S](https://www.luogu.com.cn/problem/P6067)

Mảng cộng dồn hai chiều / nhiều chiều:

-   [HDU 6514 Monitor](https://acm.hdu.edu.cn/showproblem.php?pid=6514)
-   [Luogu P1387 Hình vuông lớn nhất](https://www.luogu.com.cn/problem/P1387)
-   [「HNOI2003」Bom laser](https://www.luogu.com.cn/problem/P2280)
-   [CF 165E Compatible Numbers](https://codeforces.com/contest/165/problem/E)
-   [CF 383E Vowels](https://codeforces.com/problemset/problem/383/E)
-   [ARC 100C Or Plus Max](https://atcoder.jp/contests/arc100/tasks/arc100_c)

Mảng cộng dồn trên cây:

-   [LOJ 10134.Dis](https://loj.ac/problem/10134)
-   [LOJ 2491. Tính tổng](https://loj.ac/problem/2491)

Mảng hiệu:

-   [Cây chỉ số nhị phân 3: Cập nhật đoạn, truy vấn đoạn](https://loj.ac/problem/132)
-   [「Poetize6」IncDec Sequence](https://www.luogu.com.cn/problem/P4552)
-   [Luogu P4231 Tam bộ tất sát](https://www.luogu.com.cn/problem/P4231)

Mảng hiệu hai chiều / nhiều chiều:

-   [Luogu P3397 Thảm](https://www.luogu.com.cn/problem/P3397)
-   [Luogu P8228「Wdoi-5」Lò phản ứng hạt nhân mô-đun](https://www.luogu.com.cn/problem/P8228)

Mảng hiệu trên cây:

-   [「USACO15DEC」Max Flow](https://usaco.org/index.php?page=viewproblem2&cpid=576)
-   [JLOI2014 Ngôi nhà mới của sóc](https://loj.ac/problem/2236)
-   [NOIP2015 Kế hoạch vận chuyển](http://uoj.ac/problem/150)
-   [NOIP2016 Ngày nào cũng thích chạy bộ](http://uoj.ac/problem/261)
