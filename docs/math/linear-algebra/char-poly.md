Phần này về đặc trưng chỉ nghiên cứu ma trận vuông, tức là phép biến đổi tuyến tính tương ứng với ma trận $A$ ánh xạ $n$ vector thành $n$ vector.

Trong các bài toán thực tế, ta thường xuyên cần thực hiện phép biến đổi lặp lại; nếu chỉ dùng mô tả "phép biến đổi tuyến tính tương ứng với ma trận $A$ biến ma trận đơn vị $I$ thành $A$" thì sẽ rất trừu tượng. Khi đó, cách tốt nhất là tìm "điểm bất động", tức là phần không thay đổi trong phép biến đổi.

Tuy nhiên, trên thực tế, phép biến đổi tuyến tính tương ứng với ma trận $A$ rất có thể không có điểm bất động, nên ta đành lùi một bước để tìm những phần cùng phương hoặc tương tự như biến dạng đơn giản.

## Trị riêng và vector riêng

Dưới tác dụng của phép biến đổi tuyến tính tương ứng với ma trận $A$, phương của một số vector không thay đổi mà chỉ bị co giãn.

Giả sử $V$ là không gian tuyến tính trên trường $F$, $T$ là một phép biến đổi tuyến tính trên $V$. Nếu tồn tại $\lambda \in F$ và **vector khác không** $\xi \in V$ sao cho:

$$
T\xi=\lambda\xi
$$

thì $\lambda$ được gọi là một **trị riêng** của $T$, còn $\xi$ được gọi là một **vector riêng ứng với trị riêng $\lambda$** của $T$.

Các vector riêng nằm trên cùng một đường thẳng sẽ giữ nguyên phương dưới tác dụng của phép biến đổi tuyến tính (bị nén về không cũng được coi là không đổi phương). Vector riêng không phải là duy nhất; mọi vector cùng phương với một vector riêng đều là vector riêng, nhưng theo quy ước vector không không phải là vector riêng, vì một vector có phương tự nhiên phải là vector khác không. Trị riêng của một vector riêng chính là hệ số co giãn của nó.

Trong ứng dụng thực tế, thông thường đối với các vector riêng có cùng trị riêng, người ta sẽ chọn một tập hợp cơ sở làm đại diện cho tất cả chúng.

Giả sử $\alpha_1,\alpha_2,\cdots,\alpha_n$ là một cơ sở của $V$, ma trận của $T$ dưới cơ sở này là $A$, tức là:

$$
T(\alpha_1,\alpha_2,\cdots,\alpha_n)=(\alpha_1,\alpha_2,\cdots,\alpha_n)A
$$

Giả sử $\lambda_0$ là một trị riêng của $T$, $\xi$ là một vector riêng của $T$ ứng với trị riêng $\lambda_0$, và có vector khác không $X$ thỏa mãn:

$$
\xi=(\alpha_1,\alpha_2,\cdots,\alpha_n)X
$$

Khi đó ta có:

$$
T\xi=\lambda_0\xi
$$

$$
T(\alpha_1,\alpha_2,\cdots,\alpha_n)X=\lambda_0(\alpha_1,\alpha_2,\cdots,\alpha_n)X
$$

$$
(\alpha_1,\alpha_2,\cdots,\alpha_n)AX=\lambda_0(\alpha_1,\alpha_2,\cdots,\alpha_n)X
$$

$$
AX=\lambda_0X
$$

$$
(A-\lambda_0I)X=0
$$

Do đó định thức tương ứng cũng bằng $0$.

## Đa thức đặc trưng

Xét một ma trận $A$ kích thước $n\times n$, trong đó $n\geq 0\land n\in\mathbb{Z}$. Đặt $\lambda$ là một tham số, ma trận $\lambda I-A$ được gọi là **ma trận đặc trưng** của $A$.

Định thức của ma trận đặc trưng được gọi là **đa thức đặc trưng** của $A$, khi khai triển sẽ là một đa thức bậc $n$ có các nghiệm là trị riêng của $A$, ký hiệu là $p_A(\lambda)$:

