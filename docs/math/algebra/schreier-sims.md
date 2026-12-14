author: Enter-tainer, iamtwz, Ir1d, isdanni, ksyx, StudyingFather, Tiphereth-A, Xeonacid, c-forrest

Kiến thức tiên quyết: [Khái niệm cơ bản về đại số trừu tượng](./basic.md), [Lý thuyết nhóm](./group-theory.md), [Hoán vị và chỉnh hợp](../permutation.md)

## Giới thiệu

**Thuật toán Schreier–Sims** là một thuật toán trong lý thuyết nhóm tính toán (computational group theory), được đặt theo tên của hai nhà toán học Otto Schreier và Charles Sims. Thuật toán này có thể giải quyết trong thời gian đa thức nhiều bài toán như tìm bậc của một nhóm hoán vị hữu hạn hay kiểm tra xem một hoán vị cho trước có thuộc nhóm đó hay không. Thuật toán Schreier–Sims được Sims giới thiệu lần đầu vào năm 1970 dựa trên bổ đề Schreier. Năm 1981[^knuth-year], Donald Knuth đã cải tiến thêm thời gian chạy của thuật toán. Về sau, một phiên bản ngẫu nhiên hóa nhanh hơn của thuật toán cũng được phát triển. Các hệ thống đại số máy tính (chẳng hạn như GAP và Magma) thường sử dụng phiên bản Monte Carlo được tối ưu hóa cao của thuật toán này[^monte-carlo].

???+ info "Ký hiệu"
    Theo thông lệ trong các tài liệu về lý thuyết nhóm tính toán, bài viết này ký hiệu tác động nhóm là tác động phải, nghĩa là phép hợp thành các hoán vị được thực hiện từ trái sang phải. Mọi tác động nhóm được đề cập trong bài viết đều có thể xem là tác động hoán vị, mặc dù một số thuật toán vẫn đúng với các tác động nhóm tổng quát hơn. Tương ứng, tập hợp chịu tác động mặc định là $X=\{1,2,\cdots,n\}$, và các phần tử trong đó được gọi là các điểm. Kết quả khi hoán vị $g$ tác động lên điểm $x$ được ký hiệu là $x^g$, đôi khi cũng nói hoán vị $g$ di chuyển điểm $x$ đến điểm $x^g$. Cuối cùng, dưới tác động của nhóm hoán vị $G$, quỹ đạo của điểm $x$ được ký hiệu là $x^G=\{x^g:g\in G\}$, còn nhóm ổn định hóa của nó được ký hiệu là $G_x=\{g\in G:x^g=x\}$. Khái niệm nhóm ổn định hóa cũng có thể mở rộng cho một tập hợp $B\subseteq X$, với nhóm ổn định hóa được định nghĩa là $G_B=\bigcap_{x\in B}G_x$.

## Tổng quan

Thuật toán Schreier–Sims chủ yếu giải quyết bài toán sau:

-   Cho tập $S$ gồm một số hoán vị trên tập $X$ có kích thước $n$, làm thế nào để lưu trữ hiệu quả trên máy tính nhóm hoán vị $G=\langle S\rangle$ được sinh bởi $S$ và thực hiện một loạt các truy vấn trên nhóm đó?

Rõ ràng, kích thước của nhóm $G$ như vậy có thể rất lớn, lớn hơn nhiều so với kích thước của tập $X$ và tập sinh $S$. Chẳng hạn, nhóm đối xứng bậc $n$ là $S_n=\langle(123\cdots n),(12)\rangle$ có kích thước $n!$, nhưng nó có thể được sinh chỉ bởi hai hoán vị. Việc lưu trữ từng phần tử của nhóm là điều không khả thi.

Tương tự như việc dùng [Phép khử Gauss](../numerical/gauss.md) để xây dựng một [Cơ sở tuyến tính](../linear-algebra/basis.md) cho không gian vector, ý tưởng của thuật toán Schreier–Sims là tìm một «cơ sở» cho nhóm hoán vị hữu hạn $G$:

1.  Đầu vào của thuật toán là một tập sinh $S$ của $G$, gồm một số hoán vị;
2.  Nếu nhóm $G$ không tầm thường, luôn có thể tìm được một điểm $\beta$ mà vị trí của nó thay đổi dưới tác động của nhóm $G$, tức là $|\beta^G|>1$;
3.  Tìm quỹ đạo $\Delta=\beta^{G}$ của điểm $\beta$, và với mỗi điểm $\delta\in\Delta$ trong quỹ đạo, tìm một hoán vị $t_{\delta}$ trong nhóm $G$ sao cho nó di chuyển điểm $\beta$ đến $\delta$;
4.  Tìm một tập sinh $S'$ cho nhóm ổn định hóa $G_{\beta}$ của điểm $\beta$;
5.  Gọi đệ quy thuật toán trên $G'=\langle S'\rangle$, cho đến khi thu được nhóm tầm thường $\{e\}$.

Tính hợp lý của ý tưởng này nằm ở chỗ nhóm ổn định hóa $G_{\beta}$ của điểm $\beta$ là một nhóm con của $G$, toàn bộ các lớp kề (phải) của nó tạo thành một phân hoạch của $G$, và các lớp kề này tương ứng 1-1 với quỹ đạo $\beta^G$ của điểm $\beta$; các hoán vị $t_{\delta}$ tìm được ở bước 3 chính là các phần tử đại diện của những lớp kề đó. Tập hợp các phần tử đại diện lớp kề $T$ này được gọi là **hệ đại diện lớp kề** (transversal) của nhóm ổn định hóa $G_{\beta}$. Nói cách khác, mỗi phần tử $g$ trong nhóm $G$ tương ứng với một cặp phần tử duy nhất $(h,t)\in G_\beta\times T$, sao cho $g=ht$. Do đó, chỉ cần tìm cách lưu trữ nhóm con $G_{\beta}$ và hệ đại diện lớp kề $T$ tương ứng là ta có thể lưu trữ toàn bộ nhóm $G$. Tuy nhiên, bài toán lưu trữ nhóm con $G_{\beta}$ cũng đã được giải quyết — chỉ cần gọi đệ quy thuật toán là được.

Tất nhiên, việc cài đặt thuật toán còn nhiều chi tiết cần làm rõ, đó là nội dung chính của bài viết này. Nhưng trước hết, ta cần khảo sát kết quả thu được sau khi gọi thuật toán, xem thuật toán lưu trữ nhóm dưới cấu trúc nào và có thể giải quyết những bài toán truy vấn nào. Để làm được điều đó, cần làm rõ một số khái niệm.

### Dãy ổn định hóa

Giả sử gọi thuật toán trên nhóm $G=\langle S\rangle$ tổng cộng $k$ lần; và ở lần gọi thứ $i$, đầu vào là tập hoán vị $S^{(i-1)}$, điểm tìm được là $\beta_i$, hệ đại diện lớp kề thu được là $T_i$, và tập sinh của nhóm ổn định hóa thu được là $S^{(i)}$. Nếu ký hiệu $G^{(i)}=\langle S^{(i)}\rangle$, thì thuật toán thực chất đã thu được một dãy nhóm con

