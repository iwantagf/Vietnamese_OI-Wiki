Bài viết này giới thiệu sơ lược phần mở đầu của lý thuyết số.

## Chia hết

???+ note "Định nghĩa"
    Cho $a,b\in\mathbf{Z}$, $a\ne 0$. Nếu $\exists q\in\mathbf{Z}$ sao cho $b=aq$, thì ta nói $b$ **chia hết** cho $a$, ký hiệu là $a\mid b$; $b$ không chia hết cho $a$ ký hiệu là $a\nmid b$.

Các tính chất của phép chia hết:

-   $a\mid b\iff-a\mid b\iff a\mid-b\iff|a|\mid|b|$
-   $a\mid b\land b\mid c\implies a\mid c$
-   $a\mid b\land a\mid c\iff\forall x,y\in\mathbf{Z}, a\mid(xb+yc)$
-   $a\mid b\land b\mid a\implies b=\pm a$
-   Cho $m\ne0$, khi đó $a\mid b\iff ma\mid mb$.
-   Cho $b\ne0$, khi đó $a\mid b\implies|a|\le|b|$.
-   Cho $a\ne0,b=qa+c$, khi đó $a\mid b\iff a\mid c$.

### Ước số

???+ note "Định nghĩa"
    Nếu $a\mid b$, ta gọi $b$ là **bội** của $a$, và $a$ là **ước** của $b$.

$0$ là bội của mọi số nguyên khác $0$. Với số nguyên $b\ne0$, số lượng ước của $b$ là hữu hạn.

Ước tầm thường (thừa số tầm thường): Với số nguyên $b\ne0$, $\pm1$ và $\pm b$ là các ước tầm thường của $b$. Khi $b=\pm1$, $b$ chỉ có hai ước tầm thường.

Với số nguyên $b\ne 0$, các ước còn lại của $b$ được gọi là ước thực sự (thừa số thực sự, ước không tầm thường, thừa số không tầm thường).

Các tính chất của ước số:

-   Cho số nguyên $b\ne0$. Khi $d$ duyệt qua toàn bộ các ước của $b$, thì $\dfrac{b}{d}$ cũng duyệt qua toàn bộ các ước của $b$.
-   Cho số nguyên $b\gt 0$, khi $d$ duyệt qua toàn bộ các ước dương của $b$, thì $\dfrac{b}{d}$ cũng duyệt qua toàn bộ các ước dương của $b$.

Trong các bài toán cụ thể, **nếu không có chú thích gì thêm, ước số luôn được hiểu là ước dương.**

## Phép chia có dư

???+ note "Số dư"
    Cho $a,b$ là hai số nguyên đã cho, $a\ne0$. Cho $d$ là một số nguyên đã cho. Khi đó, luôn tồn tại duy nhất một cặp số nguyên $q$ và $r$ thỏa mãn $b=qa+r,d\le r<|a|+d$.

Bất kể số nguyên $d$ nhận giá trị nào, $r$ đều được gọi chung là số dư. $a\mid b$ tương đương với $a\mid r$.

Thông thường, $d$ được lấy bằng $0$, khi đó đẳng thức $b=qa+r,0\le r<|a|$ được gọi là phép chia có dư. Số dư $r$ ở đây được gọi là số dư không âm nhỏ nhất.

Số dư thường còn có hai cách chọn phổ biến khác:

-   Số dư có giá trị tuyệt đối nhỏ nhất: $d$ lấy bằng số đối của một nửa giá trị tuyệt đối của $a$. Tức là $b=qa+r,-\dfrac{|a|}{2}\le r<|a|-\dfrac{|a|}{2}$.
-   Số dư dương nhỏ nhất: $d$ lấy bằng $1$. Tức là $b=qa+r,1\le r<|a|+1$.

Số dư của phép chia có dư chỉ có thể là số dư không âm nhỏ nhất. **Nếu không có chú thích gì thêm, số dư luôn được hiểu là số dư không âm nhỏ nhất.**

Các tính chất của số dư:

-   Một số nguyên bất kỳ khi chia cho số nguyên dương $a$, số dư chắc chắn là một và chỉ một trong $a$ số từ $0$ đến $(a-1)$.
-   $a$ số nguyên liên tiếp khi chia cho số nguyên dương $a$ sẽ nhận đúng $a$ giá trị số dư kể trên. Đặc biệt, chắc chắn có đúng một số chia hết cho $a$.

## Ước chung lớn nhất và Bội chung nhỏ nhất

Về định nghĩa của bốn khái niệm: ước chung, bội chung, ước chung lớn nhất và bội chung nhỏ nhất, xem tại [Ước chung lớn nhất](./gcd.md).

???+ warning "Cảnh báo"
    Một số tác giả cho rằng ước chung lớn nhất của $0$ và $0$ là không xác định, các tác giả còn lại thường coi nó bằng $0$. Trong cài đặt của C++ STL áp dụng cách hiểu thứ hai, tức coi ước chung lớn nhất của $0$ và $0$ là $0$[^gcdcpp].

Ước chung lớn nhất có các tính chất sau:

-   $(a_1,\dots,a_n)=(|a_1|,\dots,|a_n|)$;
-   $(a,b)=(b,a)$;
-   Nếu $a\ne 0$, thì $(a,0)=(a,a)=|a|$;
-   $(bq+r,b)=(r,b)$;
-   $(a_1,\dots,a_n)=((a_1,a_2),a_3,\dots,a_n)$. Suy ra $\forall 1<k<n-1,~(a_1,\dots,a_n)=((a_1,\dots,a_k),(a_{k+1},\dots,a_n))$;
-   Với các số nguyên không đồng thời bằng $0$ là $a_1,\dots,a_n$ và số nguyên khác $0$ là $m$, $(ma_1,\dots,ma_n)=|m|(a_1,\dots,a_n)$;
-   Với các số nguyên không đồng thời bằng $0$ là $a_1,\dots,a_n$, nếu $(a_1,\dots,a_n)=d$, thì $(a_1/d,\dots,a_n/d)=1$;
-   $(a^n,b^n)=(a,b)^n$.

