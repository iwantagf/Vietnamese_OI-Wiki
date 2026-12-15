**DP đếm** (Quy hoạch động đếm) là một phương pháp tìm kiếm có nhớ tương tự như DP (có sự khác biệt nhất định so với DP theo nghĩa hẹp, tức các bài toán tối ưu hóa), được dùng để giải quyết các bài toán đếm (cũng như tính tổng).

## Cơ bản

### Tư tưởng cơ bản

Bài toán đếm thường yêu cầu tìm kích thước của một tập hợp $S$. Trong lập trình thi đấu (OI), kích thước của $S$ đôi khi có thể đạt đến mức $\Theta(n^n)$ hoặc thậm chí $\Theta(2^{n!})$ (tất nhiên, kết quả thường được lấy modulo cho một số cố định), trong đó $n$ là quy mô bài toán, nên ta không thể liệt kê từng phần tử của $S$.

Nếu ta có thể chia $S$ thành một số tập con rời nhau, thì số lượng phần tử của $S$ sẽ bằng tổng số lượng phần tử của các phần này. Nếu việc đếm trên các tập con này tình cờ tương tự với bài toán ban đầu, ta có thể giải quyết bằng phương pháp tương tự như Quy hoạch động (DP).

### Bài tập ví dụ

???+ note "Bài tập ví dụ"
    Cho một số nguyên dương $n$, hỏi có bao nhiêu cách phân tích $n$ thành tổng của $k$ số nguyên dương, trong đó việc đổi vị trí được coi là các cách phân tích khác nhau.

Gọi tập hợp $S_{n,k}$ là tập hợp các bộ số nguyên dương có dạng $(a_1, \dots, a_k)$ sao cho $a_1 + \dots + a_k = n$. Nếu cố định $a_k$, ta có suy luận sau: vì $a_1 + a_2 + \dots + a_{k-1} + a_k = n$, nên $a_1 + a_2 + \dots + a_{k-1} = n - a_k$. Theo định nghĩa của $S_{n,k}$, ta có $(a_1, a_2, \dots, a_{k-1}) \in S_{n - a_k, k - 1}$.

Do $a_1, a_2, \dots, a_k$ là các số nguyên dương, miền giá trị của $a_k$ là $[1, n - k + 1] \cap \mathbb Z$. Do đó, ta có thể chia $S_{n,k}$ theo $a_k$ thành $n - k + 1$ tập con, trong đó khi $a_k = i$, tập con tương ứng là:

$$
\{(L, i) \mid L \in S_{n-i,k-1}\}.
$$

Số phần tử của tập con này hiển nhiên bằng $|S_{n-i,k-1}|$. Vì các giá trị $i$ khác nhau nên các tập con này đôi một rời nhau. Do đó:

$$
|S_{n,k}| = \sum_{i=1}^{n-k+1} |S_{n-i,k-1}|.
$$

Như vậy, ta có thể dùng phương pháp tương tự DP để xử lý: đặt $f_{n,k}$ là $|S_{n,k}|$, ta có phương trình chuyển trạng thái:

$$
f_{n,k} = \sum_{i=1}^{n-k+1} f_{n-i,k-1}.
$$

Từ đây ta có thể dùng phương pháp DP để giải bài toán.

### Điểm giống và khác với DP tối ưu hóa

Có thể thấy, cả DP đếm và DP tối ưu hóa đều là tìm một giá trị (kích thước tập hợp, giá trị tối ưu) trong một phạm vi $\Omega$; giá trị này thu được bằng cách xử lý từng phần tử trong $\Omega$, sau đó tổng hợp các giá trị đã xử lý lại.

Ví dụ, trong bài toán Knapsack 0-1, mỗi phương án $S$ trong $\Omega$ là một tập hợp đồ vật hợp lệ. Xử lý $S$ sẽ thu được $w(S)$, tức tổng giá trị các đồ vật trong $S$. Lấy giá trị lớn nhất trong tất cả các giá trị đã xử lý sẽ được đáp án.

Đối với bài toán đếm, các phần tử trong $\Omega$ chính là các phần tử của tập hợp $S$ cần đếm số lượng. Phép xử lý ở đây là biến mọi phần tử trong $S$ thành $1$, rồi cộng các số $1$ này lại; vì mỗi phần tử trong $S$ tương ứng với một số $1$, nên giá trị thu được chính là số lượng phần tử của $S$.

Khi phép tổng hợp là lấy giá trị lớn nhất / nhỏ nhất (max/min), ta có thể chia $\Omega$ thành các phần tùy ý, miễn là hợp của các phần này bằng $\Omega$, không cần điều kiện rời nhau. Nhưng với bài toán đếm, vì phép cộng không thỏa mãn tính chất này, nên ta cần chia $\Omega$ thành các phần sao cho chúng đôi một rời nhau; đây chính là điểm khác biệt so với DP tối ưu hóa.

## Bài tập ví dụ

???+ note "Bài tập ví dụ"
    Cho một số nguyên dương $n$, hỏi có bao nhiêu cách phân tích $n$ thành tổng của số lượng tùy ý các số nguyên dương, trong đó việc đổi vị trí được coi là **cùng một** cách phân tích.

### Cách giải 1

Các phần tử của tập hợp cần đếm là các đa tập hợp (multiset) số nguyên dương có tổng bằng $n$. Tuy nhiên, làm trực tiếp như vậy hiển nhiên rất khó suy ra công thức.

