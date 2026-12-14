author: 310552025atNYCU, accelsao, Chrogeek, Enter-tainer, iamtwz, mcendu, Shen-Linwood, shuzhouliu, StudyingFather, t4rf9, Tiphereth-A, TrickEye, wlbksy, Xeonacid, yuhuoji, c-forrest, aaron20100919

## Giới thiệu

**Cặp ghép** (matching) hay **tập cạnh độc lập** (independent edge set) là một tập hợp các cạnh không có đỉnh chung trong một đồ thị. Các thuật toán cặp ghép trên đồ thị là những thuật toán thường gặp trong lập trình thi đấu, có thể chia đại khái thành hai loại: cặp ghép cực đại và cặp ghép có trọng số lớn nhất. Vì cặp ghép trong [đồ thị hai phía](../bi-graph.md) tương đương với bài toán luồng trên mạng, có tính chất tốt và tương đối dễ xử lý, nên tại đây ta sẽ bắt đầu giới thiệu hai loại thuật toán này từ đồ thị hai phía, sau đó mới thảo luận về các thuật toán trên đồ thị tổng quát.

## Cặp ghép trên đồ thị

Giả sử $G=(V,E)$ là một đồ thị vô hướng, trong đó $V$ là tập đỉnh và $E$ là tập cạnh. Nếu một tập cạnh $M\subseteq E$ không chứa khuyên (self-loop) và đôi một không có đỉnh chung, thì tập cạnh $M$ được gọi là một **cặp ghép** (matching) hoặc **tập cạnh độc lập** (independent edge set) của đồ thị $G$. Một cạnh $e\in E$ nếu xuất hiện trong cặp ghép $M$ thì được gọi là **cạnh ghép** (matched edge), ngược lại gọi là **cạnh chưa ghép** (unmatched edge). Tương ứng, một đỉnh $v\in V$ nếu là một đầu mút của một cạnh ghép thì được gọi là **đỉnh đã ghép** (matched vertex), ngược lại gọi là **đỉnh chưa ghép** (unmatched vertex).

Kích thước của cặp ghép $M$ chính là số lượng cạnh mà nó chứa. Đối với cặp ghép trong đồ thị vô hướng (có trọng số), người ta thường xét các khái niệm sau:

-   **Cặp ghép tối đại** (maximal matching): cặp ghép không thể thêm cạnh ghép nào nữa. Cặp ghép tối đại không nhất thiết là cặp ghép cực đại.

    ![maximal matching](images/graph-match-1.svg)

-   **Cặp ghép cực đại** (maximum matching hoặc maximum cardinality matching): cặp ghép có số lượng cạnh ghép nhiều nhất. Có thể có nhiều hơn một cặp ghép cực đại, nhưng số cạnh của cặp ghép cực đại là xác định và không thể vượt quá một nửa số đỉnh trong đồ thị.

    ![maximum cardinality matching](images/graph-match-2.svg)

-   **Cặp ghép có trọng số lớn nhất** (maximum weight matching): trong đồ thị có trọng số, là cặp ghép có tổng trọng số các cạnh lớn nhất.

    ![maximum weight matching](images/graph-match-3.svg)

-   **Cặp ghép cực đại có trọng số lớn nhất** (maximum weight maximum cardinality matching): cặp ghép có tổng trọng số các cạnh lớn nhất với điều kiện số lượng cạnh ghép là nhiều nhất. Tức là trong tất cả các cặp ghép cực đại, chọn cặp ghép có tổng trọng số các cạnh lớn nhất.

    ![maximum weight maximum cardinality matching](images/graph-match-4.svg)

-   **Cặp ghép hoàn hảo** (perfect matching): cặp ghép mà mọi đỉnh đều là đỉnh đã ghép. Cặp ghép hoàn hảo chắc chắn là cặp ghép cực đại. Đồ thị đầy đủ có số đỉnh chẵn chắc chắn tồn tại cặp ghép hoàn hảo.

-   **Cặp ghép gần hoàn hảo** (near-perfect matching): cặp ghép có duy nhất một đỉnh chưa ghép. Điều này chỉ có thể xảy ra khi số đỉnh của đồ thị là lẻ. Cặp ghép gần hoàn hảo cũng chắc chắn là cặp ghép cực đại. Đồ thị đầy đủ có số đỉnh lẻ chắc chắn tồn tại cặp ghép gần hoàn hảo.

Các bài toán cặp ghép trên đồ thị trong lập trình thi đấu chủ yếu đề cập đến cặp ghép cực đại hoặc cặp ghép có trọng số lớn nhất.

## Đường tăng

Trong các thuật toán cặp ghép trên đồ thị, đường tăng là cấu trúc cốt lõi dùng để cải thiện cặp ghép.

