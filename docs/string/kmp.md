author: Ir1d, LeoJacob, Xeonacid, greyqz, StudyingFather, Marcythm, minghu6, Backl1ght

## Định nghĩa tiền tố và hậu tố của string { #định-nghĩa-tiền-tố-và-hậu-tố-của-xâu }

Về định nghĩa tiền tố, tiền tố thực sự, hậu tố và hậu tố thực sự của string, xem chi tiết tại [Cơ bản về string](./basic.md).

## Hàm tiền tố

### Định nghĩa

Cho một string $s$ có độ dài $n$, **hàm tiền tố** của nó được định nghĩa là một mảng $\pi$ có độ dài $n$.
Trong đó $\pi[i]$ được định nghĩa như sau:

1.  Nếu substring $s[0\dots i]$ có một cặp tiền tố thực sự và hậu tố thực sự bằng nhau: $s[0\dots k-1]$ và $s[i - (k - 1) \dots i]$, thì $\pi[i]$ là độ dài của tiền tố thực sự (hoặc hậu tố thực sự, vì chúng bằng nhau) đó, tức là $\pi[i]=k$;
2.  Nếu có nhiều hơn một cặp bằng nhau, thì $\pi[i]$ là độ dài của cặp dài nhất trong số đó;
3.  Nếu không có cặp nào bằng nhau, thì $\pi[i]=0$.

Nói một cách đơn giản, $\pi[i]$ là độ dài lớn nhất của tiền tố thực sự đồng thời là hậu tố thực sự bằng nhau của substring $s[0\dots i]$.

Mô tả bằng ngôn ngữ toán học như sau:

$$
\pi[i] = \max_{k = 0 \dots i}\{k: s[0 \dots k - 1] = s[i - (k - 1) \dots i]\}
$$

Đặc biệt, quy ước $\pi[0]=0$.

### Quá trình

Ví dụ, với string `abcabcd`,

$\pi[0]=0$, vì `a` không có tiền tố thực sự và hậu tố thực sự, theo quy ước bằng 0

$\pi[1]=0$, vì `ab` không có tiền tố thực sự và hậu tố thực sự bằng nhau

$\pi[2]=0$, vì `abc` không có tiền tố thực sự và hậu tố thực sự bằng nhau

$\pi[3]=1$, vì `abca` chỉ có một cặp tiền tố thực sự và hậu tố thực sự bằng nhau: `a`, độ dài là 1

$\pi[4]=2$, vì `abcab` có tiền tố thực sự và hậu tố thực sự bằng nhau duy nhất là `ab`, độ dài là 2

$\pi[5]=3$, vì `abcabc` có tiền tố thực sự và hậu tố thực sự bằng nhau duy nhất là `abc`, độ dài là 3

$\pi[6]=0$, vì `abcabcd` không có tiền tố thực sự và hậu tố thực sự bằng nhau

Tương tự, có thể tính được hàm tiền tố của string `aabaaab` là $[0, 1, 0, 1, 2, 2, 3]$.

## Thuật toán naive tính hàm tiền tố { #thuật-toán-ngây-thơ-tính-hàm-tiền-tố }

### Quá trình

Một quy trình thuật toán tính hàm tiền tố trực tiếp theo định nghĩa:

-   Trong một vòng lặp, tính giá trị hàm tiền tố $\pi[i]$ theo thứ tự $i = 1\to n - 1$ (gán $\pi[0] = 0$).
-   Để tính giá trị hàm tiền tố hiện tại $\pi[i]$, ta cho biến $j$ thử từ độ dài tiền tố thực sự lớn nhất là $i$.
-   Nếu ở độ dài hiện tại, tiền tố thực sự và hậu tố thực sự bằng nhau, thì độ dài này chính là $\pi[i]$; ngược lại giảm $j$ đi 1 và tiếp tục khớp cho đến khi $j=0$.
-   Nếu $j = 0$ mà vẫn không có lần khớp nào, đặt $\pi[i] = 0$ và chuyển sang chỉ số tiếp theo $i + 1$.

???+ note "Cài đặt"
    Cài đặt cụ thể như sau:
    
    === "C++"
        ```cpp
        // Ghi chú:
        // string substr (size_t pos = 0, size_t len = npos) const;
        vector<int> prefix_function(string s) {
          int n = (int)s.length();
          vector<int> pi(n);
          for (int i = 1; i < n; i++)
            for (int j = i; j >= 0; j--)
              if (s.substr(0, j) == s.substr(i - j + 1, j)) {
                pi[i] = j;
                break;
              }
          return pi;
        }
        ```
    
    === "Python"
        ```python
        def prefix_function(s):
            n = len(s)
            pi = [0] * n
            for i in range(1, n):
                for j in range(i, -1, -1):
                    if s[0:j] == s[i - j + 1 : i + 1]:
                        pi[i] = j
                        break
            return pi
        ```
    
    === "Java"
        ```java
        static int[] prefix_function(String s) {
            int n = s.length();
            int[] pi = new int[n];
            for (int i = 1; i < n; i++) {
                for (int j = i; j >= 0; j--) {
                    if (s.substring(0, j).equals(s.substring(i - j + 1, i + 1))) {
                        pi[i] = j;
                        break;
                    }
                }
            }
            return pi;
        }
        ```

