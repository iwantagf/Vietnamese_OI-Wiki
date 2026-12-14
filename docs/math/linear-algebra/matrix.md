Bài viết này giới thiệu một nội dung rất quan trọng trong đại số tuyến tính —— Ma trận (Matrix), chủ yếu trình bày các tính chất, phép toán của ma trận cũng như một số ứng dụng của phép nhân ma trận.

## Vectơ và Ma trận

Trong đại số tuyến tính, vectơ được chia thành vectơ cột và vectơ hàng.

???+ warning "Warning"
    Tại Đài Loan (Trung Quốc), cách dịch hai khái niệm「列」và「行」hoàn toàn ngược lại so với Trung Quốc đại lục. Trong **OI Wiki**, theo thói quen của Trung Quốc đại lục, sử dụng cách dịch cột (column) và hàng (row).

Đối tượng nghiên cứu chính của đại số tuyến tính là vectơ cột, quy ước sử dụng chữ cái viết thường in đậm để biểu diễn vectơ cột. Đại số tuyến tính sử dụng rất nhiều vectơ và ma trận; khi viết tay, nếu không gây nhầm lẫn, có thể lược bỏ ký hiệu vectơ phía trên chữ cái.

Vectơ cũng là một dạng ma trận đặc biệt. Nếu muốn biểu diễn vectơ hàng, cần viết thêm ký hiệu chuyển vị ở góc trên bên phải chữ cái viết thường in đậm. Vectơ hàng trong đại số tuyến tính thường dùng để biểu diễn phương trình.

## Giới thiệu

Sự ra đời của ma trận bắt nguồn từ hệ phương trình tuyến tính. Tương tự như vectơ, ma trận thể hiện tư tưởng "đóng gói xử lý" dữ liệu.

Ví dụ, xét hệ phương trình tuyến tính:

$$
\begin{equation}
    \begin{cases}
        7x_1+8x_2+9x_3=13 \\
        4x_1+5x_2+6x_3=12 \\
        x_1+2x_2+3x_3=11
    \end{cases}
\end{equation}
$$

Thông thường ta dùng dấu ngoặc tròn hoặc ngoặc vuông để biểu diễn ma trận. Tách các hệ số trên ra và viết dưới dạng phép nhân ma trận:

$$
\begin{equation}
    \begin{pmatrix}
        7 & 8 & 9 \\
        4 & 5 & 6 \\
        1 & 2 & 3
    \end{pmatrix}\begin{pmatrix}
        x_1 \\ x_2 \\ x_3
    \end{pmatrix}=\begin{pmatrix}
      13 \\ 12 \\ 11
    \end{pmatrix}
\end{equation}
$$

Viết gọn thành:

$$
Ax=b
$$

Tức là lấy ma trận A nhân bên trái vào vectơ cột ẩn x, thu được vectơ cột b. Biểu thức này có thể xem là dạng cơ bản của đại số tuyến tính.

Mô hình phép toán chủ yếu được nghiên cứu trong đại số tuyến tính là tích vô hướng. Tích vô hướng là quá trình nhân trước rồi cộng sau, là phép nhân bên trái một vectơ hàng với một vectơ cột để thu được một số.

Phép nhân ma trận là sự mở rộng của tích vô hướng. Lấy một hàng từ ma trận bên trái, một cột từ ma trận bên phải, tính tích vô hướng, ta sẽ thu được phần tử tương ứng trong ma trận tích, theo khẩu quyết "hàng trái, cột phải".

Khi đối tượng nghiên cứu là các vectơ cột ở bên phải, phép nhân ma trận tương đương với việc nhân bên trái vào vectơ cột. Dưới góc nhìn nhân trái, ma trận chính là phép biến đổi đối với vectơ cột: biến đổi từng vectơ cột của ma trận bên phải trong phép nhân ma trận, tương ứng thu được từng vectơ cột trong ma trận kết quả.

Ma trận có thể biến đổi một vectơ cột, cũng có thể biến đổi "đóng gói" một nhóm vectơ cột, thậm chí có thể biến đổi toàn bộ không gian —— tức là toàn thể các vectơ cột. Khi ta coi ma trận như phép biến đổi trên toàn bộ không gian, ma trận cũng tách rời khỏi không gian và trở thành một thực thể biến đổi thuần túy.

## Định nghĩa

Đối với ma trận $A$, đường chéo chính chỉ các phần tử $A_{i,i}$.

Thông thường dùng $I$ để biểu diễn ma trận đơn vị, tức là trên đường chéo chính bằng 1, các vị trí còn lại bằng 0.

