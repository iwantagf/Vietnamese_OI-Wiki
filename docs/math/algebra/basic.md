author: jifbt, billchenchina, Enter-tainer, Great-designer, iamtwz, ImpleLee, isdanni, Menci, ouuan, Tiphereth-A, warzone-oier, Xeonacid, c-forrest

Chương này giới thiệu sơ lược về đại số trừu tượng. Hiện tại, nội dung chính của các kỳ thi lập trình thuật toán không trực tiếp kiểm tra kiến thức đại số trừu tượng, nhưng trong mô tả thuật toán hoặc lời giải thường đề cập đến các khái niệm cơ bản của đại số trừu tượng; nắm vững những khái niệm này sẽ giúp hiểu nhanh hơn một số thuật toán. Do đó, phần nội dung này không phải là kiến thức bắt buộc đối với mọi thí sinh, mà chỉ mang tính tham khảo cho những độc giả quan tâm hoặc có thể hưởng lợi từ nó. Đồng thời, chương này sẽ tránh trình bày quá đầy đủ hoặc quá sâu kiến thức đại số trừu tượng[^oi-wiki-not-wikipedia], mà sẽ tập trung vào các khái niệm cơ bản cũng như những phần liên hệ chặt chẽ nhất với các kiến thức khác trong OI. Độc giả muốn học một cách có hệ thống về đại số trừu tượng nên tham khảo các giáo trình chuyên ngành.

Để giúp độc giả hình dung rõ hơn những lợi ích có thể thu được khi đọc phần nội dung này, dưới đây là một số ví dụ trong lập trình thi đấu có thể liên quan đến kiến thức đại số trừu tượng:

-   Nhiều định lý trong số học và đa thức là trường hợp đặc biệt của các kết quả trong đại số trừu tượng;
-   Trong cấu trúc dữ liệu, các cấu trúc như [Cây phân đoạn (Segment Tree)](../../ds/seg.md) có thể duy trì thông tin của vị nhóm (monoid), và quan hệ truy hồi của nhiều bài toán quy hoạch động (DP) có thể được trừu tượng hóa thành cấu trúc vị nhóm như vậy;
-   Trong toán tổ hợp, việc phát biểu chặt chẽ và chứng minh [Định lý đếm Pólya](../combinatorics/polya.md) cần sử dụng các khái niệm liên quan đến lý thuyết nhóm.

Dựa trên cơ sở đó, chương này sẽ tập trung giới thiệu những kiến thức nền tảng không thể bỏ qua và các phần liên quan trực tiếp đến những ứng dụng trên. Để mở đầu, bài viết này giới thiệu các khái niệm cơ bản về nhóm, vành và trường.

## Nhóm

Định nghĩa của nhóm như sau.

???+ abstract "Nhóm"
    Cho $G$ là một tập hợp khác rỗng, trên đó có phép toán hai ngôi $\cdot:G\times G\rightarrow G$. Nếu chúng thỏa mãn các tính chất sau thì $(G,\cdot)$ được gọi là một **nhóm** (group):
    
    1.  Tính kết hợp (associative property): Với mọi $a,b,c\in G$, luôn có $a\cdot(b\cdot c)=(a\cdot b)\cdot c$;
    2.  Có phần tử đơn vị: Tồn tại $e\in G$ sao cho với mọi $a\in G$, đều có $a\cdot e = e\cdot a = a$. Ở đây, $e$ được gọi là **phần tử đơn vị** (identity element) của $G$;
    3.  Tồn tại phần tử nghịch đảo: Với mọi $a\in G$, đều tồn tại phần tử tương ứng $b\in G$ sao cho $a\cdot b=b\cdot a=e$. Ở đây, $b$ được gọi là **phần tử nghịch đảo** (inverse element) của $a$.

??? info "Về điều kiện đóng trong định nghĩa"
    Phép toán hai ngôi ở đây đã ngầm bao hàm điều kiện đóng, tức là với mọi $a,b\in G$, ta đều có $a\cdot b\in G$. Một số tài liệu sẽ tách riêng điều kiện này ra.

???+ note "Các tính chất cơ bản của nhóm"
    Đối với nhóm $(G,\cdot)$, các tính chất sau luôn đúng:
    
    1.  Với mọi dãy hữu hạn $\{g_i\}_{i=1}^k\subseteq G$, kết quả của phép nhân $g_1\cdot g_2\cdot\cdots\cdot g_k$ không phụ thuộc vào cách đặt dấu ngoặc;
    2.  Phần tử đơn vị $e$ luôn là duy nhất;
    3.  Với mọi phần tử $a\in G$, nghịch đảo $a^{-1}$ của nó cũng là duy nhất;
    4.  Luật giản ước (cancellation law): Với $a,b,c\in G$, nếu $a\cdot c=b\cdot c$ hoặc $c\cdot a=c\cdot b$, thì ta có $a=b$.

