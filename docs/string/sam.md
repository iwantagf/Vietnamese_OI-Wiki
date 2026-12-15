author: GoodCoder666, abc1763613206, ksyx

## Một số ký hiệu

-   $\Sigma$: bảng chữ cái. Kích thước của bảng chữ cái được ký hiệu là $|\Sigma|$.
-   $s$: string. Độ dài string $|s| = n$, đánh số chỉ số bắt đầu từ $0$.
-   $t_0$: trạng thái ban đầu.
-   $\operatorname{endpos}(t)$: tập hợp các vị trí kết thúc của substring $t$ trong string $s$.
-   $\operatorname{link}(v)$: liên kết hậu tố (suffix link) của trạng thái $v$.
-   $\operatorname{len}(v)$: độ dài của substring dài nhất tương ứng với trạng thái $v$.
-   $\operatorname{longest}(v)$: substring dài nhất tương ứng với trạng thái $v$.
-   $\operatorname{minlen}(v)$: độ dài của substring ngắn nhất tương ứng với trạng thái $v$.
-   $\operatorname{shortest}(v)$: substring ngắn nhất tương ứng với trạng thái $v$.

## Tổng quan về Suffix Automaton

**Suffix Automaton** (viết tắt là **SAM**, tiếng Trung: 后缀自动机) là một cấu trúc dữ liệu mạnh mẽ có thể giải quyết nhiều bài toán liên quan đến string.

Ví dụ, các bài toán string dưới đây đều có thể giải quyết trong thời gian tuyến tính bằng SAM:

-   Tìm kiếm tất cả các vị trí xuất hiện của một string trong một string khác;
-   Đếm số lượng substring phân biệt trong một string cho trước.

Về mặt trực quan, SAM của một string có thể được hiểu là dạng nén của **tất cả các substring** của string đó. Một sự thật đáng chú ý là SAM lưu trữ toàn bộ thông tin này dưới dạng nén cực kỳ chặt chẽ. Với một string có độ dài $n$, độ phức tạp không gian của nó chỉ là $O(n)$. Hơn nữa, độ phức tạp thời gian để xây dựng SAM cũng chỉ là $O(n)$. Chính xác hơn, khi $n\ge 3$, một SAM có tối đa $2n-1$ đỉnh (trạng thái) và $3n-4$ cạnh chuyển (transition).

## Định nghĩa

