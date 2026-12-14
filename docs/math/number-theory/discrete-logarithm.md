## Định nghĩa

Kiến thức tiên quyết: [Bậc và căn nguyên thủy](./primitive-root.md).

Logarit rời rạc được định nghĩa tương tự như logarit thông thường. Lấy một modulo nguyên dương $m$ có căn nguyên thủy, gọi một căn nguyên thủy của nó là $g$. Với mọi số nguyên $a$ thỏa mãn $(a,m)=1$, ta biết rằng luôn tồn tại duy nhất một số nguyên $0\leq k<\varphi(m)$ sao cho

$$
g^k\equiv a\pmod m
$$

Ta gọi $k$ này là logarit rời rạc cơ số $g$ theo modulo $m$, ký hiệu là $k=\operatorname{ind}_g a$; nếu không gây nhầm lẫn, có thể viết gọn là $\operatorname{ind} a$.

Hiển nhiên $\operatorname{ind}_g 1=0$, $\operatorname{ind}_g g=1$.

## Tính chất

Các tính chất của logarit rời rạc cũng có nhiều điểm tương đồng với logarit.

???+ note "Tính chất"
    Giả sử $g$ là căn nguyên thủy theo modulo $m$, $(a,m)=(b,m)=1$, khi đó:
    
    1.  $\operatorname{ind}_g(ab)\equiv\operatorname{ind}_g a+\operatorname{ind}_g b\pmod{\varphi(m)}$
    
        Suy ra $(\forall n\in\mathbf{N}),~~\operatorname{ind}_g a^n\equiv n\operatorname{ind}_g a\pmod{\varphi(m)}$
    2.  Nếu $g_1$ cũng là một căn nguyên thủy theo modulo $m$, thì $\operatorname{ind}_g a\equiv\operatorname{ind}_{g_1}a \cdot \operatorname{ind}_g g_1\pmod{\varphi(m)}$
    3.  $a\equiv b\pmod m\iff \operatorname{ind}_g a=\operatorname{ind}_g b$

???+ note "Chứng minh"
    1.  $g^{\operatorname{ind}_g(ab)}\equiv ab\equiv g^{\operatorname{ind}_g a}g^{\operatorname{ind}_g b}\equiv g^{\operatorname{ind}_g a+\operatorname{ind}_g b}\pmod m$
    2.  Đặt $x=\operatorname{ind}_{g_1}a$, khi đó $a\equiv g_1^x\pmod m$. Lại đặt $y=\operatorname{ind}_g g_1$, khi đó $g_1\equiv g^y\pmod m$.
    
        Do đó $a\equiv g^{xy}\pmod m$, tức là $\operatorname{ind}_g a\equiv xy\equiv\operatorname{ind}_{g_1}a \cdot \operatorname{ind}_g g_1\pmod{\varphi(m)}$
    3.  Nhận thấy
    
        $$
        \begin{aligned}
            \operatorname{ind}_g a=\operatorname{ind}_g b&\iff \operatorname{ind}_g a\equiv\operatorname{ind}_g b\pmod{\varphi(m)}\\
            &\iff g^{\operatorname{ind}_g a}\equiv g^{\operatorname{ind}_g b}\pmod m\\
            &\iff a\equiv b\pmod m
        \end{aligned}
        $$

## Thuật toán bước lớn bước nhỏ (Baby-step Giant-step)

