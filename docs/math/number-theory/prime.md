author: Ir1d, Tiphereth-A, c-forrest, Xeonacid, Enter-tainer, StudyingFather, iamtwz, ksyx, Marcythm, MegaOwIer, 383494, Alpacabla, HeRaNO, abc1763613206, alphagocc, Backl1ght, CCXXXI, drkelo, Early0v0, Great-designer, greyqz, GuanghaoYe, H-J-Granger, HHH2309, isdanni, kenlig, lazyasn, Menci, ouuan, r-value, shawlleyw, shopee-jin, shuzhouliu, Siger Young, TrisolarisHD, untitledunrevised, void-mian, Voileexperiments, weilycoder, xtlsoft, yusancky, YuzhenQin1, sun2snow

Định nghĩa về số nguyên tố và hợp số, xem [Cơ sở lý thuyết số](./basic.md).

Hàm đếm số nguyên tố: số lượng các số nguyên tố nhỏ hơn hoặc bằng $x$, ký hiệu là $\pi(x)$. Khi $x$ tăng lên, có kết quả xấp xỉ sau: $\pi(x) \sim \dfrac{x}{\ln(x)}$.

## Kiểm tra tính nguyên tố

**Kiểm tra tính nguyên tố** (Primality test) có thể được sử dụng để xác định xem một số tự nhiên cho trước có phải là số nguyên tố hay không.

Có hai loại kiểm tra tính nguyên tố:

