author: LeverImmy, 383494

Trang này sẽ giới thiệu về bài toán Phủ chính xác (Exact Cover Problem), bài toán Phủ lặp (Multiple Cover Problem), thuật toán «Thuật toán X» (Algorithm X) để giải quyết hai bài toán này, cũng như cấu trúc danh sách liên kết chéo hai chiều Dancing Links dùng để tối ưu hóa Thuật toán X. Trang này cũng sẽ trình bày cách sử dụng DLX kết hợp với việc mô hình hóa để giải một số bài toán tìm kiếm.

## Bài toán Phủ chính xác

### Định nghĩa

Bài toán Phủ chính xác (tiếng Anh: Exact Cover Problem) là bài toán cho nhiều tập hợp $S_i (1 \le i \le n)$ và một tập hợp $X$, yêu cầu tìm một bộ nhiều phần tử không phân biệt thứ tự $(T_1, T_2, \cdots , T_m)$ thỏa mãn các điều kiện sau:

1.  $\forall i, j \in [1, m],T_i\bigcap T_j = \varnothing (i \neq j)$
2.  $X = \bigcup\limits_{i = 1}^{m}T_i$
3.  $\forall i \in[1, m], T_i \in \{S_1, S_2, \cdots, S_n\}$

### Giải thích

Ví dụ, nếu cho

$$
\begin{aligned}
  & S_1 = \{5, 9, 17\} \\
  & S_2 = \{1, 8, 119\} \\
  & S_3 = \{3, 5, 17\} \\
  & S_4 = \{1, 8\} \\
  & S_5 = \{3, 119\} \\
  & S_6 = \{8, 9, 119\} \\
  & X = \{1, 3, 5, 8, 9, 17, 119\}
\end{aligned}
$$

Thì $(S_1, S_4, S_5)$ là một nghiệm hợp lệ.

### Chuyển đổi bài toán

Rời rạc hóa tất cả các số trong $\bigcup\limits_{i = 1}^{n}S_i$, ta có thể thu được mô hình sau:

> Cho một ma trận 01, bạn có thể chọn một số hàng (row), sao cho cuối cùng mỗi cột (column)[^note1] đều có đúng một số 1.
> Lấy một ví dụ, khi mô hình hóa ví dụ ở trên, ta thu được ma trận như sau:

$$
\begin{pmatrix}
0 & 0 & 1 & 0 & 1 & 1 & 0 \\
1 & 0 & 0 & 1 & 0 & 0 & 1 \\
0 & 1 & 1 & 0 & 0 & 1 & 0 \\
1 & 0 & 0 & 1 & 0 & 0 & 0 \\
0 & 1 & 0 & 0 & 0 & 0 & 1 \\
0 & 0 & 0 & 1 & 1 & 0 & 1
\end{pmatrix}
$$

> Trong đó hàng thứ $i$ biểu diễn $S_i$, và mỗi số trên hàng này lần lượt biểu diễn $[1 \in S_i],[3 \in S_i],[5 \in S_i],\cdots,[119 \in S_i]$.

### Cài đặt

#### Vét cạn 1

Một cách làm là duyệt tất cả các cách chọn hàng, cuối cùng kiểm tra xem phương án này có hợp lệ hay không.

Vì mỗi hàng đều có hai trạng thái là chọn hoặc không chọn, nên độ phức tạp thời gian để duyệt các hàng là $O(2^n)$;

Và mỗi lần kiểm tra đều cần độ phức tạp thời gian $O(nm)$. Do đó tổng độ phức tạp là $O(nm\cdot2^n)$.

??? note "Cài đặt"
    ```cpp
    int ok = 0;
    for (int state = 0; state < 1 << n;
         ++state) {  // Duyệt xem mỗi hàng có được chọn hay không
      for (int i = 1; i <= n; ++i)
        if ((1 << i - 1) & state)
          for (int j = 1; j <= m; ++j) a[i][j] = 1;
      int flag = 1;
      for (int j = 1; j <= m; ++j)
        for (int i = 1, bo = 0; i <= n; ++i)
          if (a[i][j]) {
            if (bo)
              flag = 0;
            else
              bo = 1;
          }
      if (!flag)
        continue;
      else {
        ok = 1;
        for (int i = 1; i <= n; ++i)
          if ((1 << i - 1) & state) printf("%d ", i);
        puts("");
      }
      memset(a, 0, sizeof(a));
    }
    if (!ok) puts("No solution.");
    ```

