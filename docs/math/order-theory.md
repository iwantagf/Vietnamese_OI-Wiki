## Giới thiệu

Lý thuyết thứ tự là một nhánh của toán học sử dụng quan hệ hai ngôi để hình thức hóa khái niệm "thứ tự". Dưới đây sẽ giới thiệu các định nghĩa cơ bản của nhánh toán học này.

## Định nghĩa

### Quan hệ hai ngôi

???+ note "Định nghĩa"
    Một **quan hệ hai ngôi** (binary relation) $R$ trên tập hợp $X$ và tập hợp $Y$ được định nghĩa là bộ ba $(X,Y,G(R))$, trong đó $X$ gọi là miền xác định (domain), $Y$ gọi là đối miền (codomain), và $G(R)\subseteq X\times Y=\{(x,y):x\in X,y\in Y\}$ gọi là đồ thị (graph) của quan hệ hai ngôi $R$. $xRy$ đúng khi và chỉ khi $(x,y)\in G(R)$.
    
    Nếu $X=Y$, quan hệ hai ngôi đó được gọi là quan hệ hai ngôi thuần nhất (homogeneous relation) hoặc nội quan hệ (endorelation).
    
    Nếu không có giải thích gì thêm, các quan hệ hai ngôi trong bài viết này đều là quan hệ hai ngôi thuần nhất.

Ví dụ, quan hệ chia hết $\mid$ và nhỏ hơn hoặc bằng $\leq$ trên $\mathbf{N}_+$ đều là các quan hệ hai ngôi.

Khi nghiên cứu quan hệ hai ngôi, chúng ta thường quan tâm xem nó có những tính chất đặc biệt nào không. Với quan hệ hai ngôi $R$ trên tập hợp $S$, ta định nghĩa các tính chất đặc biệt sau:

1.  Tính phản xạ (reflexive): $(\forall~a \in S)~~aRa$,
2.  Tính phi phản xạ (irreflexive, anti-reflexive): $(\forall~a \in S)~~\lnot(aRa)$,
3.  Tính đối xứng (symmetric): $(\forall~a,b \in S)~~aRb \iff bRa$,
4.  Tính phản đối xứng (antisymmetric): $(\forall~a,b \in S)~~(aRb \land bRa) \implies a=b$,
5.  Tính bất đối xứng (asymmetric): $(\forall~a,b \in S)~~aRb \implies \lnot(bRa)$,
6.  Tính bắc cầu (transitive): $(\forall~a,b,c \in S)~~(aRb \land bRc) \implies aRc$,
7.  Tính liên kết (connected): $(\forall~a,b \in S)~~a \neq b \implies (aRb \lor bRa)$,
8.  Tính lập tốt (well-founded): $(\forall~X \subseteq S)~~X \neq \varnothing \implies(\exists~m \in X)~~(\forall~a \in X\setminus\{m\})~~\lnot(aRm)$ (tức mọi tập con khác rỗng $X$ đều có phần tử cực tiểu $m$),
9.  Tính bắc cầu của sự không thể so sánh (transitive of incomparability): $(\forall~a,b,c \in S)~~(\lnot(aRb \lor bRa) \land \lnot(bRc \lor cRb)) \implies \lnot(aRc \lor cRa)$ (nếu $\lnot(aRb \lor bRa)$, ta nói $a$ và $b$ không thể so sánh được).

Đồng thời chúng ta định nghĩa một số quan hệ hai ngôi đặc biệt:

| Quan hệ hai ngôi                                          | Phản xạ | Phi phản xạ | Đối xứng | Phản đối xứng | Bất đối xứng | Bắc cầu | Liên kết | Lập tốt | Bắc cầu của sự không thể so sánh |
| --------------------------------------------------------- | ------- | ----------- | -------- | ------------- | ------------ | ------- | -------- | ------- | -------------------------------- |
| Quan hệ tương đương (equivalence relation)                | Có      |             | Có       |               |              | Có      |          |         |                                  |
| Tiền thứ tự, giả thứ tự (preorder, quasi-order)           | Có      |             |          |               |              | Có      |          |         |                                  |
| Thứ tự bộ phận (partial order)                            | Có      |             |          | Có            |              | Có      |          |         |                                  |
| Thứ tự toàn phần (total order)                            | Có      |             |          | Có            |              | Có      | Có       |         |                                  |
| Giả thứ tự tốt (well-quasi-order)                         | Có      |             |          |               |              | Có      |          | Có      |                                  |
| Thứ tự tốt (well-order)                                   | Có      |             |          | Có            |              | Có      | Có       | Có      |                                  |
| Tiền thứ tự nghiêm ngặt (strict preorder)                 |         | Có          |          |               |              | Có      |          |         |                                  |
| Thứ tự bộ phận nghiêm ngặt (strict partial order)         |         | Có          |          |               | Có           | Có      |          |         |                                  |
| Thứ tự yếu nghiêm ngặt (strict weak order)                |         | Có          |          |               | Có           | Có      |          |         | Có                               |
| Thứ tự toàn phần nghiêm ngặt (strict total order)         |         | Có          |          |               | Có           | Có      | Có       |         |                                  |

### Các phép toán trên quan hệ

Với hai quan hệ hai ngôi $R$ và $S$ trên tập hợp $X$ và tập hợp $Y$, ta có thể định nghĩa các phép toán sau:

1.  Hợp của $R$ và $S$, ký hiệu $R\cup S$, thỏa mãn $G(R\cup S):=\{(x,y):xRy \lor xSy\}$ (ví dụ $\leq$ là hợp của $<$ và $=$),
2.  Giao của $R$ và $S$, ký hiệu $R\cap S$, thỏa mãn $G(R\cap S):=\{(x,y):xRy \land xSy\}$,
3.  Phần bù của $R$, ký hiệu $\bar{R}$, thỏa mãn $G(\bar{R}):=\{(x,y):\lnot(xRy)\}$,
4.  Đối ngẫu của $R$, ký hiệu $R^T$, thỏa mãn $G(R^T):=\{(y,x):xRy\}$.

Với quan hệ hai ngôi $R$ trên tập hợp $X$ và tập hợp $Y$ cùng quan hệ hai ngôi $S$ trên tập hợp $Y$ và tập hợp $Z$, ta có thể định nghĩa hợp thành $S\circ R$ thỏa mãn $G(S\circ R):=\{(x,z):(\exists~y\in Y)~~xRy\land ySz\}$.

### Tập sắp thứ tự bộ phận

???+ note "Định nghĩa"
    Nếu một quan hệ hai ngôi $\preceq$ trên tập hợp $S$ có **tính phản xạ**, **tính phản đối xứng**, **tính bắc cầu**, thì $S$ được gọi là **tập sắp thứ tự bộ phận** (partially ordered set, poset), và $\preceq$ là một **thứ tự bộ phận** (partial order) trên $S$.
    
    Nếu thứ tự bộ phận $\preceq$ còn có **tính liên kết**, thì nó được gọi là **thứ tự toàn phần** (total order), và tập hợp tương ứng được gọi là **tập sắp thứ tự toàn phần** (totally ordered set), **tập sắp thứ tự tuyến tính** (linearly ordered set, loset), hoặc **tập sắp thứ tự đơn giản** (simply ordered set).

Không khó để nhận thấy $\mathbf{N}$, $\mathbf{Z}$, $\mathbf{Q}$, $\mathbf{R}$ đều tạo thành tập sắp thứ tự toàn phần đối với $\leq$.

### Biểu diễn trực quan của tập sắp thứ tự bộ phận: Biểu đồ Hasse

Đối với tập sắp thứ tự bộ phận hữu hạn, ta có thể dùng biểu đồ Hasse để biểu diễn trực quan quan hệ thứ tự bộ phận trên đó.