SAM của string $s$ là một [DFA](../misc/fsm.md#ô-tô-mát-hữu-hạn-đơn-định) tối tiểu chấp nhận tất cả các hậu tố của $s$.

Nói cách khác:

-   SAM là một đồ thị có hướng không chu trình (DAG). Các đỉnh được gọi là **trạng thái** (state), các cạnh được gọi là **chuyển trạng thái** (transition) giữa các trạng thái.
-   Đồ thị có một đỉnh nguồn $t_0$, gọi là **trạng thái ban đầu** (initial state), mọi đỉnh khác đều có thể đi tới được từ $t_0$.
-   Mỗi **chuyển trạng thái** đều được gán nhãn bằng một ký tự nào đó. Tất cả các chuyển trạng thái xuất phát từ cùng một đỉnh đều **khác nhau** (về nhãn ký tự).
-   Tồn tại một hoặc nhiều **trạng thái kết thúc** (terminal state). Nếu ta xuất phát từ trạng thái ban đầu $t_0$ và cuối cùng đi tới một trạng thái kết thúc, thì khi nối các nhãn của tất cả các cạnh chuyển trên đường đi lại sẽ chắc chắn thu được một hậu tố của string $s$. Ngược lại, mỗi hậu tố của $s$ đều có thể được tạo thành bởi một đường đi từ $t_0$ đến một trạng thái kết thúc nào đó.
-   Trong tất cả các automaton thỏa mãn các điều kiện trên, SAM có số lượng đỉnh là ít nhất.

Điểm mấu chốt của SAM chính là tính tối tiểu này. Trên thực tế, nếu xây dựng trực tiếp một [Trie](./trie.md) cho tất cả các hậu tố của string $s$ (tức là Suffix Trie), ta cũng thu được một DFA chấp nhận tất cả các hậu tố của $s$. Tuy nhiên, trong trường hợp xấu nhất, automaton thu được theo cách này có tới $\Theta(n^2)$ đỉnh, độ phức tạp không thể chấp nhận được. Từ ví dụ dưới đây có thể thấy, trong DFA thu được bằng cách dựng Trie cho tất cả các hậu tố, rất nhiều đỉnh bị trùng lặp về mặt cấu trúc nên có thể gộp lại. SAM chính là việc gộp đỉnh đến mức triệt để, nhờ đó khống chế quy mô của DFA thu được ở mức $O(n)$. Theo nghĩa này, SAM là phiên bản "nén" của cây Trie chứa toàn bộ hậu tố của string.

### Substring và đường đi { #xâu-con-và-đường-đi }

Tính chất đơn giản nhất và cũng quan trọng nhất của SAM là nó chứa thông tin về tất cả các substring của string $s$. Bất kỳ đường đi nào bắt đầu từ trạng thái ban đầu $t_0$, nếu ta viết ra các nhãn của tất cả các cạnh chuyển trên đường đi đó, đều sẽ tạo thành một **substring** của $s$. Ngược lại, mỗi substring của $s$ đều tương ứng với một đường đi nào đó bắt đầu từ $t_0$.

Để diễn đạt đơn giản, ta nói substring **tương ứng** với đường đi này (đường đi xuất phát từ $t_0$ và nhãn của tất cả các cạnh chuyển trên đó tạo thành substring này). Ngược lại, ta nói bất kỳ đường đi nào cũng **tương ứng** với string được tạo thành bởi các nhãn của nó.

Đường đi tới một trạng thái nào đó có thể không chỉ có một, do đó ta nói một trạng thái tương ứng với một tập hợp các string, trong đó các string lần lượt tương ứng với các đường đi này.

### Ví dụ đơn giản

Dưới đây chúng ta sẽ minh họa Suffix Automaton của một số string đơn giản.

Ta dùng màu xanh lam biểu thị trạng thái ban đầu, và màu xanh lục biểu thị trạng thái kết thúc.

Với string $s=\varepsilon$:

![](./images/SAM/SA.svg)

Với string $s=\texttt{a}$:

![](./images/SAM/SAa.svg)

Với string $s=\texttt{aa}$:

![](./images/SAM/SAaa.svg)

Với string $s=\texttt{ab}$:

![](./images/SAM/SAab.svg)

Với string $s=\texttt{abb}$:

![](./images/SAM/SAabb.svg)

Với string $s=\texttt{abbb}$:

![](./images/SAM/SAabbb.svg)

Trong ví dụ cuối cùng này có thể thấy, nếu dựng trực tiếp Trie của tất cả các hậu tố, đường đi $\texttt{bbb}$ và đường đi $\texttt{abbb}$ lẽ ra phải dẫn đến hai đỉnh khác nhau, nhưng cả hai đỉnh này đều là trạng thái kết thúc, và dù có thêm bất kỳ ký tự nào nữa thì cũng không thể thu được string khớp dài hơn. Điều này chứng tỏ hai đỉnh biểu hiện tính chất giống hệt nhau về mặt chuyển trạng thái của automaton, do đó có thể gộp thành cùng một đỉnh. Như vậy ta thu được SAM như hình vẽ. Phần thảo luận dưới đây sẽ mở rộng ý tưởng gộp đỉnh này ra mọi trường hợp, và chỉ ra rằng chỉ cần gộp đỉnh một cách hợp lý, SAM thu được cuối cùng chỉ có $O(n)$ đỉnh và cạnh chuyển.

## Thuật toán xây dựng với độ phức tạp tuyến tính

Trước khi mô tả thuật toán xây dựng SAM trong thời gian tuyến tính, ta cần đưa vào hai khái niệm rất quan trọng để hiểu quá trình xây dựng, đồng thời chứng minh ngắn gọn các tính chất của chúng. Trong đó, tập vị trí kết thúc $\operatorname{endpos}$ định nghĩa các đỉnh trong SAM (tức là chỉ ra điều kiện cần và đủ để các đỉnh có thể gộp lại), còn liên kết hậu tố $\operatorname{link}$ chính là sự tương ứng tự nhiên trong SAM của [con trỏ thất bại](./ac-automaton.md#con-trỏ-fail) trong AC Automaton.

### Vị trí kết thúc `endpos`

Xét một substring khác rỗng bất kỳ $t$ của string $s$, ta ký hiệu $\operatorname{endpos}(t)$ là tập hợp tất cả các vị trí kết thúc của $t$ trong string $s$ (giả sử các ký tự trong string được đánh số từ $0$). Ví dụ, với string $\texttt{abcbc}$, ta có $\operatorname{endpos}(\texttt{bc})=\{2,4\}$.

Hai substring $t_1$ và $t_2$ có thể có tập vị trí kết thúc hoàn toàn giống nhau: $\operatorname{endpos}(t_1)=\operatorname{endpos}(t_2)$. Điều này định nghĩa một quan hệ tương đương giữa các substring của string $s$. Tất cả các substring khác rỗng của string $s$ có thể được phân chia thành nhiều **lớp tương đương** (equivalence class) dựa theo tập vị trí kết thúc $\operatorname{endpos}$ của chúng.

Một sự thật là mỗi lớp tương đương như vậy tương ứng với một trạng thái của SAM[^state-endpos]. Nói cách khác, hễ hai substring có tập vị trí kết thúc giống nhau thì đường đi của chúng trong SAM sẽ tương ứng với cùng một trạng thái. Hay nói cách khác, mỗi trạng thái không phải trạng thái ban đầu trong SAM đều tương ứng với một hoặc nhiều substring khác rỗng có cùng $\operatorname{endpos}$. Tóm lại, các trạng thái trong SAM chính là toàn bộ các lớp tương đương của các substring khác rỗng, cộng thêm trạng thái ban đầu.

Hãy tạm chấp nhận sự thật này, ta sẽ dựa vào nó để giới thiệu thuật toán xây dựng SAM. Ta cũng sẽ chỉ ra rằng mọi tính chất mà SAM cần thỏa mãn, ngoại trừ tính tối tiểu, đều được thỏa mãn; còn tính tối tiểu có thể được suy ra từ [Định lý Myhill–Nerode](../misc/fsm.md#định-lý-myhillnerode).

Từ giá trị của $\operatorname{endpos}$, ta có thể rút ra một số kết luận quan trọng giải thích mối quan hệ giữa các substring khác nhau cùng tương ứng với một trạng thái.

???+ note "Bổ đề 1"
    Hai substring khác rỗng $u$ và $w$ của string $s$ (giả sử $\left|u\right|\le \left|w\right|$) có $\operatorname{endpos}$ giống nhau khi và chỉ khi mỗi lần string $u$ xuất hiện trong $s$, nó đều tồn tại dưới dạng một hậu tố của $w$.

??? note "Chứng minh"
    Bổ đề hiển nhiên đúng. Nếu $u$ và $w$ có $\operatorname{endpos}$ giống nhau, thì $u$ là một hậu tố của $w$, và trong $s$ nó chỉ xuất hiện dưới dạng hậu tố của $w$. Ngược lại, theo định nghĩa, nếu $u$ là một hậu tố của $w$ và chỉ xuất hiện trong $s$ dưới dạng hậu tố của $w$, thì hai substring này có $\operatorname{endpos}$ giống nhau.

???+ note "Bổ đề 2"
    Xét hai substring khác rỗng $u$ và $w$ (giả sử $\left|u\right|\le \left|w\right|$). Khi đó, hoặc $\operatorname{endpos}(u)\cap \operatorname{endpos}(w)=\varnothing$, hoặc $\operatorname{endpos}(w)\subseteq \operatorname{endpos}(u)$, tùy thuộc vào việc $u$ có phải là một hậu tố của $w$ hay không:
    
    $$
    \begin{cases}
    \operatorname{endpos}(w) \subseteq \operatorname{endpos}(u), & \text{if } u \text{ is a suffix of } w, \\
    \operatorname{endpos}(w) \cap \operatorname{endpos}(u) = \varnothing, & \text{otherwise}.
    \end{cases}
    $$

??? note "Chứng minh"
    Nếu tập hợp $\operatorname{endpos}(u)$ và $\operatorname{endpos}(w)$ có ít nhất một phần tử chung, thì vì hai string $u$ và $w$ kết thúc tại cùng một vị trí nên $u$ là một hậu tố của $w$. Do đó tại mọi vị trí mà $w$ xuất hiện, substring $u$ cũng sẽ xuất hiện. Vậy $\operatorname{endpos}(w)\subseteq \operatorname{endpos}(u)$.

???+ note "Bổ đề 3"
    Xét một lớp tương đương các substring có cùng $\operatorname{endpos}$, sắp xếp tất cả các substring trong lớp theo thứ tự độ dài giảm dần. Khi đó, mỗi substring đều ngắn hơn substring đứng ngay trước nó đúng $1$ ký tự, đồng thời mỗi substring cũng là hậu tố của substring đứng ngay trước nó. Nói cách khác, với hai substring bất kỳ trong cùng một lớp tương đương, string ngắn hơn là hậu tố của string dài hơn, và độ dài các substring trong lớp tương đương đó là liên tiếp, quét hết mọi giá trị nguyên trong một đoạn nào đó.

??? note "Chứng minh"
    Nếu lớp tương đương chỉ chứa một substring, bổ đề hiển nhiên đúng. Bây giờ ta xét lớp tương đương có số phần tử substring lớn hơn $1$.
    
    Theo Bổ đề 1, trong hai string khác nhau có cùng $\operatorname{endpos}$, chắc chắn có một string dài và một string ngắn, và string ngắn hơn luôn là hậu tố thực sự của string dài hơn. Tức là trong lớp tương đương không có hai string nào có cùng độ dài.
    
    Gọi $w$ là string dài nhất trong lớp tương đương, $u$ là string ngắn nhất trong lớp tương đương. Theo Bổ đề 1, string $u$ là hậu tố thực sự của string $w$. Bây giờ xét một hậu tố bất kỳ của $w$ có độ dài nằm trong đoạn $[\left|u\right|,\left|w\right|]$. Dễ thấy hậu tố này cũng nằm trong cùng lớp tương đương, vì hậu tố này trong string $s$ chỉ có thể tồn tại dưới dạng một hậu tố của $w$ (do hậu tố ngắn hơn $u$ chỉ tồn tại trong $s$ dưới dạng hậu tố của $w$). Do đó, theo Bổ đề 1, hậu tố này và string $w$ có $\operatorname{endpos}$ giống nhau.

Tóm gọn trong một câu: các substring tương ứng với cùng một trạng thái có độ dài khác nhau từng đôi một, hơn nữa là một dãy số tự nhiên liên tiếp, trong đó string ngắn hơn luôn là hậu tố của string dài hơn.

### Liên kết hậu tố `link`

Xét một trạng thái $v\neq t_0$ nào đó trong SAM. Ta đã biết trạng thái $v$ tương ứng với lớp tương đương gồm các substring có cùng $\operatorname{endpos}$. Nếu ta định nghĩa $w$ là string dài nhất trong các string này, thì tất cả các string khác đều là hậu tố của $w$.

Ta cũng biết một số hậu tố đầu tiên của string $w$ (xét theo thứ tự độ dài giảm dần) đều thuộc lớp tương đương này, và các hậu tố còn lại (có ít nhất một hậu tố — hậu tố rỗng) nằm ở các lớp tương đương khác. Ta gọi $t$ là hậu tố dài nhất trong số các hậu tố còn lại đó, rồi nối liên kết hậu tố của $v$ tới trạng thái tương ứng với lớp tương đương chứa $t$.

Nói cách khác, **liên kết hậu tố** $\operatorname{link}(v)$ của $v$ nối tới trạng thái tương ứng với hậu tố dài nhất của $w$ có tập $\operatorname{endpos}$ khác với $w$, cũng là hậu tố dài nhất của $w$ có số lần xuất hiện trong $s$ nhiều hơn $w$.

Để thuận tiện cho việc thảo luận, ta quy ước lớp tương đương tương ứng với trạng thái ban đầu $t_0$ chỉ chứa duy nhất string rỗng, và $\operatorname{endpos}(t_0)=\{-1,0,\ldots,\left|s\right|-1\}$.

???+ note "Bổ đề 4"
    Tất cả các liên kết hậu tố tạo thành một cây có gốc là $t_0$.

??? note "Chứng minh"
    Xét trạng thái bất kỳ $v\neq t_0$, trạng thái mà liên kết hậu tố $\operatorname{link}(v)$ nối tới tương ứng với các string ngắn hơn nghiêm ngặt (theo định nghĩa liên kết hậu tố và Bổ đề 3). Do đó, khi di chuyển dọc theo các liên kết hậu tố, ta luôn đi tới trạng thái ban đầu $t_0$ tương ứng với string rỗng.

???+ note "Bổ đề 5"
    Cây được xây dựng bằng cách lấy các tập $\operatorname{endpos}$ làm đỉnh và quan hệ bao hàm tập hợp làm cạnh (tức là tập $\operatorname{endpos}$ của mỗi nút con đều nằm trong tập $\operatorname{endpos}$ của nút cha) trùng với cây được xây dựng thông qua các liên kết hậu tố $\operatorname{link}$.

??? note "Chứng minh"
    Theo Bổ đề 2, các tập $\operatorname{endpos}$ của một SAM bất kỳ tạo thành một cây (vì hai tập hợp bất kỳ hoặc hoàn toàn không giao nhau, hoặc một tập là tập con của tập kia).
    
    Bây giờ ta xét trạng thái bất kỳ $v\neq t_0$ và liên kết hậu tố $\operatorname{link}(v)$. Từ định nghĩa liên kết hậu tố và Bổ đề 2, ta có thể suy ra
    
    $$
    \operatorname{endpos}(v)\subsetneq \operatorname{endpos}(\operatorname{link}(v)).
    $$
    
    Chú ý ở đây phải là $\subsetneq$ chứ không phải $\subseteq$, bởi vì nếu $\operatorname{endpos}(v)=\operatorname{endpos}(\operatorname{link}(v))$ thì $v$ và $\operatorname{link}(v)$ đã phải được gộp thành một đỉnh.
    
    Hơn nữa, $\operatorname{endpos}(\operatorname{link}(v))$ chính là tập $\operatorname{endpos}$ nhỏ nhất chứa thực sự $\operatorname{endpos}(v)$.

Kết hợp các bổ đề trên, ta có: cây tạo bởi các liên kết hậu tố về bản chất chính là một cây tạo bởi các tập $\operatorname{endpos}$.

Dưới đây là một **ví dụ** về cây liên kết hậu tố sinh ra khi xây dựng SAM cho string $\texttt{abcbc}$, các đỉnh được đánh dấu bằng substring dài nhất trong lớp tương đương tương ứng.

![](./images/SAM/SA_suffix_links.svg)

Kết hợp với hình minh họa, nếu có thể hình thành một số nhận thức trực quan về Suffix Automaton, điều đó sẽ rất hữu ích cho việc hiểu thuật toán xây dựng và các ứng dụng ở phần sau.

???+ example "Giải thích minh họa"
    -   Trên SAM tồn tại một đường đi dài nhất có nhãn chính xác là bản thân string $\texttt{abcbc}$. Đường đi này bắt đầu từ trạng thái ban đầu, mỗi trạng thái đi qua đều tương ứng với một tiền tố của string $\texttt{abcbc}$ ($\varepsilon,\texttt{a},\texttt{ab},\texttt{abc},\texttt{abcb},\texttt{abcbc}$). Những trạng thái này rất quan trọng trong phần [ứng dụng](#cây-liên-kết-hậu-tố) sau này.
    -   Cây liên kết hậu tố có thể được xem như thu được bằng cách "nén" các đường đi từ những "trạng thái tiền tố" này dọc theo liên kết hậu tố về tới nút gốc (tức là trạng thái ban đầu).
    
        -   Dọc theo mỗi đường đi, các tập hợp string tương ứng với các đỉnh tạo thành một phân hoạch của tất cả các hậu tố của tiền tố tương ứng. Ví dụ, đường đi từ trạng thái được đánh dấu là $\texttt{abcbc}$ dọc theo liên kết hậu tố về nút gốc là $\texttt{abcbc}\rightarrow\texttt{bc}\rightarrow\varepsilon$. Trong đó, đỉnh $\texttt{abcbc}$ thực chất tương ứng với tập string $\{\texttt{abcbc},\texttt{bcbc},\texttt{cbc}\}$, đỉnh $\texttt{bc}$ thực chất tương ứng với tập string $\{\texttt{bc},\texttt{c}\}$, và đỉnh $\varepsilon$ tương ứng với string rỗng.
        -   Các đường đi khác nhau có thể dùng chung một đỉnh, đây là lý do có sự "nén". Ví dụ, đường đi $\texttt{abc}\rightarrow\texttt{bc}\rightarrow\varepsilon$ và đường đi $\texttt{abcbc}\rightarrow\texttt{bc}\rightarrow\varepsilon$ dùng chung đỉnh $\texttt{bc}$. Đó là vì $\operatorname{endpos}(\texttt{bc})=\{2,4\}$, trong khi string $\texttt{bc}$ kết thúc ở vị trí $2$ có ký tự liền trước là $\texttt{a}$ còn string $\texttt{bc}$ kết thúc ở vị trí $4$ có ký tự liền trước là $\texttt{c}$; do đó, khi thêm ký tự vào phía trước (tức là đi ngược lại liên kết hậu tố), tập vị trí kết thúc (tức là trạng thái) sẽ bị tách ra.
        -   Cây liên kết hậu tố chỉ cần "nén" hợp lý các đường đi hậu tố này lại với nhau là đủ, mà không cần quan tâm đến các đỉnh khác. Đó là bởi vì mọi substring đều là hậu tố của một tiền tố nào đó, nên chắc chắn xuất hiện trên một đường đi như vậy. Thuật toán xây dựng ở phần sau về bản chất chính là thêm từng ký tự một, và với mỗi tiền tố mới được thêm vào, xây dựng một đường đi hậu tố như vậy rồi "nén" nó một cách hợp lý vào các đường đi đã có trước đó (tức là không tạo trùng lặp các trạng thái và chuyển trạng thái đã tồn tại).
        -   Các trạng thái kết thúc chính là tất cả các đỉnh nằm trên đường đi hậu tố chứa bản thân string $\texttt{abcbc}$.
    -   Các chuyển trạng thái đi tới cùng một trạng thái chắc chắn có cùng nhãn, hơn nữa các điểm xuất phát của những chuyển trạng thái này nhất định nằm trên một đường đi (liên tiếp) nào đó trên cây liên kết hậu tố. Chẳng hạn, có hai trạng thái chuyển tới trạng thái $\texttt{abcb}$ là: $\texttt{abc}$ và $\texttt{bc}$. Chúng nằm trên đường đi $\texttt{abc}\rightarrow\texttt{bc}$ của cây liên kết hậu tố. Chú ý rằng chúng lần lượt tương ứng với tập string $\{\texttt{abc}\}$ và $\{\texttt{bc},\texttt{c}\}$; khi thêm ký tự $\texttt{b}$ vào sau các string này, ta thu được tập string $\{\texttt{abcb},\texttt{bcb},\texttt{cb}\}$ tương ứng với trạng thái $\texttt{abcb}$.
    
        -   Sau khi thêm ký tự, các trạng thái khác nhau có thể chuyển tới cùng một trạng thái, là vì sau khi thêm ký tự vào cuối, số vị trí xuất hiện chỉ có thể giảm đi, khiến các tập vị trí kết thúc vốn khác nhau có thể trở nên giống nhau.
    -   Trên cây liên kết hậu tố, tập $\operatorname{endpos}$ của mỗi đỉnh đều là hợp các tập $\operatorname{endpos}$ của các nút con của nó, cộng thêm tối đa một vị trí nữa. Hơn nữa, vị trí mới này tồn tại khi và chỉ khi đỉnh đó tương ứng chính xác với tiền tố của string ban đầu kết thúc tại vị trí đó. Vì trong hình minh họa, các đỉnh không phải gốc và không phải lá của cây liên kết hậu tố đều không tương ứng với tiền tố nào của string $\texttt{abcbc}$, nên không tồn tại trường hợp đó.

Trong Suffix Automaton lưu trữ thông tin của toàn bộ các substring của string. Điều này có thể được hiểu dưới hai góc độ:

-   Bản thân SAM có thể xem là phiên bản nén của Trie chứa toàn bộ các hậu tố của string. Do đó, nó lưu trữ thông tin về tất cả các tiền tố của toàn bộ các hậu tố của string, tức là tương đương với việc lưu trữ thông tin về toàn bộ các substring của string.
-   Cây liên kết hậu tố của SAM có thể xem là phiên bản nén của các đường đi hậu tố của toàn bộ các tiền tố của string. Do đó, nó lưu trữ thông tin về tất cả các hậu tố của toàn bộ các tiền tố của string, điều này cũng tương đương với việc lưu trữ thông tin về toàn bộ các substring của string.

Cả hai góc độ suy nghĩ này đều hữu ích khi xử lý các bài toán khác nhau.

### Tóm tắt

Trước khi đi sâu vào bản thân thuật toán, ta tóm tắt lại các nội dung trước đó và đưa vào một số ký hiệu phụ trợ.

-   Các substring của $s$ có thể được phân chia thành nhiều lớp tương đương dựa theo tập vị trí kết thúc $\operatorname{endpos}$ của chúng;

-   SAM bao gồm trạng thái ban đầu $t_0$ và các trạng thái tương ứng với mỗi lớp tương đương $\operatorname{endpos}$ (của các substring khác rỗng);

-   Mỗi trạng thái $v$ khớp với một hoặc nhiều substring. Ta ký hiệu $\operatorname{longest}(v)$ là string dài nhất trong đó, ký hiệu $\operatorname{len}(v)$ là độ dài của nó. Tương tự, ký hiệu $\operatorname{shortest}(v)$ là substring ngắn nhất, độ dài của nó là $\operatorname{minlen}(v)$. Khi đó tất cả các string tương ứng với trạng thái này đều là các hậu tố khác nhau của string $\operatorname{longest}(v)$, và độ dài của tất cả các string quét đúng mọi số nguyên trong đoạn $[\operatorname{minlen}(v),\operatorname{len}(v)]$.

-   Với mọi trạng thái $v\neq t_0$, định nghĩa liên kết hậu tố là một cạnh nối tới trạng thái tương ứng với hậu tố có độ dài $\operatorname{minlen}(v)-1$ của string $\operatorname{longest}(v)$. Tất cả các liên kết hậu tố tạo thành một cây có gốc là $t_0$. Cây này cũng biểu diễn quan hệ bao hàm giữa các tập $\operatorname{endpos}$.

-   Với mọi trạng thái $v\neq t_0$, có thể biểu diễn $\operatorname{minlen}(v)$ thông qua liên kết hậu tố $\operatorname{link}(v)$:

    $$
    \operatorname{minlen}(v)=\operatorname{len}(\operatorname{link}(v))+1.
    $$

-   Nếu ta bắt đầu từ một trạng thái $v_0$ bất kỳ và đi dọc theo các liên kết hậu tố, ta luôn tới được trạng thái ban đầu $t_0$. Trong trường hợp này ta thu được một dãy các đoạn $[\operatorname{minlen}(v_i),\operatorname{len}(v_i)]$ rời nhau từng đôi một, và hợp của chúng tạo thành đoạn liên tiếp $[0,\operatorname{len}(v_0)]$.

### Thuật toán

Bây giờ ta có thể thảo luận thuật toán xây dựng SAM. Thuật toán này là thuật toán **trực tuyến** (online), ta có thể thêm lần lượt từng ký tự trong string và cập nhật SAM tương ứng ở mỗi bước.

Trước khi thảo luận cài đặt chi tiết, trước tiên hãy cảm nhận sơ bộ qua hình vẽ những thay đổi có thể xảy ra với SAM khi thêm một ký tự mới $c$.

???+ note "Hiểu đơn giản quá trình xây dựng tăng dần"
    Trên cơ sở SAM của string $s$, ta có thể xây dựng SAM của string $s+c$. Theo giải thích ở phần trước về hình minh họa, ta chỉ cần xây dựng đường đi hậu tố cho tiền tố mới được thêm vào (tức là $s+c$), rồi nén vào các đường đi hiện có là được. Hơn nữa, theo mô tả ở trên, các đỉnh trên đường đi hậu tố mới chắc chắn đều có thể chuyển tới từ các đỉnh trên đường đi hậu tố của string $s$ ban đầu thông qua ký tự $c$.
    
    Trước hết, hãy xem xét trước khi thêm ký tự mới $c$, đường đi hậu tố của string $s$ ban đầu có thể có dạng như thế nào, và sẽ chuyển trạng thái qua ký tự $c$ ra sao. Trường hợp tổng quát nhất được minh họa như hình dưới đây:
    
    ![](./images/SAM/sam-suffix-path-1.svg)
    
    Trong hình, đường đi hậu tố của string $s$ ban đầu là $p_0\rightarrow p_1\rightarrow\cdots\rightarrow p_6\rightarrow t_0$, các liên kết hậu tố được biểu diễn bằng mũi tên màu đỏ. Trong đó một số đỉnh (tức là $p_2\sim p_6$) đã tồn tại chuyển trạng thái qua ký tự $c$; vì việc thêm cùng một ký tự vào các string hậu tố liên tiếp cũng sẽ thu được các hậu tố liên tiếp, nên các điểm đích của những chuyển trạng thái này tạo thành một dãy đường đi hậu tố khác là $q_1\rightarrow q_2\rightarrow q_3\rightarrow t_0$. Lúc này, có hai quan sát:
    
    -   Trên đường đi hậu tố của string $s$ ban đầu, những đỉnh không có chuyển trạng thái qua $c$ chắc chắn là một vài đỉnh đầu tiên. Chỉ cần bắt đầu từ một đỉnh nào đó ($p_2$ trong hình) có tồn tại chuyển trạng thái qua $c$, thì các đỉnh đi qua tiếp theo cũng chắc chắn tồn tại chuyển trạng thái qua $c$.
    
        **Giải thích**: Đặt $s_2=\operatorname{longest}(p_2)$, khi đó tất cả các đỉnh đi qua sau đó đều tương ứng với các hậu tố của $s_2$, do đó nếu $s_2+c$ cũng xuất hiện trong $s$, thì kết quả của việc lấy hậu tố của $s_2$ cộng thêm $c$ cũng chắc chắn xuất hiện trong $s$, vì vậy các đỉnh này đều có chuyển trạng thái qua $c$.
    -   Mặc dù các đỉnh có thể đi tới đỉnh $q_i$ qua ký tự $c$ chắc chắn là một đoạn liên tiếp trên cây liên kết hậu tố, nhưng đoạn liên tiếp này chưa chắc đã nằm hoàn toàn trên đường đi hậu tố từ $p_0$ về gốc. Cụ thể hơn, chỉ có vài đỉnh đầu tiên trong đoạn liên tiếp tương ứng với đỉnh đầu tiên $q_1$ **có thể** không nằm trên đường đi hậu tố này. Ví dụ trong hình, đỉnh $q_1$ tương ứng với các đỉnh $p_1'\rightarrow p_2\rightarrow p_3$, trong đó $p_1'$ không nằm trên đường đi hậu tố của $p_0$.
    
        **Giải thích**: Đặt $s_2=\operatorname{longest}(p_2)$, thì $s_2+c$ tương ứng với $q_1$, nhưng trong hình rõ ràng có $s_2+c\neq\operatorname{longest}(q_1)$, vì vế sau là $\operatorname{longest}(p'_1)+c$. Điều này cho thấy một phần các string tương ứng với $q_1$ không thể chuyển tới từ $s_2$ và các hậu tố của nó. Ngược lại, các string trong $q_2$ chắc chắn là hậu tố của $s_2+c$, do đó sau khi xóa $c$ ở cuối đi thì chắc chắn là hậu tố của $s_2$. Nói cách khác, các đỉnh chuyển qua $c$ tới $q_2$ chắc chắn nằm trên đường đi hậu tố bắt đầu từ $p_2$. Đây cũng là lý do tại sao chỉ có một phần các đỉnh trong đoạn liên tiếp tương ứng với $q_1$ ban đầu có thể không nằm trên đường đi hậu tố của $p_0$.
    
    Đối với hình minh họa này, nếu muốn thêm một ký tự $c$ vào cuối string $s$ ban đầu và xây dựng đường đi hậu tố tương ứng, điều gì sẽ xảy ra? Câu trả lời như hình dưới đây:
    
    ![](./images/SAM/sam-suffix-path-2.svg)
    
    Vì đỉnh $q_0$ được chuyển tới từ đỉnh $p_0$ tương ứng với string $s$ ban đầu qua ký tự $c$, nên nó tương ứng với string mới $s+c$. Do đó, đường đi hậu tố $q_0\rightarrow q_1''\rightarrow q_2\rightarrow q_3\rightarrow t_0$ của nó chính là đường đi hậu tố mới được thêm vào. Nếu các đỉnh $p_i$ trên đường đi hậu tố ban đầu vốn đã có chuyển trạng thái qua $c$, thì đường đi hậu tố mới cũng chắc chắn sẽ đi qua các đỉnh mà những chuyển trạng thái này dẫn tới, nên có thể tái sử dụng trực tiếp các đỉnh cũ. Trên đường đi hậu tố mới có duy nhất một đỉnh được tạo mới hoàn toàn là $q_0$, dùng để tiếp nhận các chuyển trạng thái từ những đỉnh đầu tiên trên đường đi hậu tố cũ mà chưa có chuyển trạng thái qua $c$.
    
    Ngoài những sự thật hiển nhiên này, còn có thể nhận thấy đỉnh $q_1$ ban đầu cũng đã trải qua một lần sao chép, hay nói cách khác là tách thành hai đỉnh $q'_1\rightarrow q_1''$. Đó là vì đường đi hậu tố mới chỉ trùng một phần với đường đi hiện có: trong các string tương ứng với đỉnh $q_1$ ban đầu, chỉ có những string ngắn hơn (tức là những string mà đỉnh $p_2$ và $p_3$ có thể chuyển tới) mới xuất hiện trên đường đi hậu tố mới, còn những string dài hơn (tức là những string mà đỉnh $p_1'$ có thể chuyển tới) sẽ không xuất hiện trên đường đi hậu tố mới. Do đó đường đi hậu tố mới chỉ có thể đi qua một phần của đỉnh $q_1$, buộc $q_1$ phải tách thành hai đỉnh để biểu diễn trường hợp này. Tương tự, như đã giải thích ở trên, các đỉnh $q_2$ và $q_3$ sau $q_1$ đều không thể chuyển tới từ các đỉnh không nằm trên đường đi hậu tố của $p_0$, nên tất cả các string tương ứng với những đỉnh này đều sẽ xuất hiện trên đường đi hậu tố mới, vì vậy không cần phải tách nữa.
    
    Xét từ ý nghĩa mà mỗi trạng thái trong SAM đại diện, mỗi trạng thái là một tập $\operatorname{endpos}$. Giả sử khi kéo dài string, vị trí kết thúc mới thêm là $i$, thì đỉnh mới $q_0$ chính là tập vị trí kết thúc $\{i\}$, còn hai đỉnh được tách ra là $q_1'$ và $q_1''$ lần lượt tương ứng với tập $\operatorname{endpos}(q_1)$ và $\operatorname{endpos}(q_1)\cup\{i\}$; các đỉnh $q_2$ và $q_3$ phía sau thực chất đều đã được thêm $i$ vào tập vị trí kết thúc vốn có của chúng. Nói cách khác, mặc dù $q_2$ và $q_3$ cùng các chuyển trạng thái liên quan không thay đổi, nhưng tập $\operatorname{endpos}$ tương ứng với chúng thực sự đã mở rộng.
    
    Trên đây là minh họa cho trường hợp phức tạp nhất, tổng quát nhất (tức **Trường hợp 3** ở phần dưới). Trong thực tế, có thể không tồn tại đỉnh $p'_1$, do đó cũng không cần tách (tức **Trường hợp 2** ở phần dưới). Để kiểm tra trường hợp này, chỉ cần kiểm tra $\operatorname{longest}(q_1)=\operatorname{longest}(p_2)+c$, tức là $\operatorname{len}(q_1)=\operatorname{len}(p_2)+1$. Cũng có thể tất cả các đỉnh trên đường đi hậu tố của $p_0$ đều không có chuyển trạng thái qua $c$, lúc này chỉ cần tạo mới $q_0$ là xong (tức **Trường hợp 1** ở phần dưới).

Sau khi nắm vững ý tưởng thêm đường đi hậu tố mới, bây giờ ta thảo luận các bước cụ thể của việc xây dựng tăng dần.

#### Quá trình

Để đảm bảo độ phức tạp không gian tuyến tính, ta sẽ chỉ lưu giá trị của $\operatorname{len}$ và $\operatorname{link}$ cùng danh sách chuyển trạng thái của mỗi trạng thái, ta sẽ không đánh dấu các trạng thái kết thúc (tuy nhiên lát nữa ta sẽ chỉ ra cách gán các dấu này sau khi xây dựng xong SAM).

Ban đầu SAM chỉ chứa một trạng thái $t_0$, được đánh số là $0$ (các trạng thái khác được đánh số $1,2,\ldots$). Để thuận tiện, với trạng thái $t_0$ ta quy định $\operatorname{len}(t_0)=0$, $\operatorname{link}(t_0)=-1$ ($-1$ biểu thị trạng thái ảo).

Bây giờ, ta chỉ cần cài đặt quá trình thêm một ký tự $c$ vào string hiện tại. Quy trình thuật toán như sau:

???+ note "Quá trình xây dựng tăng dần SAM"
    -   Gọi $\textit{last}$ là trạng thái tương ứng với toàn bộ string trước khi thêm ký tự $c$ (ban đầu ta đặt $\textit{last}=0$, và ở bước cuối cùng của thuật toán ta cập nhật $\textit{last}$).
    -   Tạo một trạng thái mới $\textit{cur}$, và gán $\operatorname{len}(\textit{cur})$ bằng $\operatorname{len}(\textit{last})+1$; lúc này giá trị của $\operatorname{link}(\textit{cur})$ vẫn chưa xác định.
    -   Tiếp theo, bắt đầu từ trạng thái $\textit{last}$, nếu trạng thái hiện tại chưa có chuyển trạng thái mang nhãn ký tự $c$, ta thêm một chuyển trạng thái qua ký tự $c$ tới trạng thái $\textit{cur}$, và di chuyển trạng thái hiện tại dọc theo liên kết hậu tố. Nếu trong quá trình đó gặp một trạng thái nào đó đã tồn tại chuyển trạng thái qua ký tự $c$, ta dừng lại và đánh dấu trạng thái này là $p$.
    -   **Trường hợp 1**: Nếu không tìm thấy trạng thái $p$ như vậy, ta đã đi tới trạng thái ảo $-1$; ta gán $\operatorname{link}(\textit{cur})$ bằng $0$, rồi chuyển sang bước cuối cùng.
    -   Giả sử lúc này ta đã tìm thấy một trạng thái $p$ có thể chuyển qua ký tự $c$. Ta đánh dấu trạng thái chuyển tới là $q$. Khi đó, hoặc $\operatorname{len}(p)+1=\operatorname{len}(q)$, hoặc $\operatorname{len}(p)+1<\operatorname{len}(q)$.
    -   **Trường hợp 2**: Nếu $\operatorname{len}(p)+1=\operatorname{len}(q)$, ta chỉ cần gán $\operatorname{link}(\textit{cur})$ bằng $q$, rồi chuyển sang bước cuối cùng.
    -   **Trường hợp 3**: Ngược lại sẽ phức tạp hơn một chút, cần **sao chép** trạng thái $q$: ta tạo một trạng thái mới $\textit{clone}$, sao chép toàn bộ thông tin của $q$ ngoại trừ giá trị $\operatorname{len}$ (bao gồm liên kết hậu tố và các chuyển trạng thái). Ta gán $\operatorname{len}(\textit{clone})$ bằng $\operatorname{len}(p)+1$.
    
        Sau khi sao chép, ta trỏ liên kết hậu tố từ $\textit{cur}$ tới $\textit{clone}$, và cũng trỏ từ $q$ tới $\textit{clone}$.
    
        Cuối cùng ta cần đi ngược lại từ trạng thái $p$ dọc theo các liên kết hậu tố, hễ trạng thái đi qua có tồn tại chuyển trạng thái trỏ tới trạng thái $q$, thì nối lại chuyển trạng thái đó tới trạng thái $\textit{clone}$.
    -   Sau khi xử lý xong ba trường hợp trên, ta đều cần cập nhật giá trị của $\textit{last}$ thành trạng thái $\textit{cur}$.

Nếu ta còn muốn biết những trạng thái nào là **trạng thái kết thúc** và những trạng thái nào không phải, ta có thể tìm tất cả các trạng thái kết thúc sau khi đã xây dựng hoàn chỉnh SAM cho string $s$. Để làm điều này, ta bắt đầu từ trạng thái tương ứng với toàn bộ string (được lưu trong biến $\textit{last}$), duyệt theo các liên kết hậu tố của nó cho tới khi gặp trạng thái ban đầu. Ta đánh dấu tất cả các trạng thái đi qua là trạng thái kết thúc. Dễ hiểu rằng làm như vậy ta sẽ đánh dấu chính xác tất cả các hậu tố của string $s$, và các trạng thái đó đều là trạng thái kết thúc.

Vì ta chỉ tạo một hoặc hai trạng thái mới cho mỗi ký tự của $s$, nên SAM chỉ chứa **số lượng tuyến tính** các trạng thái. Còn việc SAM chỉ có số lượng chuyển trạng thái ở quy mô tuyến tính, cũng như thời gian chạy tổng thể tuyến tính của thuật toán, đều chưa được làm rõ và sẽ được giải thích ở phần sau.

#### Giải thích

Ta giải thích chi tiết từng bước của thuật toán và chứng minh **tính đúng đắn** của nó.

???+ note "Giải thích chi tiết thuật toán"
    -   Nếu một chuyển trạng thái $(p,q)$ thỏa mãn $\operatorname{len}(p)+1=\operatorname{len}(q)$, thì ta gọi chuyển trạng thái này là **liên tiếp** (continuous). Ngược lại, tức là khi $\operatorname{len}(p)+1<\operatorname{len}(q)$, chuyển trạng thái này được gọi là **không liên tiếp** (non-continuous).
    
        Từ mô tả thuật toán có thể thấy, việc xử lý các chuyển trạng thái liên tiếp và không liên tiếp trong thuật toán không giống nhau. Các chuyển trạng thái liên tiếp là cố định, ta sẽ không thay đổi chúng nữa. Trái lại, khi chèn thêm một ký tự mới vào string, các chuyển trạng thái không liên tiếp có thể thay đổi (đầu mút của cạnh chuyển có thể thay đổi).
    -   Để tránh gây nhầm lẫn, ta ký hiệu string trước khi chèn ký tự hiện tại $c$ vào SAM là $s$.
    -   Thuật toán bắt đầu bằng việc tạo một trạng thái mới $\textit{cur}$, tương ứng với toàn bộ string $s+c$. Lý do ta tạo một đỉnh mới rất rõ ràng. Đồng thời ta cũng tạo ra một lớp tương đương mới.
    -   Sau khi tạo trạng thái mới, di chuyển từ trạng thái $\textit{last}$ tương ứng với toàn bộ string $s$ dọc theo liên kết hậu tố. Với mỗi trạng thái đi qua, ta thử thêm một chuyển trạng thái qua ký tự $c$ tới trạng thái mới $\textit{cur}$.
    
        Tuy nhiên ta chỉ có thể thêm các chuyển trạng thái không xung đột với chuyển trạng thái vốn có. Do đó hễ tìm thấy một chuyển trạng thái qua $c$ đã tồn tại, ta bắt buộc phải dừng lại.
    -   Trường hợp đơn giản nhất là ta đi tới trạng thái ảo $-1$, điều này có nghĩa là ta đã thêm chuyển trạng thái qua $c$ cho tất cả các hậu tố của $s$. Điều này cũng có nghĩa là ký tự $c$ chưa từng xuất hiện trong string $s$. Do đó liên kết hậu tố của $\textit{cur}$ là trạng thái $0$.
    -   Ngược lại (tức Trường hợp 2 và Trường hợp 3), ta đã tìm thấy chuyển trạng thái hiện có $(p,q)$. Điều này có nghĩa là ta đang thử thêm vào automaton một string **đã tồn tại** là $x+c$ (trong đó $x=\operatorname{longest}(p)$ là một hậu tố của $s$, và string $x+c$ đã từng xuất hiện như một substring của $s$). Vì ta giả sử việc xây dựng automaton cho string $s$ là đúng, nên ta không nên thêm một chuyển trạng thái mới ở đây.
    
        Tuy nhiên, điểm khó là liên kết hậu tố xuất phát từ trạng thái $\textit{cur}$ nên nối tới trạng thái nào? Ta cần nối liên kết hậu tố tới một trạng thái sao cho string dài nhất tương ứng với nó chính là $x+c$, tức là $\operatorname{len}$ của trạng thái này phải bằng $\operatorname{len}(p)+1$. Tuy nhiên một trạng thái như vậy có thể không tồn tại, tức là $\operatorname{len}(q)>\operatorname{len}(p)+1$. Trong trường hợp này, ta bắt buộc phải tạo ra một trạng thái như vậy bằng cách tách trạng thái $q$.
    -   Tất nhiên, nếu chuyển trạng thái $(p,\,q)$ là liên tiếp, thì $\operatorname{len}(q)=\operatorname{len}(p)+1$. Trong trường hợp này mọi thứ đều rất đơn giản. Ta chỉ cần trỏ liên kết hậu tố của $\textit{cur}$ tới trạng thái $q$.
    -   Ngược lại, chuyển trạng thái là không liên tiếp, tức là $\operatorname{len}(q)>\operatorname{len}(p)+1$, điều này có nghĩa là trạng thái $q$ không chỉ tương ứng với hậu tố $x+c$ có độ dài $\operatorname{len}(p)+1$, mà còn tương ứng với các substring dài hơn của $s$. Ngoài việc tách trạng thái $q$ thành hai trạng thái con, ta không còn cách nào khác, sao cho độ dài của trạng thái con thứ nhất chính là $\operatorname{len}(p)+1$.
    
        Ta tách một trạng thái như thế nào? Ta **sao chép** trạng thái $q$, tạo ra một trạng thái $\textit{clone}$, ta gán $\operatorname{len}(\textit{clone})$ bằng $\operatorname{len}(p)+1$. Vì ta không muốn làm thay đổi các đường đi đi qua $q$, ta sao chép toàn bộ các chuyển trạng thái của $q$ sang $\textit{clone}$. Ta cũng đặt liên kết hậu tố xuất phát từ $\textit{clone}$ là đích đến của liên kết hậu tố của $q$, và đặt liên kết hậu tố của $q$ thành $\textit{clone}$.
    
        Sau khi tách trạng thái, ta đặt liên kết hậu tố xuất phát từ $\textit{cur}$ thành $\textit{clone}$.
    
        Bước cuối cùng ta nối lại một số chuyển trạng thái vốn trỏ tới $q$ sang $\textit{clone}$. Ta cần sửa những chuyển trạng thái nào? Chỉ cần nối lại các chuyển trạng thái tương ứng với mọi hậu tố của string $x+c$ (trong đó $x=\operatorname{longest}(p)$) là đủ. Nói cách khác, ta cần tiếp tục di chuyển dọc theo liên kết hậu tố, từ đỉnh $p$ cho tới trạng thái ảo $-1$, hoặc cho tới khi chuyển trạng thái qua $c$ của trạng thái hiện tại không còn trỏ tới trạng thái $q$.

### Độ phức tạp thời gian tuyến tính

Ta giả sử kích thước bảng chữ cái là **hằng số**, tức là mỗi thao tác tìm kiếm chuyển trạng thái cho một ký tự, thêm chuyển trạng thái, tìm chuyển trạng thái tiếp theo đều có độ phức tạp thời gian là $O(1)$. Nếu lưu các chuyển trạng thái của mỗi đỉnh thành một mảng độ dài $\left|\Sigma\right|$ (để truy vấn nhanh chuyển trạng thái theo nhãn cho trước) và một danh sách động (để duyệt nhanh tất cả các chuyển trạng thái khả dụng), đánh đổi không gian lấy thời gian, thì độ phức tạp thời gian của thuật toán[^time-complexity] là $O(n)$, và độ phức tạp không gian là $O(n\left|\Sigma\right|)$.

??? note "Chứng minh"
    Nếu ta xét từng phần của thuật toán, trong thuật toán có ba chỗ có độ phức tạp thời gian không hiển nhiên là tuyến tính:
    
    -   Chỗ thứ nhất là duyệt qua các liên kết hậu tố của trạng thái $\textit{last}$, thêm chuyển trạng thái qua ký tự $c$.
    -   Chỗ thứ hai là quá trình sao chép các chuyển trạng thái khi trạng thái $q$ được sao chép sang trạng thái mới $\textit{clone}$.
    -   Chỗ thứ ba là quá trình sửa đổi các chuyển trạng thái trỏ tới $q$, nối lại chúng sang $\textit{clone}$.
    
    Ta sử dụng sự thật rằng kích thước của SAM (số trạng thái và số chuyển trạng thái) là **tuyến tính** (chứng minh cho số trạng thái là tuyến tính chính là bản thân thuật toán, còn chứng minh cho số chuyển trạng thái là tuyến tính sẽ được trình bày ngay sau phần cài đặt thuật toán).
    
    Do đó tổng độ phức tạp của **chỗ thứ nhất và chỗ thứ hai** ở trên hiển nhiên là tuyến tính, vì mỗi thao tác tính trung bình khấu hao chỉ thêm một chuyển trạng thái mới cho automaton.
    
    Còn cần ước lượng tổng độ phức tạp cho **chỗ thứ ba**, khi ta nối lại các chuyển trạng thái ban đầu trỏ tới $q$ sang $\textit{clone}$. Ta ký hiệu $v=\operatorname{longest}(p)$, đây là một hậu tố của string $s$. Mỗi lần lặp, độ dài của $v$ đều giảm đi, do đó vị trí bắt đầu của $v$ với tư cách là hậu tố của $s$ chắc chắn dịch chuyển về phía sau. Vì vậy, số lần $p$ di chuyển dọc theo liên kết hậu tố trong vòng lặp không vượt quá khoảng cách mà vị trí bắt đầu của $v$ (với tư cách hậu tố của $s$) dịch chuyển về phía sau. Vì $p$ phải di chuyển về sau ít nhất một lần mới có thể kết thúc vòng lặp, và $p$ ít nhất là kết quả của việc $\textit{last}$ di chuyển dọc theo liên kết hậu tố một lần, nên khi vòng lặp kết thúc, vị trí bắt đầu của $v$ với tư cách là hậu tố của $s$ không nằm trước string $\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{last})))$. Hơn nữa, khi vòng lặp kết thúc, vị trí bắt đầu của string $v$ với tư cách hậu tố của $s$ sẽ chính xác là vị trí bắt đầu của $v+c$ với tư cách hậu tố của $s+c$, mà với tư cách là hậu tố của $s+c$, string $v+c$ chính xác là string $\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{cur})))$. Vì $\textit{cur}$ là giá trị của $\textit{last}$ sau khi cập nhật, nên số lần di chuyển trong vòng lặp sẽ không vượt quá khoảng cách dịch chuyển về phía sau của vị trí bắt đầu của $\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{last})))$ (với tư cách hậu tố của string hiện tại) trước và sau khi cập nhật, cộng thêm một (tức là số lần bắt buộc phải di chuyển để kết thúc vòng lặp).
    
    Vì vị trí của string $\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{last})))$ với tư cách là hậu tố của string hiện tại tăng đơn điệu trong suốt quá trình xây dựng SAM[^monotone-loc], tổng khoảng cách dịch chuyển của nó chắc chắn không vượt quá $n$. Điều này chứng tỏ trong vòng lặp cần sửa các chuyển trạng thái trỏ tới $q$, tổng số lần lặp không vượt quá $2n$. Đây chính là điều ta cần chứng minh.