Nhóm xuất hiện rất phổ biến. Nói một cách dễ hiểu, mọi phép biến đổi không làm mất cấu trúc đều tự động tạo thành một nhóm. Hãy xem xét một vài loại nhóm thường gặp làm ví dụ.

???+ example "Ví dụ về nhóm"
    -   **Nhóm đối xứng** (symmetric group): Tập hợp tất cả các [hoán vị](../permutation.md) trên tập $M$, tức là các song ánh từ $M$ vào chính $M$, tạo thành nhóm $S_M$ dưới phép hợp ánh xạ. Phần tử đơn vị là phép biến đổi đồng nhất, phần tử nghịch đảo là ánh xạ ngược (song ánh chắc chắn tồn tại ánh xạ ngược). Nếu tập $M$ hữu hạn và có kích thước $n$, người ta thường ký hiệu là $S_n$, gọi là nhóm đối xứng bậc $n$.
    -   Nhóm đối xứng không gian (symmetry group): Đối với một hình hình học, toàn bộ các phép biến đổi có thể làm nó trùng khít với chính nó cũng tạo thành một nhóm dưới phép hợp ánh xạ. Điều này mô tả tính đối xứng không gian của hình hình học đó. Các ví dụ cụ thể có thể tham khảo [Các nhóm đối xứng không gian thường gặp](../combinatorics/polya.md#các-nhóm-đối-xứng-không-gian-thường-gặp).
    -   Nhóm cộng các số nguyên: Tập số nguyên $\mathbf Z$ dưới phép cộng $+$ tạo thành nhóm $(\mathbf Z,+)$. Phần tử đơn vị là $0$, phần tử nghịch đảo là số đối.
    -   Nhóm nhân các số nguyên modulo $n$ (multiplicative group of integers modulo $n$): Với một modulo $n$, tất cả các [lớp đồng dư](../number-theory/basic.md#lớp-đồng-dư-và-hệ-thặng-dư) tương ứng với các số nguyên nguyên tố cùng nhau với $n$ tạo thành nhóm $((\mathbf Z/n\mathbf Z)^\times,\times)$ dưới phép nhân. Phần tử đơn vị là $\bar 1$, phần tử nghịch đảo chính là [nghịch đảo modulo](../number-theory/inverse.md) $n$ (lớp đồng dư tương ứng), sự tồn tại của nó được đảm bảo bởi [Định lý Bézout](../number-theory/bezouts.md). Phân tích cấu trúc cụ thể tham khảo [Nhóm nhân các số nguyên modulo $n$](./ring-theory.md#ứng-dụng-nhóm-nhân-các-lớp-đồng-dư-số-nguyên).
    -   Nhóm tuyến tính tổng quát (general linear group): Toàn bộ các ma trận vuông khả nghịch kích thước $n$ trên trường số $F$ tạo thành nhóm $GL_n(F)$ dưới phép nhân ma trận. Phần tử đơn vị là ma trận đơn vị, phần tử nghịch đảo là ma trận nghịch đảo.

Để hiểu rõ hơn định nghĩa của nhóm, hãy thử đối chiếu với một vài ví dụ không phải là nhóm.

???+ example "Ví dụ không phải nhóm"
    -   Tất cả các ánh xạ từ $M$ vào chính nó (không nhất thiết là song ánh) không tạo thành nhóm, vì những ánh xạ không phải song ánh không có phần tử nghịch đảo.
    -   Tập số nguyên dưới phép nhân không tạo thành nhóm, vì $2$ không có nghịch đảo phép nhân trong phạm vi số nguyên.
    -   Tập số nguyên dương dưới phép cộng cũng không tạo thành nhóm, vì số nguyên dương không có phần tử đơn vị phép cộng.
    -   Tất cả các lớp đồng dư khác không theo modulo $n$ thường không tạo thành nhóm dưới phép nhân. Chẳng hạn trong $(\mathbf Z/6\mathbf Z)\setminus\{\overline 0\}$, $\overline 2\times\overline 3=\overline 0$ không thuộc tập hợp này; điều này có nghĩa phép nhân không phải là một phép toán hai ngôi được định nghĩa tốt trên tập hợp này (hay nói cách khác, nó không thỏa mãn tính đóng).

Đôi khi, ta cũng cần thảo luận tính chất của những cấu trúc kém hoàn thiện hơn như vậy. Do đó, có thể định nghĩa các khái niệm sau đây, chúng tổng quát hơn nhóm.

???+ abstract "Nửa nhóm"
    Với tập hợp khác rỗng $G$ và phép toán hai ngôi $\cdot$ trên đó, nếu phép toán thỏa mãn tính kết hợp thì $(G,\cdot)$ được gọi là một **nửa nhóm** (semigroup).

???+ abstract "Vị nhóm"
    Với nửa nhóm $(G,\cdot)$, nếu nó còn tồn tại phần tử đơn vị thì $(G,\cdot)$ được gọi là một **vị nhóm** (monoid).

???+ example "Ví dụ về vị nhóm và nửa nhóm"
    Trong các ví dụ trên, $(\mathbf N_+,+)$ là nửa nhóm, còn $(\mathbf Z,\times)$ là vị nhóm.

Cuối cùng, phép toán trên nhiều nhóm quen thuộc ngoài việc thỏa mãn tính kết hợp còn thỏa mãn tính giao hoán. Cấu trúc của các nhóm loại này tương đối đơn giản; chúng được gọi là nhóm Abel, hay còn gọi là nhóm giao hoán.

???+ abstract "Nhóm Abel"
    Với nhóm $(G,\cdot)$, nếu phép toán $\cdot$ còn thỏa mãn tính giao hoán (commutative property), tức là với mọi $a,b\in G$ đều có $a\cdot b=b\cdot a$, thì $(G,\cdot)$ được gọi là một **nhóm Abel** (Abelian group) hoặc **nhóm giao hoán** (commutative group).

???+ example "Ví dụ về nhóm Abel và nhóm không Abel"
    -   Nhóm cộng số nguyên $(\mathbf Z,+)$ là một nhóm Abel.
    -   Khi $n\ge3$, nhóm đối xứng $S_n$ không phải là nhóm Abel.

Đây là những định nghĩa cơ bản liên quan đến lý thuyết nhóm. Để tìm hiểu thêm về lý thuyết nhóm, có thể tham khảo [Lý thuyết nhóm](./group-theory.md) hoặc các sách chuyên khảo liên quan.

## Vành

Định nghĩa của vành như sau.

???+ abstract "Vành"
    Với tập hợp khác rỗng $R$ và hai phép toán hai ngôi trên đó là $+:R\times R\rightarrow R$ và $\cdot:R\times R\rightarrow R$, nếu chúng thỏa mãn các tính chất sau thì $(R,+,\cdot)$ được gọi là một **vành** (ring):
    
    1.  $(R,+)$ tạo thành một nhóm Abel, phần tử đơn vị của nó được ký hiệu là $0$, phần tử nghịch đảo của $a\in R$ dưới phép $+$ được ký hiệu là $-a$.
    2.  $(R,\cdot)$ tạo thành một nửa nhóm, tức là $\cdot$ thỏa mãn tính kết hợp.
    3.  Tính phân phối (distributive property): Với mọi $a,b,c\in R$, luôn có $a\cdot(b+c)=a\cdot b+a\cdot c$ và $(a+b)\cdot c=a\cdot c+b\cdot c$.

Để thuận tiện trình bày, hai phép toán hai ngôi $+$ và $\cdot$ này thường được gọi là phép cộng và phép nhân của vành; tương ứng, phần tử đơn vị phép cộng được gọi là **phần tử không** (zero), còn phần tử đơn vị phép nhân (nếu tồn tại) được gọi là **đơn vị** / **phần tử đơn vị** (identity). Cần tránh nhầm lẫn với phép cộng, phép nhân trong các tập hợp số cụ thể, cũng như số không và số một tự nhiên.

??? info "Về việc định nghĩa có yêu cầu phần tử đơn vị phép nhân hay không"
    Trong một số định nghĩa, vành bắt buộc phải tồn tại phần tử đơn vị phép nhân; tương ứng, cấu trúc không có phần tử đơn vị phép nhân được gọi là **vành giả** (rng hoặc pseudo-ring). Khi gặp phải cần dựa vào ngữ cảnh để phân biệt. Wikipedia sử dụng định nghĩa bắt buộc có đơn vị này[^ring-wiki].

Cấu trúc phép cộng của vành khá đơn giản, nhưng cấu trúc phép nhân lại rất sơ khai. Vì vậy, nếu tương tự như nhóm và đặt thêm các yêu cầu cho phép nhân, ta có thể thu được các định nghĩa liên quan sau đây.

???+ abstract "Vành có đơn vị"
    Với vành $(R,+,\cdot)$, nếu nó có đơn vị, tức là tồn tại phần tử đơn vị phép nhân, ký hiệu là $1$, thì $(R,+,\cdot)$ được gọi là một **vành có đơn vị** (ring with identity).

???+ abstract "Vành chia"
    Với vành có đơn vị khác không $(R,+,\cdot)$, nếu mọi phần tử $a\in R$ khác $0$ đều tồn tại nghịch đảo phép nhân (ký hiệu là $a^{-1}$), thì $(R,+,\cdot)$ được gọi là một **vành chia** (division ring).

???+ abstract "Vành giao hoán"
    Với vành $(R,+,\cdot)$, nếu phép nhân của nó thỏa mãn tính giao hoán thì $(R,+,\cdot)$ được gọi là một **vành giao hoán** (commutative ring).

Một điểm thú vị trong định nghĩa vành chia ở đây là nó coi $0$ như một phần tử đặc biệt trong cấu trúc phép nhân. Điều này là do $0 = 0\cdot a = a\cdot 0$[^zero-multiplication]. Nói cách khác, phần tử đơn vị phép cộng trong vành nhân với bất kỳ phần tử nào cũng thu được chính nó. Do đó, tự nhiên nó không thể có nghịch đảo phép nhân, trừ khi chính nó là phần tử đơn vị phép nhân. Vành như vậy chỉ có vành không (xem ví dụ bên dưới).

Gợi ý rút ra ở đây là khi tìm hiểu cấu trúc phép nhân của một vành tổng quát, cần loại bỏ ảnh hưởng của phần tử đơn vị phép cộng và xét $R\setminus\{0\}$. Dựa trên ý tưởng này, ta có các định nghĩa sau.

???+ abstract "Ước của không"
    Với vành $(R,+,\cdot)$, nếu tồn tại $b\in R$ với $b\ne 0$ sao cho $a\cdot b=0$ hoặc $b\cdot a=0$, thì phần tử khác không $a$ được gọi là một **ước của không** (zero divisor).

???+ abstract "Phần tử khả nghịch (đơn vị)"
    Với vành $(R,+,\cdot)$, nếu phần tử $a$ có nghịch đảo phép nhân, tức là tồn tại $b\in R$ sao cho $a\cdot b=b\cdot a=1$, thì phần tử $a\in R$ được gọi là một **phần tử khả nghịch**, hoặc gọi là **đơn vị** (unit).

???+ warning "「Đơn vị (unit)」và「Phần tử đơn vị (identity element)」"
    Xin đừng nhầm lẫn hai khái niệm này. Để tránh gây nhầm lẫn, phần đại số trừu tượng sẽ sử dụng tên gọi「phần tử khả nghịch」thay cho「đơn vị」.

Ước của không không thể là phần tử khả nghịch, và phần tử khả nghịch cũng không thể là ước của không. Tuy nhiên, một phần tử khác không có thể vừa không phải là ước của không, vừa không phải là phần tử khả nghịch.

Nếu một vành không có ước của không, điều đó có nghĩa là tập hợp tất cả các phần tử khác không đóng dưới phép nhân, tức là $(R\setminus\{0\},\cdot)$ tạo thành một nửa nhóm. Hơn nữa, nếu yêu cầu nó trở thành một vị nhóm giao hoán, ta sẽ thu được định nghĩa của miền nguyên.

???+ abstract "Miền nguyên"
    Với vành khác không $(R,+,\cdot)$, nếu nó là vành giao hoán, có phần tử đơn vị phép nhân và không có ước của không, thì nó được gọi là miền nguyên (integral domain).

Mặc dù các phần tử trong miền nguyên không nhất thiết tồn tại phần tử nghịch đảo, nhưng đặc tính không có ước của không đã đủ để thiết lập luật giản ước trên miền nguyên.

???+ note "Luật giản ước của miền nguyên"
    Cho miền nguyên $R$ có các phần tử $a,b,c\in R$ với $a\neq 0$; nếu $ab=ac$ thì tất yếu có $b=c$.

Đối với một vành có đơn vị tổng quát, nếu chỉ xét toàn bộ các phần tử khả nghịch của nó thì cũng có thể thu được cấu trúc nhóm. Nhóm này được gọi là nhóm nhân hoặc nhóm đơn vị của vành.

???+ abstract "Nhóm nhân (nhóm đơn vị)"
    Với vành có đơn vị $(R,+,\cdot)$, đặt $R^\times$ là tập hợp tất cả các phần tử khả nghịch trong $R$, khi đó $(R^\times,\cdot)$ tạo thành một nhóm, gọi là **nhóm nhân** (multiplicative group) hoặc **nhóm đơn vị** (unit group) của vành có đơn vị $R$.

Một số ví dụ đơn giản nhất về vành như sau.

???+ example "Ví dụ về vành"
    -   Vành không (zero ring): Tập $\{0\}$ dưới phép cộng $+$ và phép nhân $\times$ thông thường tạo thành một vành, gọi là vành không. Đây là vành duy nhất chỉ có một phần tử, và cũng là vành duy nhất có phần tử đơn vị phép cộng bằng phần tử đơn vị phép nhân.
    -   Vành số nguyên: Tập số nguyên $\mathbf Z$ cùng với phép cộng $+$ và phép nhân $\times$ được định nghĩa thông thường trên đó tạo thành vành $(\mathbf Z,+,\times)$. Thực tế, đây là một miền nguyên, nhưng không phải là vành chia.
    -   Vành đa thức: Với một vành $R$, có thể định nghĩa trên đó [vành đa thức](./ring-theory.md#vành-đa-thức) $R[x]$. Nếu $R$ là miền nguyên thì vành đa thức này chắc chắn là miền nguyên.
    -   Quaternion: Tương tự số phức, có thể xét tập hợp $\mathbf H=\{a+b\mathrm{i}+c\mathrm{j}+d\mathrm{k}:a,b,c,d\in\mathbf R\}$ và định nghĩa phép cộng, phép nhân trên đó; ở đây, phép nhân của $\mathrm{i},\mathrm{j},\mathrm{k}$ thỏa mãn
    
        $$
        \mathrm{i}^2=\mathrm{j}^2=\mathrm{k}^2=-1,\ \mathrm{i}\mathrm{j}=-\mathrm{j}\mathrm{i}=\mathrm{k},\ \mathrm{j}\mathrm{k}=-\mathrm{k}\mathrm{j}=\mathrm{i},\ \mathrm{k}\mathrm{i}=-\mathrm{i}\mathrm{k}=\mathrm{j}.
        $$
    
        Khi đó có thể kiểm tra rằng $\mathbf H$ tạo thành một vành, hơn nữa, nó là một vành chia không giao hoán.
    -   Tập con $2\mathbf Z$ của tập số nguyên dưới phép cộng và phép nhân thông thường tạo thành một vành; đây là vành giao hoán, không có ước của không, nhưng không có đơn vị.
    -   Các lớp đồng dư số nguyên modulo $n$, $\mathbf Z/n\mathbf Z$, dưới phép cộng và phép nhân lớp đồng dư tạo thành một vành; đây là vành giao hoán và có đơn vị (là $\bar 1$). Vành như vậy chứa ước của không khi và chỉ khi $n$ là hợp số. Vì vậy, khi $n$ là số nguyên tố, vành $(\mathbf Z/n\mathbf Z, +,\times)$ là miền nguyên; hơn nữa, lúc này nó cũng là vành chia, nên thực chất nó tạo thành một trường. Nhóm nhân của nó $((\mathbf Z/n\mathbf Z)^\times,\times)$ chính là nhóm nhân các số nguyên modulo $n$.
    -   Vành ma trận: Toàn bộ các ma trận vuông kích thước $n$ trên vành $R$ tạo thành một vành $M_n(R)$ dưới phép cộng và phép nhân ma trận. Nói chung, vành này có ước của không và không phải là vành giao hoán.
    -   Với tập hợp tất cả các tập con $\mathcal P(A)$ của một tập $A$, nếu định nghĩa hiệu đối xứng $\triangle$ và phép giao $\cap$ của tập hợp lần lượt làm phép cộng và phép nhân của nó, thì $(\mathcal P(A),\triangle,\cap)$ tạo thành một vành. Nói chung, vành này có đơn vị, có ước của không và là vành giao hoán.

Những thảo luận về cấu trúc vành còn nhiều hơn thế nữa; để tìm hiểu thêm, có thể tham khảo [Lý thuyết vành](./ring-theory.md) hoặc các sách chuyên khảo liên quan.

## Trường

Trường là một cấu trúc đại số có tính chất mạnh hơn vành. Cụ thể, trường là vành chia giao hoán. Tất nhiên, ta cũng có thể viết ra định nghĩa đầy đủ của nó.

???+ abstract "Trường"
    Với tập hợp khác rỗng $F$ và hai phép toán hai ngôi trên đó là $+:F\times F\rightarrow F$ và $\cdot:F\times F\rightarrow F$, nếu chúng thỏa mãn các tính chất sau thì $(F,+,\cdot)$ được gọi là một **trường** (field):
    
    1.  $(F,+)$ tạo thành một nhóm Abel, phần tử đơn vị của nó ký hiệu là $0$, phần tử nghịch đảo của $a\in F$ dưới phép $+$ ký hiệu là $-a$.
    2.  $(F\setminus\{0\},\cdot)$ tạo thành một nhóm Abel, phần tử đơn vị của nó ký hiệu là $1$, phần tử nghịch đảo của $a\in F\setminus\{0\}$ dưới phép $\cdot$ ký hiệu là $a^{-1}$.
    3.  Tính phân phối: Với mọi $a,b,c\in F$, luôn có $a\cdot(b+c)=a\cdot b+a\cdot c$.

Nói cách khác, trường là cấu trúc đại số đóng đối với cả bốn phép toán cộng, trừ, nhân, chia.

Các ví dụ thường gặp về trường như sau.

???+ example "Ví dụ về trường"
    -   Trường số: Tập số hữu tỉ $\mathbf Q$, tập số thực $\mathbf R$ và tập số phức $\mathbf C$ đều tạo thành trường dưới phép cộng và phép nhân thông thường.
    -   Trường hữu hạn (finite field): Tập hợp các lớp đồng dư số nguyên theo modulo số nguyên tố $p$, $\mathbf Z/p\mathbf Z$, tạo thành trường dưới phép cộng và phép nhân lớp đồng dư. Tất nhiên, ngoài ra còn có các trường hữu hạn khác; cấu trúc của chúng được xác định duy nhất bởi kích thước của chúng, và kích thước tất yếu có dạng lũy thừa của một số nguyên tố.
    -   **Trường thương** (fraction field): Cho $(R,+,\cdot)$ là một miền nguyên, có thể xét tập $Q$ gồm các phần tử có dạng $ab^{-1}$. Nói một cách chặt chẽ, trên tập $R\times(R\setminus\{0\})$ ta định nghĩa quan hệ tương đương: $(a_1,b_1)\sim(a_2,b_2)$ khi và chỉ khi $a_1b_2=a_2b_1$. Khi đó, tập $Q$ chính là tập các lớp tương đương dưới quan hệ này $R\times(R\setminus\{0\})/\sim$, trong đó lớp tương đương chứa $(a,b)$ được ký hiệu là $ab^{-1}$. Nếu định nghĩa các phép toán trên đó là
    
        $$
        \begin{aligned}
        a_1b_1^{-1}+a_2b_2^{-1} &= (a_1\cdot b_2+a_2\cdot b_1)(b_1\cdot b_2)^{-1},\\
        (a_1b_1^{-1})\cdot(a_2b_2^{-1}) &= (a_1\cdot a_2)(b_1\cdot b_2)^{-1}
        \end{aligned}
        $$
    
        thì $(Q,+,\cdot)$ tạo thành một trường, gọi là trường thương của $R$. Ví dụ, trường số hữu tỉ $(\mathbf Q,+,\times)$ chính là trường thương của vành số nguyên $(\mathbf Z,+,\times)$.
    -   Trường bậc hai (quadratic field): Là trường được mở rộng từ trường số hữu tỉ $\mathbf Q$ bằng cách bổ sung thêm $\sqrt d$, trong đó $d\neq 0,1$ và không chứa ước chính phương nào khác $1$. Nội dung liên quan có thể tham khảo [Trường bậc hai](../number-theory/quadratic.md).

So với vành, cấu trúc phép cộng và phép nhân của trường rất đơn giản. Vì vậy, bản thân cấu trúc của trường thường rất đơn giản. Điều này khiến việc nghiên cứu trường khác biệt lớn so với nghiên cứu vành: người ta thường chuyển sang nghiên cứu mở rộng trường cùng lý thuyết Galois tương ứng. Trong lập trình thi đấu, đôi khi cần tính toán trên mở rộng của trường số hữu tỉ hoặc trường hữu hạn. Các nội dung liên quan đến lý thuyết trường có thể tham khảo [Lý thuyết trường](./field-theory.md) hoặc các sách chuyên khảo liên quan.

## Ứng dụng

Cuối cùng, lấy bài toán dưới đây làm ví dụ để minh họa cách các đối tượng đại số trừu tượng hỗ trợ việc phân tích những bài toán cụ thể như thế nào.

???+ note "[【Mẫu】"DP Động" & Phân rã cây động (Bản tăng cường)](https://www.luogu.com.cn/problem/P4751)"
    Cho một cây gồm $n$ đỉnh có trọng số ở các đỉnh, thực hiện $m$ lần sửa đổi trọng số đỉnh. Sau mỗi lần sửa đổi, cần in ra tổng trọng số của tập độc lập có trọng số lớn nhất trên cây. Bài toán bắt buộc xử lý trực tuyến (online).

???+ note "Phân tích hướng giải"
    Đây là bài toán mẫu về DP động (Dynamic DP); một cách cài đặt có độ phức tạp đúng cần sử dụng đến [Cây tìm kiếm nhị phân cân bằng toàn cục](../../ds/global-bst.md), mã nguồn mẫu cụ thể cũng nằm ở trang tương ứng. Ở đây chỉ dựa vào ngữ cảnh của bài toán này để phân tích quá trình mô hình hóa.
    
    Để làm nổi bật trọng tâm, tạm thời chưa xét cách xử lý cấu trúc cây của cây tìm kiếm nhị phân cân bằng toàn cục, mà chuyển sang xét bài toán DP tìm tập độc lập có trọng số lớn nhất trên một xích (chain). Xét lần lượt từng đỉnh trên xích $[1,n]$, với đỉnh $i$ ta có thể chọn ($1$) hoặc không chọn ($0$). Lần lượt đặt lời giải tối ưu của bài toán con trên $[1,i]$ trong hai trường hợp này là $f_{i,1}$ và $f_{i,0}$. Khi đó, có thể viết phương trình DP là
    
    $$
    \begin{aligned}
    f_{i,1}&=w_{i}+f_{i-1,0},\\
    f_{i,0}&=\max\{f_{i-1,1},f_{i-1,0}\}.
    \end{aligned}
    $$
    
    Giá trị khởi tạo của nó là $(f_{0,1},f_{0,0})=(0,0)$, và đáp án cuối cùng chính là $\max\{f_{n,1},f_{n,0}\}$. Để biểu diễn ảnh hưởng của đỉnh $i$ đến kết quả cuối cùng, chỉ cần nhận thấy quan hệ truy hồi này có thể viết dưới dạng
    
    $$
    (f_{i,1},f_{i,0})=g(f_{i-1,1},f_{i-1,0};w_i).
    $$
    
    Đây là một chuỗi các ánh xạ từ $\mathbf R^2$ vào $\mathbf R^2$, đưa $(f_{i-1,1},f_{i-1,0})$ tới $(f_{i,1},f_{i,0})$; diễn đạt theo ngôn ngữ của nhóm, các phép biến đổi này tạo thành một vị nhóm (monoid) dưới phép hợp ánh xạ. Đây chính xác là thứ mà Cây phân đoạn (Segment Tree) có thể duy trì.
    
    Tuy nhiên, những phép biến đổi chứa tham số $g(\cdot;w_i)$ như vậy nếu không có cấu trúc đặc biệt thì một ánh xạ tổng quát từ $\mathbf R^2$ vào $\mathbf R^2$ không thể biểu diễn bằng dữ liệu hữu hạn chiều. Ở đây cần một nhận xét khác: nếu trên $\mathbf R\cup\{-\infty\}$, ta định nghĩa $\max$ làm phép cộng và $+$ làm phép nhân, thì $\mathbf R\cup\{-\infty\}$ tạo thành một cấu trúc tương tự vành; ở đây, $-\infty$ là phần tử đơn vị phép cộng, $0$ là phần tử đơn vị phép nhân. Nhưng nó không phải là vành, vì không phải mọi phần tử trong đó đều có nghịch đảo phép cộng. Cấu trúc như vậy gọi là nửa vành[^semiring], và nửa vành do $(\mathbf R\cup\{-\infty\},\max,+)$ tạo thành ở đây được gọi là **nửa vành nhiệt đới** (tropical semiring).
    
    Dựa trên nửa vành nhiệt đới $(R,\oplus,\otimes)$, có thể định nghĩa phép nhân ma trận trên đó. Tức là với ma trận $A=(a_{ij})$ kích thước $m\times n$ và ma trận $B=(b_{jk})$ kích thước $n\times p$, có thể định nghĩa tích $AB$ là $(c_{ik})$, với mỗi phần tử của nó bằng
    
    $$
    c_{ik} = \bigoplus_{j=1}^n(a_{ij}\otimes b_{jk}) = \max_{1\le j\le n}\;(a_{ij}+b_{jk}).
    $$
    
    Với các ký hiệu này, có thể coi quan hệ truy hồi nêu trên như một phép biến đổi tuyến tính trên nửa vành nhiệt đới và viết bằng ngôn ngữ ma trận:
    
    $$
    \left(\begin{matrix}f_{i,1}\\f_{i,0}\end{matrix}\right)
    =\left(\begin{matrix}-\infty&w_i\\0&0\end{matrix}\right)\left(\begin{matrix}f_{i-1,1}\\f_{i-1,0}\end{matrix}\right).
    $$
    
    Nhờ đó, chỉ cần dùng Cây phân đoạn duy trì tích ma trận trên nửa vành nhiệt đới này là có thể giải quyết bài toán DP động với nhiều lần sửa đổi trên xích.
    
    Bây giờ quay lại phiên bản trên cây của bài toán này. Với đỉnh $i$ trên cây, ký hiệu tập các đỉnh con của nó là $S(i)$, khi đó phương trình DP tại đây là
    
    $$
    \begin{aligned}
    f_{i,1}&=w_i+\sum_{j\in S(i)}f_{j,0},\\
    f_{i,0}&=\sum_{j\in S(i)}\max\{f_{j,1},f_{j,0}\}.
    \end{aligned}
    $$
    
    Trước hết, thông qua Heavy-Light Decomposition (HLD) để chuyển bài toán về phiên bản trên xích. Gọi $h$ là con nặng (heavy child) của $i$, khi đó phương trình truy hồi trên có thể viết thành
    
    $$
    \begin{aligned}
    f_{i,1}&=w_i+f_{h,0}+g_{i,1},\\
    f_{i,0}&=\max\{f_{h,0},f_{h,1}\}+g_{i,0},
    \end{aligned}
    $$
    
    ở đây,
    
    $$
    \begin{aligned}
    g_{i,1}&=\sum_{j\in S(i),\ j\neq h}f_{j,0},\\
    g_{i,0}&=\sum_{j\in S(i),\ j\neq h}\max\{f_{j,1},f_{j,0}\}
    \end{aligned}
    $$
    
    tổng hợp phần đóng góp của các con nhẹ (light children). Theo mô tả ở trên, các phép biến đổi này đều có thể viết dưới dạng ma trận trên nửa vành nhiệt đới, do đó toàn bộ bài toán có thể được duy trì trên Cây phân đoạn sau khi thực hiện HLD. Tuy nhiên, việc dùng trực tiếp HLD kết hợp Cây phân đoạn có độ phức tạp mỗi lần sửa đổi là $O(\log^2n)$, nên cần dùng đến Cây tìm kiếm nhị phân cân bằng toàn cục đã đề cập ở trên để tối ưu xuống $O(\log n)$, tất nhiên cũng có thể dùng LCT để duy trì.
    
    Nửa vành nhiệt đới cùng các phép toán ma trận trên nó được đề cập ở đây thực tế không hề hiếm gặp. Nếu thay $\max$ ở trên bằng $\min$, thì nửa vành nhiệt đới tương ứng thường được dùng trong bài toán đường đi ngắn nhất. Nếu ma trận vuông $A$ kích thước $n$ cho biết trọng số cạnh (ngắn nhất) giữa hai đỉnh trong một đồ thị có $n$ đỉnh, thì phần tử ở vị trí $(i,j)$ của $A^k$ chính là khoảng cách ngắn nhất từ đỉnh $i$ đến đỉnh $j$ qua tối đa $k$ cạnh; đặc biệt, $A^n$ chính là ma trận khoảng cách của đồ thị đó. Khi cài đặt thực tế, người ta không tính lũy thừa ma trận này một cách trực tiếp (vét cạn), mà sử dụng thuật toán Floyd với độ phức tạp $O(n^3)$.

## Tài liệu tham khảo và chú thích

-   Dummit, D.S. and Foote, R.M. (2004) Abstract Algebra. 3rd Edition, John Wiley & Sons, Inc.
-   [Tropical semiring - Wikipedia](https://en.wikipedia.org/wiki/Tropical_semiring)

[^oi-wiki-not-wikipedia]: Bởi vì [OI Wiki không phải là bách khoa toàn thư](../../intro/what-oi-wiki-is-not.md#oi-wiki-không-phải-là-bách-khoa-toàn-thư).

[^ring-wiki]: [Ring（mathematics）- Wikipedia](https://en.wikipedia.org/wiki/Ring_%28mathematics%29)

[^zero-multiplication]: Cách suy ra đẳng thức này là $0\cdot a+0 = 0\cdot a = (0+0)\cdot a = 0\cdot a + 0\cdot a$; ở đây, dấu bằng thứ nhất và thứ hai là theo định nghĩa phần tử đơn vị phép cộng, dấu bằng thứ ba là tính phân phối, và phép suy ra cuối cùng là luật giản ước của phép cộng. Phép nhân ở phía bên kia chứng minh tương tự.

[^semiring]: Nửa vành (semiring) là cấu trúc thu được khi nới lỏng yêu cầu phép cộng nhất thiết phải tồn tại phần tử nghịch đảo trong định nghĩa của vành có đơn vị, tức là cấu trúc đại số có cấu trúc phép cộng là vị nhóm giao hoán và cấu trúc phép nhân là vị nhóm. Xem thêm thông tin tại [Wikipedia](https://en.wikipedia.org/wiki/Semiring).
