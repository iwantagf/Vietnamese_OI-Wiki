author: 383494, buuzzing, c-forrest, cr4c1an, Emp7iness, Enter-tainer, Great-designer, HeRaNO, jifbt, Kaiser-Yang, Koishilll, ksyx, Marcythm, Qiu-Quanzhi, Saisyc, sshwy, StarryReverie, StudyingFather, Tiphereth-A, Xeonacid, xyf007

Trong lập trình thi đấu, một phần quan trọng của số học là **số học modulo** (modular arithmetic), tức là thực hiện các phép toán số nguyên dưới một modulo nhất định. Ngoài bốn phép tính cơ bản và lũy thừa, ta còn có thể thực hiện thuận tiện các phép toán như lấy logarit, khai căn bậc cao, tính giai thừa và số tổ hợp.

Số học modulo xuất hiện phổ biến trong nhiều dạng bài toán khác nhau chứ không chỉ giới hạn trong mảng số học. Đáp án thực tế của nhiều bài toán có thể rất lớn, vượt quá phạm vi lưu trữ của các kiểu số nguyên thông thường. Khi đó, để tránh phải dùng số nguyên lớn và xuất ra những con số quá dài, đề bài thường yêu cầu lấy phần dư của đáp án theo một modulo trước khi in ra. Điều này đòi hỏi phải nắm vững các kỹ thuật số học modulo.

## Phép chia nguyên và phép lấy dư trong C/C++

Trong C/C++, phép chia nguyên và phép lấy dư (modulo) không giống với thói quen chia và lấy dư trong toán học.

Đối với tất cả các phiên bản chuẩn của C/C++, quy định trong phép chia nguyên là:

1.  Khi số chia bằng 0, hành vi là không xác định (undefined behavior);
2.  Ngược lại, kết quả của `(a / b) * b + a % b` bằng `a`.

Nói cách khác, dấu của phép lấy dư phụ thuộc vào cách làm tròn của phép chia; còn việc phép chia làm tròn như thế nào lại phụ thuộc vào trình biên dịch (implementation-defined).

