## Định nghĩa

Biểu diễn nhỏ nhất (Minimal String) là phương pháp dùng để giải quyết bài toán tìm biểu diễn nhỏ nhất của string.

## Biểu diễn nhỏ nhất của string { #biểu-diễn-nhỏ-nhất-của-xâu }

### Đẳng cấu vòng

Khi trong string $S$ có thể chọn một vị trí $i$ thỏa mãn

$$
S[i\cdots n]+S[1\cdots i-1]=T
$$

thì $S$ và $T$ được gọi là đẳng cấu vòng.

### Biểu diễn nhỏ nhất

Biểu diễn nhỏ nhất của string $S$ là string có thứ tự từ điển nhỏ nhất trong tất cả các string đẳng cấu vòng với $S$.

## Thuật toán vét cạn đơn giản

Mỗi lần ta so sánh hai string đẳng cấu vòng bắt đầu tại $i$ và $j$, ghi nhận vị trí đang so sánh hiện tại là $k$. Mỗi khi gặp ký tự khác nhau, ta bỏ qua vị trí lớn hơn; vị trí còn lại cuối cùng chính là đáp án tối ưu.

### Cài đặt

=== "C++"
    ```cpp
    int k = 0, i = 0, j = 1;
    while (k < n && i < n && j < n) {
      if (sec[(i + k) % n] == sec[(j + k) % n]) {
        ++k;
      } else {
        if (sec[(i + k) % n] > sec[(j + k) % n])
          ++i;
        else
          ++j;
        k = 0;
        if (i == j) i++;
      }
    }
    i = min(i, j);
    ```

=== "Python"
    ```python
    k, i, j = 0, 0, 1
    while k < n and i < n and j < n:
        if sec[(i + k) % n] == sec[(j + k) % n]:
            k += 1
        else:
            if sec[(i + k) % n] > sec[(j + k) % n]:
                i += 1
            else:
                j += 1
            k = 0
            if i == j:
                i += 1
    i = min(i, j)
    ```

### Giải thích

Cách cài đặt này hoạt động tốt với dữ liệu ngẫu nhiên, nhưng có thể tạo dữ liệu đặc biệt để đánh sập (làm chậm) nó.

Ví dụ: đối với string $\texttt{aaa}\cdots\texttt{aab}$, độ phức tạp của thuật toán này suy biến thành $O(n^2)$.

Ta nhận thấy rằng khi trong string xuất hiện nhiều substring lặp lại liên tiếp, hiệu năng của thuật toán này giảm xuống; ta sẽ xem xét tối ưu hóa quá trình này.

## Biểu diễn nhỏ nhất

### Cốt lõi thuật toán

Xét một cặp string $A, B$ có vị trí bắt đầu trong string gốc $S$ lần lượt là $i, j$, và $k$ ký tự đầu tiên của chúng đều giống nhau, tức là

$$
S[i \cdots i+k-1]=S[j \cdots j+k-1]
$$

Không mất tính tổng quát, giả sử xét trường hợp $S[i+k]>S[j+k]$, ta nhận thấy các string có chỉ số vị trí bắt đầu $l$ thỏa mãn $i\le l\le i+k$ đều không thể trở thành đáp án. Bởi vì với mọi string $S_{i+p}$ (biểu thị string bắt đầu tại vị trí $i+p$, với $p \in [0, k]$), luôn tồn tại string $S_{j+p}$ tối ưu hơn nó.

Do đó khi so sánh, ta có thể bỏ qua các chỉ số $l\in [i,i+k]$, và so sánh trực tiếp $S_{i+k+1}$.

Như vậy, ta đã hoàn thành việc tối ưu hóa cho thuật toán vét cạn ở trên.

### Độ phức tạp thời gian

$O(n)$

### Quy trình

1.  Khởi tạo con trỏ $i$ bằng $0$, $j$ bằng $1$; khởi tạo độ dài khớp $k$ bằng $0$.
2.  So sánh giá trị ở vị trí thứ $k$, tùy theo kết quả so sánh mà nhảy con trỏ tương ứng. Nếu sau khi nhảy hai con trỏ trùng nhau, thì chọn tùy ý một con trỏ tăng thêm 1 để đảm bảo hai string đang so sánh là khác nhau.
3.  Lặp lại quá trình trên cho đến khi kết thúc so sánh.
4.  Đáp án là giá trị nhỏ hơn giữa $i$ và $j$.

### Cài đặt

=== "C++"
    ```cpp
    int k = 0, i = 0, j = 1;
    while (k < n && i < n && j < n) {
      if (sec[(i + k) % n] == sec[(j + k) % n]) {
        k++;
      } else {
        sec[(i + k) % n] > sec[(j + k) % n] ? i = i + k + 1 : j = j + k + 1;
        if (i == j) i++;
        k = 0;
      }
    }
    i = min(i, j);
    ```

=== "Python"
    ```python
    k, i, j = 0, 0, 1
    while k < n and i < n and j < n:
        if sec[(i + k) % n] == sec[(j + k) % n]:
            k += 1
        else:
            if sec[(i + k) % n] > sec[(j + k) % n]:
                i = i + k + 1
            else:
                j = j + k + 1
            if i == j:
                i += 1
            k = 0
    i = min(i, j)
    ```
