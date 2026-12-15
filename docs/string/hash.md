## Định nghĩa

Ta định nghĩa một hàm $f$ ánh xạ một string sang một số nguyên, hàm $f$ này được gọi là hàm Hash.

Ta kỳ vọng hàm $f$ này có thể giúp ta dễ dàng kiểm tra xem hai string có bằng nhau hay không.

## Tư tưởng của Hash

Tư tưởng cốt lõi của Hash là ánh xạ đầu vào vào một miền giá trị nhỏ hơn, có thể so sánh một cách thuận tiện.

??? warning "Warning"
    Khái niệm "miền giá trị nhỏ" ở đây có ý nghĩa khác nhau trong từng trường hợp.
    
    Trong [Bảng băm (Hash Table)](../ds/hash.md), miền giá trị cần đủ nhỏ để có thể chấp nhận độ phức tạp không gian và thời gian tuyến tính.
    
    Trong Hash string, miền giá trị cần đủ nhỏ để có thể so sánh nhanh chóng ($10^9$, $10^{18}$ đều có thể so sánh rất nhanh).
    
    Đồng thời, để giảm tỷ lệ xung đột Hash, miền giá trị cũng không được quá nhỏ.

## Tính chất

Cụ thể, hai tính chất quan trọng nhất của hàm Hash có thể tóm tắt thành hai ý sau:

1.  Khi giá trị hàm Hash khác nhau, hai string chắc chắn khác nhau;

2.  Khi giá trị hàm Hash giống nhau, hai string chưa chắc đã giống nhau (nhưng có xác suất rất cao là giống nhau, và tất nhiên ta luôn mong muốn chúng luôn giống nhau).

    Ta gọi hiện tượng giá trị hàm Hash giống nhau nhưng hai string ban đầu khác nhau là va chạm Hash (Hash collision).

## Giải thích

Điều ta cần quan tâm là gì?

Độ phức tạp thời gian và độ chính xác của Hash.

Thông thường ta sử dụng Hash đa thức. Với một string $s$ có độ dài $l$, có thể định nghĩa hàm Hash đa thức: $f(s) = \sum_{i=1}^{l} s[i] \times b^{l-i} \pmod M$. Ví dụ, với string $xyz$, giá trị hàm Hash của nó là $xb^2+yb+z$.

Cần lưu ý đặc biệt rằng cũng có nhiều người sử dụng một định nghĩa hàm Hash khác, đó là $f(s) = \sum_{i=1}^{l} s[i] \times b^{i-1} \pmod M$. Với định nghĩa này, giá trị Hash của cùng string $xyz$ sẽ trở thành $x+yb+zb^2$.

Rõ ràng cả hai định nghĩa hàm Hash trên đều khả thi, nhưng công thức tính giá trị Hash của substring (sẽ trình bày ở phần sau) của hai cách này là khác nhau, vì vậy cần hết sức chú ý **không được nhầm lẫn hai cách Hash khác nhau này**.

Do định nghĩa Hash đầu tiên có cách tính đơn giản hơn, được nhiều người sử dụng hơn và có thể liên tưởng như một số ở hệ cơ số $b$ để dễ hiểu hơn, nên toàn bộ nội dung thảo luận bên dưới trong bài viết này đều sử dụng hàm Hash định nghĩa bởi $f(s) = \sum_{i=1}^{l} s[i] \times b^{l-i} \pmod M$.

Ngoài ra, đôi khi để thuận tiện và mở rộng modulo, trong C++ ta sử dụng `unsigned long long` để lưu kết quả của hàm Hash. Nhờ đặc tính của C++, việc này tương đương với đặt modulo $M$ bằng $2^{64}$, cũng là một lựa chọn khá tốt.

Độ chính xác sẽ được thảo luận ở phần sau.

## Phân tích tỷ lệ lỗi của Hash

### Xung đột Hash

Xung đột Hash là hiện tượng hai string khác nhau được ánh xạ tới cùng một giá trị Hash.

Giả sử không gian giá trị của Hash (tổng số giá trị Hash có thể xuất hiện) là $d$, số lần tính (số lượng string cần tính Hash) là $n$.