$$
p_A(\lambda)=\det(\lambda I_n-A)=\begin{vmatrix}
\lambda-a_{11} & -a_{12} &  \cdots & -a_{1n} \\
-a_{21} & \lambda-a_{22} &  \cdots & -a_{2n} \\
\vdots & \vdots &  & \vdots  \\
-a_{n1} & -a_{n2} &  \cdots & \lambda-a_{nn} \\
\end{vmatrix}
$$

Trong đó $I_n$ là ma trận đơn vị kích thước $n\times n$. Một số tài liệu định nghĩa là $p_A(\lambda)=\det(A-\lambda I_n)$, chỉ khác với định nghĩa của chúng ta một dấu $(-1)^n$; nhưng theo định nghĩa trong bài viết này, $p_A(\lambda)$ luôn là đa thức monic (hệ số cao nhất bằng $1$), còn định nghĩa kia chỉ là đa thức monic khi $n$ chẵn. Cần lưu ý rằng định thức của ma trận $0\times 0$ bằng $1$ là được định nghĩa tốt.

Vector nghiệm khác không $X$ tương ứng với $(\lambda_0 I-A)X=0$ được gọi là vector riêng của $A$ ứng với $\lambda_0$.

Phép biến đổi tuyến tính $T$ có trị riêng $\lambda_0$ tương đương với việc ma trận $A$ có trị riêng $\lambda_0$.

Phép biến đổi tuyến tính $T$ có vector riêng $\xi$ tương đương với việc ma trận $A$ có vector riêng $X$, trong đó:

$$
\xi=(\alpha_1,\cdots,\alpha_n)X
$$

Theo Định lý cơ bản của Đại số, đa thức đặc trưng có thể phân tích thành:

$$
f(\lambda)=|\lambda I-A|={(\lambda-\lambda_1)}^{d_1}\cdots{(\lambda-\lambda_m)}^{d_m}
$$

Ta gọi $d_i$ là **bội đại số** của trị riêng $\lambda_i$. Tổng tất cả các bội đại số bằng số chiều $n$ của không gian.

### Tìm toàn bộ trị riêng và vector riêng của ma trận

Gồm các bước sau:

-   Tính định thức $|\lambda I-A|$.
-   Tìm tất cả các nghiệm của đa thức $f(\lambda)=|\lambda I-A|$ trong trường $F$, đó chính là các trị riêng của $A$.
-   Với mỗi trị riêng $\lambda$ của $A$, giải hệ phương trình tuyến tính thuần nhất $(\lambda I-A)X=0$, tìm một hệ nghiệm cơ bản $X_1,\cdots,X_t$ của nó, khi đó toàn bộ vector riêng của $A$ ứng với $\lambda$ là:

$$
k_1X_1+k_2X_2+\cdots+k_tX_t
$$

Trong biểu thức này, các hệ số $k_i$ không đồng thời bằng không.

-   Các vector riêng của phép biến đổi tuyến tính $T$ ứng với $\lambda$ là:

$$
\xi_i=(\alpha_1,\cdots,\alpha_n)X_i
$$

Do đó, toàn bộ vector riêng ứng với $\lambda$ là:

$$
k_1\xi_1+k_2\xi_2+\cdots+k_t\xi_t
$$

Trong biểu thức này, các hệ số $k_i$ không đồng thời bằng không.

Sự tồn tại của trị riêng và vector riêng phụ thuộc vào trường mà $V$ được xét trên đó.

## Phép biến đổi đồng dạng

### Dẫn nhập

Nếu ma trận $A$ kích thước $n\times n$ là ma trận tam giác trên như

$$
A=
\begin{bmatrix}
a_{1,1}&a_{1,2}&\cdots &a_{1,n}\\
&a_{2,2}&\cdots &a_{2,n}\\
&&\ddots &\vdots \\
&&&a_{n,n}
\end{bmatrix}
$$

thì