### Ma trận cùng kích thước

Hai ma trận có số hàng và số cột tương ứng bằng nhau được gọi là hai ma trận cùng kích thước (cùng dạng).

### Ma trận vuông

Ma trận có số hàng bằng số cột được gọi là ma trận vuông. Ma trận vuông là một loại ma trận đặc biệt. Cách gọi quen thuộc "ma trận cấp $n$" thực chất là nói đến ma trận vuông cấp $n$. Các ma trận vuông có cùng cấp là các ma trận cùng kích thước.

Khi nghiên cứu hệ phương trình, hệ vectơ, hạng của ma trận, ta sử dụng ma trận tổng quát. Khi nghiên cứu giá trị riêng, vectơ riêng và dạng toàn phương, ta sử dụng ma trận vuông.

#### Đường chéo chính

Các phần tử trong ma trận vuông có chỉ số hàng bằng chỉ số cột tạo thành đường chéo chính.

#### Ma trận đối xứng

Nếu các phần tử của ma trận vuông đối xứng qua đường chéo chính, tức là với mọi $i$ và $j$, phần tử ở hàng $i$ cột $j$ bằng phần tử ở hàng $j$ cột $i$, thì ma trận vuông đó được gọi là ma trận đối xứng.

#### Ma trận đường chéo

Ma trận vuông có tất cả các phần tử ngoài đường chéo chính đều bằng $0$ được gọi là ma trận đường chéo, thường ký hiệu là:

$$
\operatorname{diag}\{\lambda_1,\cdots,\lambda_n\}
$$

Trong công thức, $\lambda_1,\cdots,\lambda_n$ là các phần tử trên đường chéo chính.

Ma trận đường chéo là ma trận đối xứng.

Nếu tất cả các phần tử trên đường chéo của ma trận đường chéo đều bằng $1$, nó được gọi là ma trận đơn vị, ký hiệu là $I$. Miễn là phép nhân thực hiện được, bất kể hình dạng nào, mọi ma trận nhân với ma trận đơn vị vẫn giữ nguyên không đổi.

#### Ma trận tam giác

Nếu tất cả các phần tử phía dưới bên trái đường chéo chính của ma trận vuông đều bằng $0$, nó được gọi là ma trận tam giác trên. Nếu tất cả các phần tử phía trên bên phải đường chéo chính của ma trận vuông đều bằng $0$, nó được gọi là ma trận tam giác dưới.

Tích của hai ma trận tam giác trên (dưới) vẫn là ma trận tam giác trên (dưới). Nếu tất cả các phần tử trên đường chéo đều khác $0$, thì ma trận tam giác trên (dưới) khả nghịch, và ma trận nghịch đảo cũng là ma trận tam giác trên (dưới).

#### Ma trận tam giác đơn vị

Nếu tất cả các phần tử trên đường chéo chính của ma trận tam giác trên $A$ đều bằng $1$, thì $A$ được gọi là ma trận tam giác trên đơn vị. Nếu tất cả các phần tử trên đường chéo chính của ma trận tam giác dưới $A$ đều bằng $1$, thì $A$ được gọi là ma trận tam giác dưới đơn vị.

Tích của hai ma trận tam giác trên (dưới) đơn vị vẫn là ma trận tam giác trên (dưới) đơn vị, và nghịch đảo của ma trận tam giác trên (dưới) đơn vị cũng là ma trận tam giác trên (dưới) đơn vị.

## Các phép toán

### Các phép toán tuyến tính trên ma trận

Các phép toán tuyến tính của ma trận gồm phép cộng, trừ và phép nhân với một số, đều được tính theo từng phần tử. Chỉ các ma trận cùng kích thước mới có thể cộng trừ tương ứng với nhau.

### Chuyển vị ma trận

Chuyển vị của ma trận là viết ký hiệu chuyển vị "T" ở góc trên bên phải ma trận, biểu thị việc đổi chỗ hàng và cột của ma trận đó.

Ma trận đối xứng giữ nguyên không đổi trước và sau khi chuyển vị.

### Nhân ma trận

Phép nhân ma trận là sự mở rộng của tích vô hướng vectơ.

Phép nhân hai ma trận chỉ có nghĩa khi số cột của ma trận thứ nhất bằng số hàng của ma trận thứ hai.

Giả sử $A$ là ma trận cỡ $P \times M$, $B$ là ma trận cỡ $M \times Q$, đặt ma trận $C$ là tích của ma trận $A$ và $B$,