Tất nhiên, nếu kích thước bảng chữ cái không phải hằng số, mà lại không muốn trả giá bằng không gian $O(n\left|\Sigma\right|)$, thì thời gian của SAM sẽ không còn là tuyến tính. Các chuyển trạng thái xuất phát từ một đỉnh cần được lưu trữ trong cây tìm kiếm cân bằng hỗ trợ truy vấn và chèn nhanh. Do đó nếu ta ký hiệu $\Sigma$ là bảng chữ cái, $\left|\Sigma\right|$ là kích thước bảng chữ cái, thì độ phức tạp thời gian tiệm cận của thuật toán là $O(n\log\left|\Sigma\right|)$, và độ phức tạp không gian là $O(n)$.

### Cài đặt

Trước tiên, ta cài đặt một cấu trúc dữ liệu lưu trữ toàn bộ thông tin của một trạng thái. Nếu cần, bạn có thể thêm vào đây một cờ đánh dấu trạng thái kết thúc, hoặc một số thông tin khác. Ta sẽ dùng một `map` để lưu danh sách các chuyển trạng thái, cho phép ta xử lý toàn bộ string trong tổng độ phức tạp không gian $O(n)$ và độ phức tạp thời gian $O(n\log\left|\Sigma\right|)$. Tất nhiên, khi kích thước bảng chữ cái $\left|\Sigma\right|=K$ là một hằng số nhỏ (ví dụ 26), khai báo `next` thành `int[K]` sẽ thuận tiện hơn.

