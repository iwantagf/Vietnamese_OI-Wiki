Phân hoạch: là cách biểu diễn số tự nhiên $n$ thành tổng các số nguyên dương không tăng.

$$
n=r_1+r_2+\ldots+r_k \quad r_1 \ge r_2 \ge \ldots \ge r_k \ge 1
$$

Mỗi số nguyên dương trong tổng được gọi là một phần.

Số phân hoạch: $p_n$. Số cách phân hoạch số tự nhiên $n$.

Số phân hoạch bắt đầu từ $0$:

| n     | 0 | 1 | 2 | 3 | 4 | 5 | 6  | 7  | 8  |
| ----- | - | - | - | - | - | - | -- | -- | -- |
| $p_n$ | 1 | 1 | 2 | 3 | 5 | 7 | 11 | 15 | 22 |

## Số phân hoạch k phần

Số lượng phân hoạch của $n$ thành đúng $k$ phần được gọi là số phân hoạch $k$ phần, ký hiệu là $p(n,k)$.

Hiển nhiên, số phân hoạch $k$ phần $p(n,k)$ cũng chính là số nghiệm của phương trình sau:

$$
n-k=y_1+y_2+\ldots+y_k\quad y_1\ge y_2\ge\ldots\ge y_k\ge 0
$$

Nếu trong phương trình này có đúng $j$ phần khác $0$, thì có đúng $p(n-k,j)$ nghiệm. Do đó ta có tổng:

$$
p(n,k)=\sum_{j=0}^k p(n-k,j)
$$

Lấy hiệu hai tổng liền kề, ta được:

$$
p(n,k)=p(n-1,k-1)+p(n-k,k)
$$

Nếu lập thành bảng, số ở mỗi ô bằng số ở ô phía trên bên trái cộng với số ở ô phía trên nó, cách lên một số ô bằng chỉ số cột hiện tại.

| k        | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| -------- | - | - | - | - | - | - | - | - | - |
| $p(0,k)$ | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| $p(1,k)$ | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| $p(2,k)$ | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| $p(3,k)$ | 0 | 1 | 1 | 1 | 0 | 0 | 0 | 0 | 0 |
| $p(4,k)$ | 0 | 1 | 2 | 1 | 1 | 0 | 0 | 0 | 0 |
| $p(5,k)$ | 0 | 1 | 2 | 2 | 1 | 1 | 0 | 0 | 0 |
| $p(6,k)$ | 0 | 1 | 3 | 3 | 2 | 1 | 1 | 0 | 0 |
| $p(7,k)$ | 0 | 1 | 3 | 4 | 3 | 2 | 1 | 1 | 0 |
| $p(8,k)$ | 0 | 1 | 4 | 5 | 5 | 3 | 2 | 1 | 1 |

### Bài tập ví dụ

???+ note "Tính số phân hoạch k phần"
    Tính số phân hoạch $k$ phần $p(n,k)$. Nhiều bộ dữ liệu đầu vào, trong đó cận trên của $n$ là $10000$, cận trên của $k$ là $1000$, lấy phần dư theo modulo $1000007$.
    
    Quan sát bảng và công thức truy hồi, cập nhật theo cột sẽ có lợi hơn cho việc lưu trữ. Không khó để viết chương trình:
    
    ```cpp
    #include <cstdio>
    #include <cstring>
    
    int p[10005][1005]; /*Số cách phân hoạch số tự nhiên n thành k phần*/
    
    int main() {
      int n, k;
      while (~scanf("%d%d", &n, &k)) {
        memset(p, 0, sizeof(p));
        p[0][0] = 1;
        int i;
        for (i = 1; i <= n; ++i) {
          int j;
          for (j = 1; j <= k; ++j) {
            if (i - j >= 0) /*p[i-j][j] có tất cả các phần lớn hơn 1*/
            {
              p[i][j] = (p[i - j][j] + p[i - 1][j - 1]) %
                        1000007; /*p[i-1][j-1] có ít nhất một phần bằng 1.*/
            }
          }
        }
        printf("%d\n", p[n][k]);
      }
    }
    ```

### Hàm sinh

Từ công thức tổng cấp số nhân, ta có:

$$
\frac{1}{1-x^k}=1+x^k+x^{2k}+x^{3k}+\ldots
$$

$$
1+p_1 x+p_2 x^2+p_3 x^3+\ldots=\frac{1}{1-x}  \frac{1}{1-x^2}  \frac{1}{1-x^3}\ldots
$$

Đối với số phân hoạch $k$ phần, hàm sinh phức tạp hơn một chút. Viết cụ thể như sau:

$$
\sum_{n,k=0}^\infty {p(n,k) x^n y^k }=\frac{1}{1-xy}  \frac{1}{1-x^2 y}  \frac{1}{1-x^3 y}\ldots
$$