trong đó phần tử ở hàng thứ $i$, cột thứ $j$ của ma trận $C$ có thể được biểu diễn là:

$$
C_{i,j} = \sum_{k=1}^MA_{i,k}B_{k,j}
$$

Trong phép nhân ma trận, số ở hàng thứ $i$, cột thứ $j$ của ma trận kết quả $C$ chính là kết quả từ việc **nhân tương ứng rồi cộng lại** $M$ số ở hàng $i$ của ma trận $A$ và $M$ số ở cột $j$ của ma trận $B$. Việc **nhân rồi cộng lại** ở đây chính là tích vô hướng của vectơ. Số ở hàng $i$ cột $j$ trong ma trận tích chính xác là tích vô hướng của vectơ hàng thứ $i$ của ma trận $A$ và vectơ cột thứ $j$ của ma trận $B$, khẩu quyết là **hàng trái, cột phải**.

Các vectơ được nghiên cứu trong đại số tuyến tính phần lớn là vectơ cột; theo cách định nghĩa phép nhân ma trận như vậy, người ta thường nghiên cứu phép nhân bên trái một ma trận vào vectơ cột, đồng thời cũng có thể thấy ở đây tư tưởng "đóng gói xử lý", xử lý cùng lúc rất nhiều tích vô hướng vectơ.

Phép nhân ma trận thỏa mãn tính chất kết hợp, nhưng nói chung không thỏa mãn tính chất giao hoán.

Nhờ tính chất kết hợp, phép nhân ma trận có thể sử dụng tư tưởng [Lũy thừa nhanh](../binary-exponentiation.md) để tối ưu hóa.

Trong các kỳ thi, do công thức truy hồi tuyến tính có thể biểu diễn dưới dạng phép nhân ma trận, người ta cũng thường dùng lũy thừa nhanh ma trận để tính một số hạng nào đó của dãy truy hồi tuyến tính.

#### Tối ưu hóa

Trước hết, đối với các ma trận tương đối nhỏ, có thể cân nhắc trải vòng lặp (loop unrolling) thủ công trực tiếp để giảm hằng số.

Có thể sắp xếp lại thứ tự các vòng lặp để tăng tính cục bộ không gian (spatial locality); tối ưu hóa này không làm thay đổi độ phức tạp thời gian của phép nhân ma trận, nhưng sẽ cải thiện đáng kể về mặt hằng số.

```cpp
// Lấy code tham khảo bên dưới làm ví dụ
mat operator*(const mat& T) const {
  mat res;
  for (int i = 0; i < sz; ++i)
    for (int j = 0; j < sz; ++j)
      for (int k = 0; k < sz; ++k) {
        res.a[i][j] += mul(a[i][k], T.a[k][j]);
        res.a[i][j] %= MOD;
      }
  return res;
}

// Không bằng
mat operator*(const mat& T) const {
  mat res;
  int r;
  for (int i = 0; i < sz; ++i)
    for (int k = 0; k < sz; ++k) {
      r = a[i][k];
      for (int j = 0; j < sz; ++j)
        res.a[i][j] += T.a[k][j] * r, res.a[i][j] %= MOD;
    }
  return res;
}
```

### Nghịch đảo của ma trận vuông

Ma trận nghịch đảo $P$ của ma trận vuông $A$ là ma trận sao cho $A \times P = I$.

Ma trận nghịch đảo không nhất thiết phải tồn tại. Nếu tồn tại, có thể dùng [Khử Gauss](../numerical/gauss.md) để giải.

### Định thức của ma trận vuông

Định thức là một phép toán trên ma trận vuông.

## Code tham khảo

Thông thường có thể dùng mảng hai chiều để mô phỏng ma trận.

```cpp
struct mat {
  LL a[sz][sz];

  mat() { memset(a, 0, sizeof a); }

  mat operator-(const mat& T) const {
    mat res;
    for (int i = 0; i < sz; ++i)
      for (int j = 0; j < sz; ++j) {
        res.a[i][j] = (a[i][j] - T.a[i][j]) % MOD;
      }
    return res;
  }

  mat operator+(const mat& T) const {
    mat res;
    for (int i = 0; i < sz; ++i)
      for (int j = 0; j < sz; ++j) {
        res.a[i][j] = (a[i][j] + T.a[i][j]) % MOD;
      }
    return res;
  }

  mat operator*(const mat& T) const {
    mat res;
    int r;
    for (int i = 0; i < sz; ++i)
      for (int k = 0; k < sz; ++k) {
        r = a[i][k];
        for (int j = 0; j < sz; ++j)
          res.a[i][j] += T.a[k][j] * r, res.a[i][j] %= MOD;
      }
    return res;
  }

  mat operator^(LL x) const {
    mat res, bas;
    for (int i = 0; i < sz; ++i) res.a[i][i] = 1;
    for (int i = 0; i < sz; ++i)
      for (int j = 0; j < sz; ++j) bas.a[i][j] = a[i][j] % MOD;
    while (x) {
      if (x & 1) res = res * bas;
      bas = bas * bas;
      x >>= 1;
    }
    return res;
  }
};
```

