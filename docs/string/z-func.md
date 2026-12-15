author: LeoJacob, Marcythm, minghu6

Quy ước: Chỉ số của string bắt đầu từ $0$.

## Định nghĩa

Đối với một string $s$ có độ dài $n$, định nghĩa hàm $z[i]$ biểu thị độ dài tiền tố chung dài nhất (LCP) của $s$ và $s[i,n-1]$ (tức là hậu tố bắt đầu bằng $s[i]$), khi đó $z$ được gọi là **hàm Z (Z-function)** của $s$. Đặc biệt, $z[0] = 0$.

Ở nước ngoài, thuật toán tính mảng này thường được gọi là **Z Algorithm**, còn tại Trung Quốc thường gọi là **KMP mở rộng** (exKMP).

Bài viết này giới thiệu thuật toán tính Z-function trong độ phức tạp thời gian $O(n)$ cùng các ứng dụng đa dạng của nó.

## Giải thích

Một số ví dụ dưới đây minh họa Z-function cho các string khác nhau:

-   $z(\mathtt{aaaaa}) = [0, 4, 3, 2, 1]$
-   $z(\mathtt{aaabaab}) = [0, 2, 1, 0, 2, 1, 0]$
-   $z(\mathtt{abacaba}) = [0, 0, 1, 0, 3, 0, 1]$

## Thuật toán naive { #thuật-toán-ngây-thơ }