$$
\begin{aligned}
p_A(x)&=\det(xI_n-A)\\
&=
\begin{vmatrix}
x-a_{1,1}&-a_{1,2}&\cdots &-a_{1,n}\\
&x-a_{2,2}&\cdots &-a_{2,n}\\
&&\ddots &\vdots \\
&&&x-a_{n,n}
\end{vmatrix}
\\
&=\prod_{i=1}^n(x-a_{i,i})
\end{aligned}
$$

Ta có thể dễ dàng tính được; đối với ma trận tam giác dưới cũng tương tự. Nhưng nếu $A$ không thuộc hai dạng ma trận này, thì cần sử dụng phép biến đổi đồng dạng để đưa ma trận về dạng dễ tính đa thức đặc trưng.

### Định nghĩa

Đối với hai ma trận $A$ và $B$ kích thước $n\times n$, khi tồn tại ma trận khả nghịch $P$ kích thước $n\times n$ thỏa mãn

$$
B=P^{-1}AP
$$

thì hai ma trận $A$ và $B$ đồng dạng, gọi phép biến đổi $A\mapsto P^{-1}AP$ là phép biến đổi đồng dạng. Hơn nữa $A$ và $P^{-1}AP$ có cùng đa thức đặc trưng.

Xét

$$
\begin{aligned}
\det(xI_n-P^{-1}AP)&=\det(xP^{-1}I_nP-P^{-1}AP)\\
&=\det(P^{-1}xI_nP-P^{-1}AP)\\
&=\det(P^{-1})\cdot \det(P)\cdot \det(xI_n-A)\\
&=\det(xI_n-A)\\
&=p_A(x)
\end{aligned}
$$

Điều phải chứng minh, đối với $A\mapsto PAP^{-1}$ cũng tương tự. Ngoài ra $p_A(0)=(-1)^n\cdot \det(A)$, vì $p_A(0)=\det(-1\cdot I_nA)=\det(-1\cdot I_n)\cdot \det(A)$ nên $\det(A)=\det(P^{-1}AP)$.

Định lý: Hai ma trận đồng dạng có cùng đa thức đặc trưng và trị riêng, điều ngược lại không đúng.

Định lý cho thấy đa thức đặc trưng của ma trận của một phép biến đổi tuyến tính không phụ thuộc vào việc chọn cơ sở, mà được quyết định trực tiếp bởi phép biến đổi tuyến tính đó, do vậy có thể gọi nó là đa thức đặc trưng của phép biến đổi tuyến tính.

Đa thức đặc trưng $f(\lambda)=|\lambda I-A|$ của ma trận $A$ là một đa thức monic. Theo định lý Viète, hệ số bậc $n-1$ của nó là:

$$
-(\lambda_1+\cdots+\lambda_n)=-(a_{11}+\cdots+a_{nn})=-tr A
$$

Trong đó $tr A$ được gọi là vết (trace) của $A$, là tổng các phần tử trên đường chéo chính của $A$.

Theo định lý Viète, hệ số tự do của đa thức đặc trưng là:

$$
{(-1)}^n|A|={(-1)}^n(\lambda_1\cdots\lambda_n)
$$

Định lý: Hai ma trận đồng dạng có cùng vết.

### Công thức giao hoán

Định lý: Bất kể ma trận $A$ và ma trận $B$ có phải ma trận vuông hay không, chỉ cần phép nhân thực hiện được, thì vết của ma trận $AB$ bằng vết của ma trận $BA$.

Một cách chứng minh là khai triển trực tiếp, suy ra điều phải chứng minh. Một cách chứng minh khác sử dụng công thức giao hoán.

Định lý: Giả sử $A$ là ma trận $m$ hàng $n$ cột, $B$ là ma trận $n$ hàng $m$ cột, khi đó:

$$
\lambda^n|\lambda I_m-AB|=\lambda^m|\lambda I_n-BA|
$$

Công thức này cho thấy $AB$ và $BA$ có cùng các trị riêng khác không.

### Bổ đề Schur

