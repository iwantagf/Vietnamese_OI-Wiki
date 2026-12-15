author: H-J-Granger, Chrogeek, countercurrent-time, Enter-tainer, Great-designer, iamtwz, Ir1d, ksyx, mao1t, Menci, NachtgeistW, Nanarikom, ShaoChenHeng, StudyingFather, SukkaW, Tiphereth-A, zyj-111

## Định nghĩa tích phân xác định

Nói một cách đơn giản, tích phân xác định $\int_{l}^{r}f(x)\mathrm{d}x$ của hàm số $f(x)$ trên đoạn $[l,r]$ là diện tích vùng giới hạn bởi đồ thị $f(x)$ và trục $x$ trên đoạn $[l,r]$ (trong đó phần phía trên trục $x$ mang giá trị dương, phần phía dưới trục $x$ mang giá trị âm).

Trong nhiều trường hợp, chúng ta cần tính giá trị xấp xỉ của một tích phân một cách hiệu quả và chính xác. **Phương pháp Simpson** được giới thiệu dưới đây chính là một phương pháp tính tích phân số như vậy.

## Phương pháp Simpson

Ý tưởng của phương pháp này là chia đoạn lấy tích phân thành nhiều đoạn nhỏ, mỗi đoạn được tính bằng công thức tích phân của hàm bậc hai.

??? note "Công thức tích phân hàm bậc hai (Công thức Simpson)"
    Với một hàm bậc hai $f(x)=ax^2+bx+c$, ta có:
    
    $$
    \int_l^r f(x) {\mathrm d}x = \frac{(r-l)(f(l)+f(r)+4 f(\frac{l+r}{2}))}{6}
    $$
    
    Quá trình suy diễn:
    Với một hàm bậc hai $f(x)=ax^2+bx+c$;
    Lấy tích phân ta được $F(x)=\int f(x) {\mathrm d}x = \frac{a}{3}x^3+\frac{b}{2}x^2+cx+D$ với $D$ là một hằng số, khi đó
    
    $$
    \begin{aligned}
    \int_l^r f(x) {\mathrm d}x &= F(r)-F(l) \\
    &= \frac{a}{3}(r^3-l^3)+\frac{b}{2}(r^2-l^2)+c(r-l) \\
    &=(r-l)(\frac{a}{3}(l^2+r^2+lr)+\frac{b}{2}(l+r)+c) \\
    &=\frac{r-l}{6}(2al^2+2ar^2+2alr+3bl+3br+6c)\\
    &=\frac{r-l}{6}((al^2+bl+c)+(ar^2+br+c)+4(a(\frac{l+r}{2})^2+b(\frac{l+r}{2})+c)) \\
    &=\frac{r-l}{6}(f(l)+f(r)+4f(\frac{l+r}{2}))
    \end{aligned}
    $$

Dựa trên công thức Simpson này, trước tiên chúng ta giới thiệu phương pháp tích phân Simpson thông thường.

### Phương pháp Simpson thông thường

Năm 1743, phương pháp này được công bố trong một bài báo của Thomas Simpson.

#### Mô tả

Cho một số tự nhiên $n$, chia đoạn $[l, r]$ thành $2n$ đoạn có độ dài bằng nhau.

$x_i = l + i h, ~~ i = 0 \ldots 2n,$ $h = \frac {r-l} {2n}.$

Ta có thể tính giá trị tích phân trên từng đoạn nhỏ $[x_ {2i-2}, x_ {2i}]$, $i = 1\ldots n$, rồi cộng giá trị tích phân của tất cả các đoạn lại để được tích phân tổng.

Đối với một đoạn $[x_ {2i-2}, x_ {2i}]$, $i = 1\ldots n$, chọn ba điểm $(x_ {2i-2}, x_ {2i-1}, x_ {2i})$ trong đó sẽ xác định được một đường parabol và từ đó thu được một hàm số $P(x)$; hàm số này tồn tại và duy nhất. Việc tính giá trị tích phân của hàm gốc trên đoạn này trở thành việc tính giá trị tích phân của hàm bậc hai mới $P(x)$ trên đoạn đó. Nhờ vậy ta có thể dùng công thức Simpson để tính xấp xỉ nó.

$\int_{x_ {2i-2}} ^ {x_ {2i}} f (x) ~dx \approx \int_{x_ {2i-2}} ^ {x_ {2i}} P (x) ~dx = \left(f(x_{2i-2}) + 4f(x_{2i-1})+f(x_{2i})\right)\frac {h} {3}$

Cộng dồn theo từng đoạn ta thu được kết quả như sau:

$\int_l ^ r f (x) dx \approx \left(f (x_0) + 4 f (x_1) + 2 f (x_2) + 4f(x_3) + 2 f(x_4) + \ldots + 4 f(x_{2n-1}) + f(x_{2n}) \right)\frac {h} {3}$

#### Sai số

Ta đưa ra trực tiếp kết luận: sai số của phương pháp Simpson thông thường là:

$$
-\tfrac{r-l}{180} h^4 f^{(4)}(\xi)
$$

trong đó $\xi$ là một giá trị nào đó nằm trong đoạn $[l,r]$.

#### Cài đặt

