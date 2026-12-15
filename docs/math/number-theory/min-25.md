author: Marcythm, Xeonacid, CSPNOIP

## Định nghĩa

Dựa trên ý tưởng của phép sàng này, nó còn được gọi là "Extended Eratosthenes Sieve".

Do thuật toán này được [Min\_25](https://web.archive.org/web/20211104125457/http://min-25.hatenablog.com/) phát minh và sử dụng đầu tiên nên được gọi là "Sàng Min\_25".

## Tính chất

Nó có thể giải quyết bài toán tổng tiền tố của một lớp **hàm nhân tính** trong độ phức tạp thời gian $O\left(\frac{n^{\frac{3}{4}}}{\log{n}}\right)$ hoặc $\Theta\left(n^{1 - \epsilon}\right)$.

Điều kiện: $f(p)$ là tổng của các hàm hoàn toàn nhân tính theo $p$ có thể tính nhanh giá trị (ví dụ như đa thức); và $f(p^{c})$ có thể tính nhanh giá trị.

## Ký hiệu

-   **Nếu không có chú thích đặc biệt, tập giá trị của tất cả các biến được ký hiệu là $p$ trong mục này đều là tập hợp toàn bộ các số nguyên tố.**
-   $x / y := \left\lfloor\frac{x}{y}\right\rfloor$
-   $\operatorname{isprime}(n) := [ |\{d : d \mid n\}| = 2 ]$, tức là giá trị bằng $1$ khi $n$ là số nguyên tố, ngược lại bằng $0$.
-   $p_{k}$: số nguyên tố nhỏ thứ $k$ trong toàn bộ các số nguyên tố (ví dụ: $p_{1} = 2, p_{2} = 3$). Đặc biệt, quy ước $p_{0} = 1$.
-   $\operatorname{lpf}(n) := [1 < n] \min\{p : p \mid n\} + [1 = n]$, tức là ước nguyên tố nhỏ nhất của $n$. Đặc biệt, khi $n=1$, giá trị của nó bằng $1$.
-   $F_{\mathrm{prime}}(n) := \sum_{2 \le p \le n} f(p)$
-   $F_{k}(n) := \sum_{i = 2}^{n} [p_{k} \le \operatorname{lpf}(i)] f(i)$

## Giải thích

Quan sát định nghĩa của $F_{k}(n)$, có thể thấy đáp án chính là $F_{1}(n) + f(1) = F_{1}(n) + 1$.

Xét cách tính $F_{k}(n)$. Bằng cách duyệt ước nguyên tố nhỏ nhất và số mũ của nó cho mỗi $i$, ta thu được công thức truy hồi:

$$
\begin{aligned}
    F_{k}(n)
    &= \sum_{i = 2}^{n} [p_{k} \le \operatorname{lpf}(i)] f(i) \\
    &= \sum_{\substack{k \le i \\ p_{i}^{2} \le n}} \sum_{\substack{c \ge 1 \\ p_{i}^{c} \le n}} f\left(p_{i}^{c}\right) ([c > 1] + F_{i + 1}\left(n / p_{i}^{c}\right)) + \sum_{\substack{k \le i \\ p_{i} \le n}} f(p_{i}) \\
    &= \sum_{\substack{k \le i \\ p_{i}^{2} \le n}} \sum_{\substack{c \ge 1 \\ p_{i}^{c} \le n}} f\left(p_{i}^{c}\right) ([c > 1] + F_{i + 1}\left(n / p_{i}^{c}\right)) + F_{\mathrm{prime}}(n) - F_{\mathrm{prime}}(p_{k - 1}) \\
    &= \sum_{\substack{k \le i \\ p_{i}^{2} \le n}} \sum_{\substack{c \ge 1 \\ p_{i}^{c + 1} \le n}} \left(f\left(p_{i}^{c}\right) F_{i + 1}\left(n / p_{i}^{c}\right) + f\left(p_{i}^{c + 1}\right)\right) + F_{\mathrm{prime}}(n) - F_{\mathrm{prime}}(p_{k - 1})
\end{aligned}
$$

Bước biến đổi cuối cùng dựa trên thực tế sau: với $c$ thỏa mãn $p_{i}^{c} \le n < p_{i}^{c + 1}$, ta có $p_{i}^{c + 1} > n \iff n / p_{i}^{c} < p_{i} < p_{i + 1}$, do đó $F_{i + 1}\left(n / p_{i}^{c}\right) = 0$.  
Giá trị biên là $F_{k}(n) = 0 (p_{k} > n)$.

Giả sử hiện tại đã tính được tất cả các giá trị $F_{\mathrm{prime}}(n)$, khi đó có hai cách để tính tất cả các $F_{k}(n)$:

1.  Tính trực tiếp theo công thức truy hồi.
2.  Duyệt $p$ từ lớn đến nhỏ để chuyển trạng thái; chỉ khi $p^{2} \le n$ thì giá trị cộng thêm mới khác 0, do đó chỉ cần tối ưu bằng tổng hậu tố theo công thức truy hồi.

Bây giờ xét cách tính $F_{\mathrm{prime}}{(n)}$.  
Quan sát quá trình tính $F_{k}(n)$, dễ thấy $F_{\mathrm{prime}}$ có duy nhất $O(\sqrt{n})$ điểm giá trị hữu ích là $1, 2, \dots, \left\lfloor\sqrt{n}\right\rfloor, n / \sqrt{n}, \dots, n / 2, n$.  
Thông thường, $f(p)$ là một đa thức bậc thấp theo $p$, có thể biểu diễn dưới dạng $f(p) = \sum a_{i} p^{c_{i}}$.  
Khi đó với mỗi $p^{c_{i}}$, đóng góp của nó vào $F_{\mathrm{prime}}(n)$ chính là $a_{i} \sum_{2 \le p \le n} p^{c_{i}}$.  
Xét riêng đóng góp của từng $p^{c_{i}}$, bài toán trở thành: cho $n, s, g(p) = p^{s}$, với mọi $m = n / i$, tính $\sum_{p \le m} g(p)$.

???+ tip "Lưu ý"
    $g(p) = p^{s}$ là hàm hoàn toàn nhân tính!

Do đó đặt $G_{k}(n) := \sum_{i = 2}^{n} \left[p_{k} < \operatorname{lpf}(i) \lor \operatorname{isprime}(i)\right] g(i)$, tức tổng các giá trị $g$ của những số còn lại sau lượt sàng thứ $k$ của sàng Eratosthenes.  
Với một hợp số $x \le n$, chắc chắn có $\operatorname{lpf}(x) \le \sqrt{x} \le \sqrt{n}$. Gọi $p_{\ell(n)}$ là số nguyên tố lớn nhất không vượt quá $\sqrt{n}$, thì $\sum_{2\le p\le n}g(p) = G_{\ell(n)}(n)$, tức là sau khi thực hiện $\ell$ lượt sàng Eratosthenes thì các số còn lại đều là số nguyên tố.
Xét giá trị biên của $G$, hiển nhiên là $G_{0}(n) = \sum_{i = 2}^{n} g(i)$. (Bạn còn nhớ chứ? Ta đã đặc biệt quy ước $p_{0} = 1$)  
Về bước chuyển trạng thái, xét quá trình sàng Eratosthenes và phân tích riêng đóng góp của từng phần, ta có:

1.  Với phần $n < p_{k}^{2}$, giá trị $G$ không đổi, tức $G_{k}(n) = G_{k - 1}(n)$.
2.  Với phần $p_{k}^{2} \le n$, các số bị sàng đi chắc chắn có ước nguyên tố $p_{k}$, tức $-g(p_{k}) G_{k - 1}(n / p_{k})$.
3.  Ở phần thứ hai, do $p_{k}^{2} \le n \iff p_{k} \le n / p_{k}$, các số $i$ thỏa mãn $\operatorname{lpf}(i) < p_{k}$ đã bị trừ thừa. Phần này cần được cộng bù lại, tức $g(p_{k}) G_{k - 1}(p_{k - 1})$.

Vậy ta có:

$$
G_{k}(n) = G_{k - 1}(n) - \left[p_{k}^{2} \le n\right] g(p_{k}) (G_{k - 1}(n / p_{k}) - G_{k - 1}(p_{k - 1}))
$$

## Phân tích độ phức tạp

Đối với việc tính $F_{k}(n)$, độ phức tạp thời gian của cách thứ nhất đã được chứng minh là $O\left(n^{1 - \epsilon}\right)$ (xem mục 2.3 trong bài báo đội tuyển quốc gia của Chu Chấn Đình [《一些特殊的数论函数求和问题》 (Một số bài toán tính tổng hàm số học đặc biệt)](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2018%E8%AE%BA%E6%96%87%E9%9B%86.pdf));  
Đối với cách thứ hai, bản chất của nó chính là phần thứ hai của sàng Châu Các (Zhouge Sieve), cũng được đề cập trong bài báo của Nhậm Chi Châu [《积性函数求和的几种方法》 (Một số phương pháp tính tổng hàm nhân tính)](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2016%E8%AE%BA%E6%96%87%E9%9B%86.pdf) (mục 6.5.4), và độ phức tạp thời gian được chứng minh là $O\left(\frac{n^{\frac{3}{4}}}{\log{n}}\right)$.

Đối với việc tính $F_{\mathrm{prime}}(n)$, thực chất cách cài đặt của nó giống hệt phần thứ nhất của sàng Châu Các.  
Xét với mỗi $m = n / i$, chỉ khi duyệt qua các $p_{k}$ thỏa mãn $p_{k}^{2} \le m$ để chuyển trạng thái mới đóng góp vào độ phức tạp thời gian, do đó độ phức tạp thời gian có thể ước lượng như sau:

$$
\begin{aligned}
    T(n)
    &= \sum_{i^{2} \le n} O\left(\pi\left(\sqrt{i}\right)\right) + \sum_{i^{2} \le n} O\left(\pi\left(\sqrt{\frac{n}{i}}\right)\right) \\
    &= \sum_{i^{2} \le n} O\left(\frac{\sqrt{i}}{\ln{\sqrt{i}}}\right) + \sum_{i^{2} \le n} O\left(\frac{\sqrt{\frac{n}{i}}}{\ln{\sqrt{\frac{n}{i}}}}\right) \\
    &= O\left(\int_{1}^{\sqrt{n}} \frac{\sqrt{\frac{n}{x}}}{\log{\sqrt{\frac{n}{x}}}} \mathrm{d} x\right) \\
    &= O\left(\frac{n^{\frac{3}{4}}}{\log{n}}\right)
\end{aligned}
$$

Về độ phức tạp không gian, có thể thấy dù là $F_{k}$ hay $F_{\mathrm{prime}}$, chúng đều chỉ lấy giá trị tại các điểm hữu hiệu $n / i$, tổng cộng có $O(\sqrt{n})$ điểm; chỉ cần lưu lại các giá trị hữu hiệu này là có thể tối ưu độ phức tạp không gian xuống $O(\sqrt{n})$.

Trước hết, thông qua một lần chia khối số học (sqrt decomposition) có thể thu được tất cả các giá trị hữu hiệu, lưu bằng một mảng $\text{lis}$ có kích thước $O(\sqrt{n})$. Với giá trị hữu hiệu $v$, ký hiệu $\text{id}(v)$ là chỉ số của $v$ trong $\text{lis}$, dễ thấy: với mọi giá trị hữu hiệu $v$, $\text{id}(v) \le \sqrt{n}$.

Sau đó xét riêng các giá trị hữu hiệu nhỏ hơn hoặc bằng $\sqrt{n}$ và lớn hơn $\sqrt{n}$: với các giá trị hữu hiệu $v \le \sqrt{n}$, dùng một mảng $\text{le}$ để lưu $\text{id}(v)$, tức $\text{le}_v = \text{id}(v)$; với các giá trị hữu hiệu $v > \sqrt{n}$, dùng một mảng $\text{ge}$ để lưu $\text{id}(v)$, do $v$ quá lớn nên mượn $v' = n / v < \sqrt{n}$ để lưu $\text{id}(v)$, tức $\text{ge}_{v'} = \text{id}(v)$.