Khi đó xác suất xảy ra xung đột Hash là:

$$
p(n,d) = 1 - \frac{d!}{d^n\left(d-n\right)!} \approx 1 - \exp(-\frac{n(n-1)}{2d} )
$$

??? note "Chứng minh"
    Khi xác suất sinh ra mỗi giá trị trong Hash là như nhau, xác suất để Hash không bị xung đột là:
    
    $$
    \overline{p}(n,d) = 1 \cdot \left (1 - \frac{1}{d} \right) \cdot \left ( 1- \frac{2}{d}\right) \cdots \left ( 1- \frac{n-1}{d}\right)
    $$
    
    Rút gọn ta được:
    
    $$
    \begin{aligned}
    \overline{p}(n,d) 
    & = \frac{d}{d}\cdot \frac{d-1}{d}\cdot \frac{d-2}{d} \cdots \frac{d-n+1}{d}\\
    & = \frac{d\cdot (d-1)\cdot (d-2)\cdots(d-n+1)}{d^n}\\
    & = \frac{d!}{d^n\left(d-n\right)!}
    \end{aligned}
    $$
    
    Khi đó xác suất xảy ra xung đột Hash là:
    
    $$
    p(n,d) = 1 - \frac{d!}{d^n\left(d-n\right)!}
    $$
    
    Công thức này vẫn còn quá phức tạp, ta tiếp tục rút gọn.
    
    Theo khai triển Taylor:
    
    $$
    \exp(x) = \sum_{k=0}^{\infty}\frac{x^k}{k!}=1+x+\frac{x^2}{2}+\frac{x^3}{6}+\frac{x^4}{24}+\cdots
    $$
    
    Khi $x$ là một giá trị rất nhỏ, $\exp(x)$ tiến tới $1+x$.
    
    Thay vào công thức ban đầu của xác suất không xung đột Hash:
    
    $$
    \overline{p}(n,d) \approx 1 \cdot \exp(-\frac{1}{d}) \cdot \exp(-\frac{2}{d}) \cdots \exp(-\frac{n-1}{d})
    $$
    
    Rút gọn:
    
    $$
    \begin{aligned}
    \overline{p}(n,d) & \approx \exp(-\frac{1}{d} - \frac{2}{d} - \cdots -\frac{n-1}{d})\\
    &=\exp(-\frac{n(n-1)}{2d} )
    \end{aligned}
    $$
    
    Vậy xác suất xảy ra xung đột Hash là:
    
    $$
    p(n,d) \approx 1 - \exp(-\frac{n(n-1)}{2d})
    $$

### Đánh sập Hash modulo lớn

Chú ý công thức sau:

$$
p(n,d) \approx 1 - \exp(-\frac{n(n-1)}{2d} )
$$

Để đánh sập (làm xung đột) Hash, ta cần thỏa mãn các điều kiện sau:

1.  Số lượng string khác nhau có thể xuất hiện phải lớn hơn modulo.
2.  $1-p(n,d)$ phải càng nhỏ càng tốt.

Ví dụ:

Nếu tập ký tự gồm **chữ cái hoa, chữ cái thường và chữ số**, và modulo là $10^9+7$:

$\log_{62}(10^9+7)\approx 5.02$, vì vậy chọn độ dài string là $6$.

$p(10^6,10^9+7) \approx 1$

Do đó với phạm vi này, nếu ta sinh ngẫu nhiên $10^6$ string độ dài $6$, xác suất tồn tại hai string có cùng giá trị Hash gần như là $100\%$.

### Đánh sập Hash tràn số tự nhiên

Loại Hash này có modulo quá lớn nên không thể dùng cách trên để đánh sập, vì vậy ta cần một phương pháp khác.

Trước hết, loại Hash này có dạng $f(s) = \sum_{i=1}^{l} s[i] \times b^{l-i}$, ta chia trường hợp theo $b$ để xét.

#### b là số chẵn

Khi đó $f(s) = s_1\cdot b^l + s_2\cdot b^{l-1} + \cdots + s_l\cdot b \pmod M$, với $M$ là $2^{64}$.

Dễ thấy nếu $l \ge 64$, thì $s_i\cdot b^l \equiv 0 \pmod M$.