#### Vét cạn 2

Xét tính chất đặc biệt của ma trận 01, mỗi hàng đều có thể coi là một số nhị phân $m$ bit.

Do đó bài toán ban đầu được chuyển thành

> Cho $n$ số nhị phân $m$ bit, yêu cầu chọn một số lượng các số, sao cho phép AND (bitwise) của hai số bất kỳ đều bằng 0, và phép OR (bitwise) của tất cả các số bằng $2^m - 1$. `tmp` biểu diễn phép OR của các số nhị phân đã được chọn tính đến thời điểm hiện tại.

Vì mỗi hàng đều có hai trạng thái là chọn hoặc không chọn, nên độ phức tạp thời gian để duyệt các hàng là $O(2^n)$;

Và mỗi lần tính `tmp` đều cần độ phức tạp thời gian $O(n)$. Do đó tổng độ phức tạp là $O(n\cdot2^n)$.

??? note "Cài đặt"
    ```cpp
    int ok = 0;
    for (int i = 1; i <= n; ++i)
      for (int j = m; j >= 1; --j) num[i] = num[i] << 1 | a[i][j];
    for (int state = 0; state < 1 << n; ++state) {
      int tmp = 0;
      bool flag = true;
      for (int i = 1; i <= n; ++i)
        if ((1 << i - 1) & state) {
          if (tmp & num[i]) {
            flag = false;
            break;
          }
          tmp |= num[i];
        }
      if (flag && tmp == (1 << m) - 1) {
        ok = 1;
        for (int i = 1; i <= n; ++i)
          if ((1 << i - 1) & state) printf("%d ", i);
        puts("");
      }
    }
    if (!ok) puts("No solution.");
    ```

## Bài toán Phủ lặp

