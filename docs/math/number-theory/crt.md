## Giới thiệu

> Bài toán «Vật bất tri số» (Có vật không biết số lượng): Có một số vật không biết bao nhiêu, đếm từng ba thì dư hai, đếm từng năm thì dư ba, đếm từng bảy thì dư hai. Hỏi có bao nhiêu vật?

Tức là tìm số nguyên thỏa mãn các điều kiện sau: chia $3$ dư $2$, chia $5$ dư $3$, chia $7$ dư $2$.

Bài toán này xuất hiện lần đầu trong «Tôn Tử Toán Kinh» kèm theo lời giải cụ thể. Năm 1247, nhà toán học thời Tống là Tần Cửu Thiều trong quyển 1 và 2 «Đại Diễn Loại» của bộ sách «Số Thư Cửu Chương» đã đưa ra lời giải hoàn chỉnh và có hệ thống cho bài toán «Vật bất tri số». Bài thơ khẩu quyết giải bài toán cụ thể trên được nhà toán học thời Minh là Trình Đại Vị đưa ra trong «Toán Pháp Thống Tông»:

> Tam nhân đồng hành thất thập hi, ngũ thụ mai hoa nhập nhất chi, thất tử đoàn viên chính bán nguyệt, trừ bách linh ngũ tiện đắc tri. (Tạm dịch: Ba người cùng đi bảy mươi hiếm, năm cây hoa mai hăm mốt cành, bảy con đoàn tụ đúng nửa tháng, trừ một trăm linh năm ắt biết ngay.)

$2\times 70+3\times 21+2\times 15=233=2\times 105+23$, do đó đáp án là $23$.

## Định nghĩa

Định lý Thặng dư Trung Hoa (Chinese Remainder Theorem, CRT) có thể giải hệ phương trình đồng dư tuyến tính một ẩn có dạng như sau (trong đó $n_1, n_2, \cdots, n_k$ đôi một nguyên tố cùng nhau):

$$
\begin{cases}
x &\equiv a_1 \pmod {n_1} \\
x &\equiv a_2 \pmod {n_2} \\
  &\vdots \\
x &\equiv a_k \pmod {n_k} \\
\end{cases}
$$

Bài toán «Vật bất tri số» ở trên chính là một ví dụ của hệ phương trình đồng dư tuyến tính một ẩn.

## Quy trình

1.  Tính tích của tất cả các modulo $n$;
2.  Đối với phương trình thứ $i$:
    1.  Tính $m_i=\frac{n}{n_i}$;
    2.  Tính [nghịch đảo modulo](./inverse.md) $m_i^{-1}$ của $m_i$ theo modulo $n_i$;
    3.  Tính $c_i=m_im_i^{-1}$ (**không lấy dư theo $n_i$**).
3.  Nghiệm duy nhất của hệ phương trình theo modulo $n$ là: $x=\sum_{i=1}^k a_ic_i \pmod n$.

## Cài đặt

=== "C++"
    ```cpp
    LL CRT(int k, LL* a, LL* r) {
      LL n = 1, ans = 0;
      for (int i = 1; i <= k; i++) n = n * r[i];
      for (int i = 1; i <= k; i++) {
        LL m = n / r[i], b, y;
        exgcd(m, r[i], b, y);  // b * m mod r[i] = 1
        ans = (ans + a[i] * m * b % n) % n;
      }
      return (ans % n + n) % n;
    }
    ```

=== "Python"
    ```python
    def CRT(k, a, r):
        n = 1
        ans = 0
        for i in range(1, k + 1):
            n = n * r[i]
        for i in range(1, k + 1):
            m = n // r[i]
            # Xem Exgcd ở trang Thuật toán Euclid mở rộng, trả về (gcd, x, y)
            _, b, _ = Exgcd(m, r[i])  # b * m mod r[i] = 1
            ans = (ans + a[i] * m * b % n) % n
        return (ans % n + n) % n
    ```

## Chứng minh

