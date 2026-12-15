author: HeRaNO, Zhoier, Ir1d, Xeonacid, wangdehu, ouuan, ranwen, ananbaobeichicun, Ycrpro, dbxxx-oi, HowieHz, y-kx-b

## Giới thiệu

Fenwick Tree (BIT) là một cấu trúc dữ liệu có lượng mã nguồn nhỏ, hỗ trợ **cập nhật điểm** và **truy vấn đoạn**.

??? note "«Cập nhật điểm» và «Truy vấn đoạn» là gì?"
    Giả sử có bài toán như sau:
    
    Cho một dãy số $a$, bạn cần thực hiện hai loại thao tác dưới đây:
    
    -   Cho $x, y$, tăng $a[x]$ thêm $y$.
    -   Cho $l, r$, tính tổng của $a[l \ldots r]$.
    
    Trong đó thao tác thứ nhất chính là «cập nhật điểm», thao tác thứ hai chính là «truy vấn đoạn».
    
    Tương tự, còn có: «cập nhật đoạn», «truy vấn điểm». Ví dụ cho từng loại như sau:
    
    -   Cập nhật đoạn: Cho $l, r, x$, tăng mỗi phần tử trong $a[l \ldots r]$ thêm $x$;
    -   Truy vấn điểm: Cho $x$, tìm giá trị của $a[x]$.
    
    Chú ý rằng bài toán trên đoạn nhìn chung tổng quát hơn (mạnh hơn) bài toán trên điểm, vì thao tác trên một điểm tương đương với thao tác trên một đoạn có độ dài bằng $1$.

Thông tin và phép toán mà Fenwick Tree thông thường duy trì cần thỏa mãn **tính kết hợp** và **có phép toán nghịch đảo** (khả trừ), chẳng hạn như phép cộng (tổng), phép nhân (tích), phép XOR, v.v.

-   Tính kết hợp: $(x \circ y) \circ z = x \circ (y \circ z)$, trong đó $\circ$ là một phép toán hai ngôi.
-   Có phép toán nghịch đảo: phép toán có phép toán ngược, tức là biết $x \circ y$ và $x$ thì có thể suy ra $y$.

Cần lưu ý rằng:

-   Phép nhân theo modulo muốn có phép toán nghịch đảo thì phải đảm bảo mọi số đều tồn tại nghịch đảo modulo (luôn tồn tại khi modulo là số nguyên tố);
-   Các thông tin như $\gcd$, $\max$ không có phép toán nghịch đảo, nên không thể xử lý bằng Fenwick Tree thông thường, tuy nhiên:
    -   Có thể dùng hai Fenwick Tree để xử lý giá trị lớn nhất/nhỏ nhất trên đoạn, xem [Efficient Range Minimum Queries using Binary Indexed Trees](http://history.ioinformatics.org/oi/files/volume9.pdf#page=41).
    -   Trang này cũng sẽ giới thiệu một dạng Fenwick Tree mở rộng với độ phức tạp thời gian $\Theta(\log^2n)$ hỗ trợ truy vấn các thông tin không có phép toán nghịch đảo.

Thực tế, tập hợp các bài toán mà Fenwick Tree giải được là tập con của các bài toán mà Segment Tree giải được: những gì Fenwick Tree làm được thì Segment Tree chắc chắn làm được; những gì Segment Tree làm được thì Fenwick Tree chưa chắc làm được. Tuy nhiên, code của Fenwick Tree ngắn hơn Segment Tree rất nhiều và hằng số thời gian cũng nhỏ hơn, nên vẫn rất đáng để học.

Đôi khi, với sự hỗ trợ của mảng hiệu (Difference Array) và mảng phụ trợ, Fenwick Tree còn có thể giải được các bài toán mạnh hơn như **cộng đoạn, truy vấn điểm** và **cộng đoạn, truy vấn tổng đoạn**.

## Fenwick Tree { #cây-chỉ-số-nhị-phân-fenwick-tree }

### Cảm nhận ban đầu

Hãy lấy một ví dụ trước: ta muốn biết tổng tiền tố $a[1 \ldots 7]$, làm thế nào?

Một cách làm là: $a_1 + a_2 + a_3 + a_4 + a_5 + a_6 + a_7$, cần tính tổng của $7$ số.

Nhưng nếu đã biết ba số $A$, $B$, $C$ với $A$ là tổng của $a[1 \ldots 4]$, $B$ là tổng của $a[5 \ldots 6]$, $C$ là tổng của $a[7 \ldots 7]$ (thực chất chính là $a[7]$). Bạn sẽ tính thế nào? Chắc chắn bạn sẽ trả lời: $A + B + C$, chỉ cần tính tổng của $3$ số.

Đây chính là lý do Fenwick Tree có thể tính toán thông tin nhanh chóng: ta luôn có thể tách một đoạn tiền tố $[1, n]$ thành **không quá $\boldsymbol{\log n}$ đoạn**, sao cho thông tin của $\log n$ đoạn này **đã được biết trước**.

Do đó, ta chỉ cần gộp thông tin của $\log n$ đoạn này lại là có thể thu được đáp án. So với việc gộp trực tiếp $n$ thông tin như ban đầu, hiệu suất được cải thiện rất lớn.

Không khó để nhận ra thông tin phải thỏa mãn tính kết hợp, nếu không thì không thể gộp như trên được.

Hình dưới đây minh họa nguyên lý hoạt động của Fenwick Tree:

![](./images/fenwick.svg)

Tám ô vuông dưới cùng biểu diễn mảng dữ liệu gốc $a$. Các ô vuông nhấp nhô phía trên (cùng với tám ô vuông trên cùng là cùng một mảng) biểu diễn cấp trên của mảng $a$ — mảng $c$.

Mảng $c$ lưu trữ tổng của một đoạn nào đó trong mảng gốc $a$. Thông tin của các đoạn này đã biết, mục tiêu là tách tiền tố cần truy vấn thành các đoạn nhỏ này.

Ví dụ, từ hình vẽ có thể thấy:

-   $c_2$ quản lý $a[1 \ldots 2]$;
-   $c_4$ quản lý $a[1 \ldots 4]$;
-   $c_6$ quản lý $a[5 \ldots 6]$;
-   $c_8$ quản lý $a[1 \ldots 8]$;
-   Các $c[x]$ còn lại đều chỉ quản lý chính $a[x]$ (có thể coi là đoạn nhỏ $a[x \ldots x]$ có độ dài $1$).

Không khó để thấy rằng $c[x]$ luôn quản lý tổng thông tin của một đoạn có biên phải là $x$. Khoan hãy quan tâm đến biên trái, hãy cảm nhận xem Fenwick Tree thực hiện truy vấn như thế nào trước.

Ví dụ: tính tổng của $a[1 \ldots 7]$.

Quá trình: bắt đầu từ $c_{7}$ nhảy lùi về trước, thấy $c_{7}$ chỉ quản lý phần tử $a_{7}$; sau đó tìm $c_{6}$, thấy $c_{6}$ quản lý $a[5 \ldots 6]$, rồi nhảy đến $c_{4}$, thấy $c_{4}$ quản lý các phần tử $a[1 \ldots 4]$, sau đó định nhảy tiếp đến $c_0$, nhưng thực tế $c_0$ không tồn tại nên dừng lại.

Các phần tử $c$ ta vừa tìm được là $c_7, c_6, c_4$, thực chất đây chính là ba đoạn nhỏ tách ra từ $a[1 \ldots 7]$, gộp lại ta được đáp án là $c_7 + c_6 + c_4$.

Ví dụ: tính tổng của $a[4 \ldots 7]$.

Ta vẫn bắt đầu nhảy từ $c_7$, nhảy đến $c_6$ rồi nhảy đến $c_4$. Lúc này ta thấy nó quản lý tổng của $a[1 \ldots 4]$, nhưng ta không muốn phần $a[1 \ldots 3]$, làm sao đây? Rất đơn giản, trừ đi tổng của $a[1 \ldots 3]$ là được.

Vậy ngay từ đầu, ta có thể chuyển truy vấn tổng $a[4 \ldots 7]$ thành truy vấn tổng $a[1 \ldots 7]$ và truy vấn tổng $a[1 \ldots 3]$, cuối cùng lấy hiệu hai kết quả.

![](images/fenwick-query.svg)

### Đoạn quản lý

Vậy câu hỏi đặt ra là, đoạn mà $c[x](x \ge 1)$ quản lý kéo dài sang trái bao nhiêu? Tức là độ dài đoạn bằng bao nhiêu?

Trong Fenwick Tree, quy định độ dài đoạn mà $c[x]$ quản lý là $2^{k}$, trong đó:

-   Gọi bit thấp nhất trong biểu diễn nhị phân là vị trí thứ $0$, thì $k$ chính là vị trí của bit `1` thấp nhất trong biểu diễn nhị phân của $x$;
-   $2^k$ (độ dài đoạn quản lý của $c[x]$) chính là số được tạo thành bởi bit `1` thấp nhất cùng toàn bộ các bit `0` phía sau nó trong biểu diễn nhị phân của $x$.

Ví dụ, $c_{88}$ quản lý đoạn nào?

Vì $88_{(10)}=01011000_{(2)}$, số nhị phân tạo bởi bit `1` thấp nhất và các bit `0` phía sau nó là `1000`, tức là $8$, nên $c_{88}$ quản lý $8$ phần tử trong mảng $a$.

Do đó, $c_{88}$ đại diện cho thông tin của đoạn $a[81 \ldots 88]$.

Ta ký hiệu số tạo bởi bit `1` thấp nhất và các bit `0` phía sau nó trong biểu diễn nhị phân của $x$ là $\operatorname{lowbit}(x)$, khi đó đoạn mà $c[x]$ quản lý là $[x-\operatorname{lowbit}(x)+1, x]$.

???+ warning "Chú ý"
    $\operatorname{lowbit}$ không phải là chỉ số vị trí $k$ của bit `1` thấp nhất, mà là giá trị $2^k$ được tạo thành bởi bit `1` này và tất cả các bit `0` phía sau nó.

Làm thế nào để tính `lowbit`? Dựa vào kiến thức phép toán bit, ta có `lowbit(x) = x & -x`.

??? note "Nguyên lý của lowbit"
    Đảo ngược toàn bộ các bit trong biểu diễn nhị phân của `x`, rồi cộng thêm 1, ta sẽ thu được mã nhị phân của `-x`. Ví dụ, mã nhị phân của $6$ là `110`, đảo ngược toàn bộ thành `001`, cộng thêm `1` được `010`.
    
    Giả sử mã nhị phân ban đầu của `x` là `(…)10...00`, sau khi đảo toàn bộ các bit được `[…]01...11`, cộng `1` được `[…]10...00`, đây chính là mã nhị phân của `-x`. Ở đây, bit `1` đầu tiên tính từ phải sang trong biểu diễn nhị phân của `x` là bit `1` thấp nhất của `x`.
    
    Từng bit tương ứng trong phần `(...)` và `[...]` đều trái ngược nhau, nên `x & -x = (...)10...00 & [...]10...00 = 10...00`, kết quả thu được chính là `lowbit`.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        int lowbit(int x) {
          // Số tạo bởi bit 1 thấp nhất và toàn bộ các bit 0 phía sau trong biểu diễn
          // nhị phân của x. lowbit(0b01011000) == 0b00001000
          //          ~~~~^~~~
          // lowbit(0b01110010) == 0b00000010
          //          ~~~~~~^~
          return x & -x;
        }
        ```
    
    === "Python"
        ```python
        def lowbit(x):
            """
            Số tạo bởi bit 1 thấp nhất và toàn bộ các bit 0 phía sau trong biểu diễn nhị phân của x.
            lowbit(0b01011000) == 0b00001000
                    ~~~~~^~~
            lowbit(0b01110010) == 0b00000010
                    ~~~~~~~^~
            """
            return x & -x
        ```

### Truy vấn đoạn

Tiếp theo ta xem cách cài đặt các thao tác cụ thể của Fenwick Tree, trước hết là truy vấn đoạn.

Nhớ lại quá trình truy vấn $a[4 \ldots 7]$, ta đã chuyển nó thành hai quá trình con: truy vấn tổng $a[1 \ldots 7]$ và truy vấn tổng $a[1 \ldots 3]$, cuối cùng lấy hiệu.

Thực ra bất kỳ truy vấn đoạn nào cũng có thể làm như vậy: truy vấn tổng $a[l \ldots r]$ chính là tổng $a[1 \ldots r]$ trừ đi tổng $a[1 \ldots l - 1]$, qua đó chuyển bài toán đoạn về bài toán tiền tố để dễ xử lý hơn.

Thực tế, việc chuyển truy vấn đoạn $l \ldots r$ thành truy vấn tiền tố $1 \ldots r$ và $1 \ldots l - 1$ rồi lấy hiệu là một kỹ thuật rất phổ biến trong lập trình thi đấu.

Vậy truy vấn tiền tố làm thế nào? Hãy nhớ lại quá trình truy vấn $a[1 \ldots 7]$:

> Bắt đầu từ $c_{7}$ nhảy lùi về trước, thấy $c_{7}$ chỉ quản lý phần tử $a_{7}$; sau đó tìm $c_{6}$, thấy $c_{6}$ quản lý $a[5 \ldots 6]$, rồi nhảy đến $c_{4}$, thấy $c_{4}$ quản lý các phần tử $a[1 \ldots 4]$, sau đó định nhảy tiếp đến $c_0$, nhưng thực tế $c_0$ không tồn tại nên dừng lại.
>
> Các phần tử $c$ ta vừa tìm được là $c_7, c_6, c_4$, thực chất đây chính là ba đoạn nhỏ tách ra từ $a[1 \ldots 7]$, gộp lại ta được đáp án là $c_7 + c_6 + c_4$.

Quan sát quá trình trên, mỗi lần nhảy lùi về trước chắc chắn sẽ nhảy đến vị trí ngay bên trái đầu mút trái của đoạn hiện tại để làm đầu mút phải của đoạn mới, như vậy mới có thể tách tiền tố một cách không trùng lặp và không bỏ sót. Ví dụ hiện tại $c_6$ quản lý $a[5 \ldots 6]$, lần tiếp theo sẽ nhảy đến $5 - 1 = 4$, tức là truy cập $c_4$.

Ta có thể viết ra quá trình truy vấn $a[1 \ldots x]$:

-   Bắt đầu từ $c[x]$ nhảy lùi về trước, với $c[x]$ quản lý $a[x-\operatorname{lowbit}(x)+1 \ldots x]$;
-   Gán $x \gets x - \operatorname{lowbit}(x)$, nếu $x = 0$ nghĩa là đã nhảy đến hết rồi thì kết thúc vòng lặp; ngược lại quay lại bước 1.
-   Gộp các $c$ đã nhảy qua.

Khi cài đặt, ta không nhất thiết phải tìm hết các $c$ rồi mới gộp cùng lúc, mà có thể vừa nhảy vừa gộp.

Ví dụ thông tin cần duy trì là tổng, ta gán trực tiếp ban đầu $\mathrm{ans} = 0$, sau đó mỗi khi nhảy đến một $c[x]$ thì thực hiện $\mathrm{ans} \gets \mathrm{ans} + c[x]$, cuối cùng $\mathrm{ans}$ chính là kết quả sau khi gộp tất cả.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        int getsum(int x) {  // Tổng từ a[1]..a[x]
          int ans = 0;
          while (x > 0) {
            ans = ans + c[x];
            x = x - lowbit(x);
          }
          return ans;
        }
        ```
    
    === "Python"
        ```python
        def getsum(x):  # Tổng từ a[1]..a[x]
            ans = 0
            while x > 0:
                ans = ans + c[x]
                x = x - lowbit(x)
            return ans
        ```

### Tính chất của Fenwick Tree và cấu trúc cây của nó

Trước khi giải thích cập nhật điểm, hãy tìm hiểu một số tính chất cơ bản của Fenwick Tree và nguồn gốc cấu trúc cây của nó, điều này giúp hiểu rõ hơn về cập nhật điểm trên Fenwick Tree.

Ta quy ước:

-   $l(x) = x - \operatorname{lowbit}(x) + 1$. Tức là, $l(x)$ là đầu mút trái của phạm vi quản lý của $c[x]$.
-   Với mọi số nguyên dương $x$, luôn có thể biểu diễn $x$ dưới dạng $s \times 2^{k + 1} + 2^k$, trong đó $\operatorname{lowbit}(x) = 2^k$.
-   Dưới đây «$c[x]$ và $c[y]$ rời nhau» nghĩa là phạm vi quản lý của $c[x]$ và $c[y]$ không giao nhau, tức $[l(x), x]$ và $[l(y), y]$ không giao nhau. Các cách diễn đạt như «$c[x]$ nằm trong $c[y]$» cũng mang ý nghĩa tương tự.

**Tính chất $\boldsymbol{1}$: Với $\boldsymbol{x \le y}$, hoặc $\boldsymbol{c[x]}$ và $\boldsymbol{c[y]}$ rời nhau, hoặc $\boldsymbol{c[x]}$ nằm trong $\boldsymbol{c[y]}$.**

??? note "Chứng minh"
    Chứng minh: Giả sử $c[x]$ và $c[y]$ giao nhau, tức $[l(x), x]$ và $[l(y), y]$ giao nhau, thì chắc chắn có $l(y) \le x \le y$.
    
    Biểu diễn $y$ dưới dạng $s \times 2^{k +1} + 2^k$, khi đó $l(y) = s \times 2^{k + 1} + 1$. Do đó, $x$ có thể biểu diễn dưới dạng $s \times 2^{k +1} + b$, với $1 \le b \le 2^k$.
    
    Không khó để thấy $\operatorname{lowbit}(x) = \operatorname{lowbit}(b)$. Hơn nữa vì $b - \operatorname{lowbit}(b) \ge 0$,
    
    nên $l(x) = x - \operatorname{lowbit}(x) + 1 = s \times 2^{k +1} + b - \operatorname{lowbit}(b) +1 \ge s \times 2^{k +1} + 1 = l(y)$, tức là $l(y) \le l(x) \le x \le y$.
    
    Vì vậy, nếu $c[x]$ và $c[y]$ giao nhau, thì phạm vi quản lý của $c[x]$ chắc chắn nằm hoàn toàn trong $c[y]$.

**Tính chất $\boldsymbol{2}$: $\boldsymbol{c[x]}$ là tập con thực sự của $\boldsymbol{c[x + \operatorname{lowbit}(x)]}$.**

??? note "Chứng minh"
    Chứng minh: Đặt $y = x + \operatorname{lowbit}(x)$, $x = s \times 2^{k + 1} + 2^k$, thì $y = (s + 1) \times 2^{k +1}$, $l(x) = s \times 2^{k + 1} + 1$.
    
    Không khó thấy $\operatorname{lowbit}(y) \ge 2^{k + 1}$, nên $l(y) = (s + 1) \times 2^{k + 1} - \operatorname{lowbit}(y) + 1 \le s \times 2^{k +1} + 1= l(x)$, tức là $l(y) \le l(x) \le x < y$.
    
    Vì vậy, $c[x]$ là tập con thực sự của $c[x + \operatorname{lowbit}(x)]$.

**Tính chất $3$: Với mọi $\boldsymbol{x < y < x + \operatorname{lowbit}(x)}$, ta có $\boldsymbol{c[x]}$ và $\boldsymbol{c[y]}$ rời nhau.**

??? note "Chứng minh"
    Chứng minh: Đặt $x = s \times 2^{k + 1} + 2^k$, khi đó $y = x + b = s \times 2^{k + 1} + 2^k + b$, với $1 \le b < 2^k$.
    
    Không khó thấy $\operatorname{lowbit}(y) = \operatorname{lowbit}(b)$. Lại vì $b - \operatorname{lowbit}(b) \ge 0$,
    
    nên $l(y) = y - \operatorname{lowbit}(y) + 1 = x + b - \operatorname{lowbit}(b) + 1 > x$, tức là $l(x) \le x < l(y) \le y$.
    
    Vì vậy, $c[x]$ và $c[y]$ rời nhau.

Với nền tảng của ba tính chất này, tiếp theo ta xem xét cấu trúc cây của Fenwick Tree (hãy bỏ qua các cạnh nối từ $a$ đến $c$).

![](./images/fenwick.svg)

Thực tế, cấu trúc cây của Fenwick Tree là đồ thị thu được bằng cách nối cạnh từ $x$ đến $x + \operatorname{lowbit}(x)$, trong đó $x + \operatorname{lowbit}(x)$ là cha của $x$.

Chú ý, khi xét cấu trúc cây của Fenwick Tree, ta bỏ qua ảnh hưởng của kích thước Fenwick Tree, tức là ta coi đây là một cây vô hạn để tiện phân tích. Khi cài đặt thực tế, ta chỉ cần dùng đến các $c[x]$ với $x \le n$, trong đó $n$ là độ dài mảng gốc.

Cây này tự nhiên thỏa mãn rất nhiều tính chất đẹp, dưới đây liệt kê một số (gọi $fa[u]$ là cha trực tiếp của $u$):

-   $u < fa[u]$.
-   $u$ lớn hơn mọi hậu duệ của $u$, và nhỏ hơn mọi tổ tiên của $u$.
-   $\operatorname{lowbit}$ của đỉnh $u$ nhỏ hơn ngặt $\operatorname{lowbit}$ của $fa[u]$.

??? note "Chứng minh"
    Đặt $y = x + \operatorname{lowbit}(x)$, $x = s \times 2^{k + 1} + 2^k$, thì $y = (s + 1) \times 2^{k +1}$, không khó thấy $\operatorname{lowbit}(y) \ge 2^{k + 1} > \operatorname{lowbit}(x)$, điều phải chứng minh.

-   Độ cao của đỉnh $x$ là $\log_2\operatorname{lowbit}(x)$, tức là vị trí của bit `1` thấp nhất trong biểu diễn nhị phân của $x$.

??? note "Định nghĩa độ cao"
    Độ cao $h(x)$ của đỉnh $x$ thỏa mãn: nếu $x \bmod 2 = 1$ thì $h(x) = 0$, ngược lại $h(x) = \max(h(y)) + 1$, trong đó $y$ đại diện cho tất cả các con của $x$ (lúc này $x$ tồn tại ít nhất một con là $x - 1$).
    
    Nói cách khác, độ cao của một đỉnh lớn hơn đúng $1$ so với con cao nhất của nó. Nếu một đỉnh không có con, độ cao của nó là $0$.
    
    Việc đưa ra khái niệm độ cao ở đây nhằm giúp giải thích độ phức tạp ở phần sau thuận tiện hơn.

-   $c[u]$ là tập con thực sự của $c[fa[u]]$ (tính chất $2$).
-   $c[u]$ là tập con thực sự của $c[v]$, với $v$ là một tổ tiên bất kỳ của $u$ (quy nạp từ tính chất trên).
-   $c[u]$ chứa thực sự $c[v]$, với $v$ là một hậu duệ bất kỳ của $u$ (đảo ngược $u, v$ ở tính chất trên).
-   Với mọi $v' > u$, nếu $v'$ không phải tổ tiên của $u$, thì $c[u]$ và $c[v']$ rời nhau.

??? note "Chứng minh"
    Trong $u$ và các tổ tiên của $u$, chắc chắn tồn tại một đỉnh $v$ sao cho $v < v' < fa[v]$, theo tính chất $3$ suy ra $c[v']$ không giao với $c[v]$, mà $c[v]$ chứa $c[u]$, do đó $c[v']$ không giao với $c[u]$.

-   Với mọi $v < u$, nếu $v$ không nằm trong cây con của $u$, thì $c[u]$ và $c[v]$ rời nhau (đảo ngược $u, v'$ ở tính chất trên).
-   Với mọi $v > u$, khi và chỉ khi $v$ là tổ tiên của $u$ thì $c[u]$ là tập con thực sự của $c[v]$ (tổng kết các tính chất trên). Đây chính là nguyên lý cốt lõi của thao tác cập nhật điểm trên Fenwick Tree.
-   Đặt $u = s \times 2^{k + 1} + 2^k$, thì số lượng con của nó là $k = \log_2\operatorname{lowbit}(u)$, có chỉ số lần lượt là $u - 2^t(0 \le t < k)$.
    -   Ví dụ: giả sử $k = 3$, chỉ số nhị phân của $u$ là `...1000`, thì $u$ có ba con, chỉ số nhị phân lần lượt là `...0111`, `...0110`, `...0100`.

??? note "Chứng minh"
    Khi trừ $2^t$ từ một số $x$, bit thứ $t$ trong biểu diễn nhị phân của $x$ sẽ bị đảo ngược, còn các bit thấp hơn giữ nguyên.
    
    Xét con $v$ của $u$, ta có $v + \operatorname{lowbit}(v) = u$, tức là $v = u - 2^t$ và $\operatorname{lowbit}(v) = 2^t$. Đặt $u = s \times 2^{k + 1} + 2^k$.
    
    **Xét $\boldsymbol{0 \le t < k}$**, bit thứ $t$ và các bit sau của $u$ đều là $0$, nên bit thứ $t$ của $v = u - 2^t$ thành $1$, các bit sau vẫn là $0$, **thỏa mãn** $\operatorname{lowbit}(v) = 2^t$.
    
    **Xét $\boldsymbol{t = k}$**, thì $v = u - 2^k$, bit thứ $k$ của $v$ thành $0$, **không thỏa mãn** $\operatorname{lowbit}(v) = 2^t$.
    
    **Xét $\boldsymbol{t > k}$**, thì $v = u - 2^t$, bit thứ $k$ của $v$ là $1$, nên $\operatorname{lowbit}(v) = 2^k$, **không thỏa mãn** $\operatorname{lowbit}(v) = 2^t$.

-   Các đoạn quản lý $c$ tương ứng với tất cả các con của $u$ ghép lại vừa khít thành $[l(u), u - 1]$.
    -   Ví dụ: giả sử $k = 3$, chỉ số nhị phân của $u$ là `...1000`, thì $u$ có ba con, chỉ số nhị phân lần lượt là `...0111`, `...0110`, `...0100`.
    -   `c[...0100]` biểu diễn `a[...0001 ~ ...0100]`.
    -   `c[...0110]` biểu diễn `a[...0101 ~ ...0110]`.
    -   `c[...0111]` biểu diễn `a[...0111 ~ ...0111]`.
    -   Không khó thấy hợp của ba đoạn quản lý trên chính là `a[...0001 ~ ...0111]`, tức $[l(u), u - 1]$.

??? note "Chứng minh"
    Các con của $u$ luôn có thể biểu diễn thành $u - 2^t(0 \le t < k)$, không khó thấy $t$ càng nhỏ thì $u - 2^t$ càng lớn, đoạn đại diện càng nằm về bên phải. Ta đặt $f(t) = u - 2^t$, khi đó $f(k - 1), f(k - 2), \ldots, f(0)$ lần lượt tạo thành các con từ trái sang phải của $u$.
    
    Không khó thấy $\operatorname{lowbit}(f(t)) = 2^t$, nên $l(f(t)) = u - 2^t - 2^t + 1 = u - 2^{t + 1} + 1$.
    
    Xét hai con kề nhau $f(t + 1)$ và $f(t)$. Đầu mút phải đoạn quản lý của đỉnh trước là $f(t + 1) = u - 2^{t + 1}$, đầu mút trái đoạn quản lý của đỉnh sau là $l(f(t)) = u - 2^{t + 1} + 1$, nối tiếp nhau vừa khít.
    
    Xét con ngoài cùng bên trái $f(k - 1)$, biên trái quản lý của nó là $l(f(k - 1)) = u - 2^k + 1$ chính bằng $l(u)$.
    
    Xét con ngoài cùng bên phải $f(0)$, biên phải quản lý của nó chính là $u - 1$.
    
    Do đó, các đoạn quản lý của các con này có thể ghép lại vừa khít thành $[l(u), u - 1]$.

### Cập nhật điểm

Bây giờ hãy xét cách cập nhật điểm $a[x]$.

Mục tiêu của chúng ta là duy trì mảng $c$ một cách nhanh chóng và chính xác. Để đảm bảo hiệu quả, ta chỉ cần duyệt và cập nhật tất cả các $c[y]$ có quản lý $a[x]$, vì các $c$ khác rõ ràng không bị thay đổi.

Các $c[y]$ quản lý $a[x]$ chắc chắn chứa $c[x]$ (theo tính chất $1$), nên $y$ là tổ tiên của $x$ trên cấu trúc cây của Fenwick Tree. Do đó ta bắt đầu từ $x$ và liên tục nhảy lên cha, cho đến khi nhảy vượt quá độ dài mảng gốc thì dừng.

Gọi $n$ là kích thước của $a$, không khó để viết ra quá trình cập nhật điểm $a[x]$:

-   Ban đầu gán $x' = x$.
-   Cập nhật $c[x']$.
-   Gán $x' \gets x' + \operatorname{lowbit}(x')$, nếu $x' > n$ nghĩa là đã nhảy đến hết rồi thì kết thúc vòng lặp; ngược lại quay lại bước hai.

Thông tin trên đoạn và loại cập nhật điểm cùng quyết định cách thức cập nhật $c[x']$. Dưới đây là vài ví dụ:

-   Nếu $c[x']$ duy trì tổng đoạn, loại cập nhật là cộng $a[x]$ thêm $p$, thì cách cập nhật là cộng tất cả các $c[x']$ thêm $p$.
-   Nếu $c[x']$ duy trì tích đoạn, loại cập nhật là nhân $a[x]$ với $p$, thì cách cập nhật là nhân tất cả các $c[x']$ với $p$.

Tuy nhiên, tính linh hoạt của cập nhật điểm khiến loại cập nhật và thông tin duy trì không nhất thiết phải là cùng một phép toán, ví dụ, nếu $c[x']$ duy trì tổng đoạn, loại cập nhật là gán $a[x]$ bằng $p$, ta có thể chuyển về cộng $a[x]$ thêm $p - a[x]$. Nếu là nhân $a[x]$ với $p$, thì xét chuyển về cộng $a[x]$ thêm $a[x] \times p - a[x]$.

Dưới đây lấy ví dụ duy trì tổng đoạn, cộng vào một điểm để đưa ra cài đặt.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        void add(int x, int k) {
          while (x <= n) {  // Không được vượt quá giới hạn
            c[x] = c[x] + k;
            x = x + lowbit(x);
          }
        }
        ```
    
    === "Python"
        ```python
        def add(x, k):
            while x <= n:  # Không được vượt quá giới hạn
                c[x] = c[x] + k
                x = x + lowbit(x)
        ```

### Dựng cây

Tức là dựa trên dãy số cho ban đầu để dựng nên Fenwick Tree (tiền xử lý toàn bộ $c$).

Thông thường có thể chuyển trực tiếp thành $n$ lần cập nhật điểm, độ phức tạp thời gian $\Theta(n \log n)$ (phân tích độ phức tạp ở phía sau).

Ví dụ cho dãy $a = (5, 1, 4)$ cần dựng cây, chỉ cần coi như cộng $5$ vào điểm $a[1]$, cộng $1$ vào điểm $a[2]$, cộng $4$ vào điểm $a[3]$.

Cũng có phương pháp dựng cây $\Theta(n)$, xem mục [Dựng cây $\Theta(n)$](#dựng-cây-thetan) trên trang này.

### Phân tích độ phức tạp

Độ phức tạp không gian hiển nhiên là $\Theta(n)$.

Độ phức tạp thời gian:

-   Đối với thao tác truy vấn đoạn: toàn bộ quá trình lặp $x \gets x - \operatorname{lowbit}(x)$ có thể coi là quá trình biến đổi dần tất cả các bit `1` trong biểu diễn nhị phân của $x$ thành `0` từ thấp lên cao, số đoạn tách ra bằng số lượng bit `1` trong biểu diễn nhị phân của $x$ (tức $\operatorname{popcount}(x)$). Do đó, độ phức tạp thời gian cho mỗi lần truy vấn là $\Theta(\log n)$;
-   Đối với thao tác cập nhật điểm: khi nhảy lên cha, độ cao đi qua luôn tăng ngặt, và luôn có $x \le n$. Vì độ cao của đỉnh $x$ là $\log_2\operatorname{lowbit}(x)$, nên độ cao nhảy tới sẽ không vượt quá $\log_2n$, do đó số lượng $c$ đi qua ở mức $\log n$. Vì vậy, độ phức tạp cho mỗi lần cập nhật điểm là $\Theta(\log n)$.

## Cộng đoạn, truy vấn tổng đoạn

Kiến thức tiên quyết: [Mảng cộng dồn & Mảng hiệu](../basic/prefix-sum.md).

Bài toán này có thể giải bằng cách dùng hai Fenwick Tree để duy trì mảng hiệu (Difference Array).

Xét mảng hiệu $d$ của dãy $a$, trong đó $d[i] = a[i] - a[i - 1]$. Vì mảng cộng dồn của mảng hiệu chính là mảng gốc, nên $a_i=\sum_{j=1}^i d_j$.

Tương tự, ta chuyển việc truy vấn tổng đoạn thành truy vấn tổng tiền tố thông qua phép trừ. Xét truy vấn tổng của $a[1 \ldots r]$, tức $\sum_{i=1}^{r} a_i$, tiến hành biến đổi:

$$
\begin{aligned}
&\sum_{i=1}^{r} a_i\\=&\sum_{i=1}^r\sum_{j=1}^i d_j
\end{aligned}
$$

Quan sát biểu thức này, không khó thấy mỗi $d_j$ được cộng tổng cộng $r - j + 1$ lần. Tiếp tục biến đổi:

$$
\begin{aligned}
&\sum_{i=1}^r\sum_{j=1}^i d_j\\=&\sum_{i=1}^r d_i\times(r-i+1)
\\=&\sum_{i=1}^r d_i\times (r+1)-\sum_{i=1}^r d_i\times i
\end{aligned}
$$

$\sum_{i=1}^r d_i$ không thể suy ra giá trị của $\sum_{i=1}^r d_i \times i$, nên phải dùng hai Fenwick Tree để duy trì riêng biệt thông tin tổng của $d_i$ và $d_i \times i$.

Vậy làm thế nào để cộng trên đoạn? Xét ảnh hưởng lên $d$ khi cộng $v$ vào đoạn $a[l \ldots r]$ của mảng gốc.

Vì mảng hiệu là $d[i] = a[i] - a[i - 1]$,

-   $a[l]$ tăng thêm $v$ còn $a[l - 1]$ không đổi, nên giá trị $d[l]$ tăng thêm $v$.
-   $a[r + 1]$ không đổi còn $a[r]$ tăng thêm $v$, nên giá trị $d[r + 1]$ giảm đi $v$.
-   Với mọi $i$ khác $l$ và khác $r+1$, $a[i]$ và $a[i - 1]$ hoặc đều không đổi, hoặc đều tăng thêm $v$, mà $a[i] + v - (a[i - 1] + v)$ vẫn bằng $a[i] - a[i - 1]$, nên các $d[i]$ khác đều không đổi.

Vậy không khó để nghĩ ra cách duy trì: đối với Fenwick Tree duy trì $d_i$, cộng điểm $v$ tại $l$ và $-v$ tại $r + 1$; đối với Fenwick Tree duy trì $d_i \times i$, cộng điểm $v \times l$ tại $l$ và $-v \times (r + 1)$ tại $r + 1$.

Còn bài toán yếu hơn là «cộng đoạn, truy vấn giá trị điểm», chỉ cần dùng Fenwick Tree duy trì một mảng hiệu $d_i$. Khi hỏi giá trị điểm $a[x]$, chỉ cần tính tổng $d[1 \ldots x]$ là được.

Dưới đây đưa ra trực tiếp code cho bài toán «cộng đoạn, truy vấn tổng đoạn»:

???+ note "Cài đặt"
    === "C++"
        ```cpp
        int t1[MAXN], t2[MAXN], n;
        
        int lowbit(int x) { return x & (-x); }
        
        void add(int k, int v) {
          int v1 = k * v;
          while (k <= n) {
            t1[k] += v, t2[k] += v1;
            // Chú ý không được viết là t2[k] += k * v, vì giá trị của k lúc này không
            // còn là chỉ số của mảng gốc nữa
            k += lowbit(k);
          }
        }
        
        int getsum(int *t, int k) {
          int ret = 0;
          while (k) {
            ret += t[k];
            k -= lowbit(k);
          }
          return ret;
        }
        
        void add1(int l, int r, int v) {
          add(l, v),
              add(r + 1,
                  -v);  // Chuyển phép cộng đoạn thành hai phép cộng điểm nhờ mảng hiệu
        }
        
        long long getsum1(int l, int r) {
          return (r + 1ll) * getsum(t1, r) - 1ll * l * getsum(t1, l - 1) -
                 (getsum(t2, r) - getsum(t2, l - 1));
        }
        ```
    
    === "Python"
        ```python
        t1 = [0] * MAXN
        t2 = [0] * MAXN
        n = 0
        
        
        def lowbit(x):
            return x & (-x)
        
        
        def add(k, v):
            v1 = k * v
            while k <= n:
                t1[k] = t1[k] + v
                t2[k] = t2[k] + v1
                k = k + lowbit(k)
        
        
        def getsum(t, k):
            ret = 0
            while k:
                ret = ret + t[k]
                k = k - lowbit(k)
            return ret
        
        
        def add1(l, r, v):
            add(l, v)
            add(r + 1, -v)
        
        
        def getsum1(l, r):
            return (
                (r) * getsum(t1, r)
                - l * getsum(t1, l - 1)
                - (getsum(t2, r) - getsum(t2, l - 1))
            )
        ```

Dựa trên nguyên lý này, ta có thể cài đặt «nhân đoạn, tính tích đoạn», «XOR đoạn với một số, tính giá trị XOR đoạn», v.v., miễn là thông tin duy trì và thao tác đoạn sử dụng cùng một phép toán, bạn đọc quan tâm có thể tự thử sức.

## Fenwick Tree 2 chiều

### Cập nhật điểm, truy vấn ma trận con

Fenwick Tree 2 chiều, còn gọi là Fenwick Tree lồng Fenwick Tree, dùng để duy trì bài toán cập nhật điểm và thông tin tiền tố trên mảng hai chiều.

Tương tự Fenwick Tree 1 chiều, ta dùng $c(x, y)$ để biểu diễn tổng thông tin của ma trận $a(x - \operatorname{lowbit}(x) + 1, y - \operatorname{lowbit}(y) + 1) \ldots a(x, y)$, tức là tổng thông tin của một ma trận có góc dưới bên phải là $a(x, y)$, chiều cao $\operatorname{lowbit}(x)$, chiều rộng $\operatorname{lowbit}(y)$.

Đối với cập nhật điểm, đặt:

$$
f(x, i) = \begin{cases}x &i = 0\\f(x, i - 1) + \operatorname{lowbit}(f(x, i - 1)) & i > 0\\\end{cases}
$$

Tức $f(x, i)$ là tổ tiên bậc $i$ của $x$ trên cấu trúc cây của Fenwick Tree (tổ tiên bậc $0$ là chính nó).

Khi đó chỉ các phần tử ở $c(f(x, i), f(y, j))$ mới quản lý $a(x, y)$, khi cập nhật $a(x, y)$ chỉ cần cập nhật tất cả $c(f(x, i), f(y, j))$, với $f(x, i) \le n$, $f(y, j) \le m$.

??? note "Chứng minh tính đúng đắn"
    $c(p, q)$ quản lý $a(x, y)$, tìm miền giá trị của $p$ và $q$.
    
    Xét một Fenwick Tree 1 chiều $c_1$ kích thước $n$ (tương ứng mảng gốc $a_1$) và một Fenwick Tree 1 chiều $c_2$ kích thước $m$ (tương ứng mảng gốc $a_2$).
    
    Khi đó mệnh đề tương đương với điều kiện: $c_1(p)$ quản lý $a_1[x]$ và $c_2(q)$ quản lý $a_2[y]$.
    
    Nói cách khác, trên cấu trúc cây của Fenwick Tree, $p$ là một đỉnh thuộc $x$ và các tổ tiên của $x$, còn $q$ là một đỉnh thuộc $y$ và các tổ tiên của $y$.
    
    Do đó $p = f(x, i)$, $q = f(y, j)$.

Đối với truy vấn, ta đặt:

$$
g(x, i) = \begin{cases}x &i = 0\\g(x, i - 1) - \operatorname{lowbit}(g(x, i - 1)) & i, g(x, i - 1) > 0\\0&\text{otherwise.}\end{cases}
$$

Khi đó gộp tất cả các $c(g(x, i), g(y, j))$, với $g(x, i), g(y, j) > 0$.

??? note "Chứng minh tính đúng đắn"
    Gọi $\circ$ là phép toán gộp hai thông tin (ví dụ, nếu thông tin là tổng đoạn thì $\circ = +$).
    
    Xét một Fenwick Tree 1 chiều $c_1$, khi đó $c_1[g(x, 0)] \circ c_1[g(x, 1)] \circ c_1[g(x, 2)] \circ \cdots$ biểu diễn chính xác thông tin đoạn $[1 \ldots x]$ trên mảng gốc.
    
    Tương tự, đặt $t(x) = c(x, g(y, 0)) \circ c(x, g(y, 1)) \circ c(x, g(y, 2)) \circ \cdots$, thì $t(x)$ biểu diễn chính xác thông tin ma trận $a(x - \operatorname{lowbit}(x) + 1, 1) \ldots a(x, y)$.
    
    Lại tương tự như vậy, ta có $t(g(x, 0)) \circ t(g(x, 1)) \circ t(g(x, 2)) \circ \cdots$ biểu diễn thông tin ma trận $a(1, 1) \ldots a(x, y)$.
    
    Thực ra hàm $t(x)$ này nếu coi như một Fenwick Tree, thì tương đương với một Fenwick Tree lồng bên trong một Fenwick Tree, đây cũng chính là nguồn gốc của tên gọi «Fenwick Tree lồng Fenwick Tree».

Dưới đây là code cho thao tác cộng điểm, truy vấn tổng ma trận con.

???+ note "Cài đặt"
    === "Cộng điểm"
        ```cpp
        void add(int x, int y, int v) {
          for (int i = x; i <= n; i += lowbit(i)) {
            for (int j = y; j <= m; j += lowbit(j)) {
              // Chú ý ở đây bắt buộc phải tạo biến vòng lặp, không thể dùng trực tiếp
              // while (x <= n) như mảng 1 chiều
              c[i][j] += v;
            }
          }
        }
        ```
    
    === "Truy vấn tổng ma trận con"
        ```cpp
        int sum(int x, int y) {
          int res = 0;
          for (int i = x; i > 0; i -= lowbit(i)) {
            for (int j = y; j > 0; j -= lowbit(j)) {
              res += c[i][j];
            }
          }
          return res;
        }
        
        int ask(int x1, int y1, int x2, int y2) {
          // Truy vấn tổng ma trận con
          return sum(x2, y2) - sum(x2, y1 - 1) - sum(x1 - 1, y2) + sum(x1 - 1, y1 - 1);
        }
        ```

### Cộng ma trận con, tính tổng ma trận con

Kiến thức tiên quyết: [Mảng cộng dồn & Mảng hiệu](../basic/prefix-sum.md) và mục [Cộng đoạn, truy vấn tổng đoạn](#cộng-đoạn-truy-vấn-tổng-đoạn) trên trang này.

Tương tự bài toán «cộng đoạn, truy vấn tổng đoạn» của Fenwick Tree 1 chiều, ta xét việc duy trì mảng hiệu.

Mảng hiệu trên mảng 2 chiều có dạng như sau:

$$
d(i, j) = a(i, j) - a(i - 1, j) - a(i, j - 1) + a(i - 1, j - 1).
$$

??? note "Tại sao lại định nghĩa như vậy?"
    Đó là bởi theo quy ước lý tưởng, khi tính mảng cộng dồn 2 chiều trên ma trận hiệu ta phải thu được ma trận gốc, vì đây là một cặp phép toán ngược nhau.
    
    Công thức mảng cộng dồn 2 chiều như sau:
    
    $s(i, j) = s(i - 1, j) + s(i, j - 1) - s(i - 1, j - 1) + a(i, j)$.
    
    Vì vậy, gọi $a$ là mảng gốc, $d$ là mảng hiệu, ta có:
    
    $a(i, j) = a(i - 1, j) + a(i, j - 1) - a(i - 1, j - 1) + d(i, j)$
    
    Chuyển vế sẽ thu được công thức mảng hiệu 2 chiều:
    
    $d(i, j) = a(i, j) - a(i - 1, j) - a(i, j - 1) + a(i - 1, j - 1)$.

Như vậy, việc cộng $v$ vào ma trận con có góc trên trái $(x_1, y_1)$ và góc dưới phải $(x_2, y_2)$ tương đương với trên mảng hiệu, cộng điểm $v$ vào $d(x_1, y_1)$ và $d(x_2 + 1, y_2 + 1)$, đồng thời cộng điểm $-v$ vào $d(x_2 + 1, y_1)$ và $d(x_1, y_2 + 1)$.

Về lý do, chỉ cần viết bốn phần tử $d$ này theo công thức định nghĩa rồi phân tích sự thay đổi của từng số hạng là sẽ thấy ngay.

Lấy một ví dụ: mảng hiệu ban đầu toàn $0$, sau khi cộng $v$ vào ma trận con $a(2, 2) \ldots a(3, 4)$ thì mảng hiệu sẽ biến thành:

$$
\begin{pmatrix}0&0&0&0&0\\0&v&0&0&-v\\0&0&0&0&0\\0&-v&0&0&v\end{pmatrix}
$$

(Trong đó ma trận con $a(2, 2) \ldots a(3, 4)$ chính là ma trận kích thước $2 \times 3$ nằm ở chính giữa phía trên.)

Do đó, cách cộng ma trận con là: chuyển thành bốn thao tác cộng điểm trên mảng hiệu.

Bây giờ xét việc truy vấn tổng ma trận con:

Đối với điểm $(x, y)$, tổng tiền tố 2 chiều của nó có thể biểu diễn là:

$$
\sum_{i = 1}^x\sum_{j = 1}^y\sum_{h = 1}^i\sum_{k = 1}^j d(h, k)
$$

Lý do chính là tổng tiền tố của tổng tiền tố của mảng hiệu chính là tổng tiền tố ban đầu.

Tương tự bài toán «cộng đoạn, truy vấn tổng đoạn» của Fenwick Tree 1 chiều, đếm số lần xuất hiện của $d(h, k)$, ta được $(x - h + 1) \times (y - k + 1)$.

Sau đó tiếp tục biến đổi:

$$
\begin{aligned}
&\sum_{i = 1}^x\sum_{j = 1}^y\sum_{h = 1}^i\sum_{k = 1}^j d(h, k)
\\=&\sum_{i = 1}^x\sum_{j = 1}^y d(i, j) \times (x - i + 1) \times (y - j + 1)
\\=&\sum_{i = 1}^x\sum_{j = 1}^y d(i, j) \times (xy + x + y + 1) - d(i, j) \times i \times (y + 1) - d(i, j) \times j \times (x + 1) + d(i, j) \times i \times j
\end{aligned}
$$

Vì vậy ta cần duy trì bốn Fenwick Tree, lần lượt duy trì thông tin tổng của $d(i, j)$, $d(i, j) \times i$, $d(i, j) \times j$, $d(i, j) \times i \times j$.

Tất nhiên, tương tự như trường hợp 1 chiều, nếu chỉ cần cộng ma trận con và truy vấn giá trị điểm, thì chỉ cần duy trì một mảng hiệu rồi truy vấn tổng tiền tố là đủ.

Dưới đây là code cài đặt:

???+ note "Cài đặt"
    ```cpp
    using ll = long long;
    ll t1[N][N], t2[N][N], t3[N][N], t4[N][N];
    
    void add(ll x, ll y, ll z) {
      for (int X = x; X <= n; X += lowbit(X))
        for (int Y = y; Y <= m; Y += lowbit(Y)) {
          t1[X][Y] += z;
          t2[X][Y] +=
              z * x;  // Chú ý là z * x chứ không phải z * X, phía sau tương tự
          t3[X][Y] += z * y;
          t4[X][Y] += z * x * y;
        }
    }
    
    void range_add(ll xa, ll ya, ll xb, ll yb,
                   ll z) {  // Ma trận con từ (xa, ya) đến (xb, yb)
      add(xa, ya, z);
      add(xa, yb + 1, -z);
      add(xb + 1, ya, -z);
      add(xb + 1, yb + 1, z);
    }
    
    ll ask(ll x, ll y) {
      ll res = 0;
      for (int i = x; i; i -= lowbit(i))
        for (int j = y; j; j -= lowbit(j))
          res += (x + 1) * (y + 1) * t1[i][j] - (y + 1) * t2[i][j] -
                 (x + 1) * t3[i][j] + t4[i][j];
      return res;
    }
    
    ll range_ask(ll xa, ll ya, ll xb, ll yb) {
      return ask(xb, yb) - ask(xb, ya - 1) - ask(xa - 1, yb) + ask(xa - 1, ya - 1);
    }
    ```

## Fenwick Tree trọng số và ứng dụng

Chúng ta biết rằng, Fenwick Tree thông thường được xây dựng trực tiếp trên dãy gốc, $c_6$ biểu diễn thông tin đoạn $a[5 \ldots 6]$.

Tuy nhiên trên thực tế, ta còn có thể xây dựng Fenwick Tree trên mảng trọng số (mảng tần suất) của dãy gốc, đây chính là Fenwick Tree trọng số.

??? note "Mảng trọng số là gì?"
    Mảng trọng số $b$ của một dãy $a$ thỏa mãn giá trị của $b[x]$ là số lần xuất hiện của $x$ trong $a$.
    
    Ví dụ: mảng trọng số của $a = (1, 3, 4, 3, 4)$ là $b = (1, 0, 2, 2)$.
    
    Rõ ràng, kích thước của $b$ phụ thuộc vào miền giá trị của $a$.
    
    Nếu miền giá trị của dãy gốc quá lớn, và điều quan trọng không phải là giá trị cụ thể mà là mối quan hệ lớn nhỏ tương đối giữa các giá trị, ta thường [rời rạc hóa](../misc/discrete.md) mảng gốc rồi mới xây dựng mảng trọng số.
    
    Ngoài ra, mảng trọng số là một cách biểu diễn tính không thứ tự của mảng gốc: nó tập trung mô tả nội dung phần tử của mảng mà bỏ qua thứ tự của mảng; nếu hai mảng chỉ khác nhau về thứ tự nhưng chứa các phần tử giống nhau, thì mảng trọng số của chúng giống nhau.
    
    Do đó, đối với các bài toán mà thứ tự của mảng cho trước không ảnh hưởng đến đáp án, suy nghĩ trên nền tảng mảng trọng số thường trực quan hơn, ví dụ bài [\[NOIP2021\] Dãy số (数列)](https://www.luogu.com.cn/problem/P7961).

Vận dụng Fenwick Tree trọng số, ta có thể giải quyết một số bài toán kinh điển.

### Cập nhật điểm, truy vấn phần tử nhỏ thứ $k$ toàn cục

Ở đây chỉ bàn đến phần tử nhỏ thứ $k$, bài toán phần tử lớn thứ $k$ có thể chuyển về bài toán phần tử nhỏ thứ $k$ qua một phép tính đơn giản.

Bài toán này có thể rời rạc hóa: nếu miền giá trị của dãy gốc $a$ quá lớn, hãy rời rạc hóa rồi mới xây dựng mảng trọng số $b$. Chú ý phải rời rạc hóa cùng lúc cả các giá trị liên quan đến thao tác cập nhật điểm, không được chỉ rời rạc hóa các phần tử trong mảng $a$ ban đầu.

Đối với cập nhật điểm, chỉ cần chuyển một lần sửa đổi trên dãy gốc thành hai lần cập nhật điểm trên mảng trọng số. Cụ thể, sửa $a[x]$ của mảng gốc từ $y$ thành $z$, chuyển thành cập nhật điểm trên mảng trọng số $b$ là giảm $b[y]$ đi $1$ và tăng $b[z]$ thêm $1$.

Đối với truy vấn phần tử nhỏ thứ $k$, xét tìm kiếm nhị phân $x$, truy vấn tổng tiền tố $[1, x]$ trong mảng trọng số, tìm $x_0$ sao cho tổng tiền tố $[1, x_0]$ nhỏ hơn $k$ còn tổng tiền tố $[1, x_0 + 1]$ lớn hơn hoặc bằng $k$, khi đó số nhỏ thứ $k$ chính là $x_0 + 1$ (lưu ý: ở đây coi tổng tiền tố của $[1, 0]$ là $0$).

Cách làm này có độ phức tạp thời gian là $\Theta(\log^2n)$.

Hãy xét việc dùng Binary Lifting để thay thế tìm kiếm nhị phân.

Đặt $x = 0$, $\mathrm{sum} = 0$, duyệt $i$ từ $\log_2n$ giảm dần về $0$:

-   Truy vấn tổng đoạn $[x + 1 \ldots x + 2^i]$ trong mảng trọng số, gọi là $t$.
-   Nếu $\mathrm{sum} + t < k$, mở rộng thành công, gán $x \gets x + 2^i$, $\mathrm{sum} \gets \mathrm{sum} + t$; ngược lại mở rộng thất bại, không làm gì.

Giá trị $x$ thu được theo cách này là giá trị lớn nhất thỏa mãn tổng tiền tố $[1 \ldots x]$ nhỏ hơn $k$, nên cuối cùng $x + 1$ chính là đáp án.

Nhìn qua phương pháp này không có cải thiện nào về hiệu suất thời gian, nhưng thực tế, việc truy vấn tổng đoạn $[x + 1 \ldots x + 2^i]$ chỉ cần truy cập trực tiếp giá trị của $c[x + 2^i]$ là đủ.

Lý do rất đơn giản, xét $\operatorname{lowbit}(x + 2^i)$, nó chắc chắn bằng $2^i$, vì trước đó $x$ chỉ cộng dồn các $2^j$ thỏa mãn $j > i$. Do đó đoạn mà $c[x + 2^i]$ biểu diễn chính là $[x + 1 \ldots x + 2^i]$.

Nhờ vậy, độ phức tạp thời gian giảm xuống còn $\Theta(\log n)$.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        // Fenwick Tree trọng số truy vấn phần tử nhỏ thứ k
        int kth(int k) {
          int sum = 0, x = 0;
          for (int i = log2(n); ~i; --i) {
            x += 1 << i;                   // Thử mở rộng
            if (x > n || sum + t[x] >= k)  // Nếu mở rộng thất bại
              x -= 1 << i;
            else
              sum += t[x];
          }
          return x + 1;  // Không tìm thấy thì trả về n + 1
        }
        ```
    
    === "Python"
        ```python
        # Fenwick Tree trọng số truy vấn phần tử nhỏ thứ k
        def kth(k):
            sum = 0
            x = 0
            i = int(log2(n))
            while ~i:
                x = x + (1 << i)  # Thử mở rộng
                if x > n or sum + t[x] >= k:  # Nếu mở rộng thất bại
                    x = x - (1 << i)
                else:
                    sum = sum + t[x]
                i = i - 1
            return x + 1  # Không tìm thấy thì trả về n + 1
        ```

### Cặp nghịch thế toàn cục (Thứ tự bộ phận 2 chiều toàn cục)

Đọc thêm và tham khảo cài đặt tại: [Cặp nghịch thế](../math/permutation.md#số-nghịch-thế)

Cặp nghịch thế toàn cục cũng có thể được giải quyết khéo léo bằng Fenwick Tree trọng số. Bài toán như sau: cho dãy $a$ độ dài $n$, tìm số lượng cặp chỉ số $(i, j)$ trong $a$ thỏa mãn $i < j$ và $a[i] > a[j]$.

Bài toán này có thể rời rạc hóa: nếu miền giá trị của dãy gốc $a$ quá lớn, hãy rời rạc hóa rồi mới xây dựng mảng trọng số $b$.

Ta xét duyệt ngược $i$ từ $n$ về $1$ làm chỉ số của phần tử đầu tiên trong cặp nghịch thế, sau đó tính xem có bao nhiêu $j > i$ thỏa mãn $a[j] < a[i]$, cuối cùng cộng dồn vào đáp án.

Thực tế, ta chỉ cần làm như sau (đặt $a[i] = x$ hiện tại):

-   Truy vấn tổng tiền tố $b[1 \ldots x - 1]$, đây chính là số lượng cặp nghịch thế có đầu mút trái là $a[i]$.
-   Tăng $b[x]$ thêm $1$;

Lý do hết sức tự nhiên: các phần tử xuất hiện trong $b[1 \ldots x-1]$ chắc chắn nhỏ hơn $x = a[i]$ hiện tại, và việc duyệt ngược $i$ tự nhiên đảm bảo những phần tử đã có trong mảng trọng số này có chỉ số $j$ trên mảng gốc lớn hơn chỉ số $i$ đang duyệt.

Minh họa bằng ví dụ, $a = (4, 3, 1, 2, 1)$.

Quét $i$ theo thứ tự $5 \to 1$:

-   $a[5] = 1$, truy vấn tổng tiền tố $b[1 \ldots 0]$ được $0$, tăng $b[1]$ thêm $1$, $b = (1, 0, 0, 0)$.
-   $a[4] = 2$, truy vấn tổng tiền tố $b[1 \ldots 1]$ được $1$, tăng $b[2]$ thêm $1$, $b = (1, 1, 0, 0)$.
-   $a[3] = 1$, truy vấn tổng tiền tố $b[1 \ldots 0]$ được $0$, tăng $b[1]$ thêm $1$, $b = (2, 1, 0, 0)$.
-   $a[2] = 3$, truy vấn tổng tiền tố $b[1 \ldots 2]$ được $3$, tăng $b[3]$ thêm $1$, $b = (2, 1, 1, 0)$.
-   $a[1] = 4$, truy vấn tổng tiền tố $b[1 \ldots 3]$ được $4$, tăng $b[4]$ thêm $1$, $b = (2, 1, 1, 1)$.

Vậy đáp án cuối cùng là $0 + 1 + 0 + 3 + 4 = 8$.

Chú ý rằng sau khi duyệt $i$, hai bước truy vấn $b[1 \ldots x - 1]$ và tăng $b[x]$ có thể đảo ngược thứ tự cho nhau, thành tăng $b[x]$ trước rồi mới truy vấn $b[1 \ldots x - 1]$ mà không ảnh hưởng đến đáp án. Giải thích từ hai góc độ:

-   Việc cập nhật $b[x]$ không ảnh hưởng đến việc truy vấn $b[1 \ldots x - 1]$.
-   Sau khi đảo ngược, bản chất là đang truy vấn số lượng cặp thỏa mãn $i \le j$ và $a[i] > a[j]$, mà khi $i = j$ không tồn tại $a[i] > a[j]$, nên $i \le j$ tương đương với $i < j$, do đó bài toán này tương đương với bài toán cặp nghịch thế ban đầu.

Nếu truy vấn số lượng cặp nghịch thế không ngặt ($i < j$ và $a[i] \ge a[j]$), thì phải sửa thành truy vấn tổng $b[1 \ldots x]$, lúc này không thể đảo ngược hai bước nữa, vẫn giải thích từ hai góc độ:

-   Việc cập nhật $b[x]$ **có ảnh hưởng** đến việc truy vấn $b[1 \ldots x]$.
-   Sau khi đảo ngược, bản chất là đang truy vấn số lượng cặp thỏa mãn $i \le j$ và $a[i] \ge a[j]$, mà khi $i = j$ luôn có $a[i] \ge a[j]$, nên $i \le j$ **không tương đương** với $i < j$, **không tương đương** với bài toán gốc.

Nếu truy vấn số lượng cặp thỏa mãn $i \le j$ và $a[i] \ge a[j]$, thì hai bước này cần phải đảo ngược lại.

Ngoài ra, đối với bài toán cặp nghịch thế ban đầu, còn một cách làm nữa là duyệt xuôi $j$, truy vấn xem có bao nhiêu $i < j$ thỏa mãn $a[i] > a[j]$. Cách làm như sau (đặt $x = a[j]$):

-   Truy vấn tổng đoạn $b[x + 1 \ldots V]$ ($V$ là kích thước của $b$, tức miền giá trị của $a$ (hoặc miền giá trị sau khi rời rạc hóa)).
-   Tăng $b[x]$ thêm $1$.

Lý do: các phần tử xuất hiện trong $b[x + 1 \ldots V]$ chắc chắn lớn hơn $x = a[j]$ hiện tại, và việc duyệt xuôi $j$ tự nhiên đảm bảo các phần tử đã có trong mảng trọng số này có chỉ số $i$ trên mảng gốc nhỏ hơn chỉ số $j$ đang duyệt.

Bên cạnh đó, việc đếm cặp nghịch thế còn có thể giải quyết thông qua [Sắp xếp trộn (Merge Sort)](../basic/merge-sort.md#cặp-nghịch-thế). Phương pháp này có thể tránh được việc rời rạc hóa. Độ phức tạp thời gian cũng là $O(n\log n)$. Cài đặt tham khảo cho cả hai thuật toán đều nằm trong chương [Cặp nghịch thế](../math/permutation.md#số-nghịch-thế).

## Fenwick Tree duy trì thông tin không có phép toán nghịch đảo

Ví dụ như duy trì giá trị lớn nhất/nhỏ nhất trên đoạn, v.v.

Chú ý, phương pháp này tuy lượng code nhỏ, nhưng độ phức tạp thời gian của cả cập nhật điểm và truy vấn đoạn đều là $\Theta(\log^2n)$, kém hơn độ phức tạp thời gian $\Theta(\log n)$ khi dùng Segment Tree.

### Truy vấn đoạn

Ta vẫn dựa trên ý tưởng trước đó, nhảy từ $r$ về trước theo $\operatorname{lowbit}$, nhưng ta không được phép nhảy sang bên trái của $l$.

Do đó, nếu ta nhảy đến $c[x]$, trước tiên kiểm tra xem $x - \operatorname{lowbit}(x)$ chuẩn bị nhảy tới tiếp theo có nhỏ hơn $l$ hay không:

-   Nếu nhỏ hơn $l$, ta gộp trực tiếp **điểm đơn lẻ $\boldsymbol{a[x]}$** vào thông tin tổng, sau đó nhảy đến $c[x - 1]$.
-   Nếu lớn hơn hoặc bằng $l$, nghĩa là chưa vượt quá giới hạn, gộp bình thường $c[x]$, sau đó nhảy đến $c[x - \operatorname{lowbit}(x)]$ là được.

Dưới đây lấy truy vấn giá trị lớn nhất trên đoạn làm ví dụ để đưa ra code:

???+ note "Cài đặt"
    ```cpp
    int getmax(int l, int r) {
      int ans = 0;
      while (r >= l) {
        ans = max(ans, a[r]);
        --r;
        for (; r - lowbit(r) >= l; r -= lowbit(r)) {
          // Chú ý, điều kiện vòng lặp không được viết thành r - lowbit(r) + 1 >= l
          // Nếu không khi l = 1, r nhảy về 0 sẽ bị lặp vô hạn
          ans = max(ans, C[r]);
        }
      }
      return ans;
    }
    ```

Có thể chứng minh được độ phức tạp thời gian của thuật toán trên là $\Theta(\log^2n)$.

??? note "Chứng minh độ phức tạp thời gian"
    Xét bit cao nhất mà $r$ và $l$ khác nhau, chắc chắn tại bit này $r$ bằng $1$ và $l$ bằng $0$ (vì $r \ge l$).
    
    Nếu phía sau bit này của $r$ vẫn còn bit $1$, chắc chắn có $r - \operatorname{lowbit}(r) \ge l$, nên bước tiếp theo chắc chắn là biến bit $1$ thấp nhất của $r$ thành $0$;
    
    Nếu bit $1$ này của $r$ chính là bit $1$ thấp nhất của $r$, thì dù là $r \gets r - \operatorname{lowbit}(r)$ hay $r \gets r - 1$, bit $1$ này của $r$ chắc chắn sẽ biến thành $0$.
    
    Do đó, sau tối đa $\log n$ lần biến đổi trên $r$, bit cao nhất mà $r$ và $l$ khác nhau chắc chắn sẽ giảm xuống một bậc. Vì vậy, tổng độ phức tạp thời gian là $\Theta(\log^2n)$.

### Cập nhật điểm

???+ note "Chú ý"
    Vui lòng hiểu rõ hai tính chất sau về cấu trúc cây của Fenwick Tree trước khi học mục này.
    
    -   Đặt $u = s \times 2^{k + 1} + 2^k$, thì số lượng con của nó là $k = \log_2\operatorname{lowbit}(u)$, có chỉ số lần lượt là $u - 2^t(0 \le t < k)$.
    -   Các đoạn quản lý $c$ tương ứng với tất cả các con của $u$ ghép lại vừa khít thành $[l(u), u - 1]$.
    
    Ý nghĩa và chứng minh của hai tính chất này đều có thể tìm thấy ở mục [Tính chất của Fenwick Tree và cấu trúc cây của nó](#tính-chất-của-fenwick-tree-và-cấu-trúc-cây-của-nó) trên trang này.

Sau khi cập nhật $a[x]$, ta chỉ cần cập nhật các $c[y]$ sao cho $y$ là tổ tiên của $x$ trên cấu trúc cây của Fenwick Tree.

Đối với cực trị (lấy giá trị lớn nhất làm ví dụ), một suy nghĩ sai lầm phổ biến là nếu sửa $a[x]$ thành $p$, thì cập nhật mọi $c[y]$ thành $\max(c[y], p)$. Dưới đây là một phản ví dụ: trong $(1, 2, 3, 4, 5)$ sửa $5$ thành $4$, giá trị lớn nhất là $4$, nhưng theo cách cập nhật trên sẽ ra $5$. Sửa trực tiếp $c[y]$ thành $p$ cũng sai, phản ví dụ là trong dãy trên sửa $3$ thành $4$.

Thực tế, đối với thông tin không có phép toán nghịch đảo, không thể dựa vào $p$ để sửa trực tiếp $c[y]$. Đó là vì việc sửa đổi tương đương với «loại bỏ» số cũ khỏi đoạn ban đầu, rồi thêm số mới vào. Ảnh hưởng lên thông tin đoạn khi «loại bỏ» tương đương với thực hiện «phép toán ngược», mà thông tin không có phép toán nghịch đảo thì không tồn tại «phép toán ngược», nên không thể sửa trực tiếp $c[y]$.

Nói cách khác, với mỗi $c[y]$ bị ảnh hưởng, ta bắt buộc phải dựng lại thông tin của đoạn này.

Xét các con của $c[y]$, thông tin của chúng chắc chắn đúng (vì ta cập nhật con trước rồi mới cập nhật cha), mà các con này lại vừa khít tạo thành đoạn quản lý $[l(y), y - 1]$, vậy chỉ cần gộp thêm một điểm đơn lẻ $a[y]$ nữa là có thể gộp thành $[l(y), y]$, tức là $c[y]$. Như vậy, ta có thể dùng tối đa $\log n$ đoạn để dựng lại và gộp ra mỗi $c$ cần sửa đổi.

???+ note "Cài đặt"
    ```cpp
    void update(int x, int v) {
      a[x] = v;
      for (int i = x; i <= n; i += lowbit(i)) {
        // Duyệt các đoạn bị ảnh hưởng
        C[i] = a[i];
        for (int j = 1; j < lowbit(i); j *= 2) {
          C[i] = max(C[i], C[i - j]);
        }
      }
    }
    ```

Dễ thấy độ phức tạp thời gian của thuật toán trên là $\Theta(\log^2n)$.

### Dựng cây

Có thể cân nhắc tách thành $n$ lần cập nhật điểm, dựng cây trong $\Theta(n\log^2n)$.

Cũng có phương pháp dựng cây $\Theta(n)$, xem cách một ở mục [Dựng cây $\Theta(n)$](#dựng-cây-thetan) trên trang này.

## Các mẹo (Tricks)

### Dựng cây $\Theta(n)$

Lấy ví dụ duy trì tổng đoạn.

Cách một:

Giá trị của mỗi nút được tính bằng tổng giá trị của tất cả các con nối trực tiếp với nó. Do đó có thể xét đóng góp theo chiều từ dưới lên, tức là mỗi khi xác định xong giá trị của con, dùng giá trị của mình để cập nhật cho cha trực tiếp của mình.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        // Dựng cây Θ(n)
        void init() {
          for (int i = 1; i <= n; ++i) {
            t[i] += a[i];
            int j = i + lowbit(i);
            if (j <= n) t[j] += t[i];
          }
        }
        ```
    
    === "Python"
        ```python
        # Dựng cây Θ(n)
        def init():
            for i in range(1, n + 1):
                t[i] = t[i] + a[i]
                j = i + lowbit(i)
                if j <= n:
                    t[j] = t[j] + t[i]
        ```

Cách hai:

Ở trên đã nói đoạn mà $c[i]$ biểu diễn là $[i-\operatorname{lowbit}(i)+1, i]$, vậy ta có thể tiền xử lý trước một mảng cộng dồn $\mathrm{sum}$, rồi tính mảng $c$.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        // Dựng cây Θ(n)
        void init() {
          for (int i = 1; i <= n; ++i) {
            t[i] = sum[i] - sum[i - lowbit(i)];
          }
        }
        ```
    
    === "Python"
        ```python
        # Dựng cây Θ(n)
        def init():
            for i in range(1, n + 1):
                t[i] = sum[i] - sum[i - lowbit(i)]
        ```

### Tối ưu hóa dấu thời gian (Timestamp)

Kỹ thuật rất phổ biến để đối phó với nhiều bộ test. Nếu mỗi lần nhập bộ test mới đều xóa trắng toàn bộ Fenwick Tree một cách thô bạo, rất có thể sẽ bị quá thời gian (TLE). Vì vậy sử dụng đánh dấu $\mathrm{tag}$ để lưu thời điểm sử dụng gần nhất của nút hiện tại (tức là lần gần nhất được dùng ở bộ test thứ mấy). Mỗi khi thao tác chỉ cần kiểm tra thời gian trong $\mathrm{tag}$ tại vị trí này có trùng với thời gian hiện tại hay không, là có thể biết vị trí này nên mang giá trị $0$ hay giá trị đang có trong mảng.

???+ note "Cài đặt"
    === "C++"
        ```cpp
        // Tối ưu hóa dấu thời gian (Timestamp)
        int tag[MAXN], t[MAXN], Tag;
        
        void reset() { ++Tag; }
        
        void add(int k, int v) {
          while (k <= n) {
            if (tag[k] != Tag) t[k] = 0;
            t[k] += v, tag[k] = Tag;
            k += lowbit(k);
          }
        }
        
        int getsum(int k) {
          int ret = 0;
          while (k) {
            if (tag[k] == Tag) ret += t[k];
            k -= lowbit(k);
          }
          return ret;
        }
        ```
    
    === "Python"
        ```python
        # Tối ưu hóa dấu thời gian (Timestamp)
        tag = [0] * MAXN
        t = [0] * MAXN
        Tag = 0
        
        
        def reset():
            global Tag
            Tag = Tag + 1
        
        
        def add(k, v):
            while k <= n:
                if tag[k] != Tag:
                    t[k] = 0
                t[k] = t[k] + v
                tag[k] = Tag
                k = k + lowbit(k)
        
        
        def getsum(k):
            ret = 0
            while k:
                if tag[k] == Tag:
                    ret = ret + t[k]
                k = k - lowbit(k)
            return ret
        ```

## Bài tập ví dụ

-   [Fenwick Tree 1: Cập nhật điểm, truy vấn đoạn](https://loj.ac/problem/130)
-   [Fenwick Tree 2: Cập nhật đoạn, truy vấn điểm](https://loj.ac/problem/131)
-   [Fenwick Tree 3: Cập nhật đoạn, truy vấn đoạn](https://loj.ac/problem/132)
-   [Fenwick Tree 2 chiều 1: Cập nhật điểm, truy vấn đoạn](https://loj.ac/problem/133)
-   [Fenwick Tree 2 chiều 2: Cập nhật đoạn, truy vấn điểm](https://loj.ac/problem/134)
-   [Fenwick Tree 2 chiều 3: Cập nhật đoạn, truy vấn đoạn](https://loj.ac/problem/135)