???+ note "Định nghĩa"
    Với tập sắp thứ tự bộ phận hữu hạn $S$ và thứ tự bộ phận $\preceq$ trên nó, định nghĩa $x\prec y\iff (x\preceq y\land x\neq y)$. **Biểu đồ Hasse** tương ứng của nó là đồ thị $G=\langle V,E\rangle$ thỏa mãn các điều kiện sau:
    
    -   $V=S$,
    -   $E=\{(x,y)\in S\times S: x\prec y \land ((\nexists~z\in S)~~x\prec z\prec y)\}$

Ví dụ, với tập lũy thừa $S$ của tập $\{0,1,2\}$ và quan hệ bao hàm tập hợp $\subseteq$, biểu đồ Hasse tương ứng là:

![](images/order-theory1.svg)

Do thứ tự bộ phận có tính phản đối xứng nên biểu đồ Hasse chắc chắn là [đồ thị có hướng không chu trình (DAG)](../graph/dag.md), từ đó ta có thể dựa vào [Sắp xếp Topo](../graph/topo.md) để xây dựng thứ tự toàn phần cho bất kỳ tập sắp thứ tự bộ phận hữu hạn nào.

### Xích và phản xích

???+ note "Định nghĩa"
    Với tập sắp thứ tự bộ phận $S$ và thứ tự bộ phận $\preceq$ trên nó, tập con sắp thứ tự toàn phần của $S$ được gọi là **xích** (chain). Nếu hai phần tử bất kỳ khác nhau trong tập con $T$ của $S$ đều không thể so sánh được (tức $(\forall~a,b \in T)~~a \neq b \implies (a \npreceq b \land b \npreceq a)$), thì $T$ được gọi là **phản xích** (antichain).
    
    Với tập sắp thứ tự bộ phận $S$ và thứ tự bộ phận $\preceq$ trên nó, ta gọi độ dài của phản xích dài nhất trong $S$ là **độ rộng** (partial order width).

Ví dụ, với tập lũy thừa $S$ của tập $\{0,1,2\}$ và quan hệ bao hàm tập hợp $\subseteq$, $\{\varnothing,\{1\},\{1,2\}\}$ là một xích, $\{\{1\},\{0,2\}\}$ là một phản xích, và độ rộng của $S$ là $3$.

### Các phần tử đặc biệt trong tập tiền thứ tự

Trong tập tiền thứ tự, ta có thể định nghĩa các khái niệm phần tử cực đại (cực tiểu), cận trên (cận dưới), cận trên đúng (cận dưới đúng), v.v. Các khái niệm này có thể mở rộng sang các quan hệ thứ tự khác.

???+ note "Định nghĩa"
    Với tập tiền thứ tự $S$ và tiền thứ tự $\preceq$ trên nó, xét phần tử $m$ trong $S$:
    
    1.  Nếu $(\forall~a \in S\setminus\{m\})~~\lnot(m\preceq a)$, thì $m$ được gọi là **phần tử cực đại** (maximal element),
    2.  Nếu với $T \subseteq S$ thỏa mãn $(\forall~t\in T)~~t\preceq m$, thì $m$ được gọi là **cận trên** (upper bound) của $T$,
    3.  Nếu với $T \subseteq S$ thỏa mãn $m$ là cận trên của $T$ và với mọi cận trên $n$ bất kỳ của $T$ đều có $m \preceq n$, thì $m$ được gọi là **cận trên đúng** (supremum) của $T$.
    
    Tương tự có thể định nghĩa **phần tử cực tiểu** (minimal element), **cận dưới** (lower bound) và **cận dưới đúng** (infimum).

Ví dụ, $1$ là phần tử cực tiểu và cận dưới của $\mathbf{N}_+$.

Có thể chứng minh:

-   Trong tập tiền thứ tự, phần tử cực đại (cực tiểu), cận trên (cận dưới), cận trên đúng (cận dưới đúng) không nhất thiết tồn tại, và ngay cả khi tồn tại cũng không nhất thiết duy nhất.

