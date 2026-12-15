## Định nghĩa

Ước chung lớn nhất chính là Greatest Common Divisor, thường được viết tắt là gcd.

Ước chung của một tập hợp các số nguyên là số đồng thời là ước của mỗi số trong tập hợp đó. $\pm 1$ là ước chung của bất kỳ tập hợp số nguyên nào.

Ước chung lớn nhất của một tập hợp các số nguyên là số lớn nhất trong tất cả các ước chung.

Đối với các số nguyên $a,b$ không đồng thời bằng $0$, ước chung lớn nhất của chúng được ký hiệu là $\gcd(a,b)$, và khi không gây nhầm lẫn có thể viết gọn là $(a,b)$.

Đối với các số nguyên $a_1,\dots,a_n$ không đồng thời bằng $0$, ước chung lớn nhất của chúng được ký hiệu là $\gcd(a_1,\dots,a_n)$, và khi không gây nhầm lẫn có thể viết gọn là $(a_1,\dots,a_n)$.

Các tính chất của ước chung lớn nhất và bội chung nhỏ nhất xem tại [Cơ sở lý thuyết số](./basic.md#ước-chung-lớn-nhất-và-bội-chung-nhỏ-nhất).

Vậy làm thế nào để tìm ước chung lớn nhất? Trước tiên ta xét trường hợp hai số.

### Thuật toán Euclid

#### Quá trình

Nếu ta đã biết hai số $a$ và $b$, làm thế nào để tìm ước chung lớn nhất của cả hai?

Không mất tính tổng quát, giả sử $a > b$.

Ta thấy nếu $b$ là ước của $a$, thì $b$ chính là ước chung lớn nhất của hai số.
Dưới đây xét trường hợp không chia hết, tức là $a = b \times q + r$, trong đó $r < b$.

Thông qua chứng minh ta có thể thu được $\gcd(a,b)=\gcd(b,a \bmod b)$, quá trình như sau:

???+ note "Chứng minh"
    Đặt $a=bk+c$, hiển nhiên có $c=a \bmod b$. Giả sử $d \mid a,~d \mid b$, thì $c=a-bk, \frac{c}{d}=\frac{a}{d}-\frac{b}{d}k$.
    
    Từ biểu thức bên phải có thể thấy $\frac{c}{d}$ là số nguyên, tức $d \mid c$, do đó với mọi ước chung của $a,b$, nó cũng sẽ là ước chung của $b,a \bmod b$.
    
    Chiều ngược lại cũng cần chứng minh:
    
    Giả sử $d \mid b,~d\mid (a \bmod b)$, ta vẫn có thể thu được biểu thức như trước: $\frac{a\bmod b}{d}=\frac{a}{d}-\frac{b}{d}k,~\frac{a\bmod b}{d}+\frac{b}{d}k=\frac{a}{d}$.
    
    Vì biểu thức bên trái hiển nhiên là số nguyên, nên $\frac{a}{d}$ cũng là số nguyên, tức $d \mid a$, do đó ước chung của $b,a\bmod b$ cũng là ước chung của $a,b$.
    
    Vì tập ước chung của hai vế là giống nhau, nên ước chung lớn nhất cũng sẽ giống nhau.
    
    Do đó ta có công thức $\gcd(a,b)=\gcd(b,a\bmod b)$.

Khi đã có $\gcd(a, b) = \gcd(b, r)$, ở đây độ lớn của hai số không tăng lên, vậy là ta đã có một cách tính đệ quy cho ước chung lớn nhất của hai số.

#### Cài đặt

=== "C++"
    ```cpp
    // Version 1
    int gcd(int a, int b) {
      if (b == 0) return a;
      return gcd(b, a % b);
    }
    
    // Version 2
    int gcd(int a, int b) { return b == 0 ? a : gcd(b, a % b); }
    ```

=== "Java"
    ```java
    // Version 1
    public int gcd(int a, int b) {
        if (b == 0) return a;
        return gcd(b, a % b);
    }
    
    // Version 2
    public int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }
    ```

=== "Python"
    ```python
    def gcd(a, b):
        if b == 0:
            return a
        return gcd(b, a % b)
    ```

Đệ quy đến khi `b == 0` (tức `a % b == 0` ở bước trước đó) thì trả về giá trị là được.

Dựa vào cách tính đệ quy trên, ta cũng có thể viết cách tính lặp:

=== "C++"
    ```cpp
    int gcd(int a, int b) {
      while (b != 0) {
        int tmp = a;
        a = b;
        b = tmp % b;
      }
      return a;
    }
    ```

=== "Java"
    ```java
    public int gcd(int a, int b) {
        while(b != 0) {
            int tmp = a;
            a = b;
            b = tmp % b;
        }
        return a;
    }
    ```

=== "Python"
    ```python
    def gcd(a, b):
        while b != 0:
            a, b = b, a % b
        return a
    ```

Các thuật toán trên đều được gọi là thuật toán Euclid (Euclidean algorithm).

Ngoài ra, với C++17, ta có thể sử dụng [`std::gcd`](https://en.cppreference.com/w/cpp/numeric/gcd) và [`std::lcm`](https://en.cppreference.com/w/cpp/numeric/lcm) trong thư viện [`<numeric>`](https://en.cppreference.com/w/cpp/header/numeric) để tìm ước chung lớn nhất và bội chung nhỏ nhất.

???+ warning "Lưu ý"
    Ở một số trình biên dịch, trong C++14 có thể dùng hàm `std::__gcd(a,b)` để tìm ước chung lớn nhất, nhưng nó chỉ đóng vai trò là hàm phụ trợ riêng tư của `std::rotate`.[^1] Việc sử dụng hàm này có thể dẫn đến những vấn đề ngoài ý muốn, nên thông thường không khuyến khích dùng.

Nếu hai số $a$ và $b$ thỏa mãn $\gcd(a, b) = 1$, ta nói $a$ và $b$ nguyên tố cùng nhau.

#### Tính chất

Hiệu quả thời gian của thuật toán Euclid như thế nào? Dưới đây ta chứng minh rằng, khi đầu vào là hai số nguyên nhị phân có độ dài $n$, độ phức tạp thời gian của thuật toán Euclid là $O(n)$. (Nói cách khác, trong trường hợp mặc định $a, b$ cùng bậc, độ phức tạp thời gian là $O(\log\max(a, b))$.)

???+ note "Chứng minh"
    Khi tìm $\gcd(a,b)$, ta sẽ gặp hai trường hợp:
    
    -   $a < b$, khi đó $\gcd(a,b)=\gcd(b,a)$;
    -   $a \geq b$, khi đó $\gcd(a,b)=\gcd(b,a \bmod b)$, mà việc lấy modulo cho $a$ sẽ làm $a$ giảm đi ít nhất một nửa. Điều này có nghĩa là quá trình này xảy ra tối đa $O(\log a) = O(n)$ lần.
    
    Sau khi trường hợp thứ nhất xảy ra thì chắc chắn sẽ xảy ra trường hợp thứ hai, do đó số lần xảy ra trường hợp thứ nhất chắc chắn **không nhiều hơn** số lần xảy ra trường hợp thứ hai.
    
    Từ đó ta chỉ cần đệ quy tối đa $O(n)$ lần là có thể ra được kết quả.

Thực tế, nếu ta thử dùng thuật toán Euclid để tìm ước chung lớn nhất của hai số hạng liên tiếp trong [Dãy Fibonacci](../combinatorics/fibonacci.md), thuật toán sẽ rơi vào độ phức tạp xấu nhất.

### Thuật toán trừ dần (Cánh tương giảm tổn thuật)

Phép lấy modulo với số nguyên lớn có độ phức tạp thời gian cao, trong khi phép cộng trừ có độ phức tạp thời gian thấp. Đối với số nguyên lớn, ta có thể dùng phép cộng trừ thay cho phép nhân chia để tìm ước chung lớn nhất.

#### Quá trình

Biết hai số $a$ và $b$, tìm $\gcd(a,b)$.

Không mất tính tổng quát, giả sử $a \ge b$, nếu $a = b$, thì $\gcd(a,b)=a=b$.
Ngược lại, $\forall d\mid a, d\mid b$, có thể chứng minh $d\mid a-b$.

Do đó, **tất cả** các ước chung của $a$ và $b$ đều là ước chung của $a-b$ và $b$, $\gcd(a,b) = \gcd(a-b, b)$.

#### Tối ưu hóa của thuật toán Stein

Nếu $a\gg b$, độ phức tạp $O(n)$ của thuật toán trừ dần sẽ rơi vào trường hợp xấu nhất.

Xét một phép tối ưu: nếu $2\mid a,2\mid b$, thì $\gcd(a,b) = 2\gcd\left(\dfrac a2, \dfrac b2\right)$.

Ngược lại, nếu $2\mid a$ ($2\mid b$ tương tự), vì trường hợp $2\mid b$ đã được xét trước đó, nên $2 \nmid b$. Do đó $\gcd(a,b)=\gcd\left(\dfrac a2,b\right)$.

Độ phức tạp thời gian của thuật toán sau khi tối ưu (tức thuật toán Stein) là $O(\log n)$.

???+ note "Chứng minh"
    Nếu $2\mid a$ hoặc $2\mid b$, mỗi lần đệ quy sẽ giảm ít nhất một trong hai số $a,b$ đi một nửa.
    
    Ngược lại, $2\mid a-b$, quay trở lại trường hợp trên.
    
    Thuật toán đệ quy tối đa $O(\log n)$ lần.

#### Cài đặt

Mẫu code số lớn xem tại [Tính toán số lớn](../bignum.md).

Các phép toán số lớn cần cài đặt: phép trừ, so sánh lớn nhỏ, dịch trái, dịch phải (có thể thay bằng nhân chia với số thường), đếm số chữ số 0 ở cuối trong hệ nhị phân (có thể tính trực tiếp bằng cách kiểm tra tính chẵn lẻ).

??? note "C++"
    ```cpp
    Big gcd(Big a, Big b) {
      if (a == 0) return b;
      if (b == 0) return a;
      // Ghi lại số lần xuất hiện thừa số chung 2 của a và b, countr_zero biểu thị
      // số chữ số 0 ở cuối trong hệ nhị phân
      int atimes = countr_zero(a);
      int btimes = countr_zero(b);
      int mintimes = min(atimes, btimes);
      a >>= atimes;
      for (;;) {
        // Thừa số chung 2 của a và b đã được tính rồi, về sau không thể xảy ra
        // trường hợp a là số chẵn
        b >>= btimes;
        // Đảm bảo a<=b
        if (a > b) swap(a, b);
        b -= a;
        if (b == 0) break;
        btimes = countr_zero(b);
      }
      return a << mintimes;
    }
    ```

Đoạn code trên tham khảo cách cài đặt `std::gcd` trong C++17 của [libstdc++](https://github.com/gcc-mirror/gcc/blob/1667962ae755db27965778b8c8c684c6c0c4da21/libstdc%2B%2B-v3/include/std/numeric#L173) và [MSVC](https://github.com/microsoft/STL/blob/9aca22477df4eed3222b4974746ee79129eb44e7/stl/inc/numeric#L591). Trong phạm vi dữ liệu `unsigned int` và `unsigned long long`, nếu có thể tính `countr_zero` với tốc độ cực nhanh, thì thuật toán Stein sẽ nhanh hơn thuật toán Euclid, nhưng ngược lại thì có thể chậm hơn thuật toán Euclid.

???+ note "Về countr_zero"
    1.  gcc có [hàm tích hợp sẵn (Built-in)](../bit.md#hàm-nội-dựng-built-in-của-gcc) `__builtin_ctz` (32 bit) hoặc `__builtin_ctzll` (64 bit) có thể thay thế cho `countr_zero` trong đoạn code trên;
    2.  Bắt đầu từ C++20, tệp tiêu đề `<bit>` đã bao gồm [`std::countr_zero`](https://en.cppreference.com/w/cpp/numeric/countr_zero);
    3.  Nếu không dùng các hàm không nằm trong thư viện chuẩn, và cũng không thể dùng chuẩn C++20, đoạn code dưới đây là một cách cài đặt đạt $O(1)$ sau khi tiền xử lý trong mô hình Word-RAM with multiplication:
    
    ```cpp
    constexpr int loghash[64] = {0,  32, 48, 56, 60, 62, 63, 31, 47, 55, 59, 61, 30,
                                 15, 39, 51, 57, 28, 46, 23, 43, 53, 58, 29, 14, 7,
                                 35, 49, 24, 44, 54, 27, 45, 22, 11, 37, 50, 25, 12,
                                 38, 19, 41, 52, 26, 13, 6,  3,  33, 16, 40, 20, 42,
                                 21, 10, 5,  34, 17, 8,  36, 18, 9,  4,  2,  1};
    
    int countr_zero(unsigned long long x) {
      return loghash[(x & -x) * 0x9150D32D8EB9EFC0Ui64 >> 58];
    }
    ```
    
    Còn đối với phép toán số lớn, nếu cách cài đặt tương tự `bitset`, thì kết hợp với cách cài đặt `countr_zero` ở trên có thể hoàn thành trong độ phức tạp thời gian `O(n / w)`. Nhưng nếu không tiện tách theo từng bit nhị phân, thì chỉ có thể kiểm tra trực tiếp lũy thừa lớn nhất của $2$ là ước, độ phức tạp thời gian tùy thuộc vào cách cài đặt. Ví dụ:
    
    ```cpp
    // Số nhị phân Big cài đặt theo thứ tự little-endian, yêu cầu có thể duyệt qua
    // từng phần tử
    int countr_zero(Big a) {
      int ans = 0;
      for (auto x : a) {
        if (x != 0) {
          ans += 32;  // Độ dài bit của mỗi kiểu dữ liệu thành phần
        } else {
          return ans + countr_zero(x);
        }
      }
      return ans;
    }
    
    // Tính trực tiếp, nếu cần dùng nên viết thẳng vào trong gcd để tăng tốc hằng số
    int countr_zero(Big a) {
      int ans = 0;
      while ((a & 1) == 0) {
        a >>= 1;
        ++ans;
      }
      return ans;
    }
    ```

Để thảo luận thêm về tốc độ cài đặt của `gcd`, có thể đọc thêm tại [Fastest way to compute the greatest common divisor](https://lemire.me/blog/2013/12/26/fastest-way-to-compute-the-greatest-common-divisor/).

### Ước chung lớn nhất của nhiều số

Vậy làm thế nào để tìm ước chung lớn nhất của nhiều số? Hiển nhiên đáp án chắc chắn là ước của mỗi số, vậy thì cũng chắc chắn là ước của mỗi hai số liên tiếp. Dùng quy nạp có thể chứng minh, mỗi lần lấy ra hai số tìm đáp án rồi đặt lại vào, sẽ không làm ảnh hưởng đến đáp án cuối cùng.

## Bội chung nhỏ nhất

Tiếp theo chúng ta sẽ giới thiệu cách tìm bội chung nhỏ nhất (Least Common Multiple, LCM).

### Định nghĩa

Bội chung của một tập hợp các số nguyên là số đồng thời là bội của mỗi số trong tập hợp đó. 0 là bội chung của bất kỳ tập hợp số nguyên nào.

Bội chung nhỏ nhất của một tập hợp các số nguyên là số nhỏ nhất trong tất cả các bội chung dương.

Đối với các số nguyên $a,b$, bội chung nhỏ nhất của chúng được ký hiệu là $\operatorname{lcm}(a,b)$, và khi không gây nhầm lẫn có thể viết gọn là $[a,b]$.

Đối với các số nguyên $a_1,\dots,a_n$, bội chung nhỏ nhất của chúng được ký hiệu là $\operatorname{lcm}(a_1,\dots,a_n)$, và khi không gây nhầm lẫn có thể viết gọn là $[a_1,\dots,a_n]$.

### Hai số

Đặt $a = p_1^{k_{a_1}}p_2^{k_{a_2}} \cdots p_s^{k_{a_s}}$, $b = p_1^{k_{b_1}}p_2^{k_{b_2}} \cdots p_s^{k_{b_s}}$

Ta thấy, đối với trường hợp của $a$ và $b$, ước chung lớn nhất của hai số bằng

$p_1^{\min(k_{a_1}, k_{b_1})}p_2^{\min(k_{a_2}, k_{b_2})} \cdots p_s^{\min(k_{a_s}, k_{b_s})}$

Bội chung nhỏ nhất bằng

$p_1^{\max(k_{a_1}, k_{b_1})}p_2^{\max(k_{a_2}, k_{b_2})} \cdots p_s^{\max(k_{a_s}, k_{b_s})}$

Do $k_a + k_b = \max(k_a, k_b) + \min(k_a, k_b)$

Nên kết luận thu được là $\gcd(a, b) \times \operatorname{lcm}(a, b) = a \times b$

Để tìm bội chung nhỏ nhất của hai số, chỉ cần tìm ước chung lớn nhất trước là được.

### Nhiều số

Có thể thấy, khi ta đã tìm được $\gcd$ của hai số, việc tìm bội chung nhỏ nhất có độ phức tạp là $O(1)$. Vậy đối với nhiều số, ta thực sự không cần phải tìm một ước chung lớn nhất chung rồi mới xử lý; cách trực tiếp nhất là, giống như khi tính $\gcd$ của hai số hay $\gcd$ của nhiều số ta đưa nó vào dãy để tiếp tục tính với các số sau, thì ta chuyển đổi tương tự, trực tiếp đưa bội chung nhỏ nhất vào dãy là được.

## Thuật toán Euclid mở rộng

Thuật toán Euclid mở rộng (Extended Euclidean algorithm, EXGCD) thường được dùng để tìm một bộ nghiệm khả thi cho phương trình $ax+by=\gcd(a,b)$.

### Quá trình

Đặt

$ax_1+by_1=\gcd(a,b)$

$bx_2+(a\bmod b)y_2=\gcd(b,a\bmod b)$

Theo định lý Euclid ta biết: $\gcd(a,b)=\gcd(b,a\bmod b)$

Nên $ax_1+by_1=bx_2+(a\bmod b)y_2$

Lại vì $a\bmod b=a-(\lfloor\frac{a}{b}\rfloor\times b)$

Nên $ax_1+by_1=bx_2+(a-(\lfloor\frac{a}{b}\rfloor\times b))y_2$

$ax_1+by_1=ay_2+bx_2-\lfloor\frac{a}{b}\rfloor\times by_2=ay_2+b(x_2-\lfloor\frac{a}{b}\rfloor y_2)$

Vì $a=a,b=b$, nên $x_1=y_2,y_1=x_2-\lfloor\frac{a}{b}\rfloor y_2$

Liên tục thay $x_2,y_2$ để đệ quy giải cho đến khi $b$ bằng $0$ thì trả về $x=1,y=0$ rồi tính ngược lại.

### Cài đặt

=== "C++"
    ```cpp
    int Exgcd(int a, int b, int &x, int &y) {
      if (!b) {
        x = 1;
        y = 0;
        return a;
      }
      int d = Exgcd(b, a % b, x, y);
      int t = x;
      x = y;
      y = t - (a / b) * y;
      return d;
    }
    ```

=== "Python"
    ```python
    def Exgcd(a, b):
        if b == 0:
            return a, 1, 0
        d, x, y = Exgcd(b, a % b)
        return d, y, x - (a // b) * y
    ```

Giá trị trả về của hàm là $\gcd$, trong quá trình này tính toán $x,y$ là được.

### Phân tích miền giá trị

Phương trình $ax+by=\gcd(a,b)$ có vô số nghiệm, hiển nhiên trong đó có những nghiệm sẽ bị tràn `long long`.  
May mắn là, nếu $b\not= 0$, nghiệm khả thi mà thuật toán Euclid mở rộng tìm được chắc chắn thỏa mãn $|x|\le b,|y|\le a$.  
Dưới đây là chứng minh cho tính chất này.

??? note "Chứng minh"
    -   Khi $\gcd(a,b)=b$, $a\bmod b=0$, chắc chắn sẽ kết thúc đệ quy ở tầng tiếp theo.  
        Thu được $x_1=0,y_1=1$, hiển nhiên $a,b\ge 1\ge |x_1|,|y_1|$.
    -   Khi $\gcd(a,b)\not= b$, giả sử $|x_2|\le (a\bmod b),|y_2|\le b$.  
        Vì $x_1=y_2,y_1=x_2-{\left\lfloor\dfrac{a}{b}\right\rfloor}y_2$  
        Nên $|x_1|=|y_2|\le b,|y_1|\le|x_2|+|{\left\lfloor\dfrac{a}{b}\right\rfloor}y_2|\le (a\bmod b)+{\left\lfloor\dfrac{a}{b}\right\rfloor}|y_2|$  
        $\le a-{\left\lfloor\dfrac{a}{b}\right\rfloor}b+{\left\lfloor\dfrac{a}{b}\right\rfloor}|y_2|\le a-{\left\lfloor\dfrac{a}{b}\right\rfloor}(b-|y_2|)$  
        $a\bmod b=a-{\left\lfloor\dfrac{a}{b}\right\rfloor}b\le a-{\left\lfloor\dfrac{a}{b}\right\rfloor}(b-|y_2|)\le a$  
        Do đó $|x_1|\le b,|y_1|\le a$ đúng.

### Viết thuật toán Euclid mở rộng bằng phương pháp lặp

Trước hết, khi $x = 1$, $y = 0$, $x_1 = 0$, $y_1 = 1$, hiển nhiên có:

$$
\begin{cases}
    ax + by     & = a \\
    ax_1 + by_1 & = b
\end{cases}
$$

đúng.

Đã biết $a\bmod b = a - (\lfloor \frac{a}{b} \rfloor \times b)$, dưới đây đặt $q = \lfloor \frac{a}{b} \rfloor$. Tham khảo phương pháp lặp tìm gcd, quá trình lặp ở mỗi vòng có thể biểu diễn là:

$$
(a, b) \rightarrow (b, a - qb)
$$

Thay $a$ trong quá trình lặp bằng $ax + by = a$, $b$ bằng $ax_1 + by_1 = b$, ta có thể thu được:

$$
\begin{aligned}
                & \begin{cases}
                      ax + by     & = a \\
                      ax_1 + by_1 & = b
                  \end{cases}                    \\
    \rightarrow & \begin{cases}
                      ax_1 + by_1               & = b      \\
                      a(x - qx_1) + b(y - qy_1) & = a - qb
                  \end{cases}
\end{aligned}
$$

Dựa vào đây có thể thu được thuật toán lặp để tìm exgcd.

Vì phương pháp lặp tránh được đệ quy, nên tốc độ chạy code sẽ nhanh hơn một chút so với code đệ quy.

```cpp
int gcd(int a, int b, int& x, int& y) {
  x = 1, y = 0;
  int x1 = 0, y1 = 1, a1 = a, b1 = b;
  while (b1) {
    int q = a1 / b1;
    tie(x, x1) = make_tuple(x1, x - q * x1);
    tie(y, y1) = make_tuple(y1, y - q * y1);
    tie(a1, b1) = make_tuple(b1, a1 - q * b1);
  }
  return a1;
}
```

Nếu bạn quan sát kỹ $a_1$ và $b_1$, bạn sẽ thấy chúng nhận giá trị hoàn toàn giống nhau trong phiên bản lặp của thuật toán Euclid, và các công thức sau luôn đúng ở mọi thời điểm (trước vòng lặp while và khi kết thúc mỗi lần lặp): $x \cdot a +y \cdot b =a_1$ và $x_1 \cdot a +y_1 \cdot b= b_1$. Do đó, thuật toán này chắc chắn tính đúng $\gcd$.

Cuối cùng ta biết $a_1$ chính là $\gcd$ cần tìm, có $x \cdot a +y \cdot b = g$.

#### Giải thích bằng ma trận

Đối với một bước chia lấy dư của hai số nguyên dương $a$ và $b$, tức $\gcd(a,b)=\gcd(b,a\bmod b)$, khi biểu diễn bằng ma trận sẽ như sau

$$
\begin{bmatrix}
b\\a\bmod b
\end{bmatrix}
=
\begin{bmatrix}
0&1\\1&-\lfloor a/b\rfloor
\end{bmatrix}
\begin{bmatrix}
a\\b
\end{bmatrix}
$$

Trong đó ký hiệu làm tròn xuống $\lfloor c\rfloor$ biểu thị số nguyên lớn nhất không vượt quá $c$. Ta định nghĩa phép biến đổi $\begin{bmatrix}a\\b\end{bmatrix}\mapsto \begin{bmatrix}0&1\\1&-\lfloor a/b\rfloor\end{bmatrix}\begin{bmatrix}a\\b\end{bmatrix}$.

Dễ thấy thuật toán Euclid chính là việc áp dụng liên tục phép biến đổi đó, ta có

$$
\begin{bmatrix}
\gcd(a,b)\\0
\end{bmatrix}
=
\left(
\cdots 
\begin{bmatrix}
0&1\\1&-\lfloor a/b\rfloor
\end{bmatrix}
\begin{bmatrix}
1&0\\0&1
\end{bmatrix}
\right)
\begin{bmatrix}
a\\b
\end{bmatrix}
$$

Đặt

$$
\begin{bmatrix}
x_1&x_2\\x_3&x_4
\end{bmatrix}
=
\cdots 
\begin{bmatrix}
0&1\\1&-\lfloor a/b\rfloor
\end{bmatrix}
\begin{bmatrix}
1&0\\0&1
\end{bmatrix}
$$

Thì

$$
\begin{bmatrix}
\gcd(a,b)\\0
\end{bmatrix}
=
\begin{bmatrix}
x_1&x_2\\x_3&x_4
\end{bmatrix}
\begin{bmatrix}
a\\b
\end{bmatrix}
$$

Thỏa mãn $a\cdot x_1+b\cdot x_2=\gcd(a,b)$ chính là thuật toán Euclid mở rộng, chú ý việc nhân thêm một ma trận đơn vị ở cuối không làm ảnh hưởng đến kết quả, gợi ý cho ta có thể duy trì một ma trận đơn vị $2\times 2$ ngay từ đầu để viết phương pháp lặp ngắn gọn hơn như sau

```cpp
int exgcd(int a, int b, int &x, int &y) {
  int x1 = 1, x2 = 0, x3 = 0, x4 = 1;
  while (b != 0) {
    int c = a / b;
    std::tie(x1, x2, x3, x4, a, b) =
        std::make_tuple(x3, x4, x1 - x3 * c, x2 - x4 * c, b, a - b * c);
  }
  x = x1, y = x2;
  return a;
}
```

Cách biểu diễn này đơn giản hơn so với đệ quy.

## Ứng dụng

-   [10104 - Euclid Problem](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=1045)
-   [GYM - (J) once upon a time](http://codeforces.com/gym/100963)
-   [UVa - 12775 - Gift Dilemma](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=4628)

## Tài liệu tham khảo và liên kết

[^1]: [libstdc++: std Namespace Reference](https://gcc.gnu.org/onlinedocs/libstdc++/libstdc++-html-USERS-4.4/a00978.html#a2686a128df5a576cb53a1ed5f674607)
