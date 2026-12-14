Bài viết này giới thiệu về nghịch đảo của phép nhân theo modulo và thảo luận các phương pháp phổ biến để tính nó.

## Khái niệm cơ bản

Nghịch đảo nhân của một số thực khác không $a\in\mathbf R$ chính là số nghịch đảo $a^{-1}$ của nó. Tương tự, trong lý thuyết số, ta cũng có thể định nghĩa nghịch đảo của một số nguyên $a$ theo modulo $m$, ký hiệu là $a^{-1}\bmod m$, hoặc viết gọn là $a^{-1}$. Đây chính là **nghịch đảo modulo** (modular multiplicative inverse), còn gọi là **nghịch đảo số học**.

???+ abstract "Nghịch đảo modulo"
    Với số nguyên $a$ và số nguyên dương $m$, nếu tồn tại $b$ sao cho $ab\equiv 1\pmod m$, thì $b$ được gọi là **nghịch đảo** (inverse) của $a$ theo modulo $m$.

Điều này tương đương với việc $b$ là nghiệm của phương trình đồng dư tuyến tính $ax\equiv 1\pmod m$. Theo tính chất của [Phương trình đồng dư tuyến tính](./linear-equation.md), nghịch đảo $a^{-1}\bmod m$ tồn tại khi và chỉ khi $\gcd(a,m)=1$, tức là $a$ và $m$ nguyên tố cùng nhau, và khi đó nghịch đảo này là duy nhất theo modulo $m$.

## Cách tìm một nghịch đảo đơn lẻ

Bằng thuật toán Euclid mở rộng hoặc lũy thừa nhanh, ta có thể tìm nghịch đảo của một số nguyên đơn lẻ trong thời gian $O(\log m)$.

### Thuật toán Euclid mở rộng

