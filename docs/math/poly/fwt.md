author: Xeonacid, nocriz, ZnPdCo

## Giới thiệu

Biến đổi Walsh (Walsh Transform)[^note1] là một phương pháp thay thế cho phép biến đổi Fourier rời rạc trong phân tích phổ, được ứng dụng rộng rãi trong xử lý tín hiệu. FFT sử dụng kiểu `double`, nhưng phép biến đổi Walsh phân tách tín hiệu thành các sóng vuông ở các tần số dao động khác nhau, do đó tất cả các hệ số đều là số nguyên có giá trị tuyệt đối bằng nhau. Điều này giúp không cần thực hiện phép nhân số thực dấu phẩy động, làm tăng tốc độ tính toán.

Vì vậy, tư tưởng cốt lõi của FWT và FFT là giống nhau, đều là phép biến đổi trên mảng. Ta ký hiệu kết quả thu được sau khi thực hiện biến đổi Walsh nhanh trên mảng $A$ là $FWT[A]$.

Tư tưởng cốt lõi của FWT như sau:

Ta cần một dãy mới $C$, thu được từ dãy $A$ và dãy $B$ thông qua một quy tắc tính toán nào đó, tức là $C = A \cdot B$;

Đầu tiên ta tính thuận để thu được dãy $FWT[A], FWT[B]$, sau đó dựa vào $FWT[C]=FWT[A] \cdot FWT[B]$ để tính $FWT[C]$ trong độ phức tạp thời gian $O(n)$, trong đó $\cdot$ là phép nhân từng vị trí tương ứng của hai dãy;

Sau đó thực hiện phép toán ngược để thu được dãy $C$ ban đầu. Độ phức tạp thời gian là $O(n \log{n})$.

Trong lập trình thi đấu, FWT là phương pháp dùng để giải quyết bài toán tích chập phép toán bit trên chỉ số.

Công thức: $C_{i} = \sum_{i=j \oplus k}A_{j} B_{k}$

(trong đó $\oplus$ là một phép toán bit hai ngôi nào đó)

Dưới đây ta lấy $\cup$ (OR theo bit), $\cap$ (AND theo bit) và $\oplus$ (XOR theo bit) làm ví dụ.

## Các phép toán của FWT

### Phép toán OR

Nếu có $k=i\cup j$, thì tập hợp các vị trí bit $1$ trong biểu diễn nhị phân của $i$ và tập hợp các vị trí bit $1$ trong biểu diễn nhị phân của $j$ chắc chắn là tập con của tập hợp các vị trí bit $1$ trong biểu diễn nhị phân của $k$.

Bây giờ để có được $FWT[C] = FWT[A] \cdot FWT[B]$, ta cần xây dựng quy tắc cho FWT này.

Theo định nghĩa, hiển nhiên ta có thể xây dựng $FWT[A]_i = A'_i = \sum_{i=i\cup j}A_{j}$, để biểu thị các $j$ thỏa mãn tập bit $1$ trong biểu diễn nhị phân là tập con của $i$.

Khi đó ta có:

$$
\begin{aligned}
FWT[A]_i\cdot FWT[B]_i&=\left(\sum_{i\cup j=i} A_j\right)\left(\sum_{i\cup k=i} B_k\right) \\
&=\sum_{i\cup j=i}\sum_{i\cup k=i}A_jB_k \\
&=\sum_{i\cup(j\cup k)=i}A_jB_k \\
&= FWT[C]_i
\end{aligned}
$$

Tiếp theo ta xem làm thế nào để tính $FWT[A]$.

Đầu tiên chắc chắn không thể duyệt trâu được vì độ phức tạp là $O(n^2)$. Vì không thể duyệt toàn bộ, ta nghĩ đến chia để trị.

Ta chia đôi toàn bộ đoạn, thực chất sau khi chia đôi đoạn, nếu viết chỉ số dưới dạng nhị phân sẽ thấy có quy luật.