Như vậy, có thể sử dụng hai mảng kích thước $O(\sqrt{n})$ để lưu $\text{id}$ của tất cả các giá trị hữu hiệu và truy vấn trong $O(1)$. Khi tính $F_{k}$ hoặc $F_{\mathrm{prime}}$, dùng $\text{id}$ của giá trị hữu hiệu thay cho chính giá trị đó làm chỉ số mảng, nhờ đó tối ưu độ phức tạp không gian xuống $O(\sqrt{n})$.

## Quy trình

Khi tính $F_{k}(n)$, trong lúc cài đặt ta thường chọn cách thứ nhất có độ khó cài đặt thấp hơn, và khi kích thước dữ liệu nhỏ thì cách này thường hoạt động tốt hơn cách thứ hai;

Khi tính $F_{\mathrm{prime}}(n)$, chỉ cần cài đặt trực tiếp theo công thức truy hồi.

Với $p_{k}^{2} \le n$, có thể dùng sàng tuyến tính để tiền xử lý $s_{k} := F_{\mathrm{prime}}(p_{k})$ nhằm thay thế cho $F_{\mathrm{prime}}(p_{k - 1})$ trong công thức truy hồi của $F_{k}$.  
Tương ứng, $G_{k - 1}(p_{k - 1}) = \sum_{i = 1}^{k - 1} g(p_{i})$ trong công thức truy hồi của $G$ cũng có thể tiền xử lý bằng phương pháp này.

