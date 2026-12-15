Trong logic toán học, đại số Boolean (boolean algebra) là một nhánh của đại số. Trong đại số sơ cấp, giá trị của biến là các con số, và các phép toán chính được nghiên cứu là phép cộng, phép nhân, phép lũy thừa cùng với các phép toán nghịch đảo của ba phép toán này. Còn trong đại số Boolean, giá trị của biến chỉ có hai loại là **đúng** và **sai** (thường được ký hiệu là $1$ và $0$), và các phép toán chính được nghiên cứu là phép hội (AND, $\land$), phép tuyển (OR, $\lor$), phép phủ định (NOT, $\lnot$). Cũng giống như đại số sơ cấp là một hình thức mô tả các phép toán trên số, đại số Boolean là một hình thức mô tả các phép toán logic.

## Hàm Boolean

???+ abstract "Định nghĩa"
    **Hàm Boolean** (boolean function) là hàm có dạng $f:\mathbf{B}^k\to \mathbf{B}$, trong đó $\mathbf{B}=\{0,1\}$ là **miền Boolean** (boolean domain), và số nguyên không âm $k$ là **số ngôi** (arity) của hàm Boolean đó. Hàm Boolean với $k=1$ gọi là hàm một ngôi, và tương tự cho các trường hợp khác. Khi $k=0$, ta coi hàm suy biến thành một hằng số trong $\mathbf{B}$.

Thông thường ta chỉ nghiên cứu hàm Boolean một ngôi và hai ngôi. Nếu không có giải thích gì thêm, các hàm Boolean dưới đây đều giới hạn trong hai loại này.