$$
G=G^{(0)}> G^{(1)}>\cdots> G^{(k-1)}> G^{(k)}=\{e\}.
$$

Hơn nữa, mỗi nhóm con trong dãy đều là một nhóm ổn định hóa

$$
G^{(i)}=G_{\beta_1,\cdots,\beta_i}.
$$

Do đó, thuật toán Schreier–Sims có thể được xem là đang tính một **dãy ổn định hóa** (stabilizer chain) như vậy.

### Cơ sở và tập sinh mạnh

Nếu tập con $B$ của tập $X$ thỏa mãn $G_B=\{e\}$, thì $B$ được gọi là một **cơ sở** (base) của nhóm hoán vị $G$. Rõ ràng, thuật toán trên thu được một cơ sở $B=\{\beta_1,\cdots,\beta_k\}$. Điều này có nghĩa là kết quả tác động của một hoán vị $g\in G$ lên các điểm này sẽ xác định duy nhất hoán vị đó trong nhóm $G$. Hơn nữa, cơ sở mà thuật toán xuất ra còn thỏa mãn điều kiện

$$
G^{(i-1)}=G_{\beta_1,\cdots,\beta_{i-1}}>G_{\beta_1,\cdots,\beta_{i-1},\beta_i}=G^{(i)}.
$$

Điều này nói lên rằng mỗi điểm trong cơ sở đều chứa thông tin hữu ích về các phần tử trong nhóm. Một cơ sở như vậy được gọi là **không dư thừa** (nonredundant). Thuật toán luôn xuất ra cơ sở không dư thừa. Dãy ổn định hóa tương ứng với cơ sở như vậy là giảm ngặt.

Đồng thời, hợp của các tập sinh mà thuật toán thu được

$$
\bar S=\bigcup_{i=0}^kS^{(i)}
$$

cũng là một tập sinh của nhóm $G$, và thỏa mãn $\langle\bar S\cap G^{(i)}\rangle = G^{(i)}$. Tập sinh thỏa mãn điều kiện này được gọi là **tập sinh mạnh** (strong generating set) của nhóm $G$ đối với cơ sở $B$. Do đó, thuật toán Schreier–Sims cũng có thể được xem là đang tính **cơ sở và tập sinh mạnh** (base and strong generating set, BSGS) của nhóm $G$. Cách nói này tương đương với cách nói dãy ổn định hóa, và bài viết này sẽ không phân biệt giữa hai cách gọi.

Tất nhiên, thuật toán cũng thu được một loạt quỹ đạo $\Delta_i=\beta_{i}^{G^{(i-1)}}$ và các hệ đại diện lớp kề $T_i$ tương ứng. Các quỹ đạo này được gọi là **quỹ đạo cơ sở** (basic orbits) của nhóm $G$. Khi bài viết nhắc đến dãy ổn định hóa hoặc cơ sở và tập sinh mạnh của nhóm $G$, luôn mặc định rằng các quỹ đạo cơ sở và hệ đại diện lớp kề tương ứng cũng đã được tính cùng lúc.

### Cấu trúc dữ liệu

Bài viết này sẽ cung cấp một loạt mã giả. Trong mã giả, dãy ổn định hóa (hoặc cơ sở và tập sinh mạnh) của nhóm được lưu trữ trong cấu trúc dữ liệu $C$:

$$
C=(S,\Delta,T,C').
$$

Các thành viên dữ liệu trong cấu trúc này lần lượt là tập sinh $S$ của nhóm hiện tại, quỹ đạo cơ sở $\Delta$, hệ đại diện lớp kề $T$ tương ứng và nhóm ổn định hóa $C'$ được lưu dưới dạng cấu trúc con lồng nhau. Tất nhiên, nhóm ổn định hóa $C'$ cũng là một cấu trúc như vậy. Toàn bộ nhóm thực tế được lưu trong một cấu trúc phân tầng, mỗi tầng mô tả một nhóm trong dãy ổn định hóa. Tầng trong cùng là một cấu trúc rỗng, biểu diễn $G^{(k)}=\{e\}$.

Trong mã giả, các thành viên trong cấu trúc dữ liệu này có thể được truy cập lần lượt bằng $C.generators$, $C.orbit$, $C.transversal$ và $C.next$. Phần tử đầu tiên của quỹ đạo $C.orbit[0]$ mặc định là điểm $\beta$ trong cơ sở, còn phần tử đại diện lớp kề tương ứng $C.transversal[\beta]$ mặc định là phép đồng nhất $e$. Lưu ý rằng mặc dù ở đây dùng chỉ số mảng để truy cập các phần tử trong quỹ đạo và hệ đại diện lớp kề, nhưng chúng không nhất thiết phải được lưu dưới dạng mảng, mà nên hiểu là chúng cung cấp phương thức truy cập phần tử đầu quỹ đạo và tra cứu phần tử đại diện lớp kề tương ứng theo một điểm trong quỹ đạo. Chi tiết cài đặt cụ thể sẽ được bàn luận ở phần sau.

### Ứng dụng

Sau khi có được cơ sở và tập sinh mạnh của nhóm, ta có thể giải quyết một loạt các bài toán truy vấn về nhóm. Trong số đó, cơ bản nhất và cũng thường gặp nhất trong lập trình thi đấu là bài toán truy vấn bậc của nhóm và bài toán kiểm tra xem một hoán vị có thuộc nhóm đã cho hay không.

#### Bậc của nhóm

Nếu đã biết cơ sở và tập sinh mạnh của nhóm $G$, áp dụng định lý Lagrange và định lý quỹ đạo – ổn định hóa, ta biết bậc của nhóm $G$ có thể được tính là

$$
|G|=\prod_{i=1}^k[G^{(i-1)}:G^{(i)}]=\prod_{i=1}^k[G^{(i-1)}:G^{(i-1)}_{\beta_i}]=\prod_{i=1}^k|T_i|.
$$

Vì vậy, chỉ cần nhân kích thước của tất cả các hệ đại diện lớp kề $T_i$ (hoặc tương đương, độ dài của các quỹ đạo cơ sở $\Delta_i$) lại với nhau là thu được bậc của nhóm $G$.

#### Kiểm tra thành viên

Khi đã biết cơ sở và tập sinh mạnh của nhóm $G$, ta cũng có thể xác định xem một hoán vị $h$ có thuộc nhóm $G$ hay không. Bài toán này được gọi là **kiểm tra thành viên** (membership testing).

Bài toán này có thể được giải quyết bằng đệ quy. Để kiểm tra $h\in G^{(i-1)}$, trước tiên cần tìm phần tử đại diện $t\in T_i$ của lớp kề của $G^{(i)}$ chứa $h$. Nếu tìm được, đặt $h'=ht^{-1}$, khi đó $h=h't$ và $h\in G^{(i-1)}$ tương đương với $h'\in G^{(i)}$; bài toán được quy về kiểm tra $h'\in G^{(i)}$. Nếu không tìm được $t$ như vậy, hoặc đã đệ quy đến $G^{(k)}=\{e\}$ mà $h\neq e$, thì có thể kết luận $h\notin G$. Thực ra, quá trình này không chỉ xác định $h\in G$, mà trong trường hợp $h\in G$, nó còn có thể biểu diễn $h$ thành tích của một dãy các phần tử đại diện lớp kề $t_k\cdots t_2t_1$, trong đó $t_i\in T_i$. Đối với các phần tử trong nhóm $G$, cách biểu diễn này tồn tại và duy nhất. Điều này một lần nữa chứng minh công thức tính bậc của nhóm ở trên là đúng.

Bây giờ viết quá trình đó thành mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm }\textrm{MembershipTest}(C,h):\\
\textbf{Input. }\textrm{A stabilizer chain }C\textrm{ for a group }G\textrm{ and a permutation }h.\\
\textbf{Output. }\textrm{Whether }h\in G.\\
\textbf{Method.}\\
\begin{array}{ll}
1  & \textbf{while }C\textrm{ is not empty }\\
2  & \qquad \beta \leftarrow C.orbit[0]\\
3  & \qquad \delta \leftarrow \beta^h\\
4  & \qquad \textbf{if }\delta\in C.orbit\textbf{ then}\\
5  & \qquad \qquad t \leftarrow C.transversal[\delta]\\
6  & \qquad \qquad h \leftarrow ht^{-1}\\
7  & \qquad \textbf{else }\\
8  & \qquad \qquad \textbf{return }\textrm{false}\\
9  & \qquad \textbf{end if}\\
10 & \qquad C \leftarrow C.next\\
11 & \textbf{end while}\\
12 & \textbf{return }h=e
\end{array}
\end{array}
$$