Khi dùng Extended Eratosthenes Sieve để tính tổng tiền tố của **hàm nhân tính** $f$, cần làm rõ các điểm sau:

-   Cách sàng nhanh (thường là độ phức tạp thời gian tuyến tính) $\sqrt{n}$ giá trị đầu tiên của $f$;
-   Biểu diễn đa thức của $f(p)$;
-   Cách tính nhanh $f(p^{c})$.

Sau khi làm rõ các điểm trên, chỉ cần cài đặt tuần tự các phần sau:

1.  Sàng các số nguyên tố trong $[1, \sqrt{n}]$ và $\sqrt{n}$ giá trị đầu tiên của $f$;
2.  Với từng hạng tử trong biểu diễn đa thức của $f(p)$, sàng ra $G$ tương ứng rồi gộp lại để thu được toàn bộ $O(\sqrt{n})$ điểm giá trị hữu ích của $F_{\mathrm{prime}}$;
3.  Cài đặt đệ quy theo công thức truy hồi của $F_{k}$ để tính $F_{1}(n)$.

## Bài tập ví dụ

???+ example "[Luogu P4213 【Mẫu】 Sàng Đỗ Giáo](https://www.luogu.com.cn/problem/P4213)"
    Tính $\displaystyle \sum_{i = 1}^{n} \varphi(i)$ và $\displaystyle \sum_{i = 1}^{n} \mu(i)$.