Ta cần chứng minh rằng giá trị $x$ tính được từ thuật toán trên thỏa mãn $x\equiv a_i \pmod {n_i}$ với mọi $i=1,2,\cdots,k$.

Khi $i\neq j$, ta có $m_j \equiv 0 \pmod {n_i}$, do đó $c_j \equiv m_j \equiv 0 \pmod {n_i}$. Mặt khác, $c_i \equiv m_i \cdot (m_i^{-1} \bmod {n_i}) \equiv 1 \pmod {n_i}$, vì vậy ta có:

$$
\begin{aligned}
x&\equiv \sum_{j=1}^k a_jc_j                      &\pmod {n_i} \\
 &\equiv a_ic_i                                   &\pmod {n_i} \\
 &\equiv a_i \cdot m_i \cdot (m^{-1}_i \bmod n_i) &\pmod {n_i} \\
 &\equiv a_i                                      &\pmod {n_i}
\end{aligned}
$$

Nghĩa là với mọi $i=1,2,\cdots,k$, giá trị $x$ thu được từ thuật toán trên luôn thỏa mãn $x\equiv a_i \pmod{n_i}$, qua đó chứng minh được tính đúng đắn của thuật toán giải hệ phương trình đồng dư.

Do ta không đặt ràng buộc đặc biệt nào lên dữ liệu đầu vào $a_i$, nên bất kỳ bộ đầu vào $\{a_i\}$ nào cũng tương ứng với một nghiệm $x$. Ngoài ra, nếu $x\neq y$, thì luôn tồn tại $i$ sao cho $x$ và $y$ không đồng dư theo modulo $n_i$. Do đó tồn tại một song ánh (ánh xạ 1-1) giữa danh sách hệ số $\{a_i\}$ và nghiệm $x$, và hệ phương trình luôn có nghiệm duy nhất.

## Giải thích

Dưới đây minh họa cách CRT giải bài toán «Vật bất tri số».

1.  $n=3\times 5\times 7=105$;
2.  Tam nhân đồng hành **thất thập** hi: $n_1=3, m_1=n/n_1=35, m_1^{-1}\equiv 2\pmod 3$, do đó $c_1=35\times 2=70$;
3.  Ngũ thụ mai hoa **nhập nhất** chi: $n_2=5, m_2=n/n_2=21, m_2^{-1}\equiv 1\pmod 5$, do đó $c_2=21\times 1=21$;
4.  Thất tử đoàn viên chính **bán nguyệt**: $n_3=7, m_3=n/n_3=15, m_3^{-1}\equiv 1\pmod 7$, do đó $c_3=15\times 1=15$;
5.  Vậy nghiệm duy nhất của hệ phương trình là $x\equiv 2\times 70+3\times 21+2\times 15\equiv 233\equiv 23 \pmod {105}$. (Trừ **bách linh ngũ** tiện đắc tri)

## Thuật toán Garner

Một công dụng khác của CRT là biểu diễn một số nguyên lớn bằng một tập hợp các số nguyên tố tương đối nhỏ.

Ví dụ, nếu $a$ thỏa mãn hệ phương trình tuyến tính sau, và $a < \prod_{i=1}^k p_i$ (trong đó $p_i$ là các số nguyên tố):

$$
\begin{cases}
a &\equiv a_1 \pmod {p_1} \\
a &\equiv a_2 \pmod {p_2} \\
  &\vdots \\
a &\equiv a_k \pmod {p_k} \\
\end{cases}
$$

Ta có thể viết $a$ dưới dạng sau (gọi là biểu diễn cơ số hỗn hợp của $a$):

$$
a = x_1 + x_2 p_1 + x_3 p_1 p_2 + \ldots + x_k p_1 \ldots p_{k-1}
$$

**Thuật toán Garner** được dùng để tính các hệ số $x_1, \ldots, x_k$.

Gọi $r_{ij}$ là [nghịch đảo](./inverse.md) của $p_i$ theo modulo $p_j$:

$$
p_i \cdot r_{i,j} \equiv 1 \pmod{p_j}
$$

Thay $a$ vào phương trình thứ nhất ta thu được:

$$
a_1 \equiv x_1 \pmod{p_1}
$$

Thay vào phương trình thứ hai ta được:

$$
a_2 \equiv x_1 + x_2 p_1 \pmod{p_2}
$$

Trừ $x_1$ ở cả hai vế của phương trình rồi chia cho $p_1$, ta được

$$
\begin{aligned}
    a_2 - x_1           &\equiv x_2 p_1             &\pmod{p_2} \\
    (a_2 - x_1) r_{1,2} &\equiv x_2                 &\pmod{p_2} \\
    x_2                 &\equiv (a_2 - x_1) r_{1,2} &\pmod{p_2}
\end{aligned}
$$

Tương tự, ta có thể thu được:

$$
x_k=(\dots((a_k-x_1)r_{1,k}-x_2)r_{2,k}-\dots)r_{k-1,k} \bmod p_k
$$

??? note "Cài đặt"
    === "C++"
        ```cpp
        for (int i = 0; i < k; ++i) {
          x[i] = a[i];
          for (int j = 0; j < i; ++j) {
            x[i] = r[j][i] * (x[i] - x[j]);
            x[i] = x[i] % p[i];
            if (x[i] < 0) x[i] += p[i];
          }
        }
        ```
    
    === "Python"
        ```python
        for i in range(0, k):
            x[i] = a[i]
            for j in range(0, i):
                x[i] = r[j][i] * (x[i] - x[j])
                x[i] = x[i] % p[i]
                if x[i] < 0:
                    x[i] = x[i] + p[i]
        ```

Độ phức tạp thời gian của thuật toán này là $O(k^2)$. Thực tế thuật toán Garner không yêu cầu các modulo phải là số nguyên tố, mà chỉ cần các modulo đôi một nguyên tố cùng nhau, ta có mã giả như sau:

$$
\begin{array}{ll}
&\textbf{Chinese Remainder Algorithm }\operatorname{cra}(\mathbf{v}, \mathbf{m})\text{:} \\
&\textbf{Input}\text{: }\mathbf{m}=(m_0,m_1,\dots ,m_{n-1})\text{, }m_i\in\mathbb{Z}^+\land\gcd(m_i,m_j)=1\text{ for all } i\neq j\text{,} \\
&\qquad \mathbf{v}=(v_0,\dots ,v_{n-1}) \text{ where }v_i=x\bmod m_i\text{.} \\
&\textbf{Output}\text{: }x\bmod{\prod_{i=0}^{n-1} m_i}\text{.} \\
1&\qquad \textbf{for }i\text{ from }1\text{ to }(n-1)\textbf{ do} \\
2&\qquad \qquad C_i\gets \left(\prod_{j=0}^{i-1}m_j\right)^{-1}\bmod{m_i} \\
3&\qquad x\gets v_0 \\
4&\qquad \textbf{for }i\text{ from }1\text{ to }(n-1)\textbf{ do} \\
5&\qquad \qquad u\gets (v_i-x)\cdot C_i\bmod{m_i} \\
6&\qquad \qquad x\gets x+u\prod_{j=0}^{i-1}m_j \\
7&\qquad \textbf{return }(x)
\end{array}
$$

Có thể thấy quá trình tính toán ở dòng thứ sáu tương ứng với biểu diễn cơ số hỗn hợp ở trên.

## Ứng dụng

Một số bài toán đếm hoặc bài toán số học, nhằm mục đích kéo dài code, tăng độ khó hoặc vì một số lý do khác, thường cho modulo **không phải là số nguyên tố**!

Tuy nhiên khi phân tích thừa số nguyên tố, ta phát hiện nó không có ước chính phương (square-free), tức là modulo này được tạo thành từ tích của các số nguyên tố phân biệt.

Khi đó ta có thể tính toán riêng lẻ theo từng modulo nguyên tố này, rồi cuối cùng dùng CRT để gộp đáp án lại.

Bài tập dưới đây là một ví dụ điển hình.