Vì vậy ta chỉ cần dựng các string có dạng:

`aaa...a`

`baa...a`

với độ dài lớn hơn $64$ là có thể gây xung đột.

#### b là số lẻ

Định nghĩa $!s_i$ là string thu được bằng cách đảo ngược tất cả các ký tự trong $s_i$.

Ví dụ:

$s_i = abaab$

$!s_i = babba$

Tức là đổi `a` thành `b`, đổi `b` thành `a`.

Định nghĩa tiếp $hash_i$ là giá trị Hash của $s_i$, $!hash_i$ là giá trị Hash của $!s_i$.

Liên tục dựng $s_i = s_{i-1} + !s_{i-1}$.

$s_{12}$ và $!s_{12}$ chính là hai string mà ta cần tìm.

??? note "Suy dẫn"
    Trước hết, ta có:
    
    $$
    \begin{aligned}
    hash_i = hash_{i-1}\cdot base^{2^{i-2}} + !hash_{i-1}\\
    !hash_{i} = !hash_{i-1}\cdot base^{2^{i-2}}+hash_{i-1}
    \end{aligned}
    $$
    
    Thử trừ hai vế cho nhau:
    
    $$
    \begin{aligned}
    &hash_i - !hash_i\\
    =\ &hash_{i-1}\cdot base^{2^{i-2}} + !hash_{i-1}-(!hash_{i-1}\cdot base^{2^{i-2}}+hash_{i-1})\\
    =\ &(hash_{i-1}-!hash_{i-1})\cdot (base^{2^{i-2}}-1)
    \end{aligned}
    $$
    
    Nhận thấy xuất hiện $2^i$, nhưng biểu thức gốc quá phức tạp, ta thử đặt ẩn phụ:
    
    Đặt:
    
    $$
    \begin{aligned}
    f_i = hash_i - !hash_i\\
    g_i = base^{2^{i-2}}-1
    \end{aligned}
    $$
    
    Theo biểu thức ban đầu, ta có:
    
    $$
    \begin{aligned}
    f_i &= f_{i-1} \cdot g_i\\
        &=f_1 \cdot g_2 \cdot g_3 \cdots g_{i}\\
    \end{aligned}
    $$
    
    Vì $base^{2^{i-2}}$ chắc chắn là số lẻ, nên $g_i$ chắc chắn là số chẵn.
    
    Suy ra:
    
    $$
    2^{i-1} | f_i
    $$
    
    Nhưng như vậy vẫn quá lớn, phải tới $i-1\ge 64$ mới đánh sập được, ta tiếp tục rút gọn:
    
    $$
    g_i = base^{2^{i-2}}-1 = (base^{2^{i-3}}-1)\cdot(base^{2^{i-3}}+1)\\
    $$
    
    Tức là $g_i$ có dạng $g_{i-1} \cdot c\ (c \equiv 0 \pmod 2)$.
    
    Do đó $2 | g_2$, $4 | g_3$, …, tức là:
    
    $$
    \begin{aligned}
    & 2^{i-1} &| g_i\\
    &2^1\cdot2^2\cdot2^3\cdots2^{i-1} &| f_i\\
    &2^{i(i-1)/2} &| f_i
    \end{aligned}
    $$
    
    Nghĩa là khi $i=12$ thì đã đủ để $2^{64} | hash_i - !hash_i$ đạt yêu cầu.

### Bài tập ví dụ

???+ note "[Bài tập ví dụ: BZOJ 3097 Hash Killer I](https://hydro.ac/p/bzoj-P3097)"
    Cho một hàm Hash cài đặt bằng **tràn số tự nhiên**, yêu cầu dựng một string để đánh sập nó.

???+ note "[Bài tập ví dụ: BZOJ 3098 Hash Killer II](https://hydro.ac/p/bzoj-P3098)"
    Cho một hàm Hash cài đặt bằng **modulo lớn**, yêu cầu dựng một string để đánh sập nó.

???+ note "[Bài tập ví dụ: Luogu U461211 字符串 Hash（数据加强）](https://www.luogu.com.cn/problem/U461211)"
    Cho $n$ string, đếm xem có bao nhiêu string khác nhau.