??? note "Lời giải"
    Đối với việc tính tổng tiền tố của $\varphi(i)$, trước hết dễ thấy $f(p) = p - 1$. Với hạng tử bậc nhất $(p)$ của $f(p)$, ta có $g(p) = p, G_{0}(n) = \sum_{i = 2}^{n} g(i) = \frac{(n + 2) (n - 1)}{2}$; với hạng tử hằng số $(-1)$ của $f(p)$, ta có $g(p) = -1, G_{0}(n) = \sum_{i = 2}^{n} g(i) = -n + 1$. Sàng hai lần rồi cộng lại sẽ thu được toàn bộ $O(\sqrt{n})$ điểm giá trị cần thiết của $F_{\mathrm{prime}}$.
    
    Đối với việc tính tổng tiền tố của $\mu(i)$, dễ thấy $f(p) = -1$. Khi đó $g(p) = -1, G_{0}(n) = \sum_{i = 2}^{n} g(i) = -n + 1$. Sàng trực tiếp sẽ thu được toàn bộ $O(\sqrt{n})$ điểm giá trị cần thiết của $F_{\mathrm{prime}}$.

???+ example "[LOJ 6053 Hàm đơn giản](https://loj.ac/p/6053)"
    Cho hàm $f(n)$:
    
    $$
    f(n) = \begin{cases}
        1 & n = 1 \\
        p \operatorname{xor} c & n = p^{c} \\
        f(a)f(b) & n = ab \land a \perp b
    \end{cases}
    $$
    
    Tính $\displaystyle \sum_{i = 1}^{n} f(i)$.

??? note "Lời giải"
    Dễ thấy $f(p) = p - 1 + 2[p = 2]$. Khi đó chỉ cần sàng theo phương pháp sàng $\varphi$, rồi xét riêng trường hợp của $2$.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/math/code/min-25/min-25_1.cpp"
    ```
