author: Ir1d, ouuan, qinggniq, i-Yirannn, minghu6

## Định nghĩa

### Tập ký tự

Một **tập ký tự** $\Sigma$ là một tập hợp được thiết lập quan hệ [toàn thứ tự](../math/order-theory.md#tập-sắp-thứ-tự-bộ-phận), nói cách khác, hai phần tử bất kỳ khác nhau $\alpha$ và $\beta$ trong $\Sigma$ đều có thể so sánh lớn nhỏ, hoặc $\alpha<\beta$, hoặc $\beta<\alpha$. Các phần tử trong tập ký tự $\Sigma$ được gọi là ký tự.

### Xâu ký tự

Một **xâu ký tự** $S$ là một dãy gồm $n\ (n\ge 0)$ ký tự được sắp xếp theo thứ tự, $n$ được gọi là độ dài của $S$, ký hiệu là $|S|$. Đặc biệt, khi $n=0$, $S$ không chứa bất kỳ ký tự nào, được gọi là **xâu rỗng**, ký hiệu là $\varepsilon$.

Nếu chỉ số của xâu được tính bắt đầu từ $1$, ký tự thứ $i$ của $S$ được ký hiệu là $S[i]$;

Nếu chỉ số của xâu được tính bắt đầu từ $0$, ký tự thứ $i$ của $S$ được ký hiệu là $S[i-1]$.

### Xâu con

**Xâu con** $S[i..j]，i≤j$ của xâu $S$ biểu thị đoạn từ $i$ đến $j$ trong xâu $S$, tức là xâu được tạo thành bằng cách sắp xếp lần lượt $S[i],S[i+1],\ldots,S[j]$.

Đôi khi người ta cũng dùng $S[i..j]$ với $i>j$ để biểu thị xâu rỗng $\varepsilon$.

### Dãy con

**Dãy con** của xâu $S$ là dãy được tạo thành bằng cách trích xuất một số phần tử từ $S$ mà không làm thay đổi vị trí tương đối của chúng, tức là $S[p_1],S[p_2],\ldots,S[p_k]$, $1\le p_1< p_2<\cdots< p_k\le|S|$, $k\ge 0$.

### Hậu tố

**Hậu tố** là một xâu con đặc biệt bắt đầu từ một vị trí $i$ nào đó đến hết cuối xâu. Hậu tố bắt đầu từ $i$ của xâu $S$ được ký hiệu là $\textit{Suffix(S,i)}$, tức là $\textit{Suffix(S,i)}=S[i..|S|-1]$.

**Hậu tố thực sự** chỉ các hậu tố của $S$ ngoại trừ chính $S$.

Ví dụ, tất cả các hậu tố của xâu `abcabcd` là `{ε, d, cd, bcd, abcd, cabcd, bcabcd, abcabcd}`, còn các hậu tố thực sự của nó là `{ε, d, cd, bcd, abcd, cabcd, bcabcd}`.

### Tiền tố

**Tiền tố** là một xâu con đặc biệt bắt đầu từ đầu xâu đến một vị trí $i$ nào đó. Tiền tố kết thúc tại $i$ của xâu $S$ được ký hiệu là $\textit{Prefix(S,i)}$, tức là $\textit{Prefix(S,i)}=S[0..i]$.

**Tiền tố thực sự** chỉ các tiền tố của $S$ ngoại trừ chính $S$.

Ví dụ, tất cả các tiền tố của xâu `abcabcd` là `{ε, a, ab, abc, abca, abcab, abcabc, abcabcd}`, còn các tiền tố thực sự của nó là `{ε, a, ab, abc, abca, abcab, abcabc}`.

### Thứ tự từ điển

Lấy ký tự thứ $i$ làm khóa thứ $i$ để so sánh lớn nhỏ, ký tự rỗng nhỏ hơn bất kỳ ký tự nào trong tập ký tự (tức là: $a< aa$).

### Xâu đối xứng

**Xâu đối xứng** là xâu viết xuôi hay viết ngược đều giống nhau, tức là $s$ thỏa mãn $\forall 1\le i\le|s|, s[i]=s[|s|+1-i]$.

### Khoảng cách Hamming

**Khoảng cách Hamming** là khoảng cách giữa hai xâu có cùng độ dài, biểu thị số lượng vị trí tương ứng mà hai xâu có ký tự khác nhau.

Ta có thể hiểu đơn giản là thực hiện phép toán XOR trên hai xâu, số lượng kết quả bằng $1$ chính là khoảng cách Hamming của hai xâu đó.

## Lưu trữ xâu ký tự

-   Sử dụng mảng `char` để lưu trữ, dùng ký tự rỗng `\0` để biểu thị kết thúc xâu (xâu kiểu C).
-   Sử dụng lớp [`string`](../lang/csl/string.md) do thư viện chuẩn C++ cung cấp.
-   Hằng xâu có thể được biểu diễn bằng chuỗi ký tự nguyên bản (xâu được đặt trong dấu ngoặc kép).