### Định nghĩa

Đối với đồ thị $G=(V,E)$ và một cặp ghép $M$ của nó, có thể định nghĩa hai loại đường đi (đơn) sau:

-   **Đường xen kẽ** (alternating path) là đường đi được tạo thành từ các cạnh ghép và cạnh chưa ghép xen kẽ nhau;
-   **Đường tăng** (augmenting path) là đường xen kẽ bắt đầu từ một đỉnh chưa ghép và kết thúc tại một đỉnh chưa ghép.

Vì trên đường tăng số cạnh chưa ghép nhiều hơn số cạnh ghép là $1$, nên số lượng cạnh trên đường tăng chắc chắn là số lẻ. Nếu đảo ngược trạng thái cạnh ghép và cạnh chưa ghép trên đường tăng, thì nó vẫn là đường xen kẽ, đồng thời kích thước cặp ghép sẽ tăng thêm $1$. Quá trình tìm đường tăng và đảo ngược nó để tăng kích thước cặp ghép được gọi là **tăng cặp ghép** (augmentation). Nói theo ngôn ngữ toán học, việc tăng cặp ghép tương đương với việc lấy hiệu đối xứng giữa cặp ghép $M$ và đường tăng $P$, thu được cặp ghép mới $M\oplus P$.

Hình dưới đây minh họa quá trình kích thước cặp ghép tăng từ $2$ lên $3$ sau một thao tác tăng cặp ghép.

![augment-1](./images/augment-1.svg)

### Bổ đề Berge

Bổ đề Berge chỉ ra rằng phương pháp dùng đường tăng để cải thiện cặp ghép là đầy đủ. Nói cách khác, khi không thể tìm thấy đường tăng nào nữa, điều đó chứng tỏ đã thu được cặp ghép cực đại.

???+ note "Bổ đề Berge"
    Đối với đồ thị $G=(V,E)$ và một cặp ghép $M$ của nó, cặp ghép $M$ là cặp ghép cực đại khi và chỉ khi không tồn tại đường tăng đối với cặp ghép $M$.

