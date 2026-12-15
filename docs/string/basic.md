author: Ir1d, ouuan, qinggniq, i-Yirannn, minghu6

## Định nghĩa

### Tập ký tự

Một **tập ký tự** $\Sigma$ là một tập hợp được thiết lập quan hệ [toàn thứ tự](../math/order-theory.md#tập-sắp-thứ-tự-bộ-phận), nói cách khác, hai phần tử bất kỳ khác nhau $\alpha$ và $\beta$ trong $\Sigma$ đều có thể so sánh lớn nhỏ, hoặc $\alpha<\beta$, hoặc $\beta<\alpha$. Các phần tử trong tập ký tự $\Sigma$ được gọi là ký tự.

### String { #xâu-ký-tự }

Một **string** $S$ là một dãy gồm $n\ (n\ge 0)$ ký tự được sắp xếp theo thứ tự, $n$ được gọi là độ dài của $S$, ký hiệu là $|S|$. Đặc biệt, khi $n=0$, $S$ không chứa bất kỳ ký tự nào, được gọi là **string rỗng**, ký hiệu là $\varepsilon$.

Nếu chỉ số của string được tính bắt đầu từ $1$, ký tự thứ $i$ của $S$ được ký hiệu là $S[i]$;

Nếu chỉ số của string được tính bắt đầu từ $0$, ký tự thứ $i$ của $S$ được ký hiệu là $S[i-1]$.

### Substring { #xâu-con }

**Substring** $S[i..j],\ i\le j$ của string $S$ biểu thị đoạn từ $i$ đến $j$ trong string $S$, tức là string được tạo thành bằng cách sắp xếp lần lượt $S[i],S[i+1],\ldots,S[j]$.

Đôi khi người ta cũng dùng $S[i..j]$ với $i>j$ để biểu thị string rỗng $\varepsilon$.

### Dãy con (subsequence) { #dãy-con }

**Dãy con** của string $S$ là dãy được tạo thành bằng cách trích xuất một số phần tử từ $S$ mà không làm thay đổi vị trí tương đối của chúng, tức là $S[p_1],S[p_2],\ldots,S[p_k]$, $1\le p_1< p_2<\cdots< p_k\le|S|$, $k\ge 0$.

### Hậu tố

**Hậu tố** là một substring đặc biệt bắt đầu từ một vị trí $i$ nào đó đến hết cuối string. Hậu tố bắt đầu từ $i$ của string $S$ được ký hiệu là $\textit{Suffix(S,i)}$, tức là $\textit{Suffix(S,i)}=S[i..|S|-1]$.

**Hậu tố thực sự** chỉ các hậu tố của $S$ ngoại trừ chính $S$.

Ví dụ, tất cả các hậu tố của string `abcabcd` là `{ε, d, cd, bcd, abcd, cabcd, bcabcd, abcabcd}`, còn các hậu tố thực sự của nó là `{ε, d, cd, bcd, abcd, cabcd, bcabcd}`.

### Tiền tố

**Tiền tố** là một substring đặc biệt bắt đầu từ đầu string đến một vị trí $i$ nào đó. Tiền tố kết thúc tại $i$ của string $S$ được ký hiệu là $\textit{Prefix(S,i)}$, tức là $\textit{Prefix(S,i)}=S[0..i]$.

**Tiền tố thực sự** chỉ các tiền tố của $S$ ngoại trừ chính $S$.

Ví dụ, tất cả các tiền tố của string `abcabcd` là `{ε, a, ab, abc, abca, abcab, abcabc, abcabcd}`, còn các tiền tố thực sự của nó là `{ε, a, ab, abc, abca, abcab, abcabc}`.

### Thứ tự từ điển

Lấy ký tự thứ $i$ làm khóa thứ $i$ để so sánh lớn nhỏ, ký tự rỗng nhỏ hơn bất kỳ ký tự nào trong tập ký tự (tức là: $a< aa$).

### String đối xứng { #xâu-đối-xứng }

**String đối xứng** là string viết xuôi hay viết ngược đều giống nhau, tức là $s$ thỏa mãn $\forall 1\le i\le|s|, s[i]=s[|s|+1-i]$.

### Khoảng cách Hamming

**Khoảng cách Hamming** là khoảng cách giữa hai string có cùng độ dài, biểu thị số lượng vị trí tương ứng mà hai string có ký tự khác nhau.

Ta có thể hiểu đơn giản là thực hiện phép toán XOR trên hai string, số lượng kết quả bằng $1$ chính là khoảng cách Hamming của hai string đó.

## Lưu trữ string { #lưu-trữ-xâu-ký-tự }

-   Sử dụng mảng `char` để lưu trữ, dùng ký tự rỗng `\0` để biểu thị kết thúc string (string kiểu C).
-   Sử dụng lớp [`string`](../lang/csl/string.md) do thư viện chuẩn C++ cung cấp.
-   Trong C++, string literal như `"abc"` được viết trong dấu ngoặc kép.
