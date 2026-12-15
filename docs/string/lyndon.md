author: sshwy, StudyingFather, orzAtalod

## Định nghĩa

Trước tiên chúng ta giới thiệu khái niệm phân tách Lyndon.

String Lyndon: Đối với string khác rỗng $s$, nếu thứ tự từ điển của $s$ nhỏ hơn nghiêm ngặt so với thứ tự từ điển của mọi hậu tố thực sự khác rỗng của $s$, ta gọi $s$ là string đơn giản, hay **string Lyndon**. Một vài ví dụ: `a`, `b`, `ab`, `aab`, `abb`, `ababb`, `abcd` đều là các string Lyndon. $s$ là string Lyndon khi và chỉ khi thứ tự từ điển của $s$ nhỏ hơn nghiêm ngặt so với mọi string dịch vòng không tầm thường của nó (không tầm thường: khác rỗng và khác chính nó).

Phân tách Lyndon: Phân tách Lyndon của string $s$ được ký hiệu là $s=w_1w_2\cdots w_k$, trong đó mọi $w_i$ đều là string đơn giản, và thứ tự từ điển của chúng được sắp xếp giảm dần không nghiêm ngặt, tức là $w_1\ge w_2\ge\cdots\ge w_k$. Có thể chứng minh rằng phân tách như vậy luôn tồn tại và là duy nhất.

## Thuật toán Duval

### Giải thích

Thuật toán Duval có thể tìm phân tách Lyndon của một string trong thời gian $O(n)$.

Trước tiên chúng ta giới thiệu thêm một khái niệm: nếu một string $t$ có thể phân tách dưới dạng $t=ww\cdots\overline{w}$, trong đó $w$ là một string Lyndon, còn $\overline{w}$ là một tiền tố của $w$ ($\overline{w}$ có thể là string rỗng), thì ta gọi $t$ là string tiền đơn giản (pre-simple), hay string gần Lyndon. Một string Lyndon cũng là một string gần Lyndon.

Thuật toán Duval sử dụng tư tưởng tham lam. Trong quá trình thực hiện thuật toán, ta chia string $s$ thành ba phần $s=s_1s_2s_3$, trong đó phân tách Lyndon của $s_1$ đã được ghi nhận; $s_2$ là một string gần Lyndon; $s_3$ là phần chưa được xử lý.

### Quá trình

Mô tả tổng quát, ở mỗi bước thuật toán thử thêm ký tự đầu tiên của $s_3$ vào cuối $s_2$. Nếu $s_2$ không còn là string gần Lyndon nữa, ta có thể cắt một phần tiền tố của $s_2$ (tức là các phần tử trong phân tách Lyndon) nối vào cuối $s_1$.

Dưới đây mô tả chi tiết quá trình thuật toán. Định nghĩa một con trỏ $i$ trỏ tới ký tự đầu tiên của $s_2$, khi đó $i$ duyệt từ $1$ đến $n$ (độ dài string). Trong vòng lặp, định nghĩa một con trỏ khác $j$ trỏ tới ký tự đầu tiên của $s_3$, và con trỏ $k$ trỏ tới ký tự đang xét trong $s_2$ (ý nghĩa là ký tự tương ứng của $j$ trong chu kỳ trước đó của $s_2$). Để thêm $s[j]$ vào cuối $s_2$, cần so sánh $s[j]$ với $s[k]$:

1.  Nếu $s[j]=s[k]$, thì việc thêm $s[j]$ vào cuối $s_2$ không làm ảnh hưởng đến tính tiền đơn giản của nó. Do đó ta chỉ cần tăng các con trỏ $j,k$ lên 1 (chuyển sang vị trí tiếp theo).
2.  Nếu $s[j]>s[k]$, thì $s_2s[j]$ trở thành một string Lyndon, do đó ta tăng con trỏ $j$ lên 1, và cho $k$ trỏ về ký tự đầu tiên của $s_2$, như vậy $s_2$ trở thành một string Lyndon mới có số lần lặp là 1.
3.  Nếu $s[j]<s[k]$, thì $s_2s[j]$ không còn là string gần Lyndon nữa, khi đó ta phải tách từ $s_2$ ra một substring Lyndon của nó, độ dài của substring Lyndon này sẽ là $j-k$, tức là một chu kỳ của nó. Sau đó biến $s_2$ thành phần còn lại sau khi tách và tiếp tục vòng lặp (lưu ý, trong trường hợp này ta không thay đổi con trỏ $j,k$), cho đến khi cắt hết các chu kỳ. Đối với phần còn lại, ta chỉ cần "lùi" tiến độ về đầu phần còn lại là được.

