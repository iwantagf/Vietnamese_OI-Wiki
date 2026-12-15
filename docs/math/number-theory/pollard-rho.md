## Giới thiệu

Cho một số nguyên dương $N \in \mathbf{N}_{+}$, hãy tìm nhanh một [ước không tầm thường](./basic.md) của nó.

Xét thuật toán naive: các ước phân bố thành từng cặp, tất cả các ước của $N$ có thể chia làm hai phần, tức $[2, \sqrt N]$ và $[\sqrt N+1,N)$. Chỉ cần duyệt qua các số trong $[2, \sqrt N]$, rồi dựa vào phép chia là có thể tìm ra ít nhất hai ước. Độ phức tạp thời gian của phương pháp này là $O(\sqrt N)$.

Khi $N\ge10^{18}$, thời gian chạy của thuật toán này là không thể chấp nhận được, ta mong muốn có thuật toán tối ưu hơn. Một ý tưởng là dùng phương pháp ngẫu nhiên, đoán xem một số có phải là ước của $N$ hay không; nếu may mắn thì có thể tìm ra đáp án trong độ phức tạp thời gian $O(1)$, nhưng với dữ liệu $N\ge10^{18}$, xác suất đoán trúng là $\frac{1}{10^{18}}$ và số lần đoán kỳ vọng là $10^{18}$. Nếu đoán trong khoảng $[2,\sqrt N]$ thì tỷ lệ thành công sẽ lớn hơn một chút. Ta mong muốn có cách để tối ưu hóa việc đoán này.

## Thuật toán naive { #thuật-toán-ngây-thơ }

Thuật toán đơn giản nhất là duyệt $[2, \sqrt N]$.

=== "C++"
    ```cpp
    vector<int> breakdown(int N) {
      vector<int> result;
      for (int i = 2; i * i <= N; i++) {
        if (N % i == 0) {  // Nếu i chia hết N thì i là một ước nguyên tố của N.
          while (N % i == 0) N /= i;
          result.push_back(i);
        }
      }
      if (N != 1) {  // Chứng tỏ sau khi thực hiện các phép chia, N còn lại một số
                     // nguyên tố
        result.push_back(N);
      }
      return result;
    }
    ```

=== "Python"
    ```python
    def breakdown(N):
        result = []
        for i in range(2, int(sqrt(N)) + 1):
            if N % i == 0:  # Nếu i chia hết N thì i là một ước nguyên tố của N.
                while N % i == 0:
                    N //= i
                result.append(i)
        if N != 1:  # Chứng tỏ sau khi thực hiện các phép chia, N còn lại một số nguyên tố
            result.append(N)
        return result
    ```

Ta có thể chứng minh toàn bộ các phần tử trong `result` chính là tất cả các ước nguyên tố của `N`.

