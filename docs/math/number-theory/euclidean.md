author: sshwy, FFjet, qz-cqy

## Giới thiệu

Thuật toán tựa Euclid (Like-Euclidean algorithm) là nội dung được Hồng Hoa Đôn (Hong Huadun) trình bày trong buổi giao lưu trại đông năm 2016. Thuật toán này thường được dùng để giải các bài toán tính tổng của dãy số (với chỉ số $i$) có dạng

$$
\left\lfloor\dfrac{ai+b}{c}\right\rfloor
$$

Ý tưởng chính của thuật toán là tận dụng cấu trúc đệ quy tự nhiên của phân số để đưa bài toán về các bài toán có quy mô nhỏ hơn và giải bằng đệ quy. Do cấu trúc đệ quy của phân số có [liên hệ](./continued-fraction.md#cách-tìm-biểu-diễn-liên-phân-số) trực tiếp với [thuật toán Euclid](./gcd.md#thuật-toán-euclid), nên phương pháp tính tổng này cũng được gọi là thuật toán tựa Euclid.

Vì các phương pháp như [liên phân số](./continued-fraction.md) và [cây Stern–Brocot](./stern-brocot.md) cũng mô tả cấu trúc đệ quy của phân số, nên những bài toán giải được bằng thuật toán tựa Euclid thông thường cũng có thể giải bằng các phương pháp này. So với các phương pháp đó, thuật toán tựa Euclid thường dễ hiểu hơn và có phần cài đặt ngắn gọn hơn.

## Thuật toán tựa Euclid

Ví dụ đơn giản nhất là bài toán tính tổng:

$$
f(a,b,c,n)=\sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor,
$$

trong đó $a,b,c,n$ đều là các số nguyên dương.

### Cách giải đại số

Trước hết, lấy $a,b$ modulo $c$ có thể đơn giản hóa bài toán, đưa bài toán về trường hợp $0\le a,b<c$:

$$
\begin{aligned}
f(a,b,c,n)&=\sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor\\
&=\sum_{i=0}^n\left\lfloor
\frac{\left(\left\lfloor\frac{a}{c}\right\rfloor c+(a\bmod c)\right)i+\left(\left\lfloor\frac{b}{c}\right\rfloor c+(b\bmod c)\right)}{c}\right\rfloor\\
&=\sum_{i=0}^n\left(\left\lfloor\frac{a}{c}\right\rfloor i+\left\lfloor\frac{b}{c}\right\rfloor+\left\lfloor\frac{\left(a\bmod c\right)i+\left(b\bmod c\right)}{c}
\right\rfloor\right)\\
&=\frac{n(n+1)}{2}\left\lfloor\frac{a}{c}\right\rfloor
+(n+1)\left\lfloor\frac{b}{c}\right\rfloor+f(a\bmod c,b\bmod c,c,n).
\end{aligned}
$$

Bây giờ, xét bài toán sau khi biến đổi. Đặt

$$
m = \left\lfloor \frac{an+b}{c} \right\rfloor.
$$

Khi đó, bài toán ban đầu có thể viết dưới dạng tổng hai lớp:

$$
\sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor
=\sum_{i=0}^n\sum_{j=0}^{m-1}\left[j<\left\lfloor \frac{ai+b}{c} \right\rfloor\right].
$$

Đổi thứ tự lấy tổng, điều này đòi hỏi với mỗi $j$ ta phải tính khoảng giá trị của $i$ thỏa mãn điều kiện. Để làm vậy, biến đổi điều kiện:

$$
\begin{aligned}
&j<\left\lfloor \frac{ai+b}{c} \right\rfloor = \left\lceil \frac{ai+b+1}{c} \right\rceil-1\\
&\iff j + 1 < \left\lceil \frac{ai+b+1}{c} \right\rceil
\iff j+1< \frac{ai+b+1}{c} \\
&\iff \dfrac{cj+c-b-1}{a} < i
\iff \left\lfloor\dfrac{cj+c-b-1}{a}\right\rfloor < i.
\end{aligned}
$$

Trong quá trình biến đổi, ta đã sử dụng nhiều lần các tính chất của [hàm làm tròn](./basic.md#hàm-làm-tròn). Thay điều kiện đã biến đổi vào, biểu thức ban đầu có thể viết thành:

$$
\begin{aligned}
f(a,b,c,n)&=\sum_{j=0}^{m-1}
\sum_{i=0}^n\left[i>\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor \right]\\
&=\sum_{j=0}^{m-1}\left(n-\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor\right)\\
&=nm-f\left(c,c-b-1,a,m-1\right).
\end{aligned}
$$

Đặt $(a',b',c',n')=(c,c-b-1,a,m-1)$, ta lại quay về trường hợp $a'>c'$ đã xét ở trên.

Kết hợp hai bước biến đổi này lại, có thể thấy trong quá trình thực hiện, $(a,c)$ liên tục được lấy modulo rồi đổi chỗ cho đến khi $a=0$. Điều này tương tự như phép chia lấy dư luân phiên trên $(a,c)$, và cũng là lý do thuật toán được đặt tên là thuật toán tựa Euclid. Độ phức tạp thời gian của nó là $O(\log\min\{a,c\})$.

Trong quá trình tính toán, có thể xuất hiện trường hợp $m=0$, khi đó ở tầng đệ quy bên trong sẽ xuất hiện $n=-1$. Điều này không ảnh hưởng đến kết quả cuối cùng. Tuy nhiên, nếu dừng thuật toán ngay khi xuất hiện $m=0$, thì độ phức tạp thời gian của thuật toán có thể được cải thiện thành $O(\log\min\{a,c,n\})$.

??? note "Giải thích về độ phức tạp"
    Dựa vào sự tương đồng giữa thuật toán này và thuật toán Euclid, rất dễ chứng minh độ phức tạp thời gian của nó là $O(\log\min\{a,c\})$. Do đó, ta chỉ cần chứng minh rằng nếu dừng thuật toán khi $m=0$, thì độ phức tạp thời gian của nó cũng là $O(\log n)$.
    
    Đặt $m=\lfloor(an+b)/c\rfloor$, và ký hiệu $S=mn$, $k=m/n$; chúng lần lượt tương ứng với diện tích của lưới điểm nguyên và hệ số góc của đường thẳng trong trực quan hình học (xem mục tiếp theo). Với $n$ đủ lớn, ta có xấp xỉ $k\doteq a/c$.
    
    Xét sự thay đổi của $S$ và $k$ trong quá trình thuật toán. Ở bước lấy modulo đầu tiên, $n$ giữ nguyên, $k$ xấp xỉ đổi từ $a/c$ thành $(a\bmod c)/c$, tương đương với việc hệ số góc đổi từ $k$ thành $k-\lfloor k\rfloor$, và $S$ cũng xấp xỉ trở thành $(k-\lfloor k\rfloor)/k$ lần giá trị ban đầu. Ở bước thứ hai khi hoán đổi trục hoành và trục tung, $S$ xấp xỉ giữ nguyên, còn $k$ trở thành nghịch đảo của nó. Do đó, nếu gọi $(k',S')$ là cặp giá trị sau hai bước biến đổi từ $(k,S)$, thì ta có $k'=(k-\lfloor k\rfloor)^{-1}$ và $S'=\dfrac{k-\lfloor k\rfloor}{k}S\le (k-\lfloor k\rfloor)S$, vì kể từ vòng thứ hai trở đi, lúc bắt đầu mỗi vòng luôn có $k\ge 1$.
    
    Vì $1\le\lfloor k'\rfloor\le k'<\lfloor k'\rfloor+1$, nên sau hai vòng tính đệ quy, $S$ nhiều nhất trở thành
    
    $$
    (k'-\lfloor k'\rfloor)(k-\lfloor k\rfloor) = 1-\dfrac{\lfloor k'\rfloor}{k'} < 1-\dfrac{\lfloor k'\rfloor}{\lfloor k'\rfloor+1} = \dfrac{1}{\lfloor k'\rfloor+1}\le \dfrac{1}{2}.
    $$
    
    lần giá trị ban đầu.
    
    Do đó, sau tối đa $O(\log S)$ vòng, thuật toán chắc chắn kết thúc. Vì kể từ vòng thứ hai trở đi, $S$ ở đầu mỗi vòng luôn không vượt quá $S$ sau khi kết thúc bước lấy modulo của vòng trước đó, mà đại lượng sau xấp xỉ $kn^2$ với $k<1$, nên $O(\log S)\subseteq O(\log n)$. Từ đó ta thu được kết luận trên.

Cài đặt tham khảo cho bài mẫu như sau:

??? example "Cài đặt bài mẫu ([Library Checker - Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear))"
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-0.cpp:full-text"
    ```

### Trực quan hình học

Thuật toán này cũng có thể được hiểu dưới góc độ hình học. Bài toán chính mà thuật toán tựa Euclid giải quyết là bài toán đếm số điểm nguyên nằm dưới đường thẳng.

Như minh họa ở phần ngoài cùng bên trái của hình dưới đây, tổng trên tương đương với việc đếm số điểm nguyên nằm phía dưới đường thẳng

$$
y = \dfrac{ax+b}{c}
$$

phía trên trục $x$ (không tính trục $x$), và có hoành độ nằm trong đoạn $[0,n]$.

![](./images/euclidean-1.svg)

Trước hết, loại bỏ phần nguyên trong hệ số góc và tung độ gốc. Bước này tương đương với việc tính riêng số lượng điểm xanh ở phần giữa của hình trên. Khi hệ số góc và tung độ gốc đều là số nguyên, các điểm xanh chắc chắn tạo thành một mảng hình thang, tức là số điểm nguyên trên các cột dọc khác nhau tạo thành một cấp số cộng, do đó số lượng các điểm này rất dễ tính. Sau khi loại bỏ các điểm này, số điểm nguyên còn lại bằng với số điểm đỏ ở phần ngoài cùng bên phải của hình trên. Bài toán được đưa về trường hợp hệ số góc và tung độ gốc đều nhỏ hơn $1$. Vì chiều cao của hình thang là $n+1$ và độ dài hai đáy lần lượt là $\lfloor b/c\rfloor$ và $(\lfloor a/c\rfloor n+\lfloor b/c\rfloor)$, nên sử dụng công thức diện tích hình thang, bước này có thể viết gọn thành công thức

$$
f(a,b,c,n) = f(a\bmod c,b\bmod c,c,n) + \dfrac{1}{2}(n+1)\left(\left\lfloor\dfrac{b}{c}\right\rfloor+\left(\left\lfloor\dfrac{a}{c}\right\rfloor n+\left\lfloor\dfrac{b}{c}\right\rfloor\right)\right).
$$

Tiếp theo, lật trục hoành và trục tung. Như minh họa ở phần ngoài cùng bên trái của hình dưới đây, các điểm đỏ và điểm xanh trong hình tạo thành một lưới điểm hình chữ nhật có chiều ngang $n$ và chiều dọc $m=\lfloor(an+b)/c\rfloor$. Để tính số điểm đỏ, chỉ cần tính số điểm xanh rồi lấy tổng số điểm trong lưới hình chữ nhật trừ đi số điểm xanh. Sau khi lật, lưới điểm xanh ở nửa bên trái của hình trên trở thành lưới điểm đỏ nằm dưới một đường thẳng nào đó. Hơn nữa, sau khi lật, hệ số góc lớn hơn $1$, nên ta lại quay về trường hợp đã xử lý ở trên.

![](./images/euclidean-2.svg)

Điểm mấu chốt là làm thế nào để tính phương trình của đường thẳng nằm phía trên lưới điểm đỏ mới. Khi lật trục hoành và trục tung của phần ngoài cùng bên trái, ta thu được phần ở giữa của hình trên. Đường thẳng nằm phía trên lưới điểm đỏ sau khi lật (đường nét liền ở phần giữa) không tương ứng với đường thẳng trước khi lật (đường nét liền ở phần ngoài cùng bên trái), mà là kết quả của việc tịnh tiến nhẹ đường thẳng trước khi lật lên trên và sang trái một chút (đường nét đứt ở phần ngoài cùng bên trái). Lý do là nếu lật trực tiếp đường thẳng (đường nét liền ở phần ngoài cùng bên trái), ta sẽ thu được đường nét đứt ở phần giữa; nhưng theo định nghĩa, các điểm nguyên nằm dưới nó bao gồm cả những điểm nằm đúng trên đường thẳng, điều này sẽ dẫn đến việc đếm trùng các điểm nguyên trên đường thẳng. Để tránh điều này, cần tịnh tiến đường thẳng $y=(ax+b)/c$ sau khi lật là $y=(cx-b)/a$ xuống dưới một chút, thu được đường thẳng $y=(cx-b-1)/a$; khi đó lưới điểm nằm dưới nó mới chính xác là lưới điểm xanh trước khi lật.

Vẫn còn một chi tiết khác cần xử lý. Tung độ gốc của đường thẳng ở phần giữa hình trên là số âm, điều này có nghĩa là nó chưa quay về đúng dạng ban đầu. Để đưa tung độ gốc trở lại không âm, chỉ cần tịnh tiến đường thẳng (đường nét liền ở phần giữa) sang trái một đơn vị. Làm như vậy sẽ không bỏ sót bất kỳ điểm nguyên nào, vì trong lưới điểm xanh trước khi lật không có điểm nào có tung độ bằng $0$, nên sau khi lật cũng không tồn tại điểm nào có hoành độ bằng $0$. Cuối cùng, phương trình đường thẳng trở thành $y=(cx+c-b-1)/a$; đồng thời, cận trên của hoành độ lưới điểm cũng đổi từ $m$ thành $m-1$. Bước này có thể viết gọn thành công thức

$$
f(a,b,c,n) = mn - f(c,c-b-1,a,m-1).
$$

Thuật toán đệ quy này hoạt động hiệu quả chủ yếu vì hai lý do:

-   Thứ nhất, hệ số góc của đường thẳng liên tục được lấy phần lẻ rồi lấy nghịch đảo, điều này tương đương với việc tính [khai triển liên phân số](./continued-fraction.md#cách-tìm-biểu-diễn-liên-phân-số) của hệ số góc $k=a/c$. Vì độ dài khai triển liên phân số của một phân số hữu tỉ là $O(\log\min\{a,c\})$, nên quá trình này chắc chắn kết thúc sau $O(\log\min\{a,c\})$ bước;
-   Thứ hai, vì mỗi lần lật hệ trục tọa độ thì hệ số góc của đường thẳng đều nhỏ hơn $1$, nên theo trực giác ta có $m<n$, tức là sau một vòng lặp như vậy, phạm vi hoành độ luôn bị thu hẹp lại. Trong phần tính toán độ phức tạp ở trên, phân tích chặt chẽ đã chỉ ra rằng sau mỗi hai vòng lặp, $S=mn$ giảm đi ít nhất một nửa, do đó quá trình này chắc chắn kết thúc sau $O(\log n)$ bước.

Đây cũng là lý do độ phức tạp của thuật toán tựa Euclid khi hệ số góc là số hữu tỉ là $O(\log\min\{a,c,n\})$.

Sử dụng trực quan hình học tương tự, có thể mở rộng thuật toán tựa Euclid cho trường hợp hệ số góc là số vô tỉ; phân tích chi tiết xin tham khảo các bài tập ví dụ phía sau.

### Bài tập ví dụ

???+ example "[【Mẫu】Thuật toán tựa Euclid](https://www.luogu.com.cn/problem/P5170)"
    Nhiều truy vấn. Cho các số nguyên dương $a,b,c,n$, tính
    
    $$
    \begin{aligned}
    f(a,b,c,n) &= \sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor,\\
    g(a,b,c,n) &= \sum_{i=0}^ni\left\lfloor \frac{ai+b}{c} \right\rfloor,\\
    h(a,b,c,n) &= \sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor^2.
    \end{aligned}
    $$

??? note "Lời giải 1"
    Tương tự như cách suy ra $f$, ta có thể thu được công thức đệ quy cho $g,h$.
    
    Trước hết, sử dụng phép lấy modulo để đưa bài toán về trường hợp $0\le a,b<c$:
    
    $$
    \begin{aligned}
    g(a,b,c,n)
    &=g(a\bmod c,b\bmod c,c,n)+\left\lfloor\frac{a}{c}\right\rfloor\frac{n(n+1)(2n+1)}{6}+\left\lfloor\frac{b}{c}\right\rfloor\frac{n(n+1)}{2}, \\
    h(a,b,c,n)&=h(a\bmod c,b\bmod c,c,n)\\
    &\quad+2\left\lfloor\frac{b}{c}\right\rfloor f(a\bmod c,b\bmod c,c,n)
    +2\left\lfloor\frac{a}{c}\right\rfloor g(a\bmod c,b\bmod c,c,n)\\
    &\quad+\left\lfloor\frac{a}{c}\right\rfloor^2\frac{n(n+1)(2n+1)}{6}+\left\lfloor\frac{b}{c}\right\rfloor^2(n+1)
    +\left\lfloor\frac{a}{c}\right\rfloor\left\lfloor\frac{b}{c}\right\rfloor n(n+1).
    \end{aligned}
    $$
    
    Sau đó, dùng phép đổi thứ tự lấy tổng để tiếp tục biến đổi. Tương tự, đặt
    
    $$
    m = \left\lfloor \frac{an+b}{c} \right\rfloor.
    $$
    
    Khi đó, đối với tổng $g$, ta có
    
    $$
    \begin{aligned}
    g(a,b,c,n)&=\sum_{i=0}^ni\left\lfloor \frac{ai+b}{c} \right\rfloor\\
    &=\sum_{i=0}^n \sum_{j=0}^{m-1}i
    \left[j<\left\lfloor\frac{ai+b}{c}\right\rfloor\right] \\
    &=\sum_{j=0}^{m-1}\sum_{i=0}^n i\left[i>\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor \right]\\
    &=\sum_{j=0}^{m-1}\dfrac{1}{2}\left(\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor+n+1\right)\left(n-\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor\right)\\
    &=\dfrac{1}{2}mn(n+1) - \dfrac{1}{2}\sum_{j=0}^{m-1}\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor - \dfrac{1}{2}\sum_{j=0}^{m-1}\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor^2\\
    &=\dfrac{1}{2}mn(n+1) - \dfrac{1}{2}f(c,c-b-1,a,m-1) - \dfrac{1}{2}h(c,c-b-1,a,m-1).
    \end{aligned}
    $$
    
    Đối với tổng $h$, ta có
    
    $$
    \begin{aligned}
    h(a,b,c,n)&=\sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor^2\\
    &=\sum_{i=0}^n\sum_{j=0}^{m-1}(2j+1)\left[j<\left\lfloor\frac{ai+b}{c}\right\rfloor\right]\\
    &=\sum_{j=0}^{m-1}\sum_{i=0}^n(2j+1)\left[i>\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor \right]\\
    &=\sum_{j=0}^{m-1}(2j+1)\left(n-\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor\right)\\
    &=nm^2 - \sum_{j=0}^{m-1}\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor - 2\sum_{j=0}^{m-1}j\left\lfloor\frac{cj+c-b-1}{a}\right\rfloor\\
    &=nm^2 - f(c,c-b-1,a,m-1) - 2g(c,c-b-1,a,m-1).
    \end{aligned}
    $$
    
    Nhìn từ góc độ trực quan hình học, các tổng phi tuyến này tương đương với việc gán cho mỗi điểm $(i,j)$ trong miền một trọng số $w(i,j)$ tương ứng. Ngoài các trọng số này ra, phần tính toán còn lại hoàn toàn giống nhau. Về cách chọn trọng số, tổng quát ta có
    
    $$
    \sum_{i=0}^ni^r\left\lfloor \frac{ai+b}{c} \right\rfloor^s = \sum_{i=0}^n\sum_{j=0}^{m-1} i^r\left((j+1)^s-j^s\right)\left[j<\left\lfloor\frac{ai+b}{c}\right\rfloor\right].
    $$
    
    Một đặc điểm khác của bài toán này là $g$ và $h$ đan xen lẫn nhau khi tính đệ quy. Do đó, cần tính đệ quy đồng thời bộ ba $(f,g,h)$.
    
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-1.cpp"
    ```

???+ example "[\[清华集训 2014\] Sum](https://www.luogu.com.cn/problem/P5172)"
    Nhiều truy vấn. Cho các số nguyên dương $n$ và $r$, tính
    
    $$
    \sum_{d=1}^n(-1)^{\lfloor d\sqrt{r}\rfloor}.
    $$

??? note "Lời giải 1"
    Nếu $r$ là số chính phương, thì khi $\sqrt{r}$ chẵn, tổng bằng $n$; ngược lại, tổng thay đổi luân phiên giữa $0$ và $-1$ tùy theo tính chẵn lẻ của $n$. Dưới đây xét trường hợp $r$ không phải là số chính phương.
    
    Để áp dụng thuật toán tựa Euclid, trước hết đưa tổng về dạng quen thuộc:
    
    $$
    \begin{aligned}
    \sum_{d=1}^n(-1)^{\lfloor d\sqrt{r}\rfloor} &= \sum_{d=1}^n\left(1 - 2(\lfloor d\sqrt{r}\rfloor\bmod 2)\right)\\
    &= n - 2\sum_{d=1}^n\left(\lfloor d\sqrt{r}\rfloor - 2\left\lfloor\dfrac{\lfloor d\sqrt{r}\rfloor}{2}\right\rfloor\right) \\
    &= n - 2\sum_{d=1}^n\lfloor d\sqrt{r}\rfloor + 4 \sum_{d=1}^n\left\lfloor\dfrac{d\sqrt{r}}{2}\right\rfloor\\
    &= n - 2f(1,0,1,n) + 4f(1,0,2,n).
    \end{aligned}
    $$
    
    Trong đó, hàm $f$ có dạng
    
    $$
    f(a,b,c,n) = \sum_{i=1}^n\left\lfloor\dfrac{a\sqrt{r}+b}{c}i\right\rfloor.
    $$
    
    Khác với thuật toán trong phần nội dung chính, hệ số góc ở đây không còn là số hữu tỉ. Đặt hệ số góc
    
    $$
    k = \dfrac{a\sqrt{r}+b}{c}.
    $$
    
    Ta cũng chia làm hai trường hợp để xét. Nếu $k\ge 1$, thì
    
    $$
    \begin{aligned}
    f(a,b,c,n) &= \sum_{i=1}^n \lfloor ki\rfloor = \sum_{i=1}^n \lfloor(k-\lfloor k\rfloor)i\rfloor + \lfloor k\rfloor \sum_{i=1}^ni\\
    &= \lfloor k\rfloor\dfrac{n(n+1)}{2} + f(a,b-c\lfloor k\rfloor,c,n).
    \end{aligned}
    $$
    
    Bài toán được đưa về trường hợp hệ số góc nhỏ hơn $1$. Nếu $k<1$, đặt $m=\lfloor nk\rfloor$, ta có
    
    $$
    \begin{aligned}
    f(a,b,c,n) &= \sum_{i=1}^n \lfloor ki\rfloor = \sum_{i=1}^n\sum_{j=1}^m[j\le\lfloor ki\rfloor]\\
    &= \sum_{j=1}^m\sum_{i=1}^n[i>\lfloor k^{-1}j\rfloor] = nm - \sum_{j=1}^m\sum_{i=1}^n[i\le\lfloor k^{-1}j\rfloor].
    \end{aligned}
    $$
    
    Trong phép biến đổi ở đây, điều kiện hoán đổi $i$ và $j$ đơn giản hơn trường hợp trong phần nội dung chính, vì trên đường thẳng $y=kx$ không có điểm nguyên nào ngoài gốc tọa độ. Điểm mấu chốt là viết lại tổng sau khi hoán đổi về dạng $f(a,b,c,n)$, điều này tương đương với việc tìm $a',b',c'$ thỏa mãn
    
    $$
    k^{-1} = \dfrac{a'\sqrt{r}+b'}{c'}.
    $$
    
    Điều này không khó, chỉ cần trục căn thức ở mẫu là có thể thu được
    
    $$
    k^{-1} = \dfrac{c}{a\sqrt{r}+b} = \dfrac{ca\sqrt{r}-cb}{a^2r-b^2}.
    $$
    
    Do đó, ta có
    
    $$
    a'=ca,~b'=-cb,~c'=a^2r-b^2.
    $$
    
    Điều này chứng tỏ
    
    $$
    f(a,b,c,n) = nm - f(ca,-cb,a^2r-b^2,m).
    $$
    
    Để tránh tràn số nguyên, mỗi lần cần chia cả $a,b,c$ cho ước chung lớn nhất của chúng. Vì quá trình tính toán này hoàn toàn giống với quá trình tính liên phân số của $k$, nên theo [lý thuyết liên phân số](./continued-fraction.md#số-vô-tỷ-bậc-hai), chỉ cần đảm bảo $\gcd(a,b,c)=1$ thì chúng chắc chắn nằm trong phạm vi kiểu số nguyên trong suốt quá trình tính. Ngoài ra, mặc dù $(a,b,c,n)$ không bị tràn, nhưng với giới hạn dữ liệu của bài này, $f(a,b,c,n)$ có thể vượt quá phạm vi số nguyên $64$-bit; cứ để tràn số tự nhiên là được, không cần xử lý thêm, vì kết quả cuối cùng chắc chắn nằm trong đoạn $[-n,n]$.
    
    Mặc dù hệ số góc không bao giờ bằng $0$, độ phức tạp của thuật toán vẫn là $O(\log n)$, điều này dễ dàng thấy từ lập luận về độ phức tạp của thuật toán ở trên.
    
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-2.cpp"
    ```

???+ example "[Fraction](https://www.luogu.com.cn/problem/P5179)"
    Cho các số nguyên dương $a,b,c,d$, tìm phân số tối giản $p/q$ thỏa mãn $a/b<p/q<c/d$ sao cho $(q,p)$ có thứ tự từ điển nhỏ nhất.

??? note "Lời giải"
    Bài toán này cũng là một ứng dụng kinh điển của [cây Stern–Brocot](./stern-brocot.md), lời giải liên quan có thể xem [tại đây](./continued-fraction.md#cây-của-liên-phân-số). Vì nó chỉ phụ thuộc vào cấu trúc đệ quy của phân số, nên cũng có thể giải bằng phương pháp tương tự thuật toán Euclid, do đó cũng có thể xem như một ứng dụng của thuật toán tựa Euclid.
    
    Nếu giữa $a/b$ và $c/d$ (không tính hai đầu mút) tồn tại ít nhất một số tự nhiên, có thể lấy ngay $(q,p)=(1,\lfloor a/b\rfloor+1)$. Ngược lại, chắc chắn có
    
    $$
    \left\lfloor\dfrac{a}{b}\right\rfloor \le \dfrac{a}{b} <\dfrac{p}{q} <\dfrac{c}{d}\le\left\lfloor\dfrac{a}{b}\right\rfloor+1.
    $$
    
    Từ bất đẳng thức này có thể thấy phần nguyên của $p/q$ được xác định là $\lfloor a/b\rfloor$; trực tiếp khử phần nguyên này đi rồi lấy nghịch đảo toàn bộ để xác định phần lẻ của nó. Đây chính là [phương pháp cơ bản](./continued-fraction.md#cách-tìm-biểu-diễn-liên-phân-số) để xác định liên phân số của $p/q$. Nếu đáp án cuối cùng là $p/q$, thì độ phức tạp thời gian của thuật toán là $O(\log\min\{p,q\})$.
    
    Ở đây có một chi tiết nhỏ cần lưu ý: liệu phân số có thứ tự từ điển nhỏ nhất thu được sau khi lấy nghịch đảo có đúng là phân số có thứ tự từ điển nhỏ nhất trước khi lấy nghịch đảo hay không. Nói cách khác, trong số các phân số $p/q$ thỏa mãn $a/b<p/q<c/d$, phân số có $(q,p)$ nhỏ nhất theo thứ tự từ điển có đồng thời là phân số có $(p,q)$ nhỏ nhất theo thứ tự từ điển hay không. Giả sử ngược lại, gọi $p/q$ là phân số có $(q,p)$ nhỏ nhất theo thứ tự từ điển, nhưng $r/s\neq p/q$ mới là phân số có $(r,s)$ nhỏ nhất theo thứ tự từ điển. Khi đó chắc chắn có $r<p$ và $q<s$. Nhưng điều này dẫn đến
    
    $$
    \dfrac{a}{b} < \dfrac{r}{s} < \dfrac{r}{q} < \dfrac{p}{q} < \dfrac{c}{d}.
    $$
    
    Do đó, $r/q$ dù xét theo thứ tự từ điển nào cũng đều nhỏ hơn hẳn nghiệm hiện tại. Điều này mâu thuẫn với giả thiết. Vậy thuật toán trên là đúng.
    
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-3.cpp"
    ```

## Thuật toán Euclid vạn năng

Cách suy luận của thuật toán tựa Euclid ở mục trước thường khá rườm rà, hơn nữa các tổng giải được chủ yếu là những tổng có thể quy về bài toán đếm điểm nguyên (có trọng số) dưới đường thẳng. Mục này trình bày một phương pháp tổng quát hơn, trừu tượng hóa sâu hơn quá trình trên để giải quyết được nhiều bài toán hơn. Vì vậy, phương pháp này còn được gọi là thuật toán Euclid vạn năng (Universal Euclidean algorithm). Nó cũng sử dụng cấu trúc đệ quy của phân số để giải bài toán, nhưng hướng rút gọn bài toán có phần khác với thuật toán tựa Euclid.

Vẫn xét bài toán tính tổng kinh điển nhất:

$$
f(a,b,c,n)=\sum_{i=1}^n\left\lfloor \frac{ai+b}{c} \right\rfloor,
$$

trong đó $a,b,c,n$ đều là các số nguyên dương.

### Biến đổi bài toán

Xét đoạn thẳng có tham số $(a,b,c,n)$ là

$$
y = \frac{ax+b}{c},~0< x\le n.
$$

Đối với đoạn thẳng này, ta có thể định nghĩa một string $S$ gồm các ký tự $U$ và $R$, còn gọi là **dãy thao tác**, theo cách sau:

-   String gồm đúng $n$ ký tự $R$ và $m=\lfloor(an+b)/c\rfloor$ ký tự $U$;
-   Số lượng ký tự $U$ đứng trước ký tự $R$ thứ $i$ đúng bằng $\lfloor(ai+b)/c\rfloor$, với $i=1,\cdots,n$.

Nhìn từ trực quan hình học, điều này đại khái tương đương với việc bắt đầu từ gốc tọa độ, mỗi lần đi qua một đường lưới dọc sang phải thì viết một ký tự $R$, mỗi lần đi qua một đường lưới ngang lên trên thì viết một ký tự $U$. Như minh họa trong hình dưới đây:

![](./images/euclidean-universal.svg)

Tất nhiên, định nghĩa như vậy cần xét thêm một loạt các trường hợp đặc biệt:

-   Khi đi qua điểm nguyên (tức là đồng thời cắt đường ngang lên trên và đường dọc sang phải), cần viết $U$ trước rồi mới viết $R$;
-   Ở đầu string, ngoài số lần cắt đường lưới ngang lên trên trong khoảng $(0,1]$, cần bổ sung thêm $\lfloor b/c\rfloor$ ký tự $U$;
-   Ở cuối string, không được có thêm ký tự $U$ dư thừa.

Nếu có chỗ nào chưa rõ trong mô tả trực quan hình học, có thể tham khảo định nghĩa bằng phương pháp đại số ở trên để hỗ trợ hiểu bài. Mô tả trực quan hình học sẽ giúp ích cho việc hiểu quá trình hoạt động của thuật toán ở phần sau.

Ý tưởng cơ bản của thuật toán Euclid vạn năng là coi cả $U$ và $R$ trong dãy thao tác là các phần tử trong một [vị nhóm (monoid)](../algebra/basic.md#nhóm), xem toàn bộ dãy thao tác như tích của các phần tử trong vị nhóm đó, và đáp án cuối cùng của bài toán sẽ liên quan đến tích này.

Chẳng hạn, trong bài toán này, có thể định nghĩa vector trạng thái $v = (1,y,\sum y)$, biểu thị trạng thái hiện tại sau khi bắt đầu từ gốc tọa độ và trải qua một số lần cắt đường lưới lên trên và sang phải. Trong đó, thành phần thứ nhất là hằng số, thành phần thứ hai là tung độ $y$, và thành phần thứ ba là tổng cần tìm. Ban đầu, ta có $v=(1,0,0)$. Mỗi lần cắt đường lưới lên trên, tung độ tăng thêm $1$, tức là tương đương với việc nhân bên phải vector trạng thái với ma trận

$$
U = \begin{pmatrix}1 & 1 & 0 \\ 0 & 1 & 0 \\ 0 & 0 & 1\end{pmatrix}.
$$

Mỗi lần cắt đường lưới sang phải, tổng được cộng thêm tung độ một lần, tức là tương đương với việc nhân bên phải vector trạng thái với ma trận

$$
R = \begin{pmatrix}1 & 0 & 0 \\ 0 & 1 & 1 \\ 0 & 0 & 1\end{pmatrix}.
$$

Do đó, trạng thái cuối cùng chính là tích $(1,0,0)S$, trong đó $S$ được hiểu là tích của các ma trận trên. Đáp án cần tìm chính là thành phần thứ ba của trạng thái cuối cùng.

Ngoài cách định nghĩa các phần tử trong vị nhóm là ma trận, ta cũng có thể định nghĩa chúng là phần đóng góp của một đoạn dãy thao tác đối với kết quả cuối cùng, rồi định nghĩa tích của các thao tác là phép gộp phần đóng góp của hai đoạn dãy thao tác.

Trong bài toán này, có thể định nghĩa phần đóng góp của mỗi đoạn dãy thao tác là $(x,y,\sum y)$. Để giải thích chặt chẽ các ký hiệu này, có thể xem các thành phần đó như là các hàm của dãy thao tác, tức là đối với dãy thao tác $S$, đóng góp của nó có thể viết là $(x(S),y(S),(\sum y)(S))$. Trong đó, $x(S)$ và $y(S)$ lần lượt tương ứng với số lượng ký tự $R$ và $U$ trong dãy thao tác $S$, tức là số lần đoạn thẳng cắt sang phải và cắt lên trên các đường lưới. Ký hiệu tổng ở thành phần cuối cùng, một cách tổng quát, được định nghĩa như sau: đối với hàm $f(S)$ trên dãy thao tác, có thể định nghĩa $(\sum f)(S)$, hay viết gọn là $\sum_S f$, bằng biểu thức dưới đây:

$$
\sum_S f := \sum\{f(S_{[1,r]}):S_r=R\}.
$$

Trong đó, $S_r$ là ký tự thứ $r$ trong $S$, và $S_{[1,r]}$ là tiền tố gồm $r$ ký tự đầu tiên trong $S$. Nói cách khác, ký hiệu này biểu thị tổng trên tất cả các tiền tố kết thúc bằng $R$ của dãy thao tác $S$. Ví dụ, ta có

$$
\sum_S 1 = x,~ \sum_S x = \dfrac{1}{2}x(x+1).
$$

Một ví dụ khác, $\sum y$ chính là tổng số lần cắt đường lưới lên trên trước đó tại mỗi thời điểm cắt đường lưới sang phải trong dãy thao tác. Đối với toàn bộ dãy thao tác, giá trị của $y$ tại tất cả các tiền tố kết thúc bằng $R$ chính là toàn bộ các giá trị $\lfloor(ai+b)/c\rfloor$ tại $i=1,\cdots,n$. Do đó, $\sum y$ tính cho toàn bộ dãy thao tác chính là đại lượng cuối cùng cần tìm của bài toán này.

Hai thao tác lần lượt là $U=(0,1,0)$ và $R=(1,0,0)$. Tiếp theo, có thể định nghĩa tích của hai phần tử $(x_1,y_1,s_1)$ và $(x_2,y_2,s_2)$ là

$$
(x_1,y_1,s_1)\cdot (x_2,y_2,s_2) = (x_1+x_2,y_1+y_2,s_1+s_2+x_2y_1).
$$

Trong đó, kết quả gộp đóng góp ở thành phần cuối cùng có thể thu được qua phép tính sau:

$$
\sum_{S_1+S_2}y = \sum_{S_1}y + \sum_{S_2}(y+y_1) = \sum_{S_1}y + \sum_{S_2}y + y_1\sum_{S_2}1 = s_1+s_2+x_2y_1.
$$

Dễ dàng kiểm chứng phép nhân này có tính kết hợp, và phần tử đơn vị là $(0,0,0)$, nên các phần tử này tạo thành một vị nhóm dưới phép nhân đó. Đáp án cần tìm chính là thành phần thứ ba của tích.

Cả hai cách đều cho kết quả đúng. Tuy nhiên, vì cách dùng ma trận lưu giữ nhiều thông tin dư thừa nên hằng số của phép nhân ma trận khá lớn; do đó cách thứ hai thực dụng hơn khi giải quyết các bài toán thực tế.

### Quy trình thuật toán

Khác với việc rút gọn toàn cục của thuật toán tựa Euclid, cách rút gọn bài toán của thuật toán Euclid vạn năng là gộp các thao tác này theo từng nhóm. Ký hiệu tích các thao tác tương ứng với string là

$$
F(a,b,c,n,U,R).
$$

Quá trình rút gọn cụ thể như sau:

-   Khi $b\ge c$, ở đầu dãy thao tác có $\lfloor b/c\rfloor$ ký tự $U$; tính trực tiếp tích của chúng và loại bỏ các ký tự $U$ này khỏi dãy thao tác. Lúc này, số lượng ký tự $U$ đứng trước ký tự $R$ thứ $i$ bằng

    $$
    \left\lfloor\dfrac{ai+b}{c}\right\rfloor - \left\lfloor\dfrac{b}{c}\right\rfloor = \left\lfloor\dfrac{ai+(b\bmod c)}{c}\right\rfloor.
    $$

    Do đó, điều này tương đương với việc đổi tham số đoạn thẳng từ $(a,b,c,n)$ thành $(a,b\bmod c,c,n)$. Vậy với trường hợp này, ta có

    $$
    F(a,b,c,n,U,R) = U^{\lfloor b/c\rfloor}F(a,b\bmod c,c,n,U,R).
    $$

-   Khi $a\ge c$, phía trước mỗi ký tự $R$ trong dãy thao tác đều có ít nhất $\lfloor a/c\rfloor$ ký tự $U$, có thể gộp chúng vào $R$. Nói cách khác, có thể thay $R$ bằng $U^{\lfloor a/c\rfloor}R$. Trong string sau khi gộp, số lượng ký tự $U$ đứng trước ký tự $R$ thứ $i$ bằng

    $$
    \left\lfloor\dfrac{ai+b}{c}\right\rfloor - \left\lfloor\dfrac{a}{c}\right\rfloor i = \left\lfloor\dfrac{(a\bmod c)i+b}{c}\right\rfloor.
    $$

    Do đó, điều này tương đương với việc đổi tham số đoạn thẳng từ $(a,b,c,n)$ thành $(a\bmod c,b,c,n)$. Vậy với trường hợp này, ta có

    $$
    F(a,b,c,n,U,R) = F(a\bmod c,b,c,n,U,U^{\lfloor a/c\rfloor}R).
    $$

-   Với trường hợp còn lại, cần lật trục hoành và trục tung, về cơ bản là hoán đổi $U$ và $R$, chỉ cần tính toán cẩn thận tham số của đoạn thẳng sau khi lật. Kết hợp với định nghĩa dãy thao tác, cần xác định các hệ số $(a',b',c',n')$ sao cho trong dãy thao tác trước khi biến đổi, số lượng ký tự $R$ đứng trước ký tự $U$ thứ $j$ đúng bằng $\lfloor(a'j+b')/c'\rfloor$ và có tổng cộng $n'$ ký tự $U$. Theo định nghĩa, ta có

    $$
    n'=\left\lfloor\dfrac{an+b}{c}\right\rfloor = m,
    $$

    còn số lượng ký tự $R$ đứng trước ký tự $U$ thứ $j$ đúng bằng giá trị $i$ lớn nhất sao cho

    $$
    \begin{aligned}
    \left\lfloor\dfrac{ai+b}{c}\right\rfloor < j 
    &\iff \dfrac{ai+b}{c} < j \iff i < \dfrac{cj-b}{a} \\
    &\iff i < \left\lceil\dfrac{cj-b}{a}\right\rceil = \left\lfloor\dfrac{cj-b - 1}{a}\right\rfloor + 1.
    \end{aligned}
    $$

    Do đó, $i = \lfloor(cj-b-1)/a\rfloor$. Quá trình suy luận này tương tự như cách suy luận của thuật toán tựa Euclid ở trên, cũng sử dụng các tính chất của hàm làm tròn lên và làm tròn xuống.

    Có hai chi tiết cần xử lý:

    -   Số hạng tung độ gốc $-(b+1)/a$ là số âm. Lưu ý rằng nếu tịnh tiến đoạn thẳng sang trái một đơn vị, có thể làm cho số hạng tung độ gốc trở lại không âm, vì luôn có $(c-b-1)/a\ge 0$. Do đó, có thể tách đoạn đầu tiên $R^{\lfloor(c-b-1)/a\rfloor}U$ trước khi hoán đổi ra ngoài, và chỉ hoán đổi $U$ và $R$ trong phần dãy thao tác còn lại;
    -   Sau khi hoán đổi $U$ và $R$, ở cuối dãy sẽ xuất hiện các ký tự $U$ dư thừa. Do đó, trước khi hoán đổi $U$ và $R$, cần tách đoạn $R$ ở cuối ra trước, chỉ hoán đổi $U$ và $R$ trong phần dãy thao tác còn lại. Số lượng ký tự $R$ ở đoạn cuối này là $n-\lfloor(cm-b-1)/a\rfloor$.

    Sau khi bỏ đi một số ký tự ở hai đầu, số lượng ký tự $R$ đứng trước ký tự $U$ thứ $j$ trở thành:

    $$
    \left\lfloor\dfrac{c(j+1)-b-1}{a}\right\rfloor - \left\lfloor\dfrac{c-b-1}{a}\right\rfloor = \left\lfloor\dfrac{cj+(c-b-1)\bmod a}{a}\right\rfloor.
    $$

    Nhắc lại rằng số lượng ký tự $U$ trong dãy trước khi hoán đổi là $m = \lfloor(an+b)/c\rfloor$. Mà thao tác dịch trái một đơn vị ở trên đòi hỏi trước khi hoán đổi phải tồn tại ít nhất một ký tự $U$, tức là $m>0$. Dựa vào điều kiện này, ta có thể chia thành hai trường hợp:

    -   Với trường hợp $m>0$, sau khi xử lý hai điểm trên, dãy thao tác đã hoán đổi $U$ và $R$ chính là dãy hợp lệ tương ứng với đoạn thẳng có tham số $(c,(c-b-1)\bmod a,a,m-1)$. Vậy ta có

        $$
        F(a,b,c,n,U,R) = R^{\lfloor(c-b-1)/a\rfloor}UF(c,(c-b-1)\bmod a,a,m-1,R,U)R^{n-\lfloor(cm-b-1)/a\rfloor}.
        $$

    -   Đặc biệt, với trường hợp $m=0$, dãy thao tác trước khi hoán đổi chỉ chứa $n$ ký tự $R$, không cần hoán đổi, có thể trả về trực tiếp:

        $$
        F(a,b,c,n,U,R) = R^n.
        $$

        Khác với thuật toán tựa Euclid, trường hợp đặc biệt này của thuật toán Euclid vạn năng cần được xử lý riêng, nếu không sẽ không thể tính đúng do liên quan đến lũy thừa bậc âm.

Dựa vào các phân tích trên, bài toán có thể được giải quyết một cách đệ quy.

Giả sử độ phức tạp thời gian của một phép nhân hai phần tử trong vị nhóm là $O(1)$. Khi đó, nếu việc tính lũy thừa của các phần tử trong quá trình tính toán đều sử dụng [lũy thừa nhị phân](../binary-exponentiation.md), thì độ phức tạp cuối cùng của thuật toán là $O(\log\max\{a,c\}+\log(b/c))$[^complexity].

??? note "Giải thích về độ phức tạp"
    So với thuật toán (tựa) Euclid, thuật toán Euclid vạn năng chỉ có thêm bước tính lũy thừa nhị phân. Độ phức tạp của phần tính toán còn lại tương đương với thuật toán tựa Euclid, đã được chứng minh là $O(\log\min\{a,c,n\})$. Bây giờ, cần tính tổng độ phức tạp của các phép lũy thừa nhị phân này.
    
    Ngoại trừ vòng lặp đầu tiên, các vòng lặp đều có $b<c$, do đó mỗi vòng lặp đều liên quan đến ba lần tính lũy thừa nhị phân, tổng độ phức tạp là:
    
    $$
    O\left(\log\left\lfloor\dfrac{a}{c}\right\rfloor+\log\left\lfloor\dfrac{c-b_1-1}{a_1}\right\rfloor+\log\left(n-\left\lfloor\dfrac{cm-b_1-1}{a_1}\right\rfloor\right)\right),
    $$
    
    trong đó $a_1=a\bmod c$, $b_1=b\bmod c$ và $m=\lfloor(a_1n+b_1)/c\rfloor$. Đối với hai số hạng sau, ta lần lượt có đánh giá:
    
    $$
    \begin{aligned}
    \dfrac{c-b_1-1}{a_1} &\le \dfrac{c}{a_1},\\
    n-\left\lfloor\dfrac{cm-b_1-1}{a_1}\right\rfloor &\le n - \dfrac{cm-b_1-1}{a_1} + 1 \\
    &\le n - \dfrac{c((a_1n+b_1)/c-1)-b_1-1}{a_1} +1 \\
    &= \dfrac{c+1}{a_1}+1.
    \end{aligned}
    $$
    
    Do đó, độ phức tạp của hai số hạng này đều là $O(\log(c/a_1))$.
    
    Trong mỗi vòng lặp, tham số của đoạn thẳng biến đổi từ $(a,\cdot,c,\cdot)$ thành $(c,\cdot,a\bmod c,\cdot)$, và tổng độ phức tạp thời gian của vòng đó là
    
    $$
    O\left(\log\dfrac{a}{c}+\log\dfrac{c}{a\bmod c}\right).
    $$
    
    Đối với toàn bộ các vòng đệ quy, các số hạng này có thể triệt tiêu nhau dạng tổng sai phân (telescoping), do đó tổng độ phức tạp cuối cùng là $O(\log a+\log c)=O(\log\max\{a,c\})$.
    
    Cuối cùng, cộng thêm độ phức tạp $O(\log(b/c))$ của phép lũy thừa nhị phân $U^{\lfloor b/c\rfloor}$ ở vòng lặp đầu tiên, ta thu được tổng độ phức tạp là $O(\log\max\{a,c\}+\log(b/c))$.

Quy trình của thuật toán Euclid vạn năng có thể viết thành một khuôn mẫu (template) thống nhất; khi xử lý bài toán cụ thể chỉ cần thay đổi phần cài đặt của kiểu template `T` là được.

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-4.cpp:euclidean"
    ```

Sử dụng thuật toán Euclid vạn năng có thể thu được cài đặt cho bài mẫu như sau:

??? example "Cài đặt bài mẫu ([Library Checker - Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear))"
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-4.cpp:full-text"
    ```

### Bài tập ví dụ

???+ example "[【Mẫu】Thuật toán tựa Euclid](https://www.luogu.com.cn/problem/P5170)"
    Nhiều truy vấn. Cho các số nguyên dương $a,b,c,n$, tính
    
    $$
    \begin{aligned}
    f(a,b,c,n) &= \sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor,\\
    g(a,b,c,n) &= \sum_{i=0}^ni\left\lfloor \frac{ai+b}{c} \right\rfloor,\\
    h(a,b,c,n) &= \sum_{i=0}^n\left\lfloor \frac{ai+b}{c} \right\rfloor^2.
    \end{aligned}
    $$

??? note "Lời giải 2"
    Để áp dụng khuôn mẫu của thuật toán Euclid vạn năng, trước hết tách riêng số hạng $i=0$ ra để xét riêng. Đối với phần còn lại, có thể coi như tính lần lượt $\sum y,\sum xy,\sum y^2$ trên đoạn thẳng có tham số $(a,b,c,n)$. Như đã trình bày ở phần nội dung chính, có hai cách để chuyển đổi dãy thao tác thành phần tử của vị nhóm.
    
    **Nhân ma trận**: Vector trạng thái được định nghĩa là $(1,x,y,xy,y^2,\sum y,\sum xy,\sum y^2)$. Trạng thái ban đầu là $(1,0,0,0,0,0,0,0)$, hai thao tác lần lượt là
    
    $$
    U =
    \begin{pmatrix}
    1 & 0 & 1 & 0 & 1 & 0 & 0 & 0 \\
    0 & 1 & 0 & 1 & 0 & 0 & 0 & 0 \\
    0 & 0 & 1 & 0 & 2 & 0 & 0 & 0 \\
    0 & 0 & 0 & 1 & 0 & 0 & 0 & 0 \\
    0 & 0 & 0 & 0 & 1 & 0 & 0 & 0 \\
    0 & 0 & 0 & 0 & 0 & 1 & 0 & 0 \\
    0 & 0 & 0 & 0 & 0 & 0 & 1 & 0 \\
    0 & 0 & 0 & 0 & 0 & 0 & 0 & 1 
    \end{pmatrix},~
    R = 
    \begin{pmatrix}
    1 & 1 & 0 & 0 & 0 & 0 & 0 & 0 \\
    0 & 1 & 0 & 0 & 0 & 0 & 0 & 0 \\
    0 & 0 & 1 & 1 & 0 & 1 & 1 & 0 \\
    0 & 0 & 0 & 1 & 0 & 0 & 1 & 0 \\
    0 & 0 & 0 & 0 & 1 & 0 & 0 & 1 \\
    0 & 0 & 0 & 0 & 0 & 1 & 0 & 0 \\
    0 & 0 & 0 & 0 & 0 & 0 & 1 & 0 \\
    0 & 0 & 0 & 0 & 0 & 0 & 0 & 1 
    \end{pmatrix}.
    $$
    
    Đáp án cuối cùng là ba thành phần cuối cùng của vector thu được khi nhân bên phải trạng thái ban đầu với tích của các ma trận thao tác này.
    
    Cách làm này có hằng số rất lớn nên không thể vượt qua bài tập này, ở đây chỉ đưa ra chi tiết nhằm hỗ trợ việc hiểu bản chất.
    
    **Gộp đóng góp**: Đóng góp của một đoạn dãy thao tác được định nghĩa là $(x,y,\sum y,\sum xy,\sum y^2)$. Hai thao tác lần lượt là
    
    $$
    U = (0,1,0,0,0),~ R = (1,0,0,0,0).
    $$
    
    Khi gộp đóng góp, ta có
    
    $$
    \begin{aligned}
    \sum_{S_1+S_2} y 
    &= \sum_{S_1}y + \sum_{S_2}(y+y_1) = \sum_{S_1}y + \sum_{S_2}y + x_2y_1,\\
    \sum_{S_1+S_2} xy
    &= \sum_{S_1}xy + \sum_{S_2}(x+x_1)(y+y_1) \\
    &= \sum_{S_1}xy + \sum_{S_2}xy + x_1\sum_{S_2}y + y_1\sum_{S_2}x + x_1y_1\sum_{S_2}1\\
    &= \sum_{S_1}xy + \sum_{S_2}xy + x_1\sum_{S_2}y + \dfrac{1}{2}x_2(x_2+1)y_1 + x_1x_2y_1,\\
    \sum_{S_1+S_2}y^2
    &= \sum_{S_1}y^2 + \sum_{S_2}(y+y_1)^2 \\
    &= \sum_{S_1}y^2 + \sum_{S_2}y^2 + 2y_1\sum_{S_2}y + y_1^2\sum_{S_2}1  \\
    &= \sum_{S_1}y^2 + \sum_{S_2}y^2 + 2y_1\sum_{S_2}y + x_2y_1^2.
    \end{aligned}
    $$
    
    Điều này cho thấy cần định nghĩa phép nhân các thao tác là
    
    $$
    \begin{aligned}
    &(x_1,y_1,s_1,t_1,u_1)\cdot(x_2,y_2,s_2,t_2,u_2)\\
    &= (x_1+x_2,y_1+y_2,s_1+s_2+x_2y_1,\\
    &\qquad t_1+t_2+x_1s_2+(1/2)x_2(x_2+1)y_1+x_1x_2y_1,\\
    &\qquad u_1+u_2+2y_1s_2+x_2y_1^2).
    \end{aligned}
    $$
    
    Mặc dù việc kiểm chứng trực tiếp khá rườm rà, nhưng vector đóng góp định nghĩa như trên thực sự tạo thành một vị nhóm dưới phép nhân này, với phần tử đơn vị là $(0,0,0,0,0)$.
    
    Đối với trường hợp tổng quát, ta có
    
    $$
    \begin{aligned}
    \sum_{S_1+S_2}x^ry^s &= \sum_{S_1}x^ry^s + \sum_{S_2}(x+x_1)^r(y+y_1)^s \\
    &= \sum_{S_1}x^ry^s + \sum_{i=0}^r\sum_{j=0}^s\binom{r}{i}\binom{s}{j}x_1^{r-i}y_1^{s-j}\sum_{S_2}x^iy^j.
    \end{aligned}
    $$
    
    Chỉ cần duy trì đầy đủ đóng góp của tất cả các bậc thấp hơn, ta có thể tính được tổng trong trường hợp tổng quát.
    
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-5.cpp"
    ```

???+ example "[\[清华集训 2014\] Sum](https://www.luogu.com.cn/problem/P5172)"
    Nhiều truy vấn. Cho các số nguyên dương $n$ và $r$, tính
    
    $$
    \sum_{d=1}^n(-1)^{\lfloor d\sqrt{r}\rfloor}.
    $$

??? note "Lời giải 2"
    Trước hết, xử lý riêng trường hợp $r$ là số chính phương, hoàn toàn giống với phần trước nên lược bỏ. Ở đây chỉ xét trường hợp $r$ không phải là số chính phương.
    
    Có nhiều cách áp dụng thuật toán Euclid vạn năng cho bài toán này. Chẳng hạn, có thể định nghĩa một phép biến đổi tuyến tính cho mỗi thao tác:
    
    $$
    U(x) = -x,~ R(x) = x + 1.
    $$
    
    Phép nhân các thao tác được định nghĩa là phép hợp thành của các biến đổi tuyến tính. Khi đó, đáp án cuối cùng chính là giá trị tại $x=0$ của hàm thu được bằng cách hợp thành các phép biến đổi tương ứng với dãy thao tác.
    
    Cũng có thể định nghĩa đóng góp cho mỗi đoạn dãy thao tác. Đóng góp có thể được định nghĩa là $((-1)^y,\sum(-1)^y)$. Khi đó, hai thao tác lần lượt lấy là
    
    $$
    U = (-1,0),~ R = (1,1).
    $$
    
    Phép gộp đóng góp được định nghĩa là
    
    $$
    (u_1,v_1)\cdot(u_2,v_2) = (u_1u_2,v_1+u_1v_2).
    $$
    
    Dễ dàng kiểm chứng rằng dưới phép nhân này, tất cả các thao tác tạo thành một vị nhóm với phần tử đơn vị là $(1,0)$. Đáp án cuối cùng chính là thành phần thứ hai của tích tất cả các phần tử.
    
    Hai phương pháp này là nhất quán với nhau, bởi vì nếu viết phép biến đổi tuyến tính dưới dạng $f(x)=ux+v$, thì sự thay đổi hệ số tương ứng với phép hợp thành biến đổi tuyến tính chính xác là phép nhân thao tác ở trên. Nói cách khác, hai vị nhóm này đẳng cấu với nhau.
    
    Trong bài toán này, tham số của đoạn thẳng là $(k,n)$, trong đó $k\in\mathbf R$ là hệ số góc của đường thẳng. Đặt tích tương ứng với dãy thao tác là $F(k,n,U,R)$. Khi đó, ta có thuật toán đệ quy sau:
    
    -   Nếu $k\ge 1$, thì phía trước mỗi $R$ trong dãy thao tác đều có ít nhất $\lfloor k\rfloor$ ký tự $U$, nên ta có
    
        $$
        F(k,n,U,R) = F(k-\lfloor k\rfloor,n,U,U^{\lfloor k\rfloor} R).
        $$
    -   Nếu $k<1$, thì hoán đổi $U$ và $R$ trong dãy thao tác, và bỏ đi các ký tự $U$ ở cuối (tức là các $R$ trước khi hoán đổi), khi đó, đặt $m=\lfloor kn\rfloor$, ta có
    
        $$
        F(k,n,U,R) = F(k^{-1},m,R,U)R^{n-\lfloor k^{-1}m\rfloor}.
        $$
    
    Trong thuật toán, quá trình lặp của $k$ thực chất chính là đang tìm khai triển liên phân số của $\sqrt{r}$. Để làm điều này, có thể áp dụng [thuật toán PQa](./pell-equation.md#thuật-toán-pqa). Quá trình tìm liên phân số và quá trình lặp của thuật toán Euclid vạn năng có thể được thực hiện đồng thời.
    
    Tương tự trường hợp của thuật toán tựa Euclid, độ phức tạp của thuật toán vẫn là $O(\log n)$.
    
    ```cpp
    --8<-- "docs/math/code/euclidean/euclidean-6.cpp"
    ```

## Bài tập

Bài mẫu:

-   [Library Checker - Sum of Floor of Linear](https://judge.yosupo.jp/problem/sum_of_floor_of_linear)
-   [Luogu P5170【模板】类欧几里得算法](https://www.luogu.com.cn/problem/P5170)
-   [Luogu P5171 Earthquake](https://www.luogu.com.cn/problem/P5171)
-   [Luogu P5172 \[清华集训 2014\] Sum](https://www.luogu.com.cn/problem/P5172)
-   [Luogu P4132 \[BJOI2012\] 算不出的等式](https://www.luogu.com.cn/problem/P4132)
-   [LOJ 138. 类欧几里得算法](https://loj.ac/p/138)
-   [LOJ 6440. 万能欧几里得](https://loj.ac/p/6440)
-   [Luogu P5179 Fraction](https://www.luogu.com.cn/problem/P5179)
-   [Codeforces 1182 F. Maximum Sine](https://codeforces.com/problemset/problem/1182/F)

Bài tập ứng dụng:

-   [Luogu P4433 \[COCI 2009/2010 #1\] ALADIN](https://www.luogu.com.cn/problem/P4433)
-   [AtCoder Beginner Contest 372 G - Ax + By < C](https://atcoder.jp/contests/abc372/tasks/abc372_g)
-   [AtCoder Beginner Contest 313 G - Redistribution of Piles](https://atcoder.jp/contests/abc313/tasks/abc313_g)
-   [AtCoder Beginner Contest 283 Ex - Popcount Sum](https://atcoder.jp/contests/abc283/tasks/abc283_h)
-   [Codeforces 1098 E. Fedya the Potter](https://codeforces.com/problemset/problem/1098/E)
-   [Codeforces 868 G. El Toll Caves](https://codeforces.com/problemset/problem/868/G)

## Tài liệu tham khảo và chú thích

[^complexity]: Trong các bài toán thường xét, $b$ đều cùng bậc với $a$, nên số hạng $O(\log(b/c))$ có thể bỏ qua. Hơn nữa, nếu trước khi gọi thuật toán Euclid vạn năng, ta thực hiện trước một bước lấy modulo của thuật toán tựa Euclid để khử ảnh hưởng của $b$, thì có thể tránh được độ phức tạp lũy thừa nhị phân của số hạng này. Thực chất điều này là do trong các bài toán thông thường, dạng ban đầu của $U$ khá đặc biệt, lũy thừa của nó có dạng đơn giản hơn và không cần tính qua lũy thừa nhị phân. Chẳng hạn trong ví dụ ở phần nội dung chính, kết quả của $U^{\lfloor b/c\rfloor}$ chỉ là thay số $1$ nằm ngoài đường chéo trong $U$ thành $\lfloor b/c\rfloor$, mà không cần dùng lũy thừa nhị phân để tính.
