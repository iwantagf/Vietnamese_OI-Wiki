author: H-J-Granger, ranwen, abc1763613206, Ahacad, Allenyou1126, AndrewWayne, AngelKitty, AtomAlpaca, Backl1ght, billchenchina, c-forrest, CCXXXI, Cheuring, Chrogeek, ChungZH, countercurrent-time, DepletedPrism, Early0v0, EarthMessenger, Enter-tainer, F1shAndCat, GavinZhengOI, Gesrua, Great-designer, greyqz, Haohu Shen, henryrabbit, heroming, hly1204, Ir1d, isdanni, jiang1997, kenlig, Lewy Zeng, lucifer1004, Menci, muoshuosha, NachtgeistW, needtocalmdown, opsiff, ouuan, ouuan, partychicken, schtonn, Sshwy, sshwy, StudyingFather, SukkaW, Taoran-01, Tiphereth-A, TrisolarisHD, untitledunrevised, Xeonacid, YouXam, Yukimaikoriya

Kiến thức tiên quyết: [Số phức](../complex.md).

Bài viết này sẽ giới thiệu một thuật toán hỗ trợ tính tích của hai đa thức bậc $n$ trong thời gian $O(n\log n)$, hiệu quả hơn so với thuật toán naive $O(n^2)$. Vì phép nhân hai số nguyên cũng có thể được xem như phép nhân đa thức, thuật toán này cũng có thể tăng tốc phép nhân số nguyên lớn.

## Giới thiệu

Xét hai đa thức $A$ và $B$:

$$
\begin{aligned}
A ={}& 5x^2 + 3x + 7 \\
B ={}& 7x^2 + 2x + 1 \\
\end{aligned}
$$

Tích của hai đa thức $C = A \times B$ có thể được tính trong độ phức tạp thời gian $O(n^2)$ (ở đây $n$ là bậc của đa thức $A$ hoặc $B$):

$$
\begin{aligned}
C ={}& A \times B \\
  ={}& 35x^4 + 31x^3 + 60x^2 + 17x + 7
\end{aligned}
$$

Rõ ràng, hệ số $c_i$ của đa thức $C$ thỏa mãn $c_i = \sum_{j = 0}^i a_j b_{i - j}$. Trong thuật toán naive này, độ phức tạp thời gian để tính mỗi số hạng là $O(n)$, có tổng cộng $O(n)$ số hạng, nên độ phức tạp thời gian là $O(n^2)$.

Liệu có thể giảm độ phức tạp thời gian xuống không? Sử dụng Biến đổi Fourier nhanh (FFT), ta có thể giảm xuống còn $O(n \log n)$.

## Biến đổi Fourier

Biến đổi Fourier (Fourier Transform) là một phương pháp phân tích tín hiệu, có thể phân tích các thành phần của tín hiệu và cũng có thể tổng hợp tín hiệu từ các thành phần này. Nhiều dạng sóng có thể làm thành phần của tín hiệu; biến đổi Fourier sử dụng sóng sin làm thành phần của tín hiệu.

Giả sử $f(t)$ là một hàm theo thời gian $t$, thì biến đổi Fourier có thể phát hiện mức độ xuất hiện của chu kỳ với tần số $\omega$ trong $f(t)$:

$$
F(\omega)=\mathbb{F}[f(t)]=\int_{-\infty}^{\infty}f(t)\mathrm{e}^{-\mathrm{i}{\omega}t}dt
$$

Biến đổi ngược của nó là

$$
f(t)=\mathbb{F}^{-1}[F(\omega)]=\frac{1}{2\pi}\int_{-\infty}^{\infty}F(\omega)\mathrm{e}^{\mathrm{i}{\omega}t}d\omega
$$

Dạng của biến đổi ngược rất giống với biến đổi thuận, mẫu số $2\pi$ chính là chu kỳ của hàm mũ.

Biến đổi Fourier tương đương với việc lấy tích vô hướng liên tục giữa hàm trong miền thời gian với hàm mũ phức có chu kỳ $2\pi$. Biến đổi ngược cũng vẫn là một tích vô hướng.

Biến đổi Fourier có định lý tích chập tương ứng, có thể chuyển tích chập trong miền thời gian thành tích trong miền tần số, và cũng có thể chuyển tích chập trong miền tần số thành tích trong miền thời gian.

## Biến đổi Fourier rời rạc

**Biến đổi Fourier rời rạc** (Discrete Fourier transform, DFT) là dạng rời rạc của biến đổi Fourier trên cả miền thời gian và miền tần số, biến đổi các mẫu trong miền thời gian của tín hiệu thành các mẫu trong miền tần số của DTFT (discrete-time Fourier transform).

Biến đổi Fourier là tích vô hướng hàm liên tục dạng tích phân, còn biến đổi Fourier rời rạc là tích vô hướng dạng tổng.

Giả sử $\{x_n\}_{n=0}^{N-1}$ là một dãy thỏa mãn điều kiện hữu hạn, biến đổi Fourier rời rạc (DFT) của nó là:

$$
X_k=\sum_{n=0}^{N-1}x_n\mathrm{e}^{-\mathrm{i}\frac{2\pi}{N}kn}
$$

Trong đó $\mathrm{e}$ là cơ số của logarit tự nhiên, $i$ là đơn vị ảo. Thường ký hiệu phép biến đổi này bằng $\mathcal {F}$, tức là

$$
\hat{x}=\mathcal{F}x
$$

Tương tự dạng tích phân, **biến đổi Fourier rời rạc ngược** (IDFT) của nó là:

$$
x_n=\frac{1}{N}\sum_{k=0}^{N-1}X_k\mathrm{e}^{\mathrm{i}\frac{2\pi}{N}kn}
$$

Có thể ký hiệu là:

$$
x=\mathcal{F}^{-1}\hat{x}
$$

Thực tế, hệ số chuẩn hóa đứng trước dấu tổng trong công thức biến đổi DFT và IDFT không quá quan trọng. Trong định nghĩa trên, hệ số trước DFT và IDFT lần lượt là $1$ và $\frac {1}{N}$. Đôi khi người ta đổi cả hai hệ số này thành $\frac{1}{{\sqrt{N}}}$.

Biến đổi Fourier rời rạc vẫn là phép biến đổi từ miền thời gian sang miền tần số. Nhờ tính chất đặc biệt của dạng tổng, ta có thể có cách giải thích khác.

Nếu xem dãy $x_n$ là hệ số của số hạng $x^n$ trong đa thức $f(x)$, thì $X_k$ tính được chính là giá trị của đa thức $f(x)$ khi thay căn đơn vị $\mathrm{e}^{\frac{-2\pi \mathrm{i}k}{N}}$ vào, tức là $f(\mathrm{e}^{\frac{-2\pi \mathrm{i}k}{N}})$.

Điều này tạo nên một cách giải thích khác cho định lý tích chập, tức là tính giá trị đa thức tại các điểm đặc biệt. Biến đổi Fourier rời rạc chính là việc tính giá trị của đa thức tại các căn đơn vị.

Ví dụ, tính:

$$
\dbinom{n}{3}+\dbinom{n}{7}+\dbinom{n}{11}+\dbinom{n}{15}+\ldots
$$

Định nghĩa hàm $f(x)$ là:

$$
f(x)={(1+x)}^n=\dbinom{n}{0}x^0+\dbinom{n}{1}x^1+\dbinom{n}{2}x^2+\dbinom{n}{3}x^3+\ldots
$$

Sau đó có thể nhận thấy, thay căn bậc bốn của đơn vị $f(\mathrm{i})$ vào sẽ thu được dãy sau:

$$
f(\mathrm{i})={(1+\mathrm{i})}^n=\dbinom{n}{0}+\dbinom{n}{1}\mathrm{i}-\dbinom{n}{2}-\dbinom{n}{3}\mathrm{i}+\ldots
$$

Khi đó tổng dưới đây vừa khéo triệt tiêu các số hạng còn lại:

$$
f(1)+\mathrm{i}f(\mathrm{i})-f(-1)-\mathrm{i}f(-\mathrm{i})=4\dbinom{n}{3}+4\dbinom{n}{7}+4\dbinom{n}{11}+4\dbinom{n}{15}+\ldots
$$

Do đó đáp án của bài toán này là:

$$
\dbinom{n}{3}+\dbinom{n}{7}+\dbinom{n}{11}+\dbinom{n}{15}+\ldots=\frac{2^n+\mathrm{i}(1+\mathrm{i})^n-\mathrm{i}(1-\mathrm{i})^n}{4}
$$

Việc tính giá trị tại các căn đơn vị trong bài toán này chính là một phép biến đổi Fourier rời rạc.

### Công thức ma trận

Vì biến đổi Fourier rời rạc là một toán tử **tuyến tính**, nên có thể mô tả bằng phép nhân ma trận. Trong biểu diễn ma trận, biến đổi Fourier rời rạc được biểu diễn như sau:

$$
\begin{bmatrix}
    X_{0}  \\
    X_{1}  \\
    X_{2}  \\
    \vdots \\
    X_{N-1}
\end{bmatrix}
=
\begin{bmatrix}
    1      & 1            & 1               & \cdots & 1                   \\
    1      & \alpha       & \alpha^{2}      & \cdots & \alpha^{N-1}        \\
    1      & \alpha^{2}   & \alpha^{4}      & \cdots & \alpha^{2(N-1)}     \\
    \vdots & \vdots       & \vdots          & \ddots & \vdots              \\
    1      & \alpha^{N-1} & \alpha^{2(N-1)} & \cdots & \alpha^{(N-1)(N-1)}
\end{bmatrix}
\begin{bmatrix}
    x_{0}  \\
    x_{1}  \\
    x_{2}  \\
    \vdots \\
    x_{N-1}
\end{bmatrix}
$$

Trong đó $\alpha = \mathrm{e}^{-\mathrm{i}\frac{2\pi}{N}}$.

## Biến đổi Fourier nhanh