Ở phần sau ta sẽ thấy bài toán kiểm tra thành viên cũng là một thành phần quan trọng trong việc cài đặt thuật toán Schreier–Sims được thảo luận trong bài viết này.

## Tính toán quỹ đạo, hệ đại diện lớp kề và nhóm ổn định hóa

Để cài đặt thuật toán Schreier–Sims, trước tiên cần giải quyết bài toán con sau:[^orbit-algo]

-   Cho tập sinh $S$ của nhóm $G$ và một điểm $\beta$, làm thế nào để tìm quỹ đạo $\beta^G$, hệ đại diện lớp kề $T$ tương ứng và tập sinh của nhóm ổn định hóa $G_\beta$?

Đây chính là vấn đề cần giải quyết trong mục này.

### Lưu trữ quỹ đạo và hệ đại diện lớp kề

Để tìm quỹ đạo và hệ đại diện lớp kề, chỉ cần tìm kiếm trực tiếp là được. Mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm }\textrm{OrbitTransversal}(S,\beta):\\
\textbf{Input. }\textrm{A generating set }S\textrm{ for a group }G\textrm{ and a point }\beta.\\
\textbf{Output. }\textrm{The orbit }\Delta=\beta^G\textrm{ and the transversal }T.\\
\textbf{Method.}\\
\begin{array}{ll}
1  & \Delta \leftarrow [\beta]\\
2  & T[\beta] \leftarrow e\\
3  & \textbf{for }\delta\in\Delta\\
4  & \qquad \textbf{for }s\in S\\
5  & \qquad \qquad \gamma \leftarrow \delta^s\\
6  & \qquad \qquad \textbf{if }\gamma\notin\Delta\textbf{ then}\\
7  & \qquad \qquad \qquad\textrm{append }\gamma\textrm{ to }\Delta\\
8  & \qquad \qquad \qquad T[\gamma] \leftarrow T[\delta]\cdot s\\
9  & \qquad \qquad \textbf{end if}\\
10 & \qquad \textbf{end for}\\
11 & \textbf{end for}\\
12 & \textbf{return }\Delta, T
\end{array}
\end{array}
$$

Khi cài đặt, có thể dùng tìm kiếm theo chiều rộng (BFS) hoặc tìm kiếm theo chiều sâu (DFS). Số trạng thái được duyệt trong quá trình tìm kiếm là $|S||T|$; chỉ cần lưu trữ hợp lý quỹ đạo và hệ đại diện lớp kề thì độ phức tạp thời gian sẽ chấp nhận được.

Vì trong ngữ cảnh nhóm hoán vị, quỹ đạo chẳng qua là một tập hợp có tối đa $n$ điểm, nên để thực hiện hiệu quả các thao tác tìm kiếm và thêm phần tử, có thể sử dụng mảng giá trị boolean hoặc tập hợp không thứ tự (unordered set) để lưu trữ. Như vậy độ phức tạp thời gian của cả hai thao tác đều là $O(1)$, còn tổng không gian sử dụng là $O(n)$. Tất nhiên, tùy vào cách cài đặt hệ đại diện lớp kề, có thể cần đánh dấu thêm vị trí của phần tử đầu tiên.

Vấn đề nằm ở chỗ sử dụng cấu trúc dữ liệu nào để lưu trữ hệ đại diện lớp kề $T$ tương ứng.

#### Lưu trữ trực tiếp

