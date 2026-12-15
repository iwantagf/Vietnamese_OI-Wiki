## String lặp đôi { #xâu-lặp-đôi }

### Định nghĩa

Cho một string $s$ có độ dài $n$.

Chúng ta gọi string mới được tạo thành bằng cách viết liên tiếp một string hai lần là **string lặp đôi (tandem repetition)**. Dưới đây, để diễn đạt chính xác, chúng ta gọi string được lặp lại này là string gốc. Nói cách khác, một string lặp đôi tương đương với một cặp chỉ số $(i, j)$ sao cho $s[i \dots j]$ được tạo thành bằng cách ghép hai string giống nhau.

Mục tiêu của bạn là tìm tất cả các string lặp đôi trong string $s$ đã cho. Hoặc giải quyết một bài toán đơn giản hơn: tìm một string lặp đôi bất kỳ hoặc string lặp đôi dài nhất trong string $s$.

Thuật toán dưới đây được Michael Main và Richard J. Lorentz đề xuất vào năm 1982.

???+ note "Quy ước"
    Dưới đây tất cả các chỉ số của string đều bắt đầu từ $0$.
    
    Dưới đây, ký hiệu $\overline{s}$ là string đảo ngược của $s$. Ví dụ $\overline{\tt abc} = \tt cba$.

### Giải thích

Xét string $\tt acababaee$, string này bao gồm ba string lặp đôi, lần lượt là:

-   $s[2 \dots 5] = \tt abab$
-   $s[3 \dots 6] = \tt baba$
-   $s[7 \dots 8] = \tt ee$

Dưới đây là một ví dụ khác, xét string $\tt abaaba$, string này chỉ có hai string lặp đôi:

-   $s[0 \dots 5] = \tt abaaba$
-   $s[2 \dots 3] = \tt aa$

### Số lượng string lặp đôi { #số-lượng-xâu-lặp-đôi }

Một string có độ dài $n$ có thể có tới $O(n^2)$ string lặp đôi, một ví dụ hiển nhiên là string gồm $n$ chữ cái giống hệt nhau; trong trường hợp này, chỉ cần substring có độ dài chẵn thì substring đó là string lặp đôi. Trong đa số trường hợp, một string tuần hoàn có chu kỳ tương đối nhỏ sẽ có rất nhiều string lặp đôi.

Nhưng điều này không ảnh hưởng đến việc chúng ta tính toán số lượng string lặp đôi trong thời gian $O(n \log n)$. Bởi vì thuật toán này biểu diễn các string lặp đôi dưới một dạng nén nào đó, cho phép chúng ta nén nhiều string lặp đôi thành một.

Dưới đây là một số kết luận thú vị về số lượng string lặp đôi:

-   Nếu string gốc của một string lặp đôi không phải là string lặp đôi, chúng ta gọi string lặp đôi này là **string lặp đôi nguyên thủy (primitive repetition)**. Có thể chứng minh rằng có tối đa $O(n \log n)$ string lặp đôi nguyên thủy.
-   Nếu nén string lặp đôi bằng bộ ba Crochemore $(i, p, r)$, trong đó $i$ là vị trí bắt đầu của string lặp đôi, $p$ là độ dài của một đoạn tuần hoàn nào đó của string lặp đôi đó (chú ý không phải độ dài string gốc!), $r$ là số lần đoạn tuần hoàn này lặp lại. Thì tất cả các string lặp đôi của một string có thể được biểu diễn bằng $O(n \log n)$ bộ ba Crochemore.
-   String Fibonacci được định nghĩa như sau:

$$
\begin{align} t_0 &= a, \\ t_1 &= b, \\ t_i &= t_{i-1} + t_{i-2}, \end{align}
$$

Có thể thấy string Fibonacci có tính tuần hoàn rất cao. Đối với string Fibonacci $t_i$ có độ dài $f_i$, ngay cả khi sử dụng bộ ba Crochemore để nén, cũng có $O(f_i \log f_i)$ bộ ba. Số lượng string lặp đôi nguyên thủy của nó cũng có $O(f_i \log f_i)$.

## Thuật toán Main–Lorentz

### Giải thích

Tư tưởng cốt lõi của thuật toán Main–Lorentz là **Chia để trị**.

Thuật toán này chia string thành hai phần trái và phải, trước tiên tính số lượng string lặp đôi nằm hoàn toàn ở phần bên trái (hoặc bên phải) của string, sau đó tính số lượng string lặp đôi có vị trí bắt đầu ở phần bên trái và kết thúc ở phần bên phải. (Dưới đây, chúng ta gọi loại string lặp đôi này là **string lặp đôi giao nhau**)

Tính số lượng string lặp đôi giao nhau là điểm mấu chốt của thuật toán Main–Lorentz, chúng ta sẽ thảo luận chi tiết ở phần dưới đây.

### Quy trình

#### Tìm kiếm string lặp đôi giao nhau { #tìm-kiếm-xâu-lặp-đôi-giao-nhau }

