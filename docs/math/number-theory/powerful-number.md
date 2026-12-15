## Định nghĩa

Sàng Powerful Number (sau đây viết tắt là PN) tương tự như Sàng Đỗ Giáo (Dujiao), hay nói cách khác là một mở rộng của Sàng Đỗ Giáo, có thể dùng để tính tổng tiền tố của một số hàm nhân tính.

**Yêu cầu**:

-   Tồn tại một hàm $g$ thỏa mãn:
    -   $g$ là hàm nhân tính.
    -   $g$ dễ tính tổng tiền tố.
    -   Với mọi số nguyên tố $p$, $g(p) = f(p)$.

Giả sử hiện tại cần tính tổng tiền tố của hàm nhân tính $f$: $F(n) = \sum_{i=1}^{n} f(i)$.

## Powerful Number

**Định nghĩa**: Với số nguyên dương $n$, ký hiệu phân tích thừa số nguyên tố của $n$ là $n = \prod_{i=1}^{m} p_{i}^{e_{i}}$. $n$ là PN khi và chỉ khi $\forall 1 \le i \le m, e_{i} > 1$.

**Tính chất 1**: Mọi PN đều có thể biểu diễn dưới dạng $a^{2}b^{3}$.

**Chứng minh**: Nếu $e_i$ là số chẵn, ta gộp $p_{i}^{e_{i}}$ vào $a^{2}$; nếu $e_i$ là số lẻ, ta gộp $p_{i}^{3}$ vào $b^{3}$ trước, rồi gộp $p_{i}^{e_{i}-3}$ vào $a^{2}$.

**Tính chất 2**: Có tối đa $O(\sqrt{n})$ số PN không vượt quá $n$.

**Chứng minh**: Xét việc duyệt $a$, sau đó xét số lượng $b$ thỏa mãn điều kiện, ta có số lượng PN xấp xỉ bằng

$$
\int_{1}^{\sqrt{n}} \sqrt[3]{\frac{n}{x^2}} \mathrm{d}x = O(\sqrt{n})
$$

Vậy làm thế nào để tìm tất cả các PN không vượt quá $n$? Dùng sàng tuyến tính để tìm tất cả các số nguyên tố không vượt quá $\sqrt{n}$, sau đó dùng DFS tìm kiếm số mũ của từng số nguyên tố. Do có tối đa $O(\sqrt{n})$ số PN không vượt quá $n$, nên ta chỉ cần tìm kiếm tối đa $O(\sqrt{n})$ lần.

## Sàng PN

Trước tiên, xây dựng một hàm nhân tính $g$ dễ tính tổng tiền tố, đồng thời thỏa mãn với mọi số nguyên tố $p$, $g(p) = f(p)$. Ký hiệu $G(n) = \sum_{i=1}^{n} g(i)$.

Tiếp theo, xây dựng hàm $h = f / g$, ở đây $/$ biểu thị phép chia tích chập Dirichlet. Theo tính chất của tích chập Dirichlet, ta biết $h$ cũng là hàm nhân tính, do đó $h(1) = 1$. Ta có $f = g * h$, ở đây $*$ biểu thị tích chập Dirichlet.

Với số nguyên tố $p$, $f(p) = g(1)h(p) + g(p)h(1) = h(p) + g(p) \implies h(p) = 0$. Dựa vào $h(p)=0$ và việc $h$ là hàm nhân tính, có thể suy ra với số $n$ không phải PN thì $h(n) = 0$, tức là $h$ chỉ nhận giá trị hữu hiệu tại các PN.

Bây giờ, theo $f = g * h$, ta có