### Biểu đồ Ferrers

Biểu đồ Ferrers: biểu diễn mỗi phần của phân hoạch bằng một hàng gồm các dấu chấm. Số dấu chấm trên mỗi hàng là kích thước của phần đó.

Theo định nghĩa của phân hoạch, các hàng khác nhau trong biểu đồ Ferrers được sắp xếp theo thứ tự giảm dần. Hàng dài nhất nằm ở trên cùng.

Ví dụ: Biểu đồ Ferrers của phân hoạch $12=5+4+2+1$.

![](./images/ferrers.svg)

Lật một biểu đồ Ferrers qua đường chéo, biểu đồ Ferrers mới thu được gọi là liên hợp của biểu đồ ban đầu, và phân hoạch mới gọi là liên hợp của phân hoạch ban đầu. Hiển nhiên, liên hợp là một quan hệ đối xứng.

Ví dụ, liên hợp của phân hoạch $12=5+4+2+1$ ở trên là phân hoạch $12=4+3+2+2+1$.

Số phân hoạch có phần lớn nhất bằng $k$: số lượng phân hoạch của số tự nhiên $n$ có phần lớn nhất bằng $k$.

Theo định nghĩa của liên hợp, ta có kết luận hiển nhiên:

Số phân hoạch có phần lớn nhất bằng $k$ bằng với số phân hoạch $k$ phần, đều là $p(n,k)$.

## Số phân hoạch phân biệt

Số phân hoạch phân biệt: $pd_n$. Số cách phân hoạch số tự nhiên $n$ mà các phần đôi một khác nhau. (Different)

| n      | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| ------ | - | - | - | - | - | - | - | - | - |
| $pd_n$ | 1 | 1 | 1 | 2 | 2 | 3 | 4 | 5 | 6 |

Tương tự, định nghĩa số phân hoạch $k$ phần phân biệt $pd(n,k)$, biểu thị số phân hoạch phân biệt tách thành đúng $k$ phần, là số nghiệm của phương trình:

$$
n=r_1+r_2+\ldots+r_k\quad r_1>r_2>\ldots>r_k\ge 1
$$

Hoàn toàn tương tự như trên, đó cũng là số nghiệm của phương trình:

$$
n-k=y_1+y_2+\ldots+y_k\quad y_1>y_2>\ldots>y_k\ge 0
$$

Điểm khác biệt ở đây là do tính phân biệt, trong phương trình mới có tối đa một phần bằng không. Kết luận không đổi: nếu có đúng $j$ phần khác $0$, thì có đúng $pd(n-k,j)$ nghiệm, ở đây $j$ chỉ nhận giá trị $k$ hoặc $k-1$. Do đó ta thu được ngay công thức truy hồi:

$$
pd(n,k)=pd(n-k,k-1)+pd(n-k,k)
$$

Tương tự như tổ hợp, lập thành bảng, số ở mỗi ô bằng số ở cột trước đó đếm lên một số ô bằng chỉ số cột hiện tại, cộng với số ở ô phía trên nó đếm lên một số ô bằng chỉ số cột hiện tại.

| k         | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
| --------- | - | - | - | - | - | - | - | - | - |
| $pd(0,k)$ | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| $pd(1,k)$ | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| $pd(2,k)$ | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| $pd(3,k)$ | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| $pd(4,k)$ | 0 | 1 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |
| $pd(5,k)$ | 0 | 1 | 2 | 0 | 0 | 0 | 0 | 0 | 0 |
| $pd(6,k)$ | 0 | 1 | 2 | 1 | 0 | 0 | 0 | 0 | 0 |
| $pd(7,k)$ | 0 | 1 | 3 | 1 | 0 | 0 | 0 | 0 | 0 |
| $pd(8,k)$ | 0 | 1 | 3 | 2 | 0 | 0 | 0 | 0 | 0 |

### Bài tập ví dụ

???+ note "Tính số phân hoạch phân biệt"
    Tính số phân hoạch phân biệt $pd_n$. Nhiều bộ dữ liệu đầu vào, trong đó cận trên của $n$ là $50000$, lấy phần dư theo modulo $1000007$.
    
    Quan sát bảng và công thức truy hồi, cập nhật theo cột sẽ có lợi hơn cho việc lưu trữ. Trong code đã giảm không gian của chiều thứ hai, chỉ giữ lại hai trạng thái liền kề.
    
    ```cpp
    #include <cstdio>
    #include <cstring>
    
    int pd[50005][2]; /*Số cách phân hoạch phân biệt số tự nhiên n thành k phần*/
    
    int main() {
      int n;
      while (~scanf("%d", &n)) {
        memset(pd, 0, sizeof(pd));
        pd[0][0] = 1;
        int ans = 0;
        int j;
        for (j = 1; j < 350; ++j) {
          int i;
          for (i = 0; i < 350; ++i) {
            pd[i][j & 1] = 0; /*pd[i][j] chỉ phụ thuộc vào pd[][j] và pd[][j-1]*/
          }
          for (i = 0; i <= n; ++i) {
            if (i - j >= 0) /*pd[i-j][j] có tất cả các phần lớn hơn 1*/
            {
              pd[i][j & 1] = (pd[i - j][j & 1] + pd[i - j][(j - 1) & 1]) %
                             1000007; /*pd[i-j][j-1] có ít nhất một phần bằng 1.*/
            }
          }
          ans = (ans + pd[n][j & 1]) % 1000007;
        }
        printf("%d\n", ans);
      }
    }
    ```