```cpp
struct state {
  int len, link;
  std::map<char, int> next;
};
```

Bản thân SAM sẽ được lưu trong một mảng các struct `state`. Ta ghi nhận kích thước hiện tại của automaton là `sz` và biến `last` là trạng thái tương ứng với toàn bộ string hiện tại.

```cpp
constexpr int MAXLEN = 100000;
state st[MAXLEN * 2];
int sz, last;
```

Ta định nghĩa một hàm để khởi tạo SAM (tạo một SAM chỉ có trạng thái ban đầu).

```cpp
void sam_init() {
  for (int i = 0; i < sz; i++) st[i].next.clear();
  st[0].len = 0;
  st[0].link = -1;
  sz = 1;
  last = 0;
}
```

Cuối cùng ta đưa ra cài đặt hàm chính: thêm một ký tự vào cuối string hiện tại, và xây dựng automaton tương ứng trên cơ sở trước đó.

???+ note "Cài đặt"
    ```cpp
    void sam_extend(char c) {
      int cur = sz++;
      st[cur].len = st[last].len + 1;
      int p = last;
      while (p != -1 && !st[p].next.count(c)) {
        st[p].next[c] = cur;
        p = st[p].link;
      }
      if (p == -1) {
        st[cur].link = 0;
      } else {
        int q = st[p].next[c];
        if (st[p].len + 1 == st[q].len) {
          st[cur].link = q;
        } else {
          int clone = sz++;
          st[clone].len = st[p].len + 1;
          st[clone].next = st[q].next;
          st[clone].link = st[q].link;
          while (p != -1 && st[p].next[c] == q) {
            st[p].next[c] = clone;
            p = st[p].link;
          }
          st[q].link = st[cur].link = clone;
        }
      }
      last = cur;
    }
    ```