$$
\begin{aligned}
F(n) &= \sum_{i = 1}^{n} f(i)\\
     &= \sum_{i = 1}^{n} \sum_{d|i} h(d) g\left(\frac{i}{d}\right)\\
     &= \sum_{d=1}^{n} \sum_{i=1}^{\lfloor \frac{n}{d}\rfloor} h(d) g(i)\\
     &= \sum_{d=1}^{n} h(d) \sum_{i=1}^{\lfloor \frac{n}{d}\rfloor}  g(i) \\
     &= \sum_{d=1}^{n} h(d) G\left(\left\lfloor \frac{n}{d}\right\rfloor\right)\\
     &= \sum_{\substack{d=1 \\ d \text{ is PN}}}^{n}h(d) G\left(\left\lfloor \frac{n}{d}\right\rfloor\right)
\end{aligned}
$$

Tìm tất cả các PN trong $O(\sqrt{n})$, tính tất cả các giá trị hữu hiệu của $h$. Để tính các giá trị hữu hiệu của $h$, chỉ cần tính tất cả các giá trị tại $h(p^c)$, sau đó dựa vào tính chất hàm nhân tính của $h$ để suy ra toàn bộ giá trị hữu hiệu của $h$. Bây giờ với mỗi giá trị hữu hiệu $d$, tính $h(d)G\left(\left\lfloor \dfrac{n}{d} \right\rfloor\right)$ rồi cộng dồn lại sẽ thu được $F(n)$.

Dưới đây xét việc tính $h(p^c)$, có tất cả hai cách: cách thứ nhất là suy ra trực tiếp công thức tính $h(p^c)$ chỉ phụ thuộc vào $p, c$, rồi tính $h(p^c)$ theo công thức; cách thứ hai là dựa vào $f = g * h$ có $f(p^c) = \sum_{i=0}^c g(p^i)h(p^{c-i})$, chuyển vế thu được $h(p^c) = f(p^c) - \sum_{i=1}^{c}g(p^i)h(p^{c-i})$, từ đó có thể duyệt số nguyên tố $p$ rồi duyệt số mũ $c$ để giải ra toàn bộ $h(p^c)$.

### Quy trình

1.  Xây dựng $g$
2.  Xây dựng phương pháp tính nhanh $G$
3.  Tính $h(p^c)$
4.  Tìm kiếm PN, cộng dồn đáp án trong quá trình tìm kiếm
5.  Thu được kết quả

Đối với bước 3, có thể tính trực tiếp theo công thức, có thể dùng phương pháp duyệt để tiền xử lý lưu bảng, hoặc khi tìm kiếm tới đâu mới suy ra tới đó.

### Tính chất

Lấy cách thứ hai để tính $h(p^c)$ làm ví dụ để phân tích. Có thể chia thành hai phần là tính $h(p^c)$ và tìm kiếm để phân tích.

Đối với phần thứ nhất, do số lượng số nguyên tố trong phạm vi $O(\sqrt{n})$ là $O\left(\dfrac{\sqrt{n}}{\log n}\right)$, số mũ $c$ của mỗi số nguyên tố $p$ tối đa là $\log n$, và việc tính $h(p^c)$ cần lặp $(c - 1)$ lần, từ đó độ phức tạp thời gian của phần thứ nhất là $O\left(\dfrac{\sqrt{n}}{\log n} \cdot \log n \cdot \log n\right) = O(\sqrt{n}\log{n})$, và đây là một cận trên khá lỏng. Tùy theo từng bài toán mà có thể thêm các tối ưu hóa khác nhau để giảm độ phức tạp thời gian của phần thứ nhất.

Đối với phần tìm kiếm, do có tối đa $O(\sqrt{n})$ số PN không vượt quá $n$, nên ta tìm kiếm tối đa $O(\sqrt{n})$ lần. Với mỗi PN, tùy theo phương pháp tính $G$ khác nhau mà độ phức tạp thời gian cũng khác nhau. Ví dụ, giả sử độ phức tạp thời gian để tính $G\left(\left\lfloor \dfrac{n}{d}\right\rfloor\right)$ là $O(1)$, thì độ phức tạp của phần thứ hai là $O(\sqrt{n})$.