Dễ thấy độ phức tạp thời gian của thuật toán này là $O(n^3)$, vẫn còn rất nhiều không gian để cải thiện.

## Thuật toán hiệu quả tính hàm tiền tố

### Tối ưu hóa thứ nhất

Nhận xét quan trọng đầu tiên là **giá trị hàm tiền tố tại hai vị trí liền kề tăng lên tối đa $1$**.

Tham khảo hình minh họa dưới đây, ta chỉ cần xét như sau: khi lấy $\pi[i+1]$ lớn nhất có thể, bắt buộc ký tự mới thêm $s[i+1]$ cũng phải khớp với ký tự tương ứng, tức là $s[i+1]=s[\pi[i]]$, khi đó $\pi[i+1] = \pi[i]+1$.

$$
\underbrace{\overbrace{s_0 ~ s_1 ~ s_2}^{\pi[i] = 3} ~ s_3}_{\pi[i+1] = 4} ~ \dots ~ \underbrace{\overbrace{s_{i-2} ~ s_{i-1} ~ s_{i}}^{\pi[i] = 3} ~ s_{i+1}}_{\pi[i+1] = 4}
$$

Do đó, khi di chuyển sang vị trí tiếp theo, giá trị của hàm tiền tố hoặc tăng thêm 1, hoặc giữ nguyên, hoặc giảm đi.

???+ note "Cài đặt"
    Thuật toán sau khi cải tiến lúc này là:
    
    === "C++"
        ```cpp
        vector<int> prefix_function(string s) {
          int n = (int)s.length();
          vector<int> pi(n);
          for (int i = 1; i < n; i++)
            for (int j = pi[i - 1] + 1; j >= 0; j--)  // improved: j=i => j=pi[i-1]+1
              if (s.substr(0, j) == s.substr(i - j + 1, j)) {
                pi[i] = j;
                break;
              }
          return pi;
        }
        ```
    
    === "Python"
        ```python
        def prefix_function(s):
            n = len(s)
            pi = [0] * n
            for i in range(1, n):
                for j in range(pi[i - 1] + 1, -1, -1):
                    if s[0:j] == s[i - j + 1 : i + 1]:
                        pi[i] = j
                        break
            return pi
        ```
    
    === "Java"
        ```java
        static int[] prefix_function(String s) {
            int n = s.length();
            int[] pi = new int[n];
            for (int i = 1; i < n; i++) {
                for (int j = pi[i - 1] + 1; j >= 0; j--) {
                    if (s.substring(0, j).equals(s.substring(i - j + 1, i + 1))) {
                        pi[i] = j;
                        break;
                    }
                }
            }
            return pi;
        }
        ```

Trong thuật toán bước đầu cải tiến này, khi tính mỗi $\pi[i]$, trường hợp tốt nhất là phép so sánh string đầu tiên đã khớp thành công, nghĩa là số lần so sánh string cơ bản là $n-1$ lần.

Và do có giới hạn `j = pi[i-1]+1` (`pi[0]=0`) đối với số lần so sánh string tối đa, có thể thấy mỗi lần chỉ ở trường hợp tốt nhất mới tích lũy thêm $1$ vào cận trên của số lần so sánh string, còn mỗi lần so sánh string vượt quá một lần sẽ tiêu tốn không gian tăng trưởng của các lần sau đó.

Từ đó ta có thể suy ra trường hợp có số lần so sánh string nhiều nhất: tiêu tốn ít nhất $1$ lần so sánh string và tích lũy tối đa $n-2$ lần so sánh, khi đó số lần so sánh string là $n-1 + n-2 = 2n-3$.

Có thể thấy qua lần tối ưu này, việc tính hàm tiền tố chỉ cần so sánh string $O(n)$ lần, tổng độ phức tạp giảm xuống còn $O(n^2)$.

### Tối ưu hóa thứ hai

Ở tối ưu hóa thứ nhất, ta đã thảo luận trường hợp tốt nhất khi tính $\pi[i+1]$: $s[i+1]=s[\pi[i]]$, khi đó $\pi[i+1] = \pi[i]+1$. Bây giờ hãy đi xa hơn một bước theo hướng tư duy này: thảo luận cách nhảy khi $s[i+1] \neq s[\pi[i]]$.

![](images/prefix_str_1.svg)

Như hình trên, khi không khớp, ta muốn tìm đối với substring $s[0\dots i]$ một độ dài lớn thứ hai $j$ chỉ sau $\pi[i]$, sao cho tính chất tiền tố tại vị trí $i$ vẫn được bảo toàn, tức là $s[0 \dots j - 1] = s[i - j + 1 \dots i]$:

$$
\overbrace{\underbrace{s_0 ~ s_1}_j ~ s_2 ~ s_3}^{\pi[i]} ~ \dots ~ \overbrace{s_{i-3} ~ s_{i-2} ~ \underbrace{s_{i-1} ~ s_{i}}_j}^{\pi[i]} ~ s_{i+1}
$$

