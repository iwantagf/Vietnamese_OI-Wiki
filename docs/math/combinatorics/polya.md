author: Wajov, Early0v0, Enter-tainer, Great-designer, iamtwz, Ir1d, MegaOwIer, mgt, StudyingFather, Tiphereth-A, warzone-oier, Xeonacid, c-forrest

Kiến thức tiên quyết: [Hoán vị và chỉnh hợp](../permutation.md)

## Giới thiệu

Định lý đếm Pólya thường được dùng để giải quyết các bài toán đếm liên quan đến tính "khác nhau về bản chất".

???+ info "Bài viết này có thể liên quan đến lý thuyết nhóm"
    Bài viết này có thể đề cập đến các nội dung về lý thuyết nhóm. Chúng tôi sẽ giải thích ngắn gọn các khái niệm lý thuyết nhóm có liên quan để những độc giả chưa quen thuộc vẫn có thể hiểu và áp dụng định lý đếm Pólya. Đối với các trình bày và thảo luận chặt chẽ hơn về lý thuyết nhóm, vui lòng tham khảo các chương [Khái niệm cơ bản về đại số trừu tượng](../algebra/basic.md), [Lý thuyết nhóm](../algebra/group-theory.md), v.v.

??? info "«Nhóm đối xứng không gian», «Nhóm đối xứng» và «Nhóm hoán vị»"
    Trong bài viết này, chúng ta sẽ không thể tránh khỏi việc sử dụng đồng thời tên của ba loại nhóm này. Mặc dù rất dễ gây nhầm lẫn, nhưng chúng thực sự chỉ các khái niệm khác nhau. Với một cấu trúc hình học cho trước, các phép đối xứng trên đó là các phép biến đổi hình học đưa cấu trúc đó về trùng với chính nó, và nhóm đối xứng không gian (symmetry group) là tập hợp tất cả các phép đối xứng này. Nhóm đối xứng (symmetric group) là tập hợp tất cả các phép thế trên một tập hợp cho trước. Nhóm hoán vị (permutation group) là một nhóm con của nhóm đối xứng, tức là một nhóm được tạo thành từ một số (không nhất thiết là tất cả) phép thế. Phần sau sẽ giải thích cách biểu diễn nhóm đối xứng không gian của một cấu trúc hình học dưới dạng nhóm hoán vị và sử dụng nó cho các bài toán đếm.

## Bổ đề Burnside