Đặc biệt, nếu dùng Sàng Đỗ Giáo để tính $G\left(\left\lfloor \dfrac{n}{d}\right\rfloor\right)$, thì độ phức tạp thời gian của phần thứ hai chính là độ phức tạp thời gian của Sàng Đỗ Giáo, tức là $O(n^{\frac{2}{3}})$. Bởi vì nếu tính trước $G(n)$ một lần, đồng thời tối ưu trước bằng sàng tuyến tính và dùng cấu trúc dữ liệu hỗ trợ truy cập ngẫu nhiên nhanh (như `std::map` và `std::unordered_map` trong C++) để lưu lại các giá trị lớn, thì các giá trị $G\left(\left\lfloor \dfrac{n}{d}\right\rfloor\right)$ được dùng trong quá trình Sàng Đỗ Giáo đều đã được lưu trong sàng tuyến tính hoặc trong `std::map`; điều này có thể kiểm chứng trực tiếp bằng chương trình.

Đối với độ phức tạp không gian, nút thắt cổ chai nằm ở việc lưu trữ $h(p^c)$. Nếu dùng mảng hai chiều $a$ để lưu, trong đó $a_{i,j}$ biểu thị giá trị của $h(p_i^j)$, thì độ phức tạp không gian là $O\left(\dfrac{\sqrt{n}}{\log n} \cdot \log n\right) = O(\sqrt{n})$.

## Bài tập ví dụ

### [Luogu P5325 \[Mẫu\] Sàng Min\_25](https://www.luogu.com.cn/problem/P5325)

**Đề bài**: Cho hàm nhân tính $f(p^k) = p^k(p^k-1)$, hãy tính $\sum_{i=1}^{n} f(i)$.

Dễ thấy $f(p) = p(p-1) = \operatorname{id}(p)\varphi(p)$, xây dựng $g(n) = \operatorname{id}(n)\varphi(n)$.

Xét việc sử dụng Sàng Đỗ Giáo để tính $G(n)$, theo $(\operatorname{id}\cdot \varphi) * \operatorname{id} = \operatorname{id}_2$ ta thu được $G(n)= \sum_{i=1}^{n} i^2 - \sum_{d=2}^{n} d \cdot G\left(\left\lfloor \dfrac{n}{d} \right\rfloor\right)$.

Sau đó giá trị của $h(p^k)$ có thể duyệt để tính, phương pháp này không trình bày lại nữa.

Ngoài ra, bài này còn có thể suy ra trực tiếp công thức $h(p^k)$ chỉ phụ thuộc vào $p, k$, quá trình như sau:

$$
\begin{aligned}
& f(p^k) = \sum_{i=0}^{k} g(p^{k-i})h(p^i)\\
\iff & p^k(p^k-1) = \sum_{i=0}^{k} p^{k-i}\varphi(p^{k-i}) h(p^i)\\
\iff & p^k(p^k-1) = \sum_{i=0}^{k} p^{2k-2i-1}(p - 1) h(p^i)\\
\iff & p^k(p^k-1) = h(p^k) + \sum_{i=0}^{k-1} p^{2k-2i-1}(p - 1) h(p^i)\\
\iff & h(p^k) = p^k(p^k-1) - \sum_{i=0}^{k-1} p^{2k-2i-1}(p - 1) h(p^i)\\
\iff & h(p^k) - p^2h(p^{k-1}) = p^{k}(p^k-1)-p^{k+1}(p^{k-1}-1) - p(p-1)h(p^{k-1})\\
\iff & h(p^k) - ph(p^{k-1}) = p^{k+1} - p^k\\
\iff & \frac{h(p^k)}{p^k} - \frac{h(p^{k-1})}{p^{k-1}} = p - 1\\
\end{aligned}
$$

