## Định nghĩa

Quy hoạch động trên khoảng là sự mở rộng của quy hoạch động tuyến tính. Khi chia bài toán thành các giai đoạn, nó phụ thuộc rất lớn vào thứ tự xuất hiện của các phần tử trong giai đoạn và việc chúng được gộp từ những phần tử nào ở giai đoạn trước.

Đặt trạng thái $f(i,j)$ biểu thị giá trị lớn nhất có thể thu được khi gộp tất cả các phần tử từ vị trí chỉ số $i$ đến $j$, khi đó $f(i,j)=\max\{f(i,k)+f(k+1,j)+cost\}$, với $cost$ là chi phí khi gộp hai nhóm phần tử này lại.

## Tính chất

DP khoảng có những đặc điểm sau:

**Gộp**: tức là kết hợp hai hoặc nhiều phần lại với nhau, tất nhiên cũng có thể làm theo chiều ngược lại;

**Đặc trưng**: có thể phân rã bài toán thành dạng gộp từng đôi một;

**Cách giải**: đặt giá trị tối ưu cho toàn bộ bài toán, duyệt điểm gộp, phân rã bài toán thành hai phần trái và phải, cuối cùng gộp giá trị tối ưu của hai phần để thu được giá trị tối ưu của bài toán ban đầu.

## Giải thích

### Bài tập ví dụ

???+ note "[「NOI1995」Gộp đá](https://loj.ac/problem/10147)"
    Tóm tắt đề bài: Trên một vòng tròn có $n$ số $a_1,a_2,\dots,a_n$, thực hiện $n-1$ thao tác gộp, mỗi thao tác gộp hai đống kề nhau thành một đống, nhận được số điểm bằng với số lượng viên đá trong đống mới. Bạn cần tối đa hóa tổng điểm của mình.

Cần xét trường hợp không nằm trên vòng tròn mà nằm trên một dãy thẳng.

Đặt $f(i,j)$ là số điểm lớn nhất khi gộp tất cả các đống đá trong đoạn $[i,j]$ lại với nhau.

Viết **phương trình chuyển trạng thái**: $f(i,j)=\max\{f(i,k)+f(k+1,j)+\sum_{t=i}^{j} a_t \}~(i\le k<j)$

Đặt $sum_i$ là mảng cộng dồn (Prefix Sum) của mảng $a$, phương trình chuyển trạng thái biến đổi thành $f(i,j)=\max\{f(i,k)+f(k+1,j)+sum_j-sum_{i-1} \}$.

### Thực hiện chuyển trạng thái như thế nào

Do khi tính giá trị của $f(i,j)$ cần biết toàn bộ giá trị của $f(i,k)$ và $f(k+1,j)$, mà số lượng phần tử chứa trong hai đoạn này đều nhỏ hơn $f(i,j)$, nên ta lấy $len=j-i+1$ làm giai đoạn của DP. Trước tiên duyệt $len$ từ nhỏ đến lớn, sau đó duyệt giá trị của $i$, dựa vào $len$ và $i$ để tính ra giá trị của $j$ theo công thức, rồi duyệt $k$, độ phức tạp thời gian là $O(n^3)$.

### Xử lý vòng tròn như thế nào

Trong đề bài, các đống đá xếp thành một vòng tròn chứ không phải một dãy thẳng, vậy phải làm sao?

**Cách 1**: Do các đống đá xếp thành vòng tròn, ta có thể duyệt vị trí cắt để biến vòng tròn này thành một dãy thẳng. Vì phải duyệt $n$ lần nên độ phức tạp thời gian cuối cùng là $O(n^4)$.

**Cách 2**: Ta kéo dài dãy này ra gấp đôi thành $2\times n$ đống, trong đó đống thứ $i$ giống hệt đống thứ $n+i$. Sau khi giải bằng quy hoạch động, lấy giá trị tối ưu trong các giá trị $f(1,n),f(2,n+1),\dots,f(n,2n-1)$ sẽ là đáp án cuối cùng. Độ phức tạp thời gian là $O(n^3)$.

## Cài đặt

=== "C++"
    ```cpp
    for (len = 2; len <= n; len++)
      for (i = 1; i <= 2 * n - len; i++) {
        int j = len + i - 1;
        for (k = i; k < j; k++)
          f[i][j] = max(f[i][j], f[i][k] + f[k + 1][j] + sum[j] - sum[i - 1]);
      }
    ```

=== "Python"
    ```python
    for len in range(2, n + 1):
        for i in range(1, 2 * n - len + 1):
            j = len + i - 1
            for k in range(i, j):
                f[i][j] = max(f[i][j], f[i][k] + f[k + 1][j] + sum[j] - sum[i - 1])
    ```

## Một số bài tập luyện tập

[NOIP 2006 Vòng cổ năng lượng](https://www.luogu.com.cn/problem/P1063)

[NOIP 2007 Trò chơi lấy số trên ma trận](https://www.luogu.com.cn/problem/P1005)

[「IOI2000」Bưu điện](https://www.luogu.com.cn/problem/P4767)