Nếu một đa tập hợp $T$ chỉ chứa các số nguyên dương $\le M$ và tổng tất cả các phần tử trong $T$ bằng $n$, ta gọi $T \in S_{n, M}$. Xét số lần xuất hiện của $M$. Số lần này có thể là $k \in \left[0, \left\lfloor \dfrac nM \right\rfloor\right] \cap \mathbb Z$. Khi đó bài toán có thể chuyển về $S_{n - kM, M - 1}$. Chỉ cần tính tổng lại là được. Độ phức tạp là $\Theta(n^2 \log n)$ (thừa số $\log$ xuất phát từ chuỗi điều hòa do miền giá trị của $k$).

Tuy nhiên cách này vẫn chưa đủ tối ưu. Xét ví dụ dưới đây:

$$
\begin{aligned}
f_{8, 3} &= {\color{red}f_{8, 2} + f_{5, 2} + f_{2, 2}} \\
f_{9, 3} &= {\color{blue}f_{9, 2} + f_{6, 2} + f_{3, 2} + f_{0, 2}} \\
f_{10, 3} &= {\color{green}f_{10, 2} + f_{7, 2} + f_{4, 2} + f_{1, 2}}\\
f_{11, 3} &= f_{11, 2} + {\color{red}f_{8, 2} + f_{5, 2} + f_{2, 2}}\\
f_{12, 3} &= f_{12, 2} + {\color{blue}f_{9, 2} + f_{6, 2} + f_{3, 2} + f_{0, 2}}\\
f_{13, 3} &= f_{13, 2} + {\color{green}f_{10, 2} + f_{7, 2} + f_{4, 2} + f_{1, 2}}\\
\end{aligned}
$$

Thế tương đương ta thu được $f_{11, 3} = f_{11, 2} + f_{8, 3}$, $f_{12, 3} = f_{12, 2} + f_{9, 3}$, $f_{13, 3} = f_{13, 2} + f_{10, 3}$. Tương tự, ta có thể rút ra phương trình chuyển trạng thái tổng quát:

$$
f_{n, M} = f_{n, M - 1} + \begin{cases} f_{n - M, M} & n \ge M, \\ 0 & \text{otherwise}. \end{cases}
$$

Lúc này, độ phức tạp thời gian là $\Theta(n^2)$.

### Cách giải 2

Nhận thấy một đa tập hợp $T$ gồm các số nguyên dương bất kỳ chắc chắn có thể thu được thông qua hai thao tác: "tăng mỗi phần tử trong $T$ lên $1$" và "thêm một phần tử có giá trị $1$ vào $T$", hơn nữa các dãy thao tác khác nhau sẽ cho ra kết quả khác nhau.

Như vậy, việc chuyển trạng thái trên $T$ có thể chuyển thành chuyển trạng thái trên dãy thao tác. Xét thao tác cuối cùng trong dãy thao tác phân tích $n$ thành $m$ số (tất cả các dãy thao tác như vậy ký hiệu là $B_{n,m}$): nếu là thao tác $1$, số lượng phần tử không tăng, nhưng $\sum T$ tăng thêm $m$. Để cuối cùng $\sum T = n$, tổng của $T$ ban đầu (ký hiệu là $T'$) cần bằng $n-m$. Vì vậy $B_{n,m} \to B_{n-m,m}$; nếu là thao tác $2$, số lượng phần tử tăng thêm một, $\sum T$ tăng thêm $1$. Vì vậy $B_{n,m} \to B_{n-1,m-1}$.

Độ phức tạp thời gian của cách làm này vẫn là $\Theta(n^2)$.

### Cách giải 3

Xét việc chia $T$ thành phần $T_1$ gồm các phần tử lớn hơn $\sqrt n$ và phần $T_2$ gồm các phần tử nhỏ hơn hoặc bằng $\sqrt n$. $T_2$ có thể tính bằng Cách giải 1, còn số lượng của $T_1$ có thể tính bằng cách sửa đổi nhẹ Cách giải 2: đổi hai thao tác thành "tăng mỗi phần tử trong $T_1$ lên $1$" và "thêm một phần tử có giá trị $\lfloor \sqrt n \rfloor + 1$ vào $T_1$". Dễ dàng viết ra phương trình chuyển trạng thái.

Tách $n$ thành hai phần $A$ và $B$. Duyệt một trong hai phần để suy ra phần còn lại. Tính số lượng $T_1$ thỏa mãn $\sum T_1 = A$ và số lượng $T_2$ thỏa mãn $\sum T_2 = B$, nhân lại với nhau, rồi lấy tổng theo mọi $A$ sẽ ra kết quả cuối cùng.

Do $M \le \sqrt n$, độ phức tạp thời gian khi dùng Cách giải 1 để tính $T_2$ là $\Theta(n^{3/2})$. Tương tự, trong quá trình tính số lượng $T_1$, do $|T_1| \le \dfrac{\sum T_1}{\sqrt n} \le \dfrac{n}{\sqrt n} = \sqrt n$, nên độ phức tạp thời gian khi dùng Cách giải 2 để tính $T_1$ cũng là $\Theta(n^{3/2})$. Do đó, tổng độ phức tạp thời gian là $\Theta(n^{3/2})$.