Nếu ta tìm được độ dài $j$ như vậy, thì chỉ cần so sánh lại $s[i + 1]$ và $s[j]$. Nếu chúng bằng nhau, thì có $\pi[i + 1] = j + 1$. Ngược lại, ta cần tìm độ dài lớn thứ hai $j^{(2)}$ chỉ sau $j$ của substring $s[0\dots i]$ sao cho tính chất tiền tố được bảo toàn, lặp lại như vậy cho đến khi $j = 0$. Nếu $s[i + 1] \neq s[0]$, thì $\pi[i + 1] = 0$. Hình minh họa cho lần so sánh thứ hai như sau

![](images/prefix_str_2.svg)

Quan sát hình trên có thể thấy, vì $s[0\dots \pi[i]-1] = s[i-\pi[i]+1\dots i]$, nên đối với độ dài lớn thứ hai $j$ của $s[0\dots i]$, có tính chất sau:

$$
s[0 \dots j - 1] = s[i - j + 1 \dots i]= s[\pi[i]-j\dots \pi[i]-1]
$$

Hình minh họa cho công thức này như sau:

![](images/prefix_str_3.svg)

Tức là $j$ tương đương với giá trị hàm tiền tố của substring $s[\pi[i]-1]$, ứng với nửa dưới của hình trên, tức là $j=\pi[\pi[i]-1]$. Tương tự, độ dài lớn thứ hai chỉ sau $j$ tương đương với giá trị hàm tiền tố của $s[j-1]$, $j^{(2)}=\pi[j-1]$.

Rõ ràng ta có thể thu được một công thức chuyển trạng thái cho $j$: $j^{(n)}=\pi[j^{(n-1)}-1], \ \ (j^{(n-1)}>0)$

### Thuật toán cuối cùng

Cuối cùng có thể xây dựng một thuật toán không cần so sánh string và chỉ mất $O(n)$ thao tác.

Hơn nữa việc cài đặt thuật toán này ngắn gọn và trực quan đến bất ngờ:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        vector<int> prefix_function(string s) {
          int n = (int)s.length();
          vector<int> pi(n);
          for (int i = 1; i < n; i++) {
            int j = pi[i - 1];
            while (j > 0 && s[i] != s[j]) j = pi[j - 1];
            if (s[i] == s[j]) j++;
            pi[i] = j;
          }
          return pi;
        }
        ```
    
    === "Python"
        ```python
        def prefix_function(s):
            n = len(s)
            pi = [0] * n
            for i in range(1, n):
                j = pi[i - 1]
                while j > 0 and s[i] != s[j]:
                    j = pi[j - 1]
                if s[i] == s[j]:
                    j += 1
                pi[i] = j
            return pi
        ```
    
    === "Java"
        ```java
        static int[] prefix_function(String s) {
            int n = s.length();
            int[] pi = new int[n];
            for (int i = 1; i < n; i++) {
                int j = pi[i - 1];
                while (j > 0 && s.charAt(i) != s.charAt(j)) {
                    j = pi[j - 1];
                }
                if (s.charAt(i) == s.charAt(j)) {
                    j++;
                }
                pi[i] = j;
            }
            return pi;
        }
        ```

Đây là một thuật toán **trực tuyến (online)**, tức là xử lý dữ liệu ngay khi nó đến — ví dụ, bạn có thể đọc từng ký tự của string và xử lý ngay lập tức để tính giá trị hàm tiền tố của mỗi ký tự. Thuật toán này vẫn cần lưu trữ bản thân string cũng như các giá trị hàm tiền tố đã tính trước đó, nhưng nếu ta đã biết trước giá trị lớn nhất có thể của hàm tiền tố của string đó là $M$, thì ta chỉ cần lưu trữ $M + 1$ ký tự đầu tiên của string và các giá trị hàm tiền tố tương ứng.

## Ứng dụng

### Tìm substring trong string: Thuật toán Knuth–Morris–Pratt { #tìm-xâu-con-trong-xâu-thuật-toán-knuthmorrispratt }

Thuật toán này được Knuth, Pratt và Morris đồng công bố vào năm 1977[^kmp]. Bài toán này là một ứng dụng điển hình của hàm tiền tố.

#### Quá trình

Cho một văn bản $t$ và một string $s$, ta cố gắng tìm và chỉ ra tất cả các lần xuất hiện (occurrence) của $s$ trong $t$.

Để đơn giản, ta dùng $n$ để ký hiệu độ dài của string $s$, và $m$ để ký hiệu độ dài của văn bản $t$.

Ta xây dựng một string $s + \# + t$, trong đó $\#$ là một ký tự phân tách không xuất hiện trong $s$ lẫn trong $t$. Tiếp theo tính hàm tiền tố của string này. Bây giờ xét ý nghĩa của các giá trị hàm tiền tố còn lại sau khi bỏ đi $n + 1$ giá trị đầu tiên (tức là các giá trị thuộc về string $s$ và ký tự phân tách). Theo định nghĩa, $\pi[i]$ là độ dài của substring thực sự dài nhất có đầu mút phải tại $i$ đồng thời là một tiền tố; cụ thể trong trường hợp của chúng ta, giá trị của nó là độ dài của substring dài nhất giống với một tiền tố của $s$ và có đầu mút phải nằm tại $i$. Do sự tồn tại của ký tự phân tách, độ dài này không thể vượt quá $n$. Và nếu đẳng thức $\pi[i] = n$ thỏa mãn, điều đó có nghĩa là $s$ xuất hiện trọn vẹn tại vị trí đó (tức đầu mút phải của nó nằm tại vị trí $i$). Lưu ý rằng chỉ số của vị trí này là xét trên string $s + \# + t$.

Do đó, nếu tại một vị trí $i$ nào đó có $\pi[i] = n$, thì string $s$ xuất hiện trong string $t$ tại vị trí $i - (n - 1) - (n + 1) = i - 2n$. Hình dưới đây minh họa các chỉ số.

![](./images/strstr_kmp_indices.svg)

Như đã đề cập trong phần tính hàm tiền tố, nếu ta biết giá trị của hàm tiền tố không bao giờ vượt quá một giá trị cụ thể, thì ta không cần lưu trữ toàn bộ string và toàn bộ hàm tiền tố, mà chỉ cần phần đầu của cả hai. Trong trường hợp của chúng ta, điều này có nghĩa là chỉ cần lưu trữ string $s + \#$ và các giá trị hàm tiền tố tương ứng. Ta có thể đọc từng ký tự của string $t$ và tính giá trị hàm tiền tố tại vị trí hiện tại.

Do đó thuật toán Knuth–Morris–Pratt (viết tắt là thuật toán KMP) giải quyết bài toán này với thời gian $O(n + m)$ và bộ nhớ $O(n)$.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        vector<int> find_occurrences(string text, string pattern) {
          string cur = pattern + '#' + text;
          int sz1 = text.size(), sz2 = pattern.size();
          vector<int> v;
          vector<int> lps = prefix_function(cur);
          for (int i = 2 * sz2; i <= sz1 + sz2; i++) {
            if (lps[i] == sz2) v.push_back(i - 2 * sz2);
          }
          return v;
        }
        ```
    
    === "Python"
        ```python
        def find_occurrences(t, s):
            cur = s + "#" + t
            sz1, sz2 = len(t), len(s)
            ret = []
            lps = prefix_function(cur)
            for i in range(2 * sz2, sz1 + sz2 + 1):
                if lps[i] == sz2:
                    ret.append(i - 2 * sz2)
            return ret
        ```
    
    === "Java"
        ```java
        static List<Integer> find_occurrences(String text, String pattern) {
            String cur = pattern + '#' + text;
            int sz1 = text.length(), sz2 = pattern.length();
            List<Integer> v = new ArrayList<>();
            int[] lps = prefix_function(cur);
            for (int i = 2 * sz2; i <= sz1 + sz2; i++) {
                if (lps[i] == sz2) {
                    v.add(i - 2 * sz2);
                }
            }
            return v;
        }
        ```