Mọi ma trận cấp $n$ bất kỳ $A$ đều đồng dạng với một ma trận tam giác trên, tức là tồn tại ma trận hạng đầy đủ $P$ sao cho $P^{-1}AP$ là ma trận tam giác trên, có các phần tử trên đường chéo chính là toàn bộ các trị riêng của $A$.

Hệ quả: Giả sử $n$ trị riêng của $A$ là $\lambda_1,\cdots,\lambda_n$, $\phi(x)$ là một đa thức bất kỳ, thì $n$ trị riêng của đa thức ma trận $\phi(A)$ là:

$$
\phi(\lambda_1),\cdots,\phi(\lambda_n)
$$

Đặc biệt, các trị riêng của $kA$ là $k\lambda_1,\cdots,k\lambda_n$, các trị riêng của $A^m$ là ${\lambda_1}^m,\cdots,{\lambda_n}^m$.

### Sử dụng khử Gauss để thực hiện phép biến đổi đồng dạng

Có thể thực hiện khử Gauss trên ma trận $B$ kích thước $n\times n$, với thao tác cơ bản là phép biến đổi sơ cấp theo hàng.

Sau khi áp dụng thao tác trên cho ma trận (nhân bên trái với ma trận sơ cấp) rồi nhân bên phải với ma trận nghịch đảo của nó chính là phép biến đổi đồng dạng; nhân bên trái là phép biến đổi hàng, dễ thấy nhân bên phải chính là phép biến đổi cột.

Nếu có thể đưa ma trận về dạng tam giác trên hoặc tam giác dưới thông qua phép biến đổi đồng dạng, thì có thể dễ dàng tính được đa thức đặc trưng của nó. Nhưng nếu áp dụng phép biến đổi $A\mapsto T_{ij}(k)AT_{ij}(-k)$ cho các phần tử trên đường chéo chính, thì sau khi đã khử phần tử ở hàng $i$ cột $j$ về $0$ bằng $A\mapsto T_{ij}(k)A$, việc nhân bên phải với $T_{ij}(-k)$ — tức là cộng $-k$ lần cột thứ $i$ của $A$ vào cột thứ $j$ — có thể làm cho các phần tử đã khử về $0$ trước đó trở nên khác không, dẫn đến việc không thể đưa ma trận về dạng tam giác trên hoặc tam giác dưới.

Phần sau sẽ chỉ ra rằng sau khi áp dụng phép biến đổi cho các phần tử trên đường chéo dưới (subdiagonal), ma trận thu được vẫn có thể tính đa thức đặc trưng một cách dễ dàng.

### Ma trận Hessenberg trên

Với $n\gt 2$, ma trận có dạng

$$
H=
\begin{bmatrix}
\alpha_{1}&h_{12}&\dots&\dots&h_{1n}\\
\beta_{2}&\alpha_{2}&h_{23}&\dots &\vdots \\
&\ddots &\ddots & \ddots &\vdots \\
& &\ddots &\ddots & h_{(n-1)n}\\
&&& \beta_{n}& \alpha_{n}
\end{bmatrix}
$$

được gọi là ma trận Hessenberg trên, trong đó $\beta$ là đường chéo dưới (ngay dưới đường chéo chính).

Chúng ta sử dụng phép biến đổi đồng dạng để khử các phần tử bên dưới đường chéo dưới này về $0$, khi đó sẽ thu được ma trận Hessenberg trên, và việc tính đa thức đặc trưng của một ma trận Hessenberg trên $n\times n$ có thể hoàn thành trong thời gian $O(n^3)$.

Ký hiệu $H_i$ là ma trận chỉ giữ lại $i$ hàng đầu tiên và $i$ cột đầu tiên của $H$, ký hiệu $p_i(x)=\det(xI_i-H_i)$, khi đó

$$
H_0=
\begin{bmatrix}
\end{bmatrix},\quad
p_0(x)=1
$$

$$
H_1=
\begin{bmatrix}
\alpha_1
\end{bmatrix},\quad
p_1(x)=\det(x I_1-H_1)=x -\alpha_1
$$