## Cải tiến Hash

### Hash nhiều giá trị

Sau khi xem nhiều cách đánh sập ở trên, tất nhiên cũng có cách khắc phục.

Hash nhiều giá trị là việc sử dụng nhiều hàm Hash với modulo khác nhau cho mỗi hàm, nhờ đó có thể giải quyết vấn đề xung đột Hash.

Khi kiểm tra, chỉ cần có một giá trị Hash khác nhau thì coi hai string là khác nhau; nếu tất cả giá trị Hash đều giống nhau thì coi hai string là giống nhau.

Thông thường, Hash hai giá trị (Double Hash) là đã đủ dùng.

### Truy vấn Hash substring nhiều lần { #truy-vấn-hash-xâu-con-nhiều-lần }

Độ phức tạp để tính giá trị Hash của một string trong một lần là $O(n)$ với $n$ là độ dài string, không khác gì so khớp vét cạn; nếu cần truy vấn giá trị Hash của nhiều substring thuộc một string, việc tính lại mỗi lần sẽ có hiệu năng rất thấp.

Phương pháp thường dùng là tiền xử lý giá trị Hash của từng tiền tố trên toàn bộ string, coi giá trị Hash như một số ở hệ cơ số $b$ lấy phần dư theo $M$, nhờ vậy mỗi lần có thể tính nhanh giá trị Hash của substring:

Gọi $f_i(s)$ biểu diễn $f(s[1..i])$, tức là giá trị Hash của tiền tố độ dài $i$ của string gốc, khi đó theo định nghĩa ta có $f_i(s)=s[1]\cdot b^{i-1}+s[2]\cdot b^{i-2}+\dots+s[i-1]\cdot b+s[i]$.

Bây giờ, ta muốn tính nhanh $f(s[l..r])$ theo cách tương tự mảng cộng dồn (Prefix Sum). Theo định nghĩa, giá trị Hash của string $s[l..r]$ là $f(s[l..r])=s[l]\cdot b^{r-l}+s[l+1]\cdot b^{r-l-1}+\dots+s[r-1]\cdot b+s[r]$.

Quan sát và đối chiếu hai biểu thức trên, ta thấy $f(s[l..r])=f_r(s)-f_{l-1}(s) \times b^{r-l+1}$ luôn đúng (có thể tự thay số vào để kiểm chứng), do đó dùng công thức này có thể lấy được giá trị Hash của substring một cách nhanh chóng. Trong đó $b^{r-l+1}$ có thể tiền xử lý trong $O(n)$ rồi trả lời mỗi truy vấn trong $O(1)$ (tất nhiên cũng có thể dùng lũy thừa nhanh để trả lời mỗi truy vấn trong $O(\log n)$).

## Cài đặt

### Hash theo modulo:

Chú thích: Hiệu năng khá thấp, không khuyến khích dùng trong thực tế.

=== "C++"
    ```cpp
    using std::string;
    
    constexpr int M = 1e9 + 7;
    constexpr int B = 233;
    
    using ll = long long;
    
    int get_hash(const string& s) {
      int res = 0;
      for (int i = 0; i < s.size(); ++i) {
        res = ((ll)res * B + s[i]) % M;
      }
      return res;
    }
    
    bool cmp(const string& s, const string& t) {
      return get_hash(s) == get_hash(t);
    }
    ```

=== "Python"
    ```python
    M = int(1e9 + 7)
    B = 233
    
    
    def get_hash(s):
        res = 0
        for char in s:
            res = (res * B + ord(char)) % M
        return res
    
    
    def cmp(s, t):
        return get_hash(s) == get_hash(t)
    ```

### Hash hai giá trị (Double Hash):

=== "C++"
    ```cpp
    using ull = unsigned long long;
    ull base = 131;
    ull mod1 = 212370440130137957, mod2 = 1e9 + 7;
    
    ull get_hash1(std::string s) {
      int len = s.size();
      ull ans = 0;
      for (int i = 0; i < len; i++) ans = (ans * base + (ull)s[i]) % mod1;
      return ans;
    }
    
    ull get_hash2(std::string s) {
      int len = s.size();
      ull ans = 0;
      for (int i = 0; i < len; i++) ans = (ans * base + (ull)s[i]) % mod2;
      return ans;
    }
    
    bool cmp(const std::string s, const std::string t) {
      bool f1 = get_hash1(s) != get_hash1(t);
      bool f2 = get_hash2(s) != get_hash2(t);
      return f1 || f2;
    }
    ```