Ngoài cách biểu diễn hàm thông thường, chúng ta còn có thể dùng **bảng chân trị** (truth table), **cổng logic** (logic gate), [biểu đồ Venn](https://en.wikipedia.org/wiki/Venn_diagram) để biểu diễn hàm Boolean.

???+ abstract "Bảng chân trị"
    Đối với một hàm Boolean, ta liệt kê tất cả các trường hợp đầu vào và xếp các đầu vào cùng đầu ra tương ứng thành một bảng; bảng này được gọi là bảng chân trị.

Hàm Boolean $n$ ngôi cũng có thể được biểu diễn bằng một **công thức mệnh đề** (propositional formula) chứa $n$ biến. Hai công thức mệnh đề $p$ và $q$ **tương đương logic** (logically equivalent) khi và chỉ khi chúng mô tả cùng một hàm Boolean, ký hiệu là $p\iff q$.

Dưới đây là một số hàm Boolean phổ biến; chúng ta cũng gọi chung các hàm Boolean này là **liên từ logic** (logical connective) hoặc **toán tử logic** (logical operator):

| Tên gọi (logic toán học)                                                 | Tên gọi khác                                 | Ký hiệu                           |
| ------------------------------------------------------------------------ | -------------------------------------------- | --------------------------------- |
| Hằng đúng (truth, tautology)                                             |                                              | $\top$                            |
| Hằng sai (falsity, contradiction)                                        |                                              | $\bot$                            |
| Mệnh đề                                                                  | Chính nó                                     | $A$                               |
| Phủ định (negation)                                                      | Phủ định (NOT)                               | $\lnot A$                         |
| Hội (conjunction)                                                        | Và (AND)                                     | $A \land B$                       |
| Tuyển (disjunction)                                                      | Hoặc (OR)                                    | $A \lor B$                        |
| Phủ định của hội (non-conjunction)                                       | Và-phủ định (NAND), gạch đứng Sheffer        | $A \bar{\land} B$, $A\uparrow B$  |
| Phủ định của tuyển (non-disjunction)                                     | Hoặc-phủ định (NOR)                          | $A \bar{\lor} B$, $A\downarrow B$ |
|                                                                          | Hoặc loại trừ (Exclusive-OR, XOR)            | $A \oplus B$                      |
|                                                                          | Hoặc-phủ định loại trừ (Exclusive-NOR, XNOR) | $A \odot B$                       |
| Kéo theo vật chất (material implication)[^note1]                         |                                              | $A \to B$                         |
| Không kéo theo vật chất (material nonimplication)[^note1]                |                                              | $A \nrightarrow B$                |
| Kéo theo ngược (converse implication)[^note1]                            |                                              | $A \gets B$                       |
| Không kéo theo ngược (converse nonimplication)[^note1]                   |                                              | $A \nleftarrow B$                 |
| Hai điều kiện (biconditional), tương đương (equivalence)[^note1][^note2] |                                              | $A \leftrightarrow B$             |
| Không tương đương (non-equivalence)[^note1][^note3]                      |                                              | $A \nleftrightarrow B$            |

Bảng chân trị tương ứng (từ [Wikipedia](https://commons.wikimedia.org/wiki/File:Logical_connectives_table.svg), có chỉnh sửa nhẹ):

![](./images/logical-connectives-table.svg)

Biểu đồ Venn và [Biểu đồ Hasse](./order-theory.md#biểu-diễn-trực-quan-của-tập-sắp-thứ-tự-bộ-phận-biểu-đồ-hasse) tương ứng (lấy quan hệ bao hàm tập hợp $\subseteq$ làm thứ tự bộ phận, từ [Wikipedia](https://en.wikipedia.org/wiki/File:Logical_connectives_Hasse_diagram.svg), có chỉnh sửa nhẹ):

![](./images/logical-connectives-hasse-diagram.svg)

Vì đầu vào của hàm Boolean $n$ ngôi có $2^n$ trường hợp, nên có tất cả $2\uparrow (2\uparrow n)$ hàm Boolean $n$ ngôi, trong đó $\uparrow$ là ký hiệu mũi tên Knuth.

Chúng ta gọi tổ hợp của các toán tử logic là **biểu thức logic** (logical expression).

Nếu coi $\mathbf{B}$ là một [lớp thặng dư](./number-theory/basic.md#lớp-đồng-dư-và-hệ-thặng-dư) theo modulo $2$, khi đó phép XOR tương đương với phép cộng modulo $2$, và phép AND tương đương với phép nhân modulo $2$, vì vậy đôi khi ta cũng dùng $\mathbf{Z}_2$ để biểu diễn miền Boolean.

### Thứ tự ưu tiên

Toán tử logic một ngôi có độ ưu tiên cao hơn toán tử logic hai ngôi, tức là độ ưu tiên của $\lnot$ cao hơn độ ưu tiên của $\land$, $\lor$, $\oplus$, v.v.

Độ ưu tiên giữa các toán tử logic hai ngôi có nhiều quy ước khác nhau: một số tài liệu cho rằng $\land$, $\lor$, $\oplus$ có độ ưu tiên cao hơn $\to$, $\gets$, $\leftrightarrow$, trong khi một số tài liệu khác lại giữ quan điểm ngược lại. Vì vậy, khi sử dụng, nên thêm nhiều dấu ngoặc đơn để làm rõ thứ tự thực hiện.

Quy định trong C++ xem tại [Bảng tổng hợp thứ tự ưu tiên toán tử C++](../lang/op.md#bảng-tổng-hợp-độ-ưu-tiên-toán-tử-c).

### Toán tử tự đủ và tập toán tử đầy đủ

Thực tế, chúng ta chỉ cần dùng NAND hoặc NOR là có thể biểu diễn tất cả các toán tử logic còn lại, và CPU cũng được xây dựng dựa trên nguyên lý này. Tuy nhiên, vì bốn toán tử logic **AND, OR, NOT, XOR** có tính chất tốt hơn, nên khi nghiên cứu đại số Boolean chúng ta thường chỉ sử dụng bốn hàm này.

??? example "Cách biểu diễn các toán tử logic còn lại bằng NAND và NOR tương ứng"
    Ta có
    
    -   $\lnot p=p\bar{\land} p=p\bar{\lor} p$,
    -   $p\land q=(p\bar{\land}q)\bar{\land}(p\bar{\land}q)=(p\bar{\lor}p)\bar{\lor}(q\bar{\lor}q)$,
    -   $p\lor q=(p\bar{\land}p)\bar{\land}(q\bar{\land}q)=(p\bar{\lor}q)\bar{\lor}(p\bar{\lor}q)$,
    -   $p\to q=p\bar{\land} (q\bar{\land} q)=((p\bar{\lor}p)\bar{\lor}q)\bar{\lor}((p\bar{\lor}p)\bar{\lor}q)$.
    
    Ngoài ra
    
    -   $p=\lnot\lnot p$,
    -   $p\nleftrightarrow q=p\oplus q=(p\lor q)\land\lnot (p\land q)$,
    -   $p\leftrightarrow q=p\odot q=\lnot(p\oplus q)$,
    -   $p\nrightarrow q=\lnot(p\to q)$,
    -   $p\gets q=q\to p$,
    -   $p\nleftarrow q=\lnot(p\gets q)$.

Liệu chúng ta có thể dùng một số toán tử logic được chỉ định để mô tả tất cả các toán tử logic không? Điều này dẫn đến định nghĩa về tập toán tử đầy đủ.

???+ abstract "Định nghĩa"
    Đối với một tập hợp các toán tử logic cho trước, nếu có thể chỉ dùng các hàm trong tập hợp này để mô tả tất cả các toán tử logic, thì tập hợp đó được gọi là **tập toán tử đầy đủ** (functionally complete operator set). Đặc biệt, nếu chỉ dùng một toán tử logic mà có thể mô tả tất cả các toán tử logic, thì toán tử đó được gọi là **toán tử tự đủ** (sole sufficient operator) hoặc **hàm Sheffer** (Sheffer function).
    
    Nếu khi xóa đi bất kỳ phần tử nào trong một tập toán tử đầy đủ, nó không còn có thể mô tả tất cả các toán tử logic nữa, thì tập hợp đó được gọi là **tập toán tử đầy đủ cực tiểu** (minimal functionally complete operator set).

Có thể chứng minh trong số các toán tử logic chỉ có $\bar{\land}$ và $\bar{\lor}$ là toán tử tự đủ.

Dưới đây là các tập toán tử đầy đủ cực tiểu phổ biến[^vaughan1942complete]:

-   $\{\bar{\land}\}$, $\{\bar{\lor}\}$,
-   $\{\land,\lnot\}$, $\{\lor,\lnot\}$, $\{\gets,\lnot\}$, $\{\to,\lnot\}$, $\{\nleftarrow,\lnot\}$, $\{\nrightarrow,\lnot\}$,
-   $\{\gets,\bot\}$, $\{\to,\bot\}$, $\{\nleftarrow,\top\}$, $\{\nrightarrow,\top\}$,
-   $\{\gets,\nleftarrow\}$, $\{\to,\nleftarrow\}$, $\{\gets,\nrightarrow\}$, $\{\to,\nrightarrow\}$,
-   $\{\gets,\nleftrightarrow\}$, $\{\to,\nleftrightarrow\}$, $\{\nleftarrow,\leftrightarrow\}$, $\{\nrightarrow,\leftrightarrow\}$,
-   $\{\lor,\leftrightarrow,\bot\}$, $\{\lor,\leftrightarrow,\nleftrightarrow\}$, $\{\lor,\nleftrightarrow,\top\}$,
-   $\{\land,\leftrightarrow,\bot\}$, $\{\land,\leftrightarrow,\nleftrightarrow\}$, $\{\land,\nleftrightarrow,\top\}$.

### Tính chất

Trước hết là các tính chất liên quan đến cấu trúc đại số:

-   Phép AND và phép OR đều tạo thành một [vị nhóm giao hoán](./algebra/basic.md#nhóm) trên $\mathbf{B}$. Tức là cả phép AND và phép OR đều có tính chất giao hoán, kết hợp và có phần tử đơn vị ($x\land 1=x\lor 0=x$).
-   Phép XOR và phép XNOR đều tạo thành một [nhóm](./algebra/basic.md#nhóm) trên $\mathbf{B}$. Tức là cả phép XOR và phép XNOR đều có tính chất giao hoán, kết hợp, có phần tử đơn vị ($x\oplus 0=x\odot 1=x$) và phần tử nghịch đảo ($x\oplus x=0$, $x\odot x=1$).
-   Phép NAND và phép NOR đều không có tính chất kết hợp, nên không tạo thành nửa nhóm.

Đối với $\land$ và $\lor$, ta có:

-   Tính chất phân phối:
    -   $a\land(b\diamond c)=(a\land b)\diamond (a\land c)$, trong đó $\diamond$ có thể là $\land$, $\lor$, $\oplus$,
    -   $a\lor(b\diamond c)=(a\lor b)\diamond (a\lor c)$, trong đó $\diamond$ có thể là $\land$, $\lor$, $\odot$.
-   Luật **lũy đẳng** (idempotence): $x\land x=x$, $x\lor x=x$.
-   Tính đơn điệu: $a\to b\implies(a\land c)\to(b\land c)$, $a\to b\implies(a\lor c)\to(b\lor c)$.
-   Luật **hấp thụ** (absorption): $x\land(x\lor y)=x\lor(x\land y)=x$.
-   Mối quan hệ với "$\to$":
    -   $a \lor b \iff (\lnot a \to b) \land (\lnot b \to a)$,
    -   $a \land b \iff \lnot((a \to \lnot b) \lor (b \to \lnot a))$.

???+ abstract "Tính đơn điệu của hàm Boolean"
    Đối với một hàm Boolean $f(x_1,\dots,x_n)$ và hai phần tử $(a_1,\dots,a_n),(b_1,\dots,b_n)$ trong $\mathbf{B}^n$, nếu khi $a_i\leq b_i,~~\forall i=1,\dots,n$ luôn có $f(a_1,\dots,a_n)\leq f(b_1,\dots,b_n)$, thì hàm Boolean này được gọi là đơn điệu.

Chúng ta còn có các tính chất sau:

-   **Luật bài trung** (law of excluded middle): $p\lor\lnot p$ hằng đúng.
-   $\lnot p\iff p\to\bot$.
-   Phủ định kép / luật **đối hợp** (involution) của $\lnot$: $\lnot\lnot x=x$.
-   Luật đối hợp của $\oplus$, $\odot$: $x\oplus y\oplus y=x$, $x\odot y\odot y=x$.
-   Luật De Morgan: $\lnot(p\land q)=\lnot p\lor \lnot q$, $\lnot(p\lor q)=\lnot p\land \lnot q$.

## Chuẩn hóa biểu thức logic

Dựa trên các tính chất trên, ta có thể thực hiện các biến đổi tương đương lên biểu thức logic để đưa nó về một dạng chuẩn xác định; điều này có thể dùng trong chứng minh định lý tự động. Các dạng chuẩn hóa phổ biến gồm có **dạng chuẩn hội** (conjunctive normal form, CNF), **dạng chuẩn tuyển** (disjunctive normal form, DNF) và **dạng chuẩn đại số** (algebraic normal form, ANF).

???+ abstract "Dạng chuẩn hội và dạng chuẩn tuyển"
    Ta định nghĩa đệ quy như sau:
    
    1.  **Literal** (chữ): Đối với biến $x$, $x$ và $\lnot x$ là các literal.
    2.  Mệnh đề con (clause):
        -   Literal là mệnh đề con,
        -   Nếu $A$ là literal và $B$ là mệnh đề con, thì $A\lor B$ là mệnh đề con.
    3.  Dạng chuẩn hội:
        -   Nếu $A$ là mệnh đề con, thì $(A)$ là dạng chuẩn hội,
        -   Nếu $A$ là mệnh đề con và $B$ là dạng chuẩn hội, thì $(A)\land B$ là dạng chuẩn hội.
    
    Tương tự, hoán đổi $\land$ và $\lor$ trong định nghĩa trên sẽ thu được định nghĩa của dạng chuẩn tuyển.

Ví dụ, các biểu thức logic sau đây đều là dạng chuẩn tuyển:

-   $(A\land\lnot B)\lor(C\land D\land\lnot E)$,
-   $(A\land B)\lor (C)$,
-   $(A\land B)$,
-   $(A)$.

Các biểu thức logic sau đây đều là dạng chuẩn hội:

-   $(\lnot A\lor\lnot B\lor C)\land(D\lor\lnot E)$,
-   $(A\lor B)\land (C)$,
-   $(A\lor B)$,
-   $(A)$.

Các biểu thức logic sau đây không phải dạng chuẩn hội cũng không phải dạng chuẩn tuyển:

-   $\lnot(A\land B)$,
-   $A\land (B\lor (C\land D))$.

Theo các bước sau, có thể biến đổi bất kỳ biểu thức logic nào chỉ chứa các phép toán $\lnot$, $\land$, $\lor$ thành DNF:

$$
\begin{array}{rcccl}
    \lnot\lnot x &&\mapsto&& x,\\
    \lnot(x\lor y) &&\mapsto&& \lnot x\land \lnot y,\\
    \lnot(x\land y) &&\mapsto&& \lnot x\lor \lnot y,\\
    x\land(y\lor z) &&\mapsto&& (x\land y)\lor (x\land z),\\
    (x\lor y)\land z &&\mapsto&& (x\land z)\lor (y\land z).
\end{array}
$$

Để thu được CNF của biểu thức $X$, chỉ cần tìm DNF của $\lnot X$ rồi lấy phủ định và áp dụng luật De Morgan là được.

???+ abstract "Dạng chuẩn đại số"
    Trước hết, ta định nghĩa đệ quy biểu thức con (term) như sau:
    
    -   Biến $x$ là biểu thức con,
    -   Nếu $A$ là biểu thức con và $x$ là biến, thì $x\land A$ là biểu thức con.
    
    Khi đó, biểu thức logic thỏa mãn một trong ba dạng sau đây là dạng chuẩn đại số:
    
    1.  $1$, $0$,
    2.  Phép XOR của một số biểu thức con không tương đương nhau, ví dụ $a\oplus b\oplus(a\land b)\oplus(a\land b\land c)$,
    3.  Phép XOR của một số biểu thức con không tương đương nhau với duy nhất một hằng số $1$, ví dụ $1\oplus a\oplus b\oplus(a\land b)\oplus(a\land b\land c)$.

Nhận thấy rằng dạng chuẩn đại số tương ứng 1-1 với đa thức trên $\mathbf{Z}_2$, nên dạng chuẩn đại số còn được gọi là **đa thức Zhegalkin** (Zhegalkin polynomial).

Theo các bước sau, có thể biến đổi bất kỳ biểu thức logic nào chỉ chứa các phép toán $\lnot$, $\land$, $\lor$, $\oplus$ thành ANF:

1.  $\oplus$: Khai triển trực tiếp, ví dụ $(1\oplus x)\oplus(1\oplus x\oplus y)=1\oplus x\oplus 1\oplus x\oplus y=y$,
2.  $\land$: Khai triển bằng tính chất phân phối, ví dụ $x\land(1\oplus x\oplus y)=(x\land 1)\oplus (x\land x)\oplus (x\land y)=x\oplus x\oplus (x\land y)=x\land y$,
3.  $\lnot$: Thay thế $\lnot x$ bằng $1\oplus x$, ví dụ $\lnot(1\oplus x\oplus y)=1\oplus 1\oplus x\oplus y=x\oplus y$,
4.  $\lor$: Thay thế $x\lor y$ bằng $1\oplus((1\oplus x)\land(1\oplus y))$ hoặc $x\oplus y\oplus (x\land y)$, ví dụ $(1\oplus x)\lor(1\oplus x\oplus y)=1\oplus((1\oplus 1\oplus x)\land(1\oplus 1\oplus x\oplus y))=1\oplus x\oplus(x\land y)$.

## Tài liệu tham khảo và chú thích

1.  [Boolean algebra - Wikipedia](https://en.wikipedia.org/wiki/Boolean_algebra)
2.  [Boolean function - Wikipedia](https://en.wikipedia.org/wiki/Boolean_function)
3.  [Logical connective - Wikipedia](https://en.wikipedia.org/wiki/Logical_connective)
4.  [Disjunctive normal form - Wikipedia](https://en.wikipedia.org/wiki/Disjunctive_normal_form)
5.  [Zhegalkin polynomial - Wikipedia](https://en.wikipedia.org/wiki/Zhegalkin_polynomial)

[^note1]: Khi dùng để suy diễn mệnh đề nên sử dụng mũi tên kép dài, chẳng hạn $A\implies B$, $A\impliedby B$, $A\iff B$, v.v.

[^note2]: Tương đương với XNOR.

[^note3]: Tương đương với XOR.

[^vaughan1942complete]: Vaughan, H. E. (1942). Complete sets of logical functions.*Transactions of the American Mathematical Society 51*: 117–32.