??? note "Chứng minh các phần tử trong `result` chính là tất cả các ước nguyên tố của $N$"
    Trước hết xét sự thay đổi của `N`. Khi vòng lặp kết thúc tại `i`, do vừa thực hiện xong phần `while(N % i == 0) N /= i` nên `i` không còn chia hết `N` nữa. Hơn nữa, mỗi lần chia bớt một ước đều đảm bảo `N` vẫn chia hết $N$. Hai điều này đảm bảo rằng khi vòng lặp bắt đầu tại `i`, `N` là một ước của $N$ và không chia hết cho bất kỳ số nguyên nào nhỏ hơn `i`.
    
    Tiếp theo chứng minh các phần tử trong `result` đều là ước của $N$. Khi vòng lặp đến `i`, điều kiện để lưu `i` vào `result` là `N % i == 0`, điều này cho thấy `i` chia hết `N`, mà đã chứng minh `N` là ước của $N$, suy ra `i` là ước của $N$. Khi vòng lặp theo `i` kết thúc, nếu `N` khác $1$ thì cũng sẽ được lưu vào `result`. Khi đó theo lập luận trên, nó cũng tất yếu là một ước của $N$.
    
    Tiếp theo chứng minh mọi phần tử trong `result` đều là số nguyên tố. Giả sử tồn tại một hợp số $K$ nằm trong `result`, khi đó tất yếu tồn tại `i` lớn hơn $1$ và không vượt quá $\sqrt K$ thỏa mãn `i` là một ước của $K$. Một số $K$ như vậy không thể được lưu vào `result` với tư cách là một `i` nào đó trong vòng lặp, vì đoạn đầu đã chỉ ra rằng khi vòng lặp chạy đến $K$, `N` không chia hết cho bất kỳ `i` nào nhỏ hơn $K$. Một số $K$ như vậy cũng không thể được thêm vào sau khi vòng lặp kết thúc, vì điều kiện thoát vòng lặp là `i * i > N`, tức là đã duyệt qua toàn bộ các `i` không vượt quá $\sqrt K$, và theo lập luận ở trên, các `i` này tuyệt đối không thể chia hết `N` hiện tại, tức là $K$.
    
    Cuối cùng chứng minh mọi ước nguyên tố của $N$ tất yếu phải xuất hiện trong `result`. Giả sử $p$ là một ước nguyên tố của $N$ nhưng không xuất hiện trong `result`. Theo phân tích trên, $p$ không thể là một `i` đã xuất hiện trong vòng lặp. Gọi `i` là giá trị `i` cuối cùng trước khi thoát vòng lặp, thì `i` nhỏ hơn hẳn $p$, mà `N` sau khi thoát vòng lặp không chia hết cho các `i` trước đó, nên $p$ chia hết `N`. Do đó `N` cuối cùng lớn hơn $1$, theo lập luận ở trên thì nó tất yếu là số nguyên tố, suy ra `N` chính bằng $p$ và chắc chắn được thêm vào `result` ở bước cuối, mâu thuẫn với giả thiết.

Cần lưu ý rằng, nếu ban đầu đã lập sẵn một bảng số nguyên tố, độ phức tạp thời gian sẽ giảm từ $O(\sqrt N)$ xuống $O(\frac {\sqrt{N}} {\ln N})$. Xem thêm thông tin về lập bảng tại [Sàng nguyên tố](./sieve.md).