$$
H_2=
\begin{bmatrix}
\alpha_1&h_{12}\\
\beta_2&\alpha_2
\end{bmatrix},\quad
p_2(x)=\det(xI_2-H_2)=(x-\alpha_2)p_1(x)-\beta_2h_{12}p_0(x)
$$

Khi tính định thức, ta thường chọn khai triển theo định thức con của hàng hoặc cột có nhiều số không nhất; định thức con chính là ma trận sau khi xóa bỏ hàng và cột chứa phần tử đang chọn. Ở đây chọn khai triển theo hàng cuối cùng, ta có

$$
\begin{aligned}
p_3(x)&=
\det(xI_3-H_3)\\
&=\begin{vmatrix}
x-\alpha_1&-h_{12}&-h_{13}\\
-\beta_2&x-\alpha_2&-h_{23}\\
&-\beta_3&x-\alpha_3
\end{vmatrix}\\
&=(x-\alpha_3)\cdot (-1)^{3+3}p_2(x)-\beta_3\cdot (-1)^{3+2}
\begin{vmatrix}
x-\alpha_1&-h_{13}\\
-\beta_2&-h_{23}
\end{vmatrix}\\
&=(x-\alpha_3)p_2(x)-\beta_3(h_{23}p_1(x)+\beta_2h_{13}p_0(x))
\end{aligned}
$$

Quan sát và quy nạp, với $2\leq i\leq n$ ta có

$$
p_i(x)=(x-\alpha_i)p_{i-1}(x)-
\sum_{m=1}^{i-1}h_{i-m,i}
\left(
\prod_{j=i-m+1}^{i}\beta_j
\right)
p_{i-m-1}(x)
$$

Đến đây đã hoàn thành toàn bộ thuật toán, thuật toán này thường được gọi là thuật toán Hessenberg.

## Định lý Cayley–Hamilton

Đối với mọi ma trận cấp $n$ bất kỳ $A$, có đa thức đặc trưng là $f(\lambda)=|\lambda I-A|$, thì tất yếu có $f(A)=0$.

Đối với phép biến đổi tuyến tính $T$ cũng có kết quả tương ứng: nếu $f(\lambda)$ là đa thức đặc trưng của $T$, thì $f(T)$ là phép biến đổi không.

Từ định lý này có thể thấy, với mọi ma trận $A$ bất kỳ, tất yếu tồn tại đa thức có thể triệt tiêu nó.

## Đa thức tối tiểu

Giả sử $V$ là một không gian vector $n$ chiều; vì ma trận tương ứng với phép biến đổi tuyến tính có $n^2$ phần tử, nên mọi phép biến đổi tuyến tính tạo thành một không gian tuyến tính $n^2$ chiều.

Đối với một phép biến đổi tuyến tính cụ thể $T$, từ tác dụng $0$ lần đến tác dụng $n^2$ lần, có tổng cộng $n^2+1$ phép biến đổi tuyến tính, các ma trận tương ứng với chúng nhất định phụ thuộc tuyến tính. Do đó tồn tại đa thức khác không $f$ sao cho $f(T)$ là phép biến đổi không, ta nói phép biến đổi $T$ thỏa mãn đa thức $f$. Trong tất cả các đa thức $f$ mà $T$ thỏa mãn, tồn tại đa thức có bậc thấp nhất.

Đa thức monic có bậc nhỏ nhất có thể triệt tiêu ma trận $A$ được gọi là đa thức tối tiểu của $A$, ký hiệu là $m_A(\lambda)$.

Theo thuật toán chia lấy dư đa thức (thuật toán Euclid), đa thức tối tiểu là duy nhất và chia hết mọi đa thức triệt tiêu $A$. Đặc biệt, đa thức tối tiểu chia hết đa thức đặc trưng.

Định lý: Nếu không tính bội, đa thức đặc trưng $f(\lambda)$ và đa thức tối tiểu $m_A(\lambda)$ của ma trận $A$ có cùng tập nghiệm.

Định lý: Các vector riêng của ma trận $A$ ứng với các trị riêng phân biệt thì độc lập tuyến tính.