### Chu kỳ của string { #chu-kỳ-của-xâu }

Đối với string $s$ và $0 < p \le |s|$, nếu $s[i] = s[i+p]$ đúng với mọi $i \in [0, |s| - p - 1]$, thì $p$ được gọi là chu kỳ của $s$.

Đối với string $s$ và $0 \le r < |s|$, nếu tiền tố độ dài $r$ và hậu tố độ dài $r$ của $s$ bằng nhau, thì tiền tố độ dài $r$ của $s$ được gọi là border của $s$.

Từ việc $s$ có border độ dài $r$ có thể suy ra $|s|-r$ là một chu kỳ của $s$.

Theo định nghĩa hàm tiền tố, có thể thu được tất cả các độ dài border của $s$, tức là $\pi[n-1],\pi[\pi[n-1]-1], \ldots$.[^ref1]

Vì vậy dựa vào hàm tiền tố có thể tính được tất cả các chu kỳ của $s$ trong thời gian $O(n)$. Trong đó, vì $\pi[n-1]$ là độ dài border lớn nhất của $s$, nên $n - \pi[n-1]$ là chu kỳ nhỏ nhất của $s$.

### Đếm số lần xuất hiện của mỗi tiền tố

Trong phần này ta sẽ đồng thời thảo luận hai bài toán. Cho một string $s$ có độ dài $n$, ở biến thể thứ nhất của bài toán ta muốn đếm số lần xuất hiện của mỗi tiền tố $s[0 \dots i]$ trong chính string đó, còn ở biến thể thứ hai của bài toán ta muốn đếm số lần xuất hiện của mỗi tiền tố $s[0 \dots i]$ trong một string $t$ khác cho trước.