Thuật toán naive (duyệt trâu) của Z-function có độ phức tạp $O(n^2)$:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        vector<int> z_function_trivial(string s) {
          int n = (int)s.length();
          vector<int> z(n);
          for (int i = 1; i < n; ++i)
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
          return z;
        }
        ```
    
    === "Python"
        ```python
        def z_function_trivial(s):
            n = len(s)
            z = [0] * n
            for i in range(1, n):
                while i + z[i] < n and s[z[i]] == s[i + z[i]]:
                    z[i] += 1
            return z
        ```

## Thuật toán tuyến tính

Giống như hầu hết các thuật toán được giới thiệu trong chủ đề string, điểm mấu chốt là vận dụng tư tưởng của automaton để tìm hàm chuyển trạng thái dưới các điều kiện ràng buộc, giúp tận dụng các trạng thái trước đó nhằm tăng tốc quá trình tính trạng thái mới.

Trong thuật toán này, chúng ta tính lần lượt giá trị của $z[i]$ từ $1$ đến $n-1$ ($z[0]=0$). Khi tính $z[i]$, ta sẽ tận dụng các giá trị $z[0],\ldots,z[i-1]$ đã được tính trước đó.

Với mỗi $i$, ta gọi đoạn $[i,i+z[i]-1]$ là **đoạn khớp** của $i$, hay còn gọi là Z-box.

Thuật toán duy trì đoạn khớp có đầu mút phải nằm xa nhất về bên phải, ký hiệu là $[l,r]$. Theo định nghĩa, $s[l,r]$ là một tiền tố của $s$. Khi tính $z[i]$, ta luôn đảm bảo $l\le i$. Ban đầu, $l=r=0$.

Khi tính $z[i]$:

-   Nếu $i\le r$, thì theo định nghĩa của $[l,r]$ ta có $s[i,r] = s[i-l,r-l]$, do đó $z[i]\ge \min(z[i-l],r-i+1)$. Lúc này:
    -   Nếu $z[i-l] < r-i+1$, thì $z[i] = z[i-l]$.
    -   Ngược lại, nếu $z[i-l]\ge r-i+1$, lúc này ta gán $z[i] = r-i+1$, sau đó duyệt trực tiếp các ký tự tiếp theo để mở rộng $z[i]$ cho đến khi không thể mở rộng được nữa.
-   Nếu $i>r$, thì ta áp dụng trực tiếp thuật toán naive, bắt đầu so sánh từ $s[i]$ để tính trực tiếp $z[i]$.
-   Sau khi tính xong $z[i]$, nếu $i+z[i]-1>r$, ta cần cập nhật $[l,r]$, tức là gán $l=i, r=i+z[i]-1$.

Bạn có thể truy cập [trang web này](https://personal.utdallas.edu/~besp/demo/John2010/z-algorithm.htm) để xem mô phỏng trực quan quá trình hoạt động của Z-function.

### Cài đặt

=== "C++"
    ```cpp
    vector<int> z_function(string s) {
      int n = (int)s.length();
      vector<int> z(n);
      for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i <= r && z[i - l] < r - i + 1) {
          z[i] = z[i - l];
        } else {
          z[i] = max(0, r - i + 1);
          while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        }
        if (i + z[i] - 1 > r) l = i, r = i + z[i] - 1;
      }
      return z;
    }
    ```

=== "Python"
    ```python
    def z_function(s):
        n = len(s)
        z = [0] * n
        l, r = 0, 0
        for i in range(1, n):
            if i <= r and z[i - l] < r - i + 1:
                z[i] = z[i - l]
            else:
                z[i] = max(0, r - i + 1)
                while i + z[i] < n and s[z[i]] == s[i + z[i]]:
                    z[i] += 1
            if i + z[i] - 1 > r:
                l = i
                r = i + z[i] - 1
        return z
    ```

## Phân tích độ phức tạp

Đối với vòng lặp `while` bên trong, mỗi lần thực thi đều làm $r$ dịch chuyển sang phải ít nhất $1$ vị trí, mà $r\le n-1$, nên tổng cộng thực hiện tối đa $n$ lần.

Đối với vòng lặp bên ngoài, chỉ duyệt tuyến tính một lượt.

Tổng độ phức tạp là $O(n)$.

## Ứng dụng

Bây giờ chúng ta sẽ xem xét các ứng dụng của Z-function trong một số trường hợp cụ thể.

Những ứng dụng này phần lớn tương tự với các ứng dụng của [Hàm tiền tố](./kmp.md).

### Khớp tất cả các substring { #khớp-tất-cả-các-chuỗi-con }

Để tránh nhầm lẫn, ta gọi $t$ là **văn bản** (text) và $p$ là **mẫu** (pattern). Bài toán đặt ra là: tìm tất cả các lần xuất hiện (occurrence) của mẫu $p$ trong văn bản $t$.

Để giải quyết bài toán này, ta tạo một string mới $s = p + \diamond + t$, tức là ghép $p$ và $t$ lại với nhau nhưng đặt ở giữa một ký tự phân tách $\diamond$ (ta chọn $\diamond$ sao cho nó chắc chắn không xuất hiện trong $p$ và $t$).

Đầu tiên, tính Z-function của $s$. Tiếp theo, với mọi $i$ thuộc đoạn $[0,|t| - 1]$, ta xét giá trị Z-function trong $s$ tại hậu tố bắt đầu bằng $t[i]$ là $k = z[i + |p| + 1]$. Nếu $k = |p|$, ta biết có một lần xuất hiện của $p$ tại vị trí thứ $i$ trong $t$; ngược lại, không có lần xuất hiện nào của $p$ tại vị trí thứ $i$ trong $t$.

Độ phức tạp thời gian (đồng thời cũng là độ phức tạp không gian) là $O(|t| + |p|)$.

### Số lượng substring phân biệt { #số-lượng-chuỗi-con-phân-biệt }

Cho một string $s$ có độ dài $n$, hãy tính số lượng substring phân biệt của $s$.

Xét cách tính tăng dần (incremental): khi đã biết số lượng substring phân biệt hiện tại của $s$, ta tính số lượng substring phân biệt sau khi thêm một ký tự vào cuối $s$.

Gọi $k$ là số lượng substring phân biệt hiện tại của $s$. Ta thêm một ký tự mới $c$ vào cuối $s$. Rõ ràng sẽ xuất hiện thêm một số substring mới kết thúc bằng $c$ (những substring kết thúc bằng $c$ và chưa từng xuất hiện trước đó).

Đặt string $t$ là string đảo ngược của $s + c$ (string đảo ngược là string được tạo thành bằng cách đảo ngược thứ tự các ký tự của string ban đầu). Nhiệm vụ của ta là đếm xem có bao nhiêu tiền tố của $t$ chưa từng xuất hiện ở vị trí nào khác trong $t$. Xét việc tính Z-function của $t$ và tìm giá trị lớn nhất $z_{\max}$ của nó. Khi đó, string đảo ngược của các tiền tố thuộc $t$ có độ dài nhỏ hơn hoặc bằng $z_{\max}$ chính là các substring kết thúc bằng $c$ đã từng xuất hiện trong $s$.

Do đó, số lượng substring mới xuất hiện sau khi thêm ký tự $c$ vào $s$ là $|t| - z_{\max}$.

Độ phức tạp thời gian của thuật toán là $O(n^2)$.

Lưu ý rằng bằng phương pháp tương tự, ta có thể tính lại số lượng substring phân biệt trong thời gian $O(n)$ sau khi thêm hoặc xóa một ký tự ở đầu mút (từ cuối hoặc đầu string).

### Chu kỳ nguyên của string { #chu-kỳ-nguyên-của-chuỗi }

Cho một string $s$ có độ dài $n$, hãy tìm chu kỳ nguyên ngắn nhất của nó, tức là tìm string $t$ ngắn nhất sao cho $s$ có thể được tạo thành bằng cách ghép nhiều string $t$ liên tiếp lại với nhau.

Xét việc tính Z-function của $s$, khi đó độ dài chu kỳ nguyên của nó là ước số $i$ nhỏ nhất của $n$ thỏa mãn $i+z[i]=n$.

Chứng minh của tính chất này giống với chứng minh khi áp dụng [Hàm tiền tố](./kmp.md).

## Bài tập luyện tập

-   [luogu P5410【Mẫu】KMP mở rộng/exKMP (Z-function)](https://www.luogu.com.cn/problem/P5410)
-   [luogu P7114【NOIP2020】Khớp string](https://www.luogu.com.cn/problem/P7114)
-   [CF126B Password](http://codeforces.com/problemset/problem/126/B)
-   [UVa # 455 Periodic Strings](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=396)
-   [UVa # 11022 String Factoring](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1963)
-   [UVa 11475 - Extend to Palindrome](http://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&category=24&page=show_problem&problem=2470)
-   [Codechef - Chef and Strings](https://www.codechef.com/problems/CHSTR)
-   [Codeforces - Prefixes and Suffixes](http://codeforces.com/problemset/problem/432/D)
-   [Leetcode 2223 - Sum of Scores of Built Strings](https://leetcode.com/problems/sum-of-scores-of-built-strings/)

**Trang này chủ yếu được dịch từ bài viết [Z-функция строки и её вычисление](http://e-maxx.ru/algo/z_function) và bản dịch tiếng Anh [Z-function and its calculation](https://cp-algorithms.com/string/z-function.html). Trong đó, bản tiếng Nga có giấy phép Public Domain + Leave a Link; bản tiếng Anh có giấy phép CC-BY-SA 4.0.**