## Ứng dụng

Trong tin học, chúng ta thường xét các ma trận trên $(\mathbb{Z}/m\mathbb{Z})^{n\times n}$. Thông thường $m$ là số nguyên tố, việc thực hiện phép biến đổi đồng dạng nêu trên rất đơn giản; khi $m$ là hợp số, có thể cân nhắc cài đặt bằng phương pháp tương tự thuật toán Euclid.

??? note "Cài đặt"
    ```cpp
    #include <cassert>
    #include <iostream>
    #include <random>
    #include <vector>
    
    using Matrix = std::vector<std::vector<int>>;
    using i64 = int64_t;
    
    Matrix to_upper_Hessenberg(const Matrix &M, int mod) {
      Matrix H(M);
      int n = H.size();
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          if ((H[i][j] %= mod) < 0) H[i][j] += mod;
        }
      }
      for (int i = 0; i < n - 1; ++i) {
        int pivot = i + 1;
        for (; pivot < n; ++pivot) {
          if (H[pivot][i] != 0) break;
        }
        if (pivot == n) continue;
        if (pivot != i + 1) {
          for (int j = i; j < n; ++j) std::swap(H[i + 1][j], H[pivot][j]);
          for (int j = 0; j < n; ++j) std::swap(H[j][i + 1], H[j][pivot]);
        }
        for (int j = i + 2; j < n; ++j) {
          for (;;) {
            if (H[j][i] == 0) break;
            if (H[i + 1][i] == 0) {
              for (int k = i; k < n; ++k) std::swap(H[i + 1][k], H[j][k]);
              for (int k = 0; k < n; ++k) std::swap(H[k][i + 1], H[k][j]);
              break;
            }
            if (H[j][i] >= H[i + 1][i]) {
              int q = H[j][i] / H[i + 1][i], mq = mod - q;
              for (int k = i; k < n; ++k)
                H[j][k] = (H[j][k] + i64(mq) * H[i + 1][k]) % mod;
              for (int k = 0; k < n; ++k)
                H[k][i + 1] = (H[k][i + 1] + i64(q) * H[k][j]) % mod;
            } else {
              int q = H[i + 1][i] / H[j][i], mq = mod - q;
              for (int k = i; k < n; ++k)
                H[i + 1][k] = (H[i + 1][k] + i64(mq) * H[j][k]) % mod;
              for (int k = 0; k < n; ++k)
                H[k][j] = (H[k][j] + i64(q) * H[k][i + 1]) % mod;
            }
          }
        }
      }
      return H;
    }
    
    std::vector<int> get_charpoly(const Matrix &M, int mod) {
      Matrix H(to_upper_Hessenberg(M, mod));
      int n = H.size();
      std::vector<std::vector<int>> p(n + 1);
      p[0] = {1 % mod};
      for (int i = 1; i <= n; ++i) {
        const std::vector<int> &pi_1 = p[i - 1];
        std::vector<int> &pi = p[i];
        pi.resize(i + 1, 0);
        int v = mod - H[i - 1][i - 1];
        if (v == mod) v -= mod;
        for (int j = 0; j < i; ++j) {
          pi[j] = (pi[j] + i64(v) * pi_1[j]) % mod;
          if ((pi[j + 1] += pi_1[j]) >= mod) pi[j + 1] -= mod;
        }
        int t = 1;
        for (int j = 1; j < i; ++j) {
          t = i64(t) * H[i - j][i - j - 1] % mod;
          int prod = i64(t) * H[i - j - 1][i - 1] % mod;
          if (prod == 0) continue;
          prod = mod - prod;
          for (int k = 0; k <= i - j - 1; ++k)
            pi[k] = (pi[k] + i64(prod) * p[i - j - 1][k]) % mod;
        }
      }
      return p[n];
    }
    
    bool verify(const Matrix &M, const std::vector<int> &charpoly, int mod) {
      if (mod == 1) return true;
      int n = M.size();
      std::vector<int> randvec(n), sum(n, 0);
      std::mt19937 gen(std::random_device{}());
      std::uniform_int_distribution<int> dis(1, mod - 1);
      for (int i = 0; i < n; ++i) randvec[i] = dis(gen);
      for (int i = 0; i <= n; ++i) {
        int v = charpoly[i];
        for (int j = 0; j < n; ++j) sum[j] = (sum[j] + i64(v) * randvec[j]) % mod;
        std::vector<int> prod(n, 0);
        for (int j = 0; j < n; ++j) {
          for (int k = 0; k < n; ++k) {
            prod[j] = (prod[j] + i64(M[j][k]) * randvec[k]) % mod;
          }
        }
        randvec.swap(prod);
      }
      for (int i = 0; i < n; ++i)
        if (sum[i] != 0) return false;
      return true;
    }
    
    int main() {
      std::ios::sync_with_stdio(false);
      std::cin.tie(nullptr);
      int n, mod;
      std::cin >> n >> mod;
      Matrix M(n, std::vector<int>(n));
      for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) std::cin >> M[i][j];
      std::vector<int> charpoly(get_charpoly(M, mod));
      for (int i = 0; i <= n; ++i) std::cout << charpoly[i] << ' ';
      assert(verify(M, charpoly, mod));
      return 0;
    }
    ```

