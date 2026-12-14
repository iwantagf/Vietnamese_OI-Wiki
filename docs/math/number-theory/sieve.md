author: inkydragon, TravorLZH, YOYO-UIAT, wood3, shuzhouliu, Mr-Python-in-China, HeRaNO, weilycoder

## Sàng số nguyên tố

### Giới thiệu

Nếu chúng ta muốn biết có bao nhiêu số nguyên tố nhỏ hơn hoặc bằng $n$ thì sao?

Một ý tưởng tự nhiên là kiểm tra lần lượt từng số nhỏ hơn hoặc bằng $n$ xem có phải là số nguyên tố hay không. Cách làm vét cạn này rõ ràng không thể đạt được độ phức tạp tối ưu.

### Sàng Eratosthenes

#### Quá trình

Với mọi số nguyên dương $n$ lớn hơn $1$, các bội gấp $x$ lần của nó đều là hợp số ($x > 1$). Lợi dụng kết luận này, có thể tránh được nhiều phép kiểm tra không cần thiết.

Nếu chúng ta xét từng số từ nhỏ đến lớn, đồng thời đánh dấu tất cả các bội (lớn hơn chính nó) của số hiện tại là hợp số, thì khi kết thúc quá trình, những số chưa bị đánh dấu chính là số nguyên tố.

#### Cài đặt

=== "C++"
    ```cpp
    vector<int> prime;
    bool is_prime[N];
    
    void Eratosthenes(int n) {
      is_prime[0] = is_prime[1] = false;
      for (int i = 2; i <= n; ++i) is_prime[i] = true;
      for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) {
          prime.push_back(i);
          if ((long long)i * i > n) continue;
          for (int j = i * i; j <= n; j += i)
            // Vì các bội số từ 2 đến i - 1 đã được sàng trước đó, ở đây bắt đầu trực tiếp từ
            // bội của i để tăng tốc độ chạy
            is_prime[j] = false;  // Các số là bội của i đều không phải số nguyên tố
        }
      }
    }
    ```

=== "Python"
    ```python
    prime = []
    is_prime = [False] * N
    
    
    def Eratosthenes(n):
        is_prime[0] = is_prime[1] = False
        for i in range(2, n + 1):
            is_prime[i] = True
        for i in range(2, n + 1):
            if is_prime[i]:
                prime.append(i)
                if i * i > n:
                    continue
                for j in range(i * i, n + 1, i):
                    is_prime[j] = False
    ```

Trên đây là **Sàng Eratosthenes**, độ phức tạp thời gian là $O(n\log\log n)$.

???+ note "Chứng minh"
    Bây giờ chúng ta hãy xem quá trình suy diễn:
    
    Nếu mỗi thao tác trên mảng tốn 1 đơn vị thời gian, thì độ phức tạp thời gian là:
    
    $$
    O\left(\sum_{k=1}^{\pi(n)}{\frac{n}{p_k}}\right)=O\left(n\sum_{k=1}^{\pi(n)}{\frac{1}{p_k}}\right)
    $$
    
    Trong đó $p_k$ biểu thị số nguyên tố nhỏ thứ $k$, $\pi(n)$ biểu thị số lượng số nguyên tố $\le n$. $\sum_{k=1}^{\pi(n)}$ biểu thị vòng lặp for thứ nhất, với cận trên của tổng $\pi(n)$ là số lần `if (prime[i])` đi vào nhánh true; $\frac{n}{p_k}$ biểu thị số lần thực thi của vòng lặp for thứ hai.
    
    Theo định lý Mertens thứ hai, tồn tại hằng số $B_1$ sao cho:
    
    $$
    \sum_{k=1}^{\pi(n)}{\frac{1}{p_k}}=\log\log n+B_1+O\left(\frac{1}{\log n}\right)
    $$
    
    Do đó độ phức tạp thời gian của **Sàng Eratosthenes** là $O(n\log\log n)$. Tiếp theo chúng ta chứng minh phiên bản yếu hơn của định lý Mertens thứ hai $\sum_{k\le\pi(n)}1/p_k=O(\log\log n)$:
    
    Theo $\pi(n)=\Theta(n/\log n)$, có thể biết số nguyên tố thứ $n$ có độ lớn là $\Theta(n\log n)$. Từ đó ta có
    
    $$
    \begin{aligned}
    \sum_{k=1}^{\pi(n)}{\frac{1}{p_k}}
    &=O\left(\sum_{k=2}^{\pi(n)}{\frac{1}{k\log k}}\right) \\
    &=O\left(\int_2^{\pi(n)}{\frac{\mathrm dx}{x\log x}}\right) \\
    &=O(\log\log\pi(n))=O(\log\log n)
    \end{aligned}
    $$
    
    Tất nhiên, cách làm trên vẫn chưa đủ hiệu quả; áp dụng một vài phương pháp dưới đây có thể cải thiện đôi chút hiệu suất thực thi của thuật toán.