FFT là một thuật toán cài đặt DFT hiệu quả, gọi là Biến đổi Fourier nhanh (Fast Fourier Transform, FFT). Nó không có phát hiện mới về lý thuyết biến đổi Fourier, nhưng đối với việc ứng dụng biến đổi Fourier rời rạc trong hệ thống máy tính hay hệ thống số thì có thể nói là một bước tiến lớn. Biến đổi số học nhanh (NTT) là bản cài đặt của biến đổi Fourier nhanh (FFT) trên nền tảng lý thuyết số.

Năm 1965, Cooley và Tukey công bố thuật toán biến đổi Fourier nhanh. Thực chất FFT đã được phát hiện từ trước đó, nhưng khi ấy máy tính hiện đại chưa ra đời nên mọi người chưa nhận thức được tầm quan trọng của FFT. Một số nhà nghiên cứu cho rằng FFT được Runge và König phát hiện vào năm 1924. Nhưng thực ra Gauss đã phát minh ra thuật toán này từ năm 1805, chỉ là chưa từng công bố.

### Cài đặt bằng chia để trị

Ý tưởng cơ bản của thuật toán FFT là chia để trị. Nó dùng chia để trị để tính DFT, tức giá trị của $f(x)$ khi $x=\omega_n^k$. Tư tưởng chia để trị của FFT cơ số 2 thể hiện ở việc tách đa thức thành các số hạng bậc lẻ và các số hạng bậc chẵn để xử lý.

Ví dụ, với đa thức có tổng cộng $8$ số hạng:

$$
f(x) = a_0 + a_1x + a_2x^2+a_3x^3+a_4x^4+a_5x^5+a_6x^6+a_7x^7
$$

Chia thành hai nhóm theo tính chẵn lẻ của bậc, rồi đặt nhân tử chung $x$ ở vế phải:

$$
\begin{aligned}
f(x) &= (a_0+a_2x^2+a_4x^4+a_6x^6) + (a_1x+a_3x^3+a_5x^5+a_7x^7)\\
     &= (a_0+a_2x^2+a_4x^4+a_6x^6) + x(a_1+a_3x^2+a_5x^4+a_7x^6)
\end{aligned}
$$

Lần lượt tạo các hàm mới từ các số hạng bậc chẵn và bậc lẻ:

$$
\begin{aligned}
G(x) &= a_0+a_2x+a_4x^2+a_6x^3\\
H(x) &= a_1+a_3x+a_5x^2+a_7x^3
\end{aligned}
$$

Khi đó $f(x)$ ban đầu được biểu diễn qua hai hàm mới là:

$$
f(x)=G\left(x^2\right) + x  \times  H\left(x^2\right)
$$

Sử dụng tính chất của căn đơn vị bậc chẵn $\omega^i_n = -\omega^{i + n/2}_n$, cùng với việc $G\left(x^2\right)$ và $H\left(x^2\right)$ là hàm chẵn, ta biết trên mặt phẳng phức giá trị $G(x^2)$ và $H(x^2)$ tương ứng với $\omega^i_n$ và $\omega^{i+n/2}_n$ là giống nhau. Suy ra:

$$
\begin{aligned}
f(\omega_n^k) &= G((\omega_n^k)^2) + \omega_n^k  \times H((\omega_n^k)^2) \\
              &= G(\omega_n^{2k}) + \omega_n^k  \times H(\omega_n^{2k}) \\
              &= G(\omega_{n/2}^k) + \omega_n^k  \times H(\omega_{n/2}^k)
\end{aligned}
$$

và:

$$
\begin{aligned}
f(\omega_n^{k+n/2}) &= G(\omega_n^{2k+n}) + \omega_n^{k+n/2}  \times H(\omega_n^{2k+n}) \\
                    &= G(\omega_n^{2k}) - \omega_n^k  \times H(\omega_n^{2k}) \\
                    &= G(\omega_{n/2}^k) - \omega_n^k  \times H(\omega_{n/2}^k)
\end{aligned}
$$

Vì vậy sau khi tính được $G(\omega_{n/2}^k)$ và $H(\omega_{n/2}^k)$, ta có thể tính đồng thời $f(\omega_n^k)$ và $f(\omega_n^{k+n/2})$. Do đó chỉ cần đệ quy tính DFT cho $G$ và $H$ là được.

Lưu ý rằng độ dài đa thức mà DFT chia để trị có thể xử lý chỉ có thể là $2^m(m \in \mathbf{N}^ \ast )$, nếu không khi chia để trị hai bên sẽ không dài bằng nhau, bên phải sẽ không lấy được hệ số. Vì vậy trước lần DFT đầu tiên cần đệm thêm số $0$ vào các bậc cao để dãy có độ dài $2^m(m \in \mathbf{N}^\ast )$, thành đa thức có bậc cao nhất là $2^m-1$.

Vì cần thay $n$ giá trị khác nhau, nên ta thay $\omega_n^0,\omega_n^1,\omega_n^2,\cdots, \omega_n^{n-1} (n=2^m(m \in \mathbf{N}^ \ast ))$, tổng cộng $2^m$ giá trị khác nhau.