### Số phân hoạch lẻ

Số phân hoạch lẻ: $po_n$. Số cách phân hoạch số tự nhiên $n$ sao cho mọi phần đều là số lẻ. (Odd)

Có một đẳng thức hiển nhiên:

$$
\prod_{i=1}^\infty (1+x^i ) =\frac{\prod_{i=1}^\infty (1-x^{2i} ) }{\prod_{i=1}^\infty (1-x^i ) }=\prod_{i=1}^\infty \frac{1}{1-x^{2i-1} }
$$

Vế ngoài cùng bên trái là hàm sinh của số phân hoạch phân biệt, vế ngoài cùng bên phải là hàm sinh của số phân hoạch lẻ. Hệ số tương ứng của hai hàm bằng nhau, do đó, số phân hoạch lẻ và số phân hoạch phân biệt bằng nhau:

$$
po_n=pd_n
$$

Tuy nhiên hiển nhiên số phân hoạch lẻ $k$ phần và số phân hoạch $k$ phần phân biệt không phải là cùng một khái niệm, nên không liệt kê ở đây.

Đưa thêm hai khái niệm nữa:

Số phân hoạch phân biệt chẵn: $pde_n$. Số cách phân hoạch phân biệt số tự nhiên $n$ có số lượng phần là số chẵn. (Even)

Số phân hoạch phân biệt lẻ: $pdo_n$. Số cách phân hoạch phân biệt số tự nhiên $n$ có số lượng phần là số lẻ. (Odd)

Do đó ta có:

$$
pd_n=pde_n+pdo_n
$$

Tương tự cũng có các khái niệm $k$ phần tương ứng. Do quá phức tạp nên không liệt kê thêm.

## Định lý số ngũ giác

Quan sát riêng phần mẫu số trong hàm sinh của số phân hoạch:

$$
\prod_{i=1}^\infty (1-x^i ) 
$$

Khai triển phần này ra, ta có thể liên tưởng đến phân hoạch phân biệt, liên quan đến tính chẵn lẻ của số lượng phần tách được trong phân hoạch phân biệt.

Cụ thể, trong khai triển, các phân hoạch phân biệt chẵn phần được đếm theo chiều dương, còn các phân hoạch phân biệt lẻ phần được đếm theo chiều âm. Do đó hệ số của từng số hạng trong khai triển chính là hiệu số giữa hai số cách này. Tức là:

$$
\sum_{n=0}^\infty ({pde}_n-{pdo}_n ) x^n =\prod_{i=1}^\infty (1-x^i )
$$

Tiếp theo ta chứng minh rằng, trong phần lớn trường hợp, hai số cách trên bằng nhau, hệ số trong khai triển bằng $0$; chỉ tại một số ít vị trí, hai số cách chênh lệch nhau $1$ hoặc $-1$.

Ở đây ta có thể dùng phương pháp xây dựng song ánh tương ứng.

Vẽ biểu đồ Ferrers của mỗi phân hoạch phân biệt. Hàng cuối cùng gọi là đáy của biểu đồ này, số dấu chấm trên đáy ký hiệu là $b$ (Bottom); đoạn thẳng góc $45$ độ dài nhất nối điểm cuối cùng của hàng trên cùng với một điểm nào đó trong biểu đồ gọi là dốc của biểu đồ này, số dấu chấm trên dốc ký hiệu là $s$ (Slide).

![](./images/bottom-slide.svg)

Để xây dựng tương ứng giữa phân hoạch phân biệt chẵn phần và phân hoạch phân biệt lẻ phần, ta cần định nghĩa phép biến đổi sao cho với tiền đề giữ nguyên điều kiện phân biệt, số hàng thay đổi đi $1$:

Phép biến đổi A: Khi $b$ nhỏ hơn hoặc bằng $s$, ta chuyển đáy sang bên phải để tạo thành một dốc mới.

Phép biến đổi B: Khi $b$ lớn hơn $s$, ta chuyển dốc xuống bên dưới để tạo thành một đáy mới.