Chúng ta ký hiệu phần bên trái của một string là $u$, phần bên phải là $v$. Khi đó $s = u + v$, và độ dài của $u, v$ xấp xỉ một nửa độ dài của $s$.

Đối với bất kỳ string lặp đôi nào, chúng ta xét ký tự ở giữa của nó. Ở đây, chúng ta gọi ký tự đầu tiên của nửa bên phải của một string lặp đôi là ký tự giữa của nó, nói cách khác, nếu $s[i...j]$ là string lặp đôi, thì ký tự giữa của nó là $s[(i + j + 1)/2]$. Nếu ký tự giữa của một string lặp đôi nằm trong $u$, thì string lặp đôi này được gọi là **lệch trái (left)**, ngược lại thì gọi là **lệch phải (right)**.

Tiếp theo, chúng ta sẽ thảo luận cách tìm tất cả các string lặp đôi lệch trái.

Chúng ta ký hiệu độ dài của một string lặp đôi lệch trái là $2l$. Xét ký tự đầu tiên của string lặp đôi này rơi vào $v$ (tức là $s[|u|]$), ký tự này nhất định trùng khớp với một ký tự $u[\textit{cntr}]$ nào đó trong $u$.

Cố định $\textit{cntr}$, tìm tất cả các string lặp đôi thỏa mãn điều kiện. Lấy một ví dụ: đối với string $\tt c \; \underset{\textit{cntr}}{a} \; c \; | \; a \; d \; a$ (dấu $\tt |$ này dùng để phân biệt hai phần trái phải), cố định $cntr = 1$, thì string lặp đôi $\tt caca$ thỏa mãn yêu cầu.

Rõ ràng, một khi chúng ta cố định $\textit{cntr}$, thì chúng ta đồng thời cũng cố định giá trị của $l$. Một khi biết cách tìm tất cả các string lặp đôi, chúng ta có thể duyệt giá trị của $\textit{cntr}$ từ $0$ đến $|u| - 1$, rồi tìm tất cả các string lặp đôi thỏa mãn điều kiện.

#### Kiểm tra string lặp đôi lệch trái { #kiểm-tra-xâu-lặp-đôi-lệch-trái }

Ngay cả khi đã cố định $\textit{cntr}$, vẫn có thể có nhiều string lặp đôi thỏa mãn điều kiện, làm thế nào để chúng ta tìm được tất cả các string lặp đôi thỏa mãn điều kiện?

Chúng ta lấy thêm một ví dụ nữa, đối với string lặp đôi $\overbrace{\tt a}^{l_1} \overbrace{\underset{\textit{cntr}}{\tt b} \tt c}^{l_2} \overbrace{\tt a}^{l_1}  \; | \; \overbrace{\tt b \; \tt c}^{l_2}$ trong string $\tt abcabcac$, chúng ta ký hiệu $l_1$ là độ dài của substring từ ký tự đầu tiên của string lặp đôi đó đến $s[\textit{cntr} - 1]$, ký hiệu $l_2$ là độ dài của substring từ $s[\textit{cntr}]$ đến ký tự cuối cùng của string gốc bên trái trong string lặp đôi đó.

Khi đó, chúng ta có thể đưa ra **điều kiện cần và đủ** để một substring có độ dài $2l = 2(l_1 + l_2) = 2(|u| - \textit{cntr})$ là một string lặp đôi:

Ký hiệu $k_1$ là số nguyên lớn nhất thỏa mãn $u[\textit{cntr} - k_1 \dots \textit{cntr} - 1] = u[|u| - k_1 \dots |u| - 1]$, ký hiệu $k_2$ là số nguyên lớn nhất thỏa mãn $u[\textit{cntr} \dots \textit{cntr} + k_2 - 1] = v[0 \dots k_2 - 1]$. Khi đó với mọi cặp $(l_1, l_2)$ thỏa mãn $l_1 \leq k_1$, $l_2 \leq k_2$, chúng ta đều có thể tìm được chính xác một string lặp đôi tương ứng với nó.

Tóm tắt lại, ta có:

-   Cố định một $\textit{cntr}$.
-   Khi đó độ dài của các string lặp đôi chúng ta cần tìm lúc này đều là $2l = 2(|u| - \textit{cntr})$. Lúc này vẫn có thể có nhiều string lặp đôi thỏa mãn điều kiện, tùy thuộc vào giá trị của $l_1$ và $l_2$.
-   Tính $k_1$, $k_2$ đã đề cập ở trên.
-   Khi đó tất cả các string lặp đôi thỏa mãn điều kiện đều thỏa mãn:

$$
\begin{align} l_1 + l_2 &= l = |u| - \textit{cntr} \\ l_1 &\le k_1, \\ l_2 &\le k_2. \\ \end{align}
$$

Tiếp theo, chỉ cần xem xét cách tính nhanh $k_1$ và $k_2$. Nhờ [Z-function](./z-func.md), chúng ta có thể tính chúng trong $O(1)$:

-   Tính $k_1$: chỉ cần tính Z-function của $\overline{u}$.
-   Tính $k_2$: chỉ cần tính Z-function của $v + \# + u$, trong đó $\#$ là một ký tự không xuất hiện trong cả $u$ lẫn $v$.

#### String lặp đôi lệch phải { #xâu-lặp-đôi-lệch-phải }

Phương pháp tính string lặp đôi lệch phải gần như giống hệt với phương pháp tính string lặp đôi lệch trái. Xét ký tự đầu tiên của string lặp đôi đó rơi vào $u$ (tức là $s[|u| - 1]$), thì nó nhất định trùng khớp với một ký tự nào đó trong $v$, ký hiệu vị trí của ký tự này trong $v$ là $\textit{cntr}$.

Gọi $k_1$ là số nguyên lớn nhất thỏa mãn $v[\textit{cntr} - k_1 + 1 \dots \textit{cntr}] = u[|u| - k_1 \dots |u| - 1]$, $k_2$ là số nguyên lớn nhất thỏa mãn $v[\textit{cntr} + 1 \dots \textit{cntr} + k_2] = v[0 \dots k_2 - 1]$. Lần lượt tính Z-function của $\overline{u} + \# + \overline{v}$ và $v$, ta có thể thu được $k_1$ và $k_2$.

Duyệt $\textit{cntr}$, dùng phương pháp tương tự để tìm các string lặp đôi lệch phải là được.

### Cài đặt

Thuật toán Main–Lorentz đưa ra tất cả các string lặp đôi dưới dạng bộ bốn $(\textit{cntr}, l, k_1, k_2)$. Nếu bạn chỉ cần tính số lượng string lặp đôi, hoặc chỉ cần tìm một string lặp đôi dài nhất, thì thông tin mà bộ bốn này cung cấp là đủ. Theo [Định lý thợ](../basic/complexity.md#định-lý-master), độ phức tạp thời gian của thuật toán Main–Lorentz là $O(n \log n)$.

Lưu ý rằng, nếu muốn dùng các bộ bốn này để tìm ra vị trí bắt đầu và vị trí kết thúc của tất cả các string lặp đôi, thì độ phức tạp thời gian trong trường hợp xấu nhất sẽ lên tới $O(n^2)$. Chúng tôi đã cài đặt điều này trong chương trình dưới đây, lưu vị trí bắt đầu và vị trí kết thúc của tất cả các string lặp đôi vào `repetitions`.

```cpp
vector<int> z_function(string const& s) {
  int n = s.size();
  vector<int> z(n);
  for (int i = 1, l = 0, r = 0; i < n; i++) {
    if (i <= r) z[i] = min(r - i + 1, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
    if (i + z[i] - 1 > r) {
      l = i;
      r = i + z[i] - 1;
    }
  }
  return z;
}

int get_z(vector<int> const& z, int i) {
  if (0 <= i && i < (int)z.size())
    return z[i];
  else
    return 0;
}

vector<pair<int, int>> repetitions;

void convert_to_repetitions(int shift, bool left, int cntr, int l, int k1,
                            int k2) {
  for (int l1 = max(1, l - k2); l1 <= min(l, k1); l1++) {
    if (left && l1 == l) break;
    int l2 = l - l1;
    int pos = shift + (left ? cntr - l1 : cntr - l - l1 + 1);
    repetitions.emplace_back(pos, pos + 2 * l - 1);
  }
}

void find_repetitions(string s, int shift = 0) {
  int n = s.size();
  if (n == 1) return;

  int nu = n / 2;
  int nv = n - nu;
  string u = s.substr(0, nu);
  string v = s.substr(nu);
  string ru(u.rbegin(), u.rend());
  string rv(v.rbegin(), v.rend());

  find_repetitions(u, shift);
  find_repetitions(v, shift + nu);

  vector<int> z1 = z_function(ru);
  vector<int> z2 = z_function(v + '#' + u);
  vector<int> z3 = z_function(ru + '#' + rv);
  vector<int> z4 = z_function(v);

  for (int cntr = 0; cntr < n; cntr++) {
    int l, k1, k2;
    if (cntr < nu) {
      l = nu - cntr;
      k1 = get_z(z1, nu - cntr);
      k2 = get_z(z2, nv + 1 + cntr);
    } else {
      l = cntr - nu + 1;
      k1 = get_z(z3, nu + 1 + nv - 1 - (cntr - nu));
      k2 = get_z(z4, (cntr - nu) + 1);
    }
    if (k1 + k2 >= l) convert_to_repetitions(shift, cntr < nu, cntr, l, k1, k2);
  }
}
```

**Trang này chủ yếu được dịch từ bài viết [Поиск всех тандемных повторов в строке. Алгоритм Мейна-Лоренца](http://e-maxx.ru/algo/string_tandems) và bản dịch tiếng Anh của nó [Finding repetitions](https://cp-algorithms.com/string/main_lorentz.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**