Về mặt cài đặt code, STL cung cấp template số phức, tất nhiên cũng có thể tự cài đặt thủ công. Điểm khác biệt là dùng `complex` của STL có thể gọi hàm `exp` để tính $\omega_n$. Nhưng thực tế dùng số ảo thu được từ công thức Euler để tính $\omega_n$ cũng tương đương.

Trên đây là giới thiệu về DFT trong thuật toán FFT, nó chuyển một đa thức từ dạng biểu diễn hệ số sang dạng biểu diễn giá trị tại điểm.

Cần lưu ý rằng, vì sử dụng căn phức của đơn vị, ta cần đệm $0$ vào các bậc cao của đa thức $n$ số hạng sao cho $n = 2 ^ k, k \in \mathbf{N}^ \ast$.

???+ note "FFT bản đệ quy"
    ```cpp
    #include <cmath>
    #include <complex>
    
    using Comp = std::complex<double>;  // STL complex
    
    constexpr Comp I(0, 1);  // i
    constexpr int MAX_N = 1 << 20;
    
    Comp tmp[MAX_N];
    
    // rev=1, DFT; rev=-1, IDFT
    // Sau khi gọi hàm này cần chú ý xử lý hệ số chuẩn hóa
    void DFT(Comp* f, int n, int rev) {
      if (n == 1) return;
      for (int i = 0; i < n; ++i) tmp[i] = f[i];
      // Chẵn đặt bên trái, lẻ đặt bên phải
      for (int i = 0; i < n; ++i) {
        if (i & 1)
          f[n / 2 + i / 2] = tmp[i];
        else
          f[i / 2] = tmp[i];
      }
      Comp *g = f, *h = f + n / 2;
      // Đệ quy DFT
      DFT(g, n / 2, rev), DFT(h, n / 2, rev);
      // cur là căn phức của đơn vị hiện tại, với k = 0 thì căn đơn vị tương ứng là
      // omega^0_n = 1. step là bước nhảy giữa hai căn đơn vị, tức thỏa mãn
      // omega^k_n = step*omega^{k-1}_n, định nghĩa tương đương với
      // exp(I*(-2*M_PI/n*rev))
      Comp cur(1, 0), step(cos(2 * M_PI / n), sin(-2 * M_PI * rev / n));
      for (int k = 0; k < n / 2;
           ++k) {  // F(omega^k_n) = G(omega^k_{n/2}) + omega^k_n*H(omega^k_{n/2})
        tmp[k] = g[k] + cur * h[k];
        // F(omega^{k+n/2}_n) = G(omega^k_{n/2}) - omega^k_n*H(omega^k_{n/2})
        tmp[k + n / 2] = g[k] - cur * h[k];
        cur *= step;
      }
      for (int i = 0; i < n; ++i) f[i] = tmp[i];
    }
    ```

Độ phức tạp thời gian $O(n\log n)$.

### Cài đặt bằng phương pháp nhân đôi

Thuật toán này còn có thể tối ưu tiếp từ góc độ "chia để trị". Đối với FFT cơ số 2, mỗi lần ta đều tách hệ số bậc lẻ và bậc chẵn của toàn bộ đa thức ra, tách mãi cho đến khi chỉ còn lại một hệ số. Nhưng quá trình đệ quy này cần nhiều bộ nhớ hơn. Vì vậy, ta có thể "mô phỏng đệ quy" để "tách" các hệ số này ngay trên mảng gốc, rồi thông qua "nhân đôi" (gấp đôi kích thước từng bước) để gộp các giá trị đã tính.

Đối với việc "tách", có thể thực hiện bằng hoán vị đảo bit.

Việc "gộp" sử dụng tối ưu hóa phép biến đổi cánh bướm, chỉ cần $O(1)$ không gian phụ.

#### Hoán vị đảo bit

Lấy đa thức $8$ số hạng làm ví dụ, mô phỏng quá trình tách:

-   Dãy ban đầu là $\{x_0, x_1, x_2, x_3, x_4, x_5, x_6, x_7\}$
-   Sau một lần chia đôi: $\{x_0, x_2, x_4, x_6\},\{x_1, x_3, x_5, x_7 \}$
-   Sau hai lần chia đôi: $\{x_0,x_4\} \{x_2, x_6\},\{x_1, x_5\},\{x_3, x_7 \}$
-   Sau ba lần chia đôi: $\{x_0\}\{x_4\}\{x_2\}\{x_6\}\{x_1\}\{x_5\}\{x_3\}\{x_7 \}$

Quy luật: thực chất là dãy ban đầu, mỗi số biểu diễn dưới dạng nhị phân, rồi lật ngược đối xứng các bit nhị phân đó lại, sẽ ra chỉ số ở vị trí cuối cùng. Ví dụ $x_1$ là 001, lật ngược là 100, tức là 4, và vị trí cuối cùng đúng là 4. Ta gọi phép biến đổi này là hoán vị đảo bit (bit-reversal permutation), phần chứng minh xin dành cho bạn đọc tự chứng minh.

Theo định nghĩa của nó, ta có thể tính kết quả sau biến đổi của mỗi số trong thời gian $O(n)$:

???+ note "Cài đặt hoán vị đảo bit ($O(n)$)"
    ```cpp
    /*
     * Phép biến đổi đảo vị trí trước khi thực hiện FFT và IFFT
     * Hoán đổi vị trí i và vị trí đảo bit nhị phân của i
     * len phải là lũy thừa của 2
     */
    void change(Complex y[], int len) {
      // Ban đầu i là 0...01, còn j là 10...0, đối xứng ngược nhau trong hệ nhị
      // phân. Sau đó i tăng dần từng 1, còn j vẫn duy trì đối xứng ngược với i, cho
      // đến khi i = 1...11.
      for (int i = 1, j = len / 2, k; i < len - 1; i++) {
        // Hoán đổi hai phần tử có chỉ số là đảo bit của nhau, i < j đảm bảo chỉ
        // hoán đổi một lần
        if (i < j) swap(y[i], y[j]);
        // i cộng 1 bình thường, j cộng 1 kiểu đảo ngược, luôn giữ i và j là đảo bit
        // của nhau. Ở đây k đại diện cho bit cao nhất có giá trị 0. j trừ đi các
        // bit cao toàn 1 trước, cho đến khi gặp bit 0, rồi cộng thêm vào là được.
        // Xét số lần lật bit trong j, bit cao nhất sẽ lật n lần,
        // bit cao thứ hai sẽ lật n/2 lần, cứ thế tiếp tục, nên độ phức tạp thời
        // gian là: T(n) = n + n/2 + n/4 + ... = O(n)
        k = len / 2;
        while (j >= k) {
          j = j - k;
          k = k / 2;
        }
        j += k;
      }
    }
    ```

Hoán vị đảo bit cũng có thể cài đặt quy hoạch động / truy hồi từ nhỏ đến lớn trong $O(n)$. Giả sử $len=2^k$, trong đó $k$ biểu thị độ dài số nhị phân, đặt $R(x)$ là số thu được sau khi đảo bit số nhị phân $x$ độ dài $k$ (các bit cao điền thêm $0$). Ta cần tìm $R(0),R(1),\cdots,R(n-1)$.

Trước hết $R(0)=0$.

Ta tính $R(x)$ từ nhỏ đến lớn. Do đó khi tính $R(x)$, giá trị của $R\left(\left\lfloor \dfrac{x}{2} \right\rfloor\right)$ đã biết. Vì vậy ta dịch phải $x$ một bit (chia cho $2$), rồi đảo bit, rồi dịch phải thêm một bit nữa, sẽ thu được kết quả đảo của các bit khác **ngoại trừ bit hàng đơn vị (nhị phân)** của $x$.

Xét kết quả đảo của bit hàng đơn vị: nếu bit hàng đơn vị là $0$, sau khi đảo bit cao nhất sẽ là $0$. Nếu bit hàng đơn vị là $1$, thì sau khi đảo bit cao nhất là $1$, do đó cần cộng thêm $\dfrac{len}{2}=2^{k-1}$. Tóm lại:

$$
R(x)=\left\lfloor \frac{R\left(\left\lfloor \frac{x}{2} \right\rfloor\right)}{2} \right\rfloor + (x\bmod 2)\times \frac{len}{2}
$$

Ví dụ: giả sử $k=5$, $len=(100000)_2$. Để đảo $(11001)_2$:

1.  Xét $(1100)_2$, ta biết $R((1100)_2)=R((01100)_2)=(00110)_2$, dịch phải thêm một bit sẽ được $(00011)_2$.
2.  Xét bit hàng đơn vị, nếu là $1$, nó sẽ đảo lên bit cao nhất của số, tức cộng thêm $(10000)_2=2^{k-1}$ vào số đã đảo; nếu là $0$ thì không cần thay đổi.

???+ note "Cài đặt hoán vị đảo bit ($O(n)$)"
    ```cpp
    // Cũng cần đảm bảo len là lũy thừa của 2
    // Gọi rev[i] là giá trị của i sau khi đảo bit
    void change(Complex y[], int len) {
      for (int i = 0; i < len; ++i) {
        rev[i] = rev[i >> 1] >> 1;
        if (i & 1) {  // Nếu bit cuối cùng là 1, đảo thành len/2
          rev[i] |= len >> 1;
        }
      }
      for (int i = 0; i < len; ++i) {
        if (i < rev[i]) {  // Đảm bảo mỗi cặp số chỉ hoán đổi một lần
          swap(y[i], y[rev[i]]);
        }
      }
      return;
    }
    ```

#### Tối ưu hóa phép biến đổi cánh bướm

Sau khi đã biết $G(\omega_{n/2}^k)$ và $H(\omega_{n/2}^k)$, ta cần dùng hai công thức dưới đây để tính $f(\omega_n^k)$ và $f(\omega_n^{k+n/2})$:

$$
\begin{aligned}
    f(\omega_n^k)       & = G(\omega_{n/2}^k) + \omega_n^k \times H(\omega_{n/2}^k) \\
    f(\omega_n^{k+n/2}) & = G(\omega_{n/2}^k) - \omega_n^k \times H(\omega_{n/2}^k)
