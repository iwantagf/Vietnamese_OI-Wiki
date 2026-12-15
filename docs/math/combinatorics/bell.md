Số Bell $B_n$ được đặt theo tên của Eric Temple Bell, là một dãy số nguyên trong toán học tổ hợp, bắt đầu với ([OEIS A000110](https://oeis.org/A000110)):

$$
B_0 = 1,B_1 = 1,B_2=2,B_3=5,B_4=15,B_5=52,B_6=203,\dots
$$

$B_n$ là số cách phân hoạch một tập hợp có lực lượng bằng $n$. Một phân hoạch của tập hợp $S$ được định nghĩa là một họ các tập con khác rỗng, đôi một rời nhau của $S$ sao cho hợp của chúng là $S$. Ví dụ, $B_3 = 5$ vì tập hợp gồm 3 phần tử $\{a, b, c\}$ có 5 cách phân hoạch khác nhau:

$$
\begin{aligned}
&\{ \{a\},\{b\},\{c\}\} \\
&\{ \{a\},\{b,c\}\} \\
&\{ \{b\},\{a,c\}\} \\
&\{ \{c\},\{a,b\}\} \\
&\{ \{a,b,c\}\} \\
\end{aligned}
$$

$B_0$ bằng 1 vì tập rỗng có đúng 1 cách phân hoạch.

## Công thức truy hồi

Số Bell thỏa mãn công thức truy hồi:

$$
B_{n+1}=\sum_{k=0}^n\binom{n}{k}B_{k}
$$

Chứng minh:

$B_{n+1}$ là số cách phân hoạch của một tập hợp gồm $n+1$ phần tử. Giả sử tập hợp của $B_n$ là $\{b_1,b_2,b_3,\dots,b_n\}$ và tập hợp của $B_{n+1}$ là $\{b_1,b_2,b_3,\dots,b_n,b_{n+1}\}$, khi đó có thể coi $B_{n+1}$ được tạo thành từ $B_{n}$ bằng cách thêm phần tử $b_{n+1}$. Xét phần tử $b_{n+1}$:

-   Nếu xếp nó vào một nhóm riêng biệt, khi đó còn lại $n$ phần tử, số cách phân hoạch trong trường hợp này là $\dbinom{n}{n}B_{n}$;

-   Nếu xếp nó cùng nhóm với 1 phần tử nào đó, khi đó còn lại $n-1$ phần tử, số cách phân hoạch trong trường hợp này là $\dbinom{n}{n-1}B_{n-1}$;

-   Nếu xếp nó cùng nhóm với 2 phần tử nào đó, khi đó còn lại $n-2$ phần tử, số cách phân hoạch trong trường hợp này là $\dbinom{n}{n-2}B_{n-2}$;

-   ……

Tiếp tục như vậy ta thu được công thức trên.

Mỗi số Bell đều bằng tổng của các [Số Stirling loại hai](./stirling.md#số-stirling-loại-hai-stirling-number) tương ứng.
Bởi vì số Stirling loại hai là số cách phân hoạch tập hợp có lực lượng $n$ thành đúng $k$ tập hợp khác rỗng.

$$
B_{n} = \sum_{k=0}^n{n\brace k}
$$

## Tam giác Bell

Xây dựng một ma trận tam giác bằng phương pháp sau (dạng tương tự tam giác Pascal):

-   $a_{0,0} = 1$;
-   Với $n \ge 1$, phần tử đầu tiên của hàng thứ $n$ bằng phần tử cuối cùng của hàng trước đó, tức là $a_{n,0}=a_{n-1,n-1}$;
-   Với $m,n \ge 1$, phần tử thứ $m$ của hàng thứ $n$ bằng tổng hai số ở bên trái và phía trên bên trái của nó, tức là $a_{n,m}=a_{n,m-1}+a_{n-1,m-1}$.

Một phần kết quả như sau:

$$
\begin{aligned}
& 1   \\
& 1\quad\qquad 2  \\
& 2\quad\qquad 3\quad\qquad 5  \\
& 5\quad\qquad 7\quad\qquad 10\,\,\,\qquad 15 \\
& 15\,\,\,\qquad 20\,\,\,\qquad  27\,\,\,\qquad 37\,\,\,\qquad 52  \\
& 52\,\,\,\qquad  67\,\,\,\qquad 87\,\,\,\qquad 114\qquad 151\qquad 203\\
& 203\qquad  255\qquad 322\qquad  409\qquad 523\qquad  674\qquad 877 \\  
\end{aligned}
$$

Phần tử đầu tiên của mỗi hàng là số Bell. Có thể sử dụng tam giác này để tính truy hồi các số Bell.

??? note "Cài đặt tham khảo"
    === "C++"
        ```cpp
        constexpr int MAXN = 2000 + 5;
        int bell[MAXN][MAXN];
        
        void f(int n) {
          bell[0][0] = 1;
          for (int i = 1; i <= n; i++) {
            bell[i][0] = bell[i - 1][i - 1];
            for (int j = 1; j <= i; j++)
              bell[i][j] = bell[i - 1][j - 1] + bell[i][j - 1];
          }
        }
        ```
    
    === "Python"
        ```python
        MAXN = 2000 + 5
        bell = [[0 for i in range(MAXN + 1)] for j in range(MAXN + 1)]
        
        
        def f(n):
            bell[0][0] = 1
            for i in range(1, n + 1):
                bell[i][0] = bell[i - 1][i - 1]
                for j in range(1, i + 1):
                    bell[i][j] = bell[i - 1][j - 1] + bell[i][j - 1]
        ```

## Hàm sinh mũ

Xét hàm sinh mũ của số Bell và đạo hàm của nó:

$$
\begin{aligned}
\hat B(x) &= \sum_{n = 0}^{+\infty}\frac{B_n}{n!}x^n \\
&= 1 + \sum_{n = 0}^{+\infty}\frac{B_{n+1}}{(n + 1)!}x^{n + 1} \\
\hat B'(x) &= \sum_{n = 0}^{+\infty}\frac{B_{n+1}}{n!}x^{n}
\end{aligned}
$$

Dựa theo công thức truy hồi của số Bell ta có thể suy ra:

$$
\frac{B_{n+1}}{n!} = \sum_{k = 0}^{n}\frac{1}{(n-k)!}\frac{B_{k}}{k!}
$$

Đây là một biểu thức tích chập, do đó có:

$$
\hat B'(x) = \mathrm{e}^x \hat B(x)
$$

Đây là một phương trình vi phân, giải ra được:

$$
\hat B(x) = \exp\left(\mathrm{e}^x + C\right)
$$

Cuối cùng khi $x = 0$ thì $\hat B(x) = 1$, thay vào giải được $C = -1$, thu được dạng đóng của hàm sinh mũ số Bell:

$$
\hat B(x) = \exp\left(\mathrm{e}^x - 1\right)
$$

Sau khi tiền xử lý $n$ số hạng đầu của $\mathrm{e}^x - 1$, thực hiện một lần [Hàm mũ đa thức (exp)](../poly/elementary-func.md#hàm-logarit--hàm-mũ-đa-thức) là có thể thu được $n$ số Bell đầu tiên. Điểm nghẽn độ phức tạp thời gian nằm ở hàm mũ đa thức, có thể đạt được độ phức tạp thời gian $O(n \log n)$.

## Tài liệu tham khảo

<https://en.wikipedia.org/wiki/Bell_number>