#### Sàng đến căn bậc hai

Rõ ràng, để tìm tất cả các số nguyên tố cho đến $n$, chỉ cần thực hiện sàng đối với các số nguyên tố không vượt quá $\sqrt n$ là đủ.

=== "C++"
    ```cpp
    vector<int> prime;
    bool is_prime[N];
    
    void Eratosthenes(int n) {
      is_prime[0] = is_prime[1] = false;
      for (int i = 2; i <= n; ++i) is_prime[i] = true;
      // i * i <= n nghĩa là i <= sqrt(n)
      for (int i = 2; i * i <= n; ++i) {
        if (is_prime[i])
          for (int j = i * i; j <= n; j += i) is_prime[j] = false;
      }
      for (int i = 2; i <= n; ++i)
        if (is_prime[i]) prime.push_back(i);
    }
    ```

=== "Python"
    ```python
    prime = []
    is_prime = [False] * N
    
    
    def Eratosthenes(n):
        is_prime[0] = is_prime[1] = False
        for i in range(2, n + 1):
            is_prime[i] = True
        # Cho i lặp đến <= sqrt(n)
        for i in range(2, isqrt(n) + 1):  # `isqrt` là hàm mới thêm từ Python 3.8
            if is_prime[i]:
                for j in range(i * i, n + 1, i):
                    is_prime[j] = False
        for i in range(2, n + 1):
            if is_prime[i]:
                prime.append(i)
    ```

Cách tối ưu này không ảnh hưởng đến độ phức tạp thời gian tiệm cận; thực tế khi lặp lại chứng minh trên, chúng ta sẽ thu được $n \ln \ln \sqrt n + o(n)$, theo tính chất của logarit thì chúng có cùng độ lớn tiệm cận, nhưng số lượng phép tính sẽ giảm đi rõ rệt.

#### Chỉ sàng số lẻ

Vì các số chẵn ngoại trừ 2 đều là hợp số, nên có thể bỏ qua trực tiếp chúng và chỉ xét các số lẻ.

Thứ nhất, làm như vậy giúp giảm một nửa nhu cầu bộ nhớ; thứ hai, số lượng thao tác cần thiết cũng giảm khoảng một nửa.

#### Giảm dung lượng bộ nhớ

Chúng ta nhận thấy khi sàng chỉ cần mảng kiểu `bool`. Một phần tử của mảng `bool` thường chiếm $1$ byte (tức $8$ bit), nhưng để lưu một giá trị boolean thì chỉ cần $1$ bit là đủ.

Chúng ta có thể sử dụng kiến thức về [Thao tác bit](../bit.md) để nén mỗi giá trị boolean vào một bit, nhờ đó chỉ cần dùng $n$ bit (tức $\dfrac n 8$ byte) thay vì $n$ byte, giúp giảm đáng kể dung lượng bộ nhớ tiêu thụ. Cách này được gọi là "nén cấp độ bit" (bit-level compression).

Đáng chú ý là có sẵn các cấu trúc dữ liệu tự động thực hiện nén cấp độ bit, như `vector<bool>` và `bitset<>` trong C++.

Ngoài ra, `vector<bool>` và `bitset<>` còn giúp tối ưu hằng số cho chương trình; sàng Eratosthenes với độ phức tạp thời gian $O(n \log \log n)$ sau khi tối ưu bằng `bitset<>` hoặc `vector<bool>` thậm chí có hiệu năng vượt qua sàng Euler có độ phức tạp thời gian $O(n)$.

