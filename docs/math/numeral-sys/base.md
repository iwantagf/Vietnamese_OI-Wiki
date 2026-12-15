author: c-forrest, Enter-tainer, hhc0001, Ir1d, KingMario, ksyx, Lutra-Fs, MegaOwIer, niujiaxing, StudyingFather, Tiphereth-A, TOMWT-qwq, ZnPdCo

**Hệ đếm cơ số** (hay **hệ đếm theo vị trí**, tiếng Anh: *carry system*, *positional notation*, *place-value notation*, *positional numeral system*) là một hệ thống số có thể biểu diễn mọi số tự nhiên bằng một tập hữu hạn các ký hiệu. Số lượng ký hiệu có thể sử dụng trong một hệ đếm được gọi là **cơ số** (*radix* hoặc *base*). Hệ đếm có cơ số $n$ được gọi là hệ cơ số $n$ ($n>1$); chẳng hạn, hệ thập phân quen thuộc nhất chỉ sử dụng mười ký hiệu `0, 1, 2, 3, 4, 5, 6, 7, 8, 9` để ghi số. Phép nhớ (*carry*) là thao tác «khi một chữ số ở một hàng đạt đến cơ số, đặt nó về 0 và cộng thêm 1 vào hàng cao hơn liền kề».

Thông thường, một số ở hệ cơ số $n$ được ký hiệu là $(a_k\cdots a_1a_0)_n$, $(a_k\cdots a_1a_0)_{(n)}$, ${a_k\cdots a_1a_0}_{(n)}$, ${a_k\cdots a_1a_0}_{n}$, v.v. Nếu cơ số đã được hiểu ngầm trong ngữ cảnh thì có thể lược bỏ chỉ số dưới. Lưu ý rằng ở đây $a_k\cdots a_1a_0$ không phải là tích của $k+1$ số mà là một dãy các chữ số.

Với số $a_n\cdots a_1a_0$ ở hệ cơ số $k$, giá trị mà nó biểu diễn là $a_nk^n+\cdots+a_1k^1+a_0k^0=\sum_{i=0}^n a_ik^i$. Với một số $m$, giả sử biểu diễn của nó trong hệ cơ số $k$ là $a_n\cdots a_1a_0$, khi đó ta có:

$$
\begin{array}{cc}
    a_0=m-q_0k,&q_0=f(m/k),\\
    a_1=q_0-q_1k,&q_1=f(q_0/k),\\
    \vdots&\vdots\\
    a_n=q_{n-1}-q_nk,&q_n=f(q_{n-1}/k)=0,\\
\end{array}
$$

trong đó $f(x)=\lfloor x\rfloor$.

Độ dài biểu diễn của số $n$ trong hệ cơ số $k$ là $\lceil\log_k (n+1)\rceil$.

Thông thường, ta thêm dấu chấm thập phân «$.$» để biểu diễn số thập phân[^note4], thêm dấu trừ «$-$» để biểu diễn số âm, thêm gạch ngang phía trên một đoạn chữ số ở cuối phần thập phân để biểu diễn số thập phân vô hạn tuần hoàn, v.v. Để dễ đọc, ta có thể chèn ký hiệu phân tách sau mỗi vài chữ số (như dấu cách, dấu phẩy $,$ hay dấu nháy `'`, v.v.), ví dụ $12~345$ biểu thị $12345$.

Trong máy tính, các hệ đếm thường dùng là hệ nhị phân, hệ bát phân và hệ thập lục phân.

## Chuyển đổi giữa các hệ cơ số khác nhau

### Chuyển từ hệ thập phân sang hệ cơ số khác

Dưới đây lấy hệ nhị phân làm ví dụ minh họa; nguyên lý đối với các hệ cơ số khác cũng tương tự.

Phần nguyên được chia liên tiếp cho $2$ cho đến khi thương bằng $0$, rồi viết các số dư thu được theo thứ tự từ dưới lên trên, ta thu được phần nguyên trong hệ nhị phân. Phần thập phân được nhân liên tiếp với $2$, mỗi lần lấy ra phần nguyên rồi tiếp tục tính với phần thập phân còn lại cho đến khi phần thập phân bằng $0$, sau đó viết các phần nguyên đã lấy ra theo thứ tự từ trên xuống dưới, ta thu được phần thập phân trong hệ nhị phân.