=== "C++"
    ```cpp
    constexpr int N = 1000 * 1000;
    
    double simpson_integration(double a, double b) {
      double h = (b - a) / N;
      double s = f(a) + f(b);
      for (int i = 1; i <= N - 1; ++i) {
        double x = a + h * i;
        s += f(x) * ((i & 1) ? 4 : 2);
      }
      s *= h / 3;
      return s;
    }
    ```

=== "Python"
    ```python
    N = 1000 * 1000
    
    
    def simpson_integration(a, b):
        h = (b - a) / N
        s = f(a) + f(b)
        for i in range(1, N):
            x = a + h * i
            if i & 1:
                s = s + f(x) * 4
            else:
                s = s + f(x) * 2
        s = s * (h / 3)
        return s
    ```

### Phương pháp Simpson thích nghi

Để đảm bảo độ chính xác, phương pháp thông thường chắc chắn bị giới hạn bởi $n$ về mặt thời gian, vì vậy chúng ta nên tìm một phương pháp phù hợp hơn.

Vấn đề duy nhất hiện tại là cách chia đoạn. Nếu số đoạn ít thì sai số tính toán sẽ lớn, còn nếu số đoạn nhiều thì hiệu quả thời gian lại thấp. Chúng ta cần tìm một điểm cân bằng giữa độ chính xác và hiệu quả.

Ta suy nghĩ như sau: giả sử có một đoạn mà đồ thị đã rất gần với hàm bậc hai, thì khi thay trực tiếp vào công thức để tính tích phân, giá trị thu được đã có độ chính xác rất cao và không cần tiếp tục chia nhỏ đoạn này nữa.

Từ đó ta có một phương pháp chia đoạn như sau: mỗi lần xét mức độ tương đồng giữa đoạn hiện tại và hàm bậc hai; nếu đủ tương đồng thì thay thẳng vào công thức để tính, ngược lại chia đoạn hiện tại thành hai đoạn trái và phải rồi đệ quy giải.

Bây giờ chỉ còn một câu hỏi: làm thế nào để phán đoán xem mỗi đoạn có tương đồng với hàm bậc hai hay không?

Ta thay trực tiếp đoạn hiện tại vào công thức để tính tích phân, sau đó chia đoạn hiện tại từ trung điểm thành hai đoạn và thay hai đoạn này vào công thức để tính tích phân. Nếu tích phân của đoạn hiện tại và tổng tích phân sau khi chia thành hai đoạn chênh lệch rất nhỏ, có thể coi đoạn hiện tại rất tương đồng với hàm bậc hai và không cần chia nhỏ đệ quy nữa.

Trên đây là tư tưởng của phương pháp Simpson thích nghi. Khi kiểm tra chia để trị, ngoài việc kiểm tra độ chính xác, thông thường còn phải đảm bảo đạt đến số lần lặp tối thiểu.

Mã tham khảo như sau:

=== "C++"
    ```cpp
    double simpson(double l, double r) {
      double mid = (l + r) / 2;
      return (r - l) * (f(l) + 4 * f(mid) + f(r)) / 6;  // Công thức Simpson
    }
    
    double asr(double l, double r, double eps, double ans, int step) {
      double mid = (l + r) / 2;
      double fl = simpson(l, mid), fr = simpson(mid, r);
      if (abs(fl + fr - ans) <= 15 * eps && step < 0)
        return fl + fr +
               (fl + fr - ans) / 15;  // Nếu đủ tương đồng thì trả về trực tiếp
      return asr(l, mid, eps / 2, fl, step - 1) +
             asr(mid, r, eps / 2, fr,
                 step - 1);  // Ngược lại chia thành hai đoạn và đệ quy giải
    }
    
    double calc(double l, double r, double eps) {
      return asr(l, r, eps, simpson(l, r), 12);
    }
    ```

=== "Python"
    ```python
    def simpson(l, r):
        mid = (l + r) / 2
        return (r - l) * (f(l) + 4 * f(mid) + f(r)) / 6  # Công thức Simpson
    
    
    def asr(l, r, eps, ans, step):
        mid = (l + r) / 2
        fl = simpson(l, mid)
        fr = simpson(mid, r)
        if abs(fl + fr - ans) <= 15 * eps and step < 0:
            return fl + fr + (fl + fr - ans) / 15  # Nếu đủ tương đồng thì trả về trực tiếp
        return asr(l, mid, eps / 2, fl, step - 1) + asr(
            mid, r, eps / 2, fr, step - 1
        )  # Ngược lại chia thành hai đoạn và đệ quy giải
    
    
    def calc(l, r, eps):
        return asr(l, r, eps, simpson(l, r), 12)
    ```

## Bài tập

-   [Luogu4525 【Mẫu】Phương pháp Simpson thích nghi 1](https://www.luogu.com.cn/problem/P4525)
-   [HDU1724 Ellipse](https://acm.hdu.edu.cn/showproblem.php?pid=1724)
-   [NOI2005 Cây chanh dưới trăng](https://www.luogu.com.cn/problem/P4207)

## Tài liệu tham khảo

<https://doi.org/10.1145/321526.321537>: Bài báo này thảo luận về phương án cải tiến phương pháp Simpson thích nghi, trong đó trình bày chi tiết nguồn gốc và ưu thế của hằng số `15` trong đoạn mã ở trên.