Hiện tại bài toán logarit rời rạc vẫn chưa có thuật toán cổ điển chạy trong thời gian đa thức (kích thước đầu vào của bài toán logarit rời rạc là số chữ số của dữ liệu đầu vào). Trong mật mã học, dựa trên đặc điểm này người ta đã thiết kế nhiều thuật toán mã hóa bất đối xứng, chẳng hạn như [Ed25519](https://en.wikipedia.org/wiki/EdDSA#Ed25519).

Trong lập trình thi đấu, BSGS (baby-step giant-step, thuật toán bước lớn bước nhỏ) thường được dùng để giải bài toán logarit rời rạc. Phát biểu một cách hình thức: với $a,b,m\in\mathbf{Z}^+$, thuật toán này có thể giải phương trình sau trong thời gian $O(\sqrt{m})$:

$$
a^x \equiv b \pmod m
$$

trong đó $a\perp m$. Nghiệm $x$ của phương trình thỏa mãn $0 \le x < m$. (Lưu ý rằng $m$ không nhất thiết là số nguyên tố)

### Mô tả thuật toán

Đặt $x = A \left \lceil \sqrt m \right \rceil - B$, trong đó $0\le A,B \le \left \lceil \sqrt m \right \rceil$, khi đó ta có $a^{A\left \lceil \sqrt m \right \rceil -B} \equiv b \pmod m$. Biến đổi một chút, ta thu được $a^{A\left \lceil \sqrt m \right \rceil} \equiv ba^B \pmod m$.

Ta đã biết $a,b$, vì vậy trước tiên ta có thể tính tất cả các giá trị của vế phải $ba^B$ bằng cách duyệt $B$ và lưu lại bằng `hash`/`map`, sau đó lần lượt tính $a^{A\left \lceil \sqrt m \right \rceil}$ khi duyệt $A$, tìm xem có giá trị $ba^B$ nào bằng nó không, từ đó thu được mọi giá trị $x = A \left \lceil \sqrt m \right \rceil - B$.

Nhận thấy $A,B$ đều không vượt quá $\left \lceil \sqrt m \right \rceil$, nên độ phức tạp thời gian là $\Theta\left  (\sqrt m\right )$; nếu dùng `map` thì nhân thêm một thừa số $\log$.

??? note "Tại sao yêu cầu $a$ và $m$ nguyên tố cùng nhau"
    Lưu ý rằng ta tìm ra $A,B$, và ta cần đảm bảo từ $a^{A\left \lceil \sqrt m \right \rceil} \equiv ba^B \pmod m$ có thể suy ngược lại $a^{A\left \lceil \sqrt m \right \rceil -B} \equiv b \pmod m$. Phương trình sau thu được bằng cách chia cả hai vế của phương trình trước cho $a^B$, nên bắt buộc phải có $a^B \perp m$, tức là $a\perp m$.

## Thuật toán BSGS mở rộng

Với $a,b,m\in\mathbf{Z}^+$, giải phương trình

$$
a^x\equiv b\pmod m
$$

trong đó $a,m$ không nhất thiết nguyên tố cùng nhau.

Khi $(a, m)=1$, $a$ tồn tại nghịch đảo modulo $m$, do đó có thể dùng thuật toán BSGS để giải. Vì vậy ta tìm cách biến chúng trở nên nguyên tố cùng nhau.

Cụ thể, đặt $d_1=(a, m)$. Nếu $d_1\nmid b$ thì phương trình ban đầu vô nghiệm. Ngược lại, ta chia cả phương trình cho $d_1$, thu được

$$
\frac{a}{d_1}\cdot a^{x-1}\equiv \frac{b}{d_1}\pmod{\frac{m}{d_1}}
$$

Nếu $a$ và $\frac{m}{d_1}$ vẫn chưa nguyên tố cùng nhau thì chia tiếp: đặt $d_2=\left(a, \frac{m}{d_1}\right)$. Nếu $d_2\nmid \frac{b}{d_1}$ thì phương trình vô nghiệm; ngược lại chia đồng thời cho $d_2$ để được

$$
\frac{a^2}{d_1d_2}\cdot a^{x-2}≡\frac{b}{d_1d_2} \pmod{\frac{m}{d_1d_2}}
$$

Tương tự, tiếp tục kiểm tra như vậy cho đến khi $a\perp \dfrac{m}{d_1d_2\cdots d_k}$.

Ký hiệu $D=\prod_{i=1}^kd_i$, khi đó phương trình trở thành:

$$
\frac{a^k}{D}\cdot a^{x-k}\equiv\frac{b}{D} \pmod{\frac{m}{D}}
$$

Vì $a\perp\dfrac{m}{D}$, suy ra $\dfrac{a^k}{D}\perp \dfrac{m}{D}$. Như vậy $\dfrac{a^k}{D}$ đã có nghịch đảo modulo, nên ta chuyển nó sang vế phải của phương trình. Đây trở thành một bài toán BSGS thông thường; giải tìm $x-k$ rồi cộng thêm $k$ sẽ thu được nghiệm của phương trình ban đầu.

Lưu ý rằng không loại trừ trường hợp nghiệm nhỏ hơn hoặc bằng $k$, vì vậy trước khi khử thừa số ta duyệt $\Theta(k)$ để kiểm tra trực tiếp $a^i\equiv b \pmod m$, như thế sẽ tránh được trường hợp này.

## Logarit rời rạc nhanh dựa trên tiền xử lý miền giá trị

Thuật toán BSGS ở trên có độ phức tạp thời gian mỗi lần truy vấn là $O(\sqrt m)$, hiệu năng khá thấp khi số lượng truy vấn lớn. Nếu modulo của mỗi lần giải là một số nguyên tố cố định $p$, ta có một thuật toán nhanh dựa trên tiền xử lý miền giá trị.

Ta đã biết $\operatorname{ind}_g(ab)\equiv\operatorname{ind}_g a+\operatorname{ind}_g b\pmod{p-1}$, nên ta có thể chỉ dùng thuật toán BSGS để tính logarit rời rạc cho tất cả các số nguyên tố, còn logarit rời rạc của hợp số thì thông qua công thức này quy về tổng logarit rời rạc của các số nguyên tố đã biết. Khi đó độ phức tạp vẫn chưa tối ưu; ta xét chỉ tiền xử lý một phần logarit rời rạc, cụ thể là tiền xử lý logarit rời rạc từ $1$ đến $L = \lfloor\sqrt p\rfloor + 1$. Lưu ý lúc này kích thước khối $B$ của BSGS **không thể chọn** $O(\sqrt{L})$, vì phần tiền xử lý (chèn vào bảng băm) của BSGS có độ phức tạp là $O(B)$, còn tổng số lần truy vấn là $O(\pi(L))$, nên tổng độ phức tạp thời gian là $O\left(B+\dfrac{\pi(L)p}{B}\right)$; khi đó chọn $B=O(\sqrt{\pi(L)p})$ mới là tối ưu nhất. Theo [định lý số nguyên tố](./prime.md) $\pi(n)\sim\dfrac{n}{\log n}$, tổng độ phức tạp thời gian tiền xử lý có thể cân bằng về $O\left(\dfrac{p^{3/4}}{\log^{1/2} p}\right)$.

Tiếp theo là cách tính đáp án. Giả sử hiện tại cần tìm $\operatorname{ind}_g y$; nếu $y\le L$ thì trả về trực tiếp, ngược lại đặt $p=vy+r$, khi đó $v=\left\lfloor\dfrac{p}{y}\right\rfloor<L$, $r=p\bmod y$, $y=\dfrac{p-r}{v}$, từ đó

$$
\begin{aligned}
\operatorname{ind}_g y &\equiv \operatorname{ind}_g (p-r)-\operatorname{ind}_g v\\
&\equiv \operatorname{ind}_g (-r)-\operatorname{ind}_g v\\
&\equiv \operatorname{ind}_g (p-1)+\operatorname{ind}_g r-\operatorname{ind}_g v \pmod{p-1}.
\end{aligned}
$$

Nhận thấy $\operatorname{ind}_g (p-1)=(p-1)/2$, do đó chỉ cần đệ quy tính logarit rời rạc của $r$ là đủ.

Ta cũng có thể xét một cách biểu diễn khác của $y$: nhận thấy $p=vy+r=(v+1)y+r-y$, suy ra $y=\dfrac{p-r+y}{v+1}$, từ đó

$$
\operatorname{ind}_g y\equiv \operatorname{ind}_g (y-r)-\operatorname{ind}_g (v+1) \pmod{p-1}.
$$

Ta có $v+1 \le L$, nên chỉ cần đệ quy tính logarit rời rạc của $y-r$ là đủ.

Kết hợp cả hai cách tính này, ta có $\min\{r,y-r\}\le \dfrac{y}{2}$, vì vậy chỉ cần đệ quy tính phía nhỏ hơn là có thể đạt được độ phức tạp truy vấn $O(\log p)$.

Đến đây ta thu được một thuật toán có độ phức tạp thời gian là $O\left(\dfrac{p^{3/4}}{\log^{1/2} p}\right)-O(\log p)$.

??? example "[Luogu11175【Mẫu】Logarit rời rạc nhanh dựa trên tiền xử lý miền giá trị](https://www.luogu.com.cn/problem/P11175)"
    ```cpp
    --8<-- "docs/math/code/discrete-logarithm/discrete-logarithm-1.cpp"
    ```

## Bài tập

-   [SPOJ MOD](https://www.spoj.com/problems/MOD/) Mẫu
-   [SDOI2013 Bộ sinh số ngẫu nhiên](https://www.luogu.com.cn/problem/P3306)
-   [SGU261 Discrete Roots](https://codeforces.com/problemsets/acmsguru/problem/99999/261) Mẫu
-   [SDOI2011 Máy tính](https://loj.ac/problem/10214) Mẫu
-   [Luogu4195【Mẫu】exBSGS/Spoj3105 Mod](https://www.luogu.com.cn/problem/P4195) Mẫu
-   [Codeforces - Lunar New Year and a Recursive Sequence](https://codeforces.com/contest/1106/problem/F)
-   [LOJ6542 Logarit rời rạc](https://loj.ac/problem/6542) Phương pháp index calculus, không phải bài mẫu

**Một phần nội dung và mã nguồn trên trang này được dịch từ bài viết [Дискретное извлечение корня](http://e-maxx.ru/algo/discrete_root) và bản dịch tiếng Anh [Discrete Root](https://cp-algorithms.com/algebra/discrete-root.html). Trong đó bản tiếng Nga có giấy phép Public Domain + Leave a Link; bản tiếng Anh có giấy phép CC-BY-SA 4.0.**

## Tài liệu tham khảo

1.  [Discrete logarithm - Wikipedia](https://en.wikipedia.org/wiki/Discrete_logarithm)
2.  Phan Thừa Đỗng, Phan Thừa Bưu. *Sơ đẳng số luận* (初等数论).
3.  Phùng Khắc Cần. *Sơ đẳng số luận cập kỳ ứng dụng* (初等数论及其应用).