Ta gọi $A_0$ là nửa đầu của $A$, $A_1$ là nửa sau của đoạn, khi đó $A_0$ có bit cao nhất của chỉ số lớn nhất trong $A$ bằng $0$, tập con của nó chính là tập con của bản thân nó (vì bit cao nhất bằng $0$), nhưng $A_1$ có bit cao nhất là $1$, tập con thỏa mãn điều kiện của nó không chỉ có bản thân nó, mà còn bao gồm cả tập con có bit cao nhất bằng $0$, tức là

$$
FWT[A] = merge(FWT[A_0], FWT[A_0] + FWT[A_1])
$$

Trong đó `merge` biểu thị việc ghép hai mảng lại với nhau giống như nối chuỗi, $+$ là phép cộng thông thường, biểu thị cộng các vị trí nhị phân tương ứng.

Như vậy thông qua việc chia đôi, ta có thể hoàn thành việc ghép trong $O(\log{n})$ tầng, mỗi lần ghép thực hiện một phép toán, tức là thu được $FWT[A]$ trong độ phức tạp thời gian $O(n\log{n})$.

Tiếp theo là phép biến đổi ngược, thực ra biến đổi ngược rất đơn giản, vì đã biết tập con của bản thân $A_0$ là chính nó ($A_0 = FWT[A_0]$), tập con của $A_1$ là $FWT[A_0] + FWT[A_1]$, nên có thể dễ dàng suy ra công thức truy hồi của phép biến đổi ngược:

$$
UFWT[A'] = merge(UFWT[A_0'], UFWT[A_1'] - UFWT[A_0'])
$$

Dưới đây là cài đặt code. Dễ thấy phép biến đổi thuận và biến đổi ngược có thể gộp thành một hàm, khi biến đổi thuận thì $\text{type}=1$, khi biến đổi ngược thì $\text{type}=-1$.

???+ note "Cài đặt"
    ```cpp
    void Or(ll *a, ll type) {  // Cài đặt lặp, hằng số nhỏ hơn
      for (ll x = 2; x <= n; x <<= 1) {
        ll k = x >> 1;
        for (ll i = 0; i < n; i += x) {
          for (ll j = 0; j < k; j++) {
            (a[i + j + k] += a[i + j] * type) %= P;
          }
        }
      }
    }
    ```

### Phép toán AND

Tương tự như phép toán OR, đối với phép toán AND ta có thể thu được kết luận tương tự:

$$
FWT[A] = merge(FWT[A_0] + FWT[A_1], FWT[A_1])
$$

$$
UFWT[A'] = merge(UFWT[A_0'] - UFWT[A_1'], UFWT[A_1'])
$$

Dưới đây là cài đặt code. Khi biến đổi thuận $\text{type}=1$, khi biến đổi ngược $\text{type}=-1$.

???+ note "Cài đặt"
    ```cpp
    void And(ll *a, ll type) {
      for (ll x = 2; x <= n; x <<= 1) {
        ll k = x >> 1;
        for (ll i = 0; i < n; i += x) {
          for (ll j = 0; j < k; j++) {
            (a[i + j] += a[i + j + k] * type) %= P;
          }
        }
      }
    }
    ```

### Phép toán XOR

Tích chập XOR dựa trên nguyên lý sau:

Nếu ta đặt $x\circ y$ biểu thị tính chẵn lẻ của số lượng bit $1$ trong $x\cap y$, tức là $x\circ y=\text{popcnt}(x\cap y)\bmod 2$, thì dễ dàng có $(x\circ y)\oplus (x\circ z)=x\circ(y\oplus z)$.

Phép tính đối với $FWT[A]$ thực ra cũng rất dễ thu được.

Đặt $FWT[A]_i=\sum_{i\circ j=0}A_j-\sum_{i\circ j=1}A_j$. Hãy chứng minh tính đúng đắn của $FWT[C] = FWT[A] \cdot FWT[B]$:

$$
\begin{aligned}
FWT[A]_iFWT[B]_i&=\left(\sum_{i\circ j=0}A_j-\sum_{i\circ j=1}A_j\right)\left(\sum_{i\circ k=0}B_k-\sum_{i\circ k=1}B_k\right) \\
&=\left(\sum_{i\circ j=0}A_j\sum_{i\circ k=0}B_k+\sum_{i\circ j=1}A_j\sum_{i\circ k=1}B_k\right)-\left(\sum_{i\circ j=0}A_j\sum_{i\circ k=1}B_k+\sum_{i\circ j=1}A_j\sum_{i\circ k=0}B_k\right) \\
&=\sum_{(j\oplus k)\circ i=0}A_jB_k-\sum_{(j\oplus k)\circ i=1}A_jB_k \\
&=FWT[C]_i
\end{aligned}
$$

Hãy xem làm thế nào để tính nhanh giá trị của $A, B$, vẫn là chia để trị:

Đối với dãy con $FWT[A_0]$ mà $i$ có bit hiện tại bằng $0$, khi thực hiện phép toán $\circ$ thấy rằng nó tính với $0$ hay tính với $1$ kết quả đều không đổi (vì $0\cap 0=0,0\cap1=0$), do đó trong $FWT[A]=\sum_{i\circ j=0}A_j-\sum_{i\circ j=1}A_j$ có $\sum_{i\circ j=1}A_j=0$.

Đối với dãy con $A_1$ mà $i$ có bit hiện tại bằng $1$, khi thực hiện phép toán $\circ$ thấy rằng nó tính với $0$ cho kết quả là $0$, tính với $1$ cho kết quả là $1$ (vì $1\cap 0=0,1\cap1=1$).

Tổng hợp lại, ta có:

$$
FWT[A]=merge((FWT[A_0]+FWT[A_1])-0, FWT[A_0]-FWT[A_1])
$$

Tức là:

$$
FWT[A] = merge(FWT[A_0] + FWT[A_1], FWT[A_0] - FWT[A_1])
$$

Dễ dàng suy ra biến đổi ngược:

$$
UFWT[A'] = merge(\frac{UFWT[A_0'] + UFWT[A_1']}{2}, \frac{UFWT[A_0'] - UFWT[A_1']}{2})
$$

Dưới đây là code, khi biến đổi thuận $\text{type}=1$, khi biến đổi ngược $\text{type}=\frac{1}{2}$.

???+ note "Cài đặt"
    ```cpp
    void Xor(ll *a, ll type) {
      for (ll x = 2; x <= n; x <<= 1) {
        ll k = x >> 1;
        for (ll i = 0; i < n; i += x) {
          for (ll j = 0; j < k; j++) {
            (a[i + j] += a[i + j + k]) %= P;
            (a[i + j + k] = a[i + j] - a[i + j + k] * 2) %= P;
            (a[i + j] *= type) %= P;
            (a[i + j + k] *= type) %= P;
          }
        }
      }
    }
    ```

### Phép toán XNOR

Tương tự phép toán XOR, ta đưa ra công thức:

$FWT[A]_{i} = \sum_{C_1}A_{j} - \sum_{C_2}A_{j}$ ($C_1$ biểu thị số lượng vị trí bit cùng bằng $0$ trong biểu diễn nhị phân của $i$ và $j$ là số chẵn, $C_2$ biểu thị số lượng vị trí đó là số lẻ)

$$
FWT[A] = merge(FWT[A_1] - FWT[A_0], FWT[A_1] + FWT[A_0])
$$

$$
UFWT[A'] = merge(\frac{UFWT[A_1'] - UFWT[A_0']}{2}, \frac{UFWT[A_1'] + UFWT[A_0']}{2})
$$

## FWT dưới một góc nhìn khác

Ta đặt $c(i,j)$ là hệ số đóng góp của $A_j$ vào $FWT[A]_i$. Ta có thể mô tả lại quá trình biến đổi FWT:

$$
FWT[A]_i = \sum_{j=0}^{n-1} c(i,j) A_j
$$

Vì có:

$$
FWT[A]_i\cdot FWT[B]_i=FWT[C]_i
$$

Nên qua một phép chứng minh đơn giản ta có thể thu được: $c(i,j)c(i,k)=c(i,j\odot k)$. Trong đó $\odot$ là một phép toán bit bất kỳ.

Đồng thời, hàm $c$ còn có một tính chất quan trọng, đó là nó có thể xử lý theo từng bit.

Lấy ví dụ, khi ta biến đổi:

$$
FWT[A]_i = \sum_{j=0}^{n-1} c(i,j) A_j
$$

Làm như vậy khá chậm, ta tách nó ra:

$$
FWT[A]_i = \sum_{j=0}^{n/2-1} c(i,j) A_j+\sum_{j=n/2}^{n-1} c(i,j) A_j
$$

Xét sự khác biệt giữa $i, j$ ở biểu thức trước và biểu thức sau, thấy rằng chỉ khác nhau ở bit cao nhất.

Do đó ta đặt giá trị của $i, j$ sau khi bỏ đi bit cao nhất là $i', j'$, và ký hiệu $i_0$ là bit cao nhất của $i$. Ta có:

$$
FWT[A]_i = c(i_0,0)\sum_{j=0}^{n/2-1} c(i',j') A_j+c(i_0,1)\sum_{j=n/2}^{n-1} c(i',j') A_j
$$

Nếu $i_0=0$, thì ta có:

$$
FWT[A]_i = c(0,0)\sum_{j=0}^{n/2-1} c(i',j') A_j+c(0,1)\sum_{j=n/2}^{n-1} c(i',j') A_j
$$

Nếu $i_0=1$ thì ta có:

$$
FWT[A]_i = c(1,0)\sum_{j=0}^{n/2-1} c(i',j') A_j+c(1,1)\sum_{j=n/2}^{n-1} c(i',j') A_j
$$

Nói cách khác, ta chỉ cần 4 số:

$$
\begin{bmatrix}
c(0,0) & c(0,1) \\
c(1,0) & c(1,1)
\end{bmatrix}
$$

là có thể hoàn thành phép biến đổi. Ta gọi ma trận này là ma trận bit.

Nếu muốn thực hiện biến đổi ngược, cần có ma trận nghịch đảo của ma trận bit trên.

Nếu ma trận nghịch đảo là $c^{-1}$, ta có thể thu được số ban đầu thông qua thao tác tương tự:

$$
A_i = \sum_{j=0}^n c^{-1}(i,j) FWT[A]_j
$$

Ma trận nghịch đảo không nhất thiết phải tồn tại, ví dụ nếu có một hàng toàn $0$ hoặc một cột toàn $0$ thì ma trận này không có nghịch đảo, khi xây dựng ta cần đặc biệt cẩn thận.

### OR theo bit

Ta có thể xây dựng:

$$
\begin{bmatrix}
1 & 0 \\
1 & 1
\end{bmatrix}
$$

Như vậy thỏa mãn $c(i,j)c(i,k)=c(i,j\cup k)$. Ta thấy điều này giống hệt với $FWT[A]=\text{merge}(FWT[A_0], FWT[A_0]+FWT[A_1])$ mà ta đã suy ra ở trên! Tương tự, dưới đây cũng là một ma trận thỏa mãn điều kiện này, nhưng thông thường ta sử dụng ma trận ở trên:

$$
\begin{bmatrix}
1 & 1 \\
1 & 0
\end{bmatrix}
$$

Mặc dù ma trận dưới đây cũng thỏa mãn $c(i,j)c(i,k)=c(i,j\cup k)$, nhưng ma trận này tồn tại một hàng toàn $0$, không có nghịch đảo, nên không hợp lệ:

$$
\begin{bmatrix}
0 & 0 \\
1 & 1
\end{bmatrix}
$$

Nếu muốn thực hiện biến đổi ngược, cần tìm nghịch đảo của ma trận, lấy ma trận **trên cùng** làm ví dụ, ta được:

$$
\begin{bmatrix}
1 & 0 \\
-1 & 1
\end{bmatrix}
$$

Sau đó làm theo phương pháp biến đổi thuận, thay ma trận biến đổi ngược vào là được.

### AND theo bit

Ta có thể xây dựng:

$$
\begin{bmatrix}
1 & 1 \\
0 & 1
\end{bmatrix}
$$

Như vậy thỏa mãn $c(i,j)c(i,k)=c(i,j\cap k)$.

Ma trận nghịch đảo:

$$
\begin{bmatrix}
1 & -1 \\
0 & 1
\end{bmatrix}
$$

### XOR theo bit

Ta có thể xây dựng:

$$
\begin{bmatrix}
1 & 1 \\
1 & -1
\end{bmatrix}
$$

Như vậy thỏa mãn $c(i,j)c(i,k)=c(i,j\oplus k)$.

Ma trận nghịch đảo:

$$
\begin{bmatrix}
0.5 & 0.5 \\
0.5 & -0.5
\end{bmatrix}
$$

## FWT là phép biến đổi tuyến tính

FWT là phép biến đổi tuyến tính. Nghĩa là nó thỏa mãn:

$$
FWT[A+B]=FWT[A]+FWT[B]
$$

Cũng như:

$$
FWT[c\cdot A]=c\cdot FWT[A]
$$

## FWT K chiều

Thực chất bản chất của phép toán bit là phép toán trên một vector $\{0,1\}$ có $n$ chiều. Phép toán OR là lấy $\max$ trên từng chiều. Phép toán AND là lấy $\min$ trên từng chiều. Còn phép toán XOR là cộng tương ứng trên từng chiều rồi $\bmod 2$.

Phép toán bit có một đặc điểm: mỗi chiều của vector là độc lập với nhau.

Ta mở rộng $\{0,1\}$ lên $[0,K)\cap \mathbf{Z}$, tức là mở rộng sang hệ cơ số $K$, xem sẽ thu được gì?

### Phép toán max

Ta mở rộng phép toán $\cup$ sang hệ cơ số $K$, định nghĩa $i\cup j$ biểu thị lấy $\max$ theo từng vị trí, ta có:

$$
c(i,j)c(i,k)=c(i,j\cup k)
$$

Nếu $j=k$, thì biểu thức trên lại là:

$$
c(i,j)c(i,j)=c(i,j)
$$

Nghĩa là trên mỗi hàng, các số $1$ chỉ có thể đứng trước các số $0$, nếu không sẽ không hợp lệ. Thử tính tay một chút ta có thể tìm ra một cách xây dựng hợp lệ:

$$
\begin{bmatrix}
1 & 0 & 0 & 0 \\
1 & 1 & 0 & 0 \\
1 & 1 & 1 & 0 \\
1 & 1 & 1 & 1
\end{bmatrix}
$$

Tìm nghịch đảo ta được:

$$
\begin{bmatrix}
1 & 0 & 0 & 0 \\
-1 & 1 & 0 & 0 \\
0 & -1 & 1 & 0 \\
0 & 0 & -1 & 1
\end{bmatrix}
$$

### Phép toán min

Ta mở rộng phép toán $\cap$ sang hệ cơ số $K$, định nghĩa $i\cap j$ biểu thị lấy $\min$ theo từng vị trí, ta có:

$$
c(i,j)c(i,k)=c(i,j\cap k)
$$

Nếu $j=k$, thì biểu thức trên lại là:

$$
c(i,j)c(i,j)=c(i,j)
$$

Nghĩa là trên mỗi hàng, các số $1$ chỉ có thể đứng sau các số $0$, nếu không sẽ không hợp lệ. Thử tính tay một chút ta có thể tìm ra một cách xây dựng hợp lệ:

$$
\begin{bmatrix}
1 & 1 & 1 & 1 \\
0 & 1 & 1 & 1 \\
0 & 0 & 1 & 1 \\
0 & 0 & 0 & 1
\end{bmatrix}
$$

Tìm nghịch đảo ta được:

$$
\begin{bmatrix}
1 & -1 & 0 & 0 \\
0 & 1 & -1 & 0 \\
0 & 0 & 1 & -1 \\
0 & 0 & 0 & 1
\end{bmatrix}
$$

Hai phép toán trên ít được dùng hơn, phép toán được dùng nhiều hơn là:

### Phép cộng không nhớ

Ta mở rộng phép toán $\oplus$ sang hệ cơ số $K$, định nghĩa $i\oplus j$ biểu thị phép cộng theo từng vị trí rồi $\bmod K$, ta có:

$$
c(i,j)c(i,k)=c(i,j\oplus k)
$$

Ta xây dựng $c(i,j)=\omega_{K}^j$ là có thể thỏa mãn yêu cầu:

$$
\omega_{K}^j\omega_{K}^k=\omega_{K}^{j\oplus k}
$$

Nhưng nếu mọi hàng đều giống nhau thì ma trận sẽ không có nghịch đảo, nên ta có thể xây dựng $c(i,j)=\omega_{K}^{(i-1)j}$ là được.

Ta có ma trận dưới đây:

$$
\begin{bmatrix}
1 & 1 & 1 & \cdots & 1 \\
1 & \omega_{K}^1 & \omega_{K}^2 & \cdots & \omega_{K}^{K-1} \\
1 & \omega_{K}^2 & \omega_{K}^4 & \cdots & \omega_{K}^{2(K-1)} \\
1 & \omega_{K}^3 & \omega_{K}^6 & \cdots & \omega_{K}^{3(K-1)} \\
\vdots & \vdots & \vdots & \ddots & \vdots \\
1 & \omega_{K}^{K-1} & \omega_{K}^{2(K-1)} & \cdots & \omega_{K}^{(K-1)(K-1)}
\end{bmatrix}
$$

Đây chính là [Ma trận Vandermonde](https://en.wikipedia.org/wiki/Vandermonde_matrix), tìm nghịch đảo ta được:

$$
\frac{1}{K}\begin{bmatrix}
1 & 1 & 1 & \cdots & 1 \\
1 & \omega_{K}^{-1} & \omega_{K}^{-2} & \cdots & \omega_{K}^{-(K-1)} \\
1 & \omega_{K}^{-2} & \omega_{K}^{-4} & \cdots & \omega_{K}^{-2(K-1)} \\
1 & \omega_{K}^{-3} & \omega_{K}^{-6} & \cdots & \omega_{K}^{-3(K-1)} \\
\vdots & \vdots & \vdots & \ddots & \vdots \\
1 & \omega_{K}^{-(K-1)} & \omega_{K}^{-2(K-1)} & \cdots & \omega_{K}^{-(K-1)(K-1)}
\end{bmatrix}
$$

Nếu modulo mà đề bài cho có tồn tại căn đơn vị, ta có thể cài đặt một cách đơn giản.

Nhưng **căn đơn vị theo modulo có thể không tồn tại**, vì vậy ta xét đến mở rộng trường, tức là định nghĩa một $x$ sao cho $x^K=1$, rồi thay trực tiếp $x$ vào để tính toán, khi đó mỗi số là một đa thức bậc $K-1$ theo biến $x$. Ta chỉ cần tính toán theo $\bmod {x^K-1}$ là được. Khi đó ma trận có thể biểu diễn như sau:

$$
\begin{bmatrix}
1 & 1 & 1 & \cdots & 1 \\
1 & x^1 & x^2 & \cdots & x^{K-1} \\
1 & x^2 & x^4 & \cdots & x^{2(K-1)} \\
1 & x^3 & x^6 & \cdots & x^{3(K-1)} \\
\vdots & \vdots & \vdots & \ddots & \vdots \\
1 & x^{K-1} & x^{2(K-1)} & \cdots & x^{(K-1)(K-1)}
\end{bmatrix}
$$

Nhưng làm như vậy có thể tồn tại ước của không, tức là **một số có nhiều cách biểu diễn**, ta không thể xác định được giá trị thực sự của một số.

Ta nghĩ đến việc không lấy $\bmod {x^K-1}$ nữa, mà lấy $\bmod$ đa thức chia đường tròn $\Phi_{K}(x)$, nó thỏa mãn bậc của $x$ là $K$ và bất khả quy trên $\mathbb{Q}$. Do đó ta chỉ cần định nghĩa phép tính trên được thực hiện theo $\bmod {\Phi_{K}(x)}$ là được.

Còn một vấn đề nữa là $\bmod \Phi_{K}(x)$ có hằng số lớn (vì bản thân $\Phi$ là một đa thức). Nhưng vì $\Phi_{K}(x)\mid x^K-1$, ta chỉ cần lấy $\bmod x^K -1$ trong lúc tính toán, cuối cùng mới lấy $\bmod \Phi_{K}(x)$ là được.

## Bài tập ví dụ

???+ note "[「CF 1103E」Radix sum](https://www.luogu.com.cn/problem/CF1103E)"
    Cho một dãy số $a_1,a_2,...,a_n$ có độ dài $n$. Với mỗi $p \in [0,n-1]$, hãy tính số cách chọn dãy số nguyên $i_1,i_2,...,i_n$ thỏa mãn các điều kiện sau, lấy kết quả theo modulo $2^{58}$:
    
    -   $\forall j \in [1,n] , i_j \in [1,n]$;
    -   $\sum\limits_{j=1}^n a_{i_j} = p$, phép cộng ở đây được định nghĩa là phép cộng không nhớ trong hệ thập phân.
    
    $n\le10^5,a_i\le10^5$
    
    ??? note "Lời giải"
        Ta có thể nghĩ đến quy hoạch động (DP): thiết kế trạng thái $f_{i,s}$ biểu thị khi xét đến số thứ $i$, trạng thái phép cộng hiện tại là $s$. Vì phép biến đổi FWT là tuyến tính, ta có thể biến đổi trước sang dạng biểu diễn điểm-giá trị FWT, sau đó nâng lên lũy thừa bậc $n$ của chính nó, cuối cùng biến đổi ngược trở lại.
        
        Phần trên là tầm thường, nhưng đề bài cho modulo $2^{58}$. Nhận thấy không có căn đơn vị, nên ta xét mở rộng trường.
        
        Đa thức chia đường tròn ở đây là $\Phi_{10}(x)=x^4-x^3+x^2-x+1$.
        
        Khi UFWT cần chia cho cơ số $10$, nhưng $10$ không có nghịch đảo theo modulo $2^{58}$. Thực tế, $5$ có nghịch đảo theo modulo $2^{58}$ là $57646075230342349$, chỉ cần chia thêm cho $2$ nữa là được. Gọi đáp án đã chia cho $5$ là $x$, đáp án thực sự là $y$, tức là $2^5y\equiv x\pmod{2^{64}}$, hiển nhiên ta có $y\equiv \frac{x}{2^5}\pmod{2^{64-5}}$, tức là $y\equiv \frac{x}{2^5}\pmod{2^{59}}$, nên chỉ cần lấy đáp án cuối cùng chia cho $2^5$ là được. Dù không biết tại sao tác giả đề bài lại chọn modulo $2^{58}$, nhưng chỉ cần lấy modulo thêm lần nữa là xong.

???+ note "[【CF103329F】【XXII Opencup, Grand Prix of XiAn】The Struggle](https://codeforces.com/gym/103329/problem/F)"
    Cho một hình elip $E$, trong đó tọa độ của tất cả các điểm nguyên đều nằm trong đoạn $[1,4 \cdot 10^6]$. Tính giá trị của $\sum_{(x,y) \in E} (x \oplus y)^{33}x^{-2}y^{-1} \mod 10^9+7$.
    
    ??? note "Lời giải"
        Đây là một bài toán khá không tầm thường, tác giả đề bài đã cung cấp lời giải chi tiết bằng tiếng Anh, chi tiết xem tại [liên kết này](https://codeforces.com/blog/entry/96518).

## Tài liệu tham khảo

-   [Ghi chú thuật toán của Đào Tương (桃酱)](https://zhuanlan.zhihu.com/p/41867199)
-   [Blog của ZnPdCo](https://znpdco.github.io/%E7%AE%97%E6%B3%95/2024/05/07/FWT.html)

[^note1]: [Wikipedia](https://zh.wikipedia.org/zh-cn/%E6%B2%83%E7%88%BE%E4%BB%80%E8%BD%89%E6%8F%9B)