Như đã đề cập trước đó, nếu bạn đánh đổi bộ nhớ lấy thời gian (độ phức tạp không gian là $O(n\left|\Sigma\right|)$, trong đó $\left|\Sigma\right|$ là kích thước bảng chữ cái), bạn có thể xây dựng SAM cho bảng chữ cái kích thước bất kỳ trong thời gian $O(n)$[^time-complexity]. Tuy nhiên làm vậy bạn cần lưu cho mỗi trạng thái một mảng kích thước $\left|\Sigma\right|$ (dùng để tìm nhanh chuyển trạng thái tương ứng theo ký tự) cũng như một danh sách chứa tất cả các chuyển trạng thái khả dụng (dùng để duyệt nhanh tất cả các chuyển trạng thái khả dụng).

## Các tính chất khác

### Số lượng trạng thái

Đối với một string $s$ có độ dài $n$, số lượng trạng thái trong SAM của nó **không vượt quá** $2n-1$ (giả sử $n\ge 2$).

??? note "Chứng minh"
    Bản thân thuật toán có thể chứng minh kết luận này. Ban đầu, automaton chứa một trạng thái; ở lần lặp thứ nhất và thứ hai chỉ tạo ra một đỉnh, trong $n-2$ bước còn lại mỗi bước tạo ra tối đa $2$ trạng thái.
    
    Tuy nhiên ta **không cần dựa vào thuật toán này** cũng có thể **chứng minh** cận trên này. Nếu $s$ chỉ gồm một ký tự duy nhất, thì số trạng thái là $n+1$, kết luận hiển nhiên đúng; dưới đây xét $s$ có ít nhất hai loại ký tự. Ta nhớ lại rằng số trạng thái bằng số lượng các tập $\operatorname{endpos}$ phân biệt. Các tập $\operatorname{endpos}$ này tạo thành một cây (tập $\operatorname{endpos}$ của nút cha chứa tập $\operatorname{endpos}$ của nút con). Xét việc biến đổi nhẹ cái cây này: hễ nó có một nút trong mà chỉ có đúng một nút con (điều này có nghĩa là tập hợp của nút con đó bị thiếu ít nhất một vị trí so với tập hợp của nút cha nó), ta liền tạo ra một tập hợp chứa các vị trí bị thiếu này làm nút con của nó. Cuối cùng ta thu được một cây mà mỗi nút trong đều có số nút con lớn hơn một, và số lượng nút lá không vượt quá $n$. Một cây như vậy có không quá $2n-1$ nút, do đó, số lượng các tập $\operatorname{endpos}$ phân biệt ban đầu cũng không vượt quá $2n-1$.
    
    String $\texttt{abbb} \cdots \texttt{bbb}$ đạt đến cận trên này: từ lần lặp thứ ba trở đi, ở mỗi lần lặp thuật toán đều sẽ tách một trạng thái, cuối cùng sinh ra đúng $2n-1$ trạng thái.

### Số lượng chuyển trạng thái

Đối với một string $s$ có độ dài $n$, số lượng chuyển trạng thái trong SAM của nó **không vượt quá** $3n-4$ (giả sử $n\ge 3$).

??? note "Chứng minh"
    Trước tiên ta ước lượng số lượng các chuyển trạng thái liên tiếp. Xét cây khung trong automaton được tạo bởi các đường đi dài nhất bắt đầu từ trạng thái $t_0$ đến tất cả các trạng thái. Cây khung chỉ chứa các cạnh liên tiếp, do đó số lượng ít hơn số trạng thái, tức là số cạnh không vượt quá $2n-2$.
    
    Bây giờ ta ước lượng số lượng các chuyển trạng thái không liên tiếp. Gọi chuyển trạng thái không liên tiếp hiện tại là $(p,\,q)$, với ký tự là $c$. Ta lấy string tương ứng của nó là $u+c+w$, trong đó string $u$ tương ứng với đường đi dài nhất từ trạng thái ban đầu tới $p$, còn $w$ tương ứng với đường đi dài nhất từ $q$ tới một trạng thái kết thúc bất kỳ. Một mặt, các string có dạng $u+c+w$ tương ứng với mỗi chuyển trạng thái không liên tiếp là khác nhau (vì $u$ chỉ gồm các chuyển trạng thái liên tiếp, nên chuyển trạng thái không liên tiếp đầu tiên đi qua dọc theo $u+c+w$ chính là $(p,\,q)$). Mặt khác, theo định nghĩa trạng thái kết thúc, mỗi string có dạng $u+c+w$ đều là hậu tố của toàn bộ string $s$. Vì $s$ chỉ có $n$ hậu tố khác rỗng, và các string dạng $u+c+w$ đều không bằng $s$ (do đường đi tương ứng với $s$ chỉ chứa các chuyển trạng thái liên tiếp), nên tổng số chuyển trạng thái không liên tiếp không vượt quá $n-1$.
    
    Cộng hai ước lượng trên lại, ta thu được cận trên $3n-3$. Tuy nhiên, số trạng thái tối đa chỉ có thể sinh ra trong trường hợp tương tự như $\texttt{abbb} \cdots \texttt{bbb}$, mà khi đó số lượng chuyển trạng thái hiển nhiên ít hơn $3n-3$.
    
    Do đó ta có thể thu được cận trên chặt hơn cho số lượng chuyển trạng thái của SAM là: $3n-4$. String $\texttt{abbb} \cdots \texttt{bbbc}$ đạt được cận trên này.

### Cây liên kết hậu tố

Mặc dù xây dựng SAM là để lấy thông tin về các trạng thái và chuyển trạng thái của nó, nhưng liên kết hậu tố $\operatorname{link}$ và độ dài substring dài nhất $\operatorname{len}$ tương ứng với trạng thái được ghi lại trong quá trình xây dựng thường còn quan trọng hơn cả các chuyển trạng thái của SAM trong các ứng dụng, thậm chí có thể bỏ qua chuyển trạng thái để sử dụng độc lập.

Khi xây dựng SAM, cần cập nhật giá trị của trạng thái $\textit{last}$. Nó tương ứng với string trước (sau) mỗi lần thêm ký tự, tức là tất cả các tiền tố của toàn bộ string $s$. Ký hiệu trạng thái tương ứng với tiền tố thứ $i$ là $v_i$, như vậy ta thu được tổng cộng $n$ trạng thái $v_0,v_1,\cdots,v_{n-1}$. Ngoài ra, quy ước trạng thái ban đầu $t_0$ là $v_{-1}$, tương ứng với tiền tố rỗng. Tạm gọi các trạng thái này là "nút tiền tố".

Trong Bổ đề 4 đã đề cập rằng tất cả các trạng thái và tất cả các liên kết hậu tố tạo thành một cây có hướng về gốc là $t_0$; cây này còn được gọi là **cây liên kết hậu tố** (suffix link tree, trong cộng đồng OI Trung Quốc thường gọi là **parent tree**). Nó lưu trữ thông tin về tất cả các hậu tố của toàn bộ các tiền tố của string, tức là thông tin của toàn bộ các substring.

Cây liên kết hậu tố có các tính chất sau:

-   String tương ứng với nút tổ tiên luôn là hậu tố của string tương ứng với nút con cháu.
-   Tập $\operatorname{endpos}$ tại mỗi nút chính là tập hợp các chỉ số $i$ của tất cả các "nút tiền tố" $v_i$ nằm trong cây con của nó.
-   Tập $\operatorname{endpos}$ của nút tổ tiên trên cây liên kết hậu tố luôn chứa thực sự tập $\operatorname{endpos}$ của nút con cháu.
-   Giá trị $\operatorname{len}$ tại mỗi nút chính là độ dài của hậu tố chung dài nhất (LCS - Longest Common Suffix) của các tiền tố tương ứng với tất cả các "nút tiền tố" $v_i$ nằm trong cây con của nó.
-   Ngoại trừ nút gốc $t_0$, số lượng substring phân biệt tương ứng với mỗi nút chính bằng giá trị $\operatorname{len}$ của nó trừ đi giá trị $\operatorname{len}$ của nút cha nó, tức là $\operatorname{len}(v)-\operatorname{len}(\operatorname{link}(v))$.