Bài tập ví dụ: [CF 1445C](https://codeforces.com/problemset/problem/1445/C)

## Thuật toán Pollard Rho

### Giới thiệu

Độ phức tạp để tìm một ước không tầm thường bằng thuật toán vét cạn là $O(p)=O(\sqrt N)$, trong đó $p$ là ước nguyên tố nhỏ nhất của $N$. Trong khi đó, thuật toán Pollard Rho được giới thiệu dưới đây là một thuật toán ngẫu nhiên hóa, có thể tìm được một ước không tầm thường với độ phức tạp kỳ vọng $O(\sqrt p)=O(N^{1/4})$ (**Lưu ý**: ước không tầm thường không nhất thiết phải là ước nguyên tố).

Ý tưởng cốt lõi của nó là: với một tự ánh xạ ngẫu nhiên $f: \mathbf Z_p \rightarrow \mathbf Z_p$, xuất phát từ bất kỳ điểm nào $x_1$, tính lặp $x_n = f(x_{n-1})$, dãy sẽ đi vào chu trình trong thời gian kỳ vọng $O(\sqrt p)$. Nếu tìm được $x_i \equiv x_j \pmod p$, thì $p$ chia hết $\gcd(|x_i-x_j|, N)$, và ước chung lớn nhất này chính là một ước không tầm thường của $N$.

Để hiểu tại sao thời gian kỳ vọng để đi vào chu trình là $O(\sqrt p)$, ta có thể lấy cảm hứng từ nghịch lý ngày sinh.

### Nghịch lý ngày sinh

Không xét năm sinh (giả sử mỗi năm đều có 365 ngày), hỏi: một căn phòng cần ít nhất bao nhiêu người để xác suất có hai người trùng ngày sinh nhật đạt $50\%$?

Giải: Giả sử một năm có $n$ ngày, trong phòng có $k$ người, đánh số những người này bằng các số nguyên $1, 2,\dots, k$. Giả sử ngày sinh của mỗi người phân bố đều trong $n$ ngày và ngày sinh của hai người bất kỳ độc lập với nhau.

Gọi biến cố $k$ người có ngày sinh đôi một khác nhau là $A$, khi đó xác suất của biến cố $A$ là

$$
P(A)=\prod_{i=0}^{k-1}\frac{n-i}{n}
$$

Xác suất có ít nhất hai người trùng ngày sinh là $P(\overline A)=1-P(A)$. Theo đề bài ta có $P(\overline A)\ge\frac{1}{2}$, tức là

$$
P(A)=\prod_{i=0}^{k-1}\frac{n-i}{n} \le \frac{1}{2}
$$

Từ bất đẳng thức $1+x\le \mathrm{e}^x$, ta có

$$
P(A) \le \prod_{i=1}^{k-1}\exp\left({-\frac{i}{n}}\right)=\exp \left({-\frac{k(k-1)}{2n}}\right)
$$

Do đó

$$
\exp\left({-\dfrac{k(k-1)}{2n}}\right) \le \frac{1}{2}\implies P(A) \le \frac{1}{2}
$$

Thay $n=365$ vào, giải ra được $k\geq 23$. Vì vậy một căn phòng có ít nhất $23$ người thì xác suất để có hai người trùng ngày sinh đạt $50\%$; vì sự thật toán học này rất trái với trực giác nên người ta gọi nó là một nghịch lý.

Khi $k>56$, $n=365$, xác suất xuất hiện hai người sinh cùng ngày sẽ lớn hơn $99\%$[^ref1]. Tổng quát, trong trường hợp một năm có $n$ ngày, khi trong phòng có $\frac{1}{2}(\sqrt{8n\ln 2+1}+1)\approx \sqrt{2n\ln 2}$ người thì xác suất có ít nhất hai người trùng ngày sinh là khoảng $50\%$.

Tương tự, có thể tính được rằng khi chọn ngẫu nhiên đều một dãy các ngày sinh, kỳ vọng của số người cần thiết để lần đầu tiên gặp ngày sinh trùng lặp cũng là $O(\sqrt n)$. Gọi số người này là $X$, ta có

$$
E(X) = \sum_{x=0}^{n}P(X\ge x+1) = \sum_{x=0}^n\frac{n!}{(n-x)!n^x} = \sqrt{\frac{\pi n}{2}}+\frac23+o(1).
$$

Điều này gợi ý cho chúng ta rằng, nếu có thể chọn ngẫu nhiên một dãy số, kỳ vọng về kích thước mẫu cần thiết để xuất hiện số trùng lặp cũng là $O(\sqrt n)$.

### Dùng ước chung lớn nhất để tìm một ước

Trên thực tế, việc xây dựng một dãy số ngẫu nhiên theo modulo $p$ là không khả thi vì $p$ chính là thứ ta đang cần tìm. Do đó, ta dùng $f(x)=(x^2+c)\bmod N$ để sinh ra một dãy số giả ngẫu nhiên $\{x_i\}$: chọn ngẫu nhiên một $x_1$, đặt $x_2=f(x_1),\ x_3=f(x_2),\ \dots,\ x_i=f(x_{i-1})$, trong đó $c\in[1,N)$ là một hằng số được chọn ngẫu nhiên.

Hàm được chọn ở đây dễ tính và thường tạo ra được dãy khá ngẫu nhiên. Tuy nhiên nó không hoàn toàn ngẫu nhiên. Lấy ví dụ, đặt $N=50,\ c=6,\ x_1=1$, dữ liệu do $f(x)$ sinh ra là

$$
1, 7, 5, 31, 17, 45, 31, 17, 45, 31,\dots
$$

Có thể thấy dữ liệu từ sau $x_4$ trở đi đều lặp lại quanh $31,17,45$. Nếu sắp xếp các số này như hình dưới đây, sẽ thấy hình dạng này rất giống chữ $\rho$, thuật toán cũng từ đó mà có tên là rho.

![pollard-rho](./images/pollard-rho.svg)

Quan trọng hơn, một hàm như vậy thực sự cung cấp một tự ánh xạ trên $\mathbf Z_p$. Nghĩa là nó thỏa mãn tính chất: nếu $x\equiv y\pmod p$, thì $f(x)\equiv f(y)\pmod p$.

???+ note "Chứng minh"
    Nếu $x\equiv y\pmod p$, thì $x^2+c\equiv y^2+c\pmod p$. Lưu ý rằng $f(x)=x^2+c-k_xN$, trong đó $k_x$ là một số nguyên phụ thuộc vào $x$, và $p\mid N$, nên ta có $f(x)\equiv x^2+c\pmod p$, do đó $f(x)\equiv f(y)\pmod p$.

Là một dãy thu được bằng cách lặp lại tự ánh xạ giả ngẫu nhiên trên $\mathbf Z_p$, $\{x_n\bmod p\}$ sẽ xuất hiện lặp lại trong thời gian kỳ vọng $O(\sqrt p)$. Chỉ cần quan sát được sự lặp lại $x_i\equiv x_j\pmod p$ như vậy, ta có thể dựa vào $\gcd(|x_i-x_j|,N)$ để tìm ra một ước không tầm thường của $N$. Lưu ý rằng do chưa biết $p$, ta không có cách nào kiểm tra trực tiếp sự lặp lại; một cách kiểm tra đơn giản chính là xem $\gcd(|x_i-x_j|,N)$ có lớn hơn hẳn $1$ hay không.

Thuật toán này không phải lúc nào cũng thành công, vì $\gcd(|x_i-x_j|,N)$ có thể bằng $N$. Tức là $x_i\equiv x_j\pmod N$. Khi đó, lúc $\{x_n\bmod p\}$ lần đầu tiên bị trùng, vừa khéo $\{x_n\}$ cũng bị trùng theo. Ta không thu được ước không tầm thường nào. Hơn nữa, sau khi $\{x_n\}$ bắt đầu đi vào chu trình, việc tiếp tục lặp cũng không còn ý nghĩa gì vì sau đó chỉ lặp lại chu trình này mà thôi. Thuật toán cần báo phân tích thất bại, và phải đổi hằng số $c$ được chọn trong $f(x)$ để phân tích lại.

Theo phân tích ở trên, về mặt lý thuyết, bất kỳ hàm $f(x)$ nào thỏa mãn $\forall x \equiv y \pmod p, f(x) \equiv f(y) \pmod p$ và đảm bảo được tính giả ngẫu nhiên nhất định (ví dụ một số hàm đa thức) đều có thể dùng ở đây. Trong thực tế, chủ yếu sử dụng $f(x)=x^2+c\ (c\neq 0,-2)$.[^pseudo]

### Cài đặt

Thuật toán chúng ta cần cài đặt phải có khả năng kiểm tra nhanh trong quá trình lặp xem $\{x_n\bmod p\}$ đã xuất hiện trùng lặp hay chưa. Coi $f$ như các cạnh trên đồ thị có hướng có tập đỉnh là $\mathbf Z_p$, thực chất thứ ta cần cài đặt là một thuật toán phát hiện chu trình. Chỉ là đổi phép kiểm tra bằng nhau thành kiểm tra xem $\gcd(|x_i-x_j|,N)$ có lớn hơn $1$ hay không.

#### Phát hiện chu trình Floyd

Giả sử có hai người đang chạy đua, A chạy nhanh và B chạy chậm; sau một khoảng thời gian nhất định, A chắc chắn sẽ gặp B, và khi gặp nhau, tổng quãng đường A chạy được trừ đi tổng quãng đường B chạy được chắc chắn là bội của độ dài vòng chạy.

Đặt $a=f(0),b=f(f(0))$, mỗi lần cập nhật $a=f(a),b=f(f(b))$, chỉ cần kiểm tra trong quá trình cập nhật xem $a$ và $b$ có bằng nhau không; nếu bằng nhau thì đã xuất hiện chu trình.

Mỗi lần ta gán $d=\gcd(|x_i-x_j|,N)$, kiểm tra xem $d$ có thỏa mãn $1< d< N$ không; nếu thỏa mãn có thể trả về trực tiếp $d$. Nếu $d=N$, chứng tỏ $\{x_i\}$ đã tạo thành chu trình, khi đã tạo chu trình thì không thể thao tác tiếp được nữa, trả về trực tiếp chính $N$, và ở bước sau điều chỉnh hằng số ngẫu nhiên $c$ để phân tích lại.

??? note "Thuật toán Pollard Rho dựa trên phát hiện chu trình Floyd"
    === "C++"
        ```cpp
        ll Pollard_Rho(ll N) {
          if (N == 4)
            return 2;  // Vì lúc đầu nhảy hai bước nên cần xử lý riêng trường hợp 4
          ll c = rand() % (N - 1) + 1;
          ll t = f(0, c, N);
          ll r = f(f(0, c, N), c, N);
          while (t != r) {
            ll d = gcd(abs(t - r), N);
            if (d > 1) return d;
            t = f(t, c, N);
            r = f(f(r, c, N), c, N);
          }
          return N;
        }
        ```
    
    === "Python"
        ```python
        import random
        
        
        def Pollard_Rho(N):
            if N == 4:
                return 2  # Vì lúc đầu nhảy hai bước nên cần xử lý riêng trường hợp 4
            c = random.randint(1, N - 1)
            t = f(0, c, N)
            r = f(f(0, c, N), c, N)
            while t != r:
                d = gcd(abs(t - r), N)
                if d > 1:
                    return d
                t = f(t, c, N)
                r = f(f(r, c, N), c, N)
            return N
        ```

#### Phát hiện chu trình Brent

Trên thực tế, thuật toán phát hiện chu trình Floyd có thể được cải tiến về mặt hằng số. Thuật toán phát hiện chu trình Brent tăng dần $k$ bắt đầu từ $k=1$; ở lượt thứ $k$, giữ A đứng yên tại chỗ, cho B tiến lên phía trước $2^k$ bước; nếu trong quá trình đó B gặp A thì chứng tỏ đã tìm được chu trình, ngược lại dịch chuyển tức thời A tới vị trí của B, rồi tiếp tục lượt tiếp theo.

Có thể chứng minh[^brent] rằng số lần gọi $f$ trước khi tìm thấy chu trình theo cách này không bao giờ lớn hơn thuật toán phát hiện chu trình Floyd. Các thử nghiệm trong bài báo gốc cho thấy thời gian trung bình của phát hiện chu trình Brent giảm $24\%$ so với phát hiện chu trình Floyd.

#### Tối ưu hóa bằng nhân đôi

Dù là phát hiện chu trình Floyd hay phát hiện chu trình Brent thì số lần lặp đều là $O(\sqrt p)$. Tuy nhiên, việc dùng $\gcd$ ở mỗi lần lặp để kiểm tra có tạo chu trình hay không sẽ làm chậm tốc độ chạy của thuật toán. Ta có thể dùng phép nhân tích lũy để giảm số lần tính $\gcd$.

Nói một cách đơn giản, nếu $\gcd(a,N)>1$, thì $\gcd(ab\bmod N,N)=\gcd(ab,N)>1$ đúng với mọi $b\in\mathbf N_+$. Nghĩa là, nếu tính được $\gcd(\prod |x_i-x_j| \bmod N,N)>1$, thì tất yếu có một cặp $(x_i,x_j)$ trong đó thỏa mãn $\gcd(|x_i-x_j|,N)>1$. Nếu tích này tại một thời điểm nào đó bằng $0$, thì phân tích thất bại, thoát ra và trả về chính $N$.

Nếu cứ mỗi $k$ cặp mới tính $\gcd$ một lần, thì độ phức tạp thuật toán giảm xuống $O(\sqrt p+k^{-1}\sqrt p\log N)$, trong đó $\log N$ là chi phí cho một lần tính $\gcd$. Nhận thấy khi $k$ và $\log N$ xấp xỉ cùng bậc, ta thu được độ phức tạp kỳ vọng $O(\sqrt p)$. Trong cài đặt thực tế, đa số chọn $k=127$.

Dưới đây cung cấp cài đặt thuật toán Pollard Rho sử dụng phát hiện chu trình Brent kết hợp tối ưu hóa bằng nhân đôi.

??? note "Cài đặt"
    === "C++"
        ```cpp
        ll Pollard_Rho(ll x) {
          ll t = 0;
          ll c = rand() % (x - 1) + 1;
          ll s = t;
          int step = 0, goal = 1;
          ll val = 1;
          for (goal = 1;; goal <<= 1, s = t, val = 1) {
            for (step = 1; step <= goal; ++step) {
              t = f(t, c, x);
              val = val * abs(t - s) % x;
              // Nếu val bằng 0, thoát ra để phân tích lại
              if (!val) return x;
              if (step % 127 == 0) {
                ll d = gcd(val, x);
                if (d > 1) return d;
              }
            }
            ll d = gcd(val, x);
            if (d > 1) return d;
          }
        }
        ```
    
    === "Python"
        ```python
        from random import randint
        from math import gcd
        
        
        def Pollard_Rho(x):
            c = randint(1, x - 1)
            s = t = f(0, c, x)
            goal = val = 1
            while True:
                for step in range(1, goal + 1):
                    t = f(t, c, x)
                    val = val * abs(t - s) % x
                    if val == 0:
                        return x  # Nếu val bằng 0, thoát ra để phân tích lại
                    if step % 127 == 0:
                        d = gcd(val, x)
                        if d > 1:
                            return d
                d = gcd(val, x)
                if d > 1:
                    return d
                s = t
                goal <<= 1
                val = 1
        ```

#### Độ phức tạp

Số lần lặp kỳ vọng trong thuật toán Pollard Rho là $O(\sqrt p)$, với $p$ là ước nguyên tố nhỏ nhất của $N$. Trong cài đặt cụ thể, dù dùng phát hiện chu trình Floyd hay phát hiện chu trình Brent, nếu không dùng tối ưu hóa bằng nhân đôi thì độ phức tạp kỳ vọng đều là $O(\sqrt p\log N)$; sau khi thêm tối ưu hóa bằng nhân đôi, có thể đạt được xấp xỉ độ phức tạp kỳ vọng $O(\sqrt p)$.

Đáng nói là phân tích ở trên dựa trên hàm tự ánh xạ hoàn toàn ngẫu nhiên, nhưng thuật toán Pollard Rho thực tế lại sử dụng hàm giả ngẫu nhiên, nên thuật toán này không có phân tích độ phức tạp chặt chẽ, nhưng trong thực tế thường chạy khá nhanh.

#### Bài tập ví dụ: Tìm ước nguyên tố lớn nhất của một số

Bài tập ví dụ: [P4718【Mẫu】Thuật toán Pollard-Rho](https://www.luogu.com.cn/problem/P4718)

Với một số $n$, dùng [thuật toán Miller–Rabin](./prime.md#kiểm-tra-tính-nguyên-tố-millerrabin) để kiểm tra xem có phải số nguyên tố hay không; nếu đúng thì có thể trả về trực tiếp, ngược lại dùng thuật toán Pollard Rho tìm một ước $p$, chia $n$ cho ước $p$. Sau đó phân tích đệ quy $n$ và $p$, dùng Miller–Rabin kiểm tra xem có xuất hiện ước nguyên tố không, rồi cập nhật bằng max\_factor là có thể tìm được ước nguyên tố lớn nhất. Vì dữ liệu của bài này quá lớn, phương pháp phát hiện chu trình Floyd không đủ nhanh, nên ở đây áp dụng phương pháp tối ưu hóa bằng nhân đôi.

??? note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/pollard-rho/pollard-rho_1.cpp"
    ```

## Tài liệu tham khảo và liên kết

[^ref1]: <https://en.wikipedia.org/wiki/Birthday_problem#Reverse_problem>

[^pseudo]: Menezes, Alfred J.; van Oorschot, Paul C.; Vanstone, Scott A. (2001). Handbook of Applied Cryptography. Section 3.11 and 3.12.

[^brent]: Brent, R. P. (1980), An improved Monte Carlo factorization algorithm, BIT Numerical Mathematics, 20(2): 176–184, doi:10.1007/BF01933190