???+ example "Ví dụ"
    Chuyển $35.25$ sang số nhị phân.
    
    Phần nguyên:
    
    $$
    \begin{aligned}
        35/2&=17  &\dots 1,\\
        17/2&=8   &\dots 1,\\
        8/2&=4    &\dots 0,\\
        4/2&=2    &\dots 0,\\
        2/2&=1    &\dots 0,\\
        1/2&=0    &\dots 1.
    \end{aligned}
    $$
    
    Phần thập phân:
    
    $$
    \begin{aligned}
        0.25\times 2&=0.5  &\dots 0,\\
        0.5\times 2&=1     &\dots 1.
    \end{aligned}
    $$
    
    Tức là $35.25 = (100011.01)_2$.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/base/base_1.cpp:from_dec"
    ```

### Chuyển từ hệ cơ số khác sang hệ thập phân

Vẫn lấy hệ nhị phân làm ví dụ. Để chuyển một số nhị phân sang số thập phân, chỉ cần lấy giá trị của mỗi chữ số nhân với $2^i$, trong đó $i$ là vị trí của chữ số hiện tại, với chữ số hàng đơn vị có vị trí là $0$.

???+ example "Ví dụ"
    Chuyển $(11010.01)_{2}$ sang số thập phân.
    
    $$
    \begin{aligned}
        (11010.01)_{2}&=\phantom{+~}1\times 2^4+1\times 2^3+0\times 2^2+1\times 2^1+0\times 2^0\\
        &\phantom{=}+~0\times 2^{-1}+1\times 2^{-2} \\
                    &=26.25.
    \end{aligned}
    $$
    
    Tức là $(11010.01)_2 = (26.25)_{10}$.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/base/base_1.cpp:to_dec"
    ```

### Chuyển đổi qua lại giữa hệ nhị phân / bát phân / thập lục phân

Một chữ số bát phân có thể được biểu diễn bằng 3 chữ số nhị phân (vì $2^3 = 8$), một chữ số thập lục phân có thể được biểu diễn bằng 4 chữ số nhị phân ($2^4 = 16$), và ngược lại cũng tương tự.

## Phương pháp phần bù