Lại dựa vào $h(p) = 0$, thông qua phép cộng dồn sai phân có thể suy ra $h(p^k) = (k-1)(p-1)p^k$.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/powerful-number/powerful-number_1.cpp"
    ```

### [「LOJ #6053」Hàm đơn giản](https://loj.ac/problem/6053)

Cho $f(n)$:

$$
f(n) =
\begin{cases}
1 & n = 1 \\
p \oplus c & n=p^c \\
f(a)f(b) & n=ab \text{ and } a \perp b
\end{cases}
$$

Dễ thấy:

$$
f(p) =
\begin{cases}
p + 1 & p = 2 \\
p - 1 & \text{otherwise} \\
\end{cases}
$$

Xây dựng $g$ là

$$
g(n) =
\begin{cases}
3 \varphi(n) & 2 \mid n \\
\varphi(n) & \text{otherwise} \\
\end{cases}
$$

Dễ chứng minh $g(p) = f(p)$ và $g$ là hàm nhân tính.

Dưới đây xét việc tính $G(n)$.

$$
\begin{aligned}
G(n)
&= \sum_{i=1}^{n}[i \bmod 2 = 1] \varphi(i) + 3 \sum_{i=1}^{n}[i \bmod 2 = 0] \varphi(i)\\
&= \sum_{i=1}^{n} \varphi(i) + 2\sum_{i=1}^{n} [i \bmod 2 = 0]\varphi(i) \\
&= \sum_{i=1}^{n} \varphi(i) + 2\sum_{i=1}^{\lfloor \frac{n}{2} \rfloor} \varphi(2i)
\end{aligned}
$$

Ký hiệu $S_1(n) = \sum_{i=1}^{n} \varphi(i)$, $S_2(n) = \sum_{i=1}^{n} \varphi(2i)$, khi đó $G(n) = S_1(n) + 2S_2\left(\left\lfloor \dfrac{n}{2} \right\rfloor\right)$.

Khi $2 \mid n$, ta có

$$
\begin{aligned}
S_2(n)
&= \sum_{i=1}^{n} \varphi(2i) \\
&= \sum_{i=1}^{\frac{n}{2}} (\varphi(2(2i-1)) + \varphi(2(2i))) \\
&= \sum_{i=1}^{\frac{n}{2}} (\varphi(2i-1) + 2\varphi(2i)) \\
&= \sum_{i=1}^{\frac{n}{2}} (\varphi(2i-1) + \varphi(2i)) + \sum_{i=1}^{\frac{n}{2}} \varphi(2i) \\
&= \sum_{i=1}^{n} \varphi(i) + S_2\left(\frac{n}{2}\right)\\
&= S_1(n) + S_2\left(\left\lfloor \frac{n}{2} \right\rfloor\right)\\
\end{aligned}
$$

Khi $2 \nmid n$, ta có

$$
\begin{aligned}
S_2(n)
&= S_2(n-1) + \varphi(2n) \\
&= S_2(n-1) + \varphi(n) \\
&= \sum_{i=1}^{n-1} \varphi(i) + S_2\left(\frac{n-1}{2}\right) + \varphi(n)\\
&= S_1(n) + S_2\left(\left\lfloor \frac{n}{2} \right\rfloor\right)\\
\end{aligned}
$$

Tổng hợp lại, ta có $S_2(n) = S_1(n) + S_2\left(\left\lfloor \dfrac{n}{2} \right\rfloor\right)$.

$S_1$ có thể tính bằng Sàng Đỗ Giáo, $S_2$ suy ra trực tiếp theo công thức, như vậy $G$ cũng có thể tính được.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/math/code/powerful-number/powerful-number_2.cpp"
    ```

## Bài tập

-   [PE708 Twos are all you need](https://projecteuler.net/problem=708)
-   [PE639 Summing a multiplicative function](https://projecteuler.net/problem=639)
-   [PE484 Arithmetic Derivative](https://projecteuler.net/problem=484)

## Tài liệu tham khảo

-   [破壁人五号 - Powerful number 筛略解](https://www.cnblogs.com/wallbreaker5th/p/13901487.html)
-   [command\_block - 杜教筛（+ 贝尔级数 + powerful number）](https://www.luogu.com.cn/blog/command-block/du-jiao-shai)