Thuật toán Hessenberg nêu trên không có tính ổn định số, vì vậy đối với ma trận trên $\mathbb{R}^{n\times n}$ trước khi sử dụng cần có các thuật toán khác để điều chỉnh hoặc chuyển sang dùng thuật toán khác có tính ổn định số.

Chúng ta có thể liên hệ đa thức đặc trưng với truy hồi tuyến tính thuần nhất hệ số hằng, đồng thời cũng có thể kết hợp định lý Cayley–Hamilton và phép lấy dư đa thức để tăng tốc thuật toán tính lũy thừa ma trận trên một số trường.

Định lý Cayley–Hamilton chỉ ra rằng

$$
\begin{aligned}
p_A(A)&=A^n+c_1A^{n-1}+\cdots +c_{n-1}A+c_nI\\
&=O
\end{aligned}
$$

Trong đó $O$ là ma trận không kích thước $n\times n$, $A\in\mathbb{C}^{n\times n}$ và $p_A(x)=x^n+\sum_{i=1}^nc_ix^{n-i}\in\mathbb{C}[x]$ là đa thức đặc trưng của $A$.

Nếu chúng ta cần tính $A^K$ với $K$ khá lớn, thì có thể tính $f(x)=x^K\bmod{p_A(x)}$ rồi sử dụng $f(A)=A^K$.

Mà hiển nhiên $\deg(f(x))\lt n$. Ta đặt $f(x)=\sum_{i=0}^{n-1}f_ix^i$ và $n=km$, khi đó

$$
\begin{aligned}
f_{km-1}x^{km-1}+\cdots +f_1x+f_0&=(\cdots (f_{km-1}x^{k-1}+\cdots +f_{k(m-1)})x^k\\
&+f_{k(m-1)-1}x^{k-1}+\cdots +f_{k(m-2)})x^k\\
&+\cdots\\
&+f_{k-1}x^{k-1}+\cdots +f_1x+f_0
\end{aligned}
$$

Đặt $k=\sqrt{n}$, có thể thấy việc tính $f(A)$ cần khoảng $O(\sqrt{n})$ phép nhân ma trận với ma trận.

## Tài liệu tham khảo

-   Rizwana Rehman, Ilse C.F. Ipsen.[La Budde’s Method for Computing Characteristic Polynomials](https://ipsen.math.ncsu.edu/ps/charpoly3.pdf).
-   Marshall Law.[Computing Characteristic Polynomials of Matrices of Structured Polynomials](http://summit.sfu.ca/system/files/iritems1/17301/etd10125_.pdf).
-   Mike Paterson.[On the Number of Nonscalar Multiplications Necessary to Evaluate Polynomials](https://epubs.siam.org/doi/10.1137/0202007).