Xem thêm: [Mã bù một và mã bù hai](../bit.md#số-nguyên-và-dãy-bit)

**Phương pháp phần bù** (*method of complements*) là phương pháp dùng số dương để biểu diễn số âm, sao cho có thể thực hiện phép trừ bằng cùng thuật toán / mạch điện / cấu trúc cơ khí như phép cộng số dương. Phương pháp phần bù được sử dụng rộng rãi trong thiết kế máy tính bỏ túi và máy tính nhằm đơn giản hóa cấu trúc.

Đối với số có $n$ chữ số $a$ trong hệ cơ số $b$, **phần bù cơ số** (*radix complement*, gọi là phần bù $b$) của nó là $b^n-a$, và **phần bù cơ số giảm** (*diminished radix complement*, gọi là phần bù $b-1$, gọi tắt là **phần bù giảm**) của nó là $b^n-1-a$. Trong hệ nhị phân, phần bù cơ số gọi là phần bù $2$ (*two's complement*), còn gọi là **mã bù hai**; phần bù cơ số giảm gọi là phần bù $1$ (*ones' complement*), còn gọi là **mã bù một**. Trong hệ thập phân, phần bù cơ số còn gọi là phần bù $10$ (*ten's complement*), phần bù cơ số giảm còn gọi là phần bù $9$ (*nine's complement*); các hệ cơ số khác suy ra tương tự.

Đối với hai số $n$ chữ số $x,y$ trong hệ cơ số $b$, khi tính $x-y$, ta có các cách sau (nếu kết quả vượt quá $n$ chữ số thì bỏ các chữ số cao):

1.  Xét phần bù giảm của $x$ là $x'=b^n-1-x$, tính $x'+y=b^n-1-x+y$, khi đó phần bù giảm của kết quả này chính là đáp án.
2.  Xét phần bù giảm của $y$ là $y'=b^n-1-y$, tính $x+y'=b^n-1+x-y$, cộng trực tiếp thêm 1 sẽ ra đáp án.
3.  Xét phần bù cơ số của $x$ là $x'=b^n-x$, tính $x'+y=b^n-x+y$, khi đó phần bù cơ số của kết quả này chính là đáp án.
4.  Xét phần bù cơ số của $y$ là $y'=b^n-y$, tính $x+y'=b^n+x-y$, đây chính là đáp án.

Ngoài ra, đối với số trong hệ cơ số $k$, đặt $d=k-1$, khi đó $\cdots dd=:\overline{d}=\sum_{i=0}^{\infty} dk^i=-1$. Vì vậy với số $n$ chữ số $x$, giả sử phần bù cơ số của nó trong hệ cơ số $k$ biểu diễn là $a_{n-1}\cdots a_1a_0$, thì $\overline{d}a_{n-1}\cdots a_1a_0$ chính là $\sum_{i=0}^{n-1}a_ik^i+\sum_{i=n}^{\infty} dk^i=k^n-x+(-k^n)=-x$. Ý tưởng «số có vô hạn chữ số» này có thể được tổng quát hóa thành [**số $p$-adic**](https://en.wikipedia.org/wiki/P-adic_number) (*$p$-adic number*).

Bên cạnh đó, ta có một định lý thú vị liên quan đến phần bù và số thập phân vô hạn tuần hoàn:

???+ note "Định lý Midy"
    Cho $a$ là số nguyên dương, $p$ là số nguyên tố dương, biểu diễn của $a/p$ trong hệ cơ số $b$ là $0.\overline{a_1a_2\cdots a_l}$, trong đó $l$ là độ dài chu kỳ (ngắn nhất). Nếu $l$ là số chẵn[^note5], đặt $l=2k$, thì $a_1a_2\cdots a_k$ là phần bù giảm của $a_{k+1}a_{k+2}\cdots a_{2k}$, tức là:
    
    -   $a_i+a_{i+k}=b-1$,
    -   $a_1a_2\cdots a_k+a_{k+1}a_{k+2}\cdots a_{2k}=b^k-1$.
    
    Hơn nữa, nếu $l$ có ước không tầm thường $k$, đặt $l=nk$, thì $\sum_{i=0}^{n-1}a_{ik+1}a_{ik+2}\cdots a_{(i+1)k}$ là bội của $b^k-1$.

??? example "Ví dụ"
    Với $1/19=0.\overline{052~631~578~947~368~421}=0.\overline{032~745}_{(8)}$, ta có:
    
    -   $052~631~578+947~368~421=999~999~999$,
    -   $052+631+578+947+368+421=3\times 999$,
    -   $032_{(8)}+745_{(8)}=777_{(8)}$,
    -   $03_{(8)}+27_{(8)}+45_{(8)}=77_{(8)}$.

??? note "Chứng minh"
    Với $a,b,p,l,n,k$ trong định lý, không khó thấy $1\leq a<p$, $b>1$ và $(a,p)=(b,p)=1$.
    
    Với số nguyên $0\leq i<l$, đặt $f(i)=b^i\cdot a/p-\lfloor b^i\cdot a/p\rfloor$, ta có
    
    $$
    0<f(i)=0.\overline{a_{i+1}a_{i+2}\cdots a_{nk}a_1a_2\cdots a_i}<1 \implies 0<pf(i)<p.
    $$
    
    Nhận thấy $pf(i)\in\mathbf{N}_+$ và $pf(i)\equiv ab^i\pmod p$, do đó $pf(i)=ab^i\bmod p$.
    
    Đặt $S_n=\sum_{i=0}^{n-1}f(ik)=\sum_{i=0}^{n-1}0.\overline{a_{ik+1}a_{ik+2}\cdots a_{nk}a_1a_2\cdots a_{ik}}$, ta có thể «đổi chỗ» một số chữ số giữa các số thập phân (ví dụ $0.\overline{{\color{Orchid}{14}}{\color{RoyalBlue}{28}}{\color{YellowGreen}{57}}}+0.\overline{{\color{RoyalBlue}{28}}{\color{YellowGreen}{57}}{\color{Orchid}{14}}}+0.\overline{{\color{YellowGreen}{57}}{\color{Orchid}{14}}{\color{RoyalBlue}{28}}}=0.\overline{\color{Orchid}{141414}}+0.\overline{\color{RoyalBlue}{282828}}+0.\overline{\color{YellowGreen}{575757}}=0.\overline{\color{Orchid}{14}}+0.\overline{\color{RoyalBlue}{28}}+0.\overline{\color{YellowGreen}{57}}=14/99+28/99+57/99=1$), khi đó
    
    $$
    \begin{aligned}
        S_n&=\sum_{i=0}^{n-1}0.\overline{a_{ik+1}a_{ik+2}\cdots a_{(i+1)k}}\\
        &=\sum_{i=0}^{n-1}a_{ik+1}a_{ik+2}\cdots a_{(i+1)k}/\left(b^k-1\right),
    \end{aligned}
    $$
    
    suy ra
    
    $$
    pS_n=p\sum_{i=0}^{n-1}a_{ik+1}a_{ik+2}\cdots a_{(i+1)k}/\left(b^k-1\right)= \sum_{i=0}^{n-1} \left(ab^{ik}\bmod p\right),
    $$
    
    do đó
    
    $$
    \sum_{i=0}^{n-1}a_{ik+1}a_{ik+2}\cdots a_{(i+1)k}=\left(b^k-1\right)\frac{\sum_{i=0}^{n-1} \left(ab^{ik}\bmod p\right)}{p}.
    $$
    
    Nếu $p\mid \left(b^k-1\right)$, chú ý rằng
    
    $$
    \left(b^k-1\right)a/p=a_1a_2\cdots a_k.\overline{a_{k+1}a_{k+2}\cdots a_{nk}a_1a_2\cdots a_k}-0.\overline{a_{1}a_{2}\cdots a_{nk}},
    $$
    
    thì $a_{k+1}a_{k+2}\cdots a_{nk}a_1a_2\cdots a_k=a_{1}a_{2}\cdots a_{nk}$, suy ra $a_1a_2\cdots a_k=a_{k+1}a_{k+2}\cdots a_{2k}=\dots=a_{(n-1)k+1}a_{(n-1)k+2}\cdots a_{nk}$, tức là $0.\overline{a_1a_2\cdots a_l}=0.\overline{a_1a_2\cdots a_k}$, điều này mâu thuẫn với định nghĩa của $l$, vì vậy $p\nmid \left(b^k-1\right)$.
    
    Do đó tồn tại số nguyên dương $c=\dfrac{\sum_{i=0}^{n-1} \left(ab^{ik}\bmod p\right)}{p}$ sao cho
    
    $$
    \sum_{i=0}^{n-1}a_{ik+1}a_{ik+2}\cdots a_{(i+1)k}=c\left(b^k-1\right).
    $$

???+ note "Hệ quả"
    Với $b,n,k,p$ như trên, ta có
    
    $$
    \sum_{i=0}^{n-1} b^{ik}\equiv 0\pmod p.
    $$

## Hệ cơ số tổng quát

Trong hệ cơ số chuẩn, cơ số $b$ luôn là một số dương cố định, mỗi chữ số được chọn từ $b$ ký hiệu khác nhau để biểu diễn một số không âm (không xét dấu chấm thập phân và dấu trừ). Trên thực tế vẫn có nhiều hệ đếm có đặc trưng tương tự nhưng không hoàn toàn tuân theo quy định của hệ cơ số chuẩn; ta gọi các hệ đếm như vậy là **hệ cơ số tổng quát** hoặc **hệ đếm không chuẩn** (*Non-standard positional numeral systems*). Dưới đây giới thiệu một số hệ cơ số tổng quát thường gặp.

### Hệ đếm song ánh

Hệ cơ số chuẩn không thể thiết lập song ánh với các số mà nó biểu diễn, chẳng hạn $1$, $01$, $001$ đều biểu diễn cùng một số[^note1], trong khi **hệ đếm song ánh** (*bijective numeral system*) có thể thiết lập song ánh với các số mà nó biểu diễn.

Hệ song ánh cơ số $k$ ($k\geq 1$) sử dụng tập chữ số $\{1,2,\dots,k\}$ để biểu diễn duy nhất một số theo quy tắc sau:

1.  Dùng string rỗng để biểu diễn $0$;
2.  Dùng string khác rỗng $a_n\cdots a_1a_0$ để biểu diễn số $a_nk^n+\cdots+a_1k^1+a_0k^0=\sum_{i=0}^n a_ik^i$.

Với một số dương $m$, giả sử biểu diễn của nó trong hệ song ánh cơ số $k$ là $a_n\cdots a_1a_0$, khi đó ta có:

$$
\begin{array}{cc}
    a_0=m-q_0k,&q_0=f(m/k),\\
    a_1=q_0-q_1k,&q_1=f(q_0/k),\\
    \vdots&\vdots\\
    a_n=q_{n-1}-q_nk,&q_n=f(q_{n-1}/k)=0,\\
\end{array}
$$

trong đó $f(x)=\lceil x\rceil-1$.

Ví dụ, nhãn cột của Microsoft Excel sử dụng hệ song ánh cơ số $26$.

Trong hệ đếm song ánh, ta có [hệ nhất phân](https://en.wikipedia.org/wiki/Unary_numeral_system): một string khác rỗng trong hệ nhất phân chỉ gồm toàn chữ số $1$, và độ dài của string chính là số mà nó biểu diễn.

Tương tự như phần trình bày ở [Phương pháp phần bù](#phương-pháp-phần-bù), trong hệ song ánh cơ số $k$ với $k>1$, đặt $d=k-1$, khi đó $\cdots dd=:\overline{d}=\sum_{i=0}^{\infty} dk^i=-1$, suy ra $\overline{d}k=0$. Vì vậy nếu $x$ được biểu diễn trong hệ song ánh cơ số $k$ là $a_{n-1}\cdots a_1a_0$, thì $\overline{d}ka_{n-1}\cdots a_1a_0$ chính là $-x$.

Dưới đây là một số tính chất của số trong hệ song ánh cơ số $k$:

-   Có tất cả $k^l$ số có độ dài $l\geq 0$.
-   Khi $k\geq 2$, độ dài biểu diễn của số $n$ trong hệ song ánh cơ số $k$ là $\lfloor\log_k (n+1)(k-1)\rfloor$.
-   Khi $k\geq 2$, nếu biểu diễn của một số $n$ trong hệ cơ số $k$ không chứa chữ số $0$, thì biểu diễn của nó trong hệ cơ số $k$ trùng với biểu diễn trong hệ song ánh cơ số $k$.

Mã chuyển từ hệ song ánh cơ số $k$ sang hệ thập phân giống với mã chuyển từ hệ cơ số $k$ sang hệ thập phân. Dưới đây là cài đặt tham khảo cho việc chuyển từ hệ thập phân sang hệ song ánh cơ số $k$.

???+ note "Cài đặt"
    ```cpp
    --8<-- "docs/math/code/base/base_1.cpp:from_dec_bi"
    ```

### Hệ cơ số có chữ số mang dấu

Một số hệ đếm cho phép xuất hiện số âm trong các chữ số, ví dụ như [hệ tam phân cân bằng](./balanced-ternary.md).

### Mã Gray

Bài viết chính: [Mã Gray](./gray-code.md)

Mã Gray còn gọi là **mã nhị phân tuần hoàn** hoặc **mã nhị phân phản xạ** (*reflected binary code*, RBC), là một hệ thống số nhị phân đặc biệt, thường được dùng trong kiểm tra dữ liệu.

### Hệ cơ số không dương

Ta biết rằng với số $a_n\cdots a_1a_0$ ở hệ cơ số $k$, giá trị mà nó biểu diễn là $\sum_{i=0}^n a_ik^i$. Chỉ cần sửa đổi một chút là ta có thể định nghĩa số ở hệ cơ số $-k$ là ${a_n\cdots a_1a_0}_{(-k)}$ biểu diễn $\sum_{i=0}^n a_i(-k)^i$, trong đó $a_n,\dots,a_1,a_0\in \{0,1,\dots,k-1\}$. Ví dụ $12345_{(-10)}=8265_{(10)}$. Hệ cơ số này được gọi là [**hệ cơ số âm**](https://en.wikipedia.org/wiki/Negative_base) (*negative-base system*).

Tương tự, ta cũng có thể định nghĩa [**hệ cơ số phức**](https://en.wikipedia.org/wiki/Complex-base_system) (*complex-base system*), chẳng hạn [**hệ cơ số $2\mathrm{i}$**](https://en.wikipedia.org/wiki/Quater-imaginary_base) (*quater-imaginary base*, *quater-imaginary numeral system*), và cũng có thể định nghĩa [**hệ cơ số không nguyên**](https://en.wikipedia.org/wiki/Non-integer_base_of_numeration) (*non-integer base of numeration*) dùng để biểu diễn **khai triển $\beta$** ($\beta$-expansion) của số thực, v.v.

### Hệ cơ số hỗn hợp

Trong hệ cơ số chuẩn, cơ số tương ứng với mỗi hàng chữ số là cố định, còn hệ cơ số hỗn hợp cho phép mỗi hàng chữ số tương ứng với một cơ số khác nhau. Ứng dụng phổ biến nhất của hệ cơ số hỗn hợp là đếm thời gian: giờ dùng hệ $24$, phút và giây dùng hệ $60$.

$a_n\cdots a_1a_0$ trong hệ cơ số $b$ biểu diễn số $\sum_{i=0}^n a_ib^i$, còn trong hệ cơ số hỗn hợp, nó biểu diễn số $\sum_{i=0}^n a_i\prod_{j=0}^{i-1}b_j$, trong đó $b_j$ là cơ số tương ứng với $a_j$.

Trong lập trình thi đấu, hệ cơ số hỗn hợp phổ biến nhất là [**hệ cơ số giai thừa**](https://en.wikipedia.org/wiki/Factorial_number_system) (*factorial number system*), các số trong hệ này có thể viết là ${a_n\cdots a_1a_0}_{~!}$, biểu diễn số $\sum_{i=0}^na_i i!$[^note2]. Ứng dụng của hệ cơ số giai thừa trong lập trình thi đấu có thể xem tại [Mã Lehmer / Khai triển Cantor](../permutation.md#thứ-hạng).

???+ note "Cài đặt (chuyển từ hệ thập phân sang hệ cơ số giai thừa)"
    ```cpp
    --8<-- "docs/math/code/base/base_1.cpp:from_dec_factorial"
    ```

???+ note "Cài đặt (chuyển từ hệ cơ số giai thừa sang hệ thập phân)"
    ```cpp
    --8<-- "docs/math/code/base/base_1.cpp:to_dec_factorial"
    ```

## Cài đặt trong C++

Với các số không âm, trong C++ một literal số nguyên được viết dưới dạng `<tiền tố><chữ số><hậu tố>`, trong đó `<chữ số>` và `<hậu tố>` đều có thể rỗng. `<hậu tố>` dùng để biểu thị kiểu của literal, ví dụ `u` hoặc `U` biểu thị kiểu `unsigned`, `l` hoặc `L` biểu thị kiểu `long`, v.v. Đối với `<tiền tố>`:

-   Khi `<tiền tố>` là `0x` hoặc `0X` thì biểu thị literal hệ thập lục phân; lúc này các ký tự trong `<chữ số>` chỉ có thể chọn từ `0, 1, 2, 3, 4, 5, 6, 7, 8, 9, a, A, b, B, c, C, d, D, e, E, f, F`. Ví dụ `0x1234ABCD` là $\text{1234ABCD}_{(16)}=305~441~741$;
-   Khi `<tiền tố>` là `0` thì biểu thị literal hệ bát phân; lúc này các ký tự trong `<chữ số>` chỉ có thể chọn từ `0, 1, 2, 3, 4, 5, 6, 7`. Ví dụ `01234567` là $1234567_{(8)}=342391$;[^note3]
-   Khi `<tiền tố>` là `1`, `2`, `3`, `4`, `5`, `6`, `7`, `8` hoặc `9` thì biểu thị literal hệ thập phân; lúc này các ký tự trong `<chữ số>` chỉ có thể chọn từ `0, 1, 2, 3, 4, 5, 6, 7, 8, 9`;
-   Từ C++14 trở đi, khi `<tiền tố>` là `0b` hoặc `0B` thì biểu thị literal hệ nhị phân; lúc này các ký tự trong `<chữ số>` chỉ có thể chọn từ `0, 1`. Ví dụ `0b11001010` là $11001010_{(2)}=202$.

## Tài liệu tham khảo và chú thích

-   [Positional notation - Wikipedia](https://en.wikipedia.org/wiki/Positional_notation)
-   [Method of complements - Wikipedia](https://en.wikipedia.org/wiki/Method_of_complements)
-   [Non-standard positional numeral systems - Wikipedia](https://en.wikipedia.org/wiki/Non-standard_positional_numeral_systems)
-   [Bijective numeration - Wikipedia](https://en.wikipedia.org/wiki/Bijective_numeration)
-   [Midy's theorem - Wikipedia](https://en.wikipedia.org/wiki/Midy%27s_theorem)
-   [N3472 - Binary Literals in the C++ Core Language](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2012/n3472.pdf)

[^note1]: Ta gọi các chữ số $0$ đứng trước chữ số khác $0$ cao nhất là [**số 0 ở đầu**](https://en.wikipedia.org/wiki/Leading_zero) (*leading zero*). Tương tự, ta có thể định nghĩa [**số 0 ở cuối**](https://en.wikipedia.org/wiki/Trailing_zero) (*trailing zero*).

[^note2]: Cơ số tương ứng với $a_i$ là $i+1$, $0\leq a_i\leq i$. Nhận thấy $(n+1)!-n!=n\cdot n!$, nên biểu diễn của một số trong hệ cơ số giai thừa là duy nhất nếu bỏ qua các số 0 ở đầu.

[^note3]: `0` là literal hệ bát phân.

[^note4]: Một số khu vực sử dụng dấu «$,$» để biểu thị dấu thập phân.

[^note5]: Khi $a=1$, dãy các số nguyên tố thỏa mãn điều kiện này trong hệ thập phân là [A028416](https://oeis.org/A028416).