=== "Python"
    ```python
    def get_hash1(s: str) -> int:
        base = 131
        mod1 = 212370440130137957
        ans = 0
        for char in s:
            ans = (ans * base + ord(char)) % mod1
        return ans
    
    
    def get_hash2(s: str) -> int:
        base = 131
        mod2 = 1000000007
        ans = 0
        for char in s:
            ans = (ans * base + ord(char)) % mod2
        return ans
    
    
    def cmp(s: str, t: str) -> bool:
        f1 = get_hash1(s) != get_hash1(t)
        f2 = get_hash2(s) != get_hash2(t)
        return f1 or f2
    ```

## Ứng dụng của Hash

### So khớp string { #so-khớp-xâu }

Sau khi tính giá trị Hash của string mẫu, tính giá trị Hash của từng substring có độ dài bằng độ dài string mẫu trong string văn bản, rồi lần lượt so sánh với giá trị Hash của string mẫu là được.

### So khớp string cho phép sai lệch tối đa $k$ lần { #so-khớp-xâu-cho-phép-sai-lệch-tối-đa-k-lần }

Bài toán: Cho string nguồn $s$ độ dài $n$ và string mẫu $p$ độ dài $m$, yêu cầu tìm xem trong string nguồn có bao nhiêu substring khớp với string mẫu. $s'$ khớp với $p$ khi và chỉ khi $s'$ và $p$ có cùng độ dài và có tối đa $k$ vị trí ký tự khác nhau. Trong đó $1\leq n,m\leq 10^6$, $0\leq k\leq 5$.

Bài này không thể giải bằng KMP, nhưng có thể giải bằng Hash + Tìm kiếm nhị phân.

Duyệt tất cả các substring có thể khớp; giả sử substring đang xét là $s'$, bằng Hash + Tìm kiếm nhị phân có thể tìm nhanh vị trí đầu tiên khác nhau giữa $s'$ và $p$. Sau đó bỏ đi phần từ vị trí sai lệch đó trở về trước của $s'$ và $p$, rồi tiếp tục tìm vị trí sai lệch kế tiếp. Quá trình này thực hiện tối đa $k$ lần.

Tổng độ phức tạp thời gian là $O(m+kn\log_2m)$.

### Substring đối xứng dài nhất { #xâu-con-đối-xứng-dài-nhất }

Chặt nhị phân kết quả; khi kiểm tra tính khả thi thì duyệt tâm đối xứng (trục đối xứng), dùng Hash để kiểm tra hai bên có bằng nhau không. Cần tiền xử lý riêng giá trị Hash theo chiều xuôi và chiều ngược. Độ phức tạp thời gian là $O(n\log n)$.

Bài toán này có thể giải trong thời gian $O(n)$ bằng [thuật toán Manacher](./manacher.md).

Dùng Hash cũng có thể giải bài toán này trong $O(n)$, cụ thể như sau: gọi $R_i$ là độ dài string đối xứng dài nhất kết thúc tại $i$, khi đó đáp án chính là $\max_{i=1}^nR_i$. Nhận xét rằng $R_i\leq R_{i-1}+2$, do đó ta chỉ cần vét cạn giảm dần từ $R_{i-1}+2$ cho đến khi tìm được string đối xứng đầu tiên. Gọi biến $z$ là giá trị $R_i$ đang xét, ban đầu bằng $0$; mỗi khi $i$ tăng thêm $1$ thì $z$ tăng lên $2$, sau đó mỗi vòng lặp vét cạn sẽ giảm $z$ đi $1$, nên vòng lặp vét cạn xảy ra tối đa $2n$ lần, tổng độ phức tạp thời gian là $O(n)$.

### Substring chung dài nhất { #xâu-con-chung-dài-nhất }