Bài toán Phủ lặp (Multiple Cover Problem) tương tự với bài toán Phủ chính xác, nhưng không có giới hạn về việc lặp lại phần tử. [Thuật toán X](#thuật-toán-x) được giới thiệu dưới đây vốn dành cho bài toán Phủ chính xác, nhưng sau một số chỉnh sửa và tối ưu hóa (đã được chú thích bên trong) cũng có thể giải quyết hiệu quả bài toán Phủ lặp.

## Thuật toán X

Donald E. Knuth đã đề xuất Thuật toán X (Algorithm X), tư tưởng của nó khá giống với cách vét cạn vừa rồi, nhưng thuận tiện cho việc tối ưu hóa.

### Quá trình

Tiếp tục lấy ví dụ được đề cập ở trên làm minh họa, ta thu được một ma trận 01 như sau:

$$
\begin{pmatrix}
  0 & 0 & 1 & 0 & 1 & 1 & 0 \\
  1 & 0 & 0 & 1 & 0 & 0 & 1 \\
  0 & 1 & 1 & 0 & 0 & 1 & 0 \\
  1 & 0 & 0 & 1 & 0 & 0 & 0 \\
  0 & 1 & 0 & 0 & 0 & 0 & 1 \\
  0 & 0 & 0 & 1 & 1 & 0 & 1
\end{pmatrix}
$$

1.  Lúc này hàng thứ nhất có $3$ số $1$, hàng thứ hai có $3$ số $1$, hàng thứ ba có $3$ số $1$, hàng thứ tư có $2$ số $1$, hàng thứ năm có $2$ số $1$, hàng thứ sáu có $3$ số $1$. Chọn hàng thứ nhất, xóa nó đi, và đánh dấu tất cả các cột chứa số $1$ trên hàng đó;

    $$
    \begin{pmatrix}
      \color{Blue}0 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 & \color{Blue}0 \\
      1 & 0 & \color{Red}0 & 1 & \color{Red}0 & \color{Red}0 & 1 \\
      0 & 1 & \color{Red}1 & 0 & \color{Red}0 & \color{Red}1 & 0 \\
      1 & 0 & \color{Red}0 & 1 & \color{Red}0 & \color{Red}0 & 0 \\
      0 & 1 & \color{Red}0 & 0 & \color{Red}0 & \color{Red}0 & 1 \\
      0 & 0 & \color{Red}0 & 1 & \color{Red}1 & \color{Red}0 & 1
      \end{pmatrix}
    $$

2.  Chọn tất cả các cột đã được đánh dấu, xóa chúng đi, và đánh dấu các hàng có chứa số $1$ trong những cột này (bài toán Phủ lặp không cần đánh dấu);

    $$
    \begin{pmatrix}
      \color{Blue}0 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 & \color{Blue}0 \\
      1 & 0 & \color{Blue}0 & 1 & \color{Blue}0 & \color{Blue}0 & 1 \\
      \color{Red}0 & \color{Red}1 & \color{Blue}1 & \color{Red}0 & \color{Blue}0 & \color{Blue}1 & \color{Red}0 \\
      1 & 0 & \color{Blue}0 & 1 & \color{Blue}0 & \color{Blue}0 & 0 \\
      0 & 1 & \color{Blue}0 & 0 & \color{Blue}0 & \color{Blue}0 & 1 \\
      \color{Red}0 & \color{Red}0 & \color{Blue}0 & \color{Red}1 & \color{Blue}1 & \color{Blue}0 & \color{Red}1
    \end{pmatrix}
    $$

3.  Chọn tất cả các hàng đã được đánh dấu, xóa chúng đi;

    $$
    \begin{pmatrix}
      \color{Blue}0 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 & \color{Blue}0 \\
      1 & 0 & \color{Blue}0 & 1 & \color{Blue}0 & \color{Blue}0 & 1 \\
      \color{Blue}0 & \color{Blue}1 & \color{Blue}1 & \color{Blue}0 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 \\
      1 & 0 & \color{Blue}0 & 1 & \color{Blue}0 & \color{Blue}0 & 0 \\
      0 & 1 & \color{Blue}0 & 0 & \color{Blue}0 & \color{Blue}0 & 1 \\
      \color{Blue}0 & \color{Blue}0 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 & \color{Blue}0 & \color{Blue}1
    \end{pmatrix}
    $$

    **Điều này biểu thị hàng này đã được chọn, và các cột chứa toàn bộ số $1$ của hàng này không được phép có số $1$ nào khác nữa**.

    Từ đó thu được một ma trận 01 nhỏ hơn mới:

    $$
    \begin{pmatrix}
      1 & 0 & 1 & 1 \\
      1 & 0 & 1 & 0 \\
      0 & 1 & 0 & 1
    \end{pmatrix}
    $$

4.  Lúc này hàng thứ nhất (hàng thứ hai ban đầu) có $3$ số $1$, hàng thứ hai (hàng thứ tư ban đầu) có $2$ số $1$, hàng thứ ba (hàng thứ năm ban đầu) có $2$ số $1$. Chọn hàng thứ nhất (hàng thứ hai ban đầu), xóa nó đi, và đánh dấu tất cả các cột chứa số $1$ trên hàng đó;

    $$
    \begin{pmatrix}
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 \\
      \color{Red}1 & 0 & \color{Red}1 & \color{Red}0 \\
      \color{Red}0 & 1 & \color{Red}0 & \color{Red}1
    \end{pmatrix}
    $$

5.  Chọn tất cả các cột đã được đánh dấu, xóa chúng đi, và đánh dấu các hàng có chứa số $1$ trong những cột này;

    $$
    \begin{pmatrix}
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 \\
      \color{Blue}1 & \color{Red}0 & \color{Blue}1 & \color{Blue}0 \\
      \color{Blue}0 & \color{Red}1 & \color{Blue}0 & \color{Blue}1
    \end{pmatrix}
    $$

6.  Chọn tất cả các hàng đã được đánh dấu, xóa chúng đi;

    $$
    \begin{pmatrix}
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 \\
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 \\
      \color{Blue}0 & \color{Blue}1 & \color{Blue}0 & \color{Blue}1
    \end{pmatrix}
    $$

    Như vậy ta thu được một ma trận rỗng. Nhưng hàng vừa xóa lần trước `1 0 1 1` không phải toàn số $1$, chứng tỏ lựa chọn bị sai;

    $$
    \begin{pmatrix}
    \end{pmatrix}
    $$

7.  Quay lui về bước 4, xét chọn hàng thứ hai (hàng thứ tư ban đầu), xóa nó đi, và đánh dấu tất cả các cột chứa số $1$ trên hàng đó;

    $$
    \begin{pmatrix}
      \color{Red}1 & 0 & \color{Red}1 & 1 \\
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 \\
      \color{Red}0 & 1 & \color{Red}0 & 1
    \end{pmatrix}
    $$

8.  Chọn tất cả các cột đã được đánh dấu, xóa chúng đi, và đánh dấu các hàng có chứa số $1$ trong những cột này;

    $$
    \begin{pmatrix}
      \color{Blue}1 & \color{Red}0 & \color{Blue}1 & \color{Red}1 \\
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 \\
      \color{Blue}0 & 1 & \color{Blue}0 & 1
    \end{pmatrix}
    $$

9.  Chọn tất cả các hàng đã được đánh dấu, xóa chúng đi;

    $$
    \begin{pmatrix}
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}1 \\
      \color{Blue}1 & \color{Blue}0 & \color{Blue}1 & \color{Blue}0 \\
      \color{Blue}0 & \color{Blue}1 & \color{Blue}0 & \color{Blue}1
      \end{pmatrix}
    $$

    Từ đó chúng ta thu được một ma trận như sau:

    $$
    \begin{pmatrix}
      1 & 1
    \end{pmatrix}
    $$