???+ note "[Luogu P2480 \[SDOI2010\] Cổ Đại Trư Văn](https://www.luogu.com.cn/problem/P2480)"
    Cho $G,n$ ($1 \leq G,n \leq 10^9$), tính:
    
    $$
    G^{\sum_{k\mid n}\binom{n}{k}} \bmod 999~911~659
    $$

Trước hết, khi $G=999~911~659$, giá trị cần tìm hiển nhiên là $0$.

Ngược lại, theo [Định lý Euler](./fermat.md), giá trị cần tìm là:

$$
G^{\sum_{k\mid n}\binom{n}{k} \bmod 999~911~658} \bmod 999~911~659
$$

Bây giờ ta xét cách tính:

$$
\sum_{k\mid n}\binom{n}{k} \bmod 999~911~658
$$

Vì $999~911~658$ không phải là số nguyên tố, không thể đảm bảo $\forall x \in [1,999~911~657]$ đều tồn tại nghịch đảo modulo, nên ta không thể tính trực tiếp biểu thức trên.

Nhận thấy $999~911~658=2 \times 3 \times 4679 \times 35617$, trong đó số mũ cao nhất của mỗi thừa số nguyên tố đều là $1$, ta có thể tính riêng kết quả của $\sum_{k\mid n}\binom{n}{k}$ theo các modulo nguyên tố $2$, $3$, $4679$, $35617$, rồi dùng Định lý Thặng dư Trung Hoa để gộp đáp án.

Nói cách khác, thực chất ta cần tìm nghiệm của hệ phương trình tuyến tính sau:

$$
\begin{cases}
x \equiv a_1 \pmod 2\\
x \equiv a_2 \pmod 3\\
x \equiv a_3 \pmod {4679}\\
x \equiv a_4 \pmod {35617}
\end{cases}
$$

Còn để tính kết quả của một tổ hợp chia lấy dư cho một số nguyên tố nhỏ, ta có thể sử dụng [Định lý Lucas](./lucas.md).

## Mở rộng: Trường hợp các modulo không nguyên tố cùng nhau

### Hai phương trình

Giả sử hai phương trình lần lượt là $x\equiv a_1 \pmod {m_1}$ và $x\equiv a_2 \pmod {m_2}$;

Chuyển chúng thành phương trình nghiệm nguyên: $x=m_1p+a_1=m_2q+a_2$, trong đó $p, q$ là các số nguyên, suy ra $m_1p-m_2q=a_2-a_1$.

Theo [Định lý Bézout](./bezouts.md), khi $a_2-a_1$ không chia hết cho $\gcd(m_1,m_2)$, hệ vô nghiệm;

Trong các trường hợp còn lại, có thể tìm được một cặp nghiệm khả dĩ $(p, q)$ thông qua [Thuật toán Euclid mở rộng](./gcd.md);

Khi đó nghiệm của hệ hai phương trình đồng dư ban đầu là $x\equiv b\pmod M$, trong đó $b=m_1p+a_1$, $M=\text{lcm}(m_1, m_2)$.

### Nhiều phương trình

Chỉ cần gộp từng cặp hai phương trình một bằng phương pháp trên là được.

## Bài tập

-   [【Mẫu】Định lý Thặng dư Trung Hoa (CRT) / Tào Xung nuôi lợn](https://www.luogu.com.cn/problem/P1495)
-   [【Mẫu】Định lý Thặng dư Trung Hoa mở rộng](https://www.luogu.com.cn/problem/P4777)
-   [「NOI2018」Đồ Long Dũng Sĩ](https://uoj.ac/problem/396)
-   [「TJOI2009」Đoán số](https://www.luogu.com.cn/problem/P3868)

    **Một phần nội dung trang này được dịch từ bài viết [Китайская теорема об остатках](http://e-maxx.ru/algo/chinese_theorem) và bản dịch tiếng Anh [Chinese Remainder Theorem](https://cp-algorithms.com/algebra/chinese-remainder-theorem.html). Trong đó bản tiếng Nga phát hành theo giấy phép Public Domain + Leave a Link; bản tiếng Anh phát hành theo giấy phép CC-BY-SA 4.0.**
