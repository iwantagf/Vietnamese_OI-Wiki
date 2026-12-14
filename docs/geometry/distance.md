author: Chrogeek, frank-xjh, ChungZH, hsfzLZH1, Marcythm, Planet6174, partychicken, i-Yirannn

## Khoảng cách Euclid

### Không gian hai chiều

#### Định nghĩa

Khoảng cách Euclid (Euclidean distance), thường gọi tắt là khoảng cách Euclid. Trong hệ tọa độ Đề-các vuông góc trên mặt phẳng, giả sử tọa độ của hai điểm $A, B$ lần lượt là $A(x_1,y_1),B(x_2,y_2)$, khi đó khoảng cách Euclid giữa hai điểm là:

$$
\left | AB \right | = \sqrt{\left ( x_2 - x_1 \right )^2 + \left ( y_2 - y_1 \right )^2}
$$

#### Giải thích

Ví dụ, nếu trong hệ tọa độ vuông góc trên mặt phẳng có hai điểm $A(6,5),B(2,2)$, qua công thức trên, ta dễ dàng tính được khoảng cách Euclid giữa hai điểm $A, B$:

$$
\left | AB \right | = \sqrt{\left ( 2 - 6 \right )^2 + \left ( 2 - 5 \right )^2} = \sqrt{4^2+3^2} = 5
$$

Ngoài ra, khoảng cách Euclid từ $P(x,y)$ đến gốc tọa độ có thể biểu diễn bằng công thức:

$$
|P| = \sqrt{x^2+y^2}
$$

### Không gian $n$ chiều

#### Giới thiệu

Vậy công thức khoảng cách Euclid giữa hai điểm trong không gian ba chiều thì sao? Hãy quan sát hình dưới đây.

![dis-3-dimensional](./images/distance-0.svg)

Ta dễ dàng nhận thấy, trong $\triangle ADC$, $\angle ADC = 90^\circ$; trong $\triangle ACB$, $\angle ACB = 90^\circ$.

$$
\begin{aligned}
\therefore ~ |AB| &= \sqrt{|AC|^2+|BC|^2} \\
&= \sqrt{|AD|^2+|CD|^2+|BC|^2}
\end{aligned}
$$

#### Định nghĩa

Từ đó suy ra, công thức khoảng cách Euclid trong không gian ba chiều là:

$$
\begin{gathered}
\left | AB \right | = \sqrt{\left ( x_2 - x_1 \right )^2 + \left ( y_2 - y_1 \right )^2 + \left ( z_2 - z_1 \right )^2} \\
|P| = \sqrt{x^2+y^2+z^2}
\end{gathered}
$$

#### Giải thích