Trước tiên hãy giải quyết bài toán thứ nhất. Xét giá trị hàm tiền tố $\pi[i]$ tại vị trí $i$. Theo định nghĩa, điều này có nghĩa là một tiền tố có độ dài $\pi[i]$ của string $s$ xuất hiện tại vị trí $i$ với đầu mút phải là $i$, đồng thời không tồn tại tiền tố nào dài hơn thỏa mãn định nghĩa trên. Đồng thời, các tiền tố ngắn hơn cũng có thể có đầu mút phải tại vị trí này. Dễ thấy ta gặp lại bài toán đã được trả lời khi tính hàm tiền tố: cho một tiền tố độ dài $j$, đồng thời nó cũng là một hậu tố có đầu mút phải tại $i$, độ dài tiền tố nhỏ hơn kế tiếp $k < j$ là bao nhiêu? Tiền tố có độ dài này cũng phải là một hậu tố có đầu mút phải tại $i$. Do đó tại vị trí $i$ làm đầu mút phải, có tiền tố độ dài $\pi[i]$, có tiền tố độ dài $\pi[\pi[i] - 1]$, có tiền tố độ dài $\pi[\pi[\pi[i] - 1] - 1]$, v.v., cho đến khi độ dài bằng $0$. Vì vậy ta có thể tính đáp án theo cách sau.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        vector<int> ans(n + 1);
        for (int i = 0; i < n; i++) ans[pi[i]]++;
        for (int i = n - 1; i > 0; i--) ans[pi[i - 1]] += ans[i];
        for (int i = 0; i <= n; i++) ans[i]++;
        ```
    
    === "Python"
        ```python
        ans = [0] * (n + 1)
        for i in range(0, n):
            ans[pi[i]] += 1
        for i in range(n - 1, 0, -1):
            ans[pi[i - 1]] += ans[i]
        for i in range(0, n + 1):
            ans[i] += 1
        ```

#### Giải thích

Trong đoạn mã trên, trước tiên ta đếm xem mỗi giá trị hàm tiền tố xuất hiện bao nhiêu lần trong mảng $\pi$, sau đó mới tính đáp án cuối cùng: nếu ta biết tiền tố độ dài $i$ xuất hiện đúng $\text{ans}[i]$ lần, thì phải cộng dồn giá trị đó vào số lần xuất hiện của substring dài nhất vừa là hậu tố vừa là tiền tố của nó. Cuối cùng, để tính cả các tiền tố ban đầu, ta cộng thêm $1$ vào mỗi kết quả.

Bây giờ xét bài toán thứ hai. Ta áp dụng kỹ thuật từ Knuth–Morris–Pratt: xây dựng một string $s + \# + t$ và tính hàm tiền tố của nó. Điểm khác biệt duy nhất so với bài toán thứ nhất là ta chỉ quan tâm đến các giá trị hàm tiền tố liên quan đến string $t$, tức là $\pi[i]$ với $i \ge n + 1$. Có được các giá trị này rồi, ta có thể áp dụng tương tự thuật toán ở bài toán thứ nhất để giải quyết bài toán này.

### Số lượng substring phân biệt trong một string { #số-lượng-xâu-con-phân-biệt-trong-một-xâu }

Cho một string $s$ có độ dài $n$, ta muốn tính số lượng substring phân biệt của nó.

Ta sẽ giải bài toán này một cách lặp (từng bước). Nói cách khác, khi đã biết số lượng substring phân biệt hiện tại, ta muốn tìm cách tính lại số lượng đó sau khi thêm một ký tự vào cuối $s$.

Gọi $k$ là số lượng substring phân biệt hiện tại của $s$. Ta thêm một ký tự mới $c$ vào $s$. Rõ ràng sẽ có một số substring mới kết thúc bằng ký tự $c$. Ta muốn đếm những substring kết thúc bằng ký tự này mà trước đó ta chưa từng gặp.

Xây dựng string $t = s + c$ rồi đảo ngược nó để thu được string $t^{\sim}$. Bây giờ nhiệm vụ của ta trở thành đếm xem có bao nhiêu tiền tố của $t^{\sim}$ không xuất hiện ở bất kỳ nơi nào khác trong $t^{\sim}$. Nếu ta tính được giá trị lớn nhất của hàm tiền tố của $t^{\sim}$ là $\pi_{\max}$, thì tiền tố dài nhất từng xuất hiện trong $s$ có độ dài là $\pi_{\max}$. Đương nhiên, tất cả các tiền tố ngắn hơn cũng đều đã xuất hiện.

Do đó, khi thêm một ký tự mới, số lượng substring mới xuất hiện là $|s| + 1 - \pi_{\max}$.

Vì vậy với mỗi ký tự được thêm vào, ta có thể tính số substring mới trong thời gian $O(n)$, nên độ phức tạp cuối cùng là $O(n^2)$.

Đáng chú ý là ta cũng có thể tính lại số lượng substring phân biệt khi thêm một ký tự vào đầu, hoặc khi xóa một ký tự từ cuối hoặc từ đầu.

### Nén string { #nén-xâu }

Cho một string $s$ có độ dài $n$, ta muốn tìm biểu diễn "nén" ngắn nhất của nó, tức là ta muốn tìm một string $t$ ngắn nhất sao cho $s$ có thể được tạo thành bằng cách ghép một hoặc nhiều bản sao của $t$.

Rõ ràng, ta chỉ cần tìm độ dài của $t$ là đủ. Khi biết độ dài này, đáp án của bài toán chính là tiền tố của $s$ có độ dài bằng giá trị đó.

Hãy tính hàm tiền tố của $s$. Bằng cách sử dụng giá trị cuối cùng của hàm này là $\pi[n - 1]$, ta định nghĩa giá trị $k = n - \pi[n - 1]$. Ta sẽ chứng minh rằng nếu $k$ chia hết $n$, thì $k$ chính là đáp án; ngược lại không tồn tại cách nén hợp lệ nào, nên đáp án là $n$.

Giả sử $n$ chia hết cho $k$. Khi đó string có thể được chia thành một số khối có độ dài $k$. Theo định nghĩa hàm tiền tố, tiền tố có độ dài $n - k$ của string bằng với hậu tố của nó. Nhưng điều này có nghĩa là khối cuối cùng bằng khối kế cuối, và khối kế cuối bằng khối thứ ba tính từ cuối, v.v. Kết quả là tất cả các khối đều bằng nhau, do đó ta có thể nén string $s$ xuống độ dài $k$.

???+ note "Chứng minh"
    Tất nhiên, ta vẫn cần chứng minh giá trị này là nghiệm tối ưu. Thực tế, nếu có một biểu diễn nén nhỏ hơn $k$, thì giá trị cuối cùng của hàm tiền tố $\pi[n - 1]$ ắt phải lớn hơn $n - k$. Do đó $k$ chính là đáp án.
    
    Bây giờ giả sử $n$ không chia hết cho $k$, ta sẽ chứng minh bằng phản chứng rằng điều này có nghĩa đáp án là $n$[^1]. Giả sử biểu diễn nén nhỏ nhất $r$ của nó có độ dài $p$ ($p$ chia hết $n$), string $s$ được chia thành $n / p \ge 2$ khối. Khi đó giá trị cuối cùng của hàm tiền tố $\pi[n - 1]$ ắt phải lớn hơn $n - p$ (nếu bằng thì $n$ chia hết cho $k$), tức là hậu tố mà nó biểu diễn sẽ phủ một phần lên khối đầu tiên. Bây giờ xét khối thứ hai của string. Khối này có hai cách diễn giải: cách thứ nhất là $r_0 r_1 \dots r_{p - 1}$, cách thứ hai là $r_{p - k} r_{p - k + 1} \dots r_{p - 1} r_0 r_1 \dots r_{p - k - 1}$. Vì hai cách diễn giải ứng với cùng một string, nên ta thu được một hệ gồm $p$ phương trình, hệ phương trình này có thể viết gọn là $r_{(i + k) \bmod p} = r_{i \bmod p}$, trong đó $\cdot \bmod p$ biểu thị số dư không âm nhỏ nhất theo modulo $p$.
    
    $$
    \begin{gathered}
    \overbrace{r_0 ~ r_1 ~ r_2 ~ r_3 ~ r_4 ~ r_5}^p ~ \overbrace{r_0 ~ r_1 ~ r_2 ~ r_3 ~ r_4 r_5}^p \\
    r_0 ~ r_1 ~ r_2 ~ r_3 ~ \underbrace{\overbrace{r_0 ~ r_1 ~ r_2 ~ r_3 ~ r_4 ~ r_5}^p ~ r_0 ~ r_1}_{\pi[11] = 8}
    \end{gathered}
    $$
    
    Theo thuật toán Euclid mở rộng, có thể tìm được một cặp $x$ và $y$ sao cho $xk + yp = \gcd(k, p)$. Bằng cách cộng thêm thích hợp với đẳng thức $pk - kp = 0$, có thể thu được một cặp $x' > 0$ và $y' < 0$ sao cho $x'k + y'p = \gcd(k, p)$. Điều này có nghĩa là áp dụng liên tiếp các phương trình trong hệ phương trình trên, ta có thể thu được hệ phương trình mới $r_{(i + \gcd(k, p)) \bmod p} = r_{i \bmod p}$.
    
    Vì $\gcd(k, p)$ chia hết $p$, điều này có nghĩa $\gcd(k, p)$ là một chu kỳ của $r$. Lại vì $\pi[n - 1] > n - p$, nên có $n - \pi[n - 1] = k < p$, suy ra $\gcd(k, p)$ là một chu kỳ của $r$ nhỏ hơn $p$. Do đó string $s$ có một biểu diễn nén có độ dài $\gcd(k, p) < p$, mâu thuẫn với tính nhỏ nhất của $p$.
    
    Tóm lại, không tồn tại biểu diễn nén nào có độ dài nhỏ hơn $k$, vì vậy đáp án là $k$.

[^1]: Trong bản tiếng Nga và bản tiếng Anh, phần chứng minh này đều có nghi vấn sai sót. Phần chứng minh trong bài viết này do tác giả tự bổ sung.

### Xây dựng một automaton dựa trên hàm tiền tố { #xây-dựng-một-automat-dựa-trên-hàm-tiền-tố }

Hãy quay trở lại string mới được nối từ hai string qua một ký tự phân tách. Đối với string $s$ và $t$, ta tính hàm tiền tố của $s + \# + t$. Rõ ràng, vì $\#$ là một ký tự phân tách, giá trị hàm tiền tố không bao giờ vượt quá $|s|$. Do đó ta chỉ cần lưu trữ string $s + \#$ và các giá trị hàm tiền tố tương ứng của nó, sau đó có thể tính động giá trị hàm tiền tố của tất cả các ký tự tiếp theo:

$$
\underbrace{s_0 ~ s_1 ~ \dots ~ s_{n-1} ~ \#}_{\text{need to store}} ~ \underbrace{t_0 ~ t_1 ~ \dots ~ t_{m-1}}_{\text{do not need to store}}
$$

Thực tế trong trường hợp này, chỉ cần biết ký tự tiếp theo $c$ của $t$ cùng với giá trị hàm tiền tố tại vị trí trước đó là đủ để tính giá trị hàm tiền tố tại vị trí tiếp theo, mà không cần dùng đến bất kỳ ký tự nào khác của $t$ và các giá trị hàm tiền tố tương ứng.

Nói cách khác, ta có thể xây dựng một **automaton** (một máy trạng thái hữu hạn): trạng thái của nó là giá trị hàm tiền tố hiện tại, còn sự chuyển tiếp từ trạng thái này sang trạng thái khác được xác định bởi ký tự tiếp theo.

Vì vậy, ngay cả khi không có string $t$, ta vẫn có thể áp dụng thuật toán xây dựng bảng chuyển trạng thái để xây dựng một bảng chuyển $( \text { old } \pi , c ) \rightarrow \text { new } _ { - } \pi$:

???+ note "Cài đặt"
    ```cpp
    void compute_automaton(string s, vector<vector<int>>& aut) {
      s += '#';
      int n = s.size();
      vector<int> pi = prefix_function(s);
      aut.assign(n, vector<int>(26));
      for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) {
          int j = i;
          while (j > 0 && 'a' + c != s[j]) j = pi[j - 1];
          if ('a' + c == s[j]) j++;
          aut[i][c] = j;
        }
      }
    }
    ```

Tuy nhiên ở dạng này, đối với bảng chữ cái thường, độ phức tạp thời gian của thuật toán là $O(|\Sigma|n^2)$. Ta có thể tận dụng quy hoạch động để tái sử dụng kết quả chuyển trạng thái đã tính trong bảng. Chỉ cần ta chuyển từ giá trị $j$ sang $\pi[j - 1]$, điều đó có nghĩa là phép chuyển $(j, c)$ đi đến cùng trạng thái với phép chuyển $(\pi[j - 1], c)$, mà đáp án này đã được tính chính xác trước đó.

???+ note "Cài đặt"
    ```cpp
    void compute_automaton(string s, vector<vector<int>>& aut) {
      s += '#';
      int n = s.size();
      vector<int> pi = prefix_function(s);
      aut.assign(n, vector<int>(26));
      for (int i = 0; i < n; i++) {
        for (int c = 0; c < 26; c++) {
          if (i > 0 && 'a' + c != s[i])
            aut[i][c] = aut[pi[i - 1]][c];
          else
            aut[i][c] = i + ('a' + c == s[i]);
        }
      }
    }
    ```

Cuối cùng ta có thể xây dựng automaton này trong độ phức tạp thời gian $O(|\Sigma|n)$.

Automaton này hữu ích khi nào? Trước hết, hãy nhớ rằng phần lớn thời gian ta sử dụng hàm tiền tố của string $s + \# + t$ cho một mục đích: tìm tất cả các lần xuất hiện của string $s$ trong string $t$.

Vì vậy lợi ích trực tiếp nhất của việc sử dụng automaton này là **tăng tốc tính toán hàm tiền tố của string $s + \# + t$**.

Bằng cách xây dựng automaton của $s + \#$, ta không còn cần lưu trữ string $s$ cũng như các giá trị hàm tiền tố tương ứng của nó nữa. Tất cả các phép chuyển đều đã được tính sẵn trong bảng.

Nhưng ngoài ra, còn có một ứng dụng không trực tiếp bằng. Khi string $t$ là **một số string khổng lồ được xây dựng theo quy tắc**, ta có thể dùng automaton này để tăng tốc tính toán. String Gray, hoặc các string được tổ hợp đệ quy từ một số string đầu vào ngắn hơn đều là những ví dụ.

Để trọn vẹn, hãy cùng giải quyết một bài toán như sau: cho một số $k \le 10^5$, và một string $s$ có độ dài $\le 10^5$, ta cần tính số lần xuất hiện của $s$ trong string Gray thứ $k$. Nhắc lại rằng string Gray được định nghĩa theo cách sau:

$$
\begin{aligned}
g_1 &= \mathtt{a}\\
g_2 &= \mathtt{aba}\\
g_3 &= \mathtt{abacaba}\\
g_4 &= \mathtt{abacabadabacaba}
\end{aligned}
$$

Do độ dài lớn đến mức thiên văn của nó, trong trường hợp này ngay cả việc dựng string $t$ cũng là bất khả thi: string Gray thứ $k$ có $2^k - 1$ ký tự. Tuy nhiên, chỉ cần biết một vài giá trị hàm tiền tố ở đầu, ta cũng có thể tính hiệu quả giá trị hàm tiền tố ở cuối string đó.

Ngoài automaton ra, ta đồng thời cần tính giá trị $G[i][j]$: trạng thái của automaton sau khi xử lý $g_i$ bắt đầu từ trạng thái $j$, và giá trị $K[i][j]$: số lần xuất hiện của $s$ trong $g_i$ khi xử lý $g_i$ bắt đầu từ trạng thái $j$. Thực chất $K[i][j]$ là số lần hàm tiền tố nhận giá trị $|s|$ trong khi thực hiện thao tác. Dễ thấy đáp án của bài toán là $K[k][0]$.

Ta tính các giá trị này như thế nào? Trước hết theo định nghĩa, điều kiện ban đầu là $G[0][j] = j$ và $K[0][j] = 0$. Sau đó mọi giá trị đều có thể tính được thông qua các giá trị trước đó và sử dụng automaton. Để tính các giá trị tương ứng cho một $i$ nào đó, hãy nhớ rằng string $g_i$ được ghép từ $g_{i - 1}$, ký tự thứ $i$ trong bảng chữ cái, và $g_{i - 1}$. Do đó automaton sẽ đi qua các trạng thái sau:

$$
\begin{gathered}
\text{mid} = \text{aut}[G[i - 1][j]][i] \\
G[i][j] = G[i - 1][\text{mid}]
\end{gathered}
$$

Giá trị của $K[i][j]$ cũng rất dễ tính.

$$
K[i][j] = K[i - 1][j] + [\text{mid} == |s|] + K[i - 1][\text{mid}]
$$

Trong đó $[\cdot]$ có giá trị bằng $1$ khi biểu thức bên trong nhận giá trị đúng, ngược lại bằng $0$. Tóm lại, ta đã có thể giải quyết bài toán về string Gray, cũng như một lớp lớn các bài toán tương tự. Ví dụ, áp dụng cùng phương pháp có thể giải quyết bài toán sau: cho một string $s$ và một số mẫu $t_i$, trong đó mỗi mẫu được cho theo cách sau: mẫu đó gồm các ký tự thông thường, ở giữa có thể chèn đệ quy các string trước đó dưới dạng $t_{k}^{\text{cnt}}$, tức là tại vị trí đó ta phải chèn string $t_k$ lặp lại $\text{cnt}$ lần. Dưới đây là một ví dụ về các mẫu này:

$$
\begin{aligned}
t_1 &= \mathtt{abdeca} \\
t_2 &= \mathtt{abc} + t_1^{30} + \mathtt{abd} \\
t_3 &= t_2^{50} + t_1^{100} \\
t_4 &= t_2^{10} + t_3^{100}
\end{aligned}
$$

Việc thay thế đệ quy sẽ làm độ dài string tăng theo cấp số nhân, độ dài của chúng thậm chí có thể đạt tới cỡ $100^{100}$. Và ta phải tìm số lần xuất hiện của string $s$ trong mỗi string.

Bài toán này cũng có thể giải quyết bằng cách xây dựng automaton của hàm tiền tố. Giống như trước, ta tận dụng các kết quả đã tính trước đó để tính phép chuyển cho từng mẫu rồi thống kê đáp án tương ứng.

## Bài tập luyện tập

-   [UVa 455 "Periodic Strings"](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=396)
-   [UVa 11022 "String Factoring"](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1963)
-   [UVa 11452 "Dancing the Cheeky-Cheeky"](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=2447)
-   [UVa 12604 - Caesar Cipher](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=4282)
-   [UVa 12467 - Secret Word](https://uva.onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=3911)
-   [UVa 11019 - Matrix Matcher](http://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=1960)
-   [SPOJ - Pattern Find](http://www.spoj.com/problems/NAJPF/)
-   [Codeforces - Anthem of Berland](http://codeforces.com/contest/808/problem/G)
-   [Codeforces - MUH and Cube Walls](http://codeforces.com/problemset/problem/471/D)

## Tài liệu tham khảo và chú thích

**Trang này chủ yếu được dịch từ bài viết [Префикс-функция. Алгоритм Кнута-Морриса-Пратта](http://e-maxx.ru/algo/prefix_function) và bản dịch tiếng Anh của nó [Prefix function. Knuth–Morris–Pratt algorithm](https://cp-algorithms.com/string/prefix-function.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**

[^ref1]: [Kim Sách - Tuyển giảng thuật toán xâu (金策 - 字符串算法选讲)](https://github.com/hzwer/shareOI/blob/master/%E5%AD%97%E7%AC%A6%E4%B8%B2/%E5%AD%97%E7%AC%A6%E4%B8%B2%E7%AE%97%E6%B3%95%E9%80%89%E8%AE%B2_%E9%87%91%E7%AD%96.pdf)

[^kmp]: Knuth, Donald E., James H. Morris, Jr, and Vaughan R. Pratt. "Fast pattern matching in strings." SIAM journal on computing 6.2 (1977): 323-350.[doi: 10.1137/0206024](https://epubs.siam.org/doi/abs/10.1137/0206024)