Việc tìm nghịch đảo tương đương với giải phương trình đồng dư tuyến tính. Do đó, ta có thể sử dụng [Thuật toán Euclid mở rộng](./gcd.md#thuật-toán-euclid-mở-rộng) để tìm nghịch đảo trong thời gian $O(\log\min\{a,m\})$. Đồng thời, vì phương trình tuyến tính tương ứng với nghịch đảo có dạng khá đặc biệt nên ta có thể đơn giản hóa các bước thực hiện một cách thích hợp.

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/inverse/inverse-1.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/inverse/inverse-1.py:core"
        ```

Thuật toán này áp dụng cho mọi trường hợp tồn tại nghịch đảo.

### Phương pháp lũy thừa nhanh

Phương pháp này chủ yếu áp dụng cho trường hợp modulo là số nguyên tố $p$. Khi đó, theo [Định lý nhỏ Fermat](./fermat.md#định-lý-nhỏ-fermat), với mọi $a\perp p$ ta đều có

$$
a\cdot a^{p-2} = a^{p-1} \equiv 1 \pmod p.
$$

Theo tính duy nhất của nghịch đảo, nghịch đảo $a^{-1}\bmod p$ chính bằng $a^{p-2}\bmod p$, vì vậy có thể dùng trực tiếp [Lũy thừa nhanh](../binary-exponentiation.md) để tính trong thời gian $O(\log p)$:

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/inverse/inverse-2.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/inverse/inverse-2.py:core"
        ```

Tất nhiên, về mặt lý thuyết, phương pháp này có thể được mở rộng cho modulo $m$ tổng quát nhờ [Định lý Euler](./fermat.md#định-lý-euler), tức là dùng $a^{\varphi(m)-1}\bmod m$ để tính nghịch đảo. Tuy nhiên, việc tính đơn lẻ [hàm Euler](./euler-totient.md) $\varphi(m)$ không hề dễ dàng, nên thuật toán này thường không hiệu quả trong trường hợp tổng quát.

## Cách tìm nhiều nghịch đảo

Trong một số tình huống, ta cần tính nhanh nghịch đảo của nhiều số nguyên $a_1,a_2,\cdots,a_n$ theo modulo $m$. Khi đó, nếu tính từng số một thì tổng thời gian sẽ là $O(n\log m)$. Thực tế, nếu xử lý chúng cùng lúc, ta có thể tìm nghịch đảo của tất cả các số nguyên trong thời gian $O(n+\log m)$.

Xét tích tiền tố của dãy $\{a_i\}$:

$$
S_0 = 1,~ S_i = a_iS_{i-1},~ i=1,2,\cdots,n.
$$

Miễn là mỗi $a_i$ đều nguyên tố cùng nhau với $m$, thì tích $S_n$ của chúng cũng nguyên tố cùng nhau với $m$. Do đó, ta có thể tính giá trị của $S_n^{-1}\bmod m$ bằng thuật toán đã nêu ở trên. Vì nghịch đảo của một tích bằng tích các nghịch đảo, xuất phát từ $S_n^{-1}$ và duyệt ngược dãy, ta có thể tính được nghịch đảo của từng $S_i$:

$$
S_{i-1}^{-1} = a_iS_i^{-1} \bmod m,~ i = n,n-1,\cdots,1.
$$

Từ đó, nghịch đảo của từng $a_i$ riêng lẻ có thể được tính theo công thức:

$$
a_i^{-1} = S_{i-1}S_i^{-1} \bmod m,~ i = 1,2,\cdots,n.
$$

Cài đặt tham khảo như sau:

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/inverse/inverse-3.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/inverse/inverse-3.py:core"
        ```

Trong thuật toán này, ta chỉ tính nghịch đảo của một phần tử đơn lẻ đúng một lần, nên tổng độ phức tạp thời gian là $O(n+\log m)$.

## Tiền xử lý nghịch đảo trong thời gian tuyến tính

Nếu muốn tiền xử lý nghịch đảo của $n$ số nguyên dương đầu tiên theo modulo số nguyên tố $p$, ta còn có thể tính trong thời gian $O(n)$ thông qua hệ thức truy hồi sẽ được thảo luận trong mục này. Phương pháp này thường được dùng để tiền xử lý nghịch đảo giai thừa của $n$ số nguyên dương đầu tiên khi tính tổ hợp.

Với số nguyên dương $i$ thỏa mãn $1< i < p$, xét phép chia có dư:

$$
p = \left\lfloor \dfrac{p}{i} \right\rfloor i + (p\bmod i).
$$

Lấy modulo số nguyên tố $p$ cho cả hai vế của đẳng thức trên, ta thu được

$$
0 \equiv \left\lfloor \dfrac{p}{i} \right\rfloor i + (p\bmod i) \pmod p.
$$

Nhân cả hai vế của đẳng thức với $i^{-1}(p\bmod i)^{-1}$, ta được

$$
i^{-1} \equiv - \left\lfloor \dfrac{p}{i} \right\rfloor (p\bmod i)^{-1} \pmod p.
$$

Đây chính là công thức dùng để tính nghịch đảo bằng truy hồi trong thời gian tuyến tính. Vì $p\bmod i < i$, công thức này quy bài toán tìm $i^{-1}\bmod p$ về bài toán có kích thước nhỏ hơn là $(p\bmod i)^{-1}\bmod p$. Do đó, bắt đầu từ $1^{-1}\bmod p=1$, áp dụng lần lượt công thức này cho từng $i$, ta có thể thu được nghịch đảo của $n$ số nguyên đầu tiên trong thời gian $O(n)$.

Cài đặt tham khảo như sau:

???+ example "Cài đặt tham khảo"
    === "C++"
        ```cpp
        --8<-- "docs/math/code/inverse/inverse-4.cpp:core"
        ```
    
    === "Python"
        ```python
        --8<-- "docs/math/code/inverse/inverse-4.py:core"
        ```

Thuật toán này chỉ áp dụng cho trường hợp modulo là số nguyên tố. Với trường hợp modulo $m$ không phải là số nguyên tố, không thể đảm bảo $m\bmod i$ thu được trong công thức truy hồi vẫn nguyên tố cùng nhau với $m$, do đó $(m\bmod i)^{-1}$ cần thiết cho bước truy hồi có thể không tồn tại. Một ví dụ như vậy là $m=8,i=3$. Khi đó, $m\bmod i = 2$, không tồn tại nghịch đảo theo modulo $m$.

Ngoài ra, sau khi có công thức truy hồi này, một ý tưởng tự nhiên là dùng đệ quy để tính trực tiếp nghịch đảo của một số $a$ bất kỳ. Ở mỗi bước đệ quy, ta dùng công thức truy hồi để chuyển nó thành nghịch đảo của số dư nhỏ hơn $p\bmod a$, dừng lại khi số dư bằng $1$. Hiện vẫn chưa rõ độ phức tạp của cách làm này[^linear-recursion], vì vậy khuyến nghị nên dùng các phương pháp thông thường đã trình bày ở trên để giải quyết.

## Bài tập

-   [LOJ 110 乘法逆元 (Nghịch đảo nhân)](https://loj.ac/problem/110)
-   [LOJ 161 乘法逆元 2 (Nghịch đảo nhân 2)](https://loj.ac/problem/161)
-   [LOJ 2605「NOIP2012」同余方程 (Phương trình đồng dư)](https://loj.ac/problem/2605)
-   [Luogu P2054「AHOI2005」洗牌 (Tráo bài)](https://www.luogu.com.cn/problem/P2054)
-   [LOJ 2034「SDOI2016」排列计数 (Đếm hoán vị)](https://loj.ac/problem/2034)

## Tài liệu tham khảo và chú thích

-   [Modular multiplicative inverse - Wikipedia](https://en.wikipedia.org/wiki/Modular_multiplicative_inverse)

[^linear-recursion]: [Câu trả lời của riteme trên Zhihu](https://www.zhihu.com/question/59033693/answer/323292359) chỉ ra rằng cận trên độ phức tạp đã biết về mặt lý thuyết của cách làm này là $O(p^{1/3+\varepsilon})$, còn hiệu năng thực tế trên dữ liệu ngẫu nhiên tiệm cận $O(\log p)$.