### Cài đặt

Đoạn mã dưới đây trả về phương án phân tách Lyndon của string $s$.

=== "C++"
    ```cpp
    // duval_algorithm
    vector<string> duval(string const& s) {
      int n = s.size(), i = 0;
      vector<string> factorization;
      while (i < n) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
          if (s[k] < s[j])
            k = i;
          else
            k++;
          j++;
        }
        while (i <= k) {
          factorization.push_back(s.substr(i, j - k));
          i += j - k;
        }
      }
      return factorization;
    }
    ```

=== "Python"
    ```python
    # duval_algorithm
    def duval(s):
        n, i = len(s), 0
        factorization = []
        while i < n:
            j, k = i + 1, i
            while j < n and s[k] <= s[j]:
                if s[k] < s[j]:
                    k = i
                else:
                    k += 1
                j += 1
            while i <= k:
                factorization.append(s[i : i + j - k])
                i += j - k
        return factorization
    ```

### Phân tích độ phức tạp

Tiếp theo chúng ta chứng minh độ phức tạp của thuật toán này.

Số lần lặp của vòng lặp ngoài không vượt quá $n$, vì mỗi lần $i$ đều tăng lên. Vòng lặp trong thứ hai cũng có độ phức tạp $O(n)$, vì nó chỉ ghi nhận phương án phân tách Lyndon. Tiếp theo chúng ta phân tích vòng lặp trong thứ nhất. Dễ thấy rằng, mỗi lần string Lyndon tìm được ở vòng lặp ngoài luôn dài hơn phần string còn lại mà ta đã so sánh, do đó tổng độ dài của các phần string còn lại nhỏ hơn $n$, vì vậy ta thực hiện vòng lặp trong tối đa $O(n)$ lần. Thực tế tổng số lần lặp không vượt quá $4n-3$, độ phức tạp thời gian là $O(n)$.

## Biểu diễn từ điển nhỏ nhất (Finding the smallest cyclic shift)

Đối với string $s$ có độ dài $n$, có thể dùng thuật toán trên để tìm biểu diễn từ điển nhỏ nhất (string dịch vòng nhỏ nhất) của string đó.

Ta xây dựng phân tách Lyndon của string $ss$, sau đó tìm một string Lyndon $t$ trong phân tách này sao cho điểm bắt đầu của nó nhỏ hơn $n$ và điểm kết thúc lớn hơn hoặc bằng $n$. Có thể dễ dàng chứng minh bằng tính chất của phân tách Lyndon rằng, ký tự đầu tiên của substring $t$ chính là ký tự đầu tiên trong biểu diễn từ điển nhỏ nhất của $s$, tức là string gồm $n$ ký tự liên tiếp tính từ đầu của $t$ chính là biểu diễn từ điển nhỏ nhất của $s$.

Do đó trong quá trình phân tách, ta chỉ cần ghi nhận lại vị trí bắt đầu của mỗi string gần Lyndon là được.

=== "C++"
    ```cpp
    // smallest_cyclic_string
    string min_cyclic_string(string s) {
      s += s;
      int n = s.size();
      int i = 0, ans = 0;
      while (i < n / 2) {
        ans = i;
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
          if (s[k] < s[j])
            k = i;
          else
            k++;
          j++;
        }
        while (i <= k) i += j - k;
      }
      return s.substr(ans, n / 2);
    }
    ```

=== "Python"
    ```python
    # smallest_cyclic_string
    def min_cyclic_string(s):
        s += s
        n = len(s)
        i, ans = 0, 0
        while i < n // 2:
            ans = i
            j, k = i + 1, i
            while j < n and s[k] <= s[j]:
                if s[k] < s[j]:
                    k = i
                else:
                    k += 1
                j += 1
            while i <= k:
                i += j - k
        return s[ans : ans + n // 2]
    ```

## Bài tập

-   [UVa #719 - Glass Beads](https://uva.onlinejudge.org/index.php?option=onlinejudge&page=show_problem&problem=660)

    **Trang này chủ yếu được dịch từ bài viết [Декомпозиция Линдона. Алгоритм Дюваля. Нахождение наименьшего циклического сдвига](http://e-maxx.ru/algo/duval_algorithm) và bản dịch tiếng Anh của nó [Lyndon factorization](https://cp-algorithms.com/string/lyndon_factorization.html). Trong đó bản tiếng Nga có giấy phép Public Domain + Leave a Link; bản tiếng Anh có giấy phép CC-BY-SA 4.0.**