Cách đơn giản nhất tất nhiên là lưu trực tiếp từng phần tử $t$ trong hệ đại diện lớp kề $T$. Một hoán vị đơn lẻ được lưu dưới dạng [ký hiệu một dòng](../permutation.md#ký-hiệu-một-dòng) cần không gian đúng bằng $n$, nên độ phức tạp không gian để lưu hệ đại diện lớp kề theo cách này là $O(|T|n)$. Ưu điểm của cách làm này là độ phức tạp thời gian để truy cập một phần tử đại diện lớp kề đơn lẻ là $O(1)$, đổi lại độ phức tạp thời gian để tính toán các phần tử đại diện lớp kề này lần đầu là $O(|T|n)$.

#### Cây Schreier

Một cách làm phổ biến khác là dùng cấu trúc dạng cây để lưu trữ hệ đại diện lớp kề. Nó được gọi là **cây Schreier** (Schreier tree) hoặc **vector Schreier** (Schreier vector)[^schreier-vector]. Cây này lấy $\beta$ làm gốc và lấy các phần tử $\delta$ trong quỹ đạo $\Delta$ làm đỉnh. Mỗi khi thu được một đỉnh mới $\gamma=\delta^s$ trong quá trình tìm kiếm, ta nối một cạnh từ đỉnh cũ $\delta$ đến đỉnh mới $\gamma$, trên cạnh ghi lại chỉ số (hoặc con trỏ) của hoán vị $s$ trong tập sinh $S$. Vì đã lưu trữ tập sinh rồi, độ phức tạp không gian phụ thêm để lưu hệ đại diện lớp kề chỉ là $O(|T|)$. Khi $n$ rất lớn, cách này giúp tiết kiệm không gian hiệu quả, và độ phức tạp tính toán lần đầu là $O(|T|)$. Tuy nhiên, mỗi lần lấy một phần tử đại diện lớp kề đều phải duyệt các cạnh trên đường đi từ đỉnh đó về gốc để tính lại phần tử đại diện lớp kề, nên độ phức tạp thời gian phụ thuộc rất lớn vào độ sâu của cây Schreier. Trong trường hợp tổng quát, độ sâu của cây có thể đạt tới mức $O(n)$.

Khi cài đặt, cần cân nhắc giữa độ phức tạp thời gian và không gian của thuật toán dựa trên tình huống thực tế. Đối với các tình huống thường gặp trong lập trình thi đấu, $n$ thường không lớn, không gian dư dả, còn độ phức tạp thời gian mới thường là nút thắt cổ chai. Ở phần sau ta sẽ thấy bước tốn thời gian nhất của thuật toán Schreier–Sims lại cần truy cập các phần tử đại diện lớp kề rất nhiều lần, do đó lưu trữ trực tiếp thường tối ưu hơn. Tuy nhiên, trong một số ứng dụng mà $n$ rất lớn và bộ nhớ bị hạn chế, có thể cần dùng cây Schreier để lưu hệ đại diện lớp kề. Trong trường hợp đó, để tránh cây Schreier quá sâu, các nhà nghiên cứu đã đề xuất nhiều phương pháp giúp tái cấu trúc thành cây Schreier nông hơn khi cây trở nên quá sâu. Bạn đọc quan tâm có thể tham khảo các tài liệu ở cuối bài.

Trong mã giả, bài viết này sẽ không phân biệt cách cài đặt cụ thể của hệ đại diện lớp kề, mà chỉ giả sử cấu trúc dữ liệu lưu trữ hệ đại diện lớp kề $T$ có hỗ trợ thao tác truy cập và sửa đổi phần tử đại diện lớp kề $T[\delta]$ tương ứng với phần tử quỹ đạo $\delta\in\Delta$.

### Bổ đề Schreier

Sau khi thu được quỹ đạo $\beta^G$ và hệ đại diện lớp kề $T$, bổ đề Schreier tiếp tục cung cấp phương pháp để tìm tập sinh của nhóm ổn định hóa $G_\beta$.

???+ note "Bổ đề Schreier"
    Cho nhóm $G=\langle S\rangle$ có nhóm con $H\le G$. Giả sử $T$ là hệ đại diện lớp kề (phải) của nhóm con $H$, với $e\in T$[^schreier-lemma-unity], và ký hiệu phần tử đại diện $t\in T$ của lớp kề chứa $g\in G$ là $\overline g$. Khi đó, tập hợp
    
    $$
    U=\{ts(\overline{ts})^{-1}:t\in T,s\in S\}
    $$
    
    là một tập sinh của nhóm con $H$. Các phần tử của nó được gọi là **phần tử sinh Schreier** (Schreier generator) của nhóm con $H$.

??? note "Chứng minh"
    Trước hết, theo định nghĩa phần tử đại diện lớp kề, ta có $ts(\overline{ts})^{-1}\in H$ đúng với mọi $t\in T,s\in S$, do đó $\langle U\rangle\subseteq H$.
    
    Ngược lại, với bất kỳ $h\in H$, vì $S$ là tập sinh của $G\ge H$, tất yếu tồn tại một dãy $s_i\in S\cup S^{-1}$ sao cho
    
    $$
    h=s_1s_2\cdots s_r
    $$
    
    đúng. Đặt $t_1=e$, và định nghĩa đệ quy $t_{i+1}=\overline{t_is_i}\in T$, khi đó ta có
    
    $$
    \begin{aligned}
    h&=\left(t_1s_1t_2^{-1}\right)\left(t_2s_2t_3^{-1}\right)\cdots\left(t_rs_rt_{r+1}^{-1}\right)t_{r+1}.
    \end{aligned}
    $$
    
    Mà với mỗi $i=1,2,\cdots,r$ đều có $t_is_it_{i+1}^{-1}=t_is_i(\overline{t_is_i})^{-1}\in U\cup U^{-1}\subseteq H$, nên suy ra $t_{r+1}\in H$. Nhưng $H\cap T=\{e\}$, vì vậy $t_{r+1}=e$. Điều này chứng tỏ mọi $h\in H$ đều có thể viết dưới dạng tích của một dãy $u_i=t_is_it_{i+1}^{-1}\in U\cup U^{-1}$, tức là $U$ sinh ra $H$.

Vì nhóm con tương ứng với hệ đại diện lớp kề $T$ chính là nhóm ổn định hóa $G_\beta$, nên sau khi tìm được hệ đại diện lớp kề $T$, kết hợp với tập sinh $S$ của nhóm $G$ ta sẽ thu được tập sinh của nhóm ổn định hóa $G_\beta$.

### Thuật toán

Chỉ cần chỉnh sửa nhẹ mã giả ở trên là ta có thể đồng thời tính được quỹ đạo, hệ đại diện lớp kề và tập sinh của nhóm ổn định hóa tương ứng:

$$
\begin{array}{l}
\textbf{Algorithm }\textrm{OrbitTransversalStabilizer}(S,\beta):\\
\textbf{Input. }\textrm{A generating set }S\textrm{ for a group }G\textrm{ and a point }\beta.\\
\textbf{Output. }\textrm{The orbit }\Delta=\beta^G\textrm{, the transversal }T\textrm{, and a}\\
\qquad\textrm{ generating set }S'\textrm{ for the stabilizer }G_\beta.\\
\textbf{Method.}\\
\begin{array}{ll}
1  & \Delta \leftarrow [\beta]\\
2  & T[\beta] \leftarrow e\\
3  & S' \leftarrow [e]\\
4  & \textbf{for }\delta\in\Delta\\
5  & \qquad \textbf{for }s\in S\\
6  & \qquad \qquad \gamma \leftarrow \delta^s\\
7  & \qquad \qquad \textbf{if }\gamma\notin\Delta\textbf{ then}\\
8  & \qquad \qquad \qquad\textrm{append }\gamma\textrm{ to }\Delta\\
9  & \qquad \qquad \qquad T[\gamma] \leftarrow T[\delta]\cdot s\\
10 & \qquad \qquad \textbf{else} \\
11 & \qquad \qquad \qquad \textrm{append }T[\delta]\cdot s\cdot T[\gamma]^{-1}\textrm{ to }S'\\
12 & \qquad \qquad \textbf{end if}\\
13 & \qquad \textbf{end for}\\
14 & \textbf{end for}\\
15 & \textbf{return }\Delta, T, S'
\end{array}
\end{array}
$$

Trong mã giả, với mỗi cặp $(\delta,s)$, chỉ khi không sinh ra phần tử mới trong quỹ đạo thì $t_\delta st_{\delta^s}^{-1}$ mới là phần tử sinh Schreier mới; nếu không, nó chính là phép đồng nhất $e$. Do đó, số phần tử sinh Schreier thực tế được sinh ra trong thuật toán (không tính phép đồng nhất ban đầu) nhiều nhất chỉ có

$$
|S||T|-(|T|-1) = (|S|-1)|T|+1
$$

phần tử. Trong trường hợp tổng quát, cận trên này là chặt[^upper-bound]. Tuy nhiên, đối với các nhóm hữu hạn thực tế cần xử lý, cận trên này khá lỏng lẻo: phần lớn các phần tử sinh Schreier mới thu được đều trùng lặp với các phần tử sinh trước đó, hoặc có thể được hợp thành từ các phần tử sinh trước đó.

Vì quy trình cơ bản của thuật toán Schreier–Sims có thể cài đặt bằng cách gọi đệ quy thuật toán tính quỹ đạo và nhóm ổn định hóa nói trên, nên thực ra đến đây ta đã có một cách cài đặt ngây thơ của thuật toán Schreier–Sims. Tuy nhiên, nếu không tiến hành sàng lọc, kích thước của các phần tử sinh Schreier sẽ tăng theo cấp số nhân: áp dụng liên tiếp $|S^{(i)}|=O(|S^{(i-1)}||T_i|)$ ta thấy kích thước tập sinh của nhóm ổn định hóa trong cùng sẽ đạt tới $O(|S||G|)$. Điều này rõ ràng kém hiệu quả một cách phi lý, bởi nhóm ổn định hóa trong cùng chỉ là $\{e\}$.

Công trình của Sims đã đưa ra phương pháp giới hạn tốc độ tăng kích thước của các phần tử sinh Schreier, đảm bảo kích thước của tập sinh mạnh $\bar S$ thu được cuối cùng là $O(n^2)$. Nhờ đó có thể tính cơ sở và tập sinh mạnh trong thời gian đa thức.

## Thuật toán Schreier–Sims

Để giải quyết vấn đề trên, mục này thảo luận về một cách cài đặt gia tăng (incremental) của thuật toán Schreier–Sims, sao cho kích thước tập sinh mạnh thu được là $O(n^2)$.

### Sàng lọc

Tối ưu cốt lõi của thuật toán Schreier–Sims đối với thuật toán ngây thơ ở trên rất súc tích: nó yêu cầu trước khi thêm bất kỳ phần tử sinh Schreier nào vào tập sinh của nhóm ổn định hóa, phần tử đó đều phải trải qua **sàng lọc** (sifting). Sàng lọc nghĩa là trước tiên kiểm tra xem phần tử sinh Schreier mới đã nằm trong nhóm con được sinh bởi các phần tử sinh hiện có hay chưa, rồi chỉ thêm những phần tử chưa tồn tại. Để làm việc này, chỉ cần sử dụng thuật toán kiểm tra thành viên $\textrm{MembershipTest}(C,h)$ ở phần trước.

Tuy nhiên, điều kiện tiên quyết để làm được điều này là dựa trên các phần tử sinh Schreier đã tạo ra của nhóm hiện tại, ta phải dựng sẵn dãy ổn định hóa (hoặc cơ sở và tập sinh mạnh) cho nhóm do chúng sinh ra. Điều đó có nghĩa là mỗi khi thêm một phần tử sinh Schreier mới vào tập sinh của nhóm ổn định hóa, đều cần cập nhật động dãy ổn định hóa ở các tầng bên trong để phục vụ cho những lần sàng lọc sau. Nhưng mỗi lần chèn một phần tử sinh ở tầng hiện tại có thể tạo ra nhiều phần tử sinh Schreier, từ đó có thể cập nhật cấu trúc bên trong nhiều lần; và mỗi lần cập nhật cấu trúc bên trong lại có thể kéo theo nhiều lần cập nhật ở các cấu trúc sâu hơn nữa.

Tưởng chừng như vấn đề bùng nổ theo cấp số nhân đã nêu vẫn còn đó. Nhưng thực tế không phải vậy. Vì đã sàng lọc trước, một tầng cấu trúc chỉ được cập nhật khi phần tử sinh chuẩn bị thêm vào thực sự làm mở rộng nhóm ở tầng đó. Điều này cho thấy số lần cập nhật của một tầng cấu trúc thực chất bằng số lần nhóm lưu trong tầng đó tăng lên ngặt. Mà một nhóm có kích thước $|G|$ có độ dài dãy nhóm con tối đa là $\log_2|G|$; bởi định lý Lagrange đảm bảo rằng mỗi khi độ dài dãy nhóm con tăng thêm 1, kích thước nhóm ít nhất phải tăng gấp đôi. Điều này chứng tỏ một tầng cấu trúc chỉ được cập nhật tối đa $\log_2|G|$ lần, do đó kích thước của tập sinh mạnh $\bar S$ thu được cuối cùng là $O(|B|\log|G|)$.

Ước lượng này còn có thể cải thiện thêm nữa. Vì nhóm $G$ xuất hiện ở đây được biết là nhóm con của nhóm đối xứng bậc $n$ là $S_n$, nên độ dài dãy nhóm con của $G$ không vượt quá độ dài dãy nhóm con của $S_n$. Có thể chứng minh[^subgroup-chain] rằng độ dài dãy nhóm con tăng ngặt của $S_n$ không vượt quá $3n/2$. Điều này có nghĩa là số lần cập nhật một tầng cấu trúc thực chất là $O(n)$. Rõ ràng kích thước của cơ sở cũng không vượt quá $n$. Vì vậy, kích thước của tập sinh mạnh $\bar S$ thu được cuối cùng là $O(n^2)$.

Phương pháp sàng lọc vừa đề cập là do Sims đề xuất, còn gọi là sàng Sims (Sims filter). Ngoài ra còn có một phương pháp sàng lọc phức tạp hơn do Jerrum đề xuất, gọi là [Sàng Jerrum](https://groupprops.subwiki.org/w/index.php?title=Jerrum%27s_filter) (Jerrum filter), giúp đảm bảo kích thước tập sinh mạnh thu được là $O(n)$. Bạn đọc quan tâm có thể tự tìm hiểu thêm.

Đối với quá trình sàng lọc, có một tối ưu nhỏ là trong cài đặt của $\textrm{MembershipTest}(C,h)$, ta không xuất ra giá trị boolean mà xuất ra «phần dư sau sàng»[^siftee] $h$ thu được cuối cùng (tức là thay dòng $8$ và dòng $12$ trong mã giả bằng $\textbf{return }h$). Nếu «phần dư sau sàng» $h\neq e$, nghĩa là kiểm tra thành viên thất bại, lúc này có thể thêm trực tiếp «phần dư sau sàng» $h$ thay vì $h$ ban đầu vào tầng hiện tại. «Phần dư sau sàng» $h$ ở đây đã khử đi một số nhân tử là phần tử đại diện lớp kề, nên làm dịch chuyển ít phần tử hơn, giúp giảm khối lượng tính toán cục bộ. Tối ưu này không ảnh hưởng đến độ phức tạp tổng thể.

### Quy trình

Bây giờ có thể mô tả quy trình cụ thể của thuật toán Schreier–Sims: trước tiên, khởi tạo một cấu trúc rỗng $C$ để lưu trữ dãy ổn định hóa của nhóm. Sau đó, lần lượt thêm từng phần tử sinh trong tập sinh $S$ vào cấu trúc $C$; cấu trúc $C$ thu được cuối cùng chính là dãy ổn định hóa của nhóm $\langle S\rangle$. Mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm }\textrm{SchreierSims}(S):\\
\textbf{Input. }\textrm{A generating set }S\textrm{ for a group }G.\\
\textbf{Output. }\textrm{The stabilizer chain }C\textrm{ for the group }G.\\
\textbf{Method.}\\
\begin{array}{ll}
1  & C \leftarrow []\\
2  & \textbf{for }s\in S\\
3  & \qquad C \leftarrow \textrm{Extend}(C,s)\\
4  & \textbf{end for}\\
5  & \textbf{return }C
\end{array}
\end{array}
$$

Cốt lõi của thuật toán nằm ở bước thêm phần tử sinh mới $s$ vào $C$ hiện tại, tức là chương trình con $\textrm{Extend}(C,s)$. Như đã trình bày ở trên, cả trước và sau khi thêm hoán vị $s$ đều phải đảm bảo $C$ là một dãy ổn định hóa. Vì vậy, trước khi thêm hoán vị $s$, có thể tiến hành sàng lọc trước. Nếu phát hiện $s$ chưa nằm trong nhóm hiện có, ta tính toán **gia tăng** quỹ đạo, phần tử đại diện lớp kề và phần tử sinh Schreier. Chữ «gia tăng» ở đây có nghĩa là những gì đã tính rồi thì không tính lại nữa. Chỉ như vậy mới đảm bảo được độ phức tạp đúng.

Xét cách chuyển đổi $\textrm{OrbitTransversalStabilizer}(S,\beta)$ sang phiên bản gia tăng. Không gian trạng thái tìm kiếm của thuật toán là $\Delta\times S$. Sau khi thêm phần tử sinh mới $s$, không gian trạng thái sẽ trở thành $\Delta'\times\left(S\cup\{s\}\right)$. Hiệu của hai tập này là

$$
\left(\Delta\times\{s\}\right)\cup\left((\Delta'\setminus\Delta)\times \left(S\cup\{s\}\right)\right).
$$

Điều này có nghĩa là khi thêm phần tử sinh mới $s$, trước tiên cần tính các phép hợp thành giữa phần tử sinh mới $s$ với quỹ đạo cũ và các phần tử đại diện lớp kề tương ứng; nếu trong quá trình này thu được thêm các phần tử mới của quỹ đạo, thì lại tiếp tục xét các phép hợp thành giữa những phần tử mới đó với tất cả các phần tử sinh (cả cũ lẫn mới); lặp lại quá trình cho đến khi quỹ đạo không mở rộng thêm nữa.

Mã giả cho việc thêm hoán vị $g$ vào cấu trúc $C$ như sau:

$$
\begin{array}{l}
\textbf{Algorithm }\textrm{Extend}(C,g):\\
\textbf{Input. }\textrm{A stabilizer chain }C\textrm{ for the group generated by }S\textrm{ and a}\\
\qquad \textrm{permutation }g.\\
\textbf{Output. }\textrm{A stabilizer chain }C\textrm{ for the group generated by }S\cup\{g\}.\\
\textbf{Method.}\\
\begin{array}{ll}
1  & \textbf{if }\textrm{MembershipTest}(C,g)\textrm{ is passed}\textbf{ then}\\
2  & \qquad \textbf{return }C\\
3  & \textbf{end if}\\
4  & \textbf{if }C\textrm{ is empty}\textbf{ then}\\
5  & \qquad \beta \leftarrow \textrm{an element moved by }g\\
6  & \qquad C.orbit[0] \leftarrow \beta \\
7  & \qquad C.transversal[\beta] \leftarrow e\\
8  & \textbf{end if}\\
9  & \textrm{append }g\textrm{ to }C.generators\\
10 & \Delta \leftarrow \textrm{a copy of }C.orbit \\
11 & \textbf{for }\delta\in\Delta \\
12 & \qquad \gamma \leftarrow \delta^g \\
13 & \qquad \textbf{if }\gamma\notin C.orbit\textbf{ then}\\
14 & \qquad \qquad \textrm{append }\gamma\textrm{ to }C.orbit\\
15 & \qquad \qquad C.transversal[\gamma] \leftarrow C.transversal[\delta]\cdot g\\
16 & \qquad \textbf{else}\\
17 & \qquad \qquad s'\leftarrow C.transversal[\delta]\cdot g\cdot C.transversal[\gamma]^{-1}\\
18 & \qquad \qquad C.next \leftarrow \textrm{Extend}(C.next, s')\\
19 & \qquad \textbf{end if}\\
20 & \textbf{end for} \\
21 & \textbf{for }\delta\in C.orbit\setminus\Delta \\ 
22 & \qquad \textbf{for }s\in C.generators \\
23 & \qquad \qquad \gamma \leftarrow \delta^s \\
24 & \qquad \qquad \textbf{if }\gamma\notin C.orbit\textbf{ then}\\
25 & \qquad \qquad \qquad \textrm{append }\gamma\textrm{ to }C.orbit\\
26 & \qquad \qquad \qquad C.transversal[\gamma] \leftarrow C.transversal[\delta]\cdot s\\
27 & \qquad \qquad \textbf{else}\\
28 & \qquad \qquad \qquad s'\leftarrow C.transversal[\delta]\cdot s\cdot C.transversal[\gamma]^{-1}\\
29 & \qquad \qquad \qquad C.next \leftarrow \textrm{Extend}(C.next, s')\\
30 & \qquad \qquad \textbf{end if}\\
31 & \qquad \textbf{end for}\\
32 & \textbf{end for} \\
33 & \textbf{return }C
\end{array}
\end{array}
$$

Như vậy ta đã thu được thuật toán Schreier–Sims hoàn chỉnh.

### Một cách cài đặt khác

Cách cài đặt trên đã chính xác, nhưng các dòng $12\sim 19$ và $23\sim 30$ hơi bị lặp lại. Dựa trên điều đó, trong bài báo của mình, Knuth đã đề xuất một cách cài đặt đệ quy súc tích hơn. Cách làm của ông là coi phần lặp lại này như việc cập nhật hệ đại diện lớp kề (và quỹ đạo). Mỗi lần cập nhật hệ đại diện lớp kề đều phải hợp thành với tất cả các phần tử sinh, và tùy thuộc vào việc có sinh ra phần tử đại diện lớp kề mới hay không mà quyết định gọi đệ quy chính nó hay gọi thủ tục thêm phần tử sinh. Mã giả như sau:

$$
\begin{array}{l}
\textbf{Algorithm }\textrm{Extend}(C,g):\\
\textbf{Input. }\textrm{A stabilizer chain }C\textrm{ for the group generated by }S\textrm{ and a}\\
\qquad \textrm{permutation }g.\\
\textbf{Output. }\textrm{A stabilizer chain }C\textrm{ for the group generated by }S\cup\{g\}.\\
\textbf{Method.}\\
\begin{array}{ll}
1  & \textbf{if }\textrm{MembershipTest}(C,g)\textrm{ is passed}\textbf{ then}\\
2  & \qquad \textbf{return }C\\
3  & \textbf{end if}\\
4  & \textbf{if }C\textrm{ is empty}\textbf{ then}\\
5  & \qquad \beta \leftarrow \textrm{an element moved by }g\\
6  & \qquad C.orbit[0] \leftarrow \beta \\
7  & \qquad C.transversal[\beta] \leftarrow e\\
8  & \textbf{end if}\\
9  & \textrm{append }g\textrm{ to }C.generators\\
10 & \textbf{for }t\in\textrm{a copy of }C.transversal\\
11 & \qquad \textrm{ExtendTransversal}(C,t\cdot g)\\
12 & \textbf{end for}\\
13 & \textbf{return }C
\end{array}\\
\\
\textbf{Sub-Algorithm }\textrm{ExtendTransversal}(C,t):\\
\textbf{Method.}\\
\begin{array}{ll}
1  & \beta \leftarrow C.orbit[0]\\
2  & \gamma \leftarrow \beta^t\\
3  & \textbf{if }\gamma\notin C.orbit\textbf{ then}\\
4  & \qquad \textrm{append }\gamma\textrm{ to }C.orbit\\
5  & \qquad C.transversal[\gamma] \leftarrow t\\
6  & \qquad \textbf{for }s\in C.generators\\
7  & \qquad \qquad \textrm{ExtendTransversal}(C,t\cdot s)\\
8  & \qquad \textbf{end for}\\
9  & \textbf{else}\\
10 & \qquad s' \leftarrow t\cdot C.transversal[\gamma]^{-1}\\
11 & \qquad C.next \leftarrow \textrm{Extend}(C.next,s')\\
12 & \textbf{end if}
\end{array}
\end{array}
$$

So sánh mã giả ở đây với mục trước, ta có thể thấy nó hoàn toàn đúng đắn. Hơn nữa, độ phức tạp của cả hai cũng không có gì khác biệt. Lưu ý rằng dòng $10$ của $\textrm{Extend}$ chỉ duyệt hệ đại diện lớp kề tại thời điểm bắt đầu vòng lặp: các phần tử đại diện lớp kề mới sinh ra trong vòng lặp đã được hợp thành với mọi phần tử sinh trong quá trình đệ quy của $\textrm{ExtendTransversal}$, nên không được duyệt lại.

### Độ phức tạp

Để phân tích độ phức tạp của thuật toán Schreier–Sims, ta cần một số ký hiệu. Giả sử độ dài của hoán vị là $n$, kích thước tập sinh $|S|$ là $m$. Độ dài của cơ sở (không dư thừa) thu được ký hiệu là $|B|$. Ngoài ra, trong nhóm ổn định hóa $G^{(i-1)}$ ở tầng thứ $i$ tính từ ngoài vào trong, số lượng phần tử sinh được ký hiệu là $|S^{(i-1)}|$, và kích thước của hệ đại diện lớp kề (hoặc độ dài quỹ đạo) được ký hiệu là $|T_i|$. Dưới đây ta phân tích độ phức tạp thời gian cần thiết khi sử dụng cách cài đặt gia tăng của thuật toán Schreier–Sims ở trên. Thuật toán chủ yếu chia làm hai phần: sàng lọc, và tính toán quỹ đạo, hệ đại diện lớp kề cùng các phần tử sinh Schreier.

Cả các phần tử sinh đầu vào ban đầu lẫn các phần tử sinh Schreier sinh ra trong thuật toán đều cần được sàng lọc, do đó tổng số lần thực hiện quá trình sàng lọc là $O(\sum_{i=1}^{|B|}|S^{(i-1)}||T_i|+|S|)$. Một lần sàng lọc đơn lẻ cần tính tích hoán vị với $O(|B|)$ phần tử đại diện lớp kề. Giả sử thời gian tính tích với một phần tử đại diện lớp kề đơn lẻ là $\tau$. Khi lưu trữ trực tiếp phần tử đại diện lớp kề, $\tau\in O(n)$; còn khi dùng cây Schreier để lưu phần tử đại diện lớp kề, $\tau\in O(n^2)$. Tổng độ phức tạp thời gian cho việc thực hiện quá trình sàng lọc là $O(\tau|B|\sum_{i=1}^{|B|}|S^{(i-1)}||T_i|+\tau|B||S|)$.

Đối với việc tính toán các thông tin như quỹ đạo, vì là cài đặt gia tăng nên mỗi cặp $(\delta,s)\in\Delta_i\times S^{(i-1)}$ trong không gian trạng thái chỉ được tính tối đa một lần. Đối với việc tính quỹ đạo và hệ đại diện lớp kề, tùy vào cách lưu trữ, độ phức tạp thời gian tính một phần tử đại diện lớp kề có thể là $O(n)$ hoặc $O(1)$. Nhưng dù thế nào, nó cũng không vượt quá độ phức tạp tính phần tử sinh Schreier. Khi lưu trữ trực tiếp, độ phức tạp đó là $O(n)$; khi dùng cây Schreier, độ phức tạp đó là $O(n^2)$. So sánh với tổng độ phức tạp thời gian của quá trình sàng lọc, ta thấy độ phức tạp thời gian tính toán các thông tin này đều không vượt quá độ phức tạp thời gian cần cho sàng lọc. Vì vậy, độ phức tạp thời gian của thuật toán Schreier–Sims chính là $O(\tau|B|\sum_{i=1}^{|B|}|S^{(i-1)}||T_i|+\tau|B||S|)$ như đã rút ra ở đoạn trên.

Về độ phức tạp không gian, cấu trúc dữ liệu thu được cuối cùng của thuật toán lưu trữ $O(\sum_{i=1}^{|B|}|S^{(i-1)}|)$ phần tử sinh và $O(\sum_{i=1}^{|B|}|T_i|)$ phần tử đại diện lớp kề. Nếu sử dụng lưu trữ trực tiếp, cả phần tử sinh và phần tử đại diện lớp kề đều cần không gian $O(n)$; nếu sử dụng cây Schreier, phần tử sinh cần không gian $O(n)$, còn phần tử đại diện lớp kề chỉ cần không gian $O(1)$.

Phần trước đã chỉ ra rằng độ dài dãy nhóm con tăng ngặt trong nhóm đối xứng bậc $n$ là $O(n)$, điều này áp dụng cho cả $|B|$ và $|S^{(i)}|$. Do đó, thuật toán Schreier–Sims lưu trữ trực tiếp hệ đại diện lớp kề có độ phức tạp thời gian là $O(n^5+mn^2)$ và độ phức tạp không gian là $O(n^3)$. Tất nhiên, với trường hợp $\log|G|\in O(n)$, một ước lượng tốt hơn là độ phức tạp thời gian[^knuth-complexity] $O(n^2\log^3|G|+mn\log|G|)$ và độ phức tạp không gian $O(n^2\log|G|)$. Đối với trường hợp tập sinh ngẫu nhiên, thử nghiệm thực tế cho thấy độ phức tạp của thuật toán thấp hơn rõ rệt so với $\Theta(n^5)$, mà vào khoảng $\Theta(n^4)$.

Mặc dù so với lưu trữ trực tiếp, việc dùng cây Schreier sẽ thêm một thừa số $n$ vào độ phức tạp thời gian, nhưng đối với trường hợp $n$ rất lớn mà bản thân nhóm lại nhỏ hơn nhiều so với nhóm đối xứng bậc $n$, độ phức tạp không gian của nó là $O(n\log^2|G|)$, nhỏ hơn nhiều so với $O(n^2\log|G|)$ của lưu trữ trực tiếp. Tuy nhiên, trong lập trình thi đấu, rất hiếm khi gặp trường hợp mà dùng cây Schreier lại tối ưu hơn như vậy.

### Cài đặt tham khảo

Ở đây cung cấp một cài đặt tham khảo của thuật toán Schreier–Sims. Vì kích thước $n$ khá nhỏ, trong cài đặt ta chỉ định trực tiếp cơ sở $B=\{n,n-1,\cdots,1\}$ thay vì để thuật toán tự chọn. Lợi ích của cách làm này là nhóm ở tầng thứ $k$ tính từ trong ra ngoài (không tính cấu trúc rỗng) chỉ làm thay đổi $k$ phần tử đầu tiên, rất thuận tiện cho các tính toán về sau. Một tối ưu khác trong mã nguồn là lưu nghịch đảo của phần tử đại diện lớp kề để đơn giản hóa phép toán hoán vị.

??? example "Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/math/code/schreier-sims/schreier-sims.cpp"
    ```

## Bài tập

-   [LOJ 177. Bậc của nhóm con sinh](https://loj.ac/p/177)
-   [\[WC2017\] Bàn cờ](https://uoj.ac/problem/287)
-   [Permutations](https://codeforces.com/gym/421334/problem/A)
-   [\[Grand Prix of Yekaterinburg 2015\] Problem H. Heimdall](https://disk.yandex.com/i/OfEXXcu-anMHuw)

## Tài liệu tham khảo và chú thích

-   [Schreier–Sims algorithm - Wikipedia](https://en.wikipedia.org/wiki/Schreier%E2%80%93Sims_algorithm)
-   [Sims, Charles C, Computational methods in the study of permutation groups, Computational Problems in Abstract Algebra, pp. 169–183, Pergamon, Oxford, 1970.](https://www.sciencedirect.com/science/article/pii/B9780080129754500205)
-   [Knuth, Donald E. Efficient representation of perm groups, Combinatorica 11 (1991), no. 1, 33–43.](https://arxiv.org/abs/math/9201304)
-   [Ákos Seress, Permutation Group Algorithms, Cambridge University Press](https://www.cambridge.org/core/books/permutation-group-algorithms/199629665EC545A10BCB99FFE6AAFD25)
-   [Alexander Hulpke's Notes on Computational Group Theory](https://www.math.colostate.edu/%7Ehulpke/CGT/cgtnotes.pdf)
-   [Derek Holt's Slides on The Schreier–Sims algorithm for finite permutation groups](https://blogs.cs.st-andrews.ac.uk/codima/files/2015/11/CoDiMa2015_Holt.pdf)
-   [Martin Jaggi, Implementations of 3 Types of the Schreier–Sims Algorithm, MAS334 - Mathematics Computing Project, 2005](https://www.m8j.net/data/List/Files-118/Documentation.pdf)
-   [Henrik Bäärnhielm. The Schreier–Sims algorithm for matrix groups](https://henrik.baarnhielm.net/schreiersims.pdf)

[^knuth-year]: Bài báo của Knuth được xuất bản năm 1991, nhưng cải tiến của ông đã được phổ biến rộng rãi thông qua các hội thảo từ năm 1981. Bài báo được viết dựa trên bài giảng hội thảo của ông.

[^monte-carlo]: Đừng nhầm lẫn với phương pháp Monte Carlo. Thuật toán Monte Carlo ở đây chỉ thuật toán ngẫu nhiên có xác suất sai hằng định và nhỏ tùy ý.

[^orbit-algo]: Bài toán này và các thuật toán trong mục này đều không cần giả thiết tác động nhóm đang xét là tác động hoán vị, do đó có thể áp dụng cho các kịch bản rộng hơn. Chẳng hạn, nếu áp dụng các thuật toán này cho tác động liên hợp, ta cũng có thể tìm được quỹ đạo (lớp liên hợp), hệ đại diện lớp kề và nhóm ổn định hóa (nhóm tâm hóa).

[^schreier-vector]: Vì cấu trúc cây này có thể được cài đặt bằng một mảng các con trỏ trỏ tới nút cha, nên nó còn được gọi là vector Schreier.

[^schreier-lemma-unity]: Điều kiện $e\in T$ này không bắt buộc để bổ đề Schreier đúng.

[^upper-bound]: [Định lý Nielsen–Schreier](https://en.wikipedia.org/wiki/Nielsen%E2%80%93Schreier_theorem) cho biết đối với một [nhóm tự do](https://en.wikipedia.org/wiki/Free_group) sinh bởi $n$ phần tử sinh, nhóm con có chỉ số $k$ của nó là một nhóm tự do sinh bởi $k(n-1)+1$ phần tử sinh.

[^subgroup-chain]: Xem [Cameron, P. J., Solomon, R., & Turull, A. (1989). Chains of subgroups in symmetric groups. Journal of algebra, 127(2), 340-352.](https://www.sciencedirect.com/science/article/pii/0021869389902561)

[^siftee]: Đây không phải là một thuật ngữ quá chặt chẽ; trong các tài liệu tiếng Anh khác nhau, nó có thể được gọi là siftee hoặc sifted element.

[^knuth-complexity]: Cận trên trong bài báo của Knuth còn ít hơn một thừa số logarit nữa, điều này đòi hỏi phải ước lượng cẩn thận hơn độ dài các quỹ đạo cơ sở của dãy ổn định hóa của nhóm.