1.  Kiểm tra tất định: xác định chắc chắn tuyệt đối một số có phải là số nguyên tố hay không. Các ví dụ phổ biến bao gồm chia thử, kiểm tra Lucas–Lehmer và chứng minh tính nguyên tố bằng đường cong elliptic.
2.  Kiểm tra xác suất: thường nhanh hơn nhiều so với kiểm tra tất định, nhưng có khả năng (mặc dù xác suất rất nhỏ) nhận diện nhầm [hợp số](./basic.md#số-nguyên-tố-và-hợp-số) thành số nguyên tố (mặc dù điều ngược lại không xảy ra). Do đó, các số vượt qua kiểm tra tính nguyên tố xác suất được gọi là **số có thể nguyên tố** (probable prime), cho đến khi tính nguyên tố của chúng được chứng minh một cách tất định. Còn các số vượt qua kiểm tra nhưng thực chất là hợp số được gọi là **số giả nguyên tố** (pseudoprime). Có nhiều loại số giả nguyên tố cụ thể, phổ biến nhất là số giả nguyên tố Fermat, là các hợp số thỏa mãn định lý nhỏ Fermat. Các ví dụ phổ biến về kiểm tra xác suất bao gồm kiểm tra Miller–Rabin.

### Chia thử

Cách làm vét cạn tự nhiên là có thể duyệt từng số từ nhỏ đến lớn để xem có chia hết hay không.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        bool isPrime(int a) {
          if (a < 2) return false;
          for (int i = 2; i < a; ++i)
            if (a % i == 0) return false;
          return true;
        }
        ```
    
    === "Python"
        ```python
        def isPrime(a):
            if a < 2:
                return False
            for i in range(2, a):
                if a % i == 0:
                    return False
            return True
        ```

Làm như vậy rất chắc chắn, nhưng có thực sự cần thiết phải kiểm tra từng số một không?

Dễ dàng nhận thấy: nếu $x$ là ước của $a$, thì $\frac{a}{x}$ cũng là ước của $a$.

Kết luận này cho chúng ta biết rằng đối với mỗi cặp $(x, \frac{a}{x} )$, chỉ cần kiểm tra một trong hai số là đủ. Để thuận tiện, chúng ta chỉ xét số nhỏ hơn trong mỗi cặp. Không khó để thấy rằng tất cả các số nhỏ hơn này đều nằm trong đoạn $[1, \sqrt{a}]$.

Vì $1$ chắc chắn là ước nên không cần kiểm tra nó.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        bool isPrime(int a) {
          if (a < 2) return 0;
          for (int i = 2; (long long)i * i <= a; ++i)  // Chống tràn số
            if (a % i == 0) return 0;
          return 1;
        }
        ```
    
    === "Python"
        ```python
        def isPrime(a):
            if a < 2:
                return False
            for i in range(2, int(sqrt(a)) + 1):
                if a % i == 0:
                    return False
            return True
        ```

### Kiểm tra tính nguyên tố Fermat

**Kiểm tra tính nguyên tố Fermat** là phép kiểm tra tính nguyên tố xác suất đơn giản nhất.

Chúng ta có thể rút ra một ý tưởng kiểm tra số nguyên tố dựa trên [Định lý nhỏ Fermat](./fermat.md#định-lý-nhỏ-fermat):

Ý tưởng cơ bản là liên tục chọn cơ số $a$ trong đoạn $[2, n-1]$ và kiểm tra xem mỗi lần đều có $a^{n-1} \equiv 1 \pmod n$ hay không.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        bool fermat(int n) {
          if (n < 3) return n == 2;
          // test_time là số lần kiểm tra, nên đặt là số nguyên không nhỏ hơn 8
          // để đảm bảo độ chính xác, nhưng cũng không nên quá lớn, nếu không sẽ ảnh
          // hưởng đến hiệu năng
          for (int i = 1; i <= test_time; ++i) {
            int a = rand() % (n - 2) + 2;
            if (quickPow(a, n - 1, n) != 1) return false;
          }
          return true;
        }
        ```
    
    === "Python"
        ```python
        def fermat(n):
            if n < 3:
                return n == 2
            # test_time là số lần kiểm tra, nên đặt là số nguyên không nhỏ hơn 8
            # để đảm bảo độ chính xác, nhưng cũng không nên quá lớn, nếu không sẽ ảnh hưởng đến hiệu năng
            for i in range(1, test_time + 1):
                a = random.randint(0, 32767) % (n - 2) + 2
                if quickPow(a, n - 1, n) != 1:
                    return False
            return True
        ```

Nếu $a^{n-1} \equiv 1 \pmod n$ nhưng $n$ không phải là số nguyên tố, thì $n$ được gọi là **số giả nguyên tố Fermat** cơ số $a$. Trong thực tế, chúng ta quan sát thấy rằng nếu $a^{n-1} \equiv 1 \pmod n$, thì $n$ thường là số nguyên tố. Nhưng thực ra vẫn có phản ví dụ: với $n = 341$ và $a = 2$, mặc dù có $2^{340}\equiv 1 {\pmod {341}}$, nhưng $341 = 11 \cdot 31$ là hợp số. Thực tế, với bất kỳ cơ số $a$ cố định nào, đều có vô số phản ví dụ như vậy[^inf-fermat-pp].

Vì đối với một cơ số đơn lẻ, phép kiểm tra tính nguyên tố Fermat không thể đảm bảo tính đúng đắn, một ý tưởng tự nhiên là kiểm tra thêm nhiều cơ số khác nhau. Tuy nhiên, ngay cả khi kiểm tra tất cả các cơ số $a$ nguyên tố cùng nhau với $n$, vẫn không thể đảm bảo $n$ là số nguyên tố. Nói cách khác, định lý đảo của định lý nhỏ Fermat không đúng: ngay cả khi với mọi $a\perp n$, đều có $a^{n-1}\equiv 1\pmod n$, thì $n$ cũng chưa chắc là số nguyên tố. Những số như vậy được gọi là [số Carmichael](./primitive-root.md#số-carmichael). Cũng có vô số số như vậy. Điều này buộc chúng ta phải tìm kiếm các phép kiểm tra tính nguyên tố chặt chẽ hơn.

### Kiểm tra tính nguyên tố Miller–Rabin

**Kiểm tra tính nguyên tố Miller–Rabin** (Miller–Rabin primality test) là phương pháp xác định số nguyên tố tốt hơn. Nó được Miller và Rabin tối ưu hóa dựa trên phép kiểm tra tính nguyên tố Fermat. Giống như các phép kiểm tra số nguyên tố xác suất khác, nó cũng chỉ có thể phát hiện ra số có thể nguyên tố. Để chắc chắn là số nguyên tố, cần dùng thuật toán tất định chậm hơn nhiều. Tuy nhiên, hiện tại vẫn chưa phát hiện ra hợp số nào có thể vượt qua các phép kiểm tra xác suất cấp cao như Miller–Rabin, do đó chúng ta có thể yên tâm sử dụng.

Khi không xét độ phức tạp phép nhân, độ phức tạp thời gian để kiểm tra $k$ vòng đối với số $n$ là $O(k \log n)$. Kiểm tra tính nguyên tố Miller–Rabin thường được dùng để kiểm tra các số nguyên lớn, khi đó độ phức tạp thời gian là $O(k \log^3n)$, sử dụng các kỹ thuật như FFT có thể tối ưu xuống [$O(k \log^2n \log \log n \log \log \log n)$](https://en.wikipedia.org/wiki/Miller%E2%80%93Rabin_primality_test#Complexity).

Để giải quyết thách thức do số Carmichael mang lại, kiểm tra tính nguyên tố Miller–Rabin xét thêm tính chất sau của số nguyên tố:

???+ note "Định lý kiểm tra bậc hai"
    Nếu $p$ là số nguyên tố lẻ, thì nghiệm của $x^2 \equiv 1 \pmod p$ là $x \equiv 1 \pmod p$ hoặc $x \equiv p - 1 \pmod p$.

??? note "Chứng minh"
    Dễ dàng kiểm chứng, khi $p$ là số nguyên tố lẻ, $x\equiv 1\pmod p$ và $x\equiv p-1\pmod p$ đều làm cho phương trình trên thỏa mãn. Theo [Định lý Lagrange](./congruence-equation.md#phương-trình-đồng-dư-modulo-số-nguyên-tố), đây là tất cả các nghiệm của phương trình này.

Kết hợp định lý nhỏ Fermat và định lý kiểm tra bậc hai lại, ta thu được kiểm tra tính nguyên tố Miller–Rabin:

1.  Phân tích số mũ $n-1$ trong $a^{n-1} \equiv 1 \pmod n$ thành $n-1=u \times 2^t$, trong đó $u$ là số lẻ;
2.  Trong mỗi vòng kiểm tra, với $a$ được chọn ngẫu nhiên, trước tiên tính $v = a^{u} \bmod n$, sau đó thực hiện tối đa $t$ lần bình phương giá trị này;
3.  Trong suốt quá trình đó, nếu phát hiện căn bậc hai không tầm thường của $1$ (tức là các căn khác ngoài $\pm 1$), có thể kết luận số đó không phải là số nguyên tố;
4.  Nếu không, tiếp tục sử dụng kiểm tra tính nguyên tố Fermat để phán đoán.

Còn có một số chi tiết nhỏ trong cài đặt:

-   Đối với một vòng kiểm tra, nếu tại một thời điểm nào đó $a^{u \times 2^s} \equiv n-1 \pmod n$, thì tất cả các phép bình phương sau đó đều sẽ cho ra $1$, khi đó có thể trực tiếp vượt qua vòng kiểm tra này.
-   Nếu tìm ra một căn bậc hai không tầm thường, tức là $a^{u \times 2^s} \not\equiv n-1 \text{ or } 1 \pmod n$ mà $a^{u \times 2^{s+1}} \equiv 1 \pmod n$, thì tất cả các phép bình phương sau đó đều sẽ cho ra $1$. Có thể chọn trả về `false` ngay lập tức, hoặc đợi sau $t$ lần bình phương rồi mới trả về `false`.

Như vậy ta có được cài đặt Miller–Rabin khá chuẩn xác: (từ fjzzq2002)

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        bool millerRabin(int n) {
          if (n < 3 || n % 2 == 0) return n == 2;
          if (n % 3 == 0) return n == 3;
          int u = n - 1, t = 0;
          while (u % 2 == 0) u /= 2, ++t;
          // test_time là số lần kiểm tra, nên đặt là số nguyên không nhỏ hơn 8
          // để đảm bảo độ chính xác, nhưng cũng không nên quá lớn, nếu không sẽ ảnh
          // hưởng đến hiệu năng
          for (int i = 0; i < test_time; ++i) {
            // 0, 1, n-1 có thể vượt qua kiểm tra trực tiếp, phạm vi giá trị của a là
            // [2, n-2]
            int a = rand() % (n - 3) + 2, v = quickPow(a, u, n);
            if (v == 1) continue;
            int s;
            for (s = 0; s < t; ++s) {
              if (v == n - 1)
                break;  // Nhận được căn bậc hai tầm thường n-1, vượt qua vòng kiểm tra
                        // này
              v = (long long)v * v % n;
            }
            // Nếu tìm thấy căn bậc hai không tầm thường, sẽ không thể break sớm mà chạy
            // đến s == t Nếu không vượt qua kiểm tra tính nguyên tố Fermat, thì trước
            // khi chạy đến s == t, v sẽ không bao giờ bằng -1
            if (s == t) return 0;
          }
          return 1;
        }
        ```
    
    === "Python"
        ```python
        def millerRabin(n):
            if n < 3 or n % 2 == 0:
                return n == 2
            if n % 3 == 0:
                return n == 3
            u, t = n - 1, 0
            while u % 2 == 0:
                u = u // 2
                t = t + 1
            # test_time là số lần kiểm tra, nên đặt là số nguyên không nhỏ hơn 8
            # để đảm bảo độ chính xác, nhưng cũng không nên quá lớn, nếu không sẽ ảnh hưởng đến hiệu năng
            for i in range(test_time):
                # 0, 1, n-1 có thể vượt qua kiểm tra trực tiếp, phạm vi giá trị của a là [2, n-2]
                a = random.randint(2, n - 2)
                v = pow(a, u, n)
                if v == 1:
                    continue
                s = 0
                while s < t:
                    if v == n - 1:
                        break
                    v = v * v % n
                    s = s + 1
                # Nếu tìm thấy căn bậc hai không tầm thường, sẽ không thể break sớm mà chạy đến s == t
                # Nếu không vượt qua kiểm tra tính nguyên tố Fermat, thì trước khi chạy đến s == t, v sẽ không bao giờ bằng -1
                if s == t:
                    return False
            return True
        ```

Có thể chứng minh[^millerrabinproof] rằng xác suất một hợp số lẻ $n > 9$ vượt qua phép kiểm tra tính nguyên tố Miller–Rabin với một cơ số $a$ được chọn ngẫu nhiên tối đa là một phần tư. Do đó, sau khi chọn ngẫu nhiên $k$ cơ số, xác suất vẫn phán đoán nhầm hợp số thành số nguyên tố không vượt quá $1/4^k$.

??? note "Chứng minh"
    Đặt $n-1=u2^t$, trong đó $u$ là số lẻ và $t$ là số nguyên dương. Khi đó, việc số nguyên $n$ có thể vượt qua kiểm tra tính nguyên tố Miller–Rabin với cơ số $a$ có nghĩa là
    
    $$
    a^u\equiv 1{\textstyle\pmod n},\text{ or }a^{u2^i}\equiv -1{\textstyle\pmod n}\text{ for some }0\le i < t.
    $$
    
    Ký hiệu tập hợp (các lớp đồng dư của) các $a$ như vậy là $S$, điều cần chứng minh là
    
    $$
    |S| \le \dfrac14\varphi(n).
    $$
    
    Trong đó, $\varphi(n)$ là [hàm Euler](./euler-totient.md). Chứng minh gồm ba bước.
    
    **Bước 1**: Đặt $\ell$ là số nguyên dương lớn nhất sao cho $2^\ell \mid p-1$ đúng với mọi ước nguyên tố $p$ của $n$. Khi đó, có thể chứng minh
    
    $$
    S\subseteq S' = \{a\bmod n:a^{u2^{\ell-1}}\equiv\pm 1{\textstyle\pmod n}\}.
    $$
    
    Các phần tử $a$ trong tập $S$ chỉ có hai khả năng. Nếu $a^u\equiv 1\pmod n$, thì hiển nhiên $a^{u2^{\ell-1}}\equiv 1\pmod n$ cũng đúng, tức là $a\in S'$. Nếu với $0\le i < t$ ta có $a^{u2^i}\equiv -1\pmod n$, thì với mọi ước nguyên tố $p\mid n$, đều có $a^{u2^i}\equiv-1\pmod p$. Đặt $\delta_p(a)$ là [bậc](./primitive-root.md#bậc) của $a$ modulo $p$, khi đó hiển nhiên có $\delta_p(a)\mid u2^{i+1}$ nhưng $\delta_p(a)\nmid u2^{i}$, điều này cho thấy trong phân tích thừa số nguyên tố của $\delta_p(a)$, số mũ của $2$ đúng bằng $i+1$, do đó $2^{i+1}\mid\delta_p(a)$. Theo định lý nhỏ Fermat, ta có $\delta_p(a)\mid p-1$, nên $2^{i+1}\mid p-1$. Điều này đúng với mọi ước nguyên tố $p$ của $n$. Vì vậy, $i+1\le\ell$. Điều này suy ra $a^{u2^{\ell-1}} = (a^{u2^i})^{2^{\ell-1-i}} \equiv \pm 1 \pmod n$, cũng có $a\in S'$. Tổng hợp cả hai khả năng, ta được $S\subseteq S'$.
    
    **Bước 2**: Tính kích thước của $|S'|$.
    
    Giả sử $n$ có phân tích thừa số nguyên tố $n = p_1^{e_1}p_2^{e_2}\cdots p_k^{e_k}$, khi đó, theo [Định lý thặng dư Trung Hoa](./crt.md), điều kiện $a^{u2^{\ell - 1}}\equiv 1\pmod n$ tương đương với $a^{u2^{\ell - 1}}\equiv 1\pmod{p_i^{e_i}}$ đúng với mọi $p_i^{e_i}$. Vì [căn nguyên thủy](./primitive-root.md#căn-nguyên-thủy) modulo lũy thừa số nguyên tố lẻ $p_i^{e_i}$ luôn tồn tại, nên [số lượng nghiệm](./residue.md#tính-chất) của phương trình đồng dư $a^{u2^{\ell - 1}}\equiv 1\pmod{p_i^{e_i}}$ là
    
    $$
    \gcd(u2^{\ell-1},p_i^{e_i-1}(p_i-1)) = \gcd(u2^{\ell-1},p_i-1) = 2^{\ell-1}\gcd(u,p_i-1).
    $$
    
    Dấu bằng thứ nhất đúng vì $u$ là ước của $n-1$ nên không thể là bội của $p_i$; dấu bằng thứ hai đúng vì cách chọn $\ell$. Do đó, theo định lý thặng dư Trung Hoa, số nghiệm của phương trình đồng dư $a^{u2^{\ell-1}}\equiv 1\pmod n$ là
    
    $$
    \prod_{p\mid n}2^{\ell-1}\gcd(u,p-1).
    $$
    
    Tương tự, điều kiện $a^{u2^{\ell - 1}}\equiv -1\pmod n$ tương đương với $a^{u2^{\ell - 1}}\equiv -1\pmod{p_i^{e_i}}$ đúng với mọi $p_i^{e_i}$. Với mọi thừa số $p_i^{e_i}$, điều kiện $a^{u2^{\ell - 1}}\equiv -1\pmod{p_i^{e_i}}$ đều tương đương với $a^{u2^{\ell - 1}}\not\equiv 1\pmod{p_i^{e_i}}$ và $a^{u2^{\ell}}\equiv 1\pmod{p_i^{e_i}}$ cùng đúng. Tương tự như trên, có thể tính được số nghiệm của phương trình đồng dư $a^{u2^{\ell}}\equiv 1\pmod{p_i^{e_i}}$ là $2^{\ell}\gcd(u,p_i-1)$, vì vậy số nghiệm của phương trình đồng dư $a^{u2^{\ell - 1}}\equiv -1\pmod{p_i^{e_i}}$ cũng bằng
    
    $$
    2^{\ell}\gcd(u,p_i-1) - 2^{\ell-1}\gcd(u,p_i-1) = 2^{\ell-1}\gcd(u,p_i-1).
    $$
    
    Áp dụng lại định lý thặng dư Trung Hoa, ta thu được số nghiệm của phương trình đồng dư $a^{u2^{\ell - 1}}\equiv -1\pmod n$ bằng
    
    $$
    \prod_{p\mid n}2^{\ell-1}\gcd(u,p-1).
    $$
    
    Do đó, tổng hợp cả hai trường hợp, ta có
    
    $$
    |S'| = 2\prod_{p\mid n}2^{\ell-1}\gcd(u,p-1).
    $$
    
    **Bước 3**: Chứng minh $|S'|\le\varphi(n)/4$.
    
    Kết hợp với biểu thức của hàm Euler $\varphi(n)=\prod_ip_i^{e_i-1}(p_i-1)$, ta có
    
    $$
    \dfrac{\varphi(n)}{|S'|} = \dfrac{1}{2}\prod_ip_i^{e_i-1}\dfrac{p_i-1}{2^{\ell-1}\gcd(u,p_i-1)}.
    $$
    
    Với mỗi $i$, thừa số tương ứng $p_i^{e_i-1}\dfrac{p_i-1}{2^{\ell-1}\gcd(u,p_i-1)}$ đều là một số chẵn, nên $\varphi(n)/|S'|$ là một số nguyên. Giả sử $|S'|\le\varphi(n)/4$ không đúng. Khi đó tất yếu phải có $\varphi(n)/|S'|=1,2,3$, tức là
    
    $$
    \prod_ip_i^{e_i-1}\dfrac{p_i-1}{2^{\ell-1}\gcd(u,p_i-1)} = 2,4,6.
    $$
    
    Vì mỗi thừa số trong tích liên tiếp đều là số chẵn, nên tích này hoặc chỉ có một thừa số và thừa số đó bằng $2,4,6$, hoặc chỉ có hai thừa số và cả hai đều bằng $2$.
    
    Trước hết xét trường hợp có hai thừa số. Khi đó, cả hai thừa số đều không có ước nguyên tố lẻ, nên $p_i^{e_i-1}=1$, tức là $n$ không có ước chính phương (square-free). Không mất tính tổng quát, giả sử $n=p_1p_2$ và $p_1<p_2$ đều là số nguyên tố. Cả hai thừa số đều bằng $2$, nên luôn có $p_i-1=2^{\ell}\gcd(u,p_i-1)$. Vì vậy, $p_i=1+2^\ell m_i$, trong đó $m_i$ là số lẻ và $m_i\mid u$. Lấy $p_1p_2=n=1+u2^t$ modulo $m_1$, ta thu được $p_1p_2\equiv 1\pmod{m_1}$, suy ra $p_2\equiv 1\pmod{m_1}$, điều này chứng tỏ $m_1\mid m_2$. Ngược lại cũng đúng. Điều này suy ra $m_1=m_2$, tức là $p_1=p_2$, mâu thuẫn với $p_1<p_2$. Trường hợp này không xảy ra.
    
    Cuối cùng, xét trường hợp chỉ có một thừa số, tức là hợp số $n=p^e$ với $e>1$. Khi đó, tất yếu phải có $p^{e-1}\mid 2,4,6$. Vì vậy, trường hợp duy nhất là $p=3,e=2$, tức là $n=9$, mâu thuẫn với giả thiết của mệnh đề. Trường hợp này cũng không xảy ra.
    
    Tổng hợp tất cả các trường hợp, ta có $|S'|\le\varphi(n)/4$.
    
    Kết hợp ba bước trên, ta suy ra $|S|\le |S'|\le \varphi(n)/4$ đúng với mọi hợp số lẻ $n>9$.

Ngoài ra, giả sử [Giả thuyết Riemann tổng quát](https://en.wikipedia.org/wiki/Generalized_Riemann_hypothesis) (generalized Riemann hypothesis, GRH) đúng, thì đối với số $n$, chỉ cần kiểm tra tối đa tất cả các số nguyên trong đoạn $[2, \min\{n-2, \lfloor 2\ln^2 n \rfloor\}]$ là có thể **xác định** được tính nguyên tố của $n$.[^deterministic-proof]

Còn trong phạm vi OI, thông thường đều thực hiện kiểm tra tính nguyên tố cho các số trong phạm vi $[1, 2^{64})$. Đối với các số trong phạm vi $[1, 2^{32})$, chọn ba số $\{2, 7, 61\}$ làm cơ số để kiểm tra Miller–Rabin là có thể xác định được tính nguyên tố; đối với các số trong phạm vi $[1, 2^{64})$, chọn bảy số $\{2, 325, 9375, 28178, 450775, 9780504, 1795265022\}$ làm cơ số để kiểm tra Miller–Rabin là có thể xác định được tính nguyên tố.[^witnesses]

Cũng có thể chọn $\{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37\}$ (tức $12$ số nguyên tố đầu tiên) để kiểm tra các số nguyên tố trong phạm vi $[1, 2^{64})$.

Chú ý nếu muốn sử dụng các số $a$ trong dãy số trên làm cơ số để phán đoán tính nguyên tố của $n$:

-   Phải lấy lần lượt tất cả các số, không được chỉ chọn những số nhỏ hơn $n$;
-   Thay $a$ bằng $a \bmod n$;
-   Nếu $a \equiv 0 \pmod n$ hoặc $a \equiv \pm 1 \pmod n$, thì trực tiếp vượt qua vòng kiểm tra đó.

## Phản nguyên tố

Đúng như tên gọi, số nguyên tố là số chỉ có hai ước, vậy phản nguyên tố (anti-prime) chính là số có nhiều ước nhất (và có giá trị nhỏ nhất khi số lượng ước bằng nhau), vì vậy phản nguyên tố được định nghĩa tương đối trên một tập hợp.

Một định nghĩa trực quan về phản nguyên tố là: trong một tập hợp các số nguyên dương, số có nhiều ước nhất và giá trị nhỏ nhất chính là phản nguyên tố.

???+ abstract "Phản nguyên tố"
    Đối với một số nguyên dương $n$ nào đó, nếu số lượng ước của bất kỳ số nguyên dương nào nhỏ hơn $n$ đều nhỏ hơn số lượng ước của $n$, thì $n$ được gọi là **phản nguyên tố** (anti-prime, hay còn gọi là highly composite number).

???+ warning "Chú ý"
    Chú ý phân biệt với [emirp](https://en.wikipedia.org/wiki/Emirp), thuật ngữ này chỉ các số nguyên tố mà khi đảo ngược từng chữ số sẽ tạo thành một số nguyên tố khác (ví dụ 149 và 941 đều là emirp, còn 101 không phải là emirp).

### Quá trình thực hiện

Vậy làm thế nào để tìm phản nguyên tố?

Đã yêu cầu số lượng ước, việc đầu tiên cần làm là phân tích thừa số nguyên tố. Phân tích $n$ thành dạng $n=p_{1}^{k_{1}}p_{2}^{k_{2}} \cdots p_{m}^{k_{m}}$, trong đó $p$ là số nguyên tố, $k$ là số mũ của nó. Khi đó tổng số ước sẽ là $(k_1+1) \times (k_2+1) \times \cdots \times (k_m+1)$.

Nhưng rõ ràng độ phức tạp của việc phân tích thừa số nguyên tố là rất cao, hơn nữa khi xử lý các số phía sau lại không tận dụng được kết quả của số phía trước. Vì vậy cần đổi phương pháp khác.

Hãy cùng quan sát các đặc điểm của phản nguyên tố.

1.  Phản nguyên tố chắc chắn là tích các lũy thừa của các số nguyên tố liên tiếp bắt đầu từ $2$.

2.  Số mũ của số nguyên tố có giá trị nhỏ hơn lớn hơn hoặc bằng số mũ của số nguyên tố có giá trị lớn hơn, tức là trong $n=p_{1}^{k_{1}}p_{2}^{k_{2}} \cdots p_{m}^{k_{m}}$, có $k_1 \geq k_2 \geq k_3 \geq \cdots \geq k_m$.

Giải thích:

1.  Nếu không phải là các số nguyên tố liên tiếp bắt đầu từ $2$, thì nếu giữ nguyên số mũ và thay số nguyên tố đó bằng một số nguyên tố có giá trị nhỏ hơn, khi đó số lượng ước không đổi, nhưng giá trị của $n$ lại nhỏ đi. Khi đổi thành các số nguyên tố liên tiếp bắt đầu từ $2$ thì giá trị của $n$ là nhỏ nhất.

2.  Nếu số mũ của số nguyên tố nhỏ hơn lại nhỏ hơn số mũ của số nguyên tố lớn hơn, thì nếu đổi chỗ hai số nguyên tố này (giữ nguyên số mũ), khi đó số lượng ước của $n$ thu được không đổi, nhưng giá trị của $n$ lại nhỏ đi.

Ngoài ra còn có hai vấn đề,

1.  Với một $n$ cho trước, cần duyệt đến số nguyên tố nào?

    Trường hợp cực đoan nhất cùng lắm là $n=p_{1}p_{2} \cdots p_{m}$, vì vậy chỉ cần nhân liên tiếp các số nguyên tố đến khi vừa đủ nhỏ hơn hoặc bằng $n$ là được. Nếu duyệt đến số nguyên tố lớn hơn nữa, điều đó có nghĩa là chắc chắn có một số nguyên tố nào đó trước đó có số mũ bằng $0$, khi đó không thể trở thành phản nguyên tố được.

2.  Chúng ta cần duyệt đến số mũ bao nhiêu?

    Chúng ta xét một trường hợp cực đoan, khi một lũy thừa nào đó của số nguyên tố nhỏ nhất đã lớn hơn (giá trị lớn nhất của) $n$ cho trước, thì khi triển khai sang các dạng khác, số mũ lớn nhất chắc chắn nhỏ hơn số mũ này. Trong trường hợp cực đoan $n$ phân tích thành lũy thừa của $2$, thì chỉ cần duyệt đến $\lfloor\log_2 n\rfloor$ là được.

Đã có đủ chi tiết, vậy chúng ta cài đặt cụ thể như thế nào?

Chúng ta có thể coi mỗi lần đi tới trước một số nguyên tố là một nút gốc của cây, rồi tìm kiếm từng tầng một. Tìm đến khi nào thì dừng?

1.  Số hiện tại đã đi tới lớn hơn số mà chúng ta mong muốn;

2.  Các ước đang duyệt hiện tại đã không còn dùng đến nữa;

3.  Số lượng ước hiện tại lớn hơn số lượng ước mà chúng ta mong muốn;

4.  Số lượng ước hiện tại đúng bằng số lượng ước mà chúng ta mong muốn (lúc này kiểm tra xem có cần cập nhật $\mathit{ans}$ nhỏ nhất hay không).

Sau đó bên trong DFS liên tục duyệt số lần (số mũ) theo từng tầng để đệ quy tiếp xuống dưới là được.

### Bài tập ví dụ

???+ example "[Codeforces 27E. A number with a given number of divisors](https://codeforces.com/problemset/problem/27/E)"
    Tìm số tự nhiên nhỏ nhất có đúng số lượng ước cho trước. Đáp án đảm bảo không vượt quá $10^{18}$.

??? note "Ý tưởng giải"
    Dạng bài này chỉ cần dùng số lượng ước làm điều kiện trả về của DFS, liên tục cập nhật giá trị nhỏ nhất tìm được.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime/prime_1.cpp"
    ```

???+ example "[ZOJ 2562 More Divisors](https://pintia.cn/problem-sets/91827364500/exam/problems/type/7?problemSetProblemId=91827366061)"
    Tìm số có nhiều ước nhất trong các số không vượt quá $n$.

??? note "Ý tưởng giải"
    Ý tưởng tương tự như trên, chỉ cần sửa lại điều kiện trả về của DFS. Chú ý giới hạn dữ liệu của những bài như thế này, số nguyên 32-bit có thể bị tràn.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/prime/prime_2.cpp"
    ```

## Tài liệu tham khảo và chú thích

1.  Rui-Juan Jing, Marc Moreno-Maza, Delaram Talaashrafi, "[Complexity Estimates for Fourier-Motzkin Elimination](https://arxiv.org/abs/1811.01510)", Journal of Functional Programming 16:2 (2006) pp 197-217.
2.  [数论部分第一节：素数与素性测试](http://www.matrix67.com/blog/archives/234)
3.  [Miller–Rabin 与 Pollard–Rho 学习笔记 - Bill Yang's Blog](https://blog.bill.moe/miller-rabin-notes/)
4.  [Primality test - Wikipedia](https://en.wikipedia.org/wiki/Primality_test)
5.  [Fermat pseudoprime - Wikipedia](https://en.wikipedia.org/wiki/Fermat_pseudoprime)
6.  [桃子的算法笔记——反素数详解（acm/OI）](https://zhuanlan.zhihu.com/p/41759808)
7.  [The Rabin-Miller Primality Test](http://home.sandiego.edu/~dhoffoss/teaching/cryptography/10-Rabin-Miller.pdf)
8.  [Highly composite number - Wikipedia](https://en.wikipedia.org/wiki/Highly_composite_number)

[^inf-fermat-pp]: Định lý 1 trong Pomerance, Carl, John L. Selfridge, and Samuel S. Wagstaff. "The pseudoprimes to 25⋅ 10⁹." Mathematics of Computation 35, no. 151 (1980): 1003-1026. chỉ ra rằng đối với cơ số $a$ cố định, cũng có vô số hợp số có thể vượt qua phép kiểm tra tính nguyên tố Miller–Rabin mạnh hơn.

[^millerrabinproof]: Kết luận này và chứng minh của nó tham khảo từ mục 3.5 của Crandall, Richard, and Carl Pomerance. Prime numbers: a computational perspective. New York, NY: Springer New York, 2005.

[^deterministic-proof]: Bach, Eric , "[Explicit bounds for primality testing and related problems](https://doi.org/10.2307%2F2008811)", Mathematics of Computation, 55:191 (1990) pp 355–380.

[^witnesses]: Để biết thêm các kết quả tương tự, vui lòng tham khảo [Deterministic variant of the Miller–Rabin primality test](https://miller-rabin.appspot.com/#).