10. Lúc này hàng thứ nhất (hàng thứ năm ban đầu) có $2$ số $1$, xóa hết chúng đi, thu được một ma trận rỗng:

    $$
    \begin{pmatrix}
    \end{pmatrix}
    $$

11. Hàng được xóa ở lần trước là hàng toàn số $1$, do đó thành công, thuật toán kết thúc.

    Đáp án chính là ba hàng đã bị xóa: $1, 4, 5$.

Rất khuyến khích tự mô phỏng lại một lượt quá trình xóa, khôi phục và quay lui ma trận rồi mới tiếp tục đọc phần bên dưới.

Qua các bước trên, có thể tóm tắt quy trình của Thuật toán X như sau:

1.  Đối với ma trận $M$ hiện tại, chọn và đánh dấu một hàng $r$, thêm $r$ vào tập $S$;
2.  Nếu đã thử tất cả các $r$ mà vẫn vô nghiệm, thuật toán kết thúc, xuất ra vô nghiệm;
3.  Đánh dấu các hàng $r_i$ và cột $c_i$ liên quan đến $r$ (các hàng và cột liên quan được định nghĩa giống bước 2 trong [Thuật toán X](#quá-trình), dưới đây cũng vậy);
4.  Xóa tất cả các hàng và cột đã đánh dấu, thu được ma trận mới $M'$;
5.  Nếu $M'$ rỗng, và $r$ toàn số $1$, thuật toán kết thúc, xuất ra tập hợp $S$ gồm các hàng đã bị xóa;

    Nếu $M'$ rỗng, và $r$ không toàn số $1$, khôi phục các hàng $r_i$ và cột $c_i$ liên quan đến $r$, quay về bước 1;

    Nếu $M'$ không rỗng, chuyển sang bước 1.

Không khó để nhận ra, Thuật toán X cần một lượng lớn các thao tác «xóa hàng», «xóa cột» và «khôi phục hàng», «khôi phục cột».

Một ý tưởng ngây thơ là sử dụng một mảng hai chiều để lưu ma trận, rồi dùng bốn mảng để lần lượt lưu chỉ số hàng kề với mỗi hàng, mỗi lần xóa và khôi phục chỉ cần cập nhật các phần tử trong bốn mảng đó. Nhưng vì trong các bài toán thông thường số lượng số 0 trong ma trận nhiều hơn rất nhiều so với số lượng số 1, nên độ phức tạp không gian của cách làm này khó có thể chấp nhận được.

Donald E. Knuth đã nghĩ ra cách dùng danh sách liên kết chéo hai chiều để duy trì các thao tác này.

Và quá trình nhảy qua lại liên tục trên danh sách liên kết chéo hai chiều giống như đang «nhảy múa» (dancing), do đó danh sách liên kết chéo hai chiều dùng để tối ưu hóa Thuật toán X cũng được gọi là «Dancing Links».

## Thuật toán X tối ưu hóa bằng Dancing Links

### Lệnh tiền xử lý

```cpp
#define IT(i, A, x) for (i = A[x]; i != x; i = A[i])
```

### Định nghĩa

Trong danh sách liên kết chéo hai chiều tồn tại bốn trường con trỏ, lần lượt trỏ tới phần tử ở trên, dưới, trái, phải; ngoài ra mỗi phần tử $i$ trong toàn bộ danh sách liên kết chéo hai chiều đều tương ứng với một ô, vì vậy còn phải biểu diễn cột và hàng mà $i$ đang đứng, như hình minh họa:

![dlx-1.svg](./images/dlx-1.svg)

Danh sách liên kết hai chiều cỡ lớn thì phức tạp hơn:

![dlx-2.svg](./images/dlx-2.svg)

Mỗi hàng đều có một chỉ thị đầu hàng, mỗi cột đều có một chỉ thị cột.

Chỉ thị đầu hàng là `first[]`, chỉ thị cột là $c + 1$ nút lính canh (sentinel node) mà chúng ta tạo mới. Lưu ý, **chỉ thị đầu hàng không phải là nút lính canh trong danh sách liên kết**. Nó là nút ảo, tương tự như mảng `first[]` trong danh sách kề, **trỏ trực tiếp** đến phần tử đầu tiên trong hàng này.

Đồng thời, mỗi cột đều có một `siz[]` biểu thị số lượng phần tử trong cột này.

Đặc biệt, nút số $0$ không có nút bên phải tương đương với việc Dancing Links này rỗng.

```cpp
constexpr int MS = 1e5 + 5;
int n, m, idx, first[MS], siz[MS];
int L[MS], R[MS], U[MS], D[MS];
int col[MS], row[MS];
```

### Quá trình

#### Thao tác remove

`remove(c)` biểu thị việc xóa cột thứ $c$ cùng với các hàng và cột liên quan đến nó trong Dancing Links.

Trước tiên xóa $c$, lúc này:

-   Nút bên phải của nút bên trái $c$ phải là nút bên phải của $c$.
-   Nút bên trái của nút bên phải $c$ phải là nút bên trái của $c$.

Tức là `L[R[c]] = L[c], R[L[c]] = R[c];`.

![dlx-3.svg](./images/dlx-3.svg)

Sau đó đi xuống dọc theo cột này, xóa bỏ từng hàng đã đi qua.

Làm thế nào để xóa từng hàng? Duyệt con trỏ $j$ của hàng hiện tại, lúc này:

-   Nút bên dưới của nút bên trên $j$ phải là nút bên dưới của $j$.
-   Nút bên trên của nút bên dưới $j$ phải là nút bên trên của $j$.

Chú ý phải cập nhật số lượng phần tử của mỗi cột.

Tức là `U[D[j]] = U[j], D[U[j]] = D[j], --siz[col[j]];`.

![dlx-4.svg](./images/dlx-4.svg)

Code cài đặt của hàm `remove` như sau:

???+ note "Cài đặt"
    ```cpp
    void remove(const int &c) {
      int i, j;
      L[R[c]] = L[c], R[L[c]] = R[c];
      // Duyệt dọc theo cột này từ trên xuống dưới
      IT(i, D, c)
      // Duyệt dọc theo hàng này từ trái sang phải
      IT(j, R, i)
      U[D[j]] = U[j], D[U[j]] = D[j], --siz[col[j]];
    }
    ```

#### Thao tác recover

`recover(c)` biểu thị việc khôi phục cột thứ $c$ cùng với các hàng và cột liên quan đến nó trong Dancing Links.

`recover(c)` chính là thao tác nghịch đảo của `remove(c)`, ở đây không nhắc lại dài dòng.

**Điều đáng chú ý là** thứ tự của tất cả các thao tác trong `recover(c)` **hoàn toàn ngược lại** với các thao tác trong `remove(c)`.

Code cài đặt của `recover(c)` như sau:

???+ note "Cài đặt"
    ```cpp
    void recover(const int &c) {
      int i, j;
      IT(i, U, c) IT(j, L, i) U[D[j]] = D[U[j]] = j, ++siz[col[j]];
      L[R[c]] = R[L[c]] = c;
    }
    ```

#### Thao tác build

`build(r, c)` biểu thị việc tạo mới một Dancing Links có kích thước $r \times c$, tức là có $r$ hàng, $c$ cột.

Tạo mới $c + 1$ nút làm chỉ thị cột.

Nút bên trái của điểm thứ $i$ là $i - 1$, nút bên phải là $i + 1$, nút bên trên là $i$, nút bên dưới là $i$. Đặc biệt, nút bên trái của nút $0$ là $c$, nút bên phải của nút $c$ là $0$.

Từ đó chúng ta thu được một danh sách liên kết vòng hai chiều:

![dlx-5.svg](./images/dlx-5.svg)

Như vậy là đã khởi tạo xong một Dancing Links.

Code cài đặt của `build(r, c)` như sau:

???+ note "Cài đặt"
    ```cpp
    void build(const int &r, const int &c) {
      n = r, m = c;
      for (int i = 0; i <= c; ++i) {
        L[i] = i - 1, R[i] = i + 1;
        U[i] = D[i] = i;
      }
      L[0] = c, R[c] = 0, idx = c;
      memset(first, 0, sizeof(first));
      memset(siz, 0, sizeof(siz));
    }
    ```

#### Thao tác insert

`insert(r, c)` biểu thị việc chèn một nút ở hàng thứ $r$, cột thứ $c$.

Thao tác chèn chia làm hai trường hợp:

-   Nếu hàng thứ $r$ chưa có phần tử nào, thì chèn trực tiếp một phần tử, và cho `first[r]` trỏ tới phần tử này.

    Điều này có thể thực hiện bằng `first[r] = L[idx] = R[idx] = idx;`.

-   Nếu hàng thứ $r$ đã có phần tử, thì kết nối phần tử mới này với $c$ và $first(r)$ theo một cách đặc biệt.

    Giả sử phần tử mới này là $idx$, khi đó:

    -   Chèn $idx$ vào ngay bên dưới $c$, lúc này:

        -   Nút bên dưới $idx$ là nút bên dưới của $c$ ban đầu;
        -   Nút bên trên của nút bên dưới $idx$ (tức nút bên dưới của $c$ ban đầu) là $idx$;
        -   Nút bên trên của $idx$ là $c$;
        -   Nút bên dưới của $c$ là $idx$.

        Chú ý ghi lại cột và hàng chứa $idx$, cũng như cập nhật số lượng phần tử của cột này.

        ```cpp
        col[++idx] = c, row[idx] = r, ++siz[c];
        U[idx] = c, D[idx] = D[c], U[D[c]] = idx, D[c] = idx;
        ```

        **Rất khuyến khích bạn đọc nắm vững hoàn toàn thứ tự của các bước này rồi mới đọc tiếp bài viết.**

    -   Chèn $idx$ vào ngay bên phải $first(r)$, lúc này:

        -   Nút bên phải của $idx$ là nút bên phải của $first(r)$ ban đầu;
        -   Nút bên trái của nút bên phải $first(r)$ ban đầu là $idx$;
        -   Nút bên trái của $idx$ là $first(r)$;
        -   Nút bên phải của $first(r)$ là $idx$.

        ```cpp
        L[idx] = first[r], R[idx] = R[first[r]];
        L[R[first[r]]] = idx, R[first[r]] = idx;
        ```

        **Rất khuyến khích bạn đọc nắm vững hoàn toàn thứ tự của các bước này rồi mới đọc tiếp bài viết.**

Thao tác `insert(r, c)` có thể tham khảo hình dưới đây để dễ hiểu:

![dlx-6.svg](./images/dlx-6.svg)

Lưu ý chiều của các mũi tên cong.

Code cài đặt của `insert(r, c)` như sau:

???+ note "Cài đặt"
    ```cpp
    void insert(const int &r, const int &c) {
      row[++idx] = r, col[idx] = c, ++siz[c];
      U[idx] = c, D[idx] = D[c], U[D[c]] = idx, D[c] = idx;
      if (!first[r])
        first[r] = L[idx] = R[idx] = idx;
      else {
        L[idx] = first[r], R[idx] = R[first[r]];
        L[R[first[r]]] = idx, R[first[r]] = idx;
      }
    }
    ```

#### Thao tác dance

`dance()` chính là quá trình đệ quy xóa và khôi phục từng hàng và cột.

1.  Nếu nút số $0$ không có nút bên phải, thì ma trận rỗng, ghi lại đáp án và trả về;
2.  Chọn một cột có số lượng phần tử ít nhất, và xóa cột này đi;
3.  Duyệt tất cả các hàng có số $1$ trong cột này, thử xem có chọn nó hay không;
4.  Gọi đệ quy `dance()`, nếu khả thi thì trả về; nếu không khả thi thì khôi phục hàng đã chọn;
5.  Nếu vô nghiệm thì trả về.

Code cài đặt của `dance()` như sau:

???+ note "Cài đặt"
    ```cpp
    bool dance(int dep) {
      int i, j, c = R[0];
      if (!R[0]) {
        ans = dep;
        return true;
      }
      IT(i, R, 0) if (siz[i] < siz[c]) c = i;
      remove(c);
      IT(i, D, c) {
        stk[dep] = row[i];
        IT(j, R, i) remove(col[j]);
        if (dance(dep + 1)) return true;
        IT(j, L, i) recover(col[j]);
      }
      recover(c);
      return false;
    }
    ```

Trong đó `stk[]` dùng để ghi lại đáp án.

Chú ý chúng ta luôn ưu tiên xóa cột có số lượng phần tử ít nhất, làm như vậy giúp đảm bảo chương trình có tính chất heuristic nhất định, làm cho số nhánh của cây tìm kiếm là ít nhất.

Khi tìm kiếm bài toán Phủ lặp, có thể dùng hàm đánh giá (tương tự như trong [A\*](astar.md)) để cắt tỉa: nếu số hàng được chọn trong trường hợp tốt nhất hiện tại vượt quá nghiệm tối ưu hiện có, thì có thể trả về trực tiếp.

## Code mẫu

??? note "[Code mẫu](https://www.luogu.com.cn/problem/P4929)"
    ```cpp
    --8<-- "docs/search/code/dlx/dlx_1.cpp"
    ```

## Tính chất

Số lần đệ quy và quay lui của DLX liên quan đến số lượng số $1$ trong ma trận, và không liên quan đến các tham số $r, c$ của ma trận. Do đó, độ phức tạp thời gian của nó là **hàm mũ**, độ phức tạp lý thuyết rơi vào khoảng $O(c^n)$, trong đó $c$ là một hằng số rất gần với $1$, $n$ là số lượng số $1$ trong ma trận.

Nhưng trong thực tế DLX thể hiện rất tốt, thông thường có thể giải quyết được phần lớn các bài toán.

## Mô hình hóa

Điểm khó của DLX không hoàn toàn nằm ở việc xây dựng danh sách liên kết, mà nằm ở việc mô hình hóa.

Hãy đảm bảo bạn đã nắm vững hoàn toàn code mẫu DLX rồi mới tiếp tục đọc phần này.

Mỗi khi gặp một bài toán, chúng ta nên suy nghĩ xem hàng và cột biểu diễn ý nghĩa gì:

-   Hàng biểu diễn *quyết định* (decision), vì mỗi hàng tương ứng với một tập hợp, tức cũng tương ứng với việc chọn / không chọn;

-   Cột biểu diễn *trạng thái* (state), vì cột thứ $i$ tương ứng với một điều kiện $P_i$ nào đó.

Đối với một hàng nào đó, do giá trị ở các cột khác nhau không giống nhau, chúng ta **từ các trạng thái khác nhau, định nghĩa ra một quyết định**.

### Bài tập ví dụ 1 [P1784 Sudoku](https://www.luogu.com.cn/problem/P1784)

??? note "Ý tưởng giải bài"
    Trước tiên xét xem quyết định là gì.
    
    Trong bài này, mỗi quyết định có thể được biểu diễn bằng bộ ba có thứ tự dạng $(r, c, w)$.
    
    Lưu ý rằng «khối $3 \times 3$» (box/cung) không phải là tham số của quyết định, bởi vì nó **có thể được biểu diễn từ mỗi cặp $(r, c)$ xác định**.
    
    Do đó có $9 \times 9 \times 9 = 729$ hàng.
    
    Tiếp theo xét xem trạng thái là gì.
    
    Chúng ta thử nghĩ xem quyết định $(r, c, w)$ này sẽ gây ra ảnh hưởng gì. Ký hiệu khối chứa $(r, c)$ là $b$.
    
    1.  Hàng thứ $r$ đã dùng một số $w$ (biểu diễn bằng $9 \times 9 = 81$ cột);
    2.  Cột thứ $c$ đã dùng một số $w$ (biểu diễn bằng $9 \times 9 = 81$ cột);
    3.  Khối thứ $b$ đã dùng một số $w$ (biểu diễn bằng $9 \times 9 = 81$ cột);
    4.  Ô $(r, c)$ đã được điền một số (biểu diễn bằng $9 \times 9 = 81$ cột).
    
    Do đó có $81 \times 4 = 324$ cột, tổng cộng $729 \times 4 = 2916$ số $1$.
    
    Đến đây, chúng ta đã chuyển đổi thành công bài toán Sudoku $9 \times 9$ thành một bài toán Phủ chính xác **có $729$ hàng, $324$ cột, tổng cộng $2916$ số $1$**.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/search/code/dlx/dlx_2.cpp"
    ```

### Bài tập ví dụ 2 [Sudoku bia bắn (靶形数独)](https://www.luogu.com.cn/problem/P1074)

??? note "Ý tưởng giải bài"
    Bài này có cách xây dựng mô hình **hoàn toàn giống hệt** [Sudoku](https://www.luogu.com.cn/problem/P1784), điểm khác biệt chính nằm ở việc cập nhật đáp án.
    
    Bài này có thể tạo một mảng trọng số, mỗi khi tìm được một nghiệm của Sudoku,
    
    chỉ cần lấy số ở mỗi vị trí nhân với trọng số tương ứng rồi cộng vào đáp án là được.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/search/code/dlx/dlx_3.cpp"
    ```

### Bài tập ví dụ 3 [「NOI2005」Trò chơi Xếp ngọc trí tuệ (智慧珠游戏)](https://www.luogu.com.cn/problem/P4205)

??? note "Ý tưởng giải bài"
    Định nghĩa: hình dạng của viên ngọc trí tuệ được cho trong đề bài được gọi là *hình dạng chuẩn* của viên ngọc trí tuệ đó.
    
    Hiển nhiên, chúng ta có thể thay đổi hai tham số $d$ (biểu thị số lần xoay theo chiều kim đồng hồ $90^{\circ}$) và $f$ (có lật ngang hay không) để thay đổi hình dạng của viên ngọc trí tuệ này.
    
    Vẫn như cũ, trước tiên ta xét xem quyết định là gì.
    
    Trong bài này, mỗi quyết định có thể được biểu diễn bằng bộ bốn có thứ tự dạng $(v, d, f, i)$.
    
    Biểu thị vị trí góc trên bên trái của *hình dạng chuẩn* của viên ngọc trí tuệ thứ $i$ có số thứ tự là $v$, đã trải qua $d$ lần xoay theo chiều kim đồng hồ $90^{\circ}$.
    
    Trùng hợp là, chúng ta có thể đặt $f = 1$ khi không lật ngang, $f = -1$ khi lật ngang, từ đó đạt được mục đích đơn giản hóa code.
    
    Do đó có $55 \times 4 \times 2 \times 12 = 5280$ hàng.
    
    Cần lưu ý rằng, vì tồn tại một số cách điền không hợp lệ, như $(1, 0, 1, 4)$,
    
    nên **trong thao tác thực tế, bàn cờ xếp ngọc trống cũng chỉ cần dựng ra $2730$ hàng.**
    
    Tiếp theo xét xem trạng thái là gì.
    
    Trạng thái của bài này tương đối đơn giản.
    
    Chúng ta thử nghĩ xem quyết định $(v, d, f, i)$ sẽ gây ra ảnh hưởng gì.
    
    1.  Một số ô đã bị chiếm (biểu diễn bằng $55$ cột);
    2.  Viên ngọc trí tuệ thứ $i$ đã được sử dụng (biểu diễn bằng $12$ cột).
    
    Do đó có $55 + 12 = 67$ cột, tổng cộng $5280 \times (5 + 1) = 31680$ số $1$.
    
    Đến đây, chúng ta đã chuyển đổi thành công trò chơi Xếp ngọc trí tuệ thành một bài toán Phủ chính xác **có $5280$ hàng, $67$ cột, tổng cộng $31680$ số $1$**.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/search/code/dlx/dlx_4.cpp"
    ```

## Bài tập

-   [SUDOKU - Sudoku](https://www.spoj.com/problems/SUDOKU/)
-   [「kuangbin dẫn bạn bay」Chuyên đề 3 Dancing Links](https://vjudge.net/contest/65998#overview)

## Liên kết ngoài

-   [Vũ công nhảy múa, thuật toán Dancing Links — Giải bài toán Phủ chính xác - Vạn Thương Nhất Thử (万仓一黍)](https://www.cnblogs.com/grenet/p/3145800.html)
-   [Tìm kiếm: Thuật toán DLX - Tĩnh Thính Phong Ngâm (静听风吟．)](https://www.cnblogs.com/aininot260/p/9629926.html)
-   [《Nhập môn Lập trình thi đấu kinh điển - Hướng dẫn luyện tập (算法竞赛入门经典 - 训练指南)》](https://book.douban.com/subject/35431537/)

## Chú thích

[^note1]: (Sự khác biệt thuật ngữ hai bờ eo biển) Đài Loan: 直行 (column), 橫列 (row)