Những tính chất này có rất nhiều ứng dụng. Ví dụ, string tương ứng với hậu tố chung dài nhất của tiền tố thứ $i$ và tiền tố thứ $j$ chính là string dài nhất tương ứng với LCA của $v_i$ và $v_j$.

Cuối cùng, cây liên kết hậu tố được xây dựng cho string $s$ có cấu trúc giống hệt với [Suffix Tree](./suffix-tree.md) được xây dựng cho string đảo ngược $s_R$ của nó. Điểm này thường được dùng để xây dựng Suffix Tree ngoại tuyến (offline).

## Ứng dụng

Dưới đây ta cùng xem một số bài toán có thể giải quyết bằng SAM. Để đơn giản, giả sử kích thước của bảng chữ cái $|\Sigma|$ là hằng số. Điều này cho phép ta coi độ phức tạp của việc thêm một ký tự và duyệt là hằng số.

### Kiểm tra string có xuất hiện hay không { #kiểm-tra-xâu-có-xuất-hiện-hay-không }

???+ example "Bài toán"
    Cho một string văn bản $T$ và nhiều string mẫu $P$, ta cần kiểm tra xem string $P$ có xuất hiện như một substring của $T$ hay không.

??? note "Lời giải"
    Ta xây dựng Suffix Automaton cho string văn bản $T$ trong thời gian $O(\left|T\right|)$. Để kiểm tra string mẫu $P$ có xuất hiện trong $T$ hay không, bắt đầu từ $t_0$, lần lượt đi theo cạnh chuyển ứng với các ký tự của $P$. Nếu tại một điểm nào đó không thể chuyển tiếp được nữa, thì string mẫu $P$ không phải là substring của $T$. Nếu có thể xử lý hết toàn bộ string $P$ theo cách này, thì string mẫu có xuất hiện trong $T$.
    
    Với mỗi string $P$, độ phức tạp thời gian của thuật toán là $O(\left|P\right|)$. Ngoài ra, thuật toán này còn tìm được độ dài tiền tố lớn nhất của string mẫu $P$ xuất hiện trong string văn bản.

### Số lượng substring phân biệt { #số-lượng-xâu-con-phân-biệt }

???+ example "Bài toán"
    Cho một string $S$, tính số lượng các substring phân biệt.

??? note "Lời giải 1"
    Xây dựng Suffix Automaton cho string $S$.
    
    Mỗi substring của $S$ đều tương ứng với một đường đi trong automaton. Do đó số lượng substring phân biệt bằng số lượng đường đi khác rỗng phân biệt bắt đầu từ $t_0$ trong automaton.
    
    Vì SAM là đồ thị có hướng không chu trình (DAG), số lượng đường đi phân biệt có thể được tính bằng Quy hoạch động (DP). Tức là gọi $d_{v}$ là số lượng đường đi bắt đầu từ trạng thái $v$ (bao gồm cả đường đi độ dài bằng không), thì ta có công thức truy hồi sau:
    
    $$
    d_{v}=1+\sum_{w:(v,w,c)\in \text{SAM}}d_{w}
    $$
    
    Tức là $d_{v}$ bằng $1$ cộng với tổng giá trị $d$ của các điểm đích từ mọi chuyển trạng thái của $v$, trong đó $(v,w,c)\in \text{SAM}$ biểu thị trong Suffix Automaton tồn tại chuyển trạng thái từ $v$ qua $c$ tới $w$.
    
    Vậy số lượng substring phân biệt là $d_{t_0}-1$ (vì phải bỏ đi substring rỗng).
    
    Tổng độ phức tạp thời gian là: $O(\left|S\right|)$.

??? note "Lời giải 2"
    Một cách khác là sau khi xây dựng xong Suffix Automaton, sử dụng thông tin của cây liên kết hậu tố thu được. Số lượng substring tương ứng với mỗi nút là $\operatorname{len}(v)-\operatorname{len}(\operatorname{link}(v))$, chỉ cần tính tổng trên tất cả các nút ngoại trừ $t_0$.
    
    Tổng độ phức tạp thời gian vẫn là: $O(\left|S\right|)$.