??? note "Chứng minh"
    Như đã trình bày ở trên, khi tồn tại đường tăng $P$, cặp ghép $M\oplus P$ là một cặp ghép lớn hơn $M$, do đó $M$ chắc chắn không phải là cặp ghép cực đại.
    
    Ngược lại, ta cần chứng minh rằng nếu tồn tại cặp ghép $M'$ lớn hơn cặp ghép $M$, thì chắc chắn tồn tại đường tăng $P$ đối với $M$. Để làm điều này, xét hiệu đối xứng $M\oplus M'$. Trong đồ thị $(V,M\oplus M')$, bậc của các đỉnh chỉ có thể là $0$, $1$ hoặc $2$; do đó, mỗi thành phần liên thông của đồ thị này chỉ có thể là đường đi, chu trình hoặc đỉnh cô lập. Hơn nữa, hai cạnh kề với một đỉnh bậc $2$ chắc chắn đến từ hai cặp ghép khác nhau, nên trong các chu trình này, số lượng cạnh đến từ $M$ và $M'$ là bằng nhau. Vì $M'$ lớn hơn $M$, nên tồn tại ít nhất một đường đi mà số cạnh đến từ $M'$ nhiều hơn số cạnh đến từ $M$; gọi đường đi đó là $P$. Khi đó, điểm đầu và điểm cuối của $P$ đều là các đỉnh chưa ghép của $M$, và $P$ là đường xen kẽ đối với $M$, nên $P$ chắc chắn là một đường tăng đối với $M$. Điều này hoàn tất chứng minh.

Từ định lý này ta có thể thấy ý tưởng cốt lõi để tìm cặp ghép cực đại:

-   Duyệt tất cả các đỉnh chưa ghép, tìm đường tăng cho đến khi không tìm thấy đường tăng nào nữa.

Sau mỗi lần tăng cặp ghép, không cần phải duyệt lại tất cả các đỉnh chưa ghép. Khi tìm cặp ghép cực đại, mỗi đỉnh chỉ cần duyệt một lần.

??? note "Chứng minh"
    Ta chỉ cần chứng minh rằng nếu khi duyệt đến đỉnh $v$, không tồn tại đường tăng bắt đầu từ $v$, thì sau một số vòng tăng cặp ghép, cũng sẽ không tồn tại đường tăng bắt đầu từ $v$. Điều này cho thấy ngay cả khi việc tăng cặp ghép làm thay đổi cặp ghép, ta cũng không cần kiểm tra lại những đỉnh chưa ghép đã duyệt trước đó.
    
    Giả sử ngược lại. Tức là giả sử $v$ là một đỉnh chưa ghép đã được duyệt qua, và trong một vòng tăng cặp ghép theo đường tăng $P$ từ $u$ đến $w$, xuất hiện thêm một đường tăng mới $P'$ bắt đầu từ $v$ mà trước đó chưa tồn tại. Khi đó, đường đi $P'$ chắc chắn có cạnh chung với $P$; nếu không, việc tăng cặp ghép dọc theo $P$ sẽ không làm thay đổi trạng thái ghép của các cạnh trong $P'$, và $P'$ không thể là đường tăng mới sinh ra do lần tăng cặp ghép này.
    
    ![augment-2](./images/augment-2.svg)
    
    (Trong hình, màu đen biểu thị cạnh chưa ghép, màu đỏ và màu xanh lam biểu thị các trạng thái ghép khác nhau)
    
    Gọi $x$ là đỉnh thuộc $P$ đầu tiên mà ta gặp khi xuất phát từ $v$ đi dọc theo đường đi $P'$. Vì trước lần tăng cặp ghép này đã tồn tại đường xen kẽ từ $v$ đến $x$, mà lúc đó không tồn tại đường tăng bắt đầu từ $v$, nên $x$ chắc chắn là đỉnh đã ghép, tức là không thể là đỉnh $u$ hay đỉnh $w$. Do đó, trên đường tăng $P$, có hai cạnh kề với $x$ và trạng thái ghép của chúng trái ngược nhau. Điều này cho thấy bất kể trạng thái cạnh khi đi theo đường xen kẽ từ $v$ đến $x$ là gì, ta đều có thể kéo dài đường xen kẽ đó dọc theo đường đi $P$ đến một trong hai đỉnh $u$ hoặc $w$. Điều này chứng tỏ trước khi tăng cặp ghép đã tồn tại đường tăng bắt đầu từ $v$, mâu thuẫn với giả thiết.

### Cây xen kẽ

Một khái niệm khác liên quan mật thiết đến đường tăng là cây xen kẽ. Đây là cây được tạo ra trong quá trình chạy DFS hoặc BFS xuất phát từ một đỉnh chưa ghép $r$ để tìm đường tăng.

Đối với đồ thị $G=(V,E)$ và một cặp ghép $M$ của nó, nếu đồ thị con $H\subseteq G$ là một cây có gốc tại đỉnh chưa ghép $r$, và đường đi nối $r$ với bất kỳ đỉnh $v\in V(H)$ nào đều là đường xen kẽ, thì $H$ được gọi là một **cây xen kẽ** (alternating tree). Trong đó, các đỉnh có độ sâu chẵn trên cây được gọi là đỉnh chẵn, các đỉnh có độ sâu lẻ trên cây được gọi là đỉnh lẻ.

Hình dưới đây minh họa một cây xen kẽ có thể thu được khi bắt đầu BFS từ đỉnh chưa ghép $1$. (Trong hình, cạnh đỏ là cạnh ghép, cạnh đen là cạnh chưa ghép; đỉnh màu đậm là đỉnh đã ghép, đỉnh màu nhạt là đỉnh chưa ghép.)

![](images/alternating-tree.svg)

## Sự tồn tại của cặp ghép hoàn hảo

Trong lý thuyết cặp ghép trên đồ thị, có hai định lý tồn tại quan trọng có thể dùng để xác định xem cặp ghép hoàn hảo có tồn tại trong đồ thị hai phía hoặc đồ thị tổng quát hay không.

### Định lý Hall

Giả sử $G=(X,Y,E)$ là đồ thị hai phía với $|X|\le |Y|$. Đối với một cặp ghép $M$ của đồ thị $G$, nếu mọi đỉnh trong $X$ đều là đỉnh đã ghép, thì $M$ được gọi là một **cặp ghép hoàn hảo phủ $X$** ($X$‑perfect matching), đôi khi cũng gọi tắt là cặp ghép hoàn hảo (của đồ thị hai phía $G$). Đây là cặp ghép lớn nhất có thể đạt được trong đồ thị hai phía. Định lý Hall cung cấp điều kiện cần và đủ để kiểm tra xem loại cặp ghép này có tồn tại hay không.

Định lý Hall chỉ ra rằng chỉ cần đảm bảo với mọi tập con của $X$, trong $Y$ đều có đủ số lượng đỉnh có thể ghép với nó, thì chắc chắn tồn tại cặp ghép hoàn hảo phủ $X$.

???+ note "Định lý Hall"
    Giả sử $G=(X,Y,E)$ là đồ thị hai phía với $|X|\le |Y|$. Với mọi $W\subseteq X$, ký hiệu $N_G(W)$ là tập hợp tất cả các đỉnh trong đồ thị $G$ kề với ít nhất một đỉnh thuộc $W$. Khi đó, cặp ghép hoàn hảo phủ $X$ tồn tại khi và chỉ khi $|W|\le |N_G(W)|$ đúng với mọi $W\subseteq X$.

??? note "Chứng minh"
    Điều kiện cần là hiển nhiên. Giả sử cặp ghép hoàn hảo phủ $X$ là $M$ tồn tại, khi đó mỗi đỉnh trong $X$ đều được ghép với một đỉnh khác nhau trong $Y$. Tập $N_G(W)$ ít nhất bao gồm những đỉnh được ghép với các đỉnh trong $W$, nên kích thước của nó ít nhất là $|W|$.
    
    Điều kiện cũng là đủ. Giả sử cặp ghép hoàn hảo phủ $X$ không tồn tại, khi đó chắc chắn có một cặp ghép cực đại $M$ sao cho vẫn còn một đỉnh $v\in X$ là đỉnh chưa ghép. Gọi $Z$ là tập hợp tất cả các đỉnh có thể đi tới được từ $v$ thông qua các đường xen kẽ, và đặt $S=Z\cap X$, $T=Z\cap Y$. Tập $S\setminus\{v\}$ chắc chắn toàn là các đỉnh đã ghép, vì $G$ là đồ thị hai phía nên độ dài đường xen kẽ xuất phát từ $v$ tới một đỉnh trong $X$ chắc chắn là số chẵn, cạnh cuối cùng của nó chắc chắn là cạnh ghép; tập $T$ cũng chắc chắn toàn là các đỉnh đã ghép, nếu không thì sẽ tồn tại đường tăng, theo bổ đề Berge, điều này mâu thuẫn với việc $M$ là cặp ghép cực đại. Vì tất cả đều là đỉnh đã ghép, và việc ghép chỉ có thể xảy ra giữa $X$ và $Y$, nên các đỉnh trong tập $S\setminus\{v\}$ và tập $T$ tương ứng một-một với nhau, tức là $|T|=|S|-1$. Đồng thời, vì các đỉnh trong $T$ đã ghép với các đỉnh trong $S$, nên ít nhất ta có $T\subseteq N_G(S)$; tuy nhiên, với mọi $u\in N_G(S)$, giả sử nó kề với $v'$ thuộc $S$, thì ta luôn có thể kéo dài đường xen kẽ tới $v'$ để thu được đường xen kẽ tới $u$, do đó $u\in T$: điều này chứng tỏ $T=N_G(S)$. Các lập luận này cho thấy $|N_G(S)|<|S|$, mâu thuẫn với điều kiện của định lý Hall. Điều này chứng minh cặp ghép hoàn hảo phủ $X$ tồn tại.

???+ note "Hệ quả"
    Mọi đồ thị hai phía $k$-chính quy ($k\ge 1$) đều có cặp ghép hoàn hảo.

??? note "Chứng minh"
    Trong đồ thị hai phía chính quy, bậc của mọi đỉnh đều giống nhau, gọi là $k\ge 1$. Trước hết kiểm tra điều kiện Hall được thỏa mãn, tức là với mọi $W\subseteq X$, đều có $|N_G(W)|\ge |W|$. Vì số cạnh kề với các đỉnh trong $W$ là $k|W|$, mà mỗi đỉnh trong tập $N_G(W)$ chỉ có thể kề với tối đa $k$ cạnh trong số đó, nên chắc chắn có $k|W|\le k|N_G(W)|$, tức là $|W|\le |N_G(W)|$. Đặc biệt, ta có $|X|\le |Y|$; vì $X$ và $Y$ có vai trò đối xứng, nên $|X|=|Y|$. Điều này cho thấy trong đồ thị hai phía chính quy, cặp ghép hoàn hảo phủ $X$ cũng chính là cặp ghép hoàn hảo. Do định lý Hall đảm bảo tồn tại cặp ghép hoàn hảo phủ $X$, nên cặp ghép hoàn hảo cũng chắc chắn tồn tại.

### Định lý Tutte

Định lý Tutte cung cấp điều kiện cần và đủ để kiểm tra xem cặp ghép hoàn hảo có tồn tại trong đồ thị tổng quát hay không. Điều kiện này bắt nguồn từ một nhận xét trực tiếp: đồ thị có số lượng đỉnh lẻ chắc chắn không tồn tại cặp ghép hoàn hảo.

???+ note "Định lý Tutte"
    Đồ thị $G=(V,E)$ tồn tại cặp ghép hoàn hảo khi và chỉ khi với mọi $U\subseteq V$, đều có $\operatorname{odd}(G-U)\le |U|$, trong đó $G-U$ biểu thị đồ thị con thu được bằng cách xóa các đỉnh trong $U$ và các cạnh kề với chúng khỏi đồ thị $G$, còn $\operatorname{odd}(G-U)$ biểu thị số lượng thành phần liên thông có số đỉnh lẻ trong đồ thị con $G-U$.

??? note "Chứng minh"
    Ta chỉ cần xét đơn đồ thị là đủ, vì cạnh bội và khuyên không ảnh hưởng đến điều kiện Tutte và sự tồn tại của cặp ghép hoàn hảo.
    
    Điều kiện cần tương đối dễ thấy. Giả sử tồn tại cặp ghép hoàn hảo $M$. Với mọi $U\subseteq V$, sau khi xóa các đỉnh trong $U$ khỏi đồ thị $G$, mỗi thành phần liên thông có số đỉnh lẻ đều có ít nhất một đỉnh không thể ghép với đỉnh cùng thành phần liên thông, những đỉnh này chỉ có thể tìm cách ghép với các đỉnh trong $U$. Để cặp ghép như vậy tồn tại, ít nhất đòi hỏi $\operatorname{odd}(G-U)\le |U|$. Đây chính là điều kiện Tutte.
    
    Điều kiện đủ phức tạp hơn. Giả sử $G$ thỏa mãn điều kiện Tutte, nhưng không có cặp ghép hoàn hảo. Vì việc thêm bất kỳ cạnh nào vào $G$ vẫn giữ cho điều kiện Tutte đúng, nên không mất tính tổng quát, giả sử $G$ là đồ thị cực đại như vậy, tức là $G$ không tồn tại cặp ghép hoàn hảo, nhưng thêm bất kỳ cạnh $e$ nào chưa tồn tại vào $G$ thì $G+e$ đều tồn tại cặp ghép hoàn hảo. Gọi $U\subseteq V$ là tập hợp tất cả các đỉnh có bậc bằng $|V|-1$. Có thể chứng minh rằng mỗi thành phần liên thông của $G-U$ đều là một đồ thị đầy đủ. Từ đó, có thể xây dựng một cặp ghép hoàn hảo của $G$: trước hết lấy cặp ghép cực đại của mỗi thành phần liên thông trong $G-U$, như vậy chỉ khi thành phần liên thông có số đỉnh lẻ mới xuất hiện một đỉnh chưa ghép; ghép những đỉnh chưa ghép này với các đỉnh trong $U$; vì số đỉnh của $G$ là chẵn (lấy $U=\varnothing$ trong điều kiện Tutte), nên số đỉnh chưa ghép còn lại trong $U$ cũng là chẵn, chỉ cần ghép cặp từng đôi một là xong. Mâu thuẫn này cho thấy không tồn tại đồ thị $G$ thỏa mãn điều kiện Tutte mà không có cặp ghép hoàn hảo.
    
    Điểm mấu chốt là chứng minh mỗi thành phần liên thông của $G-U$ đều là một đồ thị đầy đủ. Giả sử ngược lại. Không mất tính tổng quát, giả sử các đỉnh $x,y,z$ thuộc một thành phần liên thông như vậy, và $(x,y)\in E$, $(y,z)\in E$, $(x,z)\notin E$. Hơn nữa, vì $y\notin U$, chắc chắn tồn tại $w\in V\setminus U$ sao cho $(y,w)\notin E$. Do tính cực đại của $G$, trong đồ thị $G+(x,z)$ và $G+(y,w)$ lần lượt tồn tại cặp ghép hoàn hảo $M_1$ và $M_2$. Xét hiệu đối xứng $M_1\oplus M_2$. Vì bậc của mọi đỉnh trong đồ thị $(V,M_1\oplus M_2)$ chỉ có thể là $0$ hoặc $2$, nên $M_1\oplus M_2$ thực chất là hợp rời của một số chu trình chẵn, và mỗi chu trình chẵn đều được tạo thành từ các cạnh ghép của $M_1$ và $M_2$ xen kẽ nhau. Không mất tính tổng quát, giả sử $(x,z)\in M_1$ và $(y,w)\in M_2$, nếu không thì $M_1$ hoặc $M_2$ đã là cặp ghép hoàn hảo của $G$; do đó, cả hai cạnh này đều xuất hiện trong $M_1\oplus M_2$.
    
    ![](images/tutte-proof.svg)
    
    Như hình vẽ minh họa, có thể chia làm hai trường hợp:
    
    -   $(x,z)$ và $(y,w)$ nằm trên hai chu trình khác nhau (như hình bên trái): gọi chu trình chứa $(y,w)$ là $C$, khi đó tập cạnh $M_2\oplus C$ chính là cặp ghép hoàn hảo của đồ thị $G$;
    -   $(x,z)$ và $(y,w)$ nằm trên cùng một chu trình (như hình bên phải): do tính đối xứng, giả sử chu trình đi qua lần lượt $x,y,w,z$, do đó có thể lấy đường đi $P$ trên chu trình từ $y$ qua $w$ đến $z$, đặt $\{(y,z)\}\cup P$ làm chu trình $C$, khi đó tập cạnh $M_2\oplus C$ cũng là cặp ghép hoàn hảo của đồ thị $G$.
    
    Dù ở trường hợp nào, đều mâu thuẫn với cách chọn $G$. Mâu thuẫn này chứng tỏ mỗi thành phần liên thông của $G-U$ đều là một đồ thị đầy đủ.

???+ note "Hệ quả"
    Mọi đồ thị $3$-chính quy không có cầu đều có cặp ghép hoàn hảo.

??? note "Chứng minh"
    Để kiểm tra điều kiện Tutte được thỏa mãn, lấy bất kỳ $U\subseteq V$, cần chứng minh $\operatorname{odd}(G-U)\le |U|$. Gọi $G_1,\cdots,G_n$ là tất cả các thành phần liên thông có số đỉnh lẻ của $G-U$. Gọi $m_i$ là số cạnh nối giữa các đỉnh trong $G_i$ và các đỉnh trong $U$. Phép đếm đơn giản cho thấy
    
    $$
    3|V(G_i)| = \sum_{v\in V(G_i)} d(v) = 2|E(G_i)| + m_i.
    $$
    
    Do đó, $m_i$ chắc chắn là số lẻ. Vì $G$ không có cầu (tức cạnh cắt), nên $m_i\ge 3$. Điều này cho thấy
    
    $$
    \operatorname{odd}(G-U) = n \le \dfrac{1}{3}\sum_{i=1}^n m_i \le \dfrac{1}{3}\sum_{v\in U} d(v) = |U|.
    $$
    
    Do đó, điều kiện Tutte được thỏa mãn, đồ thị $G$ chắc chắn có cặp ghép hoàn hảo.

## Các thuật toán phổ biến

Một bài toán cơ bản trong tối ưu tổ hợp là tìm cặp ghép cực đại và cặp ghép có trọng số lớn nhất của đồ thị.

### Cặp ghép cực đại trên đồ thị hai phía

Xem chi tiết tại trang [Cặp ghép cực đại trên đồ thị hai phía](./bigraph-match.md).

Trong đồ thị hai phía không trọng số, có thể dùng thuật toán Kuhn để giải trong thời gian $O(|V||E|)$, hoặc dùng thuật toán Hopcroft–Karp để giải trong thời gian $O(|V|^{1/2}|E|)$.

### Cặp ghép có trọng số lớn nhất trên đồ thị hai phía

Xem chi tiết tại trang [Cặp ghép có trọng số lớn nhất trên đồ thị hai phía](./bigraph-weight-match.md).

Trong đồ thị hai phía có trọng số, có thể giải bằng thuật toán Hungarian. Nếu dùng thuật toán Bellman–Ford khi tìm đường đi ngắn nhất, độ phức tạp thời gian là $O(|V|^2|E|)$; nếu dùng thuật toán Dijkstra kết hợp với đống Fibonacci (Fibonacci heap), có thể giải trong thời gian $O(|V|^{2}\log {|V|}+|V||E|)$.

### Cặp ghép cực đại trên đồ thị tổng quát

Xem chi tiết tại trang [Cặp ghép cực đại trên đồ thị tổng quát](./general-match.md).

Trong đồ thị tổng quát không trọng số, có thể dùng thuật toán Edmonds' blossom để giải trong thời gian $O(|V|^2|E|)$.

### Cặp ghép có trọng số lớn nhất trên đồ thị tổng quát

Xem chi tiết tại trang [Cặp ghép có trọng số lớn nhất trên đồ thị tổng quát](./general-weight-match.md).

Trong đồ thị tổng quát có trọng số, có thể dùng thuật toán Edmonds' blossom để giải trong thời gian $O(|V|^2|E|)$.

## Các bài toán liên quan

Cặp ghép cực đại (có trọng số lớn nhất) có mối liên hệ mật thiết với các bài toán lý thuyết đồ thị khác. Mục này chỉ thảo luận về đồ thị tổng quát; về các kết luận trên đồ thị hai phía có thể tham khảo trang [Cặp ghép cực đại trên đồ thị hai phía](./bigraph-match.md#các-bài-toán-liên-quan).

### Cặp ghép cực đại có trọng số lớn nhất

Bài toán cặp ghép cực đại có trọng số lớn nhất và bài toán cặp ghép có trọng số lớn nhất có thể quy giảm qua lại lẫn nhau. Một điểm khác biệt rất rõ rệt giữa chúng là trong cặp ghép cực đại có trọng số lớn nhất có thể tồn tại cạnh trọng số âm, nhưng trong cặp ghép có trọng số lớn nhất thì sẽ không có cạnh trọng số âm.

Trước hết, bài toán cặp ghép có trọng số lớn nhất có thể quy giảm về bài toán cặp ghép cực đại có trọng số lớn nhất. Để làm điều này, trước tiên đặt trọng số của tất cả các cạnh trọng số âm trong đồ thị $G$ thành $0$; sau đó, bằng cách nối thêm một số cạnh có trọng số $0$, mở rộng đồ thị thành đồ thị đầy đủ $G'$. Nhận thấy rằng trong đồ thị đầy đủ có trọng số cạnh không âm, cặp ghép cực đại có trọng số lớn nhất và cặp ghép có trọng số lớn nhất là trùng nhau. Do đó, chỉ cần tính cặp ghép cực đại có trọng số lớn nhất $M'$ của $G'$, rồi xóa bỏ tất cả các cạnh có trọng số $0$ trong $M'$, tập cạnh $M$ thu được chính là cặp ghép có trọng số lớn nhất của đồ thị $G$.[^other-approach]

![graph-match](images/graph-match-5.svg)

Ngược lại, bài toán cặp ghép cực đại có trọng số lớn nhất cũng có thể quy giảm về bài toán cặp ghép có trọng số lớn nhất. Chỉ cần cộng thêm một số dương đủ lớn $K$ vào trọng số của tất cả các cạnh trong đồ thị $G$, ta có thể đảm bảo rằng cặp ghép có trọng số lớn nhất của đồ thị $G'$ thu được chắc chắn cũng là cặp ghép cực đại, do đó chắc chắn là cặp ghép cực đại có trọng số lớn nhất. Điều này là vì việc tính cặp ghép có trọng số lớn nhất của đồ thị $G'$ tương đương với việc tối đa hóa biểu thức sau trong tất cả các cặp ghép của đồ thị $G$:

$$
K|M| + \sum_{e\in M}w(e).
$$

Khi $K$ đủ lớn, phần lợi ích $K$ mang lại từ việc ghép thêm một cạnh sẽ vượt quá sự thay đổi của tổng trọng số ở số hạng phía sau. Do đó, thuật toán trước tiên sẽ cố gắng ghép nhiều cạnh nhất có thể, sau đó mới tối đa hóa tổng trọng số các cạnh ghép. Việc chọn hằng số $K$ chỉ cần đảm bảo nó lớn hơn hẳn hiệu tổng trọng số của hai cặp ghép bất kỳ là được. Một lựa chọn hiển nhiên là

$$
K = \sum_{e\in E}|w(e)| + 1.
$$

![graph-match](images/graph-match-6.svg)

### Phủ cạnh (có trọng số) nhỏ nhất

Một bài toán khác liên quan mật thiết đến cặp ghép cực đại (có trọng số lớn nhất) là phủ cạnh (có trọng số) nhỏ nhất. Mối quan hệ giữa phủ cạnh và cặp ghép (còn gọi là tập cạnh độc lập) tương tự như mối quan hệ giữa phủ đỉnh và tập độc lập.

Một tập cạnh $C\subseteq E$ trong đồ thị $G=(V,E)$, nếu mọi đỉnh $v\in V$ đều là đầu mút của một cạnh nào đó trong $C$, thì $C$ được gọi là một **phủ cạnh** (edge cover) của đồ thị $G$. Khi thảo luận về phủ cạnh, ta luôn giả sử đồ thị $G$ không có đỉnh cô lập.

Đối với đồ thị không trọng số, bài toán phủ cạnh nhỏ nhất gần như chính là bài toán cặp ghép cực đại. Với bất kỳ cặp ghép cực đại $M$ nào của đồ thị $G$, chỉ cần thêm vào một cạnh kề cho mỗi đỉnh chưa ghép, ta sẽ thu được một phủ cạnh nhỏ nhất $C$. Kích thước của chúng thỏa mãn hệ thức đơn giản: $|M|+|C|=|V|$. Hình dưới đây là một số ví dụ về phủ cạnh nhỏ nhất:

![graph-match](images/graph-match-7.svg)

Đối với đồ thị có trọng số, bài toán phủ cạnh có trọng số nhỏ nhất có thể quy giảm về một bài toán **cặp ghép hoàn hảo có trọng số nhỏ nhất**. Trước hết, sao chép đồ thị $G=(V,E)$ thành $\tilde G=(\tilde V,\tilde E)$ với trọng số cạnh giống hệt đồ thị ban đầu; sau đó, nối mỗi đỉnh $v\in V$ với bản sao $\tilde v\in\tilde V$ của nó, với trọng số cạnh bằng giá trị trọng số nhỏ nhất trong số các cạnh liên thuộc với $v$ trong đồ thị $G$. Đồ thị thu được ký hiệu là $G'=(V',E')$. Nếu đồ thị $G$ là đồ thị hai phía hoặc đồ thị thưa, thì đồ thị $G'$ tương ứng cũng là đồ thị hai phía hoặc đồ thị thưa. Hơn nữa, bài toán phủ cạnh có trọng số nhỏ nhất của đồ thị $G$ được quy giảm về bài toán cặp ghép hoàn hảo có trọng số nhỏ nhất của đồ thị $G'$[^edge-cover]: với cặp ghép hoàn hảo có trọng số nhỏ nhất $M'$ của đồ thị $G'$, chỉ cần giữ lại các cạnh thuộc $E$, rồi thay thế tất cả các cặp ghép $(v,\tilde v)$ bằng cạnh có trọng số nhỏ nhất liên thuộc với $v$ trong đồ thị $G$, ta sẽ thu được phủ cạnh có trọng số nhỏ nhất của đồ thị $G$.

## Tài liệu tham khảo

1.  [Wikiwand - Matching (graph theory)](https://www.wikiwand.com/en/Matching_%28graph_theory%29)
2.  [Wikiwand - Blossom algorithm](https://www.wikiwand.com/en/Blossom_algorithm)
3.  2015《浅谈图的匹配算法及其应用》- 陈胤伯
4.  [演算法笔记 - Matching](http://web.ntnu.edu.tw/~algo/Matching.html)
5.  [the-tourist/algo](https://github.com/the-tourist/algo)
6.  [Bill Yang's Blog - 带花树学习笔记](https://blog.bill.moe/blossom-algorithm-notes/)
7.  [二分图的最大匹配、完美匹配和匈牙利算法](https://www.renfei.org/blog/bipartite-matching.html)
8.  [Wikiwand - Hopcroft–Karp algorithm](https://www.wikiwand.com/en/Hopcroft%E2%80%93Karp_algorithm)
9.  Bondy, John Adrian, and Uppaluri Siva Ramachandra Murty. Graph theory with applications. Vol. 290. London: Macmillan, 1976.

[^other-approach]: Tất nhiên, đây không phải là cách quy giảm duy nhất. Đối với đồ thị $G=(V,E)$, ta cũng có thể nối từng đỉnh của một bản sao $\tilde G=(\tilde V,\tilde E)$ với đồ thị ban đầu, và đặt trọng số của tất cả các cạnh mới thêm vào so với đồ thị gốc $G$ (bao gồm cả các cạnh trong bản sao) thành $0$, thu được đồ thị $G'=(V',E')$. Nói cách khác, tập đỉnh của đồ thị mới $G'$ là $V\cup\tilde V$, còn tập cạnh của nó ngoài các cạnh trong đồ thị $G$, còn nối mỗi đỉnh $v\in V$ với bản sao $\tilde v\in\tilde V$ bằng cạnh trọng số $0$, và với mọi cạnh $(u,v)\in E$, đều nối $\tilde u$ với $\tilde v$ bằng cạnh trọng số $0$. Mọi cặp ghép $M$ trong đồ thị $G$ đều tương ứng với một cặp ghép hoàn hảo có cùng tổng trọng số trong đồ thị $G'$: chỉ cần ghép mọi đỉnh chưa ghép $v$ trong $G$ với bản sao $\tilde v$ của nó, còn với mọi cạnh ghép $(u,v)$, đều ghép $\tilde u$ với $\tilde v$. Do đó, cặp ghép cực đại có trọng số lớn nhất trong đồ thị $G'$, tức là cặp ghép hoàn hảo có trọng số lớn nhất, khi giới hạn lại trên $E$, sẽ thu được cặp ghép có trọng số lớn nhất của đồ thị $G$. Ưu điểm của cách quy giảm này là nếu đồ thị $G$ là đồ thị hai phía hoặc đồ thị thưa, thì đồ thị mở rộng $G'$ thu được cũng tương ứng là đồ thị hai phía hoặc đồ thị thưa.

[^edge-cover]: Với mỗi cặp ghép hoàn hảo $M'$ của đồ thị $G'$, ta đều có thể thu được một phủ cạnh $C$ của đồ thị $G$ theo cách mô tả ở đây, và tổng trọng số của $C$ bằng một nửa tổng trọng số của $M'$; đảo ngược quá trình xây dựng này, với mỗi phủ cạnh $C$ của đồ thị $G$, ta đều có thể xây dựng một cặp ghép hoàn hảo $M'$ của đồ thị $G'$, và tổng trọng số của $M'$ không vượt quá hai lần tổng trọng số của $C$. Điều này chứng tỏ phép quy giảm là đúng đắn.