\end{aligned}
$$

Sau khi dùng hoán vị đảo bit, với $n, k$ cho trước:

-   Giá trị của $G(\omega_{n/2}^k)$ được lưu ở vị trí chỉ số $k$ trong mảng, giá trị của $H(\omega_{n/2}^k)$ được lưu ở vị trí chỉ số $k + \dfrac{n}{2}$ trong mảng.
-   Giá trị của $f(\omega_n^k)$ sẽ được lưu ở vị trí chỉ số $k$ trong mảng, giá trị của $f(\omega_n^{k+n/2})$ sẽ được lưu ở vị trí chỉ số $k + \dfrac{n}{2}$ trong mảng.

Do đó có thể ghi đè trực tiếp tại hai vị trí chỉ số $k$ và $k + \frac{n}{2}$ của mảng mà không cần mảng phụ để lưu giá trị. Phương pháp này gọi là **phép biến đổi cánh bướm** (butterfly operation), hay chính xác hơn là phép biến đổi cánh bướm cơ số 2.

Giải thích chi tiết hơn cách thực hiện thao tác gộp tất cả các đoạn có độ dài $\frac{n}{2}$ nhờ phép biến đổi cánh bướm:

1.  Đặt độ dài đoạn là $s = \frac{n}{2}$;
2.  Đồng thời duyệt điểm đầu trái $l_g = 0, 2s, 4s, \cdots, N-2s$ của dãy $\{G(\omega_{n/2}^k)\}$ và điểm đầu trái $l_h = s, 3s, 5s, \cdots, N-s$ của dãy $\{H(\omega_{n/2}^k)\}$;
3.  Khi gộp hai đoạn, duyệt $k = 0, 1, 2, \cdots, s-1$, lúc này $G(\omega_{n/2}^k)$ được lưu ở vị trí chỉ số $l_g + k$ trong mảng, $H(\omega_{n/2}^k)$ được lưu ở vị trí chỉ số $l_h + k$ trong mảng;
4.  Dùng phép biến đổi cánh bướm tính $f(\omega_n^k)$ và $f(\omega_n^{k+n/2})$, rồi ghi đè trực tiếp tại chỗ.

## Biến đổi Fourier nhanh ngược

Biến đổi Fourier ngược có thể được biểu diễn bằng biến đổi Fourier. Ta có hai cách hiểu về điều này.

### Góc độ đại số tuyến tính

Tác dụng của IDFT (biến đổi Fourier ngược) là chuyển dạng biểu diễn giá trị tại điểm của đa thức mục tiêu về dạng biểu diễn hệ số. Bản thân DFT là một phép biến đổi tuyến tính, có thể hiểu là xem đa thức mục tiêu như một vector, nhân bên trái với một ma trận để thu được vector sau biến đổi, nhằm mô phỏng quá trình thay các căn phức của đơn vị vào đa thức:

$$
\begin{bmatrix}y_0 \\ y_1 \\ y_2 \\ y_3 \\ \vdots \\ y_{n-1} \end{bmatrix}
=
\begin{bmatrix}1 & 1 & 1 & 1 & \cdots & 1 \\
1 & \omega_n^1 & \omega_n^2 & \omega_n^3 & \cdots & \omega_n^{n-1} \\
1 & \omega_n^2 & \omega_n^4 & \omega_n^6 & \cdots & \omega_n^{2(n-1)} \\
1 & \omega_n^3 & \omega_n^6 & \omega_n^9 & \cdots & \omega_n^{3(n-1)} \\
\vdots & \vdots & \vdots & \vdots & \ddots & \vdots \\
1 & \omega_n^{n-1} & \omega_n^{2(n-1)} & \omega_n^{3(n-1)} & \cdots & \omega_n^{(n-1)^2} \end{bmatrix}
\begin{bmatrix} a_0 \\ a_1 \\ a_2 \\ a_3 \\ \vdots \\ a_{n-1} \end{bmatrix}
$$

Hiện tại ta đã có kết quả ở ngoài cùng bên trái, các giá trị $x$ ở giữa trong biểu diễn giá trị tại điểm của đa thức mục tiêu cũng tương ứng một-một, nên theo kiến thức cơ bản về ma trận, ta chỉ cần nhân bên trái hai vế của đẳng thức với ma trận nghịch đảo của ma trận lớn ở giữa là được.

Vì các phần tử của ma trận này rất đặc biệt, ma trận nghịch đảo của nó cũng có tính chất đặc biệt, đó là **lấy nghịch đảo** từng phần tử, rồi **chia cho độ dài biến đổi $n$**, thì sẽ thu được ma trận nghịch đảo của nó.

Chú ý: độ dài của biến đổi Fourier không phải là độ dài của đa thức, độ dài biến đổi phải lớn hơn độ dài của đa thức tích. Các đa thức cần nhân nếu chưa đủ dài thì cần đệm $0$ ở các số hạng bậc cao.

Để kết quả tính toán bằng nghịch đảo ban đầu, theo công thức Euler, ta có thể thu được

