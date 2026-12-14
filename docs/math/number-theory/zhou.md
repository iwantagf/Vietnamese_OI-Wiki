author: Early0v0

## Kiến thức nền tảng

-   [Hàm nhân tính](./basic.md#hàm-nhân-tính)

## Định nghĩa

Sàng Châu Các là một thuật toán sàng có thể tính tổng tiền tố của phần lớn các hàm nhân tính với độ phức tạp thời gian dưới tuyến tính (sublinear).

Dưới đây sẽ lấy việc tính $\displaystyle\sum_{i=1}^nf(i)$ làm ví dụ để trình bày cụ thể nguyên lý của Sàng Châu Các.

## Quy ước

-   $\mathbb P$ biểu thị tập hợp các số nguyên tố, $p_i$ biểu thị số nguyên tố thứ $i$.
-   $m$ biểu thị số lượng số nguyên tố không vượt quá $\sqrt n$.

## Yêu cầu

Khi $p\in\mathbb P,c\in\mathbb N$, $f(p^c)$ là một đa thức bậc thấp theo $p$.

## Ý tưởng

-   Đối với mọi số nguyên trong $[1,n]$, nó có tối đa một ước nguyên tố $>\sqrt n$.
-   Tận dụng tính chất $\left\lfloor\dfrac ni\right\rfloor(i\in[1,n]\cap\mathbb N)$ chỉ có khoảng $\sqrt n$ giá trị khác nhau để giảm độ phức tạp thời gian.

## Quá trình

Chia tất cả các số nguyên trong $[1,n]$ thành hai loại dựa trên việc chúng có ước nguyên tố $>\sqrt n$ hay không:

$$
\sum_{i=1}^nf(i)=\sum_{i=1}^n\left[\exists d\in(\sqrt n,n]\cap\mathbb P,d\mid i\right]f(i)+\sum_{i=1}^n\left[\forall d\in(\sqrt n,n]\cap\mathbb P,d\nmid i\right]f(i)
$$

Đối với nửa đầu, duyệt ước nguyên tố lớn nhất, theo tính chất của hàm nhân tính ta có thể biến đổi thành:

$$
\sum_{i=1}^nf(i)=\sum_{i=1}^{\sqrt n}f(i)\cdot\left(\sum_{d=\lfloor\sqrt n\rfloor+1}^{\lfloor\frac ni\rfloor}[d\in\mathbb P]f(d)\right)+\sum_{i=1}^n\left[\forall d\in(\sqrt n,n]\cap\mathbb P,d\nmid i\right]f(i)
$$

Hai phần trước và sau có thể được tính riêng biệt.

### Part 1

> Tính $\displaystyle\sum_{i=1}^{\sqrt n}f(i)\cdot\left(\sum_{d=\lfloor\sqrt n\rfloor+1}^{\lfloor\frac ni\rfloor}[d\in\mathbb P]f(d)\right)$.

Xét việc duyệt $i$, sau đó tính phần trong ngoặc trong $O(1)$.

Đặt $\displaystyle g(t,l)=\sum_{i=1}^l[\forall j\in[1,t],\gcd(i,p_j)=1]f(i)$, tức là tổng các giá trị $f$ của những số trong $[1,l]$ nguyên tố cùng nhau với tất cả $p_1,p_2,\dots,p_t$.

Khi đó, phép tính của Part 1 trở thành $\displaystyle\sum_{i=1}^{\sqrt n}f(i)\cdot\left(g\left(m,\left\lfloor\frac ni\right\rfloor\right)-1\right)$.

Trường hợp cơ sở $g(0,l)=\sum_{i=1}^lf(i)$, công thức chuyển trạng thái $g(t,l)=g(t-1,l)-f(p_t)\cdot g\left(t-1,\left\lfloor\frac l{p_t}\right\rfloor\right)$.

$l$ có tổng cộng khoảng $\sqrt n$ giá trị khác nhau, với mỗi giá trị cần duyệt các ước nguyên tố của nó, nên độ phức tạp là $\displaystyle O\left(\frac{\sqrt n}{\ln\sqrt n}\cdot\sqrt n\right)= O\left(\frac n{\log n}\right)$, cần được tối ưu.

Lưu ý rằng khi $p_{t+1}>l$, số thỏa mãn điều kiện chỉ có $1$, nên lúc này $g(t,l)=f(1)=1$.

Thay vào công thức truy hồi ta được: khi $p_t^2>l$, $g(t,l)=g(t-1,l)-f(p_t)$.

Vì vậy, một khi phát hiện $p_t^2>l$ thì dừng chuyển trạng thái, ký hiệu $t$ lúc này là $t_l$, khi đó $\forall t>t_l,g(t,l)=g(t_l,l)-\sum_{i=t_l+1}^{t}f(p_i)$.

Tiền xử lý mảng cộng dồn (Prefix Sum) giá trị $f$ của các số nguyên tố là có thể tính nhanh $g$, độ phức tạp thời gian được tối ưu xuống $O\left(\dfrac{n^{\frac34}}{\log n}\right)$.

### Part 2

> Tính $\displaystyle\sum_{i=1}^n\left[\forall d\in(\sqrt n,n]\cap\mathbb P,d\nmid i\right]f(i)$.

Đặt $\displaystyle h(t,l)=\sum_{i=1}^l\left[i=\prod_{j=t}^mp_j^{c_j},c_j\in\mathbb N\right]f(i)$, tức là tổng các giá trị $f$ của tất cả các số trong $[1,l]$ chỉ chứa các ước nguyên tố $p_t,p_{t+1},\dots,p_m$.

Part 2 chính là tính $h(1,n)$.

Trường hợp cơ sở $h(m+1,l)=1$, công thức chuyển trạng thái $\displaystyle h(t,l)=h(t+1,l)+\sum_{c\in\mathbb N^*}f(p_t^c)\cdot h\left(t+1,\left\lfloor\frac l{p_t^c}\right\rfloor\right)$.

$l$ có tổng cộng khoảng $\sqrt n$ giá trị khác nhau, nên độ phức tạp nếu chuyển trạng thái trực tiếp là $\displaystyle O\left(\sqrt n\cdot\frac{\sqrt n}{\ln\sqrt n}\right)= O\left(\frac n{\log n}\right)$, cần được tối ưu.

Tương tự cách tối ưu của $g$, lưu ý rằng khi $p_t>l$, số có thể tạo thành từ $p_t,p_{t+1},\dots,p_m$ chỉ có $1$, lúc này $h(t,l)=f(1)=1$.

Tương tự, suy ra $\forall p_t^2>l,h(t,l)=h(t+1,l)+f(p_t)$.

Vì vậy, một khi phát hiện $p_t^2>l$ thì dừng chuyển trạng thái, ký hiệu $t$ lúc này là $t_l$, sau đó khi cần dùng đến $h$, chỉ cần cộng thêm $\displaystyle\sum_{i=p_{t_l}}^{\min(l,\sqrt n)}[i\in\mathbb P]f(i)$ vào giá trị $h$ lúc này là được.

Độ phức tạp thời gian được tối ưu xuống $O\left(\dfrac{n^{\frac34}}{\log n}\right)$.

### Tính tổng

Sau khi tính được đáp án của Part 1 và Part 2, cộng chúng lại chính là $\displaystyle\sum_{i=1}^nf(i)$.

## Tài liệu tham khảo

[Ghi chú học tập Sàng tuyến tính hàm nhân tính / Sàng Đỗ Giáo / Sàng Châu Các | Bill Yang's Blog](https://blog.bill.moe/multiplicative-function-sieves-notes)