Đọc thêm: [Bổ đề Burnside](../algebra/group-theory.md#bổ-đề-burnside)

Định lý đếm Pólya là ứng dụng và mở rộng của bổ đề Burnside. Trước khi giới thiệu định lý đếm Pólya, ta cần ôn lại ngắn gọn nội dung của bổ đề Burnside.

Để rút ra quy luật tổng quát, trước tiên hãy xem xét một ví dụ đơn giản.

???+ example "Tô màu vòng cổ"
    Có một chiếc vòng cổ gồm 4 hạt, mỗi hạt có thể có màu đỏ hoặc màu xanh lam. Hãy tính số cách tạo ra các chiếc vòng cổ khác nhau về bản chất. (Hai cách tô màu được coi là giống nhau nếu chúng có thể trùng khít lên nhau thông qua việc xoay vòng cổ.)

??? example "Lời giải và phân tích"
    Bài toán này đủ đơn giản để có thể giải trực tiếp bằng cách duyệt. Có tổng cộng $4$ hạt, mỗi hạt có thể tô $2$ màu, vì vậy có tổng cộng $2^4=16$ cách tô màu cho chiếc vòng cổ. Gom các cách tô màu có thể chuyển hóa cho nhau thông qua phép xoay vào cùng một nhóm, ta thu được tổng cộng $6$ nhóm như hình dưới đây. (Trong đó, mã của mỗi cách tô màu biểu thị màu sắc theo chiều kim đồng hồ bắt đầu từ hạt ở góc dưới bên trái, $B$ là màu xanh lam, $R$ là màu đỏ; các cách tô màu thuộc cùng một nhóm có cùng màu nền.)
    
    ![Tô màu vòng cổ](../images/necklaces.svg)
    
    Từ ví dụ này có thể thấy, để tính số loại cách tô màu khác nhau về bản chất, điều cốt lõi thực chất là biết mỗi loại cách tô giống nhau về bản chất tương ứng với bao nhiêu cách tô màu khác nhau. Nói cách khác, cần xác định rõ kích thước của mỗi nhóm trong hình trên.
    
    Các cách tô màu được xếp vào cùng một nhóm khi và chỉ khi chúng có thể biến đổi qua lại thông qua phép xoay. Có tổng cộng $4$ phép xoay, tức là
    
    $$
    G=\{r_0,r_1,r_2,r_3\},
    $$
    
    lần lượt biểu thị việc xoay $0,1,2,3$ lần. Xoay $0$ lần nghĩa là giữ nguyên tại chỗ.
    
    Trước tiên xét nhóm chứa cách tô màu $RRBB$. Áp dụng bốn phép toán này lên nó, ta lần lượt thu được
    
    $$
    RRBB, RBBR, BBRR, BRRB.
    $$
    
    Bốn cách tô màu này đôi một khác nhau, do đó nhóm này có $4$ phần tử.
    
    Tiếp theo xét nhóm chứa cách tô màu $BRBR$. Tương tự áp dụng bốn phép toán lên nó, ta lần lượt thu được
    
    $$
    BRBR, RBRB, BRBR, RBRB.
    $$
    
    Lúc này, kết quả của việc xoay hai lần trùng với kết quả không xoay, còn xoay ba lần trùng với xoay một lần. Vì vậy, nhóm này chỉ có $2$ phần tử.
    
    Cuối cùng xét nhóm chứa $BBBB$ và $RRRR$. Áp dụng cả bốn phép toán lên chúng đều thu được chính chúng. Do đó, mỗi nhóm này chỉ có $1$ phần tử.
    
    Nếu dùng $x$ để biểu thị một cách tô màu và $Gx$ để biểu thị tập hợp các mã màu có thể thu được sau khi tác động lên $x$, thì từ ví dụ trên có thể rút ra một quy luật: tác động của $G$ lên $x$ tồn tại một "tính tuần hoàn" nhất định.
    
    Giả sử $|G|$ là tổng số phép toán; "tính tuần hoàn" của tác động này có nghĩa là nếu có $m$ phép toán khác nhau trong $G$ biến đổi cách tô màu $x$ thành chính nó, thì kết quả của $x$ dưới các phép toán này sẽ lặp lại $m$ lần. Do đó, cách tô màu $x$ dưới các phép toán này có tổng cộng $|G|/m$ kết quả khác nhau, và đây chính là kích thước của nhóm chứa $x$.
    
    Trong ví dụ này, vì chỉ có phép xoay không lần $r_0$ mới có thể biến $RRBB$ thành chính nó, nên kích thước nhóm chứa nó bằng $4/1=4$; còn phép xoay không lần $r_0$ và hai lần $r_2$ đều biến $BRBR$ thành chính nó, nên kích thước nhóm chứa nó bằng $4/2=2$; bất kể xoay bao nhiêu lần đều biến $BBBB$ thành chính nó, nên kích thước nhóm chứa nó là $4/4=1$.
    
    Trong phần trình bày dưới đây, ký hiệu $G_x$ là tập hợp các phép toán có thể biến $x$ thành chính nó, do đó $|G_x|$ chính là $m$ ở trên. Lúc này, kích thước nhóm chứa $x$ là $|G|/|G_x|$. Để tính số lượng nhóm các cách tô màu, ta chỉ cần duyệt qua mọi cách tô màu có thể $x\in X$, gán cho mỗi cách tô màu $x$ (thuộc nhóm có kích thước $|Gx|$) trọng số $1/|Gx|$, khi đó số lượng nhóm có thể biểu diễn là
    
    $$
    |X/G|=\sum_{x\in X}\frac{1}{|Gx|}=\sum_{x\in X}\frac{|G_x|}{|G|}.
    $$
    
    Hiện tại dạng của biểu thức này chưa thuận tiện để áp dụng. Ký hiệu $gx$ là kết quả khi áp dụng phép toán $g\in G$ lên cách tô màu $x\in X$, khi đó tập $G_x$ mô tả ở trên chính là $\{g\in G:gx=x\}$, vì vậy đổi thứ tự lấy tổng ta có
    
    $$
    \begin{aligned}
    \sum_{x\in X}|G_x| 
    &=\sum_{x\in X}|\{g\in G:gx=x\}|\\
    &=\sum_{x\in X}\sum_{g\in G}[gx=x]\\
    &=\sum_{g\in G}\sum_{x\in X}[gx=x]\\
    &=\sum_{g\in G}|\{x\in X:gx=x\}|\\
    &=\sum_{g\in G}|X^g|.
    \end{aligned}
    $$
    
    Trong đó $[\cdot]$ là dấu ngoặc Iverson. Trong kết quả sau khi đổi thứ tự lấy tổng, $X^g=\{x\in X:gx=x\}$ là tập hợp các cách tô màu $x$ bất biến dưới tác động của phép toán $g$. Nói ngắn gọn, đó là các điểm bất động của phép toán $g$.
    
    Sau các lập luận trên, giờ ta có thể viết số lượng nhóm là
    
    $$
    |X/G|=\frac{1}{|G|}\sum_{g\in G}|X^g|.
    $$
    
    Tức là, số lượng nhóm bằng trung bình cộng số điểm bất động của các phép xoay.
    
    Áp dụng kết quả này để tính lại số cách tô màu vòng cổ. Các điểm bất động của những phép xoay này có thể liệt kê như sau.
    
    | Thao tác |      Điểm bất động        |
    | :---: | :-----------------------: |
    | $r_0$ |            $X$            |
    | $r_1$ |      $\{BBBB,RRRR\}$      |
    | $r_2$ | $\{BBBB,BRBR,RBRB,RRRR\}$ |
    | $r_3$ |      $\{BBBB,RRRR\}$      |
    
    Do đó, số lượng nhóm bằng
    
    $$
    \frac{16+2+4+2}{4} = 6.
    $$
    
    Như vậy ta đã thu được kết quả như trước.

Từ ví dụ này, ta có thể khái quát thành kết quả tổng quát để giải các bài toán đếm dạng này. Để thuận tiện cho việc thảo luận, bối cảnh được xét trong bài là bài toán tô màu, tất nhiên nó cũng có thể áp dụng cho các bối cảnh khác, phần sau sẽ cung cấp các ví dụ tương ứng.

Bài toán tô màu được phát biểu như sau: cho một cấu trúc nào đó, khi tô màu lên từng đối tượng có thể tô (ví dụ như phần tử, đỉnh, cạnh, v.v.), ta sẽ thu được các cách tô màu khác nhau. Cấu trúc này có một tính đối xứng nhất định, khiến các cách tô màu thoạt nhìn khác nhau có thể biến đổi qua lại sau một chuỗi các phép đối xứng. Những cách tô màu có thể chuyển hóa cho nhau như vậy được gọi là giống nhau về bản chất. Yêu cầu đặt ra là tìm số lượng cách tô màu khác nhau về bản chất.

Theo phân tích trong ví dụ, để giải bài toán như vậy, trước hết cần xét xem cấu trúc đã cho có những phép đối xứng nào. Tập hợp $G$ gồm các phép đối xứng này được gọi là nhóm đối xứng không gian của cấu trúc đã cho. Trong thực tế áp dụng, phần lớn trường hợp không cần biết định nghĩa của nhóm, chỉ cần liệt kê đầy đủ, không trùng lặp và không bỏ sót mọi phép đối xứng không gian là được. Phần sau của bài viết sẽ phân tích cấu trúc của một số nhóm đối xứng không gian thường gặp và giải thích định nghĩa của nhóm ở đó.

Tập hợp tất cả các cách tô màu được ký hiệu là $X$, trong đó một cách tô màu đơn lẻ ký hiệu là $x$. Kết quả khi phép toán $g\in G$ tác động lên cách tô màu $x\in X$ là $gx$. Khi đó, tất cả các kết quả có thể thu được thông qua việc tác động một phép toán nào đó lên $x$ chính là $Gx=\{gx:g\in G\}$, được gọi là quỹ đạo của $x$ dưới tác động của nhóm $G$. Các cách tô màu khác nhau nằm trong cùng một quỹ đạo chính là những cách "giống nhau về bản chất" trong dạng bài toán này. Do đó, số cách tô màu khác nhau về bản chất tương đương với số lượng quỹ đạo khác nhau.

Phân tích trong ví dụ có thể mở rộng ra trường hợp tổng quát.

???+ note "Bổ đề Burnside"
    Cho tác động của nhóm $G$ lên tập hợp $X$, khi đó số lượng tất cả các quỹ đạo khác nhau là
    
    $$
    |X/G|=\frac{1}{|G|}\sum_{g\in G}|X^g|.
    $$
    
    Ở đây, $X^g=\{x\in X:gx=x\}$ là tập hợp các điểm bất động dưới tác động của $g\in G$.

Chứng minh của nó gần như bê nguyên phân tích trong ví dụ trên. Tuy nhiên, trong ví dụ ta đã sử dụng một nhận xét rằng kết quả tác động của nhóm $G$ lên một phần tử đơn lẻ $x$ có "tính tuần hoàn" nhất định, nên số lần lặp lại của chu kỳ này bằng số lượng phép toán có thể biến $x$ thành chính nó. Nhận xét này đúng trong trường hợp tổng quát, nhưng vì cấu trúc của nhóm $G$ có thể rất phức tạp nên "tính tuần hoàn" của nó chưa chắc đã trực quan như trong ví dụ. Để phát biểu chặt chẽ nhận xét này, cần dùng đến [Định lý quỹ đạo - ổn định hóa (orbit-stabilizer theorem)](../algebra/group-theory.md#nhóm-ổn-định-hóa) trong lý thuyết nhóm.

Khi áp dụng, chỉ cần liệt kê mọi phép đối xứng và chỉ ra số điểm bất động của mỗi phép toán là có thể giải quyết bài toán đếm tương ứng. Dưới đây là một ứng dụng phức tạp hơn một chút.

???+ example "Tô màu khối lập phương"
    Dùng ba màu để tô một khối lập phương, tìm số cách tô khác nhau về bản chất (hai cách tô giống nhau sau khi xoay trong không gian được coi là một).

??? example "Lời giải"
    Vì khối lập phương có $6$ mặt, mỗi mặt có $3$ cách tô màu nên có tổng cộng $3^6$ cách tô màu, tức $|X|=3^6$. Ký hiệu nhóm đối xứng không gian của khối lập phương là $G$.
    
    ![](../images/cube.svg)
    
    Tiếp theo phân tích tất cả các phép toán trong $G$, chúng có thể chia thành các loại sau (để thuận tiện, gọi sáu mặt của khối lập phương lần lượt là trước, sau, trên, dưới, trái, phải):
    
    -   Đứng yên: tức phép biến đổi đồng nhất; vì mọi cách tô màu qua phép đồng nhất đều không đổi nên giá trị tương ứng là $|X^g|=3^6$;
    -   Xoay $90^\circ$ quanh trục nối tâm hai mặt đối diện: có $3$ cách chọn cặp mặt đối diện, và $2$ cách chọn chiều xoay, do đó loại này có tổng cộng $6$ phép thế. Giả sử chọn đường nối tâm hai mặt trước và sau làm trục, thì phải thỏa mãn bốn mặt trên, dưới, trái, phải có cùng màu mới giữ nguyên sau khi xoay. Lúc này có $3$ vùng có thể tô màu độc lập, do đó $|X^g|=3^3$;
    -   Xoay $180^\circ$ quanh trục nối tâm hai mặt đối diện: có $3$ cách chọn cặp mặt đối diện, chiều xoay không ảnh hưởng, do đó loại này có tổng cộng $3$ phép thế. Giả sử chọn đường nối tâm hai mặt trước và sau làm trục, thì hai mặt trên, dưới phải cùng màu và hai mặt trái, phải phải cùng màu mới giữ nguyên sau khi xoay. Lúc này có $4$ vùng có thể tô màu độc lập, do đó $|X^g|=3^4$;
    -   Xoay $180^\circ$ quanh trục nối trung điểm hai cạnh đối diện: có $6$ cách chọn cặp cạnh đối diện, chiều xoay vẫn không ảnh hưởng, do đó loại này có tổng cộng $6$ phép thế. Giả sử chọn cạnh giao giữa mặt trước - trên và cạnh giao giữa mặt dưới - sau làm cặp cạnh đối diện, thì hai mặt trước, trên phải cùng màu, hai mặt dưới, sau phải cùng màu, và hai mặt trái, phải phải cùng màu mới giữ nguyên sau khi xoay. Lúc này có $3$ vùng có thể tô màu độc lập, do đó $|X^g|=3^3$;
    -   Xoay $120^\circ$ quanh trục nối hai đỉnh đối diện: có $4$ cách chọn cặp đỉnh đối diện, và $2$ cách chọn chiều xoay, do đó loại này có tổng cộng $8$ phép thế. Giả sử chọn đỉnh trên bên phải của mặt trước và đỉnh dưới bên trái của mặt sau làm cặp đỉnh đối diện, thì ba mặt trước, trên, phải phải cùng màu và ba mặt sau, dưới, trái phải cùng màu mới giữ nguyên sau khi xoay. Lúc này có $2$ vùng có thể tô màu độc lập, do đó $|X^g|=3^2$.
    
    Do đó, số cách tô màu khác nhau về bản chất là
    
    $$
    \frac{1\times3^6+6\times3^3+3\times3^4+6\times3^3+8\times3^2}{1+6+3+6+8}=57.
    $$

## Định lý đếm Pólya

Trong phát biểu của bổ đề Burnside, không hề dùng đến tính chất tập $X$ là toàn bộ các cách tô màu trên một cấu trúc. Thực chất, phạm vi ứng dụng của bổ đề Burnside không chỉ giới hạn ở bài toán đếm cách tô màu. Đối với bài toán đếm cách tô màu, định lý đếm Pólya cung cấp một phương pháp tính toán cụ thể hơn. Có thể xem nó là ứng dụng của bổ đề Burnside tổng quát vào bài toán đếm cách tô màu.

So với bổ đề Burnside, cải tiến của định lý đếm Pólya là cung cấp phương pháp tính cụ thể kích thước tập điểm bất động $|X^g|$ trong bài toán đếm cách tô màu.

Điều này có thể thấy trực quan qua ví dụ tô màu khối lập phương ở trên. Đối với mỗi phép đối xứng của khối lập phương, kích thước tập điểm bất động của nó đều có dạng $m^{c(g)}$, trong đó $m$ là số lượng màu sắc, còn $c(g)$ là số vùng có thể tô màu độc lập dưới phép toán $g$. Nhận xét này vẫn đúng trong trường hợp tổng quát, nhưng cần làm rõ hơn cách tính giá trị $c(g)$ đối với một phép toán $g$ cho trước.

Việc chọn một cách tô màu cho cấu trúc, diễn đạt bằng ngôn ngữ toán học, chính là chọn một ánh xạ $f:X\rightarrow C$ từ tập hợp $X$ các đối tượng có thể tô màu của cấu trúc đó (như hạt của vòng cổ, mặt của khối lập phương, v.v.) vào tập màu $C$. Vì vậy, tập hợp các cách tô màu là $C^X$. Nhóm đối xứng không gian $G$ của cấu trúc tác động lên cấu trúc, tự nhiên cũng kéo theo tác động lên tập $X$. Phép đối xứng này luôn tương ứng với một song ánh trên tập $X$, tức là một **phép thế** (permutation).[^perm-group]

Bây giờ hãy phân tích cấu trúc của tập điểm bất động $(C^X)^g$. Với $g$ cho trước, xem nó như một phép thế trên $X$; đối chiếu với phân tích trong ví dụ ta có thể thấy: nếu vị trí $x$ trong $X$ sau một số hữu hạn lần lặp lại phép toán $g$ có thể di chuyển tới vị trí $y$, thì để là điểm bất động $f\in (C^X)^g$, tất yếu phải thỏa mãn $f(x)=f(y)$. Dùng ngôn ngữ quỹ đạo ở mục trước: vì vị trí $x$ và vị trí $y$ nằm trên cùng một quỹ đạo dưới tác động[^g-act] của phép toán $g$, nên chúng cần được tô cùng màu. Dùng ngôn ngữ phép thế: trong [phân rã chu trình](../permutation.md#biểu-diễn-xích) của phép thế $g$, vị trí $x$ và vị trí $y$ nằm trong cùng một chu trình, do đó cần được tô cùng màu. Việc tô màu cho các chu trình khác nhau trong phân rã chu trình không nhất thiết phải giống nhau mà có thể tô độc lập, nên số vùng có thể tô màu độc lập lúc này chính là $c(g)$, tức là số lượng chu trình trong phân rã chu trình của $g$.

Từ đó, số lượng điểm bất động của phép toán $g$ chính là $|C|^{c(g)}$. Thay kết luận này vào bổ đề Burnside, ta thu được **Định lý đếm Pólya** (Pólya enumeration theorem) phiên bản không trọng số.

???+ note "Định lý đếm Pólya (phiên bản không trọng số)"
    Cho tác động của nhóm $G$ lên tập hợp $X$ và tập màu $C$, khi đó số lượng các cách tô màu khác nhau về bản chất là
    
    $$
    |C^X/G|=\frac{1}{|G|}\sum_{g\in G}m^{c(g)},
    $$
    
    trong đó $m$ là số lượng màu, $c(g)$ là số lượng chu trình trong phân rã chu trình của biểu diễn phép thế của phần tử $g\in G$.

??? info "Về ý nghĩa của nhóm $G$"
    Ở đây ký hiệu hơi được dùng phóng khoáng một chút. Nếu nhóm $G$ tác động lên $X$, thì tác động nhóm trên tập hợp các cách tô màu $C^X$ cần được định nghĩa lại, ở đây không phân biệt rạch ròi.

Là một ứng dụng đơn giản của định lý đếm Pólya, dưới đây ta tính lại các ví dụ ở phần trước bằng định lý đếm Pólya.

??? example "Cách giải khác cho bài toán tô màu vòng cổ"
    Đánh số bốn hạt từ $1\sim 4$, khi đó các phần tử trong nhóm $G$ của ví dụ lần lượt có biểu diễn phép thế như sau (đều viết dưới dạng phân rã chu trình):
    
    -   Xoay không lần $r_0=(1)$, có tổng cộng $4$ chu trình (chú ý các $1$-chu trình được viết gọn);
    -   Xoay một lần $r_1=(1234)$, có tổng cộng $1$ chu trình;
    -   Xoay hai lần $r_2=(13)(24)$, có tổng cộng $2$ chu trình;
    -   Xoay ba lần $r_3=(1432)$, có tổng cộng $1$ chu trình.
    
    Do đó, số cách tô màu khác nhau về bản chất là
    
    $$
    \frac{2^4+2^1+2^2+2^1}{4}=6.
    $$

??? example "Cách giải khác cho bài toán tô màu khối lập phương"
    Do phân tích ở phần trước thực chất đã chỉ ra biểu diễn chu trình của các loại phép thế rồi, chỉ là chưa viết tường minh bằng ký hiệu số học, nên ở đây không lặp lại phân tích trước đó. Chỉ xét trường hợp xoay $180^\circ$ quanh trục nối trung điểm hai cạnh đối diện làm ví dụ minh họa. Đánh số sáu mặt trước, sau, trên, dưới, trái, phải lần lượt là $1\sim6$, khi đó phép thế tương ứng là $(13)(24)(56)$, do đó $c(g)=3$. Các loại phép thế khác cũng có thể phân tích tương tự, biểu thức đếm cuối cùng hoàn toàn trùng khớp với phần trên.

## Mở rộng dạng có trọng số

Định lý đếm Pólya phiên bản không trọng số chỉ có thể đưa ra số lượng của tất cả các cách tô màu khác nhau về bản chất, nhưng khi xử lý các bài toán chi tiết hơn thì lại bất lực. Ví dụ, nếu trong bài toán tô màu trên cho trước số lượng của từng màu có thể sử dụng, ta không thể áp dụng công thức đếm Pólya ở trên. Khi giải quyết các bài toán như vậy trong thực tế, ta cần sử dụng lại bổ đề Burnside để suy diễn; và việc tổng kết các kết quả này dưới dạng hàm sinh chính là định lý đếm Pólya phiên bản có trọng số.

???+ example "Tô màu vòng cổ (có ràng buộc)"
    Có một chiếc vòng cổ gồm 4 hạt, mỗi hạt có thể là màu đỏ hoặc xanh lam, có đúng 2 hạt đỏ và 2 hạt xanh lam để sử dụng. Hãy tính số lượng các chiếc vòng cổ khác nhau về bản chất. (Hai cách tô màu được coi là giống nhau nếu chúng có thể trùng khít lên nhau thông qua việc xoay vòng cổ.)

??? example "Lời giải và phân tích"
    Xét sử dụng bổ đề Burnside. Có 2 hạt đỏ và 2 hạt xanh lam, nên có tổng cộng $\dbinom{4}{2}=6$ cách tô màu. Nhóm đối xứng không gian $G=\{r_0,r_1,r_2,r_3\}$ tương ứng với việc xoay $0\sim3$ lần, khi đó tập điểm bất động tương ứng của chúng được phân tích như sau:
    
    -   Xoay không lần $r_0=(1)$, toàn bộ $6$ cách tô màu đều là điểm bất động;
    -   Xoay một lần $r_1=(1234)$, điểm bất động đòi hỏi mọi hạt phải tô cùng một màu, không có điểm bất động nào;
    -   Xoay hai lần $r_2=(13)(24)$, có hai vùng có thể tô màu độc lập, kích thước đều là $2$, chúng phải được tô lần lượt bằng màu đỏ và màu xanh lam, nên kích thước tập điểm bất động là $2$;
    -   Xoay ba lần $r_3=(1432)$, giống với trường hợp xoay một lần, không có điểm bất động nào.
    
    Vì vậy, theo bổ đề Burnside, số cách tô màu khác nhau về bản chất là
    
    $$
    \frac{6+0+2+0}{4}=2.
    $$

Từ ví dụ này có thể rút ra phương pháp tính như sau. Đối với bài toán giới hạn số lượng của các màu khác nhau, ta cũng tô màu riêng cho từng chu trình của các phép thế trong nhóm đối xứng không gian, nhưng cần sao cho số lần mỗi màu được sử dụng bằng đúng số lượng cho trước. Các bài toán tổ hợp như vậy thường không có nghiệm tường minh; ngoại trừ các trường hợp đặc biệt có thể tính bằng [phương pháp tổ hợp](../combinatorics/combination.md), thông thường cần coi nó như [bài toán cái túi (Knapsack)](../../dp/knapsack/basic.md) để giải.

Thông qua hàm sinh có thể đưa ra đáp án cho dạng bài toán đếm này. Cho một phép thế $g$, nếu [kiểu chu trình](../permutation.md#dạng-của-phép-thế) của nó là $1^{\alpha_1}2^{\alpha_2}\cdots n^{\alpha_n}$, tức là nó có $\alpha_k$ chu trình độ dài $k$, và mỗi chu trình có thể được tô bằng một trong $m$ màu, thì trong hàm sinh

$$
\prod_{k=1}^n\left(\sum_{i=1}^mx_i^k\right)^{\alpha_k}
$$

hệ số của đơn thức $x_1^{\beta_1}x_2^{\beta_2}\cdots x_m^{\beta_m}$ chính là số cách tô màu mà màu $i$ được dùng $\beta_i$ lần ($1\le i\le m$). Ở đây ý nghĩa tổ hợp của biểu thức trong ngoặc $\sum_{i=1}^mx_i^k$ là: đối với một chu trình độ dài $k$, số cách tô màu dùng $k$ lần màu $i$ là $1$, còn đối với các trường hợp khác là $0$; điều này mô tả chính xác yêu cầu các vị trí trong cùng một chu trình phải được tô cùng màu.

Khi đã có hàm sinh đếm cách tô màu dưới phép thế $g$, áp dụng bổ đề Burnside cho từng đơn thức sẽ thu được số cách đếm khác nhau về bản chất ứng với mọi tổ hợp màu sắc. Vì đối với mỗi đơn thức, tập hợp các cách tô màu được đếm bởi hệ số của nó đóng dưới tác động của $G$, và phép lấy trung bình có tính tuyến tính đối với các hệ số, nên hàm sinh đếm số cách tô màu khác nhau về bản chất là

$$
\frac1{|G|}\sum_{g\in G}\prod_{k=1}^n\left(\sum_{i=1}^mx_i^k\right)^{\alpha_k}.
$$

Khai triển biểu thức này, hệ số của mỗi đơn thức chính là số cách tô màu khác nhau về bản chất ứng với tổ hợp màu sắc cho trước.

Trong quá trình trên, hàm sinh $\sum_{i=1}^mx_i^k$ dùng để tô màu cho mỗi chu trình không có gì đặc biệt, có thể thay thế bằng các hàm sinh khác. Do đó, ta có phiên bản tổng quát của định lý đếm Pólya như sau.

???+ note "Chỉ số chu trình của nhóm hoán vị"
    Cho nhóm hoán vị $G$, khi đó **chỉ số chu trình** (cycle index) của nhóm $G$, thường được ký hiệu là $Z_G$ hoặc $Z(G)$, được định nghĩa là
    
    $$
    Z_G(t_1,t_2,\cdots,t_n)=\frac{1}{|G|}\sum_{g\in G}t_1^{c_1(g)}t_2^{c_2(g)}\cdots t_n^{c_n(g)},
    $$
    
    trong đó, $c_k(g)$ là số lượng chu trình có độ dài $k$ trong phân rã chu trình của phép thế $g$, tức là $1^{c_1(g)}2^{c_2(g)}\cdots n^{c_n(g)}$ là kiểu chu trình của phép thế $g$.

???+ note "Định lý đếm Pólya (phiên bản có trọng số)"
    Cho tác động của nhóm $G$ lên tập hợp $X$, số cách tô màu của mỗi điểm được cho bởi hàm sinh $f(x_1,x_2,\cdots,x_m)$, khi đó hàm sinh đếm số cách tô màu khác nhau về bản chất của tập $X$ là
    
    $$
    Z_G(f(x_1^1,x_2^1,\cdots,x_m^1),f(x_1^2,x_2^2,\cdots,x_m^2),\cdots,f(x_1^n,x_2^n,\cdots,x_m^n)),
    $$
    
    ở đây, $Z_G(t_1,t_2,\cdots,t_n)$ là chỉ số chu trình của nhóm $G$.

Ở đây, nếu hàm sinh của việc tô màu tại một vị trí đơn lẻ là $f(x_1,x_2,\cdots,x_m)$, thì hàm sinh của việc tô màu một chu trình độ dài $k$ là $f(x_1^k,x_2^k,\cdots,x_m^k)$. Điều này phản ánh rằng nếu một cách tô màu là điểm bất động của phép thế đã cho, thì tất cả các vị trí trong cùng một chu trình phải được tô cùng một màu. Nếu gán giá trị $x_i=1$ vào hàm sinh này, ta sẽ thu được định lý đếm Pólya phiên bản không trọng số ở trên.

Phát biểu của định lý có sử dụng khái niệm chỉ số chu trình của nhóm hoán vị. Khái niệm này không phụ thuộc vào bài toán tô màu cụ thể, mà mô tả cấu trúc của nhóm hoán vị.

??? example "Cách giải khác cho bài toán tô màu vòng cổ có ràng buộc"
    Chỉ số chu trình của nhóm đối xứng xoay là $\dfrac14\left(t_1^4+t_2^2+2t_4\right)$, hàm sinh tô màu một điểm đơn lẻ là $r+b$, do đó hàm sinh của toàn bộ các cách tô màu là
    
    $$
    \begin{aligned}
    F(r,b)&=\frac14\left((r+b)^4+(r^2+b^2)^2+2(r^4+b^4)\right)\\
    &=r^4+r^3b+2r^2b^2+rb^3+b^4.
    \end{aligned}
    $$
    
    Số lượng cần tìm chính là hệ số của $r^2b^2$, tức có tổng cộng $2$ cách tô màu khác nhau về bản chất. Nhân tiện, biểu thức này cũng cho biết kết quả đếm dưới các ràng buộc khác.

### Ứng dụng

Định lý đếm Pólya phiên bản có trọng số đóng vai trò quan trọng trong các bài toán đếm tổ hợp. Ở đây chỉ thảo luận ngắn gọn về ứng dụng của nó, phần thảo luận tổng quát hơn có thể tham khảo tại [Phương pháp hình thức hóa cho các bài toán tổ hợp](../poly/symbolic-method.md#phép-dựng-có-ràng-buộc).

???+ example "Vòng cổ kim cương"
    Có một chiếc vòng cổ gồm 4 hạt giống nhau, trên mỗi hạt có thể đính một số viên kim cương. Nếu có 4 viên kim cương, có tổng cộng bao nhiêu cách đính kim cương khác nhau về bản chất? (Hai cách đính kim cương được coi là giống nhau nếu chúng có thể trùng khít lên nhau thông qua việc xoay vòng cổ.)

??? example "Lời giải và phân tích"
    Nhóm đối xứng không gian của vòng cổ vẫn giống như đã nêu ở trên. Nếu không xét giới hạn về tổng số kim cương, thì hàm sinh của số cách đính kim cương tại một vị trí đơn lẻ là
    
    $$
    f(x)=1+x+x^2+\cdots=\sum_{i=0}^\infty x^i=\frac{1}{1-x}.
    $$
    
    Áp dụng định lý đếm Pólya phiên bản có trọng số, hàm sinh cho mọi cách đính kim cương là
    
    $$
    \begin{aligned}
    F(x)&=\frac14\left(f(x)^4+f(x^2)^2+2f(x^4)\right)\\
    &=1+x+3x^2+5x^3+10x^4+\cdots.
    \end{aligned}
    $$
    
    Do đó, số cách đính kim cương cần tìm chính là hệ số của $x^4$, tức tổng cộng có $10$ cách. Để kiểm chứng, bằng cách liệt kê ta có thể thấy chúng lần lượt là
    
    $$
    4000,3100,3010,3001,2200,2020,2110,2101,2011,1111.
    $$
    
    Trong đó, mỗi bộ bốn chữ số lần lượt biểu thị số kim cương được đính trên mỗi hạt.

Ví dụ này cho thấy định lý đếm Pólya phiên bản có trọng số có thể giải quyết những bài toán rộng lớn hơn nhiều so với bài toán đếm cách tô màu. Nó cung cấp một phương pháp mở rộng phép đếm tại một điểm đơn lẻ thành phép đếm các cấu trúc khác nhau về bản chất trên toàn bộ cấu trúc. Bài toán tô màu chỉ là một trường hợp đặc biệt của lớp bài toán này.

## Các nhóm đối xứng không gian thường gặp

Một trong những điểm khó của các bài toán liên quan đến đếm Pólya nằm ở việc phân tích cấu trúc của nhóm hoán vị. Ở đây, ta thảo luận ngắn gọn cấu trúc của các nhóm đối xứng không gian thường gặp và mô tả chúng bằng chỉ số chu trình. Cần lưu ý rằng, đối với nhóm đối xứng không gian của cùng một cấu trúc, nếu xét tập hợp các đối tượng chịu tác động khác nhau, thì [tác động nhóm](../algebra/group-theory.md#tác-động-nhóm) tương ứng cũng sẽ khác nhau, và do đó biểu diễn phép thế của chúng cũng khác nhau. Ví dụ, tác động của nhóm đối xứng không gian của hình lập phương lên các đỉnh, các cạnh và các mặt của nó lần lượt tương ứng với nhóm hoán vị đỉnh, nhóm hoán vị cạnh và nhóm hoán vị mặt của hình lập phương; số lượng đỉnh, cạnh, mặt khác nhau nên các nhóm hoán vị này cũng như chỉ số chu trình tương ứng đương nhiên khác nhau. Vì vậy, khi giải một bài toán cụ thể, không thể bỏ qua việc chỉ định đối tượng chịu tác động nhóm.

??? info "Mối quan hệ giữa nhóm đối xứng không gian và nhóm hoán vị"
    Mặc dù hai khái niệm này rất giống nhau, nhưng chúng tuyệt đối không phải là cùng một đối tượng. Nói bằng ngôn ngữ lý thuyết nhóm, cho nhóm đối xứng không gian $G$ và tác động nhóm của nó lên tập hợp $X$, biểu diễn phép thế của tác động nhóm thực chất cung cấp một đồng cấu $\varphi$ từ nhóm $G$ vào nhóm đối xứng $S_X$, hơn nữa biểu diễn phép thế này trong ngữ cảnh đếm tổ hợp thường là trung thực, tức $\ker\varphi=\{e\}$, do đó đồng cấu $\varphi$ thực chất là một phép nhúng từ nhóm $G$ vào trong nhóm $S_X$. Nhóm hoán vị trong bài viết chính là ảnh của phép nhúng này, tức $\varphi(G)$, và nó đẳng cấu với chính nhóm đối xứng không gian $G$. Vì vậy, đối với cùng một nhóm đối xứng không gian $G$ trên một cấu trúc, nếu cách chọn tác động nhóm khác nhau, nó sẽ đẳng cấu với các nhóm hoán vị $\varphi(G)$ khác nhau, và kéo theo có chỉ số chu trình khác nhau (các nhóm hoán vị đẳng cấu với nhau chưa chắc đã có cùng chỉ số chu trình).

Cho một cấu trúc, nhóm đối xứng không gian của nó là tập hợp tất cả các phép toán có thể biến đổi nó về chính nó. Nó tất yếu thỏa mãn các điều kiện sau:

-   Áp dụng liên tiếp hai phép đối xứng lên cấu trúc đã cho có thể coi là áp dụng một phép đối xứng khác, tức là tập các phép đối xứng thỏa mãn tính đóng đối với phép hợp thành;
-   Phép hợp thành của các phép đối xứng thỏa mãn tính kết hợp;
-   Tồn tại phép đối xứng đồng nhất, tức bản thân việc giữ nguyên cấu trúc không đổi cũng được coi là một phép toán;
-   Mọi phép toán đều tồn tại phép toán nghịch đảo của nó, có thể triệt tiêu hiệu ứng của phép toán đã cho.

[Nhóm](../algebra/basic.md#nhóm) là sự trừu tượng hóa của mọi khái niệm thỏa mãn các điều kiện này. Việc thảo luận về cấu trúc của nhóm chính là nội dung nghiên cứu chính của [lý thuyết nhóm](../algebra/group-theory.md). Các phân tích ở đây chủ yếu tập trung vào nhóm đối xứng không gian, và việc thảo luận cấu trúc của nó cũng chủ yếu áp dụng góc nhìn hình học. Phần này đưa ra các ví dụ thường gặp để độc giả nắm được hướng tiếp cận phổ biến khi phân tích dạng bài toán này.

### Nhóm cyclic

Cho một đa giác đều $n$ cạnh, nhóm đối xứng không gian tạo bởi toàn bộ các phép xoay của nó được gọi là nhóm cyclic (cyclic group), ký hiệu là $C_n$. Ký hiệu phép xoay ngược chiều kim đồng hồ một góc $(360/n)^\circ$ là $r$, khi đó các phần tử của nhóm $C_n$ có thể viết là

$$
C_n=\{e,r,r^2,\cdots,r^{n-1}\}.
$$

Ở đây, $r^k$ chỉ kết quả của việc lặp lại phép toán $r$ đúng $k$ lần, tức là xoay ngược chiều kim đồng hồ $(360k/n)^\circ$, còn $e=r^0$ chỉ phép biến đổi đồng nhất.

Dù xét tác động của nhóm cyclic lên tập hợp tất cả các đỉnh hay tập hợp tất cả các cạnh của đa giác đều $n$ cạnh, biểu diễn phép thế của nó đều giống nhau. Lấy tập hợp tất cả các đỉnh làm ví dụ để phân tích biểu diễn phép thế của tác động nhóm. Chỉ số chu trình của nó là

$$
Z(C_n)=\frac1n\sum_{d\mid n}\varphi(d)t_{d}^{n/d}.
$$

Ở đây, $\varphi(\cdot)$ là [hàm Euler](../number-theory/euler-totient.md) trong lý thuyết số.

Nếu chỉ xét các phép xoay, nhóm đối xứng không gian của một chiếc vòng cổ độ dài $n$ chính là $C_n$.

??? note "Phân tích"
    Giả sử tập hợp các đỉnh được đánh số theo thứ tự ngược chiều kim đồng hồ là $\{0,1,\cdots,n-1\}$, khi đó $r^k(i)=(i+k)\bmod n$. Tập hợp các đỉnh nằm trong chu trình chứa đỉnh $i$ chính là
    
    $$
    \{(i+\ell k)\bmod n:\ell\in\mathbf Z\}.
    $$
    
    Rõ ràng, $i\equiv i+\ell k\pmod n$ khi và chỉ khi
    
    $$
    \frac{n}{\gcd(k,n)}\mid\ell.
    $$
    
    Điều này có nghĩa là độ dài chu trình chứa bất kỳ đỉnh $i$ nào đều bằng $\dfrac{n}{\gcd(k,n)}$. Do đó, phép thế $r^k$ có $\gcd(k,n)$ chu trình có độ dài bằng nhau. Xét việc gộp các số hạng đồng dạng trong biểu thức chỉ số chu trình: với một ước $d\mid n$ cho trước, có tổng cộng $\varphi(d)$ giá trị $k$ thỏa mãn $\gcd(k,n)=n/d$, đơn thức tương ứng với chúng đều có dạng $t_d^{n/d}$, vì vậy ta thu được biểu thức chỉ số chu trình như trên.

### Nhóm nhị diện

Cho một đa giác đều $n$ cạnh, toàn bộ các phép xoay và phép lật qua các trục đối xứng của nó cũng tạo thành một nhóm đối xứng không gian, được gọi là nhóm nhị diện (dihedral group), ký hiệu là $D_{2n}$. Ký hiệu phép xoay ngược chiều kim đồng hồ $(360/n)^\circ$ là $r$, và ký hiệu phép lật qua một trục đối xứng cho trước (chẳng hạn đường nối tâm với một đỉnh nào đó) là $s$, khi đó các phép toán của nhóm $D_{2n}$ có thể viết là

$$
D_{2n}=\{e,r,\cdots,r^{n-1},s,sr,\cdots,sr^{n-1}\}.
$$

Ở đây, $r^k$ vẫn là phép xoay, còn $sr^k$ tuy là xoay $k$ lần rồi lật qua trục đối xứng cho trước, nhưng thực chất tương đương với việc lật qua một trục đối xứng khác. Do đó, trong nhóm $D_{2n}$ có tổng cộng $1$ phép biến đổi đồng nhất, $(n-1)$ phép xoay và $n$ phép lật. Tác động nhóm của nó lên tập đỉnh và tập cạnh cũng có cùng chỉ số chu trình[^dihedral-edge], tức là

$$
Z(D_{2n})=\frac12Z(C_n)+
\begin{cases}
\dfrac12t_1t_2^k,&n=2k+1,\\
\dfrac14\left(t_1^2t_2^{k-1}+t_2^k\right),&n=2k.
\end{cases}
$$

??? note "Phân tích"
    Việc phân tích tập các phép xoay $r^k$ (bao gồm cả phép đồng nhất) trong nhóm $D_{2n}$ hoàn toàn giống với nhóm cyclic $C_n$; điểm mấu chốt nằm ở việc phân tích các phép lật còn lại. Lúc này cần chia trường hợp theo tính chẵn lẻ của số đỉnh $n$.
    
    Khi $n=2k+1$, trục đối xứng của mọi phép lật đều là đường thẳng nối một đỉnh với trung điểm của cạnh đối diện với nó, có tổng cộng $n$ trục đối xứng như vậy. Sau mỗi phép lật, đỉnh nằm trên trục đối xứng giữ nguyên không đổi, còn các đỉnh khác hoán đổi cho nhau theo từng cặp, do đó có $1$ điểm bất động ($1$-chu trình) và $k$ chu trình độ dài $2$ ($2$-chu trình).
    
    Khi $n=2k$, có hai loại trục đối xứng. Trong đó, một nửa số trục đối xứng là đường thẳng nối hai đỉnh đối diện; khi lật qua trục đối xứng này, hai đỉnh nằm trên trục đối xứng sẽ giữ nguyên, còn các đỉnh khác hoán đổi theo từng cặp, do đó có $2$ điểm bất động ($1$-chu trình) và $(k-1)$ chu trình độ dài $2$. Nửa số trục đối xứng còn lại là đường thẳng nối trung điểm của hai cạnh đối diện; khi lật qua trục đối xứng này, tất cả các đỉnh đều hoán đổi theo từng cặp, do đó có $k$ chu trình độ dài $2$.
    
    Từ phân tích này, ta có thể viết ra biểu thức chỉ số chu trình như trên.

### Nhóm đối xứng

Cho $n$ phần tử, toàn bộ các phép thế trên chúng tạo thành một nhóm, gọi là nhóm đối xứng bậc $n$ (symmetric group), ký hiệu là $S_n$. Nó mô tả toàn bộ tính đối xứng mà $n$ phần tử này có thể sở hữu. Nó cũng chính là biểu diễn phép thế của tác động các phép đối xứng này lên tập hợp phần tử.

Theo phân tích trong bài viết [Hoán vị và phép thế](../permutation.md#dạng-của-phép-thế), chỉ số chu trình của nó là

$$
Z(S_n)=\sum_{\alpha_1+2\alpha_2+\cdots+n\alpha_n=n}\frac{t_1^{\alpha_1}t_2^{\alpha_2}\cdots t_n^{\alpha_n}}{1^{\alpha_1}2^{\alpha_2}\cdots n^{\alpha_n}\alpha_1!\alpha_2!\cdots\alpha_n!}.
$$

Ở đây sử dụng kết quả số lượng phép thế có kiểu $1^{\alpha_1}2^{\alpha_2}\cdots n^{\alpha_n}$ là

$$
\frac{n!}{1^{\alpha_1}2^{\alpha_2}\cdots n^{\alpha_n}\alpha_1!\alpha_2!\cdots\alpha_n!}.
$$

Nó thỏa mãn hệ thức truy hồi

$$
Z(S_n)=\frac1n\sum_{k=1}^nt_kZ(S_{n-k}),
$$

với điều kiện cơ sở là $Z(S_0)=1$. Ý nghĩa tổ hợp của hệ thức truy hồi này là: để xây dựng một phép thế $n$ phần tử, trước hết có thể chọn độ dài $k$ của chu trình chứa phần tử $n$, sau đó xây dựng phép thế trên tập hợp $(n-k)$ phần tử còn lại.

Cho một đồ thị đầy đủ gồm $n$ đỉnh, thì nhóm đối xứng không gian của nó chính là $S_n$. Chỉ số chu trình của tác động lên tập hợp tất cả các đỉnh được cho bởi $Z(S_n)$ ở trên. Tuy nhiên, biểu diễn phép thế của tác động lên tập hợp tất cả các cạnh lại không giống như vậy. Chẳng hạn, ngay cả kích thước tập hợp cũng đã khác, tổng số cạnh là $n(n-1)/2$. Đối với trường hợp cạnh, cần có phân tích riêng. Dưới đây là một ví dụ đơn giản, trường hợp tổng quát có thể tham khảo trong phần bài tập.

???+ example "Đếm đồ thị vô hướng đơn"
    Tính số lượng đồ thị vô hướng đơn có $4$ đỉnh sai khác nhau một phép đẳng cấu.

??? example "Lời giải"
    Điều này tương đương với việc tô hai màu lên các cạnh của đồ thị đầy đủ $4$ đỉnh và tìm số cách tô khác nhau về bản chất. Nhóm đối xứng không gian là $S_4$, bây giờ ta phân tích chỉ số chu trình của nhóm hoán vị cạnh $S_4^{(2)}$ của nó. Ký hiệu bốn đỉnh là $a,b,c,d$, và đánh số sáu cạnh lần lượt là $1=ab$, $2=bc$, $3=cd$, $4=da$, $5=ac$, $6=bd$.
    
    -   Phép đồng nhất ($1$ cách): các cạnh cũng giữ nguyên không đổi, nên đơn thức tương ứng là $1\cdot t_1^6$;
    -   Đổi chỗ hai đỉnh ($6$ cách): giả sử đổi chỗ $a$ và $b$, khi đó cạnh $1$ và cạnh $3$ giữ nguyên, đồng thời cạnh $2$ và cạnh $5$ đổi chỗ cho nhau, cạnh $4$ và cạnh $6$ đổi chỗ cho nhau, nên đơn thức tương ứng là $6t_1^2t_2^2$;
    -   Hoán vị vòng ba đỉnh ($8$ cách): giả sử chu trình là $(abc)$, khi đó các cạnh nối giữa chúng là $1,2,5$ cũng hoán vị vòng tương ứng, các cạnh nối chúng với đỉnh thứ tư $d$ là $4,6,3$ cũng hoán vị vòng tương ứng, nên đơn thức tương ứng là $8t_3^2$;
    -   Đổi chỗ hai cặp đỉnh ($3$ cách): giả sử đỉnh $a$ và $b$ đổi chỗ, đỉnh $c$ và $d$ đổi chỗ, khi đó cạnh $1$ và cạnh $3$ giữ nguyên, đồng thời cạnh $2$ và cạnh $4$ đổi chỗ cho nhau, cạnh $5$ và cạnh $6$ đổi chỗ cho nhau, nên đơn thức tương ứng là $3t_1^2t_2^2$;
    -   Hoán vị vòng bốn đỉnh ($6$ cách): giả sử chu trình là $(abcd)$, khi đó các cạnh nối các đỉnh kề nhau là $1,2,3,4$ cũng hoán vị vòng tương ứng, còn hai cạnh đối diện là $5,6$ đồng thời đổi chỗ cho nhau, nên đơn thức tương ứng là $6t_2t_4$.
    
    Vì vậy, chỉ số chu trình của nhóm hoán vị cạnh là
    
    $$
    Z(S_4^{(2)})=\frac{1}{24}(t_1^6+9t_1^2t_2^2+8t_3^2+6t_2t_4).
    $$
    
    Theo định lý đếm Pólya, số lượng đồ thị vô hướng đơn có $4$ đỉnh sai khác nhau một phép đẳng cấu là
    
    $$
    \frac{2^6+9\times 2^4+8\times 2^2+6\times 2^2}{24} = 11.
    $$

### Nhóm đa diện

Nhóm đa diện (polyhedral group) là nhóm đối xứng không gian của các khối đa diện đều. Chỉ có năm loại khối đa diện đều: tứ diện đều, hình lập phương (lục diện đều), bát diện đều, thập nhị diện đều và nhị thập diện đều. Nếu giữ nguyên quan hệ kề giữa đỉnh, cạnh, mặt rồi đổi vai trò giữa đỉnh và mặt, ta thu được khối đa diện đều đối ngẫu. Trong đó, tứ diện đều đối ngẫu với chính nó, hình lập phương và bát diện đều đối ngẫu với nhau, thập nhị diện đều và nhị thập diện đều đối ngẫu với nhau. Lợi dụng tính chất đối ngẫu có thể đơn giản hóa việc thảo luận về nhóm đối xứng không gian của chúng.

Nếu chỉ tính các phép xoay có thể thực hiện trong không gian ba chiều, thì chỉ có ba loại nhóm đối xứng không gian.

-   Nhóm tứ diện (tetrahedral group), tức nhóm đối xứng không gian của tứ diện đều:

    -   Phép biến đổi đồng nhất;
    -   Xoay $120^\circ$ và $240^\circ$ quanh đường nối một đỉnh với tâm mặt đối diện;
    -   Xoay $180^\circ$ quanh đường nối trung điểm hai cạnh đối diện.

    Tổng cộng có $1+2\times4+1\times3=12$ phép đối xứng.

    Chỉ số chu trình của các nhóm hoán vị tương ứng như sau.

    -   Nhóm hoán vị đỉnh và nhóm hoán vị mặt: $\dfrac1{12}\left(t_1^4+8t_1t_3+3t_2^2\right)$;
    -   Nhóm hoán vị cạnh: $\dfrac1{12}\left(t_1^6+8t_3^2+3t_1^2t_2^2\right)$.

-   Nhóm bát diện (octahedral group), tức nhóm đối xứng không gian của hình lập phương (và bát diện đều):

    -   Phép biến đổi đồng nhất;
    -   Xoay $120^\circ$ và $240^\circ$ quanh đường nối hai đỉnh đối diện;
    -   Xoay $180^\circ$ quanh đường nối trung điểm hai cạnh đối diện;
    -   Xoay $90^\circ$, $180^\circ$ và $270^\circ$ quanh đường nối tâm hai mặt đối diện.

    Tổng cộng có $1+2\times 4+1\times 6+3\times 3=24$ phép đối xứng.

    Chỉ số chu trình của các nhóm hoán vị tương ứng cho hình lập phương như sau.

    -   Nhóm hoán vị đỉnh: $\dfrac{1}{24}\left(t_1^8+8t_1^2t_3^2+9t_2^4+6t_4^2\right)$;
    -   Nhóm hoán vị cạnh: $\dfrac{1}{24}\left(t_1^{12}+8t_3^4+6t_1^2t_2^5+6t_4^3+3t_2^6\right)$;
    -   Nhóm hoán vị mặt: $\dfrac{1}{24}\left(t_1^6+8t_3^2+6t_2^3+6t_1^2t_4+3t_1^2t_2^2\right)$.

    Nhóm hoán vị của bát diện đều tương tự, chỉ cần hoán đổi vai trò giữa đỉnh và mặt.

-   Nhóm nhị thập diện (icosahedral group), tức nhóm đối xứng không gian của thập nhị diện đều (và nhị thập diện đều):

    -   Phép biến đổi đồng nhất;
    -   Xoay $120^\circ$ và $240^\circ$ quanh đường nối hai đỉnh đối diện;
    -   Xoay $180^\circ$ quanh đường nối trung điểm hai cạnh đối diện;
    -   Xoay $72^\circ$, $144^\circ$, $216^\circ$ và $288^\circ$ quanh đường nối tâm hai mặt đối diện.

    Tổng cộng có $1+2\times 10+1\times 15+4\times 6=60$ phép đối xứng.

    Chỉ số chu trình của các nhóm hoán vị tương ứng cho thập nhị diện đều như sau.

    -   Nhóm hoán vị đỉnh: $\dfrac{1}{60}\left(t_1^{20}+20t_1^2t_3^6+15t_2^{10}+24t_5^4\right)$;
    -   Nhóm hoán vị cạnh: $\dfrac{1}{60}\left(t_1^{30}+20t_3^{10}+15t_1^2t_2^{14}+24t_5^6\right)$;
    -   Nhóm hoán vị mặt: $\dfrac{1}{60}\left(t_1^{12}+20t_3^4+15t_2^6+24t_1^2t_5^2\right)$.

    Nhóm hoán vị của nhị thập diện đều tương tự, chỉ cần hoán đổi vai trò giữa đỉnh và mặt.

Ở đây đều đưa ra chỉ số chu trình của nhóm hoán vị tác động lên từng loại đối tượng riêng lẻ như đỉnh, cạnh, mặt. Nếu muốn tô màu đồng thời nhiều loại đối tượng khác nhau, cần viết ra chỉ số chu trình kết hợp.

## Bài tập

### Bài toán tô màu

Những bài tập này chỉ cần phân tích cấu trúc của nhóm hoán vị và áp dụng định lý đếm Pólya.

-   [Luogu P4980【Mẫu】Định lý Pólya](https://www.luogu.com.cn/problem/P4980)
-   [Luogu P2561 \[AHOI2002\] Gạch đen trắng](https://www.luogu.com.cn/problem/P2561)
-   [TRANSP - Transposing is Fun](https://www.spoj.com/problems/TRANSP/)
-   [TRANSP2 - Transposing is Even More Fun](https://www.spoj.com/problems/TRANSP2/)
-   [Luogu P3307 \[SDOI2013\] Vòng cổ](https://www.luogu.com.cn/problem/P3307)

Khi tổ hợp màu có thể sử dụng bị giới hạn, cần dùng Quy hoạch động (DP) cái túi hoặc phương pháp tổ hợp để tính số cách tô màu cho các chu trình.

-   [Luogu P1446 \[HNOI2008\] Cards](https://www.luogu.com.cn/problem/P1446)
-   [UVA10601 Cubes](https://onlinejudge.org/index.php?option=com_onlinejudge&Itemid=8&page=show_problem&problem=1542)
-   [Luogu P4916 \[MtOI2018\] Vòng ma thuật](https://www.luogu.com.cn/problem/P4916)

### Đếm trên đồ thị

Định lý đếm Pólya có thể dùng cho các bài toán [Đếm trên đồ thị](../combinatorics/graph-enumeration.md), điểm khó của dạng bài này là liệt kê nhóm hoán vị cạnh của đồ thị.

-   [SGU 282. Isomorphism](https://codeforces.com/problemsets/acmsguru/problem/99999/282)
-   [Luogu P4727 \[HNOI2009\] Đếm đồ thị đẳng cấu](https://www.luogu.com.cn/problem/P4727)
-   [Luogu P4128 \[SHOI2006\] Đồ thị có màu](https://www.luogu.com.cn/problem/P4128)

Một lớp bài toán đếm trên đồ thị khác có thể áp dụng định lý đếm Pólya đòi hỏi phải thao tác trực tiếp trên hàm sinh.

-   [LOJ 6538 Đếm gốc Alkyl (bản nâng cao, nâng cao hơn)](https://loj.ac/p/6538)
-   [LOJ 6512「Yali Training 2018」Đếm Ankan](https://loj.ac/p/6512)
-   [Luogu P6597 Đếm Anken](https://www.luogu.com.cn/problem/P6597)
-   [Luogu P5818 \[JSOI2011\] Đếm đồng phân](https://www.luogu.com.cn/problem/P5818)

## Tài liệu tham khảo và chú thích

-   [Pólya enumeration theorem - Wikipedia](https://en.wikipedia.org/wiki/P%C3%B3lya_enumeration_theorem)
-   [Notes on Pólya's Enumeration Theorem](https://www.diva-portal.org/smash/get/diva2:324594/FULLTEXT01.pdf)
-   [Cycle index - Wikipedia](https://en.wikipedia.org/wiki/Cycle_index)

[^perm-group]: Do đó, nhóm đối xứng không gian $G$ có thể được biểu diễn dưới dạng nhóm hoán vị trên tập hợp $X$, tức là một nhóm con của nhóm đối xứng $S_X$.

[^g-act]: Nói một cách chặt chẽ, đó là tác động của nhóm con $\langle g\rangle\le G$.

[^dihedral-edge]: Khác với trường hợp nhóm cyclic, khi $n$ là số chẵn, biểu diễn phép thế của hai tác động nhóm này không giống nhau: phép lật qua trục đối xứng đi qua hai đỉnh đối diện có kiểu trên tập đỉnh là $1^22^{k-1}$, nhưng trên tập cạnh lại là $2^k$; phép lật qua trục đối xứng đi qua trung điểm hai cạnh đối diện thì ngược lại. Tuy nhiên, số lượng của hai loại trục đối xứng này bằng nhau, nên chỉ số chu trình sau khi lấy tổng không thay đổi.
