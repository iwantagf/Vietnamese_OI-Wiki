author: sshwy

Định nghĩa một dãy ngoặc đúng (balanced bracket sequence) là string chỉ gồm $($ và $)$ thỏa mãn:

-   String rỗng $\varepsilon$ là một dãy ngoặc đúng.
-   Nếu $s$ là dãy ngoặc đúng thì $(s)$ cũng là dãy ngoặc đúng.
-   Nếu $s,t$ đều là dãy ngoặc đúng thì $st$ cũng là dãy ngoặc đúng.

Ví dụ $(())()$ là dãy ngoặc đúng, còn $)()$ thì không.

Đôi khi có nhiều loại ngoặc khác nhau, như $[()]\{\}$. Các dãy ngoặc biến thể như vậy có định nghĩa tương tự dãy ngoặc đơn thuần.

Bài viết này sẽ giới thiệu các bài toán kinh điển liên quan đến dãy ngoặc.

Ghi chú: Trong tiếng Anh thường gọi ngoặc mở là opening bracket và ngoặc đóng là closing bracket.

## Kiểm tra tính hợp lệ

Phương pháp kinh điển để kiểm tra $s$ có phải dãy ngoặc đúng hay không là tư tưởng tham lam. Thuật toán này cũng áp dụng cho dãy ngoặc biến thể.

Ta duy trì một ngăn xếp (stack), xét lần lượt $i=1,2,\ldots,|s|$:

-   Nếu $s_i$ là ngoặc đóng, ngăn xếp khác rỗng và phần tử đỉnh ngăn xếp là ngoặc mở tương ứng với $s_i$, ta lấy phần tử đỉnh ngăn xếp ra (pop).
-   Nếu không thỏa mãn điều kiện trên, ta đẩy $s_i$ vào ngăn xếp (push).

Sau khi duyệt hết $s$, nếu ngăn xếp rỗng thì $s$ là dãy ngoặc đúng, ngược lại thì không. Độ phức tạp thời gian $O(n)$.

## Đếm số dãy ngoặc đúng

Xét bài toán tính số lượng $f_n$ các dãy ngoặc đúng $s$ có độ dài $2n$. Giả sử ta duyệt vị trí của dấu ngoặc khớp với $s_1$, gọi là $2i+2$. Dấu ngoặc này chia toàn bộ dãy thành hai dãy ngoặc đúng ngắn hơn. Do đó

$$
f_n=\sum_{i=0}^{n-1}f_if_{n-i-1}
$$

Đây cũng chính là công thức truy hồi của số Catalan. Nghĩa là $f_n=\frac{1}{n+1}\binom{2n}{n}$.

Tất nhiên, đối với việc đếm dãy ngoặc đúng biến thể, phương pháp cũng tương tự. Giả sử có $k$ loại ngoặc khác nhau, khi đó $f'_n=\frac{1}{n+1}\binom{2n}{n}k^n$.

## Dãy kế tiếp theo thứ tự từ điển

Cho một dãy ngoặc đúng $s$, ta cần tìm dãy ngoặc đúng tiếp theo của $s$ trong tất cả các dãy ngoặc đúng có độ dài $|s|$ được sắp xếp tăng dần theo thứ tự từ điển. Trong bài toán này, ta coi ngoặc mở có thứ tự từ điển nhỏ hơn ngoặc đóng và không xét dãy ngoặc biến thể.

Ta cần tìm chỉ số $i$ lớn nhất sao cho $s_i$ là ngoặc mở. Sau đó đổi nó thành ngoặc đóng, và tái cấu trúc phần $s[i+1,|s|]$. Ngoài ra, $i$ phải thỏa mãn: số lượng ngoặc mở trong $s[1,i-1]$ **lớn hơn** số lượng ngoặc đóng.

Giả sử sau khi đổi $s_i$ thành ngoặc đóng, trong $s[1,i]$ số ngoặc mở nhiều hơn số ngoặc đóng $k$ ký tự. Khi đó ta cho $k$ ký tự cuối cùng của $s$ thành ngoặc đóng, còn phần $s[i+1,|s|-k]$ điền theo dạng $((\dots(())\dots))$, vì cách điền như vậy có thứ tự từ điển nhỏ nhất.

Độ phức tạp thời gian của thuật toán này là $O(n)$.

??? note "Cài đặt tham khảo"
    ```cpp
    bool next_balanced_sequence(string& s) {
      int n = s.size();
      int depth = 0;
      for (int i = n - 1; i >= 0; i--) {
        if (s[i] == '(')
          depth--;
        else
          depth++;
    
        if (s[i] == '(' && depth > 0) {
          depth--;
          int open = (n - i - 1 - depth) / 2;
          int close = n - i - 1 - open;
          string next =
              s.substr(0, i) + ')' + string(open, '(') + string(close, ')');
          s.swap(next);
          return true;
        }
      }
      return false;
    }
    ```

## Tính thứ hạng theo thứ tự từ điển

Cho một dãy ngoặc đúng $s$, ta cần tìm thứ hạng của nó theo thứ tự từ điển.

Xét việc đếm số lượng dãy ngoặc $p$ có thứ tự từ điển nhỏ hơn $s$.

Giả sử $p_i<s_i$ và $\forall 1\le j<i,p_j=s_j$. Hiển nhiên $p_i$ là ngoặc mở còn $s_i$ là ngoặc đóng. Duyệt $i$ (thỏa mãn $s_i$ là ngoặc đóng), giả sử trong $p[1,i]$ số ngoặc mở nhiều hơn số ngoặc đóng $k$ ký tự, khi đó tương đương với việc ta cần đếm số dãy ngoặc độ dài $|s|-i$ có $k$ ngoặc đóng chưa ghép cặp và không có ngoặc mở chưa ghép cặp.

Gọi $f(i,j)$ là số lượng dãy ngoặc có độ dài $i$, tồn tại $j$ ngoặc đóng chưa ghép cặp và không tồn tại ngoặc mở chưa ghép cặp.

Bằng cách xét ký tự đầu tiên của dãy ngoặc là gì, ta thu được công thức chuyển trạng thái của $f$: $f(i,j) = f(i-1,j-1)+f(i-1,j+1)$. Khởi tạo $f(0,0)=1$. Thực chất $f$ là [OEIS - A053121](http://oeis.org/A053121).

Như vậy ta có thể tính thứ hạng theo thứ tự từ điển trong $O(|s|^2)$.

Cách xử lý với dãy ngoặc biến thể cũng tương tự, nhưng cần xét các ký tự nhỏ hơn mỗi $s_i$ rồi tính toán (trong thuật toán trên do không có ký tự nào nhỏ hơn ngoặc mở nên ta chỉ xét trường hợp $s_i$ là ngoặc đóng).

Ngoài ra, tận dụng mảng $f$, ta cũng có thể tìm được dãy ngoặc đúng có thứ hạng từ điển thứ $k$.

**Trang này chủ yếu được dịch từ bài viết <http://e-maxx.ru/algo/bracket_sequences> và bản dịch tiếng Anh [Balanced bracket sequences](https://cp-algorithms.com/combinatorics/bracket_sequences.html). Bản tiếng Nga phát hành theo giấy phép Public Domain + Leave a Link; bản tiếng Anh theo giấy phép CC-BY-SA 4.0.**