Bài toán: Cho $m$ string khác rỗng có tổng độ dài không vượt quá $n$, tìm substring chung dài nhất của tất cả các string đó; nếu có nhiều đáp án, in ra một string bất kỳ. Trong đó $1\leq m, n\leq 10^6$.

Rõ ràng nếu tồn tại substring chung độ dài $k$, thì substring chung độ dài $k-1$ chắc chắn cũng tồn tại. Do đó ta có thể tìm kiếm nhị phân độ dài của substring chung dài nhất. Giả sử độ dài đang xét là $k$, logic của hàm `check(k)` là tính Hash cho tất cả các substring độ dài $k$ trong mọi string, đưa các giá trị Hash vào $m$ bảng băm để lưu trữ. Sau đó lấy giao của chúng là được.

Độ phức tạp thời gian là $O(m+n\log n)$.

### Đếm số lượng substring phân biệt trong một string { #đếm-số-lượng-xâu-con-phân-biệt-trong-một-xâu }

Bài toán: Cho một string độ dài $n$ chỉ gồm các chữ cái tiếng Anh viết thường, tìm số lượng substring khác nhau trong string đó.

Để giải quyết bài toán này, ta duyệt qua mọi độ dài $l=1,\cdots ,n$ của substring. Với mỗi độ dài $l$, ta nhân giá trị Hash của các substring đó với cùng một lũy thừa của $b$ rồi lưu vào một mảng. Số phần tử phân biệt trong mảng chính là số lượng substring khác nhau có độ dài đó trong string, và ta cộng số này vào đáp án cuối cùng.

Để thuận tiện, ta dùng $h [i]$ làm Hash tiền tố các ký tự, và định nghĩa $h[0]=0$.

??? note "Code tham khảo"
    ```cpp
    int count_unique_substrings(string const& s) {
      int n = s.size();
    
      constexpr static int b = 31;
      constexpr static int m = 1e9 + 9;
      vector<long long> b_pow(n);
      b_pow[0] = 1;
      for (int i = 1; i < n; i++) b_pow[i] = (b_pow[i - 1] * b) % m;
    
      vector<long long> h(n + 1, 0);
      for (int i = 0; i < n; i++)
        h[i + 1] = (h[i] + (s[i] - 'a' + 1) * b_pow[i]) % m;
    
      int cnt = 0;
      for (int l = 1; l <= n; l++) {
        set<long long> hs;
        for (int i = 0; i <= n - l; i++) {
          long long cur_h = (h[i + l] + m - h[i]) % m;
          cur_h = (cur_h * b_pow[n - i - 1]) % m;
          hs.insert(cur_h);
        }
        cnt += hs.size();
      }
      return cnt;
    }
    ```

### Bài tập ví dụ

???+ note "[CF1200E Compress Words](http://codeforces.com/contest/1200/problem/E)"
    Cho một số string, string đáp án ban đầu rỗng. Ở bước thứ $i$, nối string thứ $i$ vào cuối string đáp án, nhưng loại bỏ tối đa phần trùng lặp (tức là bỏ đi phần dài nhất vừa là hậu tố của string đáp án cũ, vừa là tiền tố của string thứ $i$). Hãy tìm string thu được sau cùng.
    
    Số lượng string không quá $10^5$, tổng độ dài không quá $10^6$.
    
    ??? note "Lời giải"
        Mỗi lần cần tìm string dài nhất vừa là hậu tố của string đáp án cũ, vừa là tiền tố của string thứ $i$. Duyệt độ dài của string này rồi so sánh bằng Hash là được.
        
        Tất nhiên, bài toán này cũng có thể giải bằng [thuật toán KMP](./kmp.md).
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/string/code/hash/hash_1.cpp"
        ```

**Một phần nội dung của trang này được dịch từ bài viết [строковый хеш](https://github.com/e-maxx-eng/e-maxx-eng/blob/61aff51f658644424c5e1b717f14fb7bf054ae80/src/string/string-hashing.md) và bản dịch tiếng Anh [String Hashing](https://cp-algorithms.com/string/string-hashing.html). Trong đó bản tiếng Nga có giấy phép bản quyền Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền CC-BY-SA 4.0.**