## Hai góc nhìn về hệ phương trình tuyến tính

Khi nhìn nhận ma trận A, hay phép biến đổi A, có hai góc nhìn.

Góc nhìn thứ nhất: nhìn theo hàng, quan sát từng hàng của A. Khi đó ta coi A là một hệ phương trình. Từ đó có quá trình giải phương trình bằng phương pháp khử.

Góc nhìn thứ hai: nhìn theo cột, quan sát từng cột của A. Bản thân A cũng được tạo thành từ các vectơ cột. Lúc này tương đương với việc coi bản thân phép biến đổi A là một hệ vectơ cột, còn x là các hệ số ẩn, suy nghĩ xem nhóm vectơ cột trong A có thể ghép với các ẩn số để tạo ra vectơ cột b hay không.

Ví dụ, ví dụ ở đầu bài viết trở thành:

$$
\begin{equation}
    \begin{pmatrix}
        7 \\ 4 \\ 1
    \end{pmatrix}x_1+\begin{pmatrix}
        8 \\ 5 \\ 2
    \end{pmatrix}x_2+\begin{pmatrix}
        9 \\ 6 \\ 3
    \end{pmatrix}x_3=\begin{pmatrix}
      13 \\ 12 \\ 11
    \end{pmatrix}
\end{equation}
$$

Việc giải phương trình trở thành bài toán xét xem: liệu có thể điều chỉnh ba hệ số x để ba vectơ cơ sở đã cho tổ hợp thành vectơ kết quả hay không.

Nhìn theo cột mới mẻ hơn nhìn theo hàng. Dưới góc nhìn theo cột, ta có thể nghiên cứu tính độc lập tuyến tính và phụ thuộc tuyến tính.

## Ứng dụng của phép nhân ma trận

### Tăng tốc truy hồi bằng ma trận

Lấy [Dãy Fibonacci (Fibonacci Sequence)](../combinatorics/fibonacci.md) làm ví dụ. Trong dãy Fibonacci, $F_1 = F_2 = 1$, $F_i = F_{i - 1} + F_{i - 2}(i \geq 3)$.

Nếu có một bài toán yêu cầu bạn tìm giá trị số hạng thứ $n$ của dãy Fibonacci, cách đơn giản nhất chính là tính truy hồi trực tiếp. Nhưng nếu giới hạn của $n$ đạt đến mức $10^{18}$, tính truy hồi trực tiếp sẽ không khả thi; lúc này ta có thể cân nhắc tăng tốc truy hồi bằng ma trận.