$$
\frac{1}{\omega_k}=\omega_k^{-1}=\mathrm{e}^{-\frac{2\pi \mathrm{i}}{k}}=\cos\left(\frac{2\pi}{k}\right)+\mathrm{i} \sin\left(-\frac{2\pi}{k}\right)
$$

Do đó ta có thể thử chọn căn đơn vị $\omega_k$ thành $\mathrm{e}^{-\frac{2\pi \mathrm{i}}{k}}$, như vậy kết quả tính toán của ta sẽ trở thành nghịch đảo ban đầu, sau đó thao tác duy nhất cần làm thêm chỉ là **chia cho độ dài $n$ của nó**, còn các bước thao tác khác hoàn toàn giống hệt DFT. Ta có thể định nghĩa một hàm, thêm vào một tham số $1$ hoặc $-1$, rồi nhân nó vào $\pi$. Truyền vào $1$ là DFT, truyền vào $-1$ là IDFT.

### Tính tuần hoàn của căn phức đơn vị

Sử dụng tính tuần hoàn của căn phức đơn vị cũng có thể hiểu được mối quan hệ giữa IDFT và DFT.

Xét đa thức ban đầu là $f(x)=a_0+a_1x+a_2x^2+\cdots+a_{n-1}x^{n-1}=\sum_{i=0}^{n-1}a_ix^i$. Còn IDFT chính là khôi phục biểu diễn giá trị tại điểm của bạn về biểu diễn hệ số.

Xét **phương pháp kiến thiết**. Ta đã biết $y_i=f\left( \omega_n^i \right),i\in\{0,1,\cdots,n-1\}$, cần tìm $\{a_0,a_1,\cdots,a_{n-1}\}$. Kiến thiết đa thức như sau

$$
A(x)=\sum_{i=0}^{n-1}y_ix^i
$$

Tương đương với việc xem $\{y_0,y_1,y_2,\cdots,y_{n-1}\}$ như dạng biểu diễn hệ số của đa thức $A$.

Lúc này ta có hai cách suy diễn, tương ứng với hai phương pháp cài đặt.

#### Phương pháp 1

Đặt $b_i=\omega_n^{-i}$, thì dạng biểu diễn giá trị tại điểm của đa thức $A$ tại $x=b_0,b_1,\cdots,b_{n-1}$ là $\left\{ A(b_0),A(b_1),\cdots,A(b_{n-1}) \right\}$.

Biến đổi biểu thức định nghĩa của $A(x)$ một chút, ta có thể biểu diễn $A(b_k)$ thành

$$
\begin{aligned}
A(b_k)&=\sum_{i=0}^{n-1}f(\omega_n^i)\omega_n^{-ik}=\sum_{i=0}^{n-1}\omega_n^{-ik}\sum_{j=0}^{n-1}a_j(\omega_n^i)^{j}\\
&=\sum_{i=0}^{n-1}\sum_{j=0}^{n-1}a_j\omega_n^{i(j-k)}=\sum_{j=0}^{n-1}a_j\sum_{i=0}^{n-1}\left(\omega_n^{j-k}\right)^i\\
\end{aligned}
$$

Ký hiệu $S\left(\omega_n^a\right)=\sum_{i=0}^{n-1}\left(\omega_n^a\right)^i$.

Khi $a=0 \pmod{n}$, $S\left(\omega_n^a\right)=n$.

Khi $a\neq 0 \pmod{n}$, ta dùng phương pháp nhân lệch pha rồi trừ (tổng cấp số nhân)

$$
\begin{aligned}
S\left(\omega_n^a\right)&=\sum_{i=0}^{n-1}\left(\omega_n^a\right)^i\\
\omega_n^a S\left(\omega_n^a\right)&=\sum_{i=1}^{n}\left(\omega_n^a\right)^i\\
S\left(\omega_n^a\right)&=\frac{\left(\omega_n^a\right)^n-\left(\omega_n^a\right)^0}{\omega_n^a-1}=0\\
\end{aligned}
$$

Nói cách khác

$$
S\left(\omega_n^a\right)=
\begin{cases}
n,&a=0\\
0,&a\neq 0
\end{cases}
$$

Thay ngược lại biểu thức ban đầu

$$
A(b_k)=\sum_{j=0}^{n-1}a_jS\left(\omega_n^{j-k}\right)=a_k\cdot n
$$

Nghĩa là với các điểm cho trước $b_i=\omega_n^{-i}$, thì biểu diễn giá trị tại điểm của $A$ là

$$
\begin{aligned}
&\left\{ (b_0,A(b_0)),(b_1,A(b_1)),\cdots,(b_{n-1},A(b_{n-1})) \right\}\\
=&\left\{ (b_0,a_0\cdot n),(b_1,a_1\cdot n),\cdots,(b_{n-1},a_{n-1}\cdot n) \right\}
\end{aligned}
$$

Tóm lại, ta lấy căn đơn vị là nghịch đảo của nó, chạy FFT một lượt trên $\{y_0,y_1,y_2,\cdots,y_{n-1}\}$, sau đó chia cho $n$ là thu được biểu diễn hệ số của $f(x)$.

