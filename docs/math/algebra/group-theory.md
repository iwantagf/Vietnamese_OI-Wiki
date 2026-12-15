author: jifbt, billchenchina, Enter-tainer, Great-designer, iamtwz, ImpleLee, isdanni, Menci, ouuan, Tiphereth-A, warzone-oier, Xeonacid, c-forrest, cervoliu

Kiến thức tiên quyết: [Các khái niệm cơ bản về đại số trừu tượng](./basic.md), [Phép thế và hoán vị](../permutation.md)

## Giới thiệu

**Lý thuyết nhóm** (group theory) chủ yếu nghiên cứu nhóm — một [cấu trúc đại số](https://en.wikipedia.org/wiki/Algebraic_structure).

Để nghiên cứu cấu trúc của nhóm, cần nắm vững một số công cụ cơ bản, bao gồm nhóm con, đồng cấu nhóm và tác động nhóm. Trong lập trình thi đấu, các nhóm thường gặp chủ yếu là nhóm liên quan đến lý thuyết số (chẳng hạn nhóm nhân các số nguyên modulo $n$: $(\mathbf Z/n\mathbf Z)^\times$) và nhóm phép thế; bài viết này sẽ tập trung giới thiệu các khái niệm liên quan. Các phần của lý thuyết nhóm không được đề cập ở đây, chẳng hạn lý thuyết cấu trúc nhóm hữu hạn và lý thuyết biểu diễn tuyến tính của nhóm, bạn đọc quan tâm nên tham khảo các sách chuyên khảo.

???+ info "Ký hiệu"
    Khi không gây hiểu nhầm, bài viết này có thể viết $g\cdot h$ thành $gh$, và cũng có thể viết nhóm $(G,\cdot)$ thành nhóm $G$.

Để hiểu đại số trừu tượng, không thể thiếu các ví dụ cụ thể. Làm ví dụ minh họa cho các khái niệm bên dưới, ta xét nhóm đối xứng không gian $D_6$ của một tam giác đều.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều"
    Như hình vẽ, đối với một tam giác đều cho trước, có tổng cộng sáu phép biến đổi khác nhau làm cho nó trùng khít với chính nó.
    
    ![Nhóm đối xứng không gian D\_6 của tam giác đều](../images/triangle_d6.svg)
    
    Ở đây, dùng $r$ để chỉ phép quay thuận chiều kim đồng hồ, dùng $s$ để chỉ phép lật qua đường nối đỉnh $1$ với tâm tam giác; các phép biến đổi hợp thành từ phải sang trái, tức là $sr$ biểu thị thực hiện phép quay ($r$) trước rồi mới thực hiện phép lật ($s$). Hai phép biến đổi là khác nhau khi và chỉ khi có ít nhất một đỉnh của tam giác nằm ở vị trí khác nhau sau hai phép biến đổi đó.
    
    | Ký hiệu |                 Phép biến đổi                | Cấp | Biểu diễn phép thế |
    | :-----: | :------------------------------------------: | :-: | :----------------: |
    |   $e$   | Phép biến đổi đồng nhất, tức không làm gì cả |  1  |        $(1)$       |
    |   $r$   |   Quay thuận chiều kim đồng hồ $120^\circ$   |  3  |       $(123)$      |
    |  $r^2$  |   Quay thuận chiều kim đồng hồ $240^\circ$   |  3  |       $(132)$      |
    |   $s$   |      Lật qua đường nối đỉnh $1$ với tâm      |  2  |       $(23)$       |
    |   $sr$  |      Quay $120^\circ$ trước, sau đó lật      |  2  |       $(13)$       |
    |  $sr^2$ |      Quay $240^\circ$ trước, sau đó lật      |  2  |       $(12)$       |
    
    Dễ dàng kiểm tra rằng các phép biến đổi này thực sự tạo thành một nhóm. Chẳng hạn, phần tử đơn vị của nhóm này là $e$, còn phần tử nghịch đảo của $sr$ là chính nó. Hơn nữa, nhóm $D_6$ không phải là nhóm giao hoán, ví dụ có thể kiểm tra trực tiếp $rs=sr^{-1}$.
    
    Phép biến đổi được ghi trong bảng không phải là phép biến đổi đối xứng duy nhất tương ứng với ký hiệu đó. Ví dụ, "lật qua đường nối đỉnh $2$ với tâm" cũng là một phép biến đổi đối xứng của tam giác; nó không có trong bảng, nhưng kết quả của nó giống với phép biến đổi "quay $120^\circ$ trước, sau đó lật". Các khái niệm "cấp" và "biểu diễn phép thế" trong bảng sẽ được giải thích ở phần sau.

## Nhóm con

Để hiểu cấu trúc của một nhóm cho trước, trước hết có thể phân tích cấu trúc con của nó. Cấu trúc con của một nhóm chính là những tập con của nhóm đó mà vẫn lập thành một nhóm dưới cùng phép toán. Từ đó, ta có định nghĩa sau.

???+ abstract "Nhóm con"
    Đối với nhóm $(G,\cdot)$ và một tập con $H\subseteq G$ của nó, nếu $(H,\cdot)$ cũng là một nhóm, thì tập con $H$ được gọi là một **nhóm con** (subgroup) của $G$, ký hiệu là $H\le G$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Trong $D_6$, dễ kiểm tra các nhóm con của nó gồm $\{e\}$, $\{e,s\}$, $\{e,sr\}$, $\{e,sr^2\}$, $\{e,r,r^2\}$ và chính $D_6$, tổng cộng sáu nhóm con. Ngoại trừ nhóm $D_6$, cấu trúc của các nhóm con này đều đơn giản hơn nhiều, đồng thời hàm chứa một phần thông tin về nhóm ban đầu.

Để kiểm tra xem một tập con $H\subseteq G$ cho trước có phải là nhóm con hay không, không cần kiểm tra từng điều kiện trong định nghĩa nhóm: tính kết hợp tự nhiên thỏa mãn; để tập con trở thành nhóm con, chỉ cần đảm bảo nó đóng đối với phép toán hai ngôi, có phần tử đơn vị và đóng đối với phép lấy nghịch đảo. Thực tế, các điều kiện này có thể gộp lại với nhau.

???+ note "Định lý (Tiêu chuẩn nhận biết nhóm con)"
    Tập con khác rỗng $H$ của nhóm $G$ là một nhóm con khi và chỉ khi với mọi phần tử $g,h \in H$ đều có $g^{-1}h\in H$.

### Nhóm con sinh bởi một tập con

Tổng quát, cho một tập con $S$ trong nhóm $G$, xuất phát từ các phần tử trong $S$, lặp lại phép nhân và phép lấy nghịch đảo hữu hạn lần, tập hợp tất cả các kết quả thu được tạo thành một nhóm con của $G$. Nhóm con này được gọi là nhóm con sinh bởi tập con $S$.

???+ abstract "Nhóm con sinh bởi một tập con"
    Đối với nhóm $G$ và tập con khác rỗng $S\subseteq G$ của nó, nếu $H$ là nhóm con nhỏ nhất (theo quan hệ bao hàm) của $G$ chứa $S$, thì nhóm con $H$ được gọi là **nhóm con sinh bởi tập con $S$** (subgroup generated by a subset), và ký hiệu là $\langle S\rangle$. Đặc biệt, nếu $S=\{x\}$ là tập một phần tử, thì $\langle S\rangle$ còn được ký hiệu là $\langle x\rangle$, gọi là nhóm con cyclic của các lũy thừa của phần tử $x$ (cyclic subgroup of the powers of an element).

Có thể chứng minh rằng, với bất kỳ tập con $S$ như vậy, luôn tìm được nhóm con như thế: $\langle S\rangle$ có thể được xây dựng là giao của tất cả các nhóm con của $G$ chứa $S$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Trong nhóm $D_6$, chọn phép quay $r$, áp dụng lặp lại nó và phép nghịch đảo của nó, ta thu được nhóm con $\{e,r,r^2\}$. Nó có thể ký hiệu là $\langle r\rangle$. Mọi nhóm con không tầm thường trong nhóm $D_6$ đều có thể được sinh ra bằng cách chọn một phép biến đổi nào đó.

Có những tập con sinh ra nhóm con là chính nhóm ban đầu. Những tập con như vậy đặc biệt quan trọng, được gọi là tập sinh của nhóm.

???+ abstract "Tập sinh của nhóm"
    Nếu tập con $S\subseteq G$ của nhóm $(G,\cdot)$ thỏa mãn $\langle S\rangle=G$, thì $S$ được gọi là **tập sinh** (generating set of a group) của $G$. Các phần tử trong tập sinh $S$ được gọi là **phần tử sinh** (generator).

Chính bản thân nhóm là tập sinh tầm thường của nó. Trường hợp thú vị hơn là khi tập sinh có kích thước nhỏ hơn nhiều so với chính nhóm đó.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Có thể kiểm tra rằng $D_6=\langle s,r\rangle$, điều này có nghĩa là mọi phép biến đổi đối xứng của tam giác đều đều có thể thu được bằng cách hợp thành các phép quay và phép lật.

### Nhóm cyclic

Cấu trúc của nhóm chỉ được sinh bởi một phần tử rất đơn giản. Nhóm như vậy được gọi là nhóm cyclic.

???+ abstract "Nhóm cyclic"
    Đối với nhóm $G$, nếu tồn tại $x\in G$ sao cho $G=\langle x\rangle$, thì $G$ được gọi là một **nhóm cyclic** (cyclic group).

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Mọi nhóm con không tầm thường của $D_6$ cũng như $\{e\}$ đều là nhóm cyclic.

Có thể chứng minh rằng cấu trúc của nhóm cyclic được xác định duy nhất bởi kích thước của nó. Nếu nhóm cyclic là vô hạn, thì nó tất yếu có cùng cấu trúc nhóm với nhóm cộng các số nguyên $(\mathbf Z,+)$, ký hiệu là $C_\infty$ hoặc $\mathbf Z$; ngược lại, gọi số phần tử của nhóm là $n\in\mathbf N_+$, thì nó tất yếu có cùng cấu trúc nhóm với nhóm cộng các lớp đồng dư modulo $n$ của số nguyên $(\mathbf Z/n\mathbf Z,+)$, ký hiệu là $C_n$ hoặc $\mathbf Z_n$. Phát biểu chặt chẽ của kết luận này cần dùng đến khái niệm [Đẳng cấu nhóm](#đẳng-cấu-nhóm) ở bên dưới, khái niệm này mô tả chính xác sự kiện hai nhóm có cùng cấu trúc.

???+ note "Định lý phân loại nhóm cyclic"
    Nhóm cyclic hữu hạn $G$ có kích thước $n$ đẳng cấu với $C_n$; nhóm cyclic vô hạn $G$ đẳng cấu với $C_\infty$.

??? note "Chứng minh"
    Cho nhóm cyclic $G=\langle x\rangle$, nó luôn có thể viết dưới dạng $G=\{x^n:n\in\mathbf Z\}$. Nếu nhóm $G$ hữu hạn, thì tất yếu tồn tại các số tự nhiên $n<m$ thỏa mãn $x^n=x^m$; theo luật giản ước, ta thu được $x^{m-n}=e$. Khi đó, giả sử chọn số nguyên dương nhỏ nhất $n\in\mathbf N_+$ sao cho $x^n=e$, thì dãy $\{x^k\}$ sẽ là một chu trình độ dài $n$, và các phần tử trong một chu kỳ đôi một khác nhau (nếu không sẽ vi phạm tính nhỏ nhất của $n$). Lúc này, ánh xạ $x^k\mapsto\bar k$ cung cấp một ánh xạ đẳng cấu $G\rightarrow\mathbf Z/n\mathbf Z$, tức là $G\cong C_n$. Ngược lại, nếu nhóm $G$ vô hạn, thì các phần tử trong nhóm $G$ đôi một khác nhau, ánh xạ $x^k\mapsto k$ cung cấp một ánh xạ đẳng cấu $G\rightarrow\mathbf Z$, tức là $G\cong C_\infty$.

Mọi nhóm cyclic đều là nhóm Abel. Ví dụ $D_6$ trong bài viết này cho thấy, ngay cả khi mọi nhóm con không tầm thường của một nhóm đều là nhóm cyclic, bản thân nhóm đó vẫn có thể không phải là nhóm Abel.

### Cấp

Cấp của một nhóm chính là số lượng phần tử của nhóm đó. Cấp của một phần tử cho trước trong nhóm chính là cấp của nhóm con cyclic sinh bởi phần tử đó. Từ đó, ta có các định nghĩa sau:

???+ abstract "Cấp của nhóm"
    **Cấp** (order) của nhóm $G$ là số phần tử của nó, ký hiệu là $|G|$. Cấp của nhóm vô hạn cũng là vô hạn.

???+ abstract "Cấp của phần tử"
    **Cấp** (order) của phần tử $x\in G$ trong nhóm $G$ là số nguyên dương $n$ nhỏ nhất sao cho $x^n=e$ thỏa mãn, ký hiệu là $|x|$; nếu $n$ như vậy không tồn tại, thì nói cấp của phần tử $x$ là vô hạn, ký hiệu là $|x|=\infty$.

Cấp của phần tử luôn không lớn hơn cấp của nhóm; thực tế, phần sau sẽ chứng minh rằng cấp của phần tử luôn là ước của cấp của nhóm. Tuy nhiên, cấp của nhóm không phải lúc nào cũng là giá trị lớn nhất trong các cấp của phần tử, ví dụ $D_6$ là nhóm cấp $6$, nhưng cấp lớn nhất của phần tử chỉ là $3$. Cấp của nhóm cũng không phải lúc nào cũng là bội chung nhỏ nhất của cấp tất cả các phần tử, ví dụ nhóm tứ nguyên Klein[^klein] $V_4$ có cấp là $4$, nhưng bên trong chỉ có phần tử cấp $1$ và phần tử cấp $2$.

???+ note "Định lý"
    Trong nhóm cyclic hữu hạn $C_n=\langle x\rangle$, cấp của phần tử $x^k$ là
    
    $$
    \frac{n}{\gcd(k,n)}.
    $$
    
    Đặc biệt, số lượng phần tử sinh của $C_n$ là $\varphi(n)$, ở đây $\varphi(\cdot)$ là [hàm phi Euler](../number-theory/euler-totient.md).

Là một ứng dụng của thảo luận trên, để ý rằng cấp của nhóm nhân các số nguyên modulo $n$ là $\varphi(n)$, cấp của bất kỳ phần tử $a$ nào trong nhóm đều là ước của nó, do đó tất yếu có $a^{\varphi(n)}=1$. Đây chính là [Định lý Euler](../number-theory/fermat.md#định-lý-euler), bởi vì các phần tử trong nhóm này chính là tất cả các số nguyên tố cùng nhau với $n$.

### Lớp ghép

Các phần tử bên ngoài nhóm con trong một nhóm cũng không hề có cấu trúc hỗn loạn.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Quan sát nhóm con $\langle r\rangle$ trong $D_6$, cấu trúc của các phần tử còn lại $\{s,sr,sr^2\}$ rất giống với $\langle r\rangle$: mỗi phép biến đổi trong đó đều có thể thu được bằng cách hợp thành $s$ với một phép biến đổi trong $\langle r\rangle$. Tương tự, xét nhóm con $\langle s\rangle$, thì các phần tử còn lại trong nhóm có thể chia thành hai loại, $\{r,sr\}$ và $\{r^2,sr^2\}$, chúng có thể thu được bằng cách hợp thành các phần tử trong $\langle s\rangle$ với $r$ và $r^2$ tương ứng. Hiện tượng như vậy mang tính phổ quát.

Cho một nhóm con, ta có thể định nghĩa các lớp ghép của nó.

???+ abstract "Lớp ghép"
    Cho $G$ là một nhóm, $H\le G$ là nhóm con của nó, khi đó **lớp ghép trái** (left coset) và **lớp ghép phải** (right coset) của nhóm con $H$ chứa $g$ được định nghĩa lần lượt là các tập hợp
    
    $$
    \begin{aligned}
    gH &= \{gh:h\in H\},\\
    Hg &= \{hg:h\in H\}.
    \end{aligned}
    $$
    
    Các phần tử trong lớp ghép được gọi là phần tử đại diện (representative element) của lớp ghép.

Bản thân nhóm con cũng là một lớp ghép của nó. Cho trước một nhóm con, toàn bộ các lớp ghép tạo thành một phân hoạch của nhóm, tức là nhóm là hợp rời nhau của toàn bộ các lớp ghép. Một phân hoạch luôn có thể được xem là các lớp tương đương của một quan hệ tương đương nào đó. Đối với phân hoạch theo lớp ghép trái, quan hệ tương đương này chính là $g_1\sim g_2$ khi và chỉ khi $g_1^{-1}g_2\in H$; đối với phân hoạch theo lớp ghép phải, quan hệ tương đương này chính là $g_1\sim g_2$ khi và chỉ khi $g_1g_2^{-1}\in H$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Theo ngôn ngữ lớp ghép, trong ví dụ trên, $D_6$ có thể được phân hoạch lần lượt thành $\langle r\rangle\cup s\langle r\rangle$ và $\langle s\rangle\cup \langle s\rangle r \cup \langle s\rangle r^2$. Ở đây, cách thứ nhất phân hoạch nhóm thành các lớp ghép trái, cách thứ hai phân hoạch nhóm thành các lớp ghép phải. Cần lưu ý rằng việc chọn phần tử đại diện không có gì đặc biệt, ví dụ có thể kiểm tra $s\langle r\rangle=sr\langle r\rangle$. Bất kỳ phần tử nào trong lớp ghép đều là phần tử đại diện của lớp ghép đó.

Các lớp ghép khác nhau của cùng một nhóm con đều có kích thước bằng nhau, đều bằng kích thước của nhóm con tương ứng. Vì toàn bộ các lớp ghép của một nhóm con cho trước tạo thành một phân hoạch của nhóm, nên cấp của nhóm hữu hạn tất yếu là bội nguyên của cấp nhóm con. Kết quả này gọi là Định lý Lagrange.

???+ note "Định lý Lagrange"
    Đối với nhóm hữu hạn $G$ và nhóm con $H\le G$ của nó, ta có $|G|=[G:H]|H|$, ở đây $[G:H]$ biểu thị số lớp ghép trái (phải) của nhóm con $H$ trong $G$, được gọi là **chỉ số** (index) của nhóm con $H$ trong nhóm $G$.

??? note "Chứng minh"
    Xét ánh xạ nhân trái với $g$ là $h\mapsto gh$, thì nó và ánh xạ $h\mapsto g^{-1}h$ là hai ánh xạ ngược của nhau, do đó chúng đều là song ánh. Điều này cho thấy $|H|=|gH|$ luôn đúng.

Để ý rằng cấp của một phần tử chính là cấp của nhóm con cyclic sinh bởi phần tử đó, nên cấp của phần tử cũng tất yếu là ước của cấp nhóm.

### Nhóm con chuẩn tắc

Trong trường hợp tổng quát, lớp ghép trái và lớp ghép phải của một nhóm con cho trước không giống nhau.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Trong nhóm $D_6$, $\langle s\rangle r=\{r,sr\}$, nhưng $r\langle s\rangle=\{r,sr^2\}$. Tuy nhiên nếu xét nhóm con $\langle r\rangle$, thì lớp ghép trái và lớp ghép phải luôn giống nhau, bởi vì lúc này nhóm chỉ có hai lớp ghép, mà bản thân nhóm con là một lớp ghép nên lớp còn lại tất yếu phải trùng nhau.

Việc lớp ghép trái và lớp ghép phải có giống nhau hay không phản ánh tính chất của nhóm con tương ứng.

???+ abstract "Nhóm con chuẩn tắc"
    Cho $N\le G$ là một nhóm con của nhóm $G$, nếu với mọi $h\in N$ và $g\in G$ đều có $ghg^{-1}\in N$, nói cách khác, với mọi $g\in G$ đều có $gNg^{-1}\subseteq N$, thì $N$ được gọi là một **nhóm con chuẩn tắc** (normal subgroup) của $G$, ký hiệu là $N\trianglelefteq G$.

Điều kiện trong định nghĩa này tương đương chính xác với việc $gN=Ng$ luôn đúng. Nhóm $G$ luôn có các nhóm con chuẩn tắc tầm thường, đó là $\langle e\rangle$ và chính $G$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Trong nhóm $D_6$, $\langle s\rangle$ không phải là nhóm con chuẩn tắc, còn $\langle r\rangle$ là nhóm con chuẩn tắc.

### Nhóm thương

Nhóm con chuẩn tắc là một lớp nhóm con rất quan trọng, một trong những lý do là dựa vào nhóm con chuẩn tắc có thể định nghĩa được nhóm thương.

Đối với nhóm $G$ và nhóm con chuẩn tắc $N\trianglelefteq G$ của nó, xét tập hợp tất cả các lớp ghép

$$
G/N = \{gN:g\in G\}.
$$

Lúc này, lớp ghép trái và lớp ghép phải giống nhau, không cần phân biệt. Có thể xuất phát từ phép toán của nhóm $G$ để định nghĩa phép toán hai ngôi $\circ$ trên $G/N$, thỏa mãn

$$
g_1N\circ g_2N=(g_1g_2)N.
$$

Có thể chứng minh rằng kết quả của phép toán không phụ thuộc vào việc chọn phần tử đại diện[^quotient]. Lúc này, $(G/N,\circ)$ thực sự có cấu trúc nhóm, được gọi là **nhóm thương** (quotient group) của $G$ modulo $N$. Nhóm thương $G/N$ không phải là nhóm con của nhóm $G$, mỗi phần tử của nó là một tập con của nhóm $G$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Trong nhóm $D_6$, ý nghĩa của nhóm thương $G/\langle r\rangle$ rất rõ ràng. Nó tương đương với việc trong tất cả các phép biến đổi đối xứng này, ta bỏ qua góc quay của tam giác trong phép biến đổi mà chỉ quan tâm xem nó có lật tam giác hay không. Hợp thành của hai phép biến đổi có lật tam giác tương đương với việc không lật tam giác ban đầu; tuy nhiên, nếu trong hai phép biến đổi có một phép lật tam giác và một phép không lật, thì hợp thành tất yếu cũng lật tam giác. Việc có lật hay không cũng có cấu trúc nhóm. Việc bỏ qua chi tiết về phép quay trong nhóm $D_6$ và chỉ xét đến việc có lật hay không, về mặt đại số chính là đem nhóm phức tạp $D_6$ chia (modulo) cho $\langle r\rangle$ để thu được nhóm thương $D_6/\langle r\rangle$. Những lập luận này không có hiệu lực đối với nhóm con $\langle s\rangle$, bởi vì nếu bỏ qua việc có lật hay không, thì không có cách nào xác định rõ ràng số độ quay; đây cũng là lý do tại sao $G/\langle s\rangle$ không có cấu trúc nhóm thương.

Nhóm thương của một nhóm có thể đơn giản hóa các nhóm phức tạp, cho phép quan sát một phần cấu trúc của nhóm để hiểu cấu trúc của nhóm ban đầu. Đây cũng là lý do nhóm thương còn được gọi là **nhóm nhân tử** (factor group). Nhóm không chứa bất kỳ nhóm con chuẩn tắc nào khác ngoài các nhóm con chuẩn tắc tầm thường được gọi là **nhóm đơn** (simple group); những nhóm này không thể đơn giản hóa thành các nhóm nhỏ hơn nữa. Giống như số nguyên tố, chúng là những viên gạch cơ bản cấu tạo nên các cấu trúc nhóm phức tạp hơn.

## Đồng cấu nhóm

Phương pháp thứ hai để hiểu cấu trúc của một nhóm cho trước là so sánh cấu trúc của hai nhóm với nhau.

Đối với hai nhóm, để so sánh cấu trúc của chúng, ta cần xây dựng ánh xạ giữa hai nhóm đó. Tuy nhiên, ánh xạ như vậy không thể tùy ý, mà phải bảo toàn cấu trúc nhóm, tức là bảo toàn phép toán của nhóm nhất quán trước và sau khi ánh xạ. Ánh xạ như vậy được gọi là đồng cấu nhóm.

???+ abstract "Đồng cấu nhóm"
    Cho ánh xạ $\varphi:G\rightarrow H$ là ánh xạ từ nhóm $(G,\cdot)$ vào nhóm $(H,\odot)$, nếu $\varphi$ bảo toàn phép toán nhóm, tức là với mọi $g_1,g_2\in G$ đều có $\varphi(g_1\cdot g_2)=\varphi(g_1)\odot\varphi(g_2)$, thì ánh xạ $\varphi$ được gọi là một **đồng cấu** (homomorphism) từ nhóm $G$ vào nhóm $H$.

Đồng cấu nhóm tất yếu ánh xạ phần tử đơn vị thành phần tử đơn vị, và cũng tất yếu ánh xạ phần tử nghịch đảo thành phần tử nghịch đảo.

???+ info "Ký hiệu"
    Trong phần dưới đây, nếu không gây hiểu nhầm, sẽ không phân biệt ký hiệu phép toán trong nhóm $G$ và $H$, và để trình bày ngắn gọn, các ký hiệu này sẽ được lược bỏ.

### Đẳng cấu nhóm

Đối với đồng cấu $\varphi:G\rightarrow H$ từ nhóm $G$ vào nhóm $H$, một câu hỏi tự nhiên là đồng cấu này phản ánh mức độ giống nhau về cấu trúc giữa nhóm $G$ và nhóm $H$ đến đâu. Để làm rõ điều này, ta xét ảnh $\varphi(G)$ của nhóm $G$ qua đồng cấu $\varphi$, nó ánh xạ cấu trúc của nhóm $G$ vào trong nhóm $H$. Một mặt, $\varphi(G)$ là một nhóm con của nhóm $H$; nhưng nếu đồng cấu $\varphi$ không phải là toàn ánh, $\varphi(G)$ không giống với nhóm $H$. Mặt khác, đồng cấu $\varphi$ cũng chưa chắc là đơn ánh; nếu $\varphi$ không phải là đơn ánh, thì $\varphi(G)$ chỉ phản ánh một phần cấu trúc của nhóm $G$. Chỉ khi đồng cấu $\varphi$ là song ánh, cấu trúc của nhóm $G$ và nhóm $H$ mới hoàn toàn giống nhau. Đồng cấu nhóm đặc biệt này được gọi là đẳng cấu nhóm.

???+ abstract "Đẳng cấu nhóm"
    Cho $\varphi:G\rightarrow H$ là đồng cấu từ nhóm $G$ vào nhóm $H$, nếu $\varphi$ là song ánh, thì $\varphi$ được gọi là một **đẳng cấu** (isomorphism) giữa nhóm $G$ và nhóm $H$, ký hiệu là $G\cong H$.

Hai nhóm đẳng cấu có cấu trúc hoàn toàn giống nhau. Nếu chỉ quan tâm đến cấu trúc nhóm, hai nhóm đẳng cấu không cần phải phân biệt. Định lý phân loại nhóm cyclic ở trên chính là được phát biểu theo nghĩa đẳng cấu.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Quay lại ví dụ ở trên, mỗi phép biến đổi đối xứng của tam giác đều tương ứng duy nhất với một phép thế trên tập hợp các đỉnh. Toàn bộ các phép thế trên tập hợp các đỉnh cũng tạo thành một nhóm, tức là $S_3$. Dễ dàng kiểm tra rằng ánh xạ $\varphi:D_6\rightarrow S_3$ thu được như vậy là đồng cấu nhóm; hơn nữa, nó cũng là đẳng cấu nhóm. Vì vậy, $D_6\cong S_3$. Thực tế, nhóm cấp sáu chỉ có thể đẳng cấu với $C_6$ hoặc đẳng cấu với $S_3$ (xem chứng minh ở phần sau).

Việc phân loại các nhóm hữu hạn có cấp cho trước theo cấu trúc là một nội dung nghiên cứu quan trọng của lý thuyết nhóm, nhưng nằm ngoài phạm vi của bài viết này.

### Hạt nhân của đồng cấu

Đối với một đồng cấu tổng quát, có thể thảo luận sâu hơn xem có bao nhiêu thông tin về cấu trúc nhóm đã bị mất đi trong quá trình đồng cấu. Tiếp tục sử dụng các ký hiệu ở trên. Đã biết $\varphi(G)$ là nhóm con của nhóm $H$, giờ đây mấu chốt của vấn đề nằm ở mối quan hệ giữa $\varphi(G)$ và nhóm $G$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Xét ánh xạ $\varphi: D_6 \rightarrow C_2 = \langle x\rangle$ được định nghĩa như sau:
    
    $$
    \varphi(e)=\varphi(r)=\varphi(r^2)=e,\ \varphi(s)=\varphi(sr)=\varphi(sr^2)=x.
    $$
    
    Dễ dàng kiểm tra rằng $\varphi$ là đồng cấu nhóm; nó là toàn ánh, nhưng không phải đơn ánh. Ý nghĩa của nó rất rõ ràng, đó là ánh xạ mỗi phép biến đổi đối xứng của nhóm sang trạng thái có lật hay không của nó. Thông tin trong nhóm $D_6$ bị nén lại bởi đồng cấu như vậy chính là thông tin liên quan đến góc quay của nó. Chẳng hạn, nếu không có phép lật, phép quay ở bất kỳ góc nào đều được ánh xạ tới phần tử đơn vị trong nhóm $C_2$.

Ví dụ này gợi ý việc sử dụng nghịch ảnh của $\{e\}$ để đo lường lượng thông tin cấu trúc bị mất đi trong đồng cấu. Từ đó, ta có định nghĩa sau.

???+ abstract "Hạt nhân của đồng cấu"
    Cho $\varphi:G\rightarrow H$ là đồng cấu từ nhóm $G$ vào nhóm $H$, khi đó **hạt nhân** (kernel) của đồng cấu $\varphi$ là $\ker\varphi=\{g\in G:\varphi(g)=e\}$, ở đây $e$ là phần tử đơn vị của $H$.

### Định lý cơ bản về đồng cấu

Hạt nhân $\ker\varphi$ của đồng cấu thực sự khắc họa lượng thông tin cấu trúc bị mất đi trong đồng cấu nhóm. Phát biểu chính xác của kết luận này chính là **Định lý cơ bản về đồng cấu** (còn gọi là **Định lý đẳng cấu thứ nhất**) (fundamental theorem of group homomorphism, a.k.a., first isomorphism theorem).

???+ note "Định lý cơ bản về đồng cấu (Định lý đẳng cấu thứ nhất)"
    Cho $\varphi:G\rightarrow H$ là đồng cấu từ nhóm $G$ vào nhóm $H$, khi đó $\ker\varphi\trianglelefteq G$, và $G/\ker\varphi\cong\varphi(G)\le H$.

??? note "Chứng minh"
    Trước hết, $N=\ker\varphi$ là nhóm con chuẩn tắc, vì với mọi $h\in N$ đều có $\varphi(ghg^{-1})=\varphi(g)\varphi(h)\varphi(g)^{-1}=\varphi(g)\varphi(g)^{-1}=e$, tức là $ghg^{-1}\in\ker\varphi$. Sau đó, xét ánh xạ $\Phi:G/N\rightarrow\varphi(G)$ thỏa mãn $\Phi(gN)=\varphi(g)$. Ánh xạ này được xác định tốt, vì nếu $g_1N=g_2N$, thì $g_1^{-1}g_2\in N$, suy ra $\varphi(g_1^{-1}g_2)=e$, tức $\varphi(g_1)=\varphi(g_2)$. Ánh xạ $\Phi$ hiển nhiên là toàn ánh; nó cũng là đơn ánh, vì $\ker\Phi=\{gN:\varphi(g)=e\}=\{N\}$. Do đó, $\Phi$ là đẳng cấu nhóm. Cuối cùng, $\varphi(g_1)\varphi(g_2)^{-1}=\varphi(g_1g_2^{-1})\in\varphi(G)$, theo tiêu chuẩn nhận biết nhóm con, $\varphi(G)$ tất yếu là nhóm con.

???+ note "Hệ quả"
    Đồng cấu $\varphi:G\rightarrow H$ là đơn ánh khi và chỉ khi $\ker\varphi=\{e\}$. Lúc này, $G$ đẳng cấu với một nhóm con của $H$, tức là $G\cong\varphi(G)\le H$.

Nói cách khác, hạt nhân của đồng cấu $\varphi$ là nhóm con chuẩn tắc của nhóm $G$, còn nhóm thương $G/\ker\varphi$ thu được khi chia cho $\ker\varphi$ đẳng cấu với ảnh $\varphi(G)$ của đồng cấu, mà ảnh của đồng cấu này chính là một nhóm con của nhóm $H$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Hạt nhân của đồng cấu nhóm $\varphi: D_6 \rightarrow C_2$ đưa ra ở trên là $\langle r\rangle$, và khi thảo luận về nhóm con chuẩn tắc ở trên ta cũng đã chỉ ra $D_6/\langle r\rangle$ thực sự đẳng cấu với $C_2$.

### Đồng cấu tự nhiên

Việc thu được kết luận như vậy không có gì đáng ngạc nhiên. Đó là vì khi xây dựng đồng cấu $\varphi: D_6 \rightarrow C_2$, ta đã sử dụng chính ý nghĩa hình học của nhóm thương $D_6/\langle r\rangle$. Hiện tượng này không hề hiếm gặp. Thực tế, đối với mỗi nhóm thương, ta đều có thể xây dựng được một đồng cấu nhóm sao cho ảnh của đồng cấu đẳng cấu với nhóm thương đã cho.

???+ abstract "Đồng cấu tự nhiên"
    Đối với nhóm $G$ và nhóm con chuẩn tắc $N\trianglelefteq G$ của nó, ánh xạ $\pi: G\rightarrow G/N$ cho bởi $\pi(g)=gN$ là toàn đồng cấu từ $G$ lên $G/N$, được gọi là **đồng cấu tự nhiên** (natural homomorphism) hoặc **ánh xạ tự nhiên** từ nhóm $G$ lên nhóm thương $G/N$.

Kết luận này cũng cho thấy, đối với bất kỳ nhóm con chuẩn tắc nào của một nhóm cho trước, ta đều có thể tìm được đồng cấu nhóm tương ứng sao cho hạt nhân của đồng cấu này chính là nhóm con chuẩn tắc đã cho. Trong khi đó, Định lý cơ bản về đồng cấu ở trên chỉ ra rằng hạt nhân của mọi đồng cấu đều là nhóm con chuẩn tắc. Do đó, nhóm con chuẩn tắc và hạt nhân của đồng cấu là hai mặt của cùng một vấn đề.

Sử dụng khái niệm ánh xạ tự nhiên, Định lý cơ bản về đồng cấu của nhóm thực chất nói rằng **biểu đồ giao hoán** (commutative diagram) sau đây đúng.

![Biểu đồ giao hoán của Định lý cơ bản về đồng cấu](../images/homomorphism.svg)

Ở đây, tất cả các mũi tên đều là đồng cấu nhóm, và $N=\ker\varphi$ là hạt nhân của đồng cấu $\varphi$, $\varphi(G)$ là ảnh của đồng cấu $\varphi$. Các ánh xạ này lần lượt là: $\pi:g\mapsto gN$ là ánh xạ tự nhiên (toàn đồng cấu) từ nhóm $G$ lên nhóm thương $G/N$, $\Phi:gN\mapsto\varphi(g)$ là ánh xạ đẳng cấu, còn $\iota$ là ánh xạ nhúng (đơn đồng cấu). Biểu đồ giao hoán có nghĩa là hợp thành của các ánh xạ trên hai con đường khác nhau trong hình xuất phát từ $G$ và kết thúc ở $H$ cho kết quả giống hệt nhau, tức là $\varphi=\iota\circ\Phi\circ\pi$. Biểu đồ giao hoán giải thích một cách rõ ràng rằng thông tin mà đồng cấu $\varphi$ làm mất đi được phản ánh qua $\pi$ và $\iota$.

### Các định lý đẳng cấu của nhóm

Một công cụ đắc lực để hiểu cấu trúc của nhóm là các định lý đẳng cấu của nhóm. Phần trên đã đưa ra Định lý đẳng cấu thứ nhất. Để nội dung được trọn vẹn, ở đây trình bày thêm các định lý đẳng cấu thường gặp khác.

Định lý đẳng cấu thứ hai liên quan đến khái niệm tích của các nhóm con.

???+ abstract "Tích của các tập con"
    Đối với nhóm $G$ và các tập con $A,B\subseteq G$ của nó, **tích** (product) của hai tập con $A$ và $B$ là tập con $AB=\{ab:a\in A,b\in B\}$.

Tích của hai nhóm con không phải lúc nào cũng là nhóm con. Ví dụ, tích của nhóm con $A=\langle s\rangle$ và nhóm con $B=\langle sr\rangle$ của nhóm $D_6$ bằng $AB=\{e,s,r,sr\}$, đây không phải là nhóm con của $G$, vì $(sr)s=r^2\notin AB$. Thực ra, phản ví dụ dạng $a\in A$, $b\in B$, nhưng $ba\notin AB$ chính là nguyên nhân gốc rễ khiến tích không phải là nhóm con. Về điều này, có định lý sau.

???+ note "Định lý"
    Đối với nhóm $G$ và các nhóm con $A,B\le G$ của nó, tích $AB$ là một nhóm con khi và chỉ khi $AB=BA$.

??? note "Chứng minh"
    Nếu tích $AB$ là nhóm con, thì tất yếu có $ba=(a^{-1}b^{-1})^{-1}\in AB$ đúng với mọi $a\in A$ và $b\in B$, nên $BA\subseteq AB$. Ngược lại, nếu $AB=BA$, thì với mọi $a_1,a_2\in A$ và $b_1,b_2\in B$, đều có $(a_1b_1)(a_2b_2)^{-1}=a_1b_1b_2^{-1}a_2^{-1}\in a_1BA=a_1AB=AB$, theo tiêu chuẩn nhận biết nhóm con, tất yếu có $AB$ là nhóm con.

**Định lý đẳng cấu thứ hai** (second isomorphism theorem, a.k.a., diamond isomorphism theorem) đưa ra một điều kiện đủ đơn giản hơn để tích của hai nhóm con vẫn là một nhóm con, đồng thời xác định rõ hơn cấu trúc của nó.

???+ note "Định lý đẳng cấu thứ hai"
    Cho nhóm $G$ và các nhóm con $A,B\le G$ thỏa mãn $A\le N_G(B)$, khi đó $AB\le G$, đồng thời $B\trianglelefteq AB$, $A\cap B\trianglelefteq A$, $AB/B\cong A/(A\cap B)$. Ở đây, $N_G(B)$ là [nhóm chuẩn hóa](#nhóm-chuẩn-hóa-và-nhóm-tâm-hóa) của $B$. Đặc biệt, một điều kiện đủ để $A\le N_G(B)$ là $B\trianglelefteq G$.

??? note "Chứng minh"
    Vì $A\le N_G(B)$, tất yếu có $aBa^{-1}=B$ đúng với mọi $a\in A$, tức là $aB=Ba$. Do đó, tất yếu có $AB=BA$, suy ra theo định lý trên thì $AB$ là nhóm con. Nhóm con $B$ với tư cách là nhóm con của $AB$ có lớp ghép trái và lớp ghép phải giống nhau, do đó $B\trianglelefteq AB$.
    
    Xét ánh xạ $\varphi:A\rightarrow AB/B$ thỏa mãn $\varphi(a)=aB$, thì nó là toàn ánh, và hạt nhân của nó là $\ker\varphi=\{a\in A:aB=B\}=A\cap B$. Áp dụng Định lý cơ bản về đồng cấu ta có điều phải chứng minh.

**Định lý đẳng cấu thứ ba** (third isomorphism theorem) đưa ra mối tương ứng giữa nhóm con chuẩn tắc và nhóm thương của nhóm thương với nhóm con chuẩn tắc và nhóm thương của nhóm ban đầu. Nó giải thích tính hợp lý của ý tưởng phân tích sâu hơn một nhóm thương.

???+ note "Định lý đẳng cấu thứ ba"
    Cho nhóm $G$ có các nhóm con chuẩn tắc $H,K\trianglelefteq G$, và $H\le K$, khi đó $K/H\trianglelefteq G/H$, và $(G/H)/(K/H)\cong G/K$.

??? note "Chứng minh"
    Xét ánh xạ $\varphi:G/H\rightarrow G/K$ thỏa mãn $\varphi(gH)=gK$, thì nó là toàn đồng cấu nhóm, và $\ker\varphi=\{gH:g\in K\}=K/H$. Áp dụng Định lý cơ bản về đồng cấu ta có điều phải chứng minh.

Kết luận này có thể mở rộng thành Định lý đẳng cấu thứ tư, hay còn gọi là **Định lý tương ứng** (correspondence theorem), nó đưa ra mối tương ứng sâu hơn giữa dàn nhóm con của nhóm và dàn nhóm con của nhóm thương.

???+ note "Định lý tương ứng"
    Cho nhóm $G$ có nhóm con chuẩn tắc $N\trianglelefteq G$, khi đó tồn tại một song ánh $\varphi:\mathcal H\rightarrow\mathcal S$ giữa tập hợp tất cả các nhóm con của $G$ chứa $N$ là $\mathcal H=\{H:N\subseteq H\subseteq G\}$ và tập hợp tất cả các nhóm con của nhóm thương $G/N$ là $\mathcal S=\{S:S\le G/N\}$, ánh xạ này đưa $H\in\mathcal H$ tới $H/N\in\mathcal S$. Song ánh này bảo toàn quan hệ bao hàm giữa các nhóm con, và nhóm con chuẩn tắc của $G$ luôn ánh xạ tới nhóm con chuẩn tắc của $G/N$.

??? info "Về nội dung các định lý đẳng cấu"
    Trong các giáo trình khác nhau, nội dung và tên gọi của các định lý đẳng cấu của nhóm có thể có sự khác biệt. Ở đây lựa chọn một phiên bản phổ biến. [Wikipedia](https://en.wikipedia.org/wiki/Isomorphism_theorems#Note_on_numbers_and_names) tổng hợp sự khác biệt về nội dung và tên gọi của các định lý đẳng cấu trong các giáo trình phổ biến.

## Tác động nhóm

Phương pháp thứ ba để hiểu cấu trúc của một nhóm cho trước là xét tác động của nhóm lên một tập hợp.

Chẳng hạn, nhóm đối xứng không gian của tam giác đều được xét trong bài viết này chính là được định nghĩa thông qua tác động của các phần tử trong nhóm (tức các phép biến đổi đối xứng) lên tam giác. Một ví dụ khác, định nghĩa của nhóm đối xứng $S_M$ có thể được đưa ra thông qua tác động của các phần tử của nó lên tập hợp $M$. Cái gọi là tác động ở đây chỉ việc mỗi phần tử của nhóm đều tương ứng với một phép thế trên tập hợp.

???+ abstract "Tác động của nhóm lên tập hợp"
    Đối với nhóm $G$, tập hợp $X$ và ánh xạ $G\times X\rightarrow X$, ký hiệu ảnh của $(g,x)$ qua ánh xạ này là $g\cdot x$, nếu ánh xạ này với mọi $g_1,g_2\in G$ và $x\in X$ đều thỏa mãn điều kiện $g_1\cdot(g_2\cdot x)=(g_1g_2)\cdot x$ và $e\cdot x=x$, thì ánh xạ đó được gọi là một **tác động nhóm** (group action) của nhóm $G$ lên tập hợp $X$.

??? info ""Tác động trái" và "Tác động phải""
    Định nghĩa tác động nhóm được sử dụng ở đây tại một số nơi[^group-action] được gọi là tác động trái (left action), bởi vì trong ký hiệu $g\cdot x$, phần tử của nhóm được viết ở bên trái phần tử của tập hợp. Tương ứng, khi hợp thành của các phần tử nhóm $g_1g_2$ tác động lên tập hợp, cần thực hiện tác động của $g_2$ trước, rồi mới thực hiện tác động của $g_1$. Tất nhiên, cũng có thể định nghĩa tương ứng tác động phải, ký hiệu là $x\cdot g$. Khi đó, thứ tự hợp thành của các phần tử nhóm ngược với tác động trái, tức là $x\cdot (g_1g_2)=(x\cdot g_1)\cdot g_2$. Hai cách này chỉ khác nhau về mặt ký hiệu chứ không khác nhau về bản chất, do đó bài viết này mặc định sử dụng ký hiệu của tác động trái.

Đối với tác động nhóm thỏa mãn định nghĩa trên, tự nhiên ta có cấu tạo sau

$$
\begin{aligned}
\varphi:{\color{Maroon}{G}}\rightarrow {\color{Orchid}{S_X}}&\\
{\color{Maroon}{g}}\mapsto {\color{Orchid}{\varphi_g}}&: {\color{RoyalBlue}{X}}\rightarrow{\color{YellowGreen}{X}}\\
&\quad {\color{RoyalBlue}{x}}\mapsto {\color{YellowGreen}{g\cdot x}}.
\end{aligned}
$$

Ánh xạ này đưa mỗi phần tử $g$ trong nhóm $G$ tương ứng với một phép thế $\varphi_g$ trên tập hợp $X$, và phép thế $\varphi_g$ ánh xạ phần tử $x$ tới $g\cdot x$.

Theo định nghĩa, song ánh $\varphi_e$ tương ứng với phần tử đơn vị $e$ trong nhóm là ánh xạ đồng nhất trên $X$, còn ánh xạ $\varphi_g$ tương ứng với phần tử $g$ trong nhóm và ánh xạ $\varphi_{g^{-1}}$ tương ứng với phần tử nghịch đảo $g^{-1}$ của nó là hai ánh xạ ngược của nhau (điều này cũng giải thích tại sao $\varphi_g$ luôn là song ánh). Có thể kiểm tra rằng $\varphi_{g_1g_2}=\varphi_{g_1}\varphi_{g_2}$, tức là $\varphi$ là đồng cấu nhóm từ nhóm $G$ vào nhóm $S_X$.

Đồng cấu nhóm $\varphi$ này được gọi là **biểu diễn phép thế** (permutation representation) của tác động nhóm đó, nó ánh xạ nhóm $G$ lên một nhóm phép thế nào đó.

???+ abstract "Nhóm phép thế"
    Nếu nhóm $G$ là nhóm con của một nhóm đối xứng nào đó, thì nhóm $G$ được gọi là một **nhóm phép thế** (permutation group).

Hạt nhân của đồng cấu nhóm này cũng được gọi là hạt nhân của tác động nhóm đó. Nếu hạt nhân của đồng cấu nhóm này là tầm thường, tức là đồng cấu này là đơn ánh, thì tác động nhóm đó được gọi là **trung thực** (faithful), tức là biểu diễn phép thế của tác động này phản ánh trung thực thông tin về cấu trúc nhóm. Lúc này, nhóm $G$ đẳng cấu với nhóm phép thế thu được từ biểu diễn phép thế.

???+ info "Ký hiệu"
    Trong phần dưới đây, để trình bày thuận tiện, sẽ lược bỏ ký hiệu $\cdot$ trong tác động nhóm.

### Quỹ đạo

Tác động nhóm là một ánh xạ hai ngôi. Cố định phần tử $g$ trong nhóm, ta thu được phép thế $\varphi_g$ trên tập hợp. Còn nếu cố định phần tử $x$ trên tập hợp, ta thu được tất cả các kết quả có thể có khi nhóm tác động lên phần tử đó.

???+ abstract "Quỹ đạo"
    Đối với tác động của nhóm $G$ lên tập hợp $X$ và $x\in X$, **quỹ đạo** (orbit) của $x$ dưới tác động của nhóm $G$ được gọi là tập con $Gx=\{gx:g\in G\}$.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Ví dụ, nếu xét tác động của nhóm $\langle s\rangle\le D_6$ lên tập hợp các đỉnh của tam giác đều, thì quỹ đạo của đỉnh $1$ là $\{1\}$, còn quỹ đạo của đỉnh $2$ và $3$ là $\{2,3\}$. Tuy nhiên, tác động của nhóm $\langle r\rangle\le D_6$ lên tập hợp các đỉnh chỉ có một quỹ đạo duy nhất, đó là toàn bộ tập đỉnh.

Dễ dàng chứng minh rằng, dưới tác động của nhóm $G$, toàn bộ các quỹ đạo của tập hợp $X$ tạo thành một phân hoạch của tập hợp đó, ký hiệu là $X/G$. Tuy nhiên khác với lớp ghép, các quỹ đạo này không nhất thiết phải có độ dài bằng nhau.

### Nhóm ổn định hóa

Dưới tác động nhóm, độ dài quỹ đạo của một phần tử trong tập hợp phụ thuộc vào việc có bao nhiêu phần tử trong nhóm mà phép thế tương ứng của chúng nhận phần tử đó làm điểm bất động.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Ví dụ, sở dĩ dưới tác động của nhóm $\langle s\rangle\le D_6$, độ dài quỹ đạo của đỉnh $1$ bằng một là vì mọi phần tử trong nhóm đều ánh xạ đỉnh $1$ vào chính nó; còn độ dài quỹ đạo của đỉnh $2$ bằng hai là vì chỉ có phần tử đơn vị $e$ ánh xạ đỉnh $2$ vào chính nó.

Điều này gợi ý cho định nghĩa sau.

???+ abstract "Nhóm ổn định hóa"
    Đối với tác động của nhóm $G$ lên tập hợp $X$ và $x\in X$, **nhóm ổn định hóa** (stabilizer) của $x$ trong nhóm $G$ là nhóm con $G_x=\{g\in G:gx=x\}$.

Hạt nhân của tác động nhóm chính là giao của các nhóm ổn định hóa của tất cả các phần tử trong tập hợp.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Xét tác động nhóm của $D_6$ lên tập hợp các đỉnh, khi đó nhóm ổn định hóa của đỉnh $1$ là $\{e,s\}=\langle s\rangle$. Đây là một nhóm con của $D_6$. Vì $D_6$ có thể phân hoạch thành các lớp ghép trái $\langle s\rangle$, $r\langle s\rangle$ và $r^2\langle s\rangle$, dễ thấy kết quả tác động của mỗi lớp ghép trái lên đỉnh $1$ là giống nhau.

Ví dụ này cho thấy, các phần tử trên quỹ đạo đều tương ứng một-một với các lớp ghép trái của nhóm ổn định hóa. Điều này giải thích kết quả sau.

???+ note "Định lý"
    Đối với tác động của nhóm $G$ lên tập hợp $X$, nhóm ổn định hóa $G_x$ của phần tử $x\in X$ là một nhóm con của $G$, và tồn tại song ánh giữa các lớp ghép trái của nhóm con $G_x$ với quỹ đạo $Gx$.

??? note "Chứng minh"
    Chỉ cần kiểm tra ánh xạ $gG_x\mapsto gx$ là một song ánh được xác định tốt.

Sử dụng Định lý Lagrange, có thể liên hệ độ dài quỹ đạo với số lượng lớp ghép của nhóm ổn định hóa. Đây chính là **Định lý quỹ đạo - ổn định hóa** (orbit-stabilizer theorem).

???+ note "Định lý quỹ đạo - ổn định hóa"
    Đối với tác động của nhóm hữu hạn $G$ lên tập hợp $X$ và $x\in X$, ta có $|Gx|=[G:G_x]=|G|/|G_x|$.

Có thể kiểm chứng kết luận này trong ví dụ ở trên.

### Bổ đề Burnside

Bổ đề này đưa ra công thức tính số lượng quỹ đạo của một tác động nhóm.

???+ note "Bổ đề Burnside"
    Đối với tác động của nhóm $G$ lên tập hợp $X$, số lượng quỹ đạo bằng trung bình cộng số điểm bất động của phép thế tương ứng với mỗi phần tử trong nhóm, tức là
    
    $$
    |X/G| = \frac{1}{|G|}\sum_{g\in G}|X^g|.
    $$
    
    Ở đây, $X^g=\{x\in X:gx=x\}$ là tập hợp các điểm bất động của phép thế tương ứng với phần tử $g\in G$.

??? note "Chứng minh"
    Chứng minh của định lý này rất ngắn gọn. Để ý rằng số lượng quỹ đạo có thể viết thành
    
    $$
    |X/G|=\sum_{o\in X/G}1=\sum_{x\in X}\frac{1}{|Gx|}=\frac1{|G|}\sum_{x\in X}|G_x|.
    $$
    
    Dấu bằng cuối cùng chính là hệ quả ở trên; còn vế phải và biểu thức cần chứng minh chỉ cách nhau một định lý Fubini, bởi vì các tổng trong chúng đều là phép đếm trên tập hợp $\{(g,x)\in G\times X:gx=x\}$, chẳng qua vế phải lấy tổng theo $g$ trước, còn biểu thức cần chứng minh lấy tổng theo $x$ trước.

Định lý này có rất nhiều ứng dụng trong toán học tổ hợp, có thể dùng để đếm số lượng các đối tượng "khác nhau về bản chất". Để xem thêm ví dụ và thảo luận, có thể tham khảo [Định lý đếm Pólya](../combinatorics/polya.md).

### Định lý Cayley

Sử dụng tác động nhóm để nghiên cứu cấu trúc nhóm đòi hỏi phải chọn tập hợp phù hợp. Thực tế, bản thân nhóm chính là một tập hợp như vậy. Do đó, tiếp theo ta xét hai loại tác động nhóm phổ biến của nhóm lên chính nó, và qua đó phân tích cấu trúc nhóm.

Tác động nhóm thứ nhất như vậy là **tác động nhân trái** (left multiplication) của nhóm lên chính nó. Biểu diễn phép thế của nó như sau.

$$
\begin{aligned}
\varphi:G\rightarrow S_G&\\
g\mapsto \varphi_g&: G\rightarrow G\\
&\quad x\mapsto gx
\end{aligned}
$$

Tác động nhân trái của nhóm tất yếu là trung thực, vì nhóm thỏa mãn luật giản ước. Do đó, theo Định lý cơ bản về đồng cấu, $G$ có thể nhúng vào trong nhóm đối xứng $S_G$. Điều này có nghĩa là mọi nhóm đều đẳng cấu với một nhóm phép thế nào đó[^cayley].

???+ note "Định lý Cayley"
    Nhóm $G$ đẳng cấu với một nhóm con của nhóm đối xứng $S_G$.

Tác động nhóm này chỉ có một quỹ đạo, hơn nữa, nhóm ổn định hóa của mọi phần tử đều là $\{e\}$.

### Tác động liên hợp

Tác động thứ hai của nhóm lên chính nó được gọi là **tác động liên hợp** (conjugation). Biểu diễn phép thế của nó như sau.

$$
\begin{aligned}
\varphi:G\rightarrow S_G&\\
g\mapsto \varphi_g&: G\rightarrow G\\
&\quad x\mapsto gxg^{-1}
\end{aligned}
$$

Dưới tác động liên hợp của nhóm, quỹ đạo và nhóm ổn định hóa đều có tên gọi đặc biệt.

???+ abstract "Lớp liên hợp"
    Đối với nhóm $G$ và $g\in G$, **lớp liên hợp** (conjugacy class) của phần tử $g$ trong nhóm $G$ là quỹ đạo của $g$ dưới tác động liên hợp. Nếu phần tử $g$ và $h$ nằm trong cùng một lớp liên hợp, thì nói $g$ và $h$ **liên hợp** (conjugate).

???+ abstract "Nhóm tâm hóa"
    Đối với nhóm $G$ và $a\in G$, **nhóm tâm hóa** (centralizer) của phần tử $a$ trong nhóm $G$ là $C_G(a)=\{g\in G:ga=ag\}$.

???+ abstract "Tâm"
    Đối với nhóm $G$, **tâm** (center) của nhóm $G$ là $Z(G)=\cap_{a\in G}C_G(a)=\{g\in G:\forall a\in G(ga=ag)\}$.

Tâm của nhóm là tập hợp các phần tử giao hoán với mọi phần tử trong nhóm; vì nó là hạt nhân của tác động nhóm nên nó tất yếu là nhóm con chuẩn tắc. Kích thước tâm của nhóm cho thấy khoảng cách giữa nó và nhóm giao hoán. Nhóm tâm hóa của một phần tử cho trước là tập hợp tất cả các phần tử giao hoán với phần tử đó; đồng thời là nhóm con lớn nhất trong số tất cả các nhóm con nhận nó làm phần tử thuộc tâm, đây cũng chính là nguồn gốc tên gọi của nó; hơn nữa, vì nó là nhóm ổn định hóa của một phần tử dưới tác động liên hợp nên nó là một nhóm con. Lớp liên hợp nói chung không phải là nhóm con.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Quay lại nhóm $D_6$, tâm của nó là $\{e\}\neq G$, điều này cho thấy nó không phải là nhóm giao hoán. Nhóm tâm hóa $C_G(r)$ của phần tử $r$ là $\langle r\rangle$, nhóm tâm hóa $C_G(s)$ của phần tử $s$ là $\langle s\rangle$. Tổng quát, với mọi $g\in G$, luôn có $\langle g\rangle\le C_G(g)$. Nhóm $D_6$ có tổng cộng ba lớp liên hợp, đó là $\{e\},\{r,r^2\},\{s,sr,sr^2\}$. Dễ thấy các phần tử liên hợp đều có cùng cấp[^conjugate].

Nhóm dưới tác động liên hợp được phân hoạch thành nhiều lớp liên hợp. Do đó, có thể viết ra **phương trình lớp** (class equation).

???+ note "Phương trình lớp"
    Đối với nhóm $G$, gọi $\{\mathcal K_i\}_{i=1}^r$ là toàn bộ các lớp liên hợp có độ dài lớn hơn một, và $g_i$ là phần tử đại diện của $\mathcal K_i$, ta có
    
    $$
    |G|=|Z(G)|+\sum_{i=1}^r[G:C_G(g_i)].
    $$

Nó có thể dùng để phân tích cấu trúc nhóm, chẳng hạn dùng để chứng minh [Định lý Sylow](#định-lý-sylow) ở dưới.

### Nhóm chuẩn hóa và nhóm tâm hóa

Thực tế, tập lũy thừa của nhóm cũng có thể là đối tượng của tác động nhóm. Ở đây tập trung thảo luận tác động liên hợp của nhóm lên tập hợp tất cả các tập con của nó $X=\mathcal P(G)$. Biểu diễn phép thế của nó như sau.

$$
\begin{aligned}
\varphi:G\rightarrow S_X&\\
g\mapsto \varphi_g&: X\rightarrow X\\
&\quad S\mapsto gSg^{-1} = \{gsg^{-1}:s\in S\}
\end{aligned}
$$

Dưới tác động liên hợp này, tương tự có thể định nghĩa lớp liên hợp của tập con của nhóm. Hạt nhân của nó vẫn là tâm của nhóm. Còn nhóm ổn định hóa của nó được gọi là nhóm chuẩn hóa.

???+ abstract "Nhóm chuẩn hóa"
    Đối với nhóm $G$ và tập con $S\subseteq G$ của nó, **nhóm chuẩn hóa** (normalizer) của tập con $S$ trong nhóm $G$ là $N_G(S)=\{g\in G:gSg^{-1}=S\}$.

Nhóm chuẩn hóa là nhóm ổn định hóa của $S$ dưới tác động liên hợp, tất yếu là nhóm con của $G$; nhóm chuẩn hóa của $S$ là nhóm con lớn nhất trong số các nhóm con có thể chứa $S$ như một nhóm con chuẩn tắc (khi $S$ là nhóm con), đây cũng là nguồn gốc tên gọi của nhóm chuẩn hóa. Đặc biệt, đối với tập một phần tử $\{a\}$, $N_G(\{a\})=C_G(a)$.

Nhóm tâm hóa cũng có thể mở rộng tương tự sang trường hợp tập con.

???+ abstract "Nhóm tâm hóa"
    Đối với nhóm $G$ và tập con $S\subseteq G$ của nó, **nhóm tâm hóa** (centralizer) của tập con $S$ trong nhóm $G$ là $C_G(S)=\{g\in G:\forall s\in S(gsg^{-1}=s)\}$.

Nhóm tâm hóa thực chất là hạt nhân của tác động liên hợp của nhóm $N_G(S)$ lên $S$. Do đó, tất yếu có $C_G(S)\trianglelefteq N_G(S)\le G$, nên theo tính bắc cầu của nhóm con, nhóm tâm hóa cũng là nhóm con. Đặc biệt, tâm của nhóm $Z(G)=C_G(G)\trianglelefteq N_G(G)=G$ tất yếu là nhóm con chuẩn tắc.

### Định lý Sylow

Phân tích sâu hơn tác động liên hợp của nhóm hữu hạn, ta có thể thu được Định lý Sylow. Đây là công cụ đắc lực để xử lý cấu trúc của nhóm hữu hạn, có thể nhanh chóng tìm ra cấu trúc của rất nhiều nhóm cấp nhỏ.

???+ abstract "$p$‑nhóm"
    Đối với nhóm $G$, nếu tồn tại số nguyên tố $p$ và số nguyên dương $\alpha$ sao cho $|G|=p^\alpha$, thì gọi nó là **$p$‑nhóm** ($p$-group).

??? info "Về định nghĩa $p$‑nhóm"
    $p$‑nhóm còn có một định nghĩa khác, đó là nhóm mà cấp của mọi phần tử đều là lũy thừa của số nguyên tố $p$. Hai định nghĩa này tương đương đối với nhóm hữu hạn; tuy nhiên, định nghĩa thứ hai cũng áp dụng được cho trường hợp nhóm vô hạn. Ngoài ra, về định nghĩa $p$‑nhóm, các tài liệu khác nhau có thể bất đồng về việc có tính $\{e\}$ là $p$‑nhóm hay không, bạn đọc khi đọc cần chú ý phân biệt.

???+ abstract "$p$‑nhóm con"
    Đối với nhóm $G$ và nhóm con $P\le G$ của nó, nếu bản thân $P$ là một $p$‑nhóm, thì gọi $P$ là **$p$‑nhóm con** ($p$-subgroup).

???+ note "Định lý Cauchy"
    Nếu số nguyên tố $p$ là ước của cấp nhóm $G$, thì tất yếu tồn tại phần tử cấp $p$.

Định lý Cauchy đảm bảo sự tồn tại của $p$‑nhóm con. Thực ra, thông qua phân tích chi tiết hơn, có thể thu được kết luận mạnh hơn, đó là sự tồn tại của $p$‑nhóm con Sylow.

???+ abstract "$p$‑nhóm con Sylow"
    Đối với nhóm $G$ và nhóm con $P\le G$ của nó, nếu $|G|=p^\alpha m$, $p\perp m$ và $|P|=p^\alpha$, thì gọi $P$ là **$p$‑nhóm con Sylow** (Sylow $p$-subgroup).

Nói cách khác, $p$‑nhóm con Sylow là $p$‑nhóm con cực đại. Định lý Sylow khẳng định sự tồn tại của $p$‑nhóm con Sylow, điều này cung cấp một phần mệnh đề đảo ở mức độ nhất định cho Định lý Lagrange.

???+ note "Định lý Sylow"
    Cho cấp $|G|$ của nhóm hữu hạn $G$ có thể biểu diễn dưới dạng $p^\alpha m$, trong đó $p$ là số nguyên tố và $p$ không chia hết $m$, khi đó có các kết luận sau:
    
    1.  Tồn tại $p$‑nhóm con Sylow;
    2.  Đối với một $p$‑nhóm con Sylow $P$ và một $p$‑nhóm con $Q$ của nhóm $G$, tồn tại $g\in G$ sao cho $Q\le gPg^{-1}$, đặc biệt, mọi $p$‑nhóm con Sylow đều liên hợp với nhau;
    3.  Số lượng $n_p$ các $p$‑nhóm con Sylow trong nhóm $G$ thỏa mãn $n_p\equiv 1\pmod p$, $n_p\mid m$ và $n_p=[G:N_G(P)]$, trong đó $P$ là một $p$‑nhóm con Sylow bất kỳ.

??? note "Chứng minh"
    Để chứng minh phần thứ nhất, ta quy nạp theo $|G|$. Xét phương trình lớp
    
    $$
    |G|=|Z(G)|+\sum_{i=1}^r[G:C_G(g_i)].
    $$
    
    Nếu $p\mid|Z(G)|$, thì có thể lấy bất kỳ một nhóm con cấp $p$ của tâm là $N\le Z(G)$; vì $N\le Z(G)$, nó giao hoán với mọi phần tử trong $G$, do đó $N\trianglelefteq G$, suy ra $G/N$ là một nhóm nhỏ hơn. Theo giả thiết quy nạp, nó có $p$‑nhóm con Sylow $P/N$, khi đó nghịch ảnh tương ứng $P$ qua đồng cấu tự nhiên chính là $p$‑nhóm con Sylow của nhóm $G$ ban đầu. Vì vậy, chỉ cần xét trường hợp $p$ không chia hết $|Z(G)|$. Lúc này, có thể chọn $g_i\in G$ sao cho $p$ không chia hết $[G:C_G(g_i)]$, do đó toàn bộ lũy thừa của $p$ trong $|G|$ đều xuất hiện trong $|C_G(g_i)|$. Lại theo giả thiết quy nạp, $C_G(g_i)$ có $p$‑nhóm con Sylow $P$, nó chính là $p$‑nhóm con Sylow của nhóm $G$ ban đầu.
    
    Để chứng minh phần thứ hai và phần thứ ba, đặt lớp liên hợp của $p$‑nhóm con Sylow $P$ của nhóm $G$ là $\mathcal S=\{gPg^{-1}:g\in G\}$, và xét kết quả khi thu hẹp tác động liên hợp của nhóm $G$ trên $\mathcal S$ xuống một $p$‑nhóm con $Q$ nào đó. Tập hợp $\mathcal S$ dưới tác động này có thể phân hoạch thành nhiều quỹ đạo. Giả sử có tổng cộng $r$ quỹ đạo, phần tử đại diện của mỗi quỹ đạo là $P_i$, thì có đẳng thức
    
    $$
    |\mathcal S|=\sum_{i=1}^r[Q:Q\cap N_G(P_i)].
    $$
    
    Ở đây, $Q\cap N_G(P_i)$ là nhóm ổn định hóa của $P_i$ dưới tác động nhóm nói trên. Đặt $H=Q\cap N_G(P_i)$, thì hiển nhiên $H\le N_G(P_i)$, do đó theo Định lý đẳng cấu thứ hai của nhóm, có $P_iH/P_i\cong H/(P_i\cap H)$. Vì vậy, $|P_iH|=|P_i||H|/|P_i\cap H|$, mà vế phải là lũy thừa của $p$, vế trái tất yếu cũng là lũy thừa của $p$, hơn nữa cần thỏa mãn $|P_i|\le |P_iH|$. Tuy nhiên, $P_i$ vốn đã có lũy thừa của $p$ lớn nhất trong số các nhóm con của $G$, nên $P_i=P_iH$. Thay vào quan hệ đẳng cấu ở trên, ta có $H=P_i\cap H=Q\cap P_i$. Ở đây đã sử dụng quan hệ hiển nhiên $P_i\le N_G(P_i)$. Như vậy, ta biết nhóm ổn định hóa $Q\cap N_G(P_i)$ thực chất chính là $Q\cap P_i$. Do đó, đẳng thức trên có thể viết thành
    
    $$
    |\mathcal S|=\sum_{i=1}^r[Q:Q\cap P_i].
    $$
    
    Đẳng thức này đúng với mọi $p$‑nhóm con $Q$.
    
    Tất nhiên, $p$‑nhóm con Sylow $P$ cũng là $p$‑nhóm con. Thay $P$ vào vị trí của $Q$ trong đẳng thức trên, thì ở vế phải có duy nhất một số hạng có kích thước bằng $1$, các số hạng còn lại đều là bội của $p$. Vì vậy, kích thước $|\mathcal S|$ của lớp liên hợp của $p$‑nhóm con Sylow $P$ tất yếu đồng dư $1$ modulo $p$. Đồng thời, vì đẳng thức này đúng với mọi $p$‑nhóm con $Q$, nên tất yếu tồn tại $g\in G$ sao cho $Q\le gPg^{-1}$; nếu không, với mọi $P_i$ trong đẳng thức trên đều có $|Q\cap P_i|<|Q|$, sẽ mâu thuẫn với $|\mathcal S|\equiv 1\pmod p$. Nếu lúc này xét tiếp $Q$ là một $p$‑nhóm con Sylow nào đó khác với $P$, thì tất yếu có $Q=gPg^{-1}$ với một $g\in G$ nào đó, tức là mọi $p$‑nhóm con Sylow đều liên hợp với nhau. Do đó, số lượng $n_p$ các $p$‑nhóm con Sylow chính là $|\mathcal S|$, nó tất yếu thỏa mãn $n_p\equiv 1\pmod p$. Cuối cùng, để ý rằng $n_p=|\mathcal S|=[G:N_G(P)]$, và $P\le N_G(P)$, nên có $n_p\mid m$. Như vậy ta đã chứng minh trọn vẹn phần thứ hai và phần thứ ba của định lý.

??? example "Ứng dụng: Theo nghĩa đẳng cấu, nhóm cấp sáu chỉ có $C_6$ và $S_3$"
    Cho cấp của $G$ là $6$. Khi đó, theo Định lý Sylow, nó có $2$‑nhóm con Sylow, và số lượng của nó thỏa mãn $n_2\equiv 1\pmod 2$ và $n_2\mid 3$, vì vậy chỉ có hai trường hợp: $n_2=1$ hoặc $n_2=3$. Tương tự, có thể chứng minh nhóm $G$ có duy nhất một $3$‑nhóm con Sylow, tức là $n_3=1$.
    
    Đối với trường hợp $n_2=1$, có thể thấy trong nhóm $G$ có một $2$‑nhóm con Sylow, do đó có một phần tử cấp $2$; lại có một $3$‑nhóm con Sylow, do đó có hai phần tử cấp $3$. Nhóm $G$ còn có một phần tử đơn vị, còn phần tử còn lại, theo Định lý Lagrange, cấp của nó phải chia hết $6$. Lại không thể là phần tử cấp $2$ hoặc cấp $3$ mới, nếu không sẽ xuất hiện $p$‑nhóm con Sylow mới khác với ở trên; vì vậy, phần tử còn lại chỉ có thể là phần tử cấp $6$. Tồn tại phần tử có cấp bằng cấp của nhóm, điều này có nghĩa nhóm $G$ là nhóm cyclic, nên $G\cong C_6$.
    
    Đối với trường hợp $n_2=3$, nhóm $G$ có ba $2$‑nhóm con Sylow liên hợp với nhau. Xét tác động liên hợp của nhóm $G$ lên ba $2$‑nhóm con Sylow này. Đối với bất kỳ một $2$‑nhóm con Sylow $P$ nào, theo Định lý Sylow, có $|N_G(P)|=2$; nhưng lại có $P\le N_G(P)$, nên $P=N_G(P)$. Do đó, giao của các nhóm chuẩn hóa của ba $2$‑nhóm con Sylow này, tức hạt nhân của tác động liên hợp này, là tầm thường. Vì vậy, tác động này là trung thực, nó nhúng $G$ vào nhóm phép thế $S_3$ trên ba $2$‑nhóm con Sylow này. Tuy nhiên, vì $|G|=|S_3|$, tất yếu có $G\cong S_3$.

## Nhóm Abel hữu hạn sinh

Sau khi đã nắm vững các công cụ cơ bản để phân tích cấu trúc nhóm, bây giờ ta tập trung thảo luận cấu trúc của một lớp nhóm.

Trong phần tổng quan đã đề cập rằng nhóm Abel do các phần tử có thể giao hoán nên cấu trúc đơn giản hơn so với các nhóm khác. Trong đó đặc biệt đơn giản là những nhóm Abel có thể sinh bởi hữu hạn phần tử.

???+ abstract "Hữu hạn sinh"
    Nếu nhóm $G$ có một tập sinh hữu hạn, thì nhóm $G$ được gọi là **hữu hạn sinh** (finitely generated).

Định lý phân loại trong mục này cho thấy, nhóm Abel hữu hạn sinh có thể được xem là sự kết hợp đơn giản của hữu hạn nhóm cyclic. Các nhóm liên quan trong lập trình thi đấu đa phần là nhóm hữu hạn. Nhóm Abel hữu hạn tất yếu là hữu hạn sinh, do đó luôn áp dụng được kết luận này.

### Tích trực tiếp

Các phân tích về nhóm ở phần trên chủ yếu tập trung vào cách phân rã nhóm thành các nhóm nhỏ hơn; ngược lại, hoàn toàn tự nhiên có thể thảo luận cách kết hợp hai nhóm thành một nhóm lớn hơn. Trong tất cả các cách kết hợp có thể, tích trực tiếp của nhóm là cách đơn giản nhất.

Ý tưởng cơ bản của tích trực tiếp nhóm là: cho hai nhóm $G$ và $H$, xét tích Đề-các $G\times H$ của chúng, phép toán trên cặp hai thành phần $(g,h)$ được định nghĩa là thực hiện phép toán riêng trên từng thành phần, các thành phần không ảnh hưởng lẫn nhau. Kết quả thu được hiển nhiên là một nhóm lớn hơn, và hai nhóm ban đầu có thể nhúng một cách tầm thường vào nhóm mới.

???+ abstract "Tích trực tiếp"
    **Tích trực tiếp** (direct product) của nhóm $(G,\cdot_G)$ và nhóm $(H,\cdot_H)$ là nhóm $(G\times H,\cdot)$, trong đó phép toán hai ngôi $\cdot:(G\times H)\times(G\times H)\rightarrow G\times H$ được định nghĩa là $(g_1,h_1)\cdot(g_2,h_2)=(g_1\cdot_G g_2,h_1\cdot_H h_2)$. Tích trực tiếp của nhóm $G$ và nhóm $H$ được ký hiệu là $G\times H$.

Đối với tích trực tiếp $G\times H$, một cách tầm thường ta có các ánh xạ nhúng $g\mapsto(g,e_H)$ và $h\mapsto(e_G,h)$. Ngược lại, ánh xạ $(g,h)\mapsto g$ và ánh xạ $(g,h)\mapsto h$ là các đồng cấu nhóm, hạt nhân của đồng cấu lần lượt là $\{e_G\}\times H$ và $G\times\{e_H\}$. Hai hạt nhân này vừa khít là ảnh của các ánh xạ nhúng nói trên, và giao của chúng là tầm thường, tức là $\{(e_G,e_H)\}$. Vì vậy, trong tích trực tiếp $G\times H$ có hai nhóm con, đều là nhóm con chuẩn tắc, giao của chúng là tầm thường, và tích của chúng chính là bản thân tích trực tiếp $G\times H$.

Phân tích như vậy thực chất đã đưa ra điều kiện cần và đủ để một nhóm có thể viết thành tích trực tiếp của hai nhóm con của nó.

???+ note "Định lý"
    Đối với nhóm $G$ và các nhóm con $H_1,H_2\le G$ của nó, $G\cong H_1\times H_2$ khi và chỉ khi $H_1,H_2\trianglelefteq G$, $H_1\cap H_2=\{e\}$ và $G=H_1H_2$.

??? note "Chứng minh"
    Tính cần của các điều kiện này đã được thảo luận trong phần chính văn, ở đây chứng minh tính đủ của chúng. Xét ánh xạ $\varphi:G\rightarrow H_1\times H_2$ thỏa mãn $h_1h_2\mapsto(h_1,h_2)$. Ánh xạ $\varphi$ được xác định tốt, vì với mọi $h_1,k_1\in H_1$ và $h_2,k_2\in H_2$, việc thỏa mãn $h_1h_2=k_1k_2$ có nghĩa là $h_1=k_1$ và $h_2=k_2$; điều này là do $k_1^{-1}h_1=k_2h_2^{-1}\in H_1\cap H_2=\{e\}$. Để chứng minh $\varphi$ là đồng cấu nhóm, tức là phải chứng minh $(h_1h_2)(k_1k_2)=h_1k_1h_2k_2$, điều này tương đương với việc $k_1$ và $h_2$ giao hoán được với nhau, tức $k_1h_2k_1^{-1}h_2^{-1}=e$. Để chứng minh quan hệ này, chỉ cần để ý $k_1h_2k_1^{-1}h_2^{-1}=(k_1h_2k_1^{-1})h_2^{-1}\in (k_1H_2k_1^{-1})H_2=H_2$, tương tự cũng có $k_1(h_2k_1^{-1}h_2^{-1})\in H_1$, do đó $k_1h_2k_1^{-1}h_2^{-1}\in H_1\cap H_2=\{e\}$. Những điều này đã chứng minh $\varphi$ là đồng cấu nhóm. Nó hiển nhiên là song ánh, do đó nó là đẳng cấu, tức $G\cong H_1\times H_2$.

Trong tích trực tiếp, các phần tử của hai nhân tử tích trực tiếp tất yếu giao hoán được với nhau, điều này là do $hg=(e_G,h)(g,e_H)=(g,h)=gh$. Vì vậy, nếu cả hai nhân tử tích trực tiếp đều là nhóm Abel, thì tích trực tiếp cũng tất yếu là nhóm Abel.

Không phải mọi nhóm đều có thể viết thành tích trực tiếp của hai nhóm con không tầm thường.

???+ example "Ví dụ: Nhóm đối xứng không gian $D_6$ của tam giác đều (tiếp)"
    Ví dụ, nhóm $D_6=\langle r,s\rangle$ không đẳng cấu với $\langle r\rangle\times\langle s\rangle$, bởi vì là tích trực tiếp của hai nhóm cyclic nên nhóm sau tất yếu là nhóm Abel.

Định lý phân loại dưới đây cho thấy, nhóm Abel hữu hạn sinh đều có thể viết thành tích trực tiếp của hữu hạn nhóm cyclic.

### Định lý phân loại

Đối với nhóm Abel hữu hạn sinh, có định lý phân loại sau. Nó được gọi là **Định lý cơ bản về nhóm Abel hữu hạn sinh** (fundamental theorem of finitely generated Abelian groups).

???+ note "Định lý cơ bản về nhóm Abel hữu hạn sinh"
    Đối với nhóm Abel hữu hạn sinh $G$, tồn tại các số nguyên $r\ge0$ và $n_1,\cdots,n_s\ge 2$ sao cho
    
    $$
    G\cong C_\infty^r\times C_{n_1}\times\cdots\times C_{n_s}.
    $$
    
    Đặc biệt, $r$ được xác định duy nhất, gọi là **hạng** (rank) của nhóm $G$, hơn nữa
    
    -   Có thể chọn các số nguyên $n_1,\cdots,n_s$ sao cho chúng thỏa mãn $n_1\ge2,\ n_1|n_2,\ \cdots,\ n_{s-1}|n_s$; lúc này, các số nguyên $n_1,\cdots,n_s$ được xác định duy nhất, các nhân tử $C_{n_i}$ được gọi là **nhân tử bất biến** (invariant factor) của nhóm $G$;
    -   Cũng có thể chọn các số nguyên $n_1,\cdots,n_s$ sao cho chúng đều có dạng lũy thừa của số nguyên tố; lúc này, các lũy thừa số nguyên tố này cũng đều được xác định duy nhất, các nhân tử $C_{n_i}$ được gọi là **ước sơ cấp** (elementary divisor) của nhóm $G$.

Định lý trước hết khẳng định rằng nhóm Abel hữu hạn sinh nhất định là tích trực tiếp của hữu hạn nhóm cyclic.

??? note "Chứng minh"
    Ở đây đưa ra một chứng minh có hình thức đơn giản[^proof-abelian]; chứng minh sâu sắc hơn nên tham khảo định lý cấu trúc cho mô-đun hữu hạn sinh trên vành chính[^module-pid]. Trong chứng minh, để viết ngắn gọn, sẽ sử dụng ký hiệu cộng thay cho ký hiệu nhân thông thường trong nhóm, khi đó $0$ đại diện cho phần tử đơn vị, còn ký hiệu $mx$ đại diện cho lũy thừa bậc $m$ của $x$.
    
    Giả sử $G$ có thể được sinh bởi ít nhất $k$ phần tử. Chứng minh của định lý cần quy nạp theo $k$. Khi $k=1$ kết luận là tầm thường. Khi $k>1$, chọn bộ phần tử sinh $(x_1,x_2,\cdots,x_k)$ của $G$ sao cho cấp của $x_1$ là nhỏ nhất trong tất cả các bộ phần tử sinh. Dưới đây sẽ chứng minh $G=\langle x_1\rangle\times\langle x_2,\cdots,x_k\rangle$, nhóm sau theo giả thiết quy nạp đã có thể phân tích thành tích trực tiếp của $(k-1)$ nhóm cyclic, do đó bước quy nạp được chứng minh.
    
    Theo đặc trưng của tích trực tiếp nhóm, nếu phép phân tích tích trực tiếp không đúng, tất yếu tồn tại quan hệ $m_1x_1+m_2x_2+\cdots+m_kx_k=0$, với $m_1x_1\neq 0$. Đối với hệ số $m_i$ âm, có thể thay $x_i$ bằng phần tử nghịch đảo $-x_i$, khi đó mọi hệ số $m_i$ đều có thể chọn là số nguyên không âm. Hơn nữa, lúc này có thể chọn $0< m_1 <|x_1|$. Nếu lấy tiếp $d=\gcd(m_1,m_2,\cdots,m_k)$ và $c_i=m_i/d$, thì tất yếu có $y_1=c_1x_1+c_2x_2+\cdots+c_kx_k$ thỏa mãn $dy_1=0$, do đó $|y_1|\le d\le m_1< |x_1|$, tức là $y_1$ là phần tử có cấp nhỏ hơn $x_1$.
    
    Dưới đây chứng minh $y_1$ có thể mở rộng thành một bộ phần tử sinh của $G$. Tức là tồn tại các phần tử $y_2,\cdots,y_k\in G$ thỏa mãn $G=\langle y_1,y_2,\cdots,y_k\rangle$. Điều kiện duy nhất đã biết ở đây là bản thân $y_1$ có thể viết thành $c_1x_1+c_2x_2+\cdots+c_kx_k$, trong đó các hệ số $c_i$ đều là số tự nhiên và ước chung lớn nhất của chúng bằng một. Giả sử các hệ số được sắp xếp giảm dần (không nghiêm ngặt), thì $y_1$ cũng có thể viết thành $(c_1-c_2)x_1+c_2(x_1+x_2)+\cdots+c_kx_k$. Lúc này, đối chiếu với điều kiện trước đó, có thể thấy các hệ số vẫn toàn bộ là số tự nhiên, ước chung lớn nhất vẫn bằng một, và $G=\langle x_1,x_1+x_2,x_3,\cdots,x_k\rangle$, nhưng tổng của toàn bộ các hệ số đã giảm đi $c_2$. Nếu $c_2=0$, thì tất yếu có $c_1=1$, kết luận là tầm thường; ngược lại, tổng các hệ số giảm nghiêm ngặt. Điều này có nghĩa là nếu quy nạp theo tổng các hệ số, ta có thể chứng minh được $y_1$ thỏa mãn điều kiện trên luôn có thể mở rộng thành một bộ phần tử sinh của $G$.
    
    Từ đó, lúc này ta đã tìm được phần tử sinh $y_1$ có cấp nhỏ hơn $x_1$, điều này mâu thuẫn với cách chọn $x_1$. Vì vậy, phép phân tích tích trực tiếp tất yếu đúng, theo nguyên lý quy nạp ta biết kết luận cần chứng minh là đúng.

Tất nhiên, nhóm cyclic có thể có cấp vô hạn hoặc cấp hữu hạn, chúng tương ứng với phần $C_\infty$ và phần $C_{n_i}$ trong phép phân tích trên. Tiếp theo, định lý đưa ra cấu trúc của nhóm cyclic cấp hữu hạn $C_n$. Phần phân tích thành ước sơ cấp của định lý thực chất dựa vào nhận xét sau.

???+ note "Bổ đề"
    Nếu $m$ và $n$ nguyên tố cùng nhau, thì $C_{mn}\cong C_m\times C_n$.

??? note "Chứng minh"
    Cho $x$ và $y$ lần lượt là phần tử sinh của $C_m$ và $C_n$, khi đó vì $(m,n)=1$, nên có $|(x,y)|=mn=|C_m\times C_n|$. Vì vậy, $(x,y)$ chính là phần tử sinh của $C_m\times C_n$, tức $C_m\times C_n=\langle(x,y)\rangle$. Do đó, nó là nhóm cyclic cấp $mn$, tất yếu đẳng cấu với $C_{mn}$.

Cho nhóm cyclic $C_{n}$, nếu theo Định lý cơ bản của số học có $n=p_1^{r_1}\cdots p_k^{r_k}$, thì áp dụng lặp lại bổ đề trên, có thể chứng minh $C_n\cong C_{p_1^{r_1}}\times\cdots\times C_{p_k^{r_k}}$. Sau hai bước phân tích này, thực chất ta đã thu được phép phân tích ước sơ cấp trong định lý. Lại theo bổ đề, sắp xếp tổ hợp lại các nhóm cyclic cấp lũy thừa số nguyên tố này sao cho cấp của chúng thỏa mãn yêu cầu, ta sẽ thu được phép phân tích nhân tử bất biến trong định lý. Tính duy nhất trong định lý có thể chứng minh bằng quy nạp.

??? example "Ví dụ: Phân loại nhóm Abel cấp 24"
    Làm ví dụ minh họa, thông qua định lý có thể biết tất cả các nhóm Abel cấp 24 có tổng cộng ba loại, liệt kê như sau.
    
    | Phân tích nhân tử bất biến |         Phân tích ước sơ cấp        |
    | :------------------------: | :---------------------------------: |
    |          $C_{24}$          |         $C_{3}\times C_{8}$         |
    |    $C_{2}\times C_{12}$    |     $C_2\times C_{3}\times C_4$     |
    |  $C_2\times C_2\times C_6$ | $C_2\times C_2\times C_2\times C_3$ |

## Tài liệu tham khảo và chú thích

-   Dummit, D.S. and Foote, R.M. (2004) Abstract Algebra. 3rd Edition, John Wiley & Sons, Inc.
-   [Milne, J.S. (2021) Group Theory](https://www.jmilne.org/math/CourseNotes/GT.pdf).
-   [Group (mathematics) - Wikipedia](https://en.wikipedia.org/wiki/Group_%28mathematics%29)
-   [Group theory - Wikipedia](https://en.wikipedia.org/wiki/Group_theory)
-   [Group - Wolfram MathWorld](https://mathworld.wolfram.com/Group.html)
-   [Visual Group Theory](https://www.youtube.com/playlist?list=PLwV-9DG53NDxU337smpTwm6sef4x-SCLv)

[^klein]: Nhóm này có thể biểu diễn dưới dạng nhóm phép thế $\{(1),(12)(34),(13)(24),(14)(23)\}$, cũng có thể viết là $C_2\times C_2$.

[^quotient]: Đối với nhóm con tổng quát $H\le G$, cũng có thể thử định nghĩa phép toán tương tự trên toàn bộ các lớp ghép trái (phải). Tuy nhiên, phép toán như vậy được xác định tốt khi và chỉ khi $H$ là nhóm con chuẩn tắc của $G$.

[^group-action]: Ví dụ [Group action - Wikipedia](https://en.wikipedia.org/wiki/Group_action).

[^cayley]: Bản thân Định lý Cayley không phản ánh quá nhiều thông tin về cấu trúc của chính nhóm đó, bởi vì kích thước của nhóm $S_G$ thường rất lớn, rất khó nói một nhóm con nào đó của nó có kích thước đúng bằng $|G|$ sở hữu những tính chất xác định nào. Tuy nhiên, sự phát triển ban đầu của lý thuyết nhóm chủ yếu tập trung vào nhóm phép thế. Vì vậy, Định lý Cayley thực chất đang nói rằng mọi cấu trúc nhóm có thể có đều là những đối tượng đã được nghiên cứu đầy đủ này. Mặc dù khi nghiên cứu thực tế, cần những công cụ tinh tế hơn.

[^conjugate]: Tổng quát hơn, các phần tử liên hợp trong nhóm phép thế tất yếu có cùng [kiểu](../permutation.md#dạng-của-phép-thế).

[^proof-abelian]: Tham khảo Milne, J.S. (2021) Group Theory trang 25.

[^module-pid]: Tham khảo [Structure theorem for finitely generated modules over a principal ideal domain - Wikipedia](https://en.wikipedia.org/wiki/Structure_theorem_for_finitely_generated_modules_over_a_principal_ideal_domain).