Theo [dạng ma trận của công thức truy hồi](../combinatorics/fibonacci.md#dạng-ma-trận) dãy Fibonacci:

$$
\begin{bmatrix}
  F_{n-1} & F_{n-2}
\end{bmatrix} \begin{bmatrix}
  1 & 1 \\
  1 & 0
\end{bmatrix} = \begin{bmatrix}
  F_n & F_{n-1}
\end{bmatrix}
$$

Định nghĩa ma trận khởi tạo $\text{ans} = \begin{bmatrix}F_2 & F_1\end{bmatrix} = \begin{bmatrix}1 & 1\end{bmatrix}, \text{base} = \begin{bmatrix} 1 & 1 \\ 1 & 0 \end{bmatrix}$. Khi đó, $F_n$ sẽ bằng phần tử ở hàng thứ nhất, cột thứ nhất của ma trận $\text{ans} \text{base}^{n-2}$, tức là phần tử ở hàng thứ nhất, cột thứ nhất của $\begin{bmatrix}1 & 1\end{bmatrix} \begin{bmatrix} 1 & 1 \\ 1 & 0 \end{bmatrix}^{n-2}$.

???+ warning "Lưu ý"
    Phép nhân ma trận không thỏa mãn tính chất giao hoán, nên tuyệt đối không được viết thành phần tử hàng thứ nhất cột thứ nhất của $\begin{bmatrix} 1 & 1 \\ 1 & 0 \end{bmatrix}^{n-2} \begin{bmatrix}1 & 1\end{bmatrix}$. Ngoài ra, đối với trường hợp $n \leq 2$, chỉ cần in ra trực tiếp $1$ là được, không cần thực hiện lũy thừa nhanh ma trận.

Tại sao phải nhân với lũy thừa bậc $n-2$ của ma trận $\text{base}$ chứ không phải bậc $n$? Bởi vì $F_1, F_2$ có thể thu được mà không cần nhân ma trận, nói cách khác, chỉ cần thực hiện một lần nhân là đã tính được $F_3$. Nếu vẫn chưa hiểu rõ tại sao số mũ là $n-2$, bạn nên thử tính tay một lượt.

Dưới đây là code mẫu (phần cốt lõi) để tìm số hạng thứ $n$ của dãy Fibonacci lấy phần dư cho $10^9+7$.

```cpp
constexpr int mod = 1000000007;

struct Matrix {
  int a[3][3];

  Matrix() { memset(a, 0, sizeof a); }

  Matrix operator*(const Matrix &b) const {
    Matrix res;
    for (int i = 1; i <= 2; ++i)
      for (int j = 1; j <= 2; ++j)
        for (int k = 1; k <= 2; ++k)
          res.a[i][j] = (res.a[i][j] + a[i][k] * b.a[k][j]) % mod;
    return res;
  }
} ans, base;

void init() {
  base.a[1][1] = base.a[1][2] = base.a[2][1] = 1;
  ans.a[1][1] = ans.a[1][2] = 1;
}

void qpow(int b) {
  while (b) {
    if (b & 1) ans = ans * base;
    base = base * base;
    b >>= 1;
  }
}

int main() {
  int n = read();
  if (n <= 2) return puts("1"), 0;
  init();
  qpow(n - 2);
  println(ans.a[1][1] % mod);
}
```

Đây là một ví dụ phức tạp hơn một chút.

$$
\begin{gathered}
f_{1} = f_{2} = 0\\
f_{n} = 7f_{n-1}+6f_{n-2}+5n+4\times 3^n
\end{gathered}
$$

Ta nhận thấy $f_n$ có liên quan đến $f_{n-1}, f_{n-2}, n$, do đó ta nghĩ đến việc xây dựng một ma trận để mô tả trạng thái.

Tuy nhiên, nếu ma trận chỉ có ba phần tử $\begin{bmatrix}f_n& f_{n-1}& n\end{bmatrix}$ thì rất khó để xây dựng phương trình chuyển trạng thái, bởi vì phép lũy thừa và $+1$ không thể biểu diễn trực tiếp bằng ma trận đó.

Vì vậy ta nghĩ đến việc xây dựng một ma trận lớn hơn.

$$
\begin{bmatrix}f_n& f_{n-1}& n& 3^n & 1\end{bmatrix}
$$

Ta mong muốn xây dựng một ma trận truy hồi có thể chuyển sang

$$
\begin{bmatrix}
f_{n+1}& f_{n}& n+1& 3^{n+1} & 1
\end{bmatrix}
$$

Ma trận chuyển trạng thái chính là

$$
\begin{bmatrix}
7 & 1 & 0 & 0 & 0\\
6 & 0 & 0 & 0 & 0\\
5 & 0 & 1 & 0 & 0\\
12 & 0 & 0 & 3 & 0\\
5 & 0 & 1 & 0 & 1
\end{bmatrix}
$$

### Biểu diễn phép sửa đổi bằng ma trận

???+ note "[「THUSCH 2017」Đại Pháp Sư](https://loj.ac/p/2980)"
    Đại pháp sư tiểu L chế tạo $n$ quả cầu pha lê ma lực, mỗi quả cầu pha lê có giá trị năng lượng thuộc ba thuộc tính Thủy, Hỏa, Thổ. Tiểu L xếp $n$ quả cầu pha lê này thành một hàng trên mặt đất từ trước ra sau, rồi bắt đầu buổi biểu diễn phép thuật hôm nay.
    
    Ta dùng $A_i,\ B_i,\ C_i$ lần lượt để biểu diễn giá trị năng lượng Thủy, Hỏa, Thổ của quả cầu pha lê thứ $i$ tính từ trước ra sau (chỉ số bắt đầu từ $1$).
    
    Tiểu L dự định thi triển phép thuật $m$ lần. Mỗi lần, anh ấy sẽ chọn một đoạn $[l, r]$, sau đó thi triển một trong $3$ nhóm lớn, $7$ loại phép thuật sau đây:
    
    1.  Kích phát ma lực: Làm bùng phát năng lượng của **một thuộc tính cụ thể** trong mỗi quả cầu pha lê thuộc đoạn, từ đó làm tăng cường năng lượng của **một thuộc tính cụ thể** khác. Cụ thể, có ba dạng biểu hiện sau:
    
        -   Nguyên tố Hỏa kích phát năng lượng nguyên tố Thủy: gán $A_i = A_i + B_i$.
        -   Nguyên tố Thổ kích phát năng lượng nguyên tố Hỏa: gán $B_i = B_i + C_i$.
        -   Nguyên tố Thủy kích phát năng lượng nguyên tố Thổ: gán $C_i = C_i + A_i$.
    
            **Cần lưu ý rằng việc tăng cường năng lượng của một thuộc tính sẽ không làm thay đổi năng lượng của thuộc tính khác, ví dụ $A_i = A_i + B_i$ sẽ không làm $B_i$ tăng lên hay giảm đi.**
    2.  Cường hóa ma lực: Tiểu L vung đũa phép, tiêu hao $v$ điểm ma lực của bản thân để thay đổi năng lượng của **một thuộc tính cụ thể** trong mỗi quả cầu pha lê thuộc đoạn. Cụ thể, có ba dạng biểu hiện sau:
    
        -   Cường hóa năng lượng nguyên tố Hỏa theo giá trị cố định: gán $A_i = A_i + v$.
        -   Cường hóa nhân bội năng lượng nguyên tố Thủy: gán $B_i=B_i \cdot v$.
        -   Hấp thụ dung hợp năng lượng nguyên tố Thổ: gán $C_i = v$.
    3.  Giải phóng ma lực: Tiểu L tập hợp năng lượng của tất cả các quả cầu pha lê trong đoạn lại, dung hợp thành một quả cầu pha lê mới, rồi tặng cho khán giả ngoài sân khấu. Giá trị năng lượng mỗi thuộc tính của quả cầu pha lê được tạo ra bằng tổng đại số giá trị năng lượng tương ứng của tất cả các quả cầu pha lê trong đoạn. **Cần lưu ý rằng quá trình giải phóng ma lực sẽ không thực sự làm thay đổi năng lượng của các quả cầu pha lê trong đoạn**.
    
    Đáng nói là nguyên liệu để tiểu L chế tạo và dung hợp quả cầu pha lê đều là pha lê phiên bản đặt riêng của nhà máy OI, nên các quả cầu pha lê này có một ngưỡng năng lượng là $998244353$. Khi giá trị năng lượng của một thuộc tính nào đó trong quả cầu pha lê lớn hơn hoặc bằng ngưỡng này, giá trị năng lượng sẽ tự động lấy phần dư theo ngưỡng đó để tránh quả cầu pha lê phát nổ.
    
    Tiểu W là khán giả (duy nhất) của tiểu L, đã xem toàn bộ buổi biểu diễn và nhận được từng quả cầu pha lê mà tiểu L dung hợp trong suốt buổi diễn. Tiểu W muốn biết giá trị năng lượng của ba thuộc tính chứa trong các quả cầu pha lê này lần lượt là bao nhiêu.

Do phép nhân ma trận có tính chất kết hợp và phân phối, việc sửa đổi trên một điểm có thể mở rộng một cách tự nhiên ra cả đoạn, tức là sau khi suy ra ma trận, ta có thể trực tiếp dùng Cây phân đoạn (Segment Tree) để duy trì tích ma trận trên đoạn.

Dưới đây là một vài ví dụ.

Phép chuyển của $A_i = A_i + v$

$$
\begin{bmatrix}
A & B & C & 1
\end{bmatrix}
\begin{bmatrix}
1 & 0 & 0 & 0\\
0 & 1 & 0 & 0\\
0 & 0 & 1 & 0\\
v & 0 & 0 & 1\\
\end{bmatrix}=
\begin{bmatrix}
A+v & B & C & 1\\
\end{bmatrix}
$$

Phép chuyển của $B_i=B_i \cdot v$

$$
\begin{bmatrix}
A & B & C & 1
\end{bmatrix}
\begin{bmatrix}
1 & 0 & 0 & 0\\
0 & v & 0 & 0\\
0 & 0 & 1 & 0\\
0 & 0 & 0 & 1\\
\end{bmatrix}=
\begin{bmatrix}
A & B \cdot v & C & 1\\
\end{bmatrix}
$$

???+ note "[「LibreOJ 6208」Truy vấn trên cây](https://loj.ac/p/6208)"
    Cho một cây có $n$ đỉnh, gốc là đỉnh $1$. Mỗi đỉnh có hai trọng số $k_i, t_i$, giá trị ban đầu đều là $0$.
    
    Cho ba loại thao tác:
    
    1.  Thao tác $\operatorname{Add}( x , d )$: cập nhật tất cả các đỉnh trên đường đi từ $x$ đến gốc theo $k_i\leftarrow k_i + d$
    2.  Thao tác $\operatorname{Mul}( x , d )$: cập nhật tất cả các đỉnh trên đường đi từ $x$ đến gốc theo $t_i\leftarrow t_i + d \times k_i$
    3.  Thao tác $\operatorname{Query}( x )$: hỏi trọng số $t_x$ của đỉnh $x$
    
        $n,~m \leq 100000, ~-10 \leq d \leq 10$

Nếu suy nghĩ trực tiếp, việc đẩy thẻ (lazy propagation) và duy trì thông tin không dễ nghĩ ra. Nhưng ma trận có thể biểu diễn điều này một cách dễ dàng.

$$
\begin{aligned}
\begin{bmatrix}k & t & 1 \end{bmatrix}
\begin{bmatrix}
1 & 0 & 0 \\
0 & 1 & 0 \\
d & 0 & 1
\end{bmatrix}
&=
\begin{bmatrix}k+d & t & 1 \end{bmatrix}\\
\begin{bmatrix}k & t & 1 \end{bmatrix}
\begin{bmatrix}
1 & d & 0 \\
0 & 1 & 0 \\
0 & 0 & 1
\end{bmatrix}
&=
\begin{bmatrix}k & t+d \times k & 1 \end{bmatrix}
\end{aligned}
$$

### Đếm số đường đi có độ dài cố định

???+ note "Mô tả bài toán"
    Cho một đồ thị có hướng bậc $n$, trọng số mỗi cạnh đều là $1$, sau đó cho một số nguyên $k$. Nhiệm vụ của bạn là với mọi cặp đỉnh $(u,v)$, hãy tìm số lượng đường đi từ $u$ đến $v$ có độ dài bằng $k$ (không nhất thiết là đường đi đơn, tức là các đỉnh hoặc cạnh trên đường đi có thể đi qua nhiều lần).

Ta dùng ma trận kề $G$ (đối với cạnh $(u\to v)$ trong đồ thị, gán $G[u,v]=1$, các vị trí còn lại bằng $0$; nếu có đa cạnh thì đặt $G[u,v]$ là số lượng đa cạnh) để biểu diễn đồ thị có hướng này. Thuật toán dưới đây cũng áp dụng được cho trường hợp đồ thị có khuyên (self-loop).

Rõ ràng, ma trận kề này tương ứng với đáp án khi $k=1$.

Giả sử ta đã biết ma trận tạo bởi số lượng đường đi có độ dài $k$, ký hiệu là ma trận $C_k$, và ta muốn tìm $C_{k+1}$. Rõ ràng ta có phương trình chuyển trạng thái DP:

$$
C_{k+1}[i,j] = \sum_{p = 1}^{n} C_k[i,p] \cdot G[p,j]
$$

Ta có thể coi nó như phép toán nhân ma trận, từ đó phép chuyển trên có thể được mô tả là:

$$
C_{k+1} = C_k \cdot G
$$

Khai triển công thức truy hồi này, ta thu được:

$$
C_k = \underbrace{G \cdot G \cdots G}_{k \text{ lần}} = G^k
$$

Để tính lũy thừa ma trận này, ta có thể sử dụng tư tưởng lũy thừa nhanh (lũy thừa nhị phân) để tính kết quả trong độ phức tạp $O(n^3 \log k)$.

### Đường đi ngắn nhất có độ dài cố định

???+ note "Mô tả bài toán"
    Cho bạn một đồ thị có hướng có trọng số gồm $n$ đỉnh và một số nguyên $k$. Với mỗi cặp đỉnh $(u,v)$, hãy tìm độ dài đường đi ngắn nhất từ $u$ đến $v$ chứa đúng $k$ cạnh. (Không nhất thiết là đường đi đơn, tức là các đỉnh hoặc cạnh trên đường đi có thể đi qua nhiều lần)

Ta vẫn xây dựng ma trận kề $G$ của đồ thị này, trong đó $G[i,j]$ biểu thị trọng số cạnh từ $i$ đến $j$. Nếu giữa hai đỉnh $i,j$ không có cạnh nối thì $G[i,j]=\infty$. (Trong trường hợp có đa cạnh thì lấy giá trị nhỏ nhất của trọng số cạnh)

Rõ ràng ma trận trên tương ứng với đáp án của bài toán khi $k=1$. Ta vẫn giả sử đã biết đáp án cho $k$, ký hiệu là ma trận $L_k$. Bây giờ ta muốn tìm đáp án cho $k+1$. Rõ ràng ta có phương trình chuyển:

$$
L_{k+1}[i,j] = \min_{1\le p \le n} \left\{L_k[i,p] + G[p,j]\right\}
$$

Thực tế, ta có thể liên hệ tương tự với phép nhân ma trận: bạn sẽ thấy phép chuyển trên chỉ là đổi phép tính "nhân rồi cộng tổng" trong nhân ma trận thành "cộng rồi lấy giá trị nhỏ nhất", do đó ta định nghĩa phép toán này là $\odot$, tức là:

$$
A \odot B = C~~\Longleftrightarrow~~C[i,j]=\min_{1\le p \le n}\left\{A[i,p] + B[p,j]\right\}
$$

Từ đó thu được:

$$
L_{k+1} = L_k \odot G
$$

Khai triển công thức truy hồi thu được:

$$
L_k = \underbrace{G \odot \ldots \odot G}_{k\text{ lần}} = G^{\odot k}
$$

Ta vẫn có thể dùng phương pháp lũy thừa nhanh ma trận để tính biểu thức trên, vì rõ ràng nó có tính chất kết hợp. Độ phức tạp thời gian là $O(n^3 \log k)$.

### Đếm đường đi / Đường đi ngắn nhất có độ dài giới hạn

Các thuật toán trên chỉ áp dụng cho trường hợp số cạnh cố định; sau khi cải tiến cũng có thể xử lý trường hợp số cạnh nhỏ hơn hoặc bằng $k$. Cụ thể, xét bài toán sau:

???+ note "Mô tả bài toán"
    Cho một đồ thị có hướng bậc $n$, trọng số cạnh là $1$, sau đó cho một số nguyên $k$. Nhiệm vụ của bạn là với mọi cặp đỉnh $(u,v)$, hãy tìm số lượng đường đi từ $u$ đến $v$ có độ dài nhỏ hơn hoặc bằng $k$ (không nhất thiết là đường đi đơn, tức là các đỉnh hoặc cạnh trên đường đi có thể đi qua nhiều lần).

Với mỗi đỉnh $v$, ta tạo thêm một đỉnh ảo $v'$ để ghi nhận đáp án, và thêm vào đồ thị hai cạnh $(v,v')$ và $(v',v')$. Khi đó, đối với cặp đỉnh $(u,v)$, số lượng đường đi từ $u$ đến $v$ có số cạnh nhỏ hơn hoặc bằng $k$ sẽ bằng với số lượng đường đi từ $u$ đến $v'$ có số cạnh đúng bằng $k+1$. Điều này là do với bất kỳ đường đi nào có số cạnh $m(m \le k)$ là $(p_0=u)\to p_1\to p_2 \to \dots \to p_{m-1} \to (p_m=v)$, đều tồn tại duy nhất một đường đi có số cạnh bằng $k+1$ là $(p_0=u)\to p_1 \to p_2 \to \dots \to p_{m-1} \to (p_m=v) \to v'  \to \dots \to v'$ tương ứng một-một với nó.

Đối với bài toán tìm đường đi ngắn nhất có số cạnh nhỏ hơn hoặc bằng $k$, chỉ cần thêm cho mỗi đỉnh một khuyên (self-loop) có trọng số bằng $0$ là được.

## Bài tập

-   [Luogu P1962 Dãy Fibonacci](https://www.luogu.com.cn/problem/P1962), chính là bài tập ví dụ ở trên, cùng đề với POJ3070
-   [Luogu P1349 Dãy Fibonacci tổng quát](https://www.luogu.com.cn/problem/P1349), ma trận $\text{base}$ cần thay đổi một chút
-   [Luogu P1939【Mẫu】Tăng tốc ma trận (Dãy số)](https://www.luogu.com.cn/problem/P1939), ma trận $\text{base}$ trở thành ma trận $3 \times 3$, quá trình suy luận tương tự như trên.

**Một phần nội dung của trang này được dịch từ bài viết [Кратчайшие пути фиксированной длины, количества путей фиксированной длины](http://e-maxx.ru/algo/fixed_length_paths) và bản dịch tiếng Anh của nó [Number of paths of fixed length/Shortest paths of fixed length](https://cp-algorithms.com/graph/fixed_length_paths.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**