#### Phương pháp 2

Ta thay trực tiếp $\omega_n^i$ vào $A(x)$.

Quá trình suy diễn tương tự như phương pháp 1, cuối cùng ta thu được $A(\omega_n^k) = \sum_{j=0}^{n-1}a_jS\left(\omega_n^{j+k}\right)$.

Khi và chỉ khi $j+k=0 \pmod{n}$ thì có $S\left(\omega_n^{j+k}\right) = n$, nếu không thì bằng $0$. Do đó $A(\omega_n^k) = a_{(n-k)\bmod n}\cdot n$.

Điều này có nghĩa là sau khi biến đổi DFT cho $\{y_0,y_1,y_2,\cdots,y_{n-1}\}$ rồi chia cho $n$, sau đó đảo ngược $n - 1$ phần tử phía sau, ta cũng có thể khôi phục biểu diễn hệ số của $f(x)$.

### Cài đặt code

Do đó hàm FFT của chúng ta có thể gộp cả DFT và IDFT làm một. Cài đặt code như sau:

???+ note "FFT bản không đệ quy (tương ứng phương pháp 1)"
    ```cpp
    /*
     * Thực hiện FFT
     * len phải có dạng 2^k
     * on == 1 là DFT, on == -1 là IDFT
     */
    void fft(Complex y[], int len, int on) {
      // Hoán vị đảo bit
      change(y, len);
      // Mô phỏng quá trình gộp, ban đầu gộp từ độ dài 1 thành độ dài 2, gộp mãi đến
      // độ dài len.
      for (int h = 2; h <= len; h <<= 1) {
        // wn: khoảng cách của căn phức đơn vị hiện tại: w^1_h
        Complex wn(cos(2 * PI / h), sin(on * 2 * PI / h));
        // Gộp, tổng cộng len / h lần.
        for (int j = 0; j < len; j += h) {
          // Tính căn phức đơn vị hiện tại, ban đầu là 1 = w^0_n, sau đó tăng theo
          // bước wn: w^1_n
          // ...
          Complex w(1, 0);
          for (int k = j; k < j + h / 2; k++) {
            // Phần bên trái và bên phải là lời giải của bài toán con
            Complex u = y[k];
            Complex t = w * y[k + h / 2];
            // Đây chính là cộng kết quả chia để trị của hai phần lại
            y[k] = u + t;
            y[k + h / 2] = u - t;
            // omega trong nửa sau của "step" chắc chắn đối nhau với omega trong
            // "nửa đầu" Điểm trên "vòng tròn đỏ" quay đủ một vòng thì "quay lại",
            // quay nửa vòng vừa đúng thành số đối Bình phương của số đối của một số
            // bằng bình phương của chính số đó
            w = w * wn;
          }
        }
      }
      // Nếu là IDFT, mỗi phần tử của ma trận nghịch đảo không chỉ lấy nghịch đảo
      // của phần tử gốc mà còn phải chia cho độ dài len.
      if (on == -1) {
        for (int i = 0; i < len; i++) {
          y[i].x /= len;
          y[i].y /= len;
        }
      }
    }
    ```

???+ note "FFT bản không đệ quy (tương ứng phương pháp 2)"
    ```cpp
    /*
     * Thực hiện FFT
     * len phải có dạng 2^k
     * on == 1 là DFT, on == -1 là IDFT
     */
    void fft(Complex y[], int len, int on) {
      change(y, len);
      for (int h = 2; h <= len; h <<= 1) {  // Mô phỏng quá trình gộp
        Complex wn(cos(2 * PI / h),
                   sin(2 * PI / h));  // Tính căn phức đơn vị hiện tại
        for (int j = 0; j < len; j += h) {
          Complex w(1, 0);  // Tính căn phức đơn vị hiện tại
          for (int k = j; k < j + h / 2; k++) {
            Complex u = y[k];
            Complex t = w * y[k + h / 2];
            y[k] = u + t;  // Đây chính là cộng kết quả chia để trị của hai phần lại
            y[k + h / 2] = u - t;
            // omega trong nửa sau của "step" chắc chắn đối nhau với omega trong
            // "nửa đầu" Điểm trên "vòng tròn đỏ" quay đủ một vòng thì "quay lại",
            // quay nửa vòng vừa đúng thành số đối Bình phương của số đối của một số
            // bằng bình phương của chính số đó
            w = w * wn;
          }
        }
      }
      if (on == -1) {
        reverse(y + 1, y + len);
        for (int i = 0; i < len; i++) {
          y[i].x /= len;
          y[i].y /= len;
        }
      }
    }
    ```

??? note "Template FFT ([HDU 1402 - A * B Problem Plus](http://acm.hdu.edu.cn/showproblem.php?pid=1402))"
    ```cpp
    --8<-- "docs/math/code/poly/fft/fft_3.cpp"
    ```

## Tài liệu tham khảo

1.  [Ghi chú thuật toán của Đào Tương (桃酱的算法笔记)](https://zhuanlan.zhihu.com/p/41867199).
