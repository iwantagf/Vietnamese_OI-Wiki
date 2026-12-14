???+ warning "Lưu ý"
    Số Eulerian trong bài viết này chỉ riêng Eulerian number. Lưu ý phân biệt với Euler number cũng như Euler's number (chỉ các hằng số toán học liên quan đến Euler, chẳng hạn như $\gamma$ hoặc $\mathrm{e}$).

Trong toán học tổ hợp, **số Eulerian** (Eulerian Number) là **số lượng** các hoán vị từ $1$ đến $n$ thỏa mãn điều kiện có đúng $m$ phần tử lớn hơn phần tử đứng ngay trước nó (tức là hoán vị có $m$ lần «tăng»). Định nghĩa là:

$$
A(n, m) = 
\left\langle 
\begin{matrix}
  n\\
  m
\end{matrix}
\right\rangle
$$

Ví dụ, với các số từ $1$ đến $3$, có tổng cộng $4$ hoán vị sao cho có đúng một phần tử lớn hơn phần tử đứng trước nó:

| Hoán vị | Các cặp phần tử kề nhau thỏa mãn | Số lượng |
| ------- | -------------------------------- | -------- |
| 1 2 3   | 1, 2 & 2, 3                      | 2        |
| 1 3 2   | 1, 3                             | 1        |
| 2 1 3   | 1, 3                             | 1        |
| 2 3 1   | 2, 3                             | 1        |
| 3 1 2   | 1, 2                             | 1        |
| 3 2 1   |                                  | 0        |

Do đó theo định nghĩa $A(n, m)$: nếu $n$ bằng $3$ và $m$ bằng $1$, giá trị số Eulerian là $4$, biểu thị có tổng cộng $4$ hoán vị có $1$ phần tử lớn hơn phần tử đứng trước nó.

Khi $n$ và $m$ nhỏ, ta có thể thu được trực tiếp số Eulerian:

| $A(n, m)$ | Các hoán vị thỏa mãn yêu cầu                 | Số lượng |
| --------- | -------------------------------------------- | -------- |
| $A(1, 0)$ | $(1)$                                        | 1        |
| $A(2, 0)$ | $(2, 1)$                                     | 1        |
| $A(2, 1)$ | $(1, 2)$                                     | 1        |
| $A(3, 0)$ | $(3, 2, 1)$                                  | 1        |
| $A(3, 1)$ | $(1, 3, 2), (2, 1, 3), (2, 3, 1), (3, 1, 2)$ | 4        |
| $A(3, 2)$ | $(1, 2, 3)$                                  | 1        |

## Công thức

Có thể tính số Eulerian bằng truy hồi hoặc đệ quy.

Trước hết, khi $m = 0$, chỉ có hoán vị giảm dần thỏa mãn điều kiện, tức là lúc này số Eulerian bằng $1$. Khi $n = 0$ cũng vậy: hoán vị rỗng duy nhất không có lần «tăng» nào, nên $A(0, 0) = 1$.

Tiếp theo, khi $m \ge 1$ và $m \ge n$, vì một hoán vị gồm $n$ phần tử có tối đa $n - 1$ lần «tăng», nên không có hoán vị nào thỏa mãn điều kiện, tức là lúc này số Eulerian bằng $0$.

Cuối cùng, xét việc chèn $n$ vào một hoán vị độ dài $n-1$ để thu được hoán vị độ dài $n$. Vì việc chèn $n$ làm số lần tăng tăng thêm tối đa $1$, nên $A(n, m)$ chỉ có thể được chuyển trạng thái từ $A(n-1, m-1)$ và $A(n-1, m)$.

Xét vị trí chèn $n$: khi $p_{i-1} < p_{i}$, nếu chèn $n$ vào ngay trước $p_{i}$, tức là chèn $n$ vào giữa một cặp «tăng», thì số lần tăng của hoán vị không đổi; ngoài ra, khi chèn $n$ vào đầu hoán vị, số lần tăng cũng không đổi; ngược lại, nếu chèn $n$ vào các vị trí còn lại, số lần tăng của hoán vị tăng thêm $1$.

Xét việc chuyển từ $A(n-1, m-1)$ sang $A(n, m)$: lúc này cần làm số lần tăng tăng thêm $1$, do đó không thể chèn $n$ vào giữa một cặp «tăng» hoặc vào đầu hoán vị, nên có tổng cộng $n - (m-1) - 1 = n-m$ cách.

Xét việc chuyển từ $A(n-1, m)$ sang $A(n, m)$: lúc này cần giữ nguyên số lần tăng, nên chỉ có thể chèn $n$ vào giữa một cặp «tăng» hoặc vào đầu hoán vị, có tổng cộng $m+1$ cách.

Tổng hợp lại, ta có

$$
A(n, m) = \begin{cases}
    1, & m = 0, \\
    0, & m \ge n \text{ and } m \ge 1, \\
    (n-m) \cdot A(n-1, m-1) + (m+1) \cdot A(n-1, m), & \text{otherwise}.
\end{cases}
$$

## Cài đặt

=== "C++"
    ```cpp
    int eulerianNumber(int n, int m) {
      if (m == 0) return 1;
      if (m >= n || n == 0) return 0;
      return (((n - m) * eulerianNumber(n - 1, m - 1)) +
              ((m + 1) * eulerianNumber(n - 1, m)));
    }
    ```

=== "Python"
    ```python
    def eulerianNumber(n, m):
        if m == 0:
            return 1
        if m >= n or n == 0:
            return 0
        return ((n - m) * eulerianNumber(n - 1, m - 1)) + (
            (m + 1) * eulerianNumber(n - 1, m)
        )
    ```

## Bài tập

-   [CF1349F1 Slime and Sequences (Easy Version)](https://codeforces.com/problemset/problem/1349/F1)
-   [CF1349F2 Slime and Sequences (Hard Version)](https://codeforces.com/problemset/problem/1349/F2)
-   [UOJ 593. 新年的军队](https://uoj.ac/problem/593)
-   [P7511 三到六](https://www.luogu.com.cn/problem/P7511)