Xem thêm [bitset: Kết hợp với sàng Eratosthenes](../../lang/csl/bitset.md#kết-hợp-với-sàng-eratosthenes).

#### Sàng phân khối

Từ tối ưu "Sàng đến căn bậc hai", có thể thấy không cần thiết phải giữ toàn bộ mảng `is_prime[1...n]` trong suốt quá trình. Để thực hiện sàng, chỉ cần giữ lại các số nguyên tố đến $\sqrt n$ là đủ, tức là `prime[1...sqrt(n)]`. Sau đó chia toàn bộ phạm vi thành các khối và thực hiện sàng riêng cho từng khối. Như vậy, chúng ta không cần giữ nhiều khối cùng lúc trong bộ nhớ, đồng thời CPU có thể xử lý bộ nhớ đệm (cache) tốt hơn.

Đặt $s$ là một hằng số quyết định kích thước của khối, khi đó chúng ta có $\lfloor {\frac n s} \rfloor + 1$ khối, và khối $k$ ($k = 0 \dots \lfloor {\frac n s} \rfloor$) chứa các số trong đoạn $[ks, ks + s - 1]$. Chúng ta có thể xử lý lần lượt từng khối, tức là với mỗi khối $k$, chúng ta sẽ duyệt qua tất cả các số nguyên tố (từ $1$ đến $\sqrt n$) và dùng chúng để sàng.

Cần lưu ý rằng chúng ta cần điều chỉnh nhẹ chiến lược khi xử lý các số đầu tiên: thứ nhất, nên giữ lại tất cả các số nguyên tố trong $[1, \sqrt n]$; thứ hai, các số $0$ và $1$ cần được đánh dấu là không phải số nguyên tố. Khi xử lý khối cuối cùng, không được quên rằng số cuối cùng $n$ không nhất thiết nằm ở cuối khối.

Cài đặt dưới đây sử dụng sàng phân khối để đếm số lượng số nguyên tố nhỏ hơn hoặc bằng $n$.

???+ note "Cài đặt"
    ```cpp
    int count_primes(int n) {
      constexpr static int S = 10000;
      vector<int> primes;
      int nsqrt = sqrt(n);
      vector<char> is_prime(nsqrt + 1, true);
      for (int i = 2; i <= nsqrt; i++) {
        if (is_prime[i]) {
          primes.push_back(i);
          for (int j = i * i; j <= nsqrt; j += i) is_prime[j] = false;
        }
      }
      int result = 0;
      vector<char> block(S);
      for (int k = 0; k * S <= n; k++) {
        fill(block.begin(), block.end(), true);
        int start = k * S;
        for (int p : primes) {
          int start_idx = (start + p - 1) / p;
          int j = max(start_idx, p) * p - start;
          for (; j < S; j += p) block[j] = false;
        }
        if (k == 0) block[0] = block[1] = false;
        for (int i = 0; i < S && start + i <= n; i++) {
          if (block[i]) result++;
        }
      }
      return result;
    }
    ```

Độ phức tạp thời gian tiệm cận của sàng phân khối giống với sàng Eratosthenes (trừ khi kích thước khối quá nhỏ), nhưng bộ nhớ cần thiết sẽ giảm xuống còn $O(\sqrt{n} + S)$ và đạt được hiệu quả cache tốt hơn.
Mặt khác, đối với mỗi cặp khối và số nguyên tố trong đoạn $[1, \sqrt{n}]$ đều phải thực hiện phép chia, và đối với các khối nhỏ thì tình huống này sẽ tệ hơn nhiều.
Do đó, cần giữ sự cân bằng khi chọn hằng số $S$.

Kích thước khối $S$ lấy trong khoảng từ $10^4$ đến $10^5$ có thể đạt được tốc độ tốt nhất.

### Sàng tuyến tính

Sàng Eratosthenes vẫn còn không gian để tối ưu, vì nó sẽ đánh dấu lặp lại một hợp số nhiều lần. Có cách nào bỏ qua các bước vô nghĩa này không? Câu trả lời là có.

Nếu mỗi hợp số chỉ bị đánh dấu đúng một lần, thì độ phức tạp thời gian có thể giảm xuống còn $O(n)$.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        vector<int> pri;
        bool not_prime[N];
        
        void pre(int n) {
          for (int i = 2; i <= n; ++i) {
            if (!not_prime[i]) {
              pri.push_back(i);
            }
            for (int pri_j : pri) {
              if (i * pri_j > n) break;
              not_prime[i * pri_j] = true;
              if (i % pri_j == 0) {
                // i % pri_j == 0
                // Nói cách khác, i trước đó đã được sàng bởi pri_j
                // Do các số nguyên tố trong pri được sắp xếp từ nhỏ đến lớn, nên tích của i với các số nguyên tố khác chắc chắn sẽ bị
                // bội của pri_j sàng mất, không cần phải sàng trước ở đây nữa, nên chỉ cần break
                // là được
                break;
              }
            }
          }
        }
        ```
    
    === "Python"
        ```python
        pri = []
        not_prime = [False] * N
        
        
        def pre(n):
            for i in range(2, n + 1):
                if not not_prime[i]:
                    pri.append(i)
                for pri_j in pri:
                    if i * pri_j > n:
                        break
                    not_prime[i * pri_j] = True
                    if i % pri_j == 0:
                        """
                        i % pri_j == 0
                        Nói cách khác, i trước đó đã được sàng bởi pri_j
                        Do các số nguyên tố trong pri được sắp xếp từ nhỏ đến lớn, nên tích của i với các số nguyên tố khác chắc chắn sẽ bị
                        bội của pri_j sàng mất, không cần phải sàng trước ở đây nữa, nên chỉ cần break
                        là được
                        """
                        break
        ```

**Sàng tuyến tính** ở trên còn được gọi là **Sàng Euler**.

???+ note "Lưu ý"
    Chú ý rằng khi sàng tìm số nguyên tố đồng thời cũng thu được ước nguyên tố nhỏ nhất của mỗi số.

## Sàng hàm phi Euler

Nhận thấy trong sàng tuyến tính, mỗi hợp số đều bị sàng bởi ước nguyên tố nhỏ nhất của nó. Chẳng hạn đặt $p_1$ là ước nguyên tố nhỏ nhất của $n$, $n' = \frac{n}{p_1}$, khi đó trong quá trình sàng tuyến tính, $n$ bị sàng thông qua $n' \times p_1$.

Quan sát quá trình sàng tuyến tính, chúng ta còn cần xử lý hai phần, dưới đây xét các trường hợp của $n' \bmod p_1$.

Nếu $n' \bmod p_1 = 0$, thì $n'$ chứa tất cả các ước nguyên tố của $n$.

$$
\begin{aligned}
\varphi(n) & = n \times \prod_{i = 1}^s{\frac{p_i - 1}{p_i}} \\\\
& = p_1 \times n' \times \prod_{i = 1}^s{\frac{p_i - 1}{p_i}} \\\\
& = p_1 \times \varphi(n')
\end{aligned}
$$

Còn nếu $n' \bmod p_1 \neq 0$, lúc này $n'$ và $p_1$ nguyên tố cùng nhau, theo tính chất của hàm phi Euler, ta có:

$$
\begin{aligned}
\varphi(n) & = \varphi(p_1) \times \varphi(n') \\\\
& = (p_1 - 1) \times \varphi(n')
\end{aligned}
$$

### Cài đặt

=== "C++"
    ```cpp
    vector<int> pri;
    bool not_prime[N];
    int phi[N];
    
    void pre(int n) {
      phi[1] = 1;
      for (int i = 2; i <= n; i++) {
        if (!not_prime[i]) {
          pri.push_back(i);
          phi[i] = i - 1;
        }
        for (int pri_j : pri) {
          if (i * pri_j > n) break;
          not_prime[i * pri_j] = true;
          if (i % pri_j == 0) {
            phi[i * pri_j] = phi[i] * pri_j;
            break;
          }
          phi[i * pri_j] = phi[i] * phi[pri_j];
        }
      }
    }
    ```

=== "Python"
    ```python
    pri = []
    not_prime = [False] * N
    phi = [0] * N
    
    
    def pre(n):
        phi[1] = 1
        for i in range(2, n + 1):
            if not not_prime[i]:
                pri.append(i)
                phi[i] = i - 1
            for pri_j in pri:
                if i * pri_j > n:
                    break
                not_prime[i * pri_j] = True
                if i % pri_j == 0:
                    phi[i * pri_j] = phi[i] * pri_j
                    break
                phi[i * pri_j] = phi[i] * phi[pri_j]
    ```

## Sàng hàm Möbius

### Định nghĩa

Theo định nghĩa của hàm Möbius, đặt $n$ là một hợp số, $p_1$ là ước nguyên tố nhỏ nhất của $n$, $n'=\frac{n}{p_1}$, ta có:

$$
\mu(n)=
\begin{cases}
    0 & n' \bmod p_1 = 0\\\\
    -\mu(n') & \text{otherwise}
\end{cases}
$$

Nếu $n$ là số nguyên tố, ta có $\mu(n)=-1$.

### Cài đặt

=== "C++"
    ```cpp
    vector<int> pri;
    bool not_prime[N];
    int mu[N];
    
    void pre(int n) {
      mu[1] = 1;
      for (int i = 2; i <= n; ++i) {
        if (!not_prime[i]) {
          mu[i] = -1;
          pri.push_back(i);
        }
        for (int pri_j : pri) {
          if (i * pri_j > n) break;
          not_prime[i * pri_j] = true;
          if (i % pri_j == 0) {
            mu[i * pri_j] = 0;
            break;
          }
          mu[i * pri_j] = -mu[i];
        }
      }
    }
    ```

=== "Python"
    ```python
    pri = []
    not_prime = [False] * N
    mu = [0] * N
    
    
    def pre(n):
        mu[1] = 1
        for i in range(2, n + 1):
            if not not_prime[i]:
                pri.append(i)
                mu[i] = -1
            for pri_j in pri:
                if i * pri_j > n:
                    break
                not_prime[i * pri_j] = True
                if i % pri_j == 0:
                    mu[i * pri_j] = 0
                    break
                mu[i * pri_j] = -mu[i]
    ```

## Sàng số lượng ước

Dùng $d_i$ để biểu thị số lượng ước của $i$, $num_i$ biểu thị số lần xuất hiện của ước nguyên tố nhỏ nhất của $i$.

### Định lý số lượng ước

Định lý: Nếu $n=\prod_{i=1}^m p_i^{c_i}$ thì $d_i=\prod_{i=1}^m (c_i+1)$.

Chứng minh: Chúng ta biết các ước của $p_i^{c_i}$ gồm $p_i^0,p_i^1,\dots ,p_i^{c_i}$, tổng cộng có $c_i+1$ ước; theo quy tắc nhân, số lượng ước của $n$ chính là $\prod_{i=1}^m (c_i+1)$.

### Cài đặt

Vì $d_i$ là hàm nhân tính, nên có thể sử dụng sàng tuyến tính.

Ở đây giới thiệu ngắn gọn nguyên lý cài đặt bằng sàng tuyến tính.

1.  Khi $i$ là số nguyên tố, $\textit{num}_i \gets 1,\textit{d}_i \gets 2$, đồng thời đặt $q = \left\lfloor \dfrac {i}{p} \right\rfloor$, trong đó $p$ là ước nguyên tố nhỏ nhất của $i$.
2.  Khi $p$ là ước nguyên tố của $q$, $\textit{num}_i \gets \textit{num}_q + 1,\textit{d}_i \gets \dfrac{\textit{d}_q}{\textit{num}_i} \times (\textit{num}_i + 1)$.
3.  Khi $p,q$ nguyên tố cùng nhau, $\textit{num}_i \gets 1,\textit{d}_i \gets \textit{d}_q \times (\textit{num}_i+1)$.

=== "C++"
    ```cpp
    vector<int> pri;
    bool not_prime[N];
    int d[N], num[N];
    
    void pre(int n) {
      d[1] = 1;
      for (int i = 2; i <= n; ++i) {
        if (!not_prime[i]) {
          pri.push_back(i);
          d[i] = 2;
          num[i] = 1;
        }
        for (int pri_j : pri) {
          if (i * pri_j > n) break;
          not_prime[i * pri_j] = true;
          if (i % pri_j == 0) {
            num[i * pri_j] = num[i] + 1;
            d[i * pri_j] = d[i] / num[i * pri_j] * (num[i * pri_j] + 1);
            break;
          }
          num[i * pri_j] = 1;
          d[i * pri_j] = d[i] * 2;
        }
      }
    }
    ```

=== "Python"
    ```python
    pri = []
    not_prime = [False] * N
    d = [0] * N
    num = [0] * N
    
    
    def pre(n):
        d[1] = 1
        for i in range(2, n + 1):
            if not not_prime[i]:
                pri.append(i)
                d[i] = 2
                num[i] = 1
            for pri_j in pri:
                if i * pri_j > n:
                    break
                not_prime[i * pri_j] = True
                if i % pri_j == 0:
                    num[i * pri_j] = num[i] + 1
                    d[i * pri_j] = d[i] // num[i * pri_j] * (num[i * pri_j] + 1)
                    break
                num[i * pri_j] = 1
                d[i * pri_j] = d[i] * 2
    ```

## Sàng tổng các ước

$f_i$ biểu thị tổng các ước của $i$, $g_i$ biểu thị tổng $p^0+p^1+p^2+\dots p^k$ của ước nguyên tố nhỏ nhất của $i$.

### Cài đặt

=== "C++"
    ```cpp
    vector<int> pri;
    bool not_prime[N];
    int g[N], f[N];
    
    void pre(int n) {
      g[1] = f[1] = 1;
      for (int i = 2; i <= n; ++i) {
        if (!not_prime[i]) {
          pri.push_back(i);
          g[i] = i + 1;
          f[i] = i + 1;
        }
        for (int pri_j : pri) {
          if (i * pri_j > n) break;
          not_prime[i * pri_j] = true;
          if (i % pri_j == 0) {
            g[i * pri_j] = g[i] * pri_j + 1;
            f[i * pri_j] = f[i] / g[i] * g[i * pri_j];
            break;
          }
          f[i * pri_j] = f[i] * f[pri_j];
          g[i * pri_j] = 1 + pri_j;
        }
      }
    }
    ```

=== "Python"
    ```python
    pri = []
    not_prime = [False] * N
    f = [0] * N
    g = [0] * N
    
    
    def pre(n):
        g[1] = f[1] = 1
        for i in range(2, n + 1):
            if not not_prime[i]:
                pri.append(i)
                g[i] = i + 1
                f[i] = i + 1
            for pri_j in pri:
                if i * pri_j > n:
                    break
                not_prime[i * pri_j] = True
                if i % pri_j == 0:
                    g[i * pri_j] = g[i] * pri_j + 1
                    f[i * pri_j] = f[i] // g[i] * g[i * pri_j]
                    break
                f[i * pri_j] = f[i] * f[pri_j]
                g[i * pri_j] = 1 + pri_j
    ```

## Hàm nhân tính tổng quát

Nếu một [hàm nhân tính](./basic.md#hàm-nhân-tính) $f$ thỏa mãn: với mọi số nguyên tố $p$ và số nguyên dương $k$, có thể tính $f(p^k)$ trong thời gian đa thức bậc thấp theo $k$, thì có thể sàng ra các giá trị $f(1),f(2),\dots,f(n)$ trong thời gian $O(n)$.

Giả sử phân tích thừa số nguyên tố của hợp số $n$ là $\prod_{i=1}^k p_i^{\alpha_i}$, trong đó $p_1<p_2<\dots<p_k$ là các số nguyên tố, trong sàng tuyến tính ta lưu $g_n=p_1^{\alpha_1}$; nếu $n$ bị sàng bởi $x\cdot p$ ($p$ là số nguyên tố), thì $g$ thỏa mãn công thức truy hồi sau:

$$
g_n=
\begin{cases}
    g_x\cdot p & x\bmod p=0\\\\
    p & \text{otherwise}
\end{cases}
$$

Nếu $n=g_n$, chứng tỏ $n$ chính là lũy thừa của một số nguyên tố nào đó, có thể tính $f(n)$ trong $O(1)$; ngược lại, $f(n)=f(\frac{n}{g_n})\cdot f(g_n)$.

**Một phần nội dung mục này được dịch từ bài viết [Решето Эратосфена](http://e-maxx.ru/algo/eratosthenes_sieve) và bản dịch tiếng Anh [Sieve of Eratosthenes](https://cp-algorithms.com/algebra/sieve-of-eratosthenes.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**