Từ các phiên bản chuẩn [C99](https://en.cppreference.com/w/c/language/operator_arithmetic) và [C++11](https://en.cppreference.com/w/cpp/language/operator_arithmetic) trở đi, quy định **thương được làm tròn về phía 0** (bỏ phần thập phân); do đó dấu của phép lấy dư trùng với dấu của số bị chia. Kể từ đó, các khẳng định sau luôn được đảm bảo đúng:

```c
assert(5 % 3 == 2);
assert(5 % -3 == 2);
assert(-5 % 3 == -2);
assert(-5 % -3 == -2);
```

## Lớp số nguyên modulo

Số học modulo có thể được xem là thực hiện các phép toán trên các [lớp đồng dư](./basic.md#lớp-đồng-dư-và-hệ-thặng-dư) theo một modulo nào đó. Nếu dùng một `struct` để biểu diễn một lớp đồng dư, và đóng gói các phép toán cộng, trừ, nhân giữa các lớp đồng dư thành phương thức của `struct` hoặc nạp chồng toán tử, thì số học modulo có thể được cài đặt một cách tự nhiên thành một lớp số nguyên modulo. Dưới đây là một ví dụ đơn giản hỗ trợ phép cộng, trừ, nhân và lũy thừa nhanh cho số nguyên có dấu $32$ bit với modulo $M < 2^{30}$:

???+ example "Một lớp số nguyên modulo đơn giản"
    ```cpp
    --8<-- "docs/math/code/mod-arithmetic/mod-arithmetic.cpp:core"
    ```

Cách cài đặt này chủ ý giảm số lần thực hiện phép toán modulo, vì phép lấy dư thường tốn thời gian hơn nhiều so với các phép cộng, trừ, nhân hay so sánh thông thường. Trong phần chú thích của mã nguồn có cung cấp cách cài đặt tương đương và trực tiếp hơn. Ý tưởng chính của các tối ưu hóa đơn giản này là: khi cộng hoặc trừ hai số nguyên trong $[0, M)$, kết quả chắc chắn nằm trong khoảng $(-M, 2M)$, do đó có thể đưa về lại khoảng $[0, M)$ chỉ bằng một phép cộng hoặc trừ. Phép tính lũy thừa trong cài đặt này sử dụng kỹ thuật [Lũy thừa nhanh](../binary-exponentiation.md#lũy-thừa-theo-modulo).

Ngoài các phép toán cơ bản này, ta còn có thể thực hiện các phép toán sau dưới nhiều dạng modulo khác nhau:

-   [Nghịch đảo modulo](./inverse.md)
-   [Phép chia](./linear-equation.md)
-   [Giai thừa](./factorial.md)
-   [Số tổ hợp](./lucas.md)
-   [Khai căn bậc hai](./quad-residue.md#khai-căn-bậc-hai-theo-modulo)
-   [Logarit rời rạc](./discrete-logarithm.md)
-   [Khai căn](./residue.md#khai-căn-theo-modulo)

Các phép toán này thường dễ thực hiện hơn khi modulo là số nguyên tố. Với modulo là hợp số, ta thường cần đến phiên bản mở rộng của thuật toán tương ứng và [Định lý số dư Trung Hoa](./crt.md). Phần lớn các phép toán modulo này có thể được quy về việc giải một phương trình đồng dư nào đó. Để tìm hiểu phương pháp tổng quát giải phương trình đồng dư, có thể tham khảo trang [Phương trình đồng dư](./congruence-equation.md).

## Các thuật toán liên quan

Mục này sẽ giới thiệu một số phương pháp tối ưu hóa phép lấy dư, phép nhân và lũy thừa nhanh theo modulo. Đối với đại đa số bài toán, cách cài đặt đơn giản ở trên đã đủ hiệu quả. Tuy nhiên, khi bài toán có yêu cầu khắt khe về hằng số thời gian (constant factor), các phương pháp tối ưu này sẽ phát huy tác dụng bằng cách giảm bớt các phép tính và thao tác lấy dư không cần thiết, qua đó hạ thấp chi phí thời gian của thuật toán.

### Nhân nhanh (Fast Multiplication)

Trong kiểm tra tính nguyên tố và phân tích thừa số nguyên tố, ta thường xuyên gặp phép nhân lấy dư với modulo nằm trong phạm vi `long long`. Để tránh vấn đề tràn số nguyên trong quá trình tính toán, mục này giới thiệu một kỹ thuật "nhân nhanh" có thể xử lý modulo trong phạm vi `long long`, không cần sử dụng `__int128` và có độ phức tạp $O(1)$. Thuật toán này yêu cầu trên hệ thống chấm bài, kiểu `long double` ít nhất phải được biểu diễn dưới dạng số thực dấu phẩy động độ chính xác mở rộng $80$ bit[^long-double-80bit].

Giả sử $0 \le a, b < m$, cần tính $ab\bmod m$. Nhận thấy:

$$
ab\bmod m=ab-\left\lfloor \dfrac{ab}m \right\rfloor m.
$$

Lợi dụng sự tràn số tự nhiên của `unsigned long long`:

$$
ab\bmod m=ab-\left\lfloor \dfrac{ab}m \right\rfloor m=\left(ab-\left\lfloor \dfrac{ab}m \right\rfloor m\right)\bmod 2^{64}.
$$

Chỉ cần tính được thương $\left\lfloor\dfrac{ab}m\right\rfloor$, các phép nhân và trừ trong biểu thức ngoài cùng bên phải đều có thể tính trực tiếp bằng `unsigned long long`.

Tiếp theo, chỉ cần xem xét cách tính $\left\lfloor\dfrac {ab}m\right\rfloor$. Giải pháp là dùng `long double` tính $\dfrac am$ trước rồi nhân với $b$. Vì sử dụng `long double`, chắc chắn sẽ có sai số độ chính xác. Giả sử `long double` được biểu diễn dưới dạng số thực dấu phẩy động độ chính xác mở rộng $80$ bit (tức $1$ bit dấu, $15$ bit số mũ và $64$ bit phần định trị), thì `long double` biểu diễn chính xác tối đa $64$ chữ số có nghĩa[^floating-format]. Do đó $\dfrac am$ sai lệch muộn nhất từ bit thứ $65$, với phạm vi sai số[^ld-mul-err] là $\left(-2^{-64},2^{-64}\right)$. Khi nhân với $b$ là một số nguyên có dấu $64$ bit, phạm vi sai số là $(-0.5, 0.5)$. Để đơn giản hóa phần thảo luận sau đó, có thể cộng thêm $0.5$ rồi mới làm tròn xuống, khi đó phạm vi sai số cuối cùng là $\{0, 1\}$.

Cuối cùng, khi thay vào công thức trên để tính toán, ta cần nhân với $-m$, nên phạm vi sai số cuối cùng là $\{0, -m\}$. Vì $m$ nằm trong phạm vi `long long`, nên khi kết quả $r \in [0, m)$, ta trả về trực tiếp $r$, ngược lại trả về $r + m$.

Mã nguồn cài đặt như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/mod-arithmetic/i64-mul.cpp:ld-mul"
    ```

Ngày nay, đại đa số trình biên dịch C/C++ trên các hệ thống chấm bài đã hỗ trợ kiểu `__int128`[^int128], nên cũng có thể trực tiếp ép kiểu thừa số lên `__int128` rồi lấy dư:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/mod-arithmetic/i64-mul.cpp:i128-mul"
    ```

Tất nhiên, phép lấy dư trên `__int128` cũng tiêu tốn không ít thời gian. Nếu cần tối ưu hằng số hơn nữa, có thể cân nhắc các phương pháp được giới thiệu trong hai mục tiếp theo.

### Rút gọn Barrett (Barrett Reduction)

Như đã đề cập ở trên, phép chia và phép lấy dư thường tốn thời gian hơn các phép tính số học khác. Để giảm chi phí của phép lấy dư, có những thuật toán có thể thu được kết quả tương đương mà không cần thực hiện trực tiếp phép chia lấy dư. Thuật toán rút gọn Barrett (Barrett reduction) giới thiệu trong mục này là một trong số đó.

Đặt $m$ là modulo cố định, giả sử cần tính $a\bmod m$ nhiều lần cho các giá trị $a > 0$ khác nhau. Theo phép chia có dư, ta có:

$$
z = a\bmod m = a - \left\lfloor\dfrac{a}{m}\right\rfloor m.
$$

Điểm mấu chốt nằm ở việc tính thương số $\left\lfloor\dfrac{a}{m}\right\rfloor$. Chọn $R$ là một hằng số nào đó, ta có[^floor-barrett]

$$
\left\lfloor\dfrac{a}{m}\right\rfloor = \left\lfloor a\dfrac{R}{m} / R\right\rfloor \approx \left\lfloor a\left\lfloor\dfrac{R}{m}\right\rfloor/R\right\rfloor.
$$

Nếu chọn $R = 2^k$, thì giá trị $\left\lfloor\dfrac{R}{m}\right\rfloor$ ở vế phải có thể được tiền xử lý, còn phép chia cho $R$ có thể thực hiện bằng phép dịch bit. Vì vậy, để tính thương bằng vế phải, ta chỉ cần một phép nhân và một phép dịch bit. Sau đó thay vào biểu thức $a\bmod m$, ta thu được giá trị ước lượng $z'$ của phần dư cần tìm.

Bây giờ ta phân tích sai số của cách làm này. [Hàm làm tròn](./basic.md#hàm-làm-tròn) có tính chất: với mọi $x > y > 0$ đều có $\lfloor x\rfloor - \lfloor y\rfloor \le \lceil x - y\rceil$. Do đó, sai số là

$$
\begin{aligned}
\Delta &= |z' - z| = m\left|\left\lfloor\dfrac{a}{m}\right\rfloor - \left\lfloor a\left\lfloor\dfrac{R}{m}\right\rfloor/R\right\rfloor\right|\\
&\le m\left\lceil a\left(\dfrac{R}{m} - \left\lfloor\dfrac{R}{m}\right\rfloor\right) /R\right\rceil \le m\left\lceil\dfrac{a}{R}\right\rceil.
\end{aligned}
$$

Chỉ cần $a \le R$, sai số $\Delta$ sẽ không vượt quá $m$. Vì $z' \ge z$, nên giá trị ước lượng $z'$ chỉ có thể là $z$ hoặc $z + m$. Do đó, sau khi tính được giá trị ước lượng, chỉ cần kiểm tra nếu $z' \ge m$ thì trừ đi phần dư $m$ là có thể đảm bảo đáp án chính xác.

Trong quá trình tính toán của rút gọn Barrett, ta chỉ dùng hai phép nhân, một phép dịch bit và tối đa hai phép trừ để hoàn thành phép lấy dư số nguyên. Tuy nhiên, việc tăng hiệu năng không phải là miễn phí; trên thực tế, độ dài biến trung gian trong rút gọn Barrett thường lớn hơn độ dài biến đầu vào. Dễ thấy biến trung gian dài nhất liên quan đến rút gọn Barrett là $a\left\lfloor\dfrac{R}{m}\right\rfloor$. Gọi $\ell(x)$ là độ dài biểu diễn nhị phân của số nguyên $x$. Khi đó, ta có

$$
\ell\left(a\left\lfloor\dfrac{R}{m}\right\rfloor\right) \approx \ell(a) + \ell(R) - \ell(m).
$$

Vì việc chọn $R$ cần thỏa mãn điều kiện $a \le R$, độ dài này ít nhất là $2\ell(a) - \ell(m)$. Tuy nhiên, khi cần lấy dư thì thông thường $\ell(m) \le \ell(a)$, do đó độ dài của biến trung gian này có thể lớn hơn độ dài đầu vào $\ell(a)$. Chẳng hạn, nếu cần lấy dư một số nguyên $64$ bit cho một số nguyên $32$ bit, thì thực tế biến trung gian cần tới số nguyên $64 \times 2 - 32 = 96$ bit.

Một ứng dụng của rút gọn Barrett là tính phần dư của tích $ab\bmod m$. Nếu một trong hai thừa số là cố định, chẳng hạn khi $b$ cố định, ta có thể ước lượng tương tự như trên thông qua

$$
ab\bmod m = ab - \left\lfloor a\left\lfloor\dfrac{bR}{m}\right\rfloor/R\right\rfloor m
$$

chỉ cần tiền xử lý giá trị của $\left\lfloor\dfrac{bR}{m}\right\rfloor$. Trường hợp $b$ cố định này đôi khi còn được gọi là phép nhân modulo Shoup[^shoup].

Trường hợp phổ biến hơn là cả $a$ và $b$ đều không cố định. Khi đó, ta cần tính giá trị $ab$ trước rồi mới dùng rút gọn Barrett để lấy $ab\bmod m$. Ví dụ, khi cài đặt phép nhân theo modulo, ta cần tính $ab\bmod m$ với $0 \le a, b < m$. Lúc này, giá trị $R$ được chọn phải thỏa mãn $ab \le R$. Theo phân tích ở trên, độ dài biến trung gian lớn nhất trong quá trình tính là $2\ell(ab) - \ell(m)$. Khi $\ell(a) \approx \ell(b) \approx \ell(m)$, độ dài này là $3\ell(m)$. Nói cách khác, nếu muốn dùng rút gọn Barrett để cài đặt phép nhân modulo cho số nguyên $32$ bit, biến trung gian cần tới số nguyên $96$ bit. Đây cũng là một hạn chế của rút gọn Barrett khi áp dụng thực tế trong lập trình thi đấu.

Làm ví dụ, cài đặt tham khảo cho phép nhân modulo số nguyên có dấu $32$ bit bằng rút gọn Barrett như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/mod-arithmetic/i32-mul.cpp:barrett"
    ```

Trong cài đặt này cần sử dụng số nguyên $128$ bit[^int128].

### Nhân modulo Montgomery (Montgomery Multiplication)

Chức năng của thuật toán nhân modulo Montgomery rất giống với thuật toán Barrett: nó cũng giúp giảm chi phí phép lấy dư trong quá trình thực hiện các phép toán số nguyên modulo. Khác với hai thuật toán trước vốn tính xấp xỉ thương số, nhân modulo Montgomery ánh xạ tất cả các số nguyên sang không gian Montgomery, nơi các phép toán trở nên dễ dàng hơn, từ đó giảm chi phí tính toán tổng thể.

Giả sử modulo $m$ là số lẻ và chọn $R = 2^k > m$. Khi đó, dạng Montgomery tương ứng với lớp đồng dư $a \bmod m$ là

$$
aR\bmod m.
$$

Vì $R \perp m$, nên tồn tại một song ánh giữa lớp đồng dư $a \bmod m$ và dạng Montgomery của nó là $aR\bmod m$. Do đó, ta có thể chuyển các số nguyên sang dạng Montgomery, thực hiện hàng loạt các phép toán modulo $m$, rồi chuyển dạng Montgomery thu được trở lại số nguyên, kết quả luôn chính xác.

Sử dụng dạng Montgomery cho phép thực hiện thuận tiện nhiều phép toán số nguyên modulo. Như đã nói, để so sánh hai lớp đồng dư có bằng nhau hay không, ta chỉ cần so sánh dạng Montgomery của chúng. Hơn nữa, vì

$$
(a\pm b)R\bmod m = ((aR\bmod m)\pm(bR\bmod m)) \bmod{m},
$$

nên phép cộng, trừ hai lớp đồng dư tương ứng với phép cộng, trừ dạng Montgomery của chúng. Tuy nhiên, để tính phép nhân hai lớp đồng dư, không thể nhân trực tiếp hai dạng Montgomery với nhau. Vì

$$
(ab)R\bmod m =  ((aR\bmod m)(bR\bmod m)R^{-1}) \bmod{m},
$$

nên khi tính phép nhân hai dạng Montgomery, ta cần thực hiện thao tác **rút gọn Montgomery** (Montgomery reduction) lên tích $x$ của chúng như sau:

$$
\operatorname{REDC}: x \mapsto xR^{-1}\bmod m.
$$

Nhờ thao tác này, dạng Montgomery của tích $ab$ chính là $\operatorname{REDC}((aR\bmod m)(bR\bmod m))$. Thao tác rút gọn Montgomery là phép toán cốt lõi của nhân modulo Montgomery:

-   Chuyển $a$ sang dạng Montgomery của nó chính là $\operatorname{REDC}((a\bmod m)(R^2\bmod m))$.
-   Chuyển dạng Montgomery của $a$ trở lại $a\bmod m$ chính là $\operatorname{REDC}(aR\bmod m)$.
-   Dạng Montgomery tương ứng với nghịch đảo modulo $a^{-1}\bmod m$ là $\operatorname{REDC}((aR\bmod m)^{-1}(R^3\bmod m))$.

Bây giờ ta bàn về cách cài đặt thao tác rút gọn Montgomery $\operatorname{REDC}$. Khi tính $\operatorname{REDC}(x)$, ta luôn giả sử $0 \le x < m^2$, điều này đúng với tất cả các trường hợp trên. Vì $R \perp m$, theo [Định lý Bézout](./bezouts.md), tồn tại các số nguyên $R^{-1}, m'$ sao cho

$$
RR^{-1} + mm' = 1.
$$

Do đó, đặt $q = \lfloor xm' / R \rfloor$, ta có

$$
\begin{aligned}
xR^{-1} &= x\dfrac{1 - mm'}{R} \equiv \dfrac{x-xmm' + qmR}{R} = \dfrac{x - m(xm'\bmod R)}{R} \pmod{m}.
\end{aligned}
$$

Vì $0 \le x < m^2 < mR$ và $0 \le xm'\bmod R < R$, nên

$$
-m < \dfrac{x - m(xm'\bmod R)}{R} < m.
$$

Nói cách khác, thương này và $xR^{-1}\bmod m$ sai khác nhau tối đa một lượng $m$. Chỉ cần kiểm tra nếu thương nhỏ hơn $0$ thì cộng thêm $m$ là thu được $\operatorname{REDC}(x)$. Để tính thương này, chỉ cần hai phép nhân nguyên, một phép trừ nguyên và hai phép toán bit (lần lượt là lấy dư và chia cho $R = 2^k$). Vì thế, thao tác rút gọn Montgomery có thể thực hiện rất hiệu quả.

Để thực hiện nhân modulo Montgomery, cần tiền xử lý một loạt các hằng số. Trước hết, trong rút gọn Montgomery cần dùng $m' = m^{-1}\bmod R$, có thể tính bằng phương pháp Newton–Hensel giới thiệu ở [bên dưới](#lớp-số-nguyên-modulo-lũy-thừa-của-2). Tiếp theo, khi quy các thao tác khác nhau về rút gọn Montgomery, còn liên quan đến các hằng số như $R^2\bmod m$. Để có được nó, ta cần tính $R\bmod m$ một lần, cộng với chính nó để được $2R\bmod m$. Sau đó, xem nó như dạng Montgomery của $2$, tính lũy thừa nhanh trực tiếp để thu được $2^k R\bmod m = R^2\bmod m$.

Làm ví dụ, cài đặt nhân modulo Montgomery cho số nguyên có dấu $32$ bit như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/mod-arithmetic/i32-mul.cpp:montgomery"
    ```

So với dùng rút gọn Barrett để cài đặt phép nhân modulo, tính toán trong nhân modulo Montgomery liên quan đến nhiều bước như chuyển đổi, nhân ở dạng Montgomery, chuyển đổi ngược... Do đó, chỉ khi số lượng phép toán modulo giữa lần chuyển đổi và chuyển đổi ngược đủ lớn thì chi phí chuyển đổi mới được khấu hao, từ đó đạt được hiệu năng tổng thể cao hơn. Tuy nhiên, nhân modulo Montgomery chỉ sử dụng các biến trung gian có độ dài $2\ell(m)$, nên việc cài đặt linh hoạt hơn. Ví dụ, phép nhân modulo cho số nguyên $32$ bit chỉ cần biến trung gian là số nguyên $64$ bit. Vì vậy, nếu cần cài đặt một lớp số nguyên modulo dùng cho nhiều tính toán số học khác nhau, nhân modulo Montgomery sẽ phù hợp hơn.

### Lớp số nguyên modulo lũy thừa của 2

Mục này bàn về cách cài đặt lớp số nguyên modulo khi modulo là lũy thừa của $2$. Trong trường hợp đặc biệt này, phép chia và phép lấy dư có thể thực hiện bằng các phép toán bit với tốc độ tính toán rất cao. Cả rút gọn Barrett và nhân modulo Montgomery đều tận dụng đặc tính này khi dùng $2^e$ làm số chia và modulo để tăng tốc tính toán. Đặc biệt, khi modulo chính xác là các số đặc biệt như $2^{32}$ hay $2^{64}$, có thể sử dụng kiểu số nguyên không dấu có độ dài bit tương ứng kết hợp với tràn số tự nhiên để cài đặt lớp số nguyên modulo mà không cần bất kỳ phép lấy dư tường minh nào. Ngay cả khi modulo không chính xác là các số này, vẫn có thể đưa về trường hợp các modulo đặc biệt đó. Ví dụ khi modulo là $2^{58}$, ta có thể hoàn thành các tính toán trung gian dưới modulo $2^{64}$, rồi cuối cùng mới lấy dư kết quả theo $2^{58}$. Ngoài việc lấy dư thuận tiện, các phép toán khác trên lớp số nguyên modulo $2^e$ cũng có nhiều cách cài đặt đặc biệt. Mục này tập trung giới thiệu cách cài đặt phép tìm nghịch đảo và phép tính lũy thừa.

Đầu tiên là phép tìm nghịch đảo: cho số lẻ $a$ và modulo $m = 2^e~(e > 2)$, cần tìm $a^{-1}\bmod m$. Các phương pháp phổ biến để tìm nghịch đảo bao gồm thuật toán Euclid mở rộng và lũy thừa nhanh. Quá trình của thuật toán Euclid mở rộng liên quan đến phép lấy dư theo modulo tổng quát; còn lũy thừa nhanh thông thường cần tính $a^{\varphi(m)-1}\bmod m$, đòi hỏi $\Theta(e)$ phép nhân nguyên. Một phương pháp hiệu quả hơn là [phương pháp Newton–Hensel](../poly/newton.md). Cụ thể, xét việc áp dụng kết luận sau:[^newton-hensel]

$$
ax \equiv 1 \pmod{2^e} \implies ax(2 - ax) \equiv 1\pmod{2^{2e}}.
$$

Dựa vào biểu thức này, chỉ cần bắt đầu từ $x = 1$, lặp đi lặp lại phép gán $x \gets x(2 - ax)$, sau $\lceil\log_2 e\rceil$ lần lặp là có thể thu được $a^{-1}\bmod m$.

Làm ví dụ, cài đặt tham khảo cho phép tìm nghịch đảo số nguyên modulo $2^{32}$ như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/mod-arithmetic/mod-32-inv-pow.cpp:inv"
    ```

Tiếp theo, bàn về phép tính lũy thừa: cho $x, a, b$ và modulo $m = 2^e~(e > 2)$, cần tính $xa^b\bmod m$, trong đó $a$ là số lẻ. Theo [phân tích](./primitive-root.md#công-thức-truy-hồi) về cấu trúc nhân của các số nguyên modulo $2^e$, $a$ luôn có thể viết dưới dạng $\pm g^\ell$[^mod-2-g], và dấu âm xuất hiện khi và chỉ khi $a \equiv 3 \pmod 4$. Với trường hợp này, ta có thể thay $a$ bằng $-a$, rồi nhân kết quả cuối cùng với $(-1)^b$. Vì vậy, từ đây về sau có thể giả sử $a \equiv 1 \pmod 4$. Lúc này, ý tưởng cốt lõi của thuật toán là viết $a$ dưới dạng $g^{L(a)}\bmod m$, sau đó dùng $xg^{bL(a)}\bmod m$ để tính lũy thừa cần tìm.

Tính $L(a)$ chính là tính logarit rời rạc $\operatorname{ind}_g a$. Nhận thấy, chỉ cần $a \equiv 1 \pmod 4$ thì $a$ luôn viết được dưới dạng:

$$
a \equiv (2^{e_1}+1)(2^{e_2}+1)\cdots(2^{e_s}+1) \pmod{m},
$$

trong đó $1 < e_1 < e_2 < \cdots < e_s < e$. Điều này là do khi khai triển trực tiếp tích trên, có thể thấy bit có nghĩa thấp thứ hai bằng $1$ trong biểu diễn nhị phân của $a$ chính là bit thứ $e_1$ (đánh chỉ số từ $0$), từ đó có thể tìm ra biểu diễn này một cách đệ quy. Theo [tính chất](./discrete-logarithm.md#tính-chất) của logarit rời rạc, ta có

$$
4L(a) \equiv 4L(2^{e_1}+1) + 4L(2^{e_2}+1) + \cdots + 4L(2^{e_s}+1) \pmod{m}. 
$$

Vì modulo của logarit rời rạc bằng bậc $\delta_m(g) = 2^{e-2} = m / 4$, nên ở đây ta nhân trực tiếp cả phương trình đồng dư với $4$ để đảm bảo việc tính toán có thể thực hiện trong hệ thặng dư modulo $m$. Nhờ đó, chỉ cần tiền xử lý tất cả các giá trị $4L(2^d + 1)$ với $1 < d < e$ là có thể tính nhanh giá trị của $4L(a)$.

Ngược lại, từ $L(a)$ cũng rất dễ tìm được giá trị của $g^{L(a)}\bmod m$. Theo [định lý nhị thức](../combinatorics/combination.md#định-lý-nhị-thức), với mọi $1 < d < e$, ta đều có

$$
\begin{aligned}
(2^d+1)^{2^{e-d}} \equiv 1 \pmod{m},\quad
(2^d+1)^{2^{e-d-1}} \equiv 1 + 2^{e-1} \pmod{m},
\end{aligned}
$$

do đó $\delta_m(2^d + 1) = 2^{e-d}$. Theo tính chất của bậc, ta có

$$
\delta_m(2^d+1) = \dfrac{\delta_m(g)}{\gcd(\delta_m(g), \operatorname{ind}_g(2^d+1))}.
$$

Vì vậy, $\gcd(\delta_m(g), \operatorname{ind}_g(2^d + 1)) = 2^{d-2}$. Điều này chứng tỏ $L(2^d + 1) = \operatorname{ind}_g(2^d + 1) = 2^{d-2}r$, với $2 \nmid r$. Do đó, bit thấp nhất bằng $1$ trong biểu diễn nhị phân của $4L(2^d + 1)$ chính xác là bit thứ $d$ (đánh chỉ số từ $0$). Vì thế, ta cũng có thể dùng biểu diễn nhị phân để phân tích đệ quy $4L(a)$ thành tổng các số hạng dạng $4L(2^d + 1)$. Nhờ vậy, ta thu được giá trị của $a$.

Khi cài đặt cụ thể, có một số điểm có thể tối ưu hóa thêm. Thứ nhất, khi phân tích $a$ thành dạng tích, vẫn cần dùng đến phép chia. Thuận tiện hơn là tính phân tích của $a^{-1}$, tức là tìm $1 < e_1 < e_2 < \cdots < e_s < e$ sao cho

$$
a(2^{e_1}+1)(2^{e_2}+1)\cdots(2^{e_s}+1) \equiv 1 \pmod{m}
$$

thỏa mãn. Tương tự, ta tìm bit thấp thứ hai bằng $1$ để xác định $e_1$, nhưng để khử nhân tử $2^{e_1} + 1$ trong $a^{-1}$, chỉ cần nhân $a$ với $2^{e_1} + 1$ là được, việc này thực hiện được bằng phép toán bit. Hơn nữa, vì $4L(a^{-1}) = -4L(a)$, nên khi cộng dồn $4L(a)$, ta dùng phép trừ thay cho phép cộng. Thứ hai, đối với cơ số $g$ được chọn đặc biệt, vòng lặp không cần chạy tới $d = e - 1$ mà chỉ cần chạy tới $d = \lceil e / 2 \rceil - 1$. Để làm được điều đó, cần chọn $g$ sao cho

$$
4L(2^{\lceil e/2\rceil} + 1) = 2^{\lceil e/2\rceil}.
$$

Với mọi $d \ge e / 2$, ta đều có

$$
(2^d+1)^2 = 2^{2d} + 2^{d+1} + 1 \equiv 2^{d+1} + 1 \pmod{m}.
$$

Do đó, quy nạp từ $d = \lceil e / 2 \rceil$, ta thấy $4L(2^d + 1) = 2^d$ đúng với mọi $d \ge e / 2$. Suy ra, chỉ cần $e/2 \le e_1 < e_2 < \cdots < e_s < e$, ta có

$$
(2^{e_1}+1)(2^{e_2}+1)\cdots(2^{e_s}+1) \equiv 1 + 2^{e_1} + 2^{e_2} + \cdots + 2^{e_s} \pmod{m}
$$

và

$$
4L((2^{e_1}+1)(2^{e_2}+1)\cdots(2^{e_s}+1)) = 2^{e_1} + 2^{e_2} + \cdots + 2^{e_s}.
$$

Vì thế, sau khi xử lý xong tất cả các bit nhị phân có $d < e / 2$, ta có thể thu được trực tiếp logarit rời rạc của phần còn lại mà không cần tính từng bit một. Sau khi áp dụng tối ưu thứ nhất, toàn bộ phép tính lũy thừa chỉ cần $O(e)$ phép cộng trừ, phép toán bit và $1$ phép nhân; sau khi áp dụng tối ưu thứ hai, có thể tiết kiệm khoảng một nửa số phép cộng trừ và phép toán bit, nhưng cần thêm $1$ phép nhân nữa.

Làm ví dụ, cài đặt tham khảo cho phép tính lũy thừa số nguyên modulo $2^{32}$ như sau:

???+ example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/mod-arithmetic/mod-32-inv-pow.cpp:pow"
    ```

Việc tiền xử lý logarit rời rạc có thể thực hiện bằng thuật toán Pohlig–Hellman, cơ số $g$ có thể chọn là

$$
5^{\operatorname{ind}_5(2^{\lceil e/2\rceil}+1)/2^{\lceil e/2\rceil - 2}}\bmod{2^e}.
$$

## Tài liệu tham khảo và chú thích

-   [Fast modular multiplication by orz - Codeforces](https://codeforces.com/blog/entry/96759)
-   [Barrett Reduction - Wikipedia](https://en.wikipedia.org/wiki/Barrett_reduction)
-   [Barrett Reduction - A41](https://encrypt.a41.io/primitives/modular-arithmetic/modular-reduction/barrett-reduction#cost-analysis-of-modular-multiplication)
-   [Barrett 约减原理及正确性证明 by Chen - 知乎专栏](https://zhuanlan.zhihu.com/p/690876166)
-   [Montgomery Multiplication - CP Algorithms](https://cp-algorithms.com/algebra/montgomery_multiplication.html)
-   [Montgomery 模乘 by Chen - 知乎专栏](https://zhuanlan.zhihu.com/p/645428404)
-   [Binary Exponentiation by Factoring - CP Algorithms](https://cp-algorithms.com/algebra/factoring-exp.html)
-   Barrett, Paul. "Implementing the Rivest Shamir and Adleman public key encryption algorithm on a standard digital signal processor." In Conference on the Theory and Application of Cryptographic Techniques, pp. 311-323. Berlin, Heidelberg: Springer Berlin Heidelberg, 1986.
-   Becker, Hanno, Vincent Hwang, Matthias J. Kannwischer, Bo-Yin Yang, and Shang-Yi Yang. "Neon NTT: Faster Dilithium, Kyber, and Saber on Cortex-A72 and Apple M1." IACR Transactions on Cryptographic Hardware and Embedded Systems (2022): 221-244.
-   Montgomery, Peter L. "Modular multiplication without trial division." Mathematics of computation 44, no. 170 (1985): 519-521.

[^long-double-80bit]: Điều này áp dụng cho trình biên dịch GCC hoặc Clang trên hầu hết các hệ thống $64$ bit.

[^floating-format]: Xem [Extended precision - Wikipedia](https://en.wikipedia.org/wiki/Extended_precision).

[^ld-mul-err]: Ở đây sử dụng điều kiện $a < m$, tức là $a / m \in [0, 1)$.

[^int128]: Trong các môi trường biên dịch phổ biến hiện nay, chỉ có MSVC trên nền tảng Windows là không hỗ trợ kiểu `__int128`. Nếu cần viết mã nguồn tương thích đa nền tảng, có thể kiểm tra môi trường biên dịch MSVC thông qua macro `_MSC_VER`, và trong điều kiện đó thêm tệp tiêu đề [`<intrin.h>`](https://learn.microsoft.com/en-us/cpp/intrinsics/x64-amd64-intrinsics-list?view=msvc-170), sử dụng các hàm nội tại (intrinsic) mà nó cung cấp (như `_umul128`, v.v.) để gián tiếp thực hiện các phép toán số nguyên $128$ bit (chỉ khả dụng trên nền tảng $64$ bit).

[^floor-barrett]: Ở đây $\left\lfloor\dfrac{R}{m}\right\rfloor$ cũng có thể được thay thế bằng các ước lượng nguyên khác của $\dfrac{R}{m}$, chẳng hạn hàm làm tròn lên $\left\lceil\dfrac{R}{m}\right\rceil$ hoặc hàm làm tròn tới số nguyên gần nhất $\left\lfloor\dfrac{R}{m}\right\rceil$, chỉ cần điều chỉnh tương ứng các bước hiệu chỉnh sai số cho giá trị ước lượng.

[^shoup]: Shoup đã cài đặt phần mở rộng này của rút gọn Barrett trong thư viện tính toán số học [NTL](https://libntl.org/) của mình, từ đó mà có tên gọi này.

[^newton-hensel]: Kiểm chứng trực tiếp: từ $ax \equiv 1 \pmod{2^e}$, có thể đặt $ax = 1 + \lambda 2^e$, khi đó $ax(2-ax) = (1+\lambda 2^e)(1-\lambda 2^e) = 1 - \lambda^2 2^{2e} \equiv 1\pmod{2^{2e}}$.

[^mod-2-g]: Trang được dẫn trong bài chỉ chứng minh rằng $g$ có thể lấy bằng $5$. Thực tế, lặp lại hoàn toàn chứng minh đó có thể chỉ ra $g$ có thể lấy là bất kỳ số nguyên nào đồng dư $5$ theo modulo $8$. Phần sau sẽ thảo luận về cách chọn $g$.
