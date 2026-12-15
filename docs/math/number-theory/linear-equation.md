Bài viết này thảo luận về cách giải phương trình đồng dư tuyến tính.

## Khái niệm cơ bản

Cho $a,b,n$ là các số nguyên và $x$ là ẩn số, khi đó phương trình có dạng

$$
ax\equiv b\pmod n
$$

được gọi là **phương trình đồng dư tuyến tính** (linear congruence equation).

Để giải phương trình đồng dư tuyến tính, ta cần tìm tất cả các nghiệm $x$ trong đoạn $[0,n-1]$. Tất nhiên, khi cộng hoặc trừ chúng với một bội bất kỳ của $n$, kết quả vẫn là nghiệm của phương trình. Theo modulo $n$, đây chính là toàn bộ các nghiệm của phương trình đó.

Phần tiếp theo của bài viết sẽ giới thiệu hai hướng tiếp cận để giải phương trình đồng dư tuyến tính, lần lượt sử dụng nghịch đảo modulo và phương trình Diophantine (phương trình nghiệm nguyên). Trong trường hợp tổng quát, việc tìm nghịch đảo modulo và giải phương trình nghiệm nguyên đều cần sử dụng [Thuật toán Euclid mở rộng](./gcd.md#thuật-toán-euclid-mở-rộng), do đó hai hướng tiếp cận này thực chất là nhất quán với nhau.

## Giải bằng nghịch đảo modulo

Trước hết, xét trường hợp $a$ và $n$ nguyên tố cùng nhau, tức là $\gcd(a,n)=1$. Khi đó, ta có thể tính [nghịch đảo modulo](./inverse.md) $a^{-1}$ của $a$, rồi nhân cả hai vế của phương trình với $a^{-1}$ để thu được nghiệm duy nhất của phương trình:

$$
x \equiv ba^{-1} \pmod n.
$$

Tiếp theo, xét trường hợp $a$ và $n$ không nguyên tố cùng nhau, tức là $\gcd(a,n)=d>1$. Khi đó, phương trình ban đầu không nhất thiết có nghiệm. Ví dụ, $2x\equiv 1\pmod 4$ vô nghiệm. Vì vậy, cần xem xét hai trường hợp:

-   Khi $d$ không chia hết $b$, phương trình vô nghiệm. Với mọi $x$, vế trái $ax$ luôn là bội của $d$, nhưng vế phải $b$ lại không phải là bội của $d$. Do đó, hiệu của chúng không thể là bội của $n$, vì mọi bội của $n$ cũng chắc chắn là bội của $d$. Vậy phương trình vô nghiệm.

-   Khi $d$ chia hết $b$, ta có thể chia cả ba tham số $a,b,n$ của phương trình cho $d$ để thu được một phương trình mới:

    $$
    a'x \equiv b'\pmod{n'}.
    $$

    Trong đó, $\gcd(a',n')=1$, tức là $a'$ và $n'$ nguyên tố cùng nhau. Trường hợp này đã được giải quyết ở trên, nên ta có thể tìm nghịch đảo modulo để thu được nghiệm nguyên không âm nhỏ nhất $x'$ của phương trình.

    Hiển nhiên, $x'$ cũng là một nghiệm của phương trình ban đầu. Tuy nhiên, đây không phải là nghiệm duy nhất của phương trình ban đầu. Vì tập hợp toàn bộ nghiệm của phương trình sau khi biến đổi là

    $$
    \{x' + kn' : k\in\mathbf Z\}.
    $$

    Những nghiệm nằm trong đoạn $[0,n-1]$ trong số đó chính là toàn bộ các nghiệm của phương trình ban đầu trong đoạn $[0,n-1]$:

    $$
    x \equiv (x' + kn')\pmod{n},\quad k = 0, 1, \cdots, d-1.
    $$

Tổng kết cả hai trường hợp, **số lượng nghiệm** của phương trình đồng dư tuyến tính bằng $d=\gcd(a,n)$ hoặc $0$.

## Giải bằng phương trình Diophantine

Phương trình đồng dư tuyến tính tương đương với [phương trình Diophantine tuyến tính hai ẩn](./bezouts.md#trường-hợp-hai-biến) theo $x,y$:

$$
ax + ny = b.
$$

Dựa theo thảo luận ở trang được dẫn chiếu, phương trình có nghiệm khi và chỉ khi $\gcd(a,n)\mid b$, và nghiệm tổng quát của phương trình là

$$
\begin{aligned}
x &= x_0 + t\dfrac{n}{d},\\
y &= y_0 - t\dfrac{a}{d},
\end{aligned}
$$

trong đó $d=\gcd(a,n)$ là ước chung lớn nhất của chúng và $t$ là một số nguyên bất kỳ.

Từ đó, nghiệm tổng quát của phương trình đồng dư tuyến tính chính là

$$
x \equiv \left(x_0+t\dfrac{n}{d}\right)\pmod{n},\quad t\in\mathbf Z.
$$

Lấy $x_0$ chia lấy dư cho $n/d$ sẽ thu được nghiệm nguyên (không âm) nhỏ nhất của phương trình đồng dư, cũng chính là $x'$ ở trên.

## Cài đặt tham khảo

Cài đặt tham khảo được cung cấp trong phần này có thể tìm ra nghiệm nguyên không âm nhỏ nhất của phương trình đồng dư. Nếu không tồn tại nghiệm, chương trình sẽ in ra $-1$.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/linear-equation/linear-equation.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/linear-equation/linear-equation.py:core"
        ```

## Bài tập

-   [「NOIP2012」Phương trình đồng dư](https://loj.ac/problem/2605)

**Trang này chủ yếu được dịch từ bài viết [Модульное линейное уравнение первого порядка](http://e-maxx.ru/algo/diofant_1_equation) và bản dịch tiếng Anh [Linear Congruence Equation](https://cp-algorithms.com/algebra/linear_congruence_equation.html). Trong đó, bản tiếng Nga có giấy phép Public Domain + Leave a Link; bản tiếng Anh có giấy phép CC-BY-SA 4.0. Nội dung có chỉnh sửa.**