-   Nếu tập con $T$ của tập sắp thứ tự bộ phận $S$ tồn tại cận trên đúng (cận dưới đúng), thì nó chắc chắn duy nhất.

    Ta có thể ký hiệu cận trên đúng và cận dưới đúng của $T$ lần lượt là $\sup T$, $\inf T$. Nếu tập sắp thứ tự bộ phận $S$ có cả cận trên và cận dưới, thì $S$ được gọi là bị chặn.

Trong tập sắp thứ tự bộ phận vô hạn, phần tử cực đại không nhất thiết tồn tại. Có thể dùng **Bổ đề Zorn** (Zorn's Lemma) để kiểm tra sự tồn tại của phần tử cực đại trong tập sắp thứ tự bộ phận vô hạn.

???+ note "[Bổ đề Zorn](https://en.wikipedia.org/wiki/Zorn%27s_lemma)"
    **Bổ đề Zorn** còn được gọi là **Bổ đề Kuratowski–Zorn**, có nội dung là: nếu mọi xích của một tập sắp thứ tự bộ phận khác rỗng đều có cận trên, thì tập sắp thứ tự bộ phận đó tồn tại phần tử cực đại.

Bổ đề Zorn tương đương với **[Tiên đề chọn](https://en.wikipedia.org/wiki/Axiom_of_choice)** và **[Định lý sắp thứ tự tốt](https://en.wikipedia.org/wiki/Well-ordering_theorem)**.

### Tập có hướng và dàn

Chúng ta biết rằng nếu tập con của tập sắp thứ tự bộ phận tồn tại cận trên đúng (cận dưới đúng) thì nó chắc chắn duy nhất. Tuy nhiên điều này không áp dụng cho phần tử cực đại (cực tiểu). Ví dụ: xét tập sắp thứ tự bộ phận $S=\{\{0\},\{1\},\{2\},\{0,1\},\{0,2\},\{1,2\}\}$ với thứ tự bộ phận $\subseteq$, không khó thấy nó có $3$ phần tử cực đại và $3$ phần tử cực tiểu.

Ta muốn thêm điều kiện cho tập sắp thứ tự bộ phận sao cho phần tử cực đại (cực tiểu) một khi tồn tại sẽ chắc chắn duy nhất, từ đó định nghĩa phần tử lớn nhất (nhỏ nhất).

???+ note "Tập có hướng"
    Với tập tiền thứ tự $S$ và tiền thứ tự $\preceq$ trên nó, nếu $(\forall~a,b\in S)~~(\exists~c\in S)~~a\preceq c\land b\preceq c$, thì $\preceq$ được gọi là một **hướng** (direction) của $S$, và $S$ được gọi là **tập có hướng** (directed set) hoặc **tập lọc** (filtered set).
    
    Đôi khi tập $S$ thỏa mãn định nghĩa trên còn được gọi là **tập có hướng lên** (upward directed set), tương tự có thể định nghĩa **tập có hướng xuống** (downward directed set).

Tập có hướng cũng có thể được định nghĩa theo cách sau:

???+ note "Định nghĩa tương đương của tập có hướng"
    Với tập tiền thứ tự $S$ và tiền thứ tự $\preceq$ trên nó, nếu mọi tập con hữu hạn $T$ của $S$ đều có cận trên, thì $\preceq$ được gọi là một hướng của $S$, và $S$ được gọi là tập có hướng.

Không khó để nhận thấy:

-   Nếu tập có hướng lên tồn tại phần tử cực đại, thì nó chắc chắn duy nhất. Ta gọi phần tử cực đại của tập có hướng lên là **phần tử lớn nhất** (greatest element).
-   Nếu tập có hướng xuống tồn tại phần tử cực tiểu, thì nó chắc chắn duy nhất. Ta gọi phần tử cực tiểu của tập có hướng xuống là **phần tử nhỏ nhất** (least element).

Trong tập sắp thứ tự bộ phận có hướng, với mọi phần tử $a,b$, $\{a,b\}$ đều có cận trên; nếu thay cận trên bằng cận trên đúng, ta thu được định nghĩa của nửa dàn hợp.

Với tập sắp thứ tự bộ phận $S$ và thứ tự bộ phận $\preceq$ trên nó:

???+ note "Nửa dàn hợp"
    Nếu với mọi phần tử $a,b$ trong $S$, $\{a,b\}$ đều có cận trên đúng $c$, thì $S$ được gọi là **nửa dàn hợp** (join-semilattice, upper semilattice), và ta gọi $c$ là **hợp** (join) của $a$ và $b$, ký hiệu là $a\lor b$.

???+ note "Nửa dàn giao"
    Nếu với mọi phần tử $a,b$ trong $S$, $\{a,b\}$ đều có cận dưới đúng $c$, thì $S$ được gọi là **nửa dàn giao** (meet-semilattice, lower semilattice), và ta gọi $c$ là **giao** (meet) của $a$ và $b$, ký hiệu là $a\land b$.

???+ note "Dàn"
    Nếu $S$ vừa là nửa dàn hợp vừa là nửa dàn giao, thì $S$ được gọi là **dàn** (lattice).

Ví dụ, tập hợp các ước nguyên dương của $60$, $S=\{1,2,3,4,5,6,10,12,15,20,30,60\}$, tạo thành tập sắp thứ tự bộ phận theo quan hệ chia hết; với mọi số nguyên dương $a,b$ trên đó, $\operatorname{lcm}(a,b)$ là hợp của $a$ và $b$, $\gcd(a,b)$ là giao của $a$ và $b$, do đó $S$ là một dàn.

### Đối ngẫu

Trong lý thuyết thứ tự, đối ngẫu là một khái niệm rất phổ biến, chẳng hạn như phần tử cực đại đối ngẫu với phần tử cực tiểu, cận trên đối ngẫu với cận dưới, cận trên đúng đối ngẫu với cận dưới đúng như đã đề cập ở trên.

Với tập sắp thứ tự bộ phận $P$ và thứ tự bộ phận $\preceq$ trên nó, định nghĩa tập sắp thứ tự bộ phận **đối ngẫu** (dual, opposite) $P^d$ thỏa mãn: $x \preceq y$ đúng trong $P$ khi và chỉ khi $y \preceq x$ đúng trong $P^d$. Đảo ngược chiều các cạnh trong biểu đồ Hasse của $P$ sẽ thu được biểu đồ Hasse của $P^d$.

## Định lý Dilworth và Định lý Mirsky

Với tập sắp thứ tự bộ phận hữu hạn $S$ và thứ tự bộ phận $\preceq$ trên nó, ta có cặp định lý đối ngẫu sau:

???+ note "Định lý Dilworth"
    Độ rộng của $S$ (độ dài phản xích dài nhất) bằng số lượng xích ít nhất cần để phủ $S$.
    
    ??? note "Chứng minh"
        Xét phương pháp quy nạp toán học. Khi $|S|\leq 3$, mệnh đề hiển nhiên đúng.
        
        Giả sử mệnh đề đúng với mọi tập sắp thứ tự bộ phận có số phần tử nhỏ hơn $|S|$, gọi độ rộng của $S$ là $d$. Nếu mọi phần tử trong $S$ đều không thể so sánh với nhau thì mệnh đề hiển nhiên đúng; ngược lại, lấy một xích có độ dài lớn hơn $1$ trong $S$, gọi phần tử nhỏ nhất của nó là $m$ và phần tử lớn nhất là $M$.
        
        Không mất tính tổng quát, giả sử xích này là xích cực đại, khi đó $m$ là phần tử cực tiểu của $S$ và $M$ là phần tử cực đại của $S$. Đặt $T=S\setminus\{m,M\}$. Nếu độ rộng của $T$ không vượt quá $d-1$, thì theo giả thiết quy nạp $T$ có thể được phủ bởi tối đa $d-1$ xích, suy ra $S$ có thể được phủ bởi các xích đó cộng thêm xích $\{m,M\}$, mệnh đề đúng. Ngược lại, độ rộng của $T$ cũng bằng $d$, gọi một phản xích dài nhất trong $T$ là $A$.
        
        Ta xét hai tập hợp sau:
        
        $$
        S^+:=\{x\in S:(\exists~a\in A)~~a\preceq x\}
        $$
        
        $$
        S^-:=\{x\in S:(\exists~a\in A)~~x\preceq a\}
        $$
        
        Không khó để nhận thấy các tính chất sau:
        
        -   $S^+\cup S^-=S$,
        -   $S^+\cap S^-=A$,
        -   $|S^+|<|S|$, $|S^-|<|S|$ (vì $m\notin S^+$ và $M\notin S^-$).
        
        Áp dụng giả thiết quy nạp cho cả $S^+$ và $S^-$, số xích phủ tối thiểu của hai tập hợp này đều là $d$, và mỗi xích trong đó chứa đúng một phần tử $a$ thuộc $A$. Gọi các xích đó lần lượt là $C_a^+$, $C_a^-$, thì $\{C_a^-\cup\{a\}\cup C_a^+\}_{a\in A}$ là một cách phủ $S$ bằng số xích tối thiểu, mệnh đề được chứng minh.

???+ note "Định lý Mirsky"
    Độ dài xích dài nhất của $S$ bằng số lượng phản xích ít nhất cần để phủ $S$.
    
    ??? note "Chứng minh"
        Giả sử độ dài xích dài nhất của $S$ là $d$, theo định nghĩa, số phản xích phủ tối thiểu ít nhất là $d$.
        
        Gọi $f(s)$ là độ dài của xích dài nhất có phần tử nhỏ nhất là $s$. Chú ý rằng nếu $f(s)=f(t)$ thì $s$ và $t$ không thể so sánh được, suy ra $(\forall~n\in\mathbf{N})~~f^{-1}(\{n\})$ đều là phản xích, trong đó $f^{-1}(\{n\}):=\{a\in S:f(a)=n\}$ được gọi là [tập mức (level set)](https://en.wikipedia.org/wiki/Level_set).
        
        Do đó không khó suy ra $\{f^{-1}(\{i\}):1\leq i\leq d\}$ là một cách phủ bằng phản xích, suy ra số phản xích phủ tối thiểu nhiều nhất là $d$.

Định lý Dilworth tương đương với [Định lý ghép cặp Hall](../graph/graph-matching/graph-match.md#định-lý-hall).

Ta có thể dùng định lý Dilworth để chứng minh định lý sau:

???+ note "Định lý Erdős–Szekeres"
    Một dãy số thực $\{a_i\}$ có ít nhất $rs+1$ phần tử thì hoặc có một dãy con không giảm độ dài $r+1$, hoặc có một dãy con không tăng độ dài $s+1$.
    
    ??? note "Chứng minh"
        Giả sử độ dài dãy là $n\geq rs+1$, định nghĩa tập sắp thứ tự bộ phận $\{(i,a_i)\}_{i=1}^{n}$ với thứ tự bộ phận $\preceq$ được định nghĩa như sau:
        
        $$
        (i,a_i)\preceq (j,a_j)\iff (i\leq j\land a_i\leq a_j)
        $$
        
        Giả sử độ rộng của tập sắp thứ tự bộ phận này không vượt quá $s$, khi đó theo định lý Dilworth, tập sắp thứ tự bộ phận này có thể được phủ bởi tối đa $s$ xích. Nếu độ dài của các xích này đều không vượt quá $r$, thì số phần tử trong dãy tối đa là $rs$, mâu thuẫn với giả thiết.

### Bài tập ví dụ

???+ note "[Luogu P1020 [NOIP1999 Bảng Nâng cao] Đánh chặn tên lửa](https://www.luogu.com.cn/problem/P1020)"
    Một quốc gia để phòng thủ trước các cuộc tấn công bằng tên lửa của nước địch đã phát triển một hệ thống đánh chặn tên lửa. Tuy nhiên hệ thống đánh chặn tên lửa này có một nhược điểm: mặc dù phát đạn đầu tiên của nó có thể đạt tới độ cao bất kỳ, nhưng mỗi phát đạn sau đó đều không thể cao hơn độ cao của phát trước. Một ngày nọ, radar phát hiện tên lửa của nước địch bay tới. Vì hệ thống này vẫn đang trong giai đoạn thử nghiệm nên chỉ có một bộ, do đó có thể không đánh chặn được hết tất cả tên lửa.
    
    Nhập vào độ cao của các tên lửa lần lượt bay tới, hãy tính xem hệ thống này có thể đánh chặn tối đa bao nhiêu tên lửa, và nếu muốn đánh chặn toàn bộ tên lửa thì cần trang bị ít nhất bao nhiêu bộ hệ thống đánh chặn tên lửa như vậy.
    
    Với toàn bộ dữ liệu, độ cao của tên lửa là số nguyên dương và không vượt quá $5\times 10^4$.
    
    ??? note "Lời giải"
        Giả sử có tổng cộng $n$ tên lửa, độ cao của tên lửa thứ $i$ là $h_i$, khi đó tập hợp $\{(i,h_i)\}_{i=1}^{n}$ là một tập sắp thứ tự bộ phận, với thứ tự bộ phận $\preceq$ được định nghĩa là:
        
        $$
        (i,h_i)\preceq(j,h_j) \iff (i\leq j \land h_i\geq h_j)
        $$
        
        Từ đó theo định lý Dilworth ta có: **Số dãy con không tăng ít nhất cần để phủ một dãy bằng độ dài dãy con tăng dài nhất**. Do vậy có thể giải bài toán này bằng [cách làm $O(n\log n)$ của dãy con không giảm dài nhất](../dp/basic.md#thuật-toán-2).
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/math/code/order-theory/order-theory_1.cpp"
        ```

???+ note "[[TJOI2015] Toán tổ hợp](https://www.luogu.com.cn/problem/P3974)"
    Cho một đồ thị lưới $n$ hàng $m$ cột, trong đó mỗi ô đều có một số lượng kho báu nhất định. Mỗi lần xuất phát từ góc trên bên trái, chỉ có thể đi sang phải hoặc xuống dưới, mỗi lần đi qua một ô chỉ được nhặt tối đa một kho báu. Hỏi cần đi ít nhất bao nhiêu lần mới có thể nhặt hết toàn bộ kho báu.
    
    $1\le n \le 1000$, $1\le m \le 1000$, số kho báu trong mỗi ô không vượt quá $10^6$.
    
    ??? note "Lời giải"
        Không xét trọng số đỉnh của đồ thị lưới, không khó nhận thấy việc đi trên đồ thị lưới theo quy tắc đã cho tương đương với việc đi trên DAG, từ đó có thể coi nó như biểu đồ Hasse, xây dựng tập sắp thứ tự bộ phận, rồi theo định lý Dilworth ta có: **Số xích phủ tối thiểu của DAG bằng kích thước tập độc lập cực đại của các đỉnh**.
        
        Do đó đáp án bài toán chính là tổng trọng số lớn nhất của tập đỉnh độc lập trên đồ thị lưới đã cho.
        
        Gọi $a_{ij}$ là trọng số tại ô $(i,j)$ của đồ thị lưới, $f(i,j)$ là đáp án trong lưới con từ $(i,j)$ đến $(1,m)$. Chú ý rằng mỗi ô đều không kề với ô ở góc trên bên phải của nó, nên phương trình chuyển trạng thái là:
        
        $$
        f(i,j)=\max\{f(i-1,j),f(i,j+1),f(i-1,j+1)+a_{ij}\}
        $$
        
        Đáp án chính là $f(n,1)$.
    
    ??? note "Code tham khảo"
        ```cpp
        --8<-- "docs/math/code/order-theory/order-theory_2.cpp"
        ```

### Bài tập luyện thêm

-   [\[CTSC2008\] Tế lễ](https://www.luogu.com.cn/problem/P4298)
-   [CodeForces 590E Birthday](https://codeforces.com/problemset/problem/590/E)

## Ứng dụng trong C++

Xem thêm: [STL liên quan đến sắp xếp - Cơ bản về thuật toán](../basic/stl-sort.md).

Trong C++ STL có ứng dụng của lý thuyết thứ tự trong [các thuật toán và cấu trúc dữ liệu cần sử dụng phép so sánh](https://en.cppreference.com/w/cpp/named_req/Compare#Standard_library). Chúng ta thường cần tự định nghĩa bộ so sánh (comparator) trong C++, và STL [yêu cầu](https://en.cppreference.com/w/cpp/named_req/Compare) nó phải là **thứ tự yếu nghiêm ngặt**. Gọi $<$ là bộ so sánh tự định nghĩa, khi đó ta có thể định nghĩa:

-   $x>y$ là $y<x$;
-   $x \leq y$ là $y \nless x$;
-   $x \geq y$ là $x \nless y$;
-   $x=y$ là $x \nless y\land y \nless x$.

## Tài liệu tham khảo và đọc thêm

1.  [Order theory - From Academic Kids](https://academickids.com/encyclopedia/index.php/Order_theory)
2.  [Binary Relation - Wikipedia](https://en.wikipedia.org/wiki/Binary_relation)
3.  [Order Theory - Wikipedia](https://en.wikipedia.org/wiki/Order_theory)
4.  [Hasse diagram - Wikipedia](https://en.wikipedia.org/wiki/Hasse_diagram)
5.  [Directed set - Wikipedia](https://en.wikipedia.org/wiki/Directed_set)
6.  [Order Theory, Lecture Notes by Mark Dean for Decision Theory](http://www.columbia.edu/~md3405/DT_Order_15.pdf)
7.  Lư Khai Trừng, Lư Hoa Minh, [《Toán tổ hợp》 (Tái bản lần thứ 3)](http://www.tup.tsinghua.edu.cn/bookscenter/book_00458101.html), 2006
8.  [List of Order Theory Topics - Wikipedia](https://en.wikipedia.org/wiki/List_of_order_theory_topics)
9.  [Bàn sơ lược về ứng dụng của sắp xếp hoán đổi phần tử kề nhau và các vấn đề cần lưu ý by ouuan](https://ouuan.github.io/post/%E6%B5%85%E8%B0%88%E9%82%BB%E9%A1%B9%E4%BA%A4%E6%8D%A2%E6%8E%92%E5%BA%8F%E7%9A%84%E5%BA%94%E7%94%A8%E4%BB%A5%E5%8F%8A%E9%9C%80%E8%A6%81%E6%B3%A8%E6%84%8F%E7%9A%84%E9%97%AE%E9%A2%98/)
10. [One thing you should know about comparators—Strict Weak Ordering](https://codeforces.com/blog/entry/72525)
11. [Dilworth's theorem - Wikipedia](https://en.wikipedia.org/wiki/Dilworth%27s_theorem)
12. [Dilworth's Theorem | Brilliant Math & Science Wiki](https://brilliant.org/wiki/dilworths-theorem/)
13. [Hall's marriage theorem - Wikipedia](https://en.wikipedia.org/wiki/Hall%27s_marriage_theorem)
14. [Hall's Marriage Theorem | Brilliant Math & Science Wiki](https://brilliant.org/wiki/hall-marriage-theorem/)
15. [Ghi chú học tập Dilworth - Selfish](https://www.luogu.com.cn/blog/Rolling-Code/dilworth)
