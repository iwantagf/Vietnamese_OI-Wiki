## Giới thiệu

Tích chập Vandermonde là một công thức dùng để gộp các số tổ hợp, chủ yếu được ứng dụng trong việc biến đổi các công thức của toán học tổ hợp.

## Công thức tích chập Vandermonde

$$
\sum_{i=0}^k\binom{n}{i}\binom{m}{k-i}=\binom{n+m}{k}
$$

### Chứng minh

Xét chứng minh bằng định lý nhị thức:

$$
\begin{aligned}
\sum_{k=0}^{n+m}\binom{n+m}{k}x^k&=(x+1)^{n+m}\\
&=(x+1)^n(x+1)^m\\
&=\sum_{r=0}^n\binom{n}{r}x^r\sum_{s=0}^m\binom{m}{s}x^s\\
&=\sum_{k=0}^{n+m}\sum_{r=0}^k\binom{n}{r}\binom{m}{k-r}x^k\\
\end{aligned}
$$

Suy ra:

$$
\binom{n+m}{k}=\sum_{r=0}^k\binom{n}{r}\binom{m}{k-r}
$$

Nếu xét chứng minh theo ý nghĩa tổ hợp:

Số cách chọn $k$ phần tử từ một tập hợp có kích thước $n+m$ bằng với số cách chia tập hợp có kích thước $n+m$ đó thành hai tập hợp có kích thước lần lượt là $n$ và $m$, sau đó chọn $i$ phần tử từ tập kích thước $n$ và $k-i$ phần tử từ tập kích thước $m$. Vì ta đã duyệt qua mọi giá trị của $i$, nên chỉ cần xét một cách chia cố định, bởi vì các cách chia khác nhau là tương đương nhau.

## Hệ quả

### Hệ quả 1 và chứng minh

$$
\sum_{i=-r}^{s}\binom{n}{r+i}\binom{m}{s-i}=\binom{n+m}{r+s}
$$

Cách chứng minh tương tự như chứng minh công thức gốc.

### Hệ quả 2 và chứng minh

$$
\sum_{i=1}^n\binom{n}{i}\binom{n}{i-1}=\binom{2n}{n-1}
$$

Suy ra từ các kiến thức cơ bản của toán học tổ hợp, ta có:

$$
\sum_{i=1}^n\binom{n}{i}\binom{n}{i-1}=\sum_{i=0}^{n-1}\binom{n}{i+1}\binom{n}{i}=\sum_{i=0}^{n-1}\binom{n}{n-1-i}\binom{n}{i}=\binom{2n}{n-1}
$$

### Hệ quả 3 và chứng minh

$$
\sum_{i=0}^n\binom{n}{i}^2=\binom{2n}{n}
$$

Suy ra từ các kiến thức cơ bản của toán học tổ hợp, ta có:

$$
\sum_{i=0}^n\binom{n}{i}^2=\sum_{i=0}^n\binom{n}{i}\binom{n}{n-i}=\binom{2n}{n}
$$

### Hệ quả 4 và chứng minh

$$
\sum_{i=0}^m\binom{n}{i}\binom{m}{i}=\binom{n+m}{m}
$$

Suy ra từ các kiến thức cơ bản của toán học tổ hợp, ta có:

$$
\sum_{i=0}^m\binom{n}{i}\binom{m}{i}=\sum_{i=0}^m\binom{n}{i}\binom{m}{m-i}=\binom{n+m}{m}
$$

Trong đó $\binom{n+m}{m}$ là số cách quen thuộc của bài toán đếm đường đi trên đồ thị lưới. Vì vậy ta có thể xét chứng minh bằng ý nghĩa tổ hợp.

Trên một đồ thị lưới, đi từ $(0,0)$ đến $(n,m)$ cần đi tổng cộng $n+m$ bước. Quy ước $(0,0)$ nằm ở góc trên bên trái của đồ thị lưới, trong đó đi xuống $n$ bước và đi sang phải $m$ bước, số cách đi là $\binom{n+m}{m}$.

Đổi góc nhìn, ta chia $n+m$ bước thành hai phần: đi $n$ bước đầu tiên, sau đó đi $m$ bước tiếp theo. Khi đó, nếu trong $n$ bước đầu có $i$ bước đi sang phải, thì trong $m$ bước sau sẽ có $m-i$ bước đi sang phải, điều phải chứng minh.

## Bài tập

-   [CF785D Anton and School - 2](https://codeforces.com/problemset/problem/785/D)

-   [Luogu P2791 Bài toán bóng rổ mẫu giáo](https://www.luogu.com.cn/problem/P2791)

## Tài liệu tham khảo và chú thích

1.  [Vandermonde's Convolution Formula](https://www.cut-the-knot.org/arithmetic/algebra/VandermondeConvolution.shtml)