Ước chung lớn nhất còn có các tính chất liên quan đến tính nguyên tố cùng nhau như sau:

-   Nếu $b|ac$ và $(a,b)=1$, thì $b\mid c$;
-   Nếu $b|c$, $a|c$ và $(a,b)=1$, thì $ab\mid c$;
-   Nếu $(a,b)=1$, thì $(a,bc)=(a,c)$;
-   Nếu $(a_i,b_j)=1,~\forall 1\leq i\leq n,1\leq j\leq m$, thì $\left(\prod_i a_i,\prod_j b_j\right)=1$. Đặc biệt, nếu $(a,b)=1$, thì $(a^n,b^m)=1$;
-   Với các số nguyên $a_1,\dots,a_n$, nếu $\exists v\in \mathbf{Z},~\prod_i a_i=v^m$, và $(a_i,a_j)=1,~\forall i\ne j$, thì $\forall 1\leq i\leq n,~\sqrt[m]{a_i}\in\mathbf{Z}$.

Bội chung nhỏ nhất có các tính chất sau:

-   $[a_1,\dots,a_n]=[|a_1|,\dots,|a_n|]$;
-   $[a,b]=[b,a]$;
-   Nếu $a\ne 0$, thì $[a,1]=[a,a]=|a|$;
-   Nếu $a\mid b$, thì $[a,b]=|b|$;
-   $[a_1,\dots,a_n]=[[a_1,a_2],a_3,\dots,a_n]$. Suy ra $\forall 1<k<n-1,~[a_1,\dots,a_n]=[[a_1,\dots,a_k],[a_{k+1},\dots,a_n]]$;
-   Nếu $a_i\mid m,~\forall 1\leq i\leq n$, thì $[a_1,\dots,a_n]\mid m$;
-   $[ma_1,\dots,ma_n]=|m|[a_1,\dots,a_n]$;
-   $[a,b,c][ab,bc,ca]=[a,b][b,c][c,a]$;
-   $[a^n,b^n]=[a,b]^n$.

Ước chung lớn nhất và bội chung nhỏ nhất có thể kết hợp tạo ra nhiều đẳng thức thú vị, chẳng hạn:

-   $(a,b)[a,b]=|ab|$;
-   $(ab,bc,ca)[a,b,c]=|abc|$;
-   $\dfrac{(a,b,c)^2}{(a,b)(b,c)(a,c)}=\dfrac{[a,b,c]^2}{[a,b][b,c][a,c]}$.