Với phần lớn $n$, đối với mọi phân hoạch phân biệt bất kỳ, có đúng một trong hai phép biến đổi này thực hiện được, qua đó thiết lập một tương ứng một-một giữa phân hoạch phân biệt chẵn phần và phân hoạch phân biệt lẻ phần. Số lượng phân hoạch ở hai phía đã thiết lập được tương ứng một-một bằng nhau, do đó hệ số của số hạng thứ $n$ trong khai triển lúc này bằng $0$.

Nhưng đối với một số giá trị $n$, có đúng một phân hoạch phân biệt không thể thực hiện các phép biến đổi trên.

-   Trường hợp 1: Khi $b=s$ và đáy với dốc có một điểm chung, phép biến đổi A không thể thực hiện. Lúc này

$$
n=s+(s+1)+\ldots+(s+s-1)=\frac{s(3s-1)}{2}
$$

Số hạng thứ $n$ của khai triển phụ thuộc vào tính chẵn lẻ của số lượng phần phân hoạch, có giá trị là $(-1)^s x^n$.

-   Trường hợp 2: Khi $b=s+1$ và đáy với dốc có một điểm chung, phép biến đổi B không thể thực hiện. Lúc này

$$
n=(s+1)+(s+2)+\ldots+(s+s)=\frac{s(3s+1)}{2}
$$

Số hạng thứ $n$ của khai triển là $(-1)^s x^n$.

Thay $s$ bằng $-s$ trong công thức trên, ta được $n=\frac{s(3s-1)}{2}$, trong đó $s$ là số nguyên âm, số hạng thứ $n$ của khai triển vẫn là $(-1)^s x^n$.

Vì hai trường hợp không thể cùng xảy ra tại một giá trị $n$, ta có thể gộp hai điều kiện lại, thu được điều kiện cần thỏa mãn của $n$ là

$$
\exists k\in\mathbb{Z},n=\frac{k(3k-1)}{2}
$$

Đến đây, ta đã chứng minh được:

$$
(1-x)(1-x^2 )(1-x^3 )\ldots=\sum_{k=-\infty}^{+\infty} (-1)^k x^{\frac{k(3k-1)}{2}} =\ldots+x^{26}-x^{15}+x^7-x^2+1-x+x^5-x^{12}+x^{22}-\ldots
$$

Hãy nhớ lại: biểu thức này là nghịch đảo của hàm sinh của số phân hoạch, do đó tích của nó với hàm sinh của số phân hoạch bằng $1$. Rút gọn và đối chiếu hệ số hai vế, ta thu được công thức truy hồi của dãy số phân hoạch.

$$
(1+p_1 x+p_2 x^2+p_3 x^3+\ldots)(1-x-x^2+x^5+x^7-x^{12}-x^{15}+x^{22}+x^{26}-\ldots)=1
$$

$$
p_n=p_{n-1}+p_{n-2}-p_{n-5}-p_{n-7}+\ldots
$$

Công thức truy hồi này có vô hạn số hạng, nhưng nếu quy ước số phân hoạch của số âm bằng $0$ (số phân hoạch của $0$ đã được định nghĩa là $1$), thì công thức được rút gọn thành hữu hạn số hạng.

### Bài tập ví dụ

???+ note "Tính số phân hoạch"
    Tính số phân hoạch $p_n$. Nhiều bộ dữ liệu đầu vào, trong đó cận trên của $n$ là $50000$, lấy phần dư theo modulo $1000007$.
    
    Áp dụng phương pháp định lý số ngũ giác. Có code như sau:
    
    ```cpp
    #include <cstdio>
    
    long long a[100010];
    long long p[50005];
    
    int main() {
      p[0] = 1;
      p[1] = 1;
      p[2] = 2;
      int i;
      for (i = 1; i < 50005; i++) /*Hệ số công thức truy hồi
                                     1,2,5,7,12,15,22,26...i*(3*i-1)/2,i*(3*i+1)/2*/
      {
        a[2 * i] = i * (i * 3 - 1) / 2; /*Số ngũ giác là 1,5,12,22...i*(3*i-1)/2*/
        a[2 * i + 1] = i * (i * 3 + 1) / 2;
      }
      for (
          i = 3; i < 50005;
          i++) /*p[n]=p[n-1]+p[n-2]-p[n-5]-p[n-7]+p[n-12]+p[n-15]-...+p[n-i*[3i-1]/2]+p[n-i*[3i+1]/2]*/
      {
        p[i] = 0;
        int j;
        for (j = 2; a[j] <= i; j++) /*Có thể âm, cộng thêm 1000007 trong biểu thức*/
        {
          if (j & 2) {
            p[i] = (p[i] + p[i - a[j]] + 1000007) % 1000007;
          } else {
            p[i] = (p[i] - p[i - a[j]] + 1000007) % 1000007;
          }
        }
      }
      int n;
      while (~scanf("%d", &n)) {
        printf("%lld\n", p[n]);
      }
    }
    ```