Bài tập ví dụ: [【Mẫu】Suffix Automaton (Luogu P3804)](https://www.luogu.com.cn/problem/P3804), [SDOI2016 Sinh Thành Ma Chú (LOJ 2033)](https://loj.ac/problem/2033)

### Tổng độ dài của tất cả các substring phân biệt { #tổng-độ-dài-của-tất-cả-các-xâu-con-phân-biệt }

???+ example "Bài toán"
    Cho một string $S$, tính tổng độ dài của tất cả các substring phân biệt.

??? note "Lời giải 1"
    Cách làm bài này tương tự bài trước, chỉ khác là bây giờ ta cần chia làm hai phần để Quy hoạch động (DP): số lượng substring phân biệt $d_{v}$ và tổng độ dài của chúng $ans_{v}$.
    
    Ta đã giới thiệu cách tính $d_{v}$ ở bài trước. Giá trị của $ans_{v}$ có thể tính qua công thức truy hồi sau:
    
    $$
    ans_{v}=\sum_{w:(v,w,c)\in \text{SAM}}(d_{w}+ans_{w})
    $$
    
    Ta lấy đáp án của mỗi đỉnh kề $w$, rồi cộng thêm $d_{w}$ (vì các substring xuất phát từ trạng thái $v$ đều tăng thêm một ký tự).
    
    Độ phức tạp thời gian của thuật toán vẫn là $O(\left|S\right|)$.

??? note "Lời giải 2"
    Tương tự có thể tận dụng thông tin của cây liên kết hậu tố. Tổng độ dài tất cả các hậu tố của substring dài nhất tương ứng với mỗi nút là
    
    $$
    \dfrac{\operatorname{len}(v)\times (\operatorname{len}(v)+1)}{2},
    $$
    
    trừ đi giá trị tương ứng của nút $\operatorname{link}$ của nó chính là đóng góp ròng của nút đó; chỉ cần tính tổng trên tất cả các nút ngoại trừ $t_0$.
    
    Tổng độ phức tạp thời gian vẫn là: $O(\left|S\right|)$.

### Substring nhỏ thứ k theo thứ tự từ điển { #xâu-con-nhỏ-thứ-k-theo-thứ-tự-từ-điển }

???+ example "Bài toán"
    Cho một string $S$. Có nhiều truy vấn, mỗi truy vấn cho một số $K_i$, hỏi substring nhỏ thứ $K_i$ theo thứ tự từ điển trong tất cả các substring phân biệt của $S$.

??? note "Lời giải"
    Ý tưởng giải quyết bài toán này có thể phát triển từ ý tưởng của hai bài toán trước. Substring nhỏ thứ $K_i$ theo thứ tự từ điển tương ứng với đường đi khác rỗng nhỏ thứ $K_i$ theo thứ tự từ điển trong SAM, do đó sau khi tính số đường đi từ mỗi trạng thái, ta có thể dễ dàng tìm thấy đường đi nhỏ thứ $K_i$ bắt đầu từ gốc của SAM.
    
    Độ phức tạp thời gian tiền xử lý là $O(\left|S\right|)$, độ phức tạp cho mỗi truy vấn là $O(\left|ans\right|\cdot\left|\Sigma\right|)$ (trong đó $ans$ là đáp án của truy vấn, $\left|\Sigma\right|$ là kích thước bảng chữ cái).

??? info "Ghi chú thêm"
    Mặc dù bài toán này là bài kinh điển của Suffix Automaton, nhưng trên thực tế vì bài toán liên quan đến thứ tự từ điển nên dùng Suffix Array để làm sẽ thuận tiện nhất.

Bài tập ví dụ: [SPOJ - SUBLEX](https://www.spoj.com/problems/SUBLEX/), [TJOI2015 Huyền Luận (LOJ 2102)](https://loj.ac/problem/2102)

### Dịch vòng nhỏ nhất

???+ example "Bài toán"
    Cho một string $S$. Tìm phép dịch vòng (cyclic shift) nhỏ nhất theo thứ tự từ điển.

??? note "Lời giải"
    Dễ thấy string $S+S$ chứa tất cả các phép dịch vòng của string $S$ dưới dạng substring.
    
    Vì vậy bài toán được đơn giản hóa thành việc tìm đường đi nhỏ nhất có độ dài $\left|S\right|$ trên Suffix Automaton tương ứng với $S+S$, điều này có thể thực hiện bằng cách tầm thường: ta bắt đầu từ trạng thái ban đầu, tham lam đi theo ký tự nhỏ nhất là được.
    
    Tổng độ phức tạp thời gian là $O(\left|S\right|)$.

### Số lần xuất hiện

???+ example "Bài toán"
    Cho một string văn bản $T$, có nhiều truy vấn, mỗi truy vấn cho một string mẫu $P$, trả lời xem string mẫu $P$ xuất hiện bao nhiêu lần dưới dạng substring trong string $T$.

??? note "Lời giải 1"
    Tận dụng thông tin của cây liên kết hậu tố, thực hiện DFS là có thể tiền xử lý kích thước tập $\operatorname{endpos}$ của mỗi nút.
    
    Kích thước tập hợp ban đầu của tất cả các "nút tiền tố" là $1$, kích thước tập hợp ban đầu của các nút không phải "nút tiền tố" là $0$. Sau đó, khi quay lui từ dưới lên trên dọc theo liên kết hậu tố, kích thước tập hợp của mỗi nút cha đều cộng thêm kích thước tập hợp của tất cả các nút con của nó (đừng bỏ sót giá trị ban đầu của bản thân nút cha). Giá trị thu được tại mỗi nút theo cách này chính là kích thước tập $\operatorname{endpos}$ của nút đó. Lý do kích thước tập hợp của các nút con khác nhau có thể cộng trực tiếp là vì cùng một $v_i$ chỉ có thể xuất hiện trong một cây con duy nhất, do đó khi cộng sẽ không bị trùng lặp.
    
    Khi truy vấn, tìm kiếm nút tương ứng với string mẫu $P$ trên automaton; nếu tồn tại, đáp án chính là kích thước tập $\operatorname{endpos}$ của nút đó; nếu không tồn tại, đáp án là $0$.
    
    Độ phức tạp thời gian tiền xử lý là $O(|T|)$. Độ phức tạp thời gian cho mỗi truy vấn là $O(|P|)$.

??? note "Lời giải 2"
    Xây dựng Suffix Automaton cho string văn bản $T$.
    
    Tiếp theo thực hiện tiền xử lý: với mỗi trạng thái $v$ trong automaton, tiền xử lý $cnt_{v}$ sao cho nó bằng kích thước của tập $\operatorname{endpos}(v)$. Thực chất, tất cả các substring tương ứng với cùng một trạng thái $v$ có số lần xuất hiện trong string văn bản $T$ giống nhau, điều này tương đương với số lượng vị trí trong tập $\operatorname{endpos}$.
    
    Tuy nhiên ta không thể xây dựng tường minh tập $\operatorname{endpos}$, do đó ta chỉ xét kích thước $cnt$ của chúng.
    
    Để tính các giá trị này, thao tác theo các bước sau. Với mỗi trạng thái, nếu nó không phải được tạo ra qua việc sao chép (và không phải trạng thái ban đầu $t_0$), ta khởi tạo $cnt$ của nó bằng 1. Sau đó duyệt tất cả các trạng thái theo thứ tự độ dài $\operatorname{len}$ giảm dần, và cộng giá trị $cnt_{v}$ hiện tại vào trạng thái mà liên kết hậu tố trỏ tới, tức là:
    
    $$
    cnt_{\operatorname{link}(v)}+=cnt_{v}
    $$
    
    Làm như vậy đáp án của mỗi trạng thái đều chính xác.
    
    Tại sao cách này lại đúng? Các trạng thái không thu được qua việc sao chép (ngoại trừ $t_0$) có đúng $\left|T\right|$ trạng thái, và $i$ trạng thái đầu tiên trong số chúng được sinh ra khi ta chèn $i$ ký tự đầu tiên, mỗi trạng thái tương ứng với một vị trí kết thúc. Do đó ban đầu ta gán giá trị $cnt$ của các trạng thái này bằng $1$, giá trị $cnt$ của các trạng thái khác bằng $0$.
    
    Tiếp theo với mỗi $v$ ta thực hiện thao tác sau: $cnt_{\operatorname{link}(v)}+=cnt_{v}$. Ý nghĩa đằng sau nó là: nếu string tương ứng với trạng thái $v$ xuất hiện $cnt_{v}$ lần, thì mọi hậu tố của nó cũng kết thúc tại chính những vị trí giống hệt như vậy, tức là cũng xuất hiện $cnt_{v}$ lần.
    
    Tại sao trong quá trình này ta không bị đếm trùng (tức là đếm một số vị trí hai lần)? Bởi vì ta chỉ cộng các vị trí của một trạng thái vào **một** trạng thái khác duy nhất, nên một trạng thái không thể đưa các vị trí của nó trỏ trùng lặp tới một trạng thái khác theo hai cách khác nhau.
    
    Do đó, ta có thể tính được giá trị $cnt$ của tất cả các trạng thái trong thời gian $O(\left|T\right|)$.
    
    Cuối cùng để trả lời truy vấn chỉ cần tra cứu giá trị $cnt_{t}$, trong đó $t$ là trạng thái tương ứng với string mẫu; nếu string mẫu không tồn tại thì đáp án là $0$. Độ phức tạp thời gian cho mỗi truy vấn là $O(\left|P\right|)$.

### Vị trí xuất hiện đầu tiên

???+ example "Bài toán"
    Cho một string văn bản $T$, nhiều truy vấn. Mỗi truy vấn hỏi vị trí xuất hiện đầu tiên của string $P$ trong string $T$ (vị trí bắt đầu của $P$).

??? note "Lời giải 1"
    Tận dụng thông tin của cây liên kết hậu tố, thực hiện DFS là có thể tiền xử lý giá trị nhỏ nhất trong tập $\operatorname{endpos}$ của mỗi nút.
    
    Giá trị ban đầu của tất cả các "nút tiền tố" $v_i$ là $i$, giá trị ban đầu của các nút không phải "nút tiền tố" là $\infty$. Sau đó, khi quay lui từ dưới lên trên dọc theo liên kết hậu tố, giá trị của mỗi nút cha đều so sánh với giá trị của tất cả các nút con của nó và lấy giá trị nhỏ nhất (đừng bỏ sót giá trị ban đầu của bản thân nút cha). Giá trị thu được tại mỗi nút theo cách này chính là giá trị nhỏ nhất trong tập $\operatorname{endpos}$ của nút đó.
    
    Khi truy vấn, tìm kiếm nút tương ứng với string mẫu $P$ trên automaton; nếu tồn tại, đáp án chính là giá trị của nút đó trừ đi $|P|-1$; nếu không tồn tại, đáp án không tồn tại.
    
    Độ phức tạp thời gian tiền xử lý là $O(|T|)$. Độ phức tạp thời gian cho mỗi truy vấn là $O(|P|)$.

??? note "Lời giải 2"
    Ta xây dựng một Suffix Automaton. Ta tiền xử lý vị trí $\operatorname{firstpos}$ cho tất cả các trạng thái trong SAM. Tức là với mỗi trạng thái $v$ ta muốn tìm vị trí kết thúc của lần xuất hiện đầu tiên của trạng thái này là $\operatorname{firstpos}[v]$. Nói cách khác, ta muốn tìm trước phần tử nhỏ nhất trong mỗi tập $\operatorname{endpos}$ (hiển nhiên ta không thể duy trì tường minh tất cả các tập $\operatorname{endpos}$).
    
    Để duy trì các vị trí $\operatorname{firstpos}$ này, ta mở rộng hàm `sam_extend()`. Khi tạo trạng thái mới $\textit{cur}$, ta gán:
    
    $$
    \operatorname{firstpos}(\textit{cur})=\operatorname{len}(\textit{cur})-1.
    $$
    
    Khi ta sao chép đỉnh $q$ sang $\textit{clone}$, ta gán:
    
    $$
    \operatorname{firstpos}(\textit{clone})=\operatorname{firstpos}(q).
    $$
    
    (Vì lựa chọn duy nhất khác của giá trị là $\operatorname{firstpos}(\textit{cur})$ rõ ràng quá lớn).
    
    Khi đó đáp án của truy vấn chính là $\operatorname{firstpos}(t)-\left|P\right|+1$, trong đó $t$ là trạng thái tương ứng với string $P$. Mỗi truy vấn chỉ tốn thời gian $O(\left|P\right|)$.

### Tất cả các vị trí xuất hiện

???+ example "Bài toán"
    Bài toán giống như trên, lần này cần truy vấn tất cả các vị trí mà string mẫu $P$ xuất hiện trong string văn bản $T$.

??? note "Lời giải 1"
    Sau khi tìm được nút tương ứng với string mẫu $P$, tận dụng thông tin của cây liên kết hậu tố, duyệt cây con, hễ phát hiện "nút tiền tố" thì xuất ra.
    
    Độ phức tạp cho mỗi truy vấn là $O(|P|)+O(\textit{answer}(P))$, trong đó $\textit{answer}(P)$ là số lượng đáp án của lần truy vấn này. Mô phỏng theo [chứng minh số trạng thái là tuyến tính](#số-lượng-trạng-thái) có thể chỉ ra rằng kích thước cây con của cây liên kết hậu tố không vượt quá hai lần kích thước tập $\operatorname{endpos}$ của nút đó, do đó độ phức tạp duyệt cây con là $O(\textit{answer}(P))$.

??? note "Lời giải 2"
    Ta vẫn xây dựng Suffix Automaton cho string văn bản $T$. Tương tự bài toán trước, ta tính vị trí $\operatorname{firstpos}$ cho tất cả các trạng thái.
    
    Nếu $t$ là trạng thái tương ứng với string mẫu $P$, hiển nhiên $\operatorname{firstpos}(t)$ là một trong các đáp án. Ta đã tìm thấy trạng thái tương ứng với $P$ trong automaton. Còn cần tìm những vị trí nào khác? Chính là những trạng thái tương ứng với các string có $P$ làm hậu tố. Nói cách khác, ta cần tìm tất cả các trạng thái có thể đi tới trạng thái $t$ thông qua liên kết hậu tố.
    
    Do đó cần lưu lại cho mỗi trạng thái tất cả các liên kết hậu tố trỏ tới nó. Đáp án của truy vấn bao gồm giá trị $\operatorname{firstpos}$ của tất cả các trạng thái tìm được khi chỉ thực hiện DFS hoặc BFS dọc theo các liên kết hậu tố ngược từ trạng thái $t$.
    
    Độ phức tạp tiền xử lý là $O(|T|)$, độ phức tạp cho mỗi truy vấn là $O(|P|+\textit{answer}(P))$.
    
    Ta sẽ không thăm lặp lại một trạng thái (vì mỗi trạng thái chỉ có một liên kết hậu tố, nên không tồn tại hai đường đi khác nhau trỏ tới cùng một trạng thái).
    
    Ta chỉ cần xem xét trường hợp hai trạng thái khác nhau có thể có cùng giá trị $\operatorname{firstpos}$. Trường hợp này chỉ xảy ra khi một trạng thái được sao chép từ trạng thái khác. Tuy nhiên, điều này không gây ảnh hưởng đến việc phân tích độ phức tạp. Mô phỏng theo [chứng minh số trạng thái là tuyến tính](#số-lượng-trạng-thái), số lượng tất cả các trạng thái có hậu tố là $P$ như vậy sẽ không vượt quá $2\textit{answer}(P)$.
    
    Ngoài ra, chỉ cần bỏ qua giá trị $\operatorname{firstpos}$ của các đỉnh được sao chép là có thể loại bỏ các vị trí trùng lặp. Thực chất, mỗi vị trí xuất hiện trong cây con của $t$ tương ứng chính xác với một trạng thái không phải do sao chép mà có. Do đó, nếu ta ghi nhận thêm cờ `is_clone` cho mỗi trạng thái để biểu thị trạng thái này có phải được sao chép ra hay không, ta có thể đơn giản bỏ qua các trạng thái bị sao chép và chỉ xuất giá trị $\operatorname{firstpos}$ của các trạng thái còn lại.
    
    Dưới đây là cài đặt đại khái:
    
    ```cpp
    struct state {
      bool is_clone;
      int first_pos;
      std::vector<int> inv_link;
      // some other variables
    };
    
    // Sau khi xây dựng SAM
    for (int v = 1; v < sz; v++) st[st[v].link].inv_link.push_back(v);
    
    // In ra tất cả các vị trí xuất hiện
    void output_all_occurrences(int v, int P_length) {
      if (!st[v].is_clone) cout << st[v].first_pos - P_length + 1 << endl;
      for (int u : st[v].inv_link) output_all_occurrences(u, P_length);
    }
    ```

### String ngắn nhất không xuất hiện { #xâu-ngắn-nhất-không-xuất-hiện }

???+ example "Bài toán"
    Cho một string $S$ và một bảng chữ cái cụ thể, ta cần tìm một string có độ dài ngắn nhất chưa từng xuất hiện trong $S$.

??? note "Lời giải"
    Ta thực hiện Quy hoạch động (DP) trên Suffix Automaton của string $S$.
    
    Giả sử ta đã xử lý xong một phần của substring và hiện đang ở trạng thái $v$, muốn tìm số ký tự nhỏ nhất cần thêm vào để gặp phải một chuyển trạng thái không tồn tại, ký hiệu số lượng này tại đỉnh $v$ là $d_v$.
    
    Việc tính $d_{v}$ rất đơn giản. Nếu trong bảng chữ cái có ít nhất một ký tự không có chuyển trạng thái tại $v$, thì $d_{v}=1$. Ngược lại, chỉ thêm một ký tự là chưa đủ, ta cần tìm giá trị nhỏ nhất trong tất cả các chuyển trạng thái:
    
    $$
    d_{v}=1+\min_{w:(v,w,c)\in \text{SAM}}d_{w}
    $$
    
    Đáp án của bài toán chính là $d_{t_0}$, string có thể được truy vết ngược lại thông qua mảng $d$ đã tính.

### Substring chung dài nhất của hai string { #xâu-con-chung-dài-nhất-của-hai-xâu }

???+ example "Bài toán"
    Cho hai string $S$ và $T$, tìm substring chung dài nhất (longest common substring), substring chung được định nghĩa là string $X$ xuất hiện như một substring trong cả $S$ và $T$.

??? note "Lời giải"
    Ta xây dựng Suffix Automaton cho string $S$.
    
    Bây giờ ta xử lý string $T$: với mỗi tiền tố, đều tìm hậu tố dài nhất của tiền tố này trong $S$. Nói cách khác, với mỗi vị trí trong string $T$, ta muốn tìm độ dài substring chung dài nhất của $S$ và $T$ kết thúc tại vị trí này.
    
    Để đạt được mục đích này, ta sử dụng hai biến: **trạng thái hiện tại** $v$ và **độ dài hiện tại** $l$. Hai biến này mô tả phần đang khớp hiện tại: độ dài của nó và trạng thái tương ứng của nó.
    
    Ban đầu $v=t_0$ và $l=0$, tức là phần khớp là string rỗng.
    
    Bây giờ ta mô tả cách thêm một ký tự $T_{i}$ và tính lại đáp án cho nó:
    
    -   Nếu tồn tại một chuyển trạng thái từ $v$ qua ký tự $T_{i}$, ta chỉ cần chuyển sang trạng thái đó và tăng $l$ lên một.
    -   Nếu không tồn tại chuyển trạng thái như vậy, ta cần rút ngắn phần khớp hiện tại, điều này có nghĩa là ta cần di chuyển dọc theo liên kết hậu tố:
    
        $$
        v=\operatorname{link}(v)
        $$
    
        Đồng thời, cần rút ngắn độ dài hiện tại. Hiển nhiên ta cần gán $l$ bằng $\operatorname{len}(v)$, vì trạng thái mà ta đi tới sau khi qua liên kết hậu tố này tương ứng với string dài nhất là một substring.
    -   Nếu vẫn chưa có chuyển trạng thái sử dụng ký tự này, ta tiếp tục lặp lại việc đi qua liên kết hậu tố và giảm $l$, cho tới khi tìm được một chuyển trạng thái, hoặc đi tới trạng thái ban đầu $t_0$ mà nó cũng không có chuyển trạng thái này (điều này có nghĩa là ký tự $T_{i}$ căn bản chưa từng xuất hiện trong $S$, lúc này $v=l=0$).
    
    Hiển nhiên đáp án của bài toán chính là giá trị lớn nhất của tất cả các $l$.
    
    Độ phức tạp thời gian của phần này là $O(\left|T\right|)$, vì mỗi bước di chuyển hoặc ta có thể làm $l$ tăng lên một, hoặc có thể di chuyển vài lần giữa các liên kết hậu tố, mỗi lần đều làm giảm giá trị của $l$.
    
    Cài đặt code:
    
    ```cpp
    string lcs(const string &S, const string &T) {
      sam_init();
      for (int i = 0; i < S.size(); i++) sam_extend(S[i]);
    
      int v = 0, l = 0, best = 0, bestpos = 0;
      for (int i = 0; i < T.size(); i++) {
        while (v && !st[v].next.count(T[i])) {
          v = st[v].link;
          l = st[v].len;
        }
        if (st[v].next.count(T[i])) {
          v = st[v].next[T[i]];
          l++;
        }
        if (l > best) {
          best = l;
          bestpos = i;
        }
      }
      if (best == 0) return "";
      return T.substr(bestpos - best + 1, best);
    }
    ```

Bài tập ví dụ: [SPOJ Longest Common Substring](https://www.spoj.com/problems/LCS/en/)

### Substring chung dài nhất của nhiều string { #xâu-con-chung-dài-nhất-của-nhiều-xâu }

???+ example "Bài toán"
    Cho $k$ string $S_i$. Ta cần tìm substring chung dài nhất của chúng, tức là string $X$ xuất hiện như một substring trong mọi string.

??? note "Lời giải 1"
    Ta nối tất cả các string lại thành một string dài hơn là $T$, ngăn cách mỗi string bằng các ký tự đặc biệt $D_i$ (một ký tự tương ứng với một string):
    
    $$
    T=S_1+D_1+S_2+D_2+\cdots+S_k+D_k.
    $$
    
    Sau đó xây dựng Suffix Automaton cho string $T$.
    
    Bây giờ ta cần tìm trong automaton một string tồn tại trong tất cả các string $S_i$; để làm được điều này có thể tận dụng các ký tự đặc biệt đã thêm vào. Nếu $S_j$ chứa một substring $X$, thì xuất phát từ đỉnh $t$ tương ứng với substring $X$, chắc chắn tồn tại một đường đi tới $D_j$ mà không đi qua bất kỳ ký tự đặc biệt nào khác $D_1,\cdots,D_{j-1},D_{j+1},\cdots,D_k$. Với substring chung $X$, phải tồn tại một đường đi như vậy đối với mọi ký tự đặc biệt $D_j$.
    
    Do đó ta cần tính tính liên thông tới được (reachability), tức là với mỗi trạng thái trong automaton và mỗi ký tự $D_i$, xem có tồn tại một đường đi như vậy hay không. Điều này có thể dễ dàng tính thông qua DFS hoặc BFS và Quy hoạch động (DP). Sau đó, đáp án của bài toán chính là string dài nhất trong số các substring dài nhất $\operatorname{longest}(v)$ tương ứng với tất cả các trạng thái $v$ có thể đi tới được mọi ký tự đặc biệt.

??? note "Lời giải 2"
    Không mất tính tổng quát, giả sử string **ngắn nhất** là $S_1$, xây dựng SAM cho nó. Tận dụng thuật toán giải quyết bài toán substring chung dài nhất của hai string, tính độ dài substring chung dài nhất của từng string còn lại với $S_1$. Trong quá trình khớp, mỗi khi thêm một ký tự trong string cần khớp $S_j$, ta di chuyển tương ứng trên SAM, do đó có thể ghi lại trực tiếp độ dài substring dài nhất của $S_j$ có thể khớp được tại mỗi trạng thái của SAM **trong quá trình khớp**.
    
    Vì trong quá trình khớp, mỗi lần khớp tới một trạng thái của SAM, chắc chắn đồng thời cũng đã khớp tới tất cả các nút tổ tiên của nó trên cây liên kết hậu tố, nhưng thông tin về độ dài khớp của các nút tổ tiên lại chưa được cập nhật. Vì vậy, sau khi hoàn thành việc khớp string $S_j$, cần cập nhật từ dưới lên trên dọc theo liên kết hậu tố, cập nhật thông tin substring dài nhất mà nút con khớp được lên nút cha. Lúc này, cần chú ý độ dài khớp dài nhất được ghi lại ở nút cha không được vượt quá giá trị $\operatorname{len}$ của chính nó. Như vậy, ta thu được độ dài substring dài nhất của $S_j$ mà mỗi trạng thái trên SAM của $S_1$ **thực sự có thể khớp được**.
    
    Cuối cùng, chỉ cần khớp một lượt với từng string $S_2,\cdots,S_k$, rồi lấy giá trị nhỏ nhất của độ dài thực sự khớp được ghi lại tại mỗi trạng thái trên SAM, ta sẽ thu được độ dài substring chung dài nhất của $S_2,\cdots,S_k$ mà mỗi trạng thái trên SAM thực sự có thể khớp được. Sau đó, duyệt tất cả các trạng thái của SAM, lấy giá trị lớn nhất chính là độ dài substring chung dài nhất của $k$ string này.
    
    Độ phức tạp thời gian của thuật toán là $O(\sum_i |S_i|)$. Tuy SAM của string $S_1$ bị duyệt qua $k$ lần, nhưng vì $|S_1|$ là nhỏ nhất, nên $k|S_1|\le \sum_i |S_i|$, thành phần chính của độ phức tạp vẫn là quá trình khớp duyệt qua tất cả các string.

Bài tập ví dụ: [SPOJ Longest Common Substring II](https://www.spoj.com/problems/LCS2/)

## Bài tập

-   [【Mẫu】Suffix Automaton (Luogu P3804)](https://www.luogu.com.cn/problem/P3804)
-   [SDOI2016 Sinh Thành Ma Chú (LOJ 2033)](https://loj.ac/problem/2033)
-   [SPOJ - SUBLEX](https://www.spoj.com/problems/SUBLEX/)
-   [TJOI2015 Huyền Luận (LOJ 2102)](https://loj.ac/problem/2102)
-   [SPOJ Longest Common Substring](https://www.spoj.com/problems/LCS/en/)
-   [SPOJ Longest Common Substring II](https://www.spoj.com/problems/LCS2/)
-   [Codeforces 1037H Security](https://codeforces.com/problemset/problem/1037/H)
-   [Codeforces 666E Forensic Examination](https://codeforces.com/problemset/problem/666/E)
-   [HDU4416 Good Article Good sentence](https://acm.hdu.edu.cn/showproblem.php?pid=4416)
-   [HDU4436 str2int](https://acm.hdu.edu.cn/showproblem.php?pid=4436)
-   [HDU6583 Typewriter](https://acm.hdu.edu.cn/showproblem.php?pid=6583)
-   [Codeforces 235C Cyclical Quest](https://codeforces.com/problemset/problem/235/C)
-   [CTSC2012 Quen Thuộc Văn Chương (Luogu P4022)](https://www.luogu.com.cn/problem/P4022)
-   [NOI2018 Tên Của Bạn (UOJ 395)](https://uoj.ac/problem/395)

## Tài liệu tham khảo

Trước tiên chúng tôi đưa ra một số tài liệu đầu tiên liên quan đến SAM:

-   A. Blumer, J. Blumer, A. Ehrenfeucht, D. Haussler, R. McConnell. Linear Size Finite Automata for the Set of All Subwords of a Word. An Outline of Results. \[1983]
-   A. Blumer, J. Blumer, A. Ehrenfeucht, D. Haussler. The Smallest Automaton Recognizing the Subwords of a Text. \[1984]
-   Maxime Crochemore. Optimal Factor Transducers. \[1985]
-   Maxime Crochemore. Transducers and Repetitions. \[1986]
-   A. Nerode. Linear automaton transformations. \[1958]

Ngoài ra, trong các tài nguyên mới hơn cũng như rất nhiều sách về thuật toán string đều có thể tìm thấy chủ đề này:

-   Maxime Crochemore, Wojciech Rytter. Jewels of Stringology. \[2002]
-   Bill Smyth. Computing Patterns in Strings. \[2003]
-   Bill Smyth. Методы и алгоритмы вычислений на строках (Bản dịch tiếng Nga của cuốn sách trên). \[2006]

Ngoài ra, còn có một số tài liệu khác:

-   "Suffix Automaton" (后缀自动机), Trần Lập Kiệt (Chen Lijie).
-   "Mở rộng của Suffix Automaton trên cây Trie" (后缀自动机在字典树上的拓展), Lưu Nghiên Dịch (Liu Yanyi).
-   "Suffix Automaton và ứng dụng" (后缀自动机及其应用), Trương Thiên Dương (Zhang Tianyang).
-   <https://www.cnblogs.com/zinthos/p/3899679.html>
-   <https://codeforces.com/blog/entry/20861>
-   <https://zhuanlan.zhihu.com/p/25948077>

**Trang này chủ yếu được dịch từ bài viết [Суффиксный автомат](http://e-maxx.ru/algo/suffix_automata) và bản dịch tiếng Anh của nó [Suffix Automaton](https://cp-algorithms.com/string/suffix-automaton.html). Trong đó bản tiếng Nga có giấy phép bản quyền là Public Domain + Leave a Link; bản tiếng Anh có giấy phép bản quyền là CC-BY-SA 4.0.**

[^state-endpos]: Lý do cần lấy mỗi trạng thái làm một lớp tương đương $\operatorname{endpos}$ thực chất chính là Định lý Myhill–Nerode được nhắc tới ở đoạn tiếp theo. Nói đơn giản, nếu hai xâu $t$ và $u$ có tập $\operatorname{endpos}$ khác nhau, thì chúng không thể tương ứng với cùng một trạng thái của SAM: các đường đi từ cùng một trạng thái đến trạng thái kết thúc luôn giống nhau, điều này có nghĩa là cách thêm ký tự vào cuối $t$ và $u$ để đi tới cuối xâu $s$ cũng giống nhau, và điều này chứng tỏ $t$ và $u$ có cùng các vị trí kết thúc trong xâu $s$. Ngược lại, hễ hai xâu $t$ và $u$ có tập $\operatorname{endpos}$ giống nhau, thì có thể đặt chúng tương ứng với cùng một trạng thái của SAM. Việc làm này khả thi chính là nội dung chứng minh của Định lý Myhill–Nerode, ở đây không bàn luận thêm. Tuy nhiên, phần thảo luận ở đây ít nhất có thể tin chắc rằng, việc đưa các xâu có tập $\operatorname{endpos}$ giống nhau vào cùng một trạng thái sẽ cho ra SAM chắc chắn là tối tiểu, vì không thể gộp thêm bất kỳ đỉnh nào nữa.

[^time-complexity]: Nếu không dùng thêm danh sách để ghi lại các chuyển trạng thái khả dụng của trạng thái hiện tại, mà chỉ dùng mảng để lưu tất cả các chuyển trạng thái có thể (bất kể có tồn tại hay không) và sao chép trực tiếp khi sao chép đỉnh, thì độ phức tạp thời gian cũng là $O(n\left|\Sigma\right|)$.

[^monotone-loc]: Điều mà phần chính văn ở đây chưa giải thích là trong Trường hợp 1 và Trường hợp 2, vị trí của $\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{last})))$ có tăng đơn điệu (không giảm) hay không. Trường hợp 1 dễ kiểm chứng, vì sau khi cập nhật $\operatorname{link}(\textit{last})=t_0$, còn $\operatorname{link}(\operatorname{link}(\textit{last}))$ là trạng thái ảo $-1$, ta có thể coi xâu tương ứng với nó là xâu rỗng nằm ở cuối xâu hiện tại, vị trí của nó đạt giá trị lớn nhất. Trường hợp 2, chuyển trạng thái là liên tiếp, nghĩa là $\operatorname{longest}(q) = \operatorname{longest}(p)+c$. Tuy nhiên, việc thêm ký tự mới vào cuối xâu con chỉ làm cho xâu con đó khó xuất hiện hơn trong xâu; nói cách khác, khi tập vị trí kết thúc của hậu tố có độ dài $\operatorname{len}(\operatorname{link}(p))$ của xâu $\operatorname{longest}(p)$ chứa thực sự $\operatorname{endpos}(p)$, thì tập vị trí kết thúc của hậu tố có độ dài $\operatorname{len}(\operatorname{link}(p))+1$ của xâu $\operatorname{longest}(q)$ có thể vẫn giống với $\operatorname{endpos}(q)$. Do đó, $\operatorname{len}(\operatorname{link}(q))\le\operatorname{len}(\operatorname{link}(p))+1$, tức là vị trí bắt đầu của $\operatorname{longest}(\operatorname{link}(p))$ với tư cách hậu tố của $s$ chắc chắn không lớn hơn vị trí bắt đầu của $\operatorname{longest}(\operatorname{link}(q))$ với tư cách hậu tố của $s+c$. Còn khi lần đầu tìm thấy trạng thái $p$ sao cho tồn tại chuyển trạng thái qua $c$, chắc chắn đã phải di chuyển ít nhất một lần, điều này chứng tỏ vị trí bắt đầu của $\operatorname{longest}(\operatorname{link}(p))$ với tư cách hậu tố của $s$ không nhỏ hơn vị trí bắt đầu của $\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{last})))$ với tư cách hậu tố của $s$. Cuối cùng, $\operatorname{longest}(\operatorname{link}(q))=\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{cur})))$. Điều này chứng tỏ trong Trường hợp 2, vị trí của $\operatorname{longest}(\operatorname{link}(\operatorname{link}(\textit{last})))$ cũng tăng đơn điệu (không giảm).