Các tính chất này đều có thể chứng minh thông qua định nghĩa hoặc [Định lý phân tích duy nhất](#định-lý-cơ-bản-của-số-học), trong đó cách chứng minh bằng Định lý phân tích duy nhất dễ hiểu hơn.

### Nguyên tố cùng nhau

???+ note "Định nghĩa"
    Nếu $(a_1,a_2)=1$, ta nói $a_1$ và $a_2$ **nguyên tố cùng nhau** (**tối giản**).
    
    Nếu $(a_1,\ldots,a_k)=1$, ta nói $a_1,\ldots,a_k$ **nguyên tố cùng nhau** (**tối giản**).

Nhiều số nguyên nguyên tố cùng nhau không nhất thiết phải đôi một nguyên tố cùng nhau. Ví dụ, $6$, $10$ và $15$ nguyên tố cùng nhau, nhưng bất kỳ hai số nào trong chúng đều không nguyên tố cùng nhau.

Tính chất của nguyên tố cùng nhau và lý thuyết ước chung lớn nhất: Định lý Bézout (Bézout's identity). Xem [Định lý Bézout](./bezouts.md).

### Thuật toán Euclid

Phép chia liên tiếp (triển chuyển tương trừ) là một thuật toán, còn gọi là thuật toán Euclid. Xem [Ước chung lớn nhất](./gcd.md).

## Số nguyên tố và Hợp số

Về các thuật toán liên quan đến số nguyên tố, xem [Số nguyên tố](./prime.md).

???+ note "Định nghĩa"
    Cho số nguyên $p\ne0,\pm1$. Nếu $p$ không có ước nào khác ngoài các ước tầm thường, thì $p$ được gọi là **số nguyên tố** (**số bất khả quy**).
    
    Nếu số nguyên $a\ne0,\pm 1$ và $a$ không phải số nguyên tố, thì $a$ được gọi là **hợp số**.

$p$ và $-p$ luôn cùng là số nguyên tố hoặc cùng là hợp số. **Nếu không có chú thích gì thêm, số nguyên tố luôn chỉ số nguyên tố dương.**

Nếu ước của một số nguyên là số nguyên tố, thì số nguyên tố đó được gọi là thừa số nguyên tố (ước nguyên tố) của số nguyên đó.

Các tính chất đơn giản của số nguyên tố và hợp số:

-   Số nguyên $a$ lớn hơn $1$ là hợp số tương đương với $a$ có thể biểu diễn thành tích của hai số nguyên $d$ và $e$ ($1<d,e<a$).
-   Nếu số nguyên tố $p$ có ước $d$ lớn hơn $1$, thì $d=p$.
-   Mọi số nguyên $a$ lớn hơn $1$ chắc chắn có thể biểu diễn thành tích các số nguyên tố.
-   Với hợp số $a$, chắc chắn tồn tại số nguyên tố $p\le\sqrt{a}$ sao cho $p\mid a$.
-   Có vô hạn số nguyên tố.
-   Mọi số nguyên tố lớn hơn $3$ đều có thể biểu diễn dưới dạng $6n\pm 1$[^ref1].

## Định lý cơ bản của số học

???+ note "Bổ đề cơ bản của số học"
    Cho $p$ là số nguyên tố, $p\mid a_1a_2$, khi đó ít nhất một trong hai điều kiện $p\mid a_1$ hoặc $p\mid a_2$ xảy ra.

Chỉnh sửa nhẹ mệnh đề đảo của bổ đề cơ bản của số học cũng có thể cho ra một định nghĩa khác của số nguyên tố.

???+ note "Một định nghĩa khác của số nguyên tố"
    Với số nguyên $p\ne 0,\pm 1$, nếu với mọi số nguyên $a_1,a_2$ thỏa mãn $p\mid a_1a_2$ đều có $p\mid a_1$ hoặc $p\mid a_2$, thì $p$ được gọi là số nguyên tố.

??? tip "Mẹo"
    Động lực của định nghĩa này có thể tìm thấy trong [Ideal nguyên tố](../algebra/ring-theory.md#i-đê-an-nguyên-tố).

???+ note "Định lý cơ bản của số học (Định lý phân tích duy nhất)"
    Cho số nguyên dương $a$, khi đó luôn có biểu diễn:
    
    $$
    a=p_1p_2\cdots p_s
    $$
    
    trong đó $p_j(1\le j\le s)$ là các số nguyên tố. Hơn nữa, nếu không xét đến thứ tự, biểu diễn này là duy nhất.

???+ note "Dạng phân tích thừa số nguyên tố tiêu chuẩn"
    Trong biểu diễn trên, gộp các số nguyên tố giống nhau lại, ta thu được:
    
    $$
    a={p_1}^{\alpha_1}{p_2}^{\alpha_2}\cdots{p_s}^{\alpha_s},p_1<p_2<\cdots<p_s
    $$
    
    được gọi là dạng phân tích thừa số nguyên tố tiêu chuẩn của số nguyên dương $a$.

Định lý cơ bản của số học và bổ đề cơ bản của số học là hai định lý tương đương nhau.

## Đồng dư

???+ note "Định nghĩa"
    Cho số nguyên $m\ne0$. Nếu $m\mid(a-b)$, ta gọi $m$ là **mô-đun** (**modulo**), $a$ đồng dư với $b$ theo modulo $m$, và $b$ là **thặng dư** của $a$ theo modulo $m$. Ký hiệu là $a\equiv b\pmod m$.
    
    Ngược lại, $a$ không đồng dư với $b$ theo modulo $m$, và $b$ không phải là thặng dư của $a$ theo modulo $m$. Ký hiệu là $a\not\equiv b\pmod m$.
    
    Đẳng thức như vậy được gọi là đồng dư thức theo modulo $m$, gọi tắt là **đồng dư thức**.

Theo tính chất của phép chia hết, đồng dư thức trên cũng tương đương với $a\equiv b\pmod{(-m)}$.

Trong phần sau, nếu không có chú thích gì thêm, mô-đun $m$ luôn là **số nguyên dương**.

$b$ trong biểu thức là thặng dư của $a$ theo modulo $m$, khái niệm này hoàn toàn nhất quán với số dư. Bằng cách giới hạn phạm vi của $b$, tương ứng ta có thặng dư không âm nhỏ nhất, thặng dư có giá trị tuyệt đối nhỏ nhất, thặng dư dương nhỏ nhất của $a$ theo modulo $m$.

Các tính chất của phép đồng dư:

-   Đồng dư là [quan hệ tương đương](../order-theory.md#quan-hệ-hai-ngôi), tức là phép đồng dư có
    -   Tính phản xạ: $a\equiv a\pmod m$.
    -   Tính đối xứng: Nếu $a\equiv b\pmod m$, thì $b\equiv a\pmod m$.
    -   Tính bắc cầu: Nếu $a\equiv b\pmod m,b\equiv c\pmod m$, thì $a\equiv c\pmod m$.
-   Phép toán tuyến tính: Nếu $a,b,c,d\in\mathbf{Z},m\in\mathbf{N}^*,a\equiv b\pmod m,c\equiv d\pmod m$ thì ta có:
    -   $a\pm c\equiv b\pm d\pmod m$.
    -   $a\times c\equiv b\times d\pmod m$.
-   Cho $f(x)=\sum_{i=0}^n a_ix^i$ và $g(x)=\sum_{i=0}^n b_ix^i$ là hai đa thức hệ số nguyên, $m\in\mathbf{N}^*$, và $a_i\equiv b_i\pmod m,~0\leq i\leq n$, thì với mọi số nguyên $x$ đều có $f(x)\equiv g(x)\pmod m$. Suy ra nếu $s\equiv t\pmod m$, thì $f(s)\equiv g(t)\pmod m$.
-   Nếu $a,b\in\mathbf{Z},k,m\in\mathbf{N}^*,a\equiv b\pmod m$, thì $ak\equiv bk\pmod{mk}$.
-   Nếu $a,b\in\mathbf{Z},d,m\in\mathbf{N}^*,d\mid a,d\mid b,d\mid m$, thì khi $a\equiv b\pmod m$ đúng, ta có $\dfrac{a}{d}\equiv\dfrac{b}{d}\left(\bmod\;{\dfrac{m}{d}}\right)$.
-   Nếu $a,b\in\mathbf{Z},d,m\in\mathbf{N}^*,d\mid m$, thì khi $a\equiv b\pmod m$ đúng, ta có $a\equiv b\pmod d$.
-   Nếu $a,b\in\mathbf{Z},d,m\in\mathbf{N}^*$, thì khi $a\equiv b\pmod m$ đúng, ta có $(a,m)=(b,m)$. Nếu $d$ chia hết $m$ và một trong hai số $a,b$, thì $d$ chắc chắn chia hết số còn lại trong $a,b$.

Ngoài ra còn có tính chất nghịch đảo modulo. Xem [Nghịch đảo modulo](./inverse.md).

## Lớp đồng dư và Hệ thặng dư

Để thuận tiện cho việc thảo luận, với các tập hợp $A,B$ và phần tử $r$, ta đưa vào các ký hiệu sau:

-   $r+A:=\{r+a:a\in A\}$;
-   $rA:=\{ra:a\in A\}$;
-   $A+B:=\{a+b:a\in A,b\in B\}$;
-   $AB:=\{ab:a\in A,b\in B\}$.

???+ note "Lớp đồng dư"
    Với số nguyên khác không $m$, chia toàn bộ tập hợp số nguyên thành $|m|$ tập hợp đôi một rời nhau, sao cho hai số bất kỳ trong cùng một tập hợp đều đồng dư với nhau theo modulo $m$, ta gọi $|m|$ tập hợp này là các **lớp đồng dư** hoặc **lớp thặng dư** theo modulo $m$. Dùng $r\bmod m$ để biểu thị lớp đồng dư modulo $m$ chứa số nguyên $r$.
    
    Không khó để chứng minh với mọi số nguyên khác không $m$, cách phân hoạch trên luôn tồn tại và duy nhất.

Từ định nghĩa lớp đồng dư, ta có:

-   $r\bmod m=\{r+km:k\in\mathbf{Z}\}$;
-   $r\bmod m=s\bmod m\iff r\equiv s\pmod m$;
-   Với mọi $r,s\in\mathbf{Z}$, hoặc $r\bmod m=s\bmod m$, hoặc $(r\bmod m)\cap (s\bmod m)=\varnothing$;
-   Nếu $m_1\mid m$, thì với mọi số nguyên $r$ đều có $r+m\mathbf{Z}\subseteq r+m_1\mathbf{Z}$.

Lưu ý rằng đồng dư là quan hệ tương đương, nên lớp đồng dư chính là lớp tương đương của quan hệ đồng dư.

Ta ký hiệu tập hợp gồm tất cả các lớp đồng dư theo modulo $m$ là $\mathbf{Z}_m$, tức là

$$
\mathbf{Z}_m:=\{r\bmod m:0\leq r<m\}
$$

Không khó để nhận thấy:

-   Với mọi số nguyên $a$, $a+\mathbf{Z}_m=\mathbf{Z}_m$;
-   Với mọi số nguyên $b$ nguyên tố cùng nhau với $m$, $b\mathbf{Z}_m=\mathbf{Z}_m$.

Từ định nghĩa [Nhóm thương](../algebra/group-theory.md#nhóm-thương), ta có $\mathbf{Z}_m=\mathbf{Z}/m\mathbf{Z}$, nên đôi khi chúng ta cũng dùng $\mathbf{Z}/m\mathbf{Z}$ để biểu thị $\mathbf{Z}_m$.

Theo [Nguyên lý Dirichlet](../combinatorics/drawer-principle.md), ta có:

-   Lấy bất kỳ $m+1$ số nguyên, chắc chắn có hai số nguyên đồng dư với nhau theo modulo $m$.
-   Tồn tại $m$ số nguyên đôi một không đồng dư theo modulo $m$.

Từ đó ta đưa ra định nghĩa hệ thặng dư đầy đủ:

???+ note "Hệ thặng dư (đầy đủ)"
    Với $m$ số nguyên $a_1,a_2,\dots,a_m$, nếu với mọi số $x$, có duy nhất một số $a_i$ sao cho $x$ đồng dư với $a_i$ theo modulo $m$, thì $m$ số nguyên $a_1,a_2,\dots,a_m$ này được gọi là một **hệ thặng dư đầy đủ** modulo $m$, gọi tắt là **hệ thặng dư**.

Ta cũng có thể định nghĩa theo modulo $m$:

-   Hệ thặng dư (đầy đủ) không âm nhỏ nhất: $0,\dots,m-1$;
-   Hệ thặng dư (đầy đủ) dương nhỏ nhất: $1,\dots,m$;
-   Hệ thặng dư (đầy đủ) có giá trị tuyệt đối nhỏ nhất: $-\lfloor m/2\rfloor,\dots,-\lfloor -m/2\rfloor-1$;
-   Hệ thặng dư (đầy đủ) không dương lớn nhất: $-m+1,\dots,0$;
-   Hệ thặng dư (đầy đủ) âm lớn nhất: $-m,\dots,-1$.

Nếu không có chú thích đặc biệt, thông thường ta chỉ dùng hệ thặng dư không âm nhỏ nhất.

Ta nhận thấy mệnh đề sau đúng:

-   Trong một lớp đồng dư bất kỳ theo modulo $m$, lấy hai số nguyên bất kỳ $a_1,a_2$ đều có $(a_1,m)=(a_2,m)$.

Xét lớp đồng dư $r\bmod m$, nếu $(r,m)=1$, thì mọi phần tử của lớp đồng dư này đều nguyên tố cùng nhau với $m$, điều này cho thấy ta có thể biết được cấu trúc của tập hợp gồm tất cả các số nguyên nguyên tố cùng nhau với $m$ theo cách tương tự.

???+ note "Lớp đồng dư rút gọn"
    Với lớp đồng dư $r\bmod m$, nếu $(r,m)=1$, thì lớp đồng dư này được gọi là **lớp đồng dư rút gọn** hoặc **lớp thặng dư rút gọn**.
    
    Ta ký hiệu số lượng lớp thặng dư rút gọn modulo $m$ là $\varphi(m)$, gọi là [Hàm phi Euler](./euler-totient.md).

Ta ký hiệu tập hợp gồm tất cả các lớp đồng dư rút gọn theo modulo $m$ là $\mathbf{Z}_m^*$, tức là

$$
\mathbf{Z}_m^*:=\{r\bmod m:0\leq r<m,(r,m)=1\}
$$

???+ warning "Cảnh báo"
    Với mọi số nguyên $a$ và số nguyên $b$ nguyên tố cùng nhau với $m$, $b\mathbf{Z}_m^*=\mathbf{Z}_m^*$, nhưng $a+\mathbf{Z}_m^*$ không nhất thiết bằng $\mathbf{Z}_m^*$. Điểm này khác với $\mathbf{Z}_m$.

Theo [Nguyên lý Dirichlet](../combinatorics/drawer-principle.md), ta có:

-   Lấy bất kỳ $\varphi(m)+1$ số nguyên nguyên tố cùng nhau với $m$, chắc chắn có hai số nguyên đồng dư với nhau theo modulo $m$.
-   Tồn tại $\varphi(m)$ số nguyên nguyên tố cùng nhau với $m$ và đôi một không đồng dư theo modulo $m$.

Từ đó ta đưa ra định nghĩa hệ thặng dư rút gọn:

???+ note "Hệ thặng dư rút gọn"
    Với $t=\varphi(m)$ số nguyên $a_1,a_2,\dots,a_t$, nếu $(a_i,m)=1,~\forall 1\leq i\leq t$, và với mọi số $x$ thỏa mãn $(x,m)=1$, có duy nhất một số $a_i$ sao cho $x$ đồng dư với $a_i$ theo modulo $m$, thì $t$ số nguyên $a_1,a_2,\dots,a_t$ này được gọi là **hệ thặng dư rút gọn** modulo $m$.

Tương tự, ta cũng có thể định nghĩa các khái niệm như hệ thặng dư rút gọn không âm nhỏ nhất, v.v.

Nếu không có chú thích đặc biệt, thông thường ta chỉ dùng hệ thặng dư rút gọn không âm nhỏ nhất.

### Hợp thành của hệ thặng dư

Với số nguyên dương $m$, ta có định lý sau:

-   Nếu $m=m_1m_2,~1\leq m_1,m_2$, gọi $Z_{m_1},Z_{m_2}$ lần lượt là hệ thặng dư **đầy đủ** theo modulo $m_1,m_2$, thì với mọi $a$ nguyên tố cùng nhau với $m_1$ đều có:

    $$
    Z_m=aZ_{m_1}+m_1Z_{m_2}.
    $$

    là hệ thặng dư **đầy đủ** theo modulo $m$. Suy ra, nếu $m=\prod_{i=1}^k m_i,~1\leq m_1,m_2,\dots,m_k$, gọi $Z_{m_1},\dots,Z_{m_k}$ lần lượt là hệ thặng dư **đầy đủ** theo modulo $m_1,\dots,m_k$, thì:

    $$
    Z_m=\sum_{i=1}^k\left(\prod_{j=1}^{i-1}m_j\right)Z_{m_i}.
    $$

    là hệ thặng dư **đầy đủ** theo modulo $m$.

???+ note "Chứng minh"
    Chỉ cần chứng minh với mọi $x,x'\in Z_{m_1}$, $y,y'\in Z_{m_2}$ thỏa mãn $ax+m_1y\equiv ax'+m_1y'\pmod{m_1m_2}$, đều có:
    
    $$
    ax+m_1y=ax'+m_1y'.
    $$
    
    Thực vậy, từ $m_1\mid m_1m_2$, ta có $ax+m_1y\equiv ax'+m_1y'\pmod{m_1}$, suy ra $ax\equiv ax'\pmod{m_1}$, từ $(a,m_1)=1$ suy ra $x\equiv x'\pmod{m_1}$, từ đó có $x=x'$.
    
    Tiếp theo, $m_1y\equiv m_1y'\pmod{m_1m_2}$, thì $y\equiv y'\pmod{m_2}$, tức là $y=y'$.
    
    Do đó,
    
    $$
    ax+m_1y=ax'+m_1y'.
    $$

-   Nếu $m=m_1m_2,~1\leq m_1,m_2,(m_1,m_2)=1$, gọi $Z_{m_1}^*,Z_{m_2}^*$ lần lượt là hệ thặng dư **rút gọn** theo modulo $m_1,m_2$, thì:

    $$
    Z_m^*=m_2Z_{m_1}^*+m_1Z_{m_2}^*.
    $$

    là hệ thặng dư **rút gọn** theo modulo $m$.

???+ tip "Mẹo"
    Định lý này tương đương với việc chứng minh hàm phi Euler là [hàm nhân tính](#hàm-nhân-tính).

???+ note "Chứng minh"
    Gọi $Z_{m_1},Z_{m_2}$ lần lượt là hệ thặng dư đầy đủ theo modulo $m_1,m_2$, ta đã chứng minh được
    
    $$
    Z_m=m_2Z_{m_1}+m_1Z_{m_2}
    $$
    
    là hệ thặng dư đầy đủ theo modulo $m$. Đặt $M=\{a\in Z_m:(a,m)=1\}\subseteq Z_m$, hiển nhiên $M$ là hệ thặng dư rút gọn theo modulo $m$, nên ta chỉ cần chứng minh $M=Z_m^*$ là đủ.
    
    Hiển nhiên $Z_m^*\subseteq Z_m$.
    
    Lấy bất kỳ $m_2x+m_1y\in M$, trong đó $x\in Z_{m_1}$ và $y\in Z_{m_2}$, ta có $(m_2x+m_1y,m_1m_2)=1$, từ $(m_1,m_2)=1$ suy ra
    
    $$
    1=(m_2x+m_1y,m_1)=(m_2x,m_1)=(x,m_1),
    $$
    
    $$
    1=(m_2x+m_1y,m_2)=(m_1y,m_2)=(y,m_2).
    $$
    
    Do đó suy ra $x\in Z_{m_1}^*$ và $y\in Z_{m_2}^*$, tức là $M\subseteq Z_m^*$.
    
    Lấy bất kỳ $m_2x+m_1y\in Z_m^*$, trong đó $x\in Z_{m_1}^*$ và $y\in Z_{m_2}^*$, ta có $(x,m_1)=1$ và $(y,m_2)=1$, từ $(m_1,m_2)=1$ suy ra
    
    $$
    (m_2x+m_1y,m_1)=(m_2x,m_1)=(x,m_1)=1,
    $$
    
    $$
    (m_2x+m_1y,m_2)=(m_1y,m_2)=(x,m_2)=1,
    $$
    
    Do đó suy ra $(m_2x+m_1y,m_1m_2)=1$, tức là $Z_m^*\subseteq M$.
    
    Tóm lại,
    
    $$
    Z_m^*=m_2Z_{m_1}^*+m_1Z_{m_2}^*.
    $$
    
    là hệ thặng dư **rút gọn** theo modulo $m$.

## Hàm số học

Hàm số học (còn gọi là hàm toán học sơ cấp / arithmetic function) chỉ hàm số có tập xác định là các số nguyên dương. Hàm số học cũng có thể được xem như một dãy số.

### Hàm nhân tính

???+ note "Định nghĩa"
    Trong lý thuyết số, nếu hàm $f(n)$ thỏa mãn $f(1)=1$, và $f(xy)=f(x)f(y)$ đúng với mọi $x, y \in\mathbf{N}^*$ nguyên tố cùng nhau, thì $f(n)$ là **hàm nhân tính**.
    
    Trong lý thuyết số, nếu hàm $f(n)$ thỏa mãn $f(1)=1$ và $f(xy)=f(x)f(y)$ đúng với mọi $x, y \in\mathbf{N}^*$, thì $f(n)$ là **hàm nhân tính hoàn toàn**.

#### Tính chất

Nếu $f(x)$ và $g(x)$ đều là hàm nhân tính, thì các hàm sau đây cũng là hàm nhân tính:

$$
\begin{aligned}
h(x)&=f(x^p)\\
h(x)&=f^p(x)\\
h(x)&=f(x)g(x)\\
h(x)&=\sum_{d\mid x}f(d)g\left(\dfrac{x}{d}\right)
\end{aligned}
$$

Với số nguyên dương $x$, giả sử phân tích thừa số nguyên tố duy nhất của nó là $x=\prod p_i^{k_i}$, trong đó $p_i$ là các số nguyên tố.

Nếu $F(x)$ là hàm nhân tính, thì có $F(x)=\prod F(p_i^{k_i})$.

Nếu $F(x)$ là hàm nhân tính hoàn toàn, thì có $F(x)=\prod F(p_i^{k_i})=\prod F(p_i)^{k_i}$.

#### Ví dụ

-   Hàm đơn vị: $\varepsilon(n)=[n=1]$. (Nhân tính hoàn toàn)
-   Hàm đồng nhất: $\operatorname{id}_k(n)=n^k$, $\operatorname{id}_{1}(n)$ thường được viết tắt là $\operatorname{id}(n)$. (Nhân tính hoàn toàn)
-   Hàm hằng: $1(n)=1$. (Nhân tính hoàn toàn)
-   Hàm ước số: $\sigma_{k}(n)=\sum_{d\mid n}d^{k}$. $\sigma_{0}(n)$ thường được viết tắt là $d(n)$ hoặc $\tau(n)$, $\sigma_{1}(n)$ thường được viết tắt là $\sigma(n)$.
-   Hàm phi Euler: $\varphi(n)=\sum_{i=1}^n[(i,n)=1]$.
-   Hàm Möbius: $\mu(n)=\begin{cases}1&n=1\\0&\exists d>1,d^{2}\mid n\\(-1)^{\omega(n)}&\text{otherwise}\end{cases}$, trong đó $\omega(n)$ biểu thị số lượng thừa số nguyên tố phân biệt của $n$.

### Hàm cộng tính

???+ note "Định nghĩa"
    Trong lý thuyết số, nếu hàm $f(n)$ thỏa mãn $f(1)=0$ và $f(xy)=f(x)+f(y)$ đúng với mọi $x, y \in\mathbf{N}^*$ nguyên tố cùng nhau, thì $f(n)$ là **hàm cộng tính**.
    
    Trong lý thuyết số, nếu hàm $f(n)$ thỏa mãn $f(1)=0$ và $f(xy)=f(x)+f(y)$ đúng với mọi $x, y \in\mathbf{N}^*$, thì $f(n)$ là **hàm cộng tính hoàn toàn**.

???+ warning "Hàm cộng tính"
    Hàm cộng tính trong phần này chỉ hàm cộng tính trong lý thuyết số (Additive function), cần phân biệt với ánh xạ cộng tính (Additive map) trong đại số.

#### Tính chất

Với số nguyên dương $x$, giả sử phân tích thừa số nguyên tố duy nhất của nó là $x=\prod p_i^{k_i}$, trong đó $p_i$ là các số nguyên tố.

Nếu $F(x)$ là hàm cộng tính, thì có $F(x)=\sum F(p_i^{k_i})$.

Nếu $F(x)$ là hàm cộng tính hoàn toàn, thì có $F(x)=\sum F(p_i^{k_i})=\sum F(p_i)\cdot k_i$.

#### Ví dụ

Để thuận tiện trình bày, gọi tập hợp tất cả các số nguyên tố là $\mathbf P$.

-   Số bội (số mũ) của $p$ trong phân tích thừa số nguyên tố: $\nu_p(n) = \max\{k\in\mathbf N: p^k\mid n\}$, trong đó, $p\in\mathbf P$. (Cộng tính hoàn toàn)
-   Tổng số thừa số nguyên tố (tính cả bội): $\Omega(n)=\sum_{p \in\mathbf P} \nu_p(n)$. (Cộng tính hoàn toàn)
-   Số lượng thừa số nguyên tố phân biệt: $\omega(n)=\sum_{p \in\mathbf P} [p \mid n]$.
-   Tổng tất cả các thừa số nguyên tố (tính cả bội): $a_0(n)=\sum_{p \in\mathbf P} \nu_p(n)\cdot p$. (Cộng tính hoàn toàn)
-   Tổng các thừa số nguyên tố phân biệt: $a_1(n)=\sum_{p \in\mathbf P} [p \mid n] \cdot p$.

## Hàm làm tròn

Với số thực $x$, định nghĩa **hàm sàn** (floor function) và **hàm trần** (ceiling function) lần lượt là

$$
\lfloor x\rfloor = \max\{k\in\mathbf Z:k\le x\},~\lceil x\rceil = \min\{k\in\mathbf Z:k\ge x\}.
$$

Sử dụng hàm sàn, một số thực có thể được tách thành phần nguyên và phần thập phân: $x = \lfloor x\rfloor + \{x\}$. Trong đó, $\{x\}$ biểu thị phần thập phân của $x$.

Hàm làm tròn có các tính chất cơ bản sau: ($x\in\mathbf R,~n\in\mathbf Z$)

-   $x\in\mathbf Z \iff x = \lfloor x\rfloor = \lceil x\rceil$.
-   $\lceil x\rceil - \lfloor x\rfloor = [x\notin\mathbf Z]$.
-   $x - 1 < \lfloor x\rfloor \le x \le \lceil x\rceil < x + 1$.
-   $\lfloor -x\rfloor = -\lceil x\rceil,~\lceil -x\rceil = -\lfloor x\rfloor$.
-   $\lfloor x + n\rfloor = \lfloor x\rfloor + n,~\lceil x + n\rceil = \lceil x \rceil + n$.
-   $\lfloor x\rfloor$ và $\lceil x\rceil$ đều là các hàm đơn điệu không giảm theo $x$.

Để chứng minh các đẳng thức liên quan đến hàm sàn (hàm trần), thường dùng các dạng tương đương sau: ($x\in\mathbf R,~n\in\mathbf Z$)

-   $\lfloor x\rfloor = n \iff n \le x < n + 1 \iff x - 1 < n \le x$.
-   $\lceil x\rceil = n \iff n - 1 < x \le n \iff x \le n < x + 1$.

Để chứng minh các bất đẳng thức liên quan đến hàm sàn (hàm trần), thường dùng các dạng tương đương sau: ($x\in\mathbf R,~n\in\mathbf Z$)

-   $x < n \iff \lfloor x\rfloor < n$.
-   $n < x \iff n < \lceil x\rceil$.
-   $x \le n \iff \lceil x\rceil \le n$.
-   $n \le x \iff n \le \lfloor x\rfloor$.

Các tính chất liên quan đến tổng và hiệu như sau: ($x,y\in\mathbf R$)

-   $\lfloor x\rfloor + \lfloor y\rfloor \le \lfloor x + y\rfloor \le \lfloor x\rfloor + \lfloor y\rfloor + 1$, và có đúng một dấu bằng xảy ra.
-   $\lceil x\rceil +\lceil y\rceil -1\leq \lceil x+y\rceil \leq \lceil x\rceil +\lceil y\rceil$, và có đúng một dấu bằng xảy ra.
-   $\lfloor|x - y|\rfloor \le |\lfloor x\rfloor - \lfloor y\rfloor| \le \lceil|x - y|\rceil$.
-   $\lfloor|x - y|\rfloor \le |\lceil x\rceil - \lceil y\rceil| \le \lceil|x-y|\rceil$.

Các tính chất liên quan đến thương như sau: ($x\in\mathbf R,~n\in\mathbf Z,~m\in\mathbf Z_+$)

-   $\left\lceil\dfrac{n}{m}\right\rceil = \left\lfloor\dfrac{n+m-1}{m}\right\rfloor,~\left\lfloor\dfrac{n}{m}\right\rfloor = \left\lceil\dfrac{n-m+1}{m}\right\rceil$.
-   $\left\lfloor\dfrac{x + n}{m} \right\rfloor = \left\lfloor\dfrac{\lfloor x\rfloor + n}{m} \right\rfloor,~\left\lceil\dfrac{x + n}{m} \right\rceil = \left\lceil\dfrac{\lceil x\rceil + n}{m} \right\rceil$.
-   $\left\lfloor\dfrac{\lfloor x/n\rfloor}{m}\right\rfloor = \left\lfloor\dfrac{x}{nm}\right\rfloor,~\left\lceil\dfrac{\lceil x/n\rceil}{m}\right\rceil = \left\lceil\dfrac{x}{nm}\right\rceil$.
-   Với $x > 0$, ta có $\displaystyle\left\lfloor\dfrac{x}{m}\right\rfloor = \sum_{k=1}^{\lfloor x\rfloor}[m\mid k]$.

Trong đó, tính chất thứ hai và thứ ba đều có thể coi là hệ quả trực tiếp của kết luận sau:

-   Cho $f$ là hàm liên tục tăng ngặt, và hễ $f(x)\in\mathbf Z$ thì $x\in\mathbf Z$, khi đó

    $$
    \lfloor f(x)\rfloor = \lfloor f(\lfloor x\rfloor)\rfloor,~ \lceil f(x)\rceil = \lceil f(\lceil x\rceil)\rceil.
    $$

    ??? note "Chứng minh"
        Theo tính đối xứng, chỉ cần chứng minh đẳng thức thứ nhất. Nếu $x$ là số nguyên, mệnh đề hiển nhiên đúng. Ngược lại, $\lfloor x\rfloor < x$. Theo tính đơn điệu của $f$ và hàm sàn, ta có $\lfloor f(x)\rfloor \ge \lfloor f(\lfloor x\rfloor)\rfloor$. Nếu dấu bằng không xảy ra, đặt $y = \lfloor f(x)\rfloor$, nó thỏa mãn $\lfloor f(\lfloor x\rfloor)\rfloor < y \le \lfloor f(x)\rfloor$, điều này tương đương với $f(\lfloor x\rfloor) < y \le f(x)$. Theo tính liên tục của $f$, tồn tại $\lfloor x\rfloor < x_0 \le x$ sao cho $f(x_0)=y$. Vì $y\in\mathbf Z$, nên $x_0\in\mathbf Z$, điều này mâu thuẫn với định nghĩa của $\lfloor x\rfloor$. Do đó, dấu bằng xảy ra, tức là $\lfloor f(x)\rfloor = \lfloor f(\lfloor x\rfloor)\rfloor$.

Cuối cùng là một nhóm các kết luận về tổng có chứa hàm làm tròn: ($x\in\mathbf R,~n\in\mathbf Z,~m\in\mathbf Z_+$)

-   $n = \left\lfloor\dfrac{n}{2}\right\rfloor + \left\lceil\dfrac{n}{2}\right\rceil$.
-   $n = \left\lfloor\dfrac{n}{m} \right\rfloor + \left\lfloor\dfrac{n+1}{m} \right\rfloor + \cdots + \left\lfloor\dfrac{n+m-1}{m} \right\rfloor$.
-   $n = \left\lceil\dfrac{n}{m} \right\rceil + \left\lceil\dfrac{n-1}{m} \right\rceil + \cdots + \left\lceil\dfrac{n-m+1}{m} \right\rceil$.
-   $\lfloor mx\rfloor = \lfloor x\rfloor + \left\lfloor x+\dfrac{1}{m}\right\rfloor + \cdots + \left\lfloor x+\dfrac{m-1}{m}\right\rfloor$.
-   $\lceil mx\rceil = \lceil x\rceil + \left\lceil x - \dfrac{1}{m}\right\rceil + \cdots + \left\lceil x - \dfrac{m-1}{m}\right\rceil$.
-   Khi $m\perp n$, $\displaystyle\sum_{k=1}^{m-1}\left\lfloor\dfrac{kn}{m}\right\rfloor=\dfrac{1}{2}(n-1)(m-1)$.
-   Khi $m\perp n$, $\displaystyle\sum_{k=1}^{m-1}\left\lceil\dfrac{kn}{m}\right\rceil=\dfrac{1}{2}(n+1)(m-1)$.

Việc suy ra các công thức tổng này cũng như các dạng tổng quát hơn tương tự có thể tham khảo trang [Thuật toán tựa Euclid](./euclidean.md).

Để xem thêm các tính chất và ứng dụng của hàm làm tròn, có thể tham khảo các trang sau:

-   Phép toán lấy dư: $n\bmod m = n - \left\lfloor\dfrac{n}{m}\right\rfloor m$. Nó có thể dùng để [tối ưu hóa phép toán lấy dư số nguyên](./mod-arithmetic.md#các-thuật-toán-liên-quan).
-   Sử dụng Bổ đề Gauss để chứng minh [Luật tương hỗ bậc hai](./quad-residue.md#luật-tương-hỗ-bậc-hai).
-   [Chia khối số học](./sqrt-decomposition.md), đặc biệt là phần chứng minh tính chất của nó.
-   [Công thức Legendre](./factorial.md#công-thức-legendre) để tính số mũ của thừa số nguyên tố trong giai thừa.
-   [Dãy Beatty](../game-theory/impartial-game.md#trò-chơi-wythoff), Định lý Rayleigh và trò chơi Wythoff.

## Tài liệu tham khảo và Chú thích

-   Phan Thừa Động, Phan Thừa Bưu. Lý thuyết số sơ cấp (初等数论). Nhà xuất bản Đại học Bắc Kinh.
-   [Floor and ceiling functions - Wikipedia](https://en.wikipedia.org/wiki/Floor_and_ceiling_functions)
-   Graham, Ronald L., Donald E. Knuth, and Oren Patashnik. "Concrete mathematics: a foundation for computer science." (1989).

[^ref1]: [Are all primes (past 2 and 3) of the forms 6n+1 and 6n-1?](https://primes.utm.edu/notes/faq/six.html)

[^gcdcpp]: [std::gcd - cppreference.com](https://en.cppreference.com/w/cpp/numeric/gcd)
