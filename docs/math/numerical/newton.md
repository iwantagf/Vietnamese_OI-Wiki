author: Marcythm, iamtwz, nutshellfool, sshwy, allenanswerzq, countercurrent-time, Enter-tainer, H-J-Granger, hly1204, Ir1d, Menci, NachtgeistW, SukkaW, Tiphereth-A, Xeonacid

## Giới thiệu

Bài viết này giới thiệu cách dùng phương pháp lặp Newton (Newton's method for finding roots) để tìm nghiệm gần đúng của phương trình; phương pháp này được Newton đề xuất vào thế kỷ 17.

Cụ thể, nhiệm vụ đặt ra là với hàm số $f(x)$ liên tục và đơn điệu trên $[a,b]$, tìm nghiệm gần đúng của phương trình $f(x)=0$.

## Giải thích

Ban đầu, chúng ta xuất phát từ hàm $f(x)$ đã cho và một nghiệm gần đúng $x_0$ (vấn đề chọn giá trị ban đầu có liên quan đến phân hình Newton, có thể tham khảo video [Phân hình Newton](https://www.bilibili.com/video/BV1HQ4y1q78v) của 3Blue1Brown).

Giả sử nghiệm gần đúng hiện tại là $x_i$, ta vẽ đường thẳng $l$ tiếp xúc với $f(x)$ tại điểm $(x_i,f(x_i))$, gọi hoành độ giao điểm của $l$ với trục $x$ là $x_{i+1}$, khi đó đây sẽ là một nghiệm gần đúng tốt hơn. Lặp lại quá trình này.
Theo ý nghĩa hình học của đạo hàm, ta có mối quan hệ sau:

$$
 f'(x_i) = \frac{f(x_i)}{x_{i} - x_{i+1}}
$$

Biến đổi lại ta thu được công thức truy hồi sau:

$$
 x_{i+1} = x_i - \frac{f(x_i)}{f'(x_i)}
$$

Nói một cách trực quan, nếu $f(x)$ đủ trơn, thì khi số lần lặp tăng lên, $x_i$ sẽ ngày càng tiến gần đến nghiệm của phương trình.

Tốc độ hội tụ của phương pháp lặp Newton là bậc hai, điều này có nghĩa là sau mỗi lần lặp, số chữ số chính xác của nghiệm gần đúng sẽ tăng gấp đôi.
Về chứng minh tính hội tụ của phương pháp lặp Newton, có thể tham khảo [citizendium - Newton method Convergence analysis](http://en.citizendium.org/wiki/Newton%27s_method#Convergence_analysis)

Tất nhiên phương pháp lặp Newton cũng tồn tại những hạn chế nhất định, chi tiết xem phân tích tại [Xiaolin Wu - Roots of Equations trang 18 - 20](https://www.ece.mcmaster.ca/~xwu/part2.pdf)

## Tìm căn bậc hai

Ta thử dùng phương pháp lặp Newton để tìm căn bậc hai. Đặt $f(x)=x^2-n$, nghiệm gần đúng của phương trình này chính là giá trị gần đúng của $\sqrt{n}$. Từ đó ta thu được

$$
x_{i+1}=x_i-\frac{x_i^2-n}{2x_i}=\frac{x_i+\frac{n}{x_i}}{2}
$$

Khi cài đặt cần chú ý thiết lập độ chính xác phù hợp. Mã nguồn như sau

### Cài đặt

=== "C++"
    ```cpp
    double sqrt_newton(double n) {
      constexpr static double eps = 1E-15;
      double x = 1;
      while (true) {
        double nx = (x + n / x) / 2;
        if (abs(x - nx) < eps) break;
        x = nx;
      }
      return x;
    }
    ```

=== "Python"
    ```python
    def sqrt_newton(n):
        eps = 1e-15
        x = 1
        while True:
            nx = (x + n / x) / 2
            if abs(x - nx) < eps:
                break
            x = nx
        return x
    ```

## Tìm căn bậc hai nguyên

Mặc dù có thể gọi hàm `sqrt()` để lấy căn bậc hai, nhưng ở đây ta vẫn trình bày một biến thể của phương pháp lặp Newton dùng để tìm nghiệm nguyên lớn nhất của bất đẳng thức $x^2\le n$. Ta vẫn xét một quá trình tương tự lặp Newton, nhưng cần chỉnh sửa nhẹ ở điều kiện biên. Nếu $x$ giảm đi ở lần lặp trước mà ở lần lặp này lại tăng lên, thì bỏ qua lần lặp này và thoát vòng lặp.

Khi cài đặt cần xét riêng trường hợp $n=0$, nếu không lần lặp đầu tiên sẽ thu được $x=0$ và lần lặp tiếp theo sẽ bị chia cho 0. Ngoài ra, trong bản cài đặt C++, khi $n=2^{31}-1$, tổng $x+\lfloor n/x\rfloor=2^{31}$ ở lần lặp đầu tiên vượt quá phạm vi của `int`, vì vậy ta dùng `long long` để tính tổng này.

### Cài đặt

=== "C++"
    ```cpp
    int isqrt_newton(int n) {
      if (n == 0) return 0;
      int x = 1;
      bool decreased = false;
      for (;;) {
        int nx = ((long long)x + n / x) >> 1;
        if (x == nx || (nx > x && decreased)) break;
        decreased = nx < x;
        x = nx;
      }
      return x;
    }
    ```

=== "Python"
    ```python
    def isqrt_newton(n):
        if n == 0:
            return 0
        x = 1
        decreased = False
        while True:
            nx = (x + n // x) // 2
            if x == nx or (nx > x and decreased):
                break
            decreased = nx < x
            x = nx
        return x
    ```

## Căn bậc hai số lớn (độ chính xác cao)

Cuối cùng, ta xét phương pháp lặp Newton cho số lớn (độ chính xác cao). Cách lặp vẫn không đổi, nhưng lần này ta cần chú ý đến việc thiết lập nghiệm gần đúng ban đầu, tức là giá trị $x_0$. Do các số cần dùng độ chính xác cao thường rất lớn, nên các giá trị khởi tạo khác nhau sẽ ảnh hưởng rất lớn đến hiệu năng của thuật toán. Một ý tưởng tự nhiên là chọn $x_0=2^{\left\lfloor\frac{1}{2}\log_2n\right\rfloor}$, như vậy vừa có thể tính nhanh $x_0$, vừa cho một nghiệm gần đúng khá sát với căn bậc hai.

### Cài đặt

Dưới đây là bản cài đặt bằng Java:

```java
public static BigInteger isqrtNewton(BigInteger n) {
  if (n.signum() == 0)
    return BigInteger.ZERO;
  BigInteger a = BigInteger.ONE.shiftLeft(n.bitLength() / 2);
  boolean p_dec = false;
  for (;;) {
    BigInteger b = n.divide(a).add(a).shiftRight(1);
    if (a.compareTo(b) == 0 || a.compareTo(b) < 0 && p_dec)
      break;
    p_dec = a.compareTo(b) > 0;
    a = b;
  }
  return a;
}
```

Hiệu quả thực tế: khi $n=10^{1000}$, thời gian chạy của thuật toán là 60 ms; nếu ta không tối ưu giá trị $x_0$ mà bắt đầu lặp trực tiếp từ $x_0=1$, thời gian chạy sẽ tăng lên 120 ms.

## Bài tập

-   [UVa 10428 - The Roots](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=16&page=show_problem&problem=1369)
-   [LeetCode 69. Căn bậc hai của x](https://leetcode-cn.com/problems/sqrtx/)

    **Trang này được dịch chủ yếu từ bài viết tiếng Nga [Метод Ньютона (касательных) для поиска корней](http://e-maxx.ru/algo/roots_newton) và bản dịch tiếng Anh [Newton's method for finding roots](https://cp-algorithms.com/num_methods/roots_newton.html). Trong đó bản tiếng Nga phát hành theo giấy phép Public Domain + Leave a Link; bản tiếng Anh phát hành theo giấy phép CC-BY-SA 4.0.**
