author: Marcythm, partychicken, Xeonacid, hhc0001

## Tổng quan

Khi tối ưu quy hoạch động (DP), ta không chỉ có thể bắt đầu từ quá trình chuyển trạng thái để tăng tốc độ chuyển. Đôi khi, ta cũng có thể bắt đầu từ việc định nghĩa trạng thái, tối ưu hóa độ phức tạp bằng cách thay đổi cách thiết kế trạng thái.

Các phương pháp tối ưu loại này phần lớn không mang tính tổng quát, khó có thể áp dụng rập khuôn cho nhiều bài toán. Do đó, phần dưới đây sẽ xuất phát từ các bài tập ví dụ cụ thể, hy vọng mang lại gợi ý về mặt tư duy cho bạn đọc.

## Ví dụ 1

???+ note "Đề bài"
    Cho hai string $A, B$ có độ dài lần lượt là $n, m$ và chỉ gồm các chữ cái tiếng Anh viết thường, tìm dãy con chung dài nhất (LCS) của $A$ và $B$. $(n\le 10^6,m\le 10^3)$

### Lời giải naive { #lời-giải-ngây-thơ }

Bạn nhìn phát ra ngay, đây chẳng phải bài mẫu sao?

Định nghĩa trạng thái $f_{i,j}$ là độ dài dãy con chung dài nhất của $i$ ký tự đầu tiên của $A$ và $j$ ký tự đầu tiên của $B$, khi đó ta có

$$
f_{i,j}=
\begin{cases}
\max(f_{i-1,j},f_{i,j-1}) & ,A_i \neq B_j \\
f_{i-1,j-1}+1 & ,A_i = B_j 
\end{cases}
$$

Độ phức tạp thời gian của cách làm trên là $O(nm)$, không thể vượt qua bài toán này.

### Lời giải tối ưu hơn

Nghĩ kỹ lại một chút, ta phát hiện ra một tính chất: đáp án cuối cùng sẽ không vượt quá $m$.

Nghĩ kỹ thêm chút nữa, ta phát hiện LCS thỏa mãn tính chất tham lam.

Thay đổi định nghĩa trạng thái $f_{i,j}$ thành độ dài tiền tố ngắn nhất của $A$ sao cho có dãy con chung dài nhất với $i$ ký tự đầu tiên của $B$ có độ dài là $j$ (tức là hoán đổi đáp án với chiều trạng thái thứ nhất của cách làm naive).

Ta có thể tiền xử lý vị trí xuất hiện tiếp theo của các ký tự $a,b,\cdots,z$ tại mỗi vị trí của $A$ để thực hiện chuyển trạng thái xuôi trong $O(1)$.

Độ phức tạp là $O(m^2+26n)$, có thể vượt qua bài toán này.

## Ví dụ 2

???+ note "Đề bài"
    Cho một đồ thị có hướng không trọng số gồm $n$ đỉnh, kiểm tra xem đồ thị có tồn tại chu trình Hamilton hay không. $(2\le n\le 20)$

### Lời giải naive { #lời-giải-ngây-thơ\_1 }

Nhìn vào giới hạn dữ liệu, ta nghĩ đến nén trạng thái (Bitmask DP).

Gọi $f_{s,i}$ biểu thị từ đỉnh $1$, chỉ đi qua các đỉnh trong tập đỉnh $s$ có thể đến được đỉnh $i$ hay không. Ký hiệu $g$ là ma trận kề của đồ thị ban đầu. Khi đó ta có

$$
f_{s, i} = \bigvee_{j\in s, j\neq i}f_{s \setminus \{i\}, j}\wedge g_{j, i} \left(i\in s\right)
$$

Độ phức tạp thời gian là $O(n^2 \times 2^n)$, cài đặt khéo có thể qua được, nhưng không được đẹp lắm.

### Lời giải tối ưu hơn

Trong cách thiết kế trạng thái trên, mỗi giá trị $dp$ chỉ đại diện cho một giá trị `bool`, điều này khiến ta cảm thấy hơi lãng phí.

Có thể cân nhắc với mỗi trạng thái $s$, nén $f_{s,1},f_{s,2},\dots,f_{s,n}$ thành một biến `int`, rồi nén ma trận kề tương tự, khi đó có thể chuyển trạng thái trong thời gian $O(1)$.

Độ phức tạp thời gian là $O(n^2/w\times 2^n)$, có thể vượt qua bài toán này, trong đó $w$ là số bit của `int`.

## Ví dụ 3

???+ note "Đề bài"
    Bài toán Knapsack thông thường. $n$ là số lượng đồ vật, $m$ là sức chứa của túi, $v_i, w_i$ là thể tích và giá trị của đồ vật thứ $i$, $1 \le n \le 10^3$, $1 \le m, v_i \le \color{red}{10^{18}}$, $1 \le \sum w_i \le 10^3$.

### Lời giải naive { #lời-giải-ngây-thơ\_2 }

Đây là một bài toán Knapsack mẫu.

Định nghĩa trạng thái $f_{i, j}$ là tổng giá trị lớn nhất khi đã chọn $i$ đồ vật đầu tiên và hiện tại trong túi đang chứa thể tích là $j$.

Dễ thấy $f_{i, j} = \max(f_{i - 1, j}, f_{i - 1, j - v_i} + w_i)$.

$v_i \le 10^{18}$, không thể vượt qua bài toán này.

### Lời giải tối ưu hơn

Hoán đổi đáp án và chiều thứ hai của trạng thái, đặt $f_{i, j}$ là tổng thể tích nhỏ nhất khi đã chọn $i$ đồ vật đầu tiên và các đồ vật hiện tại trong túi **có giá trị là $j$**.

Tương tự, dễ thấy $f_{i, j} = \min(f_{i - 1, j}, f_{i - 1, j - w_i} + v_i)$.

Lưu ý rằng sau khi chiều thứ hai của trạng thái thay đổi thì công thức chuyển trạng thái cũng phải thay đổi theo.

Độ phức tạp thời gian là $O(n \sum w_i)$, có thể vượt qua bài toán này.