Bài [NOIP2017 提高组 奶酪](https://uoj.ac/problem/332) đã vận dụng kiến thức này, có thể dùng làm bài tập ví dụ cho khoảng cách Euclid.

Tương tự như vậy, ta thu được công thức khoảng cách Euclid trong không gian $n$ chiều: với $\vec A(x_{11}, x_{12}, \cdots,x_{1n}) ,~ \vec B(x_{21}, x_{22}, \cdots,x_{2n})$, ta có

$$
\begin{aligned}
\lVert\overrightarrow{AB}\rVert &= \sqrt{\left ( x_{11} - x_{21} \right )^2 + \left ( x_{12} - x_{22} \right )^2 + \cdot \cdot \cdot +\left ( x_{1n} - x_{2n} \right )^2}\\
&= \sqrt{\sum_{i = 1}^{n}(x_{1i} - x_{2i})^2}
\end{aligned}
$$

Khoảng cách Euclid tuy rất hữu ích nhưng cũng có nhược điểm rõ rệt. Khi tính khoảng cách Euclid giữa hai điểm nguyên, đáp án thường là số thực dấu phẩy động và sẽ tồn tại sai số nhất định.

## Khoảng cách Manhattan

### Định nghĩa

Trong không gian hai chiều, khoảng cách Manhattan (Manhattan distance) giữa hai điểm là tổng giá trị tuyệt đối hiệu hoành độ và giá trị tuyệt đối hiệu tung độ của chúng. Cho hai điểm $A(x_1,y_1),B(x_2,y_2)$, khoảng cách Manhattan giữa $A, B$ có thể biểu diễn bằng công thức:

$$
d(A,B) = |x_1 - x_2| + |y_1 - y_2|
$$

### Giải thích

Quan sát hình dưới đây:

![manhattan-dis-diff](./images/distance-1.svg)

Giữa $A, B$, đường màu vàng và đường màu cam đều biểu thị khoảng cách Manhattan, đường màu đỏ và đường màu xanh dương biểu thị các khoảng cách Manhattan tương đương, còn đường màu xanh lá biểu thị khoảng cách Euclid.

Cùng ví dụ đó, trong hình dưới đây tọa độ của $A, B$ lần lượt là $A(25,20),B(10,10)$.

![manhattan-dis](./images/distance-2.svg)

Qua công thức, ta dễ dàng tính được khoảng cách Manhattan giữa hai điểm $A, B$:

$$
d(A,B) = |20 - 10| + |25 - 10| = 10 + 15 = 25
$$

Sau khi suy diễn, ta thu được công thức khoảng cách Manhattan trong không gian $n$ chiều là:

$$
\begin{aligned}
d(A,B) &= |x_1 - y_1| + |x_2 - y_2| + \cdot \cdot \cdot + |x_n - y_n|\\
&= \sum_{i = 1}^{n}|x_i - y_i|
\end{aligned}
$$

### Tính chất

Ngoài công thức, khoảng cách Manhattan còn có các tính chất toán học sau:

-   Tính không âm: Khoảng cách Manhattan là một số không âm, tức là $d(i,j)\geq 0$.
-   Tính đồng nhất: Khoảng cách Manhattan từ một điểm đến chính nó bằng $0$, tức là $d(i,i) = 0$.
-   Tính đối xứng: Khoảng cách Manhattan từ $A$ đến $B$ và từ $B$ đến $A$ bằng nhau, tức là $d(i,j) = d(j,i)$.
-   Bất đẳng thức tam giác: Khoảng cách trực tiếp từ điểm $i$ đến $j$ không lớn hơn khoảng cách đi qua bất kỳ điểm $k$ nào khác, tức là $d(i,j)\leq d(i,k)+d(k,j)$.

### Bài tập ví dụ

[P5098「USACO04OPEN」Cave Cows 3](https://www.luogu.com.cn/problem/P5098)

Theo đề bài, với biểu thức $|x_1-x_2|+|y_1-y_2|$, ta có thể giả sử $x_1 - x_2 \geq 0$, rồi chia thành hai trường hợp theo dấu của $y_1 - y_2$:

-   $(y_1 - y_2 \geq 0)\rightarrow |x_1-x_2|+|y_1-y_2|=x_1 + y_1 - (x_2 + y_2)$

-   $(y_1 - y_2 < 0)\rightarrow |x_1-x_2|+|y_1-y_2|=x_1 - y_1 - (x_2 - y_2)$

Chỉ cần lần lượt tìm giá trị lớn nhất và nhỏ nhất của $x+y, x-y$ là có thể thu được đáp án.

??? note "Code tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/geometry/code/distance/distance_1.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/geometry/code/distance/distance_1.py"
        ```

Thực ra còn có cách làm thứ hai, đó là chuyển khoảng cách Manhattan thành khoảng cách Chebyshev để giải, sẽ được trình bày ở phần cuối.

## Khoảng cách Chebyshev

### Định nghĩa

Khoảng cách Chebyshev (Chebyshev distance) là một độ đo trong không gian vectơ, khoảng cách giữa hai điểm được định nghĩa là giá trị lớn nhất của hiệu tuyệt đối giữa các tọa độ tương ứng của chúng.[^ref1]

Trong không gian hai chiều, khoảng cách Chebyshev giữa hai điểm là giá trị lớn nhất giữa trị tuyệt đối hiệu hoành độ và trị tuyệt đối hiệu tung độ của chúng. Cho hai điểm $A(x_1,y_1),B(x_2,y_2)$, khoảng cách Chebyshev giữa $A, B$ có thể biểu diễn bằng công thức:

$$
d(A,B) = \max(|x_1 - x_2|, |y_1 - y_2|)
$$

Công thức khoảng cách Chebyshev trong không gian $n$ chiều có thể biểu diễn là:

$$
\begin{aligned}
d(x,y) &= \max\begin{Bmatrix} |x_1 - y_1|,|x_2 - y_2|,\cdot \cdot \cdot,|x_n - y_n|\end{Bmatrix} \\
&= \max\begin{Bmatrix} |x_i - y_i|\end{Bmatrix}(i \in [1, n])\end{aligned}
$$

### Giải thích

Vẫn là ví dụ đó, trong hình dưới đây tọa độ của $A, B$ lần lượt là $A(25,20),B(10,10)$.

![Chebyshev-dis](./images/distance-2.svg)

$$
d(A,B) = \max(|20 - 10|, |25 - 10|) = \max(10, 15) = 15
$$

## Chuyển đổi qua lại giữa khoảng cách Manhattan và khoảng cách Chebyshev

### Quá trình

Trước tiên, ta xét việc vẽ tất cả các điểm trên hệ tọa độ Đề-các vuông góc có khoảng cách Manhattan đến gốc tọa độ bằng $1$.

Từ công thức, ta dễ dàng thu được phương trình $|x| + |y| = 1$.

Khai triển dấu giá trị tuyệt đối, ta được $4$ hàm bậc nhất, lần lượt là:

$$
\begin{aligned}
&y = -x + 1 &(x \geq 0, y \geq 0) \\
&y = x + 1 &(x \leq 0, y \geq 0) \\
&y = x - 1  &(x \geq 0, y \leq 0)  \\
&y = -x - 1  &(x \leq 0, y \leq 0) \\
\end{aligned}
$$

Vẽ $4$ hàm này lên hệ tọa độ Đề-các vuông góc, ta được một hình vuông có độ dài cạnh $\sqrt{2}$, như hình dưới đây:

![dis-diff-square-1](./images/distance-3.svg)

Mọi điểm nằm trên biên hình vuông đều có khoảng cách Manhattan đến gốc tọa độ bằng $1$.

Tương tự, ta xét việc vẽ tất cả các điểm trên hệ tọa độ Đề-các vuông góc có khoảng cách Chebyshev đến gốc tọa độ bằng $1$.

Từ công thức, ta biết $\max(|x|,|y|)=1$.

Khai triển biểu thức này, ta cũng thu được $4$ đoạn thẳng, lần lượt là:

$$
\begin{aligned}
&y = 1&(-1\leq x \leq 1) \\
&y = -1&(-1\leq x \leq 1) \\
&x = 1,&(-1\leq y \leq 1) \\
&x = -1,&(-1\leq y \leq 1) \\
\end{aligned}
$$

Vẽ lên hệ tọa độ Đề-các vuông góc, ta thu được một hình vuông có độ dài cạnh $2$, như hình dưới đây:

![dis-diff-square-2](./images/distance-4.svg)

Mọi điểm nằm trên biên hình vuông đều có khoảng cách Chebyshev đến gốc tọa độ bằng $1$.

So sánh hai hình này, ta sẽ phát hiện một điều kỳ diệu:

Hai hình vuông này là hai hình đồng dạng.

### Chứng minh

Vậy giữa khoảng cách Manhattan và khoảng cách Chebyshev liệu có mối liên hệ nào không?

Tiếp theo ta sẽ chứng minh vắn tắt:

Giả sử $A(x_1,y_1),B(x_2,y_2)$,

Ta phá dấu giá trị tuyệt đối trong khoảng cách Manhattan, thu được bốn giá trị, giá trị lớn nhất trong bốn giá trị này chính là tổng của hai số không âm, tức khoảng cách Manhattan. Khi đó khoảng cách Manhattan giữa hai điểm $A, B$ là:

$$
\begin{aligned}
d(A,B)&=|x_1 - x_2| + |y_1 - y_2|\\
&=\max\begin{Bmatrix} x_1 - x_2 + y_1 - y_2, x_1 - x_2 + y_2 - y_1,x_2 - x_1 + y_1 - y_2, x_2 - x_1 + y_2 - y_1\end{Bmatrix}\\
&= \max(|(x_1 + y_1) - (x_2 + y_2)|, |(x_1 - y_1) - (x_2 - y_2)|)
\end{aligned}
$$

Ta dễ dàng nhận thấy, đây chính là khoảng cách Chebyshev giữa hai điểm $(x_1 + y_1,x_1 - y_1)$ và $(x_2 + y_2,x_2 - y_2)$.

Vì vậy, nếu biến đổi mỗi điểm $(x,y)$ thành $(x + y, x - y)$, khoảng cách Chebyshev trong hệ tọa độ mới chính là khoảng cách Manhattan trong hệ tọa độ ban đầu.

Tương tự, khoảng cách Chebyshev giữa hai điểm $A, B$ là:

$$
\begin{aligned}
d(A,B)&=\max\begin{Bmatrix} |x_1 - x_2|,|y_1 - y_2|\end{Bmatrix}\\
&=\max\begin{Bmatrix} \left|\dfrac{x_1 + y_1}{2}-\dfrac{x_2 + y_2}{2}\right|+\left|\dfrac{x_1 - y_1}{2}-\dfrac{x_2 - y_2}{2}\right|\end{Bmatrix}
\end{aligned}
$$

Và đây chính là khoảng cách Manhattan giữa hai điểm $(\dfrac{x_1 + y_1}{2},\dfrac{x_1 - y_1}{2})$ và $(\dfrac{x_2 + y_2}{2},\dfrac{x_2 - y_2}{2})$.

Vì vậy, nếu biến đổi mỗi điểm $(x,y)$ thành $(\dfrac{x + y}{2},\dfrac{x - y}{2})$, khoảng cách Manhattan trong hệ tọa độ mới chính là khoảng cách Chebyshev trong hệ tọa độ ban đầu.

### Kết luận

-   Hệ tọa độ Manhattan thu được bằng cách xoay hệ tọa độ Chebyshev đi $45^\circ$, rồi thu nhỏ còn một nửa kích thước ban đầu.
-   Sau khi biến đổi tọa độ của một điểm $(x,y)$ thành $(x + y, x - y)$, khoảng cách Manhattan trong hệ tọa độ ban đầu bằng khoảng cách Chebyshev trong hệ tọa độ mới.
-   Sau khi biến đổi tọa độ của một điểm $(x,y)$ thành $(\dfrac{x + y}{2},\dfrac{x - y}{2})$, khoảng cách Chebyshev trong hệ tọa độ ban đầu bằng khoảng cách Manhattan trong hệ tọa độ mới.

Khi gặp các bài toán tính khoảng cách Chebyshev hoặc khoảng cách Manhattan, ta thường có thể chuyển đổi qua lại để giải. Hai loại khoảng cách có những ưu nhược điểm khác nhau tùy từng bài toán, cần vận dụng linh hoạt.

### Bài tập ví dụ

[P4648「IOI2007」pairs 动物对数](https://www.luogu.com.cn/problem/P4648) (Chuyển khoảng cách Manhattan sang khoảng cách Chebyshev)

[P3964「TJOI2013」松鼠聚会](https://www.luogu.com.cn/problem/P3964) (Chuyển khoảng cách Chebyshev sang khoảng cách Manhattan)

Cuối cùng, ta đưa ra cách giải thứ hai cho [P5098「USACO04OPEN」Cave Cows 3](https://www.luogu.com.cn/problem/P5098):

Ta xét việc chuyển khoảng cách Manhattan cần tìm trong đề bài thành khoảng cách Chebyshev, tức là biến đổi tọa độ mỗi điểm $(x,y)$ thành $(x + y, x - y)$.

Đáp án cần tìm trở thành $\max\limits_{i,j\in n}\begin{Bmatrix} \max\begin{Bmatrix} |x_i - x_j|,|y_i - y_j|\end{Bmatrix}\end{Bmatrix}$.

Hiện tại để hiệu hoành độ và hiệu tung độ đạt giá trị lớn nhất, chỉ cần tiền xử lý giá trị lớn nhất và nhỏ nhất của $x, y$ là được.

??? note "Code tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/geometry/code/distance/distance_2.cpp"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/geometry/code/distance/distance_2.py"
        ```

So sánh hai đoạn code, ta lại có thể nhận ra rằng hai hướng tiếp cận khác nhau nhưng đoạn code viết ra lại hoàn toàn tương đương, thật kỳ diệu phải không? Tất nhiên, những kiến thức chuyên sâu hơn cần các bạn tự tìm hiểu thêm.

## Khoảng cách Minkowski

Ta định nghĩa khoảng cách Minkowski giữa hai điểm $X(x_1, x_2, \dots, x_n)$ và $Y(y_1, y_2, \dots, y_n)$ trong không gian $n$ chiều là:

$$
D(X, Y) = \left(\sum_{i=1}^n \left\vert x_i - y_i \right\vert ^p\right)^{\frac{1}{p}}.
$$

Đặc biệt:

1.  Khi $p=1$, $D(X, Y) = \sum_{i=1}^n \left\vert x_i - y_i \right\vert$ chính là khoảng cách Manhattan;
2.  Khi $p=2$, $D(X, Y) = \left(\sum_{i=1}^n (x_i - y_i)^2\right)^{1/2}$ chính là khoảng cách Euclid;
3.  Khi $p \to \infty$, $D(X, Y) = \lim_{p \to \infty}\left(\sum_{i=1}^n \left\vert x_i - y_i \right\vert ^p\right) ^{1/p} = \max\limits_{i=1}^n \left\vert x_i - y_i \right\vert$ chính là khoảng cách Chebyshev.

Lưu ý: Khi $p \ge 1$, khoảng cách Minkowski mới là một độ đo (metric), chứng minh chi tiết xem tại [Minkowski distance - Wikipedia](https://en.wikipedia.org/wiki/Minkowski_distance).

## Tài liệu tham khảo và liên kết

1.  [浅谈三种常见的距离算法](https://www.luogu.com.cn/blog/xuxing/Distance-Algorithm), cảm ơn tác giả xuxing đã cấp phép.

[^ref1]: [切比雪夫距离 - 维基百科，自由的百科全书](https://zh.wikipedia.org/wiki/%E5%88%87%E6%AF%94%E9%9B%AA%E5%A4%AB%E8%B7%9D%E7%A6%BB)
