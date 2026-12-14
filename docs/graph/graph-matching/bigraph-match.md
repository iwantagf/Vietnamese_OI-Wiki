author: accelsao, thallium, Chrogeek, Enter-tainer, ksyx, StudyingFather, H-J-Granger, Henry-ZHR, countercurrent-time, william-song-shy, 5ab-juruo, XiaoQuQuSD, hhc0001, GCVillager

Kiến thức tiên quyết: [Đồ thị hai phía](../bi-graph.md), [Cặp ghép trên đồ thị](./graph-match.md)

## Giới thiệu

Bài viết này bàn về bài toán cặp ghép cực đại trên đồ thị hai phía $G=(X,Y,E)$.

Một ví dụ điển hình trong đời sống về cặp ghép trên đồ thị hai phía là bài toán ghép đôi nam nữ. Giả sử có một số bạn nam ($X$) và bạn nữ ($Y$), mỗi người chỉ có thể ghép đôi một lần, và những cặp được phép ghép với nhau đã được giới hạn sẵn bởi một danh sách ($E$). Khi đó, nhiệm vụ của thuật toán cặp ghép cực đại trên đồ thị hai phía là tìm ra số lượng cặp ghép nhiều nhất thỏa mãn các ràng buộc đó, sao cho càng nhiều người được ghép đôi thành công càng tốt.

???+ info "Gợi ý"
    Bài viết này giả sử đã biết sẵn một cách phân hoạch (tô màu) tập đỉnh $V$ của đồ thị hai phía: $V=X\cup Y$. Nếu chưa biết trước cách phân hoạch tập đỉnh $V$ của đồ thị hai phía, ta có thể tìm được một phân hoạch như vậy trong thời gian $O(|V|+|E|)$ thông qua [thuật toán tô màu đồ thị hai phía](../bi-graph.md#kiểm-tra).

## Thuật toán Kuhn

Thuật toán Kuhn là ứng dụng trực tiếp của [Bổ đề Berge](./graph-match.md#bổ-đề-berge). Nó cũng là một phần của [thuật toán Hungary](./bigraph-weight-match.md#hungarian-algorithm-kuhnmunkres-algorithm).

### Quy trình

Để tìm cặp ghép cực đại, thuật toán lần lượt duyệt qua tất cả các đỉnh, thử tìm đường mở xuất phát từ đỉnh đó và thực hiện tăng cặp ghép. Vì độ dài của đường mở luôn là số lẻ, nên trong đồ thị hai phía, hai đầu mút của nó tất yếu phải nằm ở hai phía trái và phải khác nhau. Điều này cho thấy ta chỉ cần xét các đường mở xuất phát từ phía trái là đủ.

Để tìm đường mở, ta có thể định hướng cho đồ thị hai phía dựa trên cặp ghép $M$ hiện tại. Trong một đường mở (hoặc bất kỳ đường xen kẽ nào) xuất phát từ một đỉnh chưa ghép ở phía trái, ta chỉ có thể đi từ đỉnh phía trái sang đỉnh phía phải theo cạnh không ghép, rồi đi từ đỉnh phía phải về đỉnh phía trái theo cạnh ghép. Do đó, ta có thể quy ước mọi cạnh không ghép đều hướng về đỉnh phía phải, còn mọi cạnh ghép đều hướng về đỉnh phía trái. Bài toán tìm đường mở được quy về việc xuất phát từ một đỉnh chưa ghép ở phía trái, tìm một đường đi đơn trong đồ thị có hướng dẫn đến một đỉnh chưa ghép ở phía phải. Bài toán này có thể dễ dàng giải quyết trong thời gian $O(|E|)$ bằng [DFS](../dfs.md) hoặc [BFS](../bfs.md).

![](images/bigraph-match-1.svg)

(Trong hình, các đỉnh màu đậm là đỉnh đã ghép, các đỉnh màu nhạt là đỉnh chưa ghép, cạnh màu đỏ là cạnh ghép, cạnh màu đen là cạnh không ghép, và mũi tên biểu diễn hướng tương ứng với cặp ghép hiện tại. Từ hình vẽ có thể thấy đường đi $1\rightarrow 8\rightarrow 3\rightarrow 11\rightarrow 6\rightarrow 12$ là một đường mở đối với cặp ghép hiện tại.)

Khi thuật toán bắt đầu, tất cả các cạnh đều hướng về đỉnh phía phải. Mỗi khi tìm được một đường mở, ta cần đảo ngược hướng của toàn bộ các cạnh đã đi qua dọc theo đường mở đó để biểu thị rằng trạng thái ghép của chúng đã bị đảo ngược. Khi thuật toán kết thúc, tất cả các cạnh hướng về đỉnh phía trái chính là các cạnh thuộc cặp ghép.

Vì ta chỉ cần duyệt tối đa $O(|V|)$ đỉnh phía trái [mỗi đỉnh một lần](./graph-match.md#bổ-đề-berge), nên tổng độ phức tạp thời gian của thuật toán là $O(|V||E|)$.

### Tối ưu hóa

Có một số kỹ thuật đơn giản giúp tối ưu hằng số của thuật toán Kuhn:

1.  Thuật toán Kuhn dựa trên Bổ đề Berge, mà bổ đề này không yêu cầu phải biết trước hai phía trái và phải của đồ thị hai phía. Do đó, ngay cả khi chưa phân chia rõ ràng hai phía trái và phải, thuật toán Kuhn vẫn chạy đúng miễn là bản thân đồ thị là đồ thị hai phía. Tuy nhiên, việc tô màu đồ thị hai phía trước để xác định rõ phía trái và phía phải thường mang lại hiệu quả cao hơn.
2.  Vì độ phức tạp thời gian của thuật toán Kuhn mô tả ở trên thực chất là $O(|X||E|)$, ta có thể chọn phần nhỏ hơn trong hai phần của đồ thị hai phía làm phía trái $X$.
3.  Khi tìm đường mở, mảng đánh dấu dùng để tránh tìm kiếm lặp lại không cần phải xóa trắng sau mỗi lần DFS. Trước khi xóa mảng đánh dấu, ta có thể thử tìm đường mở cho tất cả các đỉnh chưa ghép ở phía trái. Trong một lượt tìm kiếm như vậy, mỗi cạnh được thăm tối đa một lần nên độ phức tạp vẫn là $O(|E|)$; tuy nhiên, trong một lượt tìm kiếm có thể tìm thấy nhiều đường mở, do đó tổng số lượt $k$ sẽ không vượt quá $|M|+1$, trong đó $M$ là cặp ghép cực đại. Nhờ vậy, độ phức tạp tổng thể của thuật toán giảm xuống còn $O(k|E|)$.
4.  Khi tìm đường mở, ưu tiên xét các đỉnh chưa ghép ở phía phải trước, vì điều này đồng nghĩa với đường mở ngắn hơn.
5.  Vì Bổ đề Berge không yêu cầu cặp ghép ban đầu phải rỗng, khi bắt đầu thuật toán Kuhn, ta có thể chọn ngẫu nhiên một số cạnh đôi một không giao nhau làm cặp ghép ban đầu để giảm số lần tìm kiếm về sau. Nếu đã áp dụng tối ưu hóa 3 thì có thể bỏ qua tối ưu hóa này.

Mặc dù độ phức tạp trường hợp xấu nhất vẫn là $O(|V||E|)$, nhưng thuật toán Kuhn được tối ưu đầy đủ có hiệu năng không hề tệ. Tuy nhiên, để tránh một số bộ test cố tình ép về độ phức tạp xấu nhất, trước khi tìm cặp ghép ta cần xáo trộn ngẫu nhiên thứ tự các cạnh hoặc các đỉnh.

### Cài đặt tham khảo

Khi cài đặt, ta không cần thực sự duy trì hướng của cạnh, mà chỉ cần lưu lại đỉnh đang ghép với mỗi đỉnh là đủ.

??? example "Bài tập mẫu [Library Checker - Matching on Bipartite Graph](https://judge.yosupo.jp/problem/bipartitematching)"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-match/bigraph-match_1.cpp"
    ```

## Thuật toán Hopcroft–Karp

Thuật toán Hopcroft–Karp tối ưu hóa sâu hơn quá trình tìm đường mở của thuật toán Kuhn, giảm tổng số lượt xuống còn $O(|V|^{1/2})$, qua đó đạt được độ phức tạp thời gian $O(|V|^{1/2}|E|)$. Thuật toán này thực chất là một trường hợp đặc biệt của [thuật toán Dinic](../flow/max-flow.md#thuật-toán-dinic).

### Quy trình

Thuật toán vẫn thực hiện tìm đường mở, nhưng để hoàn thành việc ghép trong ít lượt hơn, ở mỗi lượt thuật toán áp dụng chiến lược như sau:

1.  Định hướng các cạnh ghép về phía đỉnh bên trái, và các cạnh không ghép về phía đỉnh bên phải.
2.  Xuất phát từ tất cả các đỉnh chưa ghép ở phía trái, thực hiện BFS trên đồ thị có hướng, ghi nhận tầng $d(v)$ của mỗi đỉnh được thăm cho đến khi xuất hiện đỉnh chưa ghép ở phía phải tại một tầng nào đó. Nếu kết thúc BFS mà vẫn không tìm thấy đỉnh chưa ghép ở phía phải, điều đó chứng tỏ cặp ghép hiện tại đã là cực đại.
3.  Lần lượt xuất phát từ từng đỉnh chưa ghép ở phía trái để thực hiện DFS, tìm đường mở và tăng cặp ghép. Khi DFS, chỉ mở rộng theo các cạnh có tầng liên tiếp và tăng ngặt (tức là $d(v') = d(v) + 1$), đồng thời chỉ thăm các đỉnh chưa từng được thăm trong lượt DFS này. Đặc biệt, DFS sẽ không thăm các đỉnh chưa được thăm ở bước BFS trước đó.

Nói theo thuật ngữ luồng trên mạng, bước 2 là dựng đồ thị phân tầng, còn bước 3 là tìm luồng chặn trên đồ thị phân tầng đó. Đồ thị phân tầng nghĩa là mỗi cạnh của nó đều chỉ đi từ tầng này sang tầng kế tiếp; còn luồng chặn, trong ngữ cảnh hiện tại, chính là một tập cực đại các đường mở đôi một không có đỉnh chung. Tập các đường mở thu được ở bước 3 chắc chắn là cực đại: giả sử ngược lại tồn tại một đường mở mới, thì ngay từ lúc duyệt đến điểm bắt đầu của nó, thuật toán hẳn đã phải tìm thấy một đường như vậy rồi.

So với thuật toán Kuhn ở trên, thay đổi mấu chốt nhất của thuật toán Hopcroft–Karp là việc thêm bước dựng đồ thị phân tầng trước khi tìm luồng chặn. Thực hiện DFS dựa trên đồ thị phân tầng tương đương với việc giới hạn thuật toán luôn đi tới các đỉnh theo đường đi ngắn nhất. Lợi ích của việc này là qua các lượt khác nhau của thuật toán, độ dài đường mở tìm được là tăng ngặt. Hơn nữa, có thể chứng minh rằng cho đến khi tìm được cặp ghép cực đại, độ dài của đường mở tăng tối đa $3|M|^{1/2}$ lần, với $|M|$ là kích thước của cặp ghép cực đại. Nhờ đó, tổng số lượt tăng cặp ghép được khống chế ở mức $O(|M|^{1/2})$, dẫn đến độ phức tạp thời gian $O(|M|^{1/2}|E|)$. Do $2|M|\le |V|$, độ phức tạp thời gian cũng có thể viết dưới dạng cận trên lỏng hơn là $O(|V|^{1/2}|E|)$.

??? note "Chứng minh"
    Trước hết, ta chỉ ra rằng qua các lượt khác nhau của thuật toán, độ dài của đường mở tìm được là tăng ngặt.
    
    Giả sử trong lượt BFS hiện tại, các đỉnh được mở rộng đi sâu thêm $\ell$ tầng, khi đó vì các đỉnh chưa ghép ở phía phải được tìm thấy trong BFS đều nằm ở cùng một tầng, nên mọi đường mở mà lượt DFS này có thể tìm thấy đều có độ dài bằng $\ell$. Điều cần chứng minh là sau khi tăng cặp ghép dọc theo tập các đường mở $\{P_i\}$ vừa tìm được trong lượt này, trong đồ thị có hướng được định hướng lại sẽ không còn tồn tại đường mở nào có độ dài không vượt quá $\ell$ nữa.
    
    Thực tế, nếu $P$ là đường mở ngắn nhất đối với $M$, còn $P'$ là đường mở đối với $M\oplus P$, thì luôn có $|P'|\ge |P| + 2|P\cap P'|$. Nguyên nhân là vì $N=(M\oplus P)\oplus P'$ đã được tăng cặp ghép hai lần so với $M$, do đó tương tự như [chứng minh Bổ đề Berge](./graph-match.md#bổ-đề-berge), ta có thể chỉ ra hiệu đối xứng $M\oplus N=P\oplus P'$ chứa ít nhất hai đường mở rời nhau $P_1$ và $P_2$ đối với $M$. Do tính ngắn nhất của $P$, ta có
    
    $$
    2|P|\le |P_1|+|P_2|\le |P\oplus P'| = |P| + |P'| - 2|P\cap P'|.
    $$
    
    Điều này chứng tỏ $|P'|\ge |P| + 2|P\cap P'|$. Vì vậy, nếu sau khi thêm xong các đường mở $\{P_i\}$ mà đường mở mới $P'$ vẫn dài bằng chúng, thì $P'$ tất yếu phải đôi một không giao nhau với chúng, mâu thuẫn với tính cực đại của $\{P_i\}$. Mâu thuẫn này khẳng định rằng sau khi tăng theo luồng chặn, đường mở mới chắc chắn phải dài hơn ngặt.
    
    Cuối cùng, ta cần chỉ ra độ dài đường mở tăng tối đa $3|M|^{1/2}$ lần.
    
    Đặt $p=\lfloor|M|^{1/2}\rfloor$. Sau khi kết thúc $p$ lượt đầu tiên, độ dài các đường mở còn lại ít nhất là $|M|^{1/2}$. Gọi cặp ghép hiện tại là $M_p$, khi đó tương tự như trường hợp trước, có thể chỉ ra trong đồ thị $(V,M\oplus M_p)$ có $|M|-|M_p|$ đường mở đối với $M_p$ đôi một không có đỉnh chung. Mỗi đường mở sử dụng ít nhất $|M|^{1/2}/2$ cạnh ghép trong $M$, do đó tổng số các đường mở này không vượt quá $2|M|^{1/2}$, tức là $|M|-|M_p|\le 2|M|^{1/2}$. Điều này cho thấy bắt đầu từ $M_p$, ta chỉ có thể tăng thêm tối đa $2|M|^{1/2}$ lần nữa, đồng nghĩa với việc thuật toán thực hiện thêm tối đa $2|M|^{1/2}$ lượt tăng nữa. Vậy tổng cộng độ dài đường mở tăng tối đa $3|M|^{1/2}$ lần.

Đây mới chỉ là đánh giá độ phức tạp trường hợp xấu nhất của thuật toán Hopcroft–Karp. Trên thực tế, trong đồ thị ngẫu nhiên, thuật toán Hopcroft–Karp có xác suất rất cao đạt độ phức tạp thời gian $O(|E|\log |V|)$[^hk-comp-ref].

### Tối ưu hóa

Khi dựng đồ thị phân tầng, giống như thuật toán Dinic thông thường, thuật toán Hopcroft–Karp sẽ dừng lại ngay khi chạm tới một đỉnh chưa ghép ở phía phải. Tuy nhiên, riêng đối với bài toán cặp ghép trên đồ thị hai phía, việc làm này là không cần thiết. Hơn nữa, việc BFS dừng quá sớm làm thu hẹp phạm vi của bước DFS tiếp theo, dẫn đến số lượng đường mở tìm được trong mỗi lượt bị hạn chế, từ đó làm chậm hiệu suất ghép tổng thể. Trên một số đồ thị, hiệu năng của nó thậm chí còn kém hơn thuật toán Kuhn đã được tối ưu. Vì vậy, một cải tiến đơn giản là không dừng sớm BFS, mà dựng đồ thị phân tầng cho tất cả các đỉnh có thể đi tới được.

??? note "Chứng minh tính đúng đắn"
    Trong thuật toán đã được tối ưu hóa, độ dài các đường mở trong luồng chặn sẽ không còn bằng nhau nữa, do đó chứng minh về độ phức tạp ở trên không còn đúng trực tiếp nữa. Tuy nhiên, có thể chỉ ra rằng bằng cách xây dựng đồ thị phụ trợ cho mỗi lượt của thuật toán, ta vẫn thiết lập được kết luận độ dài đường mở ngắn nhất tăng ngặt, qua đó đảm bảo độ phức tạp trường hợp xấu nhất vẫn đúng.
    
    Giả sử đồ thị hai phía là $G=(X,Y,E)$ và cặp ghép hiện tại là $M$. Gọi $W\subseteq Y$ là tập các đỉnh chưa ghép ở phía phải có thể thăm được bằng BFS, và độ dài đường mở ngắn nhất đi tới $y\in W$ là $d(y)$. Đặt $d_\text{max} = \max_{y\in W}d(y)$, khi đó với mỗi $y\in W$, ta có thể tạo mới một dây chuyền bắt đầu từ $y$ có độ dài $d_\text{max} - d(y)$, đánh dấu lần lượt các đỉnh mới tạo là đỉnh phía trái và đỉnh phía phải, đồng thời đánh dấu lần lượt các cạnh mới tạo là cạnh ghép và cạnh không ghép. Gọi đồ thị thu được như vậy là $G'=(X',Y',E')$, cặp ghép là $M'$, và độ dài đường mở ngắn nhất là $d_\text{max}$. Khi đó, tồn tại một song ánh giữa các đường mở đối với $M$ tìm được dọc theo đồ thị phân tầng trong $G$ — tức là các đường mở ngắn nhất đi tới các đỉnh tương ứng — với các đường mở ngắn nhất toàn cục đối với $M'$ trong đồ thị $G'$. Do đó, việc tìm luồng chặn trên đồ thị phân tầng của $G$ và tăng cặp ghép tương đương với việc tìm luồng chặn trên đồ thị phân tầng của $G'$ và tăng cặp ghép. Theo chứng minh trước đó, sau khi tăng, trong đồ thị $G'$ sẽ không còn tồn tại đường mở có độ dài $d_\text{max}$. Vì thế, trong đồ thị $G$ cũng không còn tồn tại đường mở có độ dài $d_\text{min}=\min_{y\in W} d(y)$: bởi vì một đường mở như vậy, thông qua đoạn đường xen kẽ được kéo dài thêm, tất yếu phải tương ứng với một đường mở có độ dài $d_\text{max}$ trong $G'$. Như vậy, ta lại thu được kết luận rằng qua các lượt khác nhau của thuật toán, độ dài đường mở ngắn nhất là tăng ngặt. Do đó, độ phức tạp tổng thể vẫn là $O(|M|^{1/2}|E|)$.

### Cài đặt tham khảo

??? example "Bài tập mẫu [Library Checker - Matching on Bipartite Graph](https://judge.yosupo.jp/problem/bipartitematching)"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-match/bigraph-match_2.cpp"
    ```

## Quy về bài toán luồng cực đại

Bài toán cặp ghép cực đại trên đồ thị hai phía có thể quy về bài toán luồng cực đại.

![](images/bigraph-match-2.svg)

Như hình vẽ, ta thêm hai đỉnh lần lượt làm đỉnh nguồn và đỉnh đích. Từ đỉnh nguồn, nối một cạnh tới mỗi đỉnh phía trái; từ mỗi đỉnh phía phải, nối một cạnh tới đỉnh đích; và với mỗi cạnh vô hướng trong đồ thị hai phía, nối một cạnh có hướng từ đỉnh phía trái sang đỉnh phía phải. Tất cả các cạnh đều có sức chứa bằng $1$. Mỗi luồng nguyên trong đồ thị có hướng thu được như vậy sẽ tương ứng một-một với một cặp ghép trong đồ thị hai phía, và giá trị của luồng trên mạng chính là kích thước của cặp ghép tương ứng. Do đó, giải bài toán cặp ghép cực đại trên đồ thị hai phía tương đương với giải bài toán luồng cực đại trên đồ thị có hướng tương ứng.

Bất kỳ thuật toán nào có thể giải bài toán luồng cực đại đều có thể dùng để giải bài toán cặp ghép cực đại trên đồ thị hai phía. Dễ thấy thuật toán Kuhn và thuật toán Hopcroft–Karp đều là các trường hợp đặc biệt của những thuật toán tương ứng trong bài toán luồng cực đại. Tương tự, [thuật toán Push-Relabel](../flow/max-flow.md#thuật-toán-đẩy-tiền-luồng-push-relabel) v.v. cũng có thể dùng để giải bài toán cặp ghép cực đại trên đồ thị hai phía. Tuy nhiên cần lưu ý rằng bất kỳ thuật toán luồng cực đại nào khi áp dụng cho bài toán cặp ghép cực đại trên đồ thị hai phía đều cần được tối ưu riêng để tránh hằng số quá lớn.

### Dạng quy hoạch tuyến tính

Giống như các bài toán luồng cực đại khác, bài toán cặp ghép cực đại của đồ thị hai phía $G=(X,Y,E)$ (đặt $V=X\cup Y$) có thể được viết dưới dạng bài toán quy hoạch tuyến tính. Nếu dùng $x_e\in\{0,1\}$ để biểu thị cạnh $e$ có thuộc cặp ghép hay không, ta thu được bài toán quy hoạch tuyến tính sau:

$$
\begin{aligned}
\max_{\{x_e\}}\;& \sum_{e\in E}x_e \\
\text{subject to } & \sum_{e\sim v} x_{e} \le 1,~\forall v\in V,\\
& x_e\ge 0,~\forall e\in E.
\end{aligned}
$$

Trong đó, $e\sim v$ biểu thị quan hệ liên thuộc, tức đỉnh $v$ là một trong hai đầu mút của cạnh $e$. Ngoài điều kiện không âm, ràng buộc của bài toán còn yêu cầu tại mỗi đỉnh $v\in V$ chỉ được liên thuộc với tối đa một cạnh, đây chính xác là định nghĩa của cặp ghép. Do đó, mọi cặp ghép đều tương ứng với các điểm nguyên nào đó trong miền khả thi của quy hoạch tuyến tính này.

Ngược lại thì không hẳn đúng. Trong nghiệm khả thi, $x_e$ có thể là số thực thập phân, điều này không đại diện cho bất kỳ cặp ghép thực tế nào. Dẫu vậy, đối với đồ thị hai phía $G$, tất cả các điểm cực trị của quy hoạch tuyến tính trên đều là điểm nguyên. Điều này có nghĩa là giá trị tối ưu của hàm mục tiêu luôn đạt được tại một điểm nguyên, mà không cần xét đến trường hợp không nguyên. Tính chất này không đúng với đồ thị tổng quát, vì vậy quy hoạch tuyến tính trên không tương đương với bài toán cặp ghép cực đại trên đồ thị tổng quát.

Bài toán đối ngẫu của bài toán quy hoạch tuyến tính này có thể viết dưới dạng sau:

$$
\begin{aligned}
\min_{\{y_v\}}\;& \sum_{v\in V}y_v \\
\text{subject to } & y_u+y_v \ge 1,~\forall (u,v)\in E,\\
& y_v\ge 0,~\forall v\in V.
\end{aligned}
$$

Ngay sau đây ta sẽ thấy, đây chính là bài toán tập phủ đỉnh cực tiểu trên đồ thị hai phía.

## Phân rã Dulmage–Mendelsohn

Sử dụng cặp ghép cực đại của đồ thị hai phía, ta có thể phân hoạch tập đỉnh thành các tập con đôi một không giao nhau, qua đó mô tả trọn vẹn phân bố và đặc trưng cấu trúc của mọi cặp ghép cực đại trên đồ thị hai phía đó. Đây chính là phân rã Dulmage–Mendelsohn. Trong lập trình thi đấu, việc sử dụng phân rã này giúp nhận diện các đỉnh quan trọng và cạnh quan trọng trong cặp ghép cực đại, từ đó kiểm tra tính duy nhất của cặp ghép cực đại hoặc giải các bài toán như lý thuyết trò chơi trên đồ thị hai phía.

### Cách xây dựng

Gọi $M$ là một cặp ghép cực đại của đồ thị hai phía $G=(X,Y,E)$.

![](images/bigraph-match-4.svg)

Như hình vẽ, đối với toàn bộ tập đỉnh $V=X\cup Y$, ta có thể định nghĩa ba tập con sau:

-   Tập đỉnh tới được chẵn $\mathcal E$, tức tập hợp tất cả các đỉnh có thể đi tới được từ một đỉnh chưa ghép dọc theo một đường xen kẽ có độ dài chẵn;
-   Tập đỉnh tới được lẻ $\mathcal O$, tức tập hợp tất cả các đỉnh có thể đi tới được từ một đỉnh chưa ghép dọc theo một đường xen kẽ có độ dài lẻ;
-   Tập đỉnh không tới được $\mathcal U$, tức tập hợp tất cả các đỉnh không thể đi tới được từ bất kỳ đỉnh chưa ghép nào dọc theo đường xen kẽ.

Có thể chứng minh rằng ba tập đỉnh $\mathcal E,\mathcal O,\mathcal U$ thu được như vậy có các tính chất sau:

???+ note "Tính chất"
    1.  Các tập $\mathcal E,\mathcal O,\mathcal U$ tạo thành một phân hoạch của tập đỉnh, và phân hoạch này không phụ thuộc vào cách chọn cặp ghép cực đại $M$.
    2.  Bất kỳ cặp ghép cực đại nào của đồ thị $G$ đều chứa một cặp ghép hoàn hảo giữa các đỉnh của $\mathcal U$, đồng thời ghép mỗi đỉnh trong $\mathcal O$ với một đỉnh trong $\mathcal E$. Nói cách khác, kích thước cặp ghép cực đại của đồ thị $G$ bằng $|\mathcal O|+|\mathcal U|/2$.
    3.  Trong đồ thị $G$ không chứa cạnh nào nối giữa một đỉnh thuộc $\mathcal E$ và một đỉnh thuộc $\mathcal E\cup\mathcal U$.

??? note "Chứng minh"
    1.  Theo định nghĩa, $\mathcal U$ và $\mathcal E\cup\mathcal O$ không giao nhau. Ta chỉ cần chứng minh $\mathcal E$ và $\mathcal O$ không giao nhau. Giả sử ngược lại, với đỉnh $v\in\mathcal E\cap\mathcal O$, tồn tại một đường xen kẽ độ dài chẵn từ đỉnh chưa ghép $a$ tới $v$, và cũng tồn tại một đường xen kẽ độ dài lẻ từ đỉnh chưa ghép $b$ tới $v$. Vì đồ thị $G$ là đồ thị hai phía nên $a\neq b$, và cạnh cuối cùng của hai đường đi khi tới $v$ lần lượt là cạnh ghép và cạnh không ghép. Do đó, khi nối hai đường lại, ta thu được một đường xen kẽ đi từ $a$ qua $v$ tới $b$. Đây là một đường mở. Điều này mâu thuẫn với việc $M$ là cặp ghép cực đại. Vì vậy, $\mathcal E\cap\mathcal O=\varnothing$.
    
        Gọi $M'$ là một cặp ghép cực đại khác với $M$. Lặp lại [chứng minh của Bổ đề Berge](./graph-match.md#bổ-đề-berge), ta có thể chỉ ra $M'\oplus M$ chỉ gồm các đường đi độ dài chẵn và các chu trình chẵn. Xuất phát từ cặp ghép cực đại $M$, ta có thể lần lượt lật ngược các cạnh trong từng thành phần liên thông này (đổi chỗ cạnh ghép và cạnh không ghép) để thu được cặp ghép cực đại $M'$. Khi lật một chu trình chẵn, đỉnh chưa ghép vẫn là đỉnh chưa ghép, tính chẵn lẻ về độ dài của các đường xen kẽ xuất phát từ nó cũng không thay đổi; khi lật một đường đi độ dài chẵn, trạng thái ghép của hai đầu mút đường đi hoán đổi cho nhau, nhưng tính chẵn lẻ của độ dài đường đi từ chúng tới bất kỳ đỉnh nào trên đường đi cũng vẫn nhất quán. Vì vậy, trong suốt quá trình lật, các tập $\mathcal E,\mathcal O,\mathcal U$ luôn được giữ nguyên không đổi. Điều này chứng tỏ phân rã này không phụ thuộc vào việc chọn cặp ghép cực đại $M$.
    2.  Nếu một cạnh ghép xuất hiện trong một đường xen kẽ nào đó xuất phát từ đỉnh chưa ghép $v$, thì hai đầu mút của nó tất yếu có khoảng cách tới $v$ khác tính chẵn lẻ, do đó lần lượt thuộc tập $\mathcal E$ và $\mathcal O$; ngược lại, cả hai đầu mút của nó tất yếu đều nằm trong $\mathcal U$. Điều này cho thấy các cạnh ghép trong cặp ghép cực đại chỉ có thể là cạnh $\mathcal E\mathcal O$ hoặc cạnh $\mathcal U\mathcal U$. Nói cách khác, các đỉnh chưa ghép có thể đi tới được dọc theo đường xen kẽ độ dài không xuất phát từ chính nó, nên chúng chỉ có thể xuất hiện trong tập $\mathcal E$; điều này chứng tỏ các tập $\mathcal O$ và $\mathcal U$ đều gồm các đỉnh đã ghép. Đếm đơn giản ta thấy ngay kích thước của cặp ghép cực đại chính là $|\mathcal O|+|\mathcal U|/2$.
    3.  Theo định nghĩa, bất kỳ đỉnh $a$ nào trong $\mathcal E$ đều có thể đi tới được từ một đỉnh chưa ghép $v$ theo đường xen kẽ độ dài chẵn, nghĩa là các đỉnh trong $\mathcal E$ hoặc là đỉnh chưa ghép, hoặc đường xen kẽ $P$ đi tới đỉnh đó kết thúc bằng một cạnh ghép. Nếu trong đồ thị $G$ tồn tại một cạnh nối giữa $a$ và một đỉnh $b$ nào đó thuộc $\mathcal E\cup\mathcal U$, thì theo lập luận ở đoạn trên, cạnh này tất yếu phải là cạnh không ghép, và ta có thể kéo dài đường xen kẽ $P$ theo cạnh đó. Điều này chứng tỏ đỉnh $b$ cũng thuộc tập $\mathcal O$, mâu thuẫn với tính chất thứ nhất. Do đó, trong đồ thị $G$ không tồn tại cạnh nối giữa đỉnh thuộc $\mathcal E$ và đỉnh thuộc $\mathcal E\cup\mathcal U$.

Phân rã tập đỉnh thu được $V=\mathcal E\cup\mathcal O\cup\mathcal U$ được gọi là **Phân rã Dulmage–Mendelsohn**. Sau khi tìm được cặp ghép cực đại bằng các thuật toán đã nêu ở trên, ta có thể tìm ra phân rã Dulmage–Mendelsohn bằng BFS trong thời gian $O(|V|+|E|)$.

### Đỉnh quan trọng trong cặp ghép cực đại

Nếu một đỉnh $v$ là đỉnh đã ghép trong mọi cặp ghép cực đại của đồ thị hai phía $G$, thì nó được gọi là đỉnh quan trọng của cặp ghép cực đại. Kết luận dưới đây chỉ ra rằng: một đỉnh là đỉnh quan trọng khi và chỉ khi trong một cặp ghép cực đại, không tồn tại đường xen kẽ có độ dài chẵn xuất phát từ một đỉnh chưa ghép đi tới đỉnh đó.

???+ note "Định lý"
    Cho phân rã Dulmage–Mendelsohn của đồ thị hai phía $G=(X,Y,E)$ là $V=\mathcal E\cup\mathcal O\cup\mathcal U$. Khi đó, đỉnh $v\in V$ là đỉnh quan trọng khi và chỉ khi $v\in\mathcal O\cup \mathcal U$.

??? note "Chứng minh"
    Theo tính chất của phân rã Dulmage–Mendelsohn, trong mọi cặp ghép cực đại của đồ thị $G$, các đỉnh thuộc $\mathcal O$ và $\mathcal U$ tất yếu đều là đỉnh đã ghép. Do đó, các đỉnh thuộc $\mathcal O\cup \mathcal U$ chắc chắn là đỉnh quan trọng. Tiếp theo, ta cần chỉ ra rằng trong tập $\mathcal E$ nhất định không có đỉnh quan trọng nào. Nếu trong cặp ghép cực đại $M$, có đỉnh $a\in\mathcal E$ là đỉnh quan trọng, thì tồn tại một đường xen kẽ độ dài chẵn $P$ nối đỉnh $a$ với một đỉnh chưa ghép $b\in\mathcal E$ nào đó. Lật ngược toàn bộ các cạnh trên đường đi này, trong cặp ghép cực đại $M\oplus P$ thu được, đỉnh $a$ sẽ trở thành đỉnh chưa ghép. Do đó, tập $\mathcal E$ không có đỉnh quan trọng.

Vì vậy, để tìm các đỉnh quan trọng của cặp ghép cực đại, ta chỉ cần tìm phân rã Dulmage–Mendelsohn là đủ.

### Cạnh quan trọng trong cặp ghép cực đại

Tương tự, nếu một cạnh $e$ là cạnh ghép trong mọi cặp ghép cực đại của đồ thị hai phía $G$, thì nó được gọi là cạnh quan trọng của cặp ghép cực đại. Cặp ghép cực đại của đồ thị hai phía là duy nhất khi và chỉ khi trong một cặp ghép cực đại của nó, tất cả các cạnh ghép đều là cạnh quan trọng.

???+ note "Định lý"
    Cho phân rã Dulmage–Mendelsohn của đồ thị hai phía $G=(X,Y,E)$ là $V=\mathcal E\cup\mathcal O\cup\mathcal U$, và $M$ là một cặp ghép cực đại của nó. Khi đó, cạnh $e\in E$ là cạnh quan trọng khi và chỉ khi các đầu mút của $e$ đều nằm trong $\mathcal U$, cạnh $e$ là cạnh ghép trong $M$, và đối với $M$ không tồn tại chu trình xen kẽ nào chứa cạnh $e$.

??? note "Chứng minh"
    Các đầu mút của cạnh quan trọng phải là đỉnh quan trọng. Theo tính chất của phân rã Dulmage–Mendelsohn, các cạnh của cặp ghép cực đại chỉ có thể là cạnh $\mathcal E\mathcal O$ hoặc cạnh $\mathcal U\mathcal U$. Nhưng trong $\mathcal E$ không có đỉnh quan trọng, nên cạnh quan trọng chỉ có thể là cạnh $\mathcal U\mathcal U$. Tất nhiên, cạnh quan trọng cũng phải là cạnh ghép trong $M$. Xét $e\in M$ là một cạnh $\mathcal U\mathcal U$. Nó không phải là cạnh quan trọng khi và chỉ khi tồn tại một cặp ghép cực đại khác $M'\neq M$ sao cho $e\in M\oplus M'$. Lặp lại [chứng minh Bổ đề Berge](./graph-match.md#bổ-đề-berge), ta có thể chỉ ra $M'\oplus M$ chỉ gồm các đường đi độ dài chẵn và các chu trình chẵn. Một trong hai đầu mút của các đường đi này là đỉnh chưa ghép đối với $M$, nên các đỉnh trên đường đi đều không thuộc $\mathcal U$, điều này mâu thuẫn với cách chọn cạnh $e$. Do đó, cạnh $e$ chỉ có thể xuất hiện trong chu trình chẵn. Vì vậy, một cạnh $\mathcal U\mathcal U$ thuộc $M$ là $e$ không phải cạnh quan trọng khi và chỉ khi đối với $M$ tồn tại một chu trình xen kẽ chứa cạnh $e$. Đây chính là điều phải chứng minh.

Do đó, để tìm các cạnh quan trọng của cặp ghép cực đại, ta cần thực hiện theo các bước sau:

1.  Tìm cặp ghép cực đại $M$ của đồ thị $G$;
2.  Định hướng các cạnh của đồ thị $G$ theo $M$ để thu được đồ thị có hướng $G_M$;
3.  Thực hiện BFS để tìm tập $\mathcal U$ trong phân rã Dulmage–Mendelsohn, tức tập hợp các đỉnh không thể đi tới từ đỉnh chưa ghép dọc theo đường xen kẽ;
4.  Sử dụng [thuật toán Tarjan](../scc.md#thuật-toán-tarjan) để tìm toàn bộ các thành phần liên thông mạnh của đồ thị có hướng $G_M$;
5.  Duyệt qua các cạnh trong cặp ghép $M$, nếu cả hai đầu mút của một cạnh đều nằm trong $\mathcal U$ nhưng không nằm trong cùng một thành phần liên thông mạnh, thì nó chính là một cạnh quan trọng.

Sau khi có được cặp ghép cực đại, độ phức tạp thời gian của các bước tiếp theo là $O(|V|+|E|)$.

## Các bài toán liên quan

Sử dụng thuật toán cặp ghép cực đại trên đồ thị hai phía, ta có thể giải quyết các bài toán tối ưu tổ hợp khác.

### Tập phủ đỉnh cực tiểu trên đồ thị hai phía

Bài toán tập phủ đỉnh cực tiểu là chọn ít đỉnh nhất trong một đồ thị vô hướng sao cho mỗi cạnh đều có ít nhất một đầu mút được chọn.

Bài toán tập phủ đỉnh cực tiểu trên đồ thị tổng quát là NP-khó, nhưng đối với đồ thị hai phía, định lý Kőnig chỉ ra rằng nó có thể quy về bài toán cặp ghép cực đại, qua đó giải quyết hiệu quả. Chứng minh của định lý đồng thời cũng đưa ra cách xây dựng tập phủ đỉnh cực tiểu.

???+ note "Định lý Kőnig"
    Trong đồ thị hai phía, số lượng đỉnh trong tập phủ đỉnh cực tiểu bằng số lượng cạnh trong cặp ghép cực đại.

??? note "Chứng minh"
    Gọi $M$ là một cặp ghép cực đại của đồ thị hai phía $G=(X,Y,E)$. Gọi $U$ là tập các đỉnh chưa ghép ở phía trái, và $Z$ là tập các đỉnh trong đồ thị $G$ có thể đi tới được từ một đỉnh thuộc $U$ dọc theo một đường xen kẽ nào đó. Khi đó, tập đỉnh $C=(X\setminus Z)\cup(Y\cap Z)$ chính là tập phủ đỉnh cực tiểu cần tìm.
    
    ![](images/bigraph-match-3.svg)
    
    Trước hết, tập $C$ là một tập phủ đỉnh. Giả sử ngược lại, tồn tại cạnh $(u,v)\in E$ sao cho $u\in X\cap Z$ và $v\in Y\setminus Z$. Gọi $P_u$ là một đường xen kẽ đi tới $u$. Nếu cạnh $(u,v)$ là cạnh ghép, thì cạnh cuối cùng trong đường đi $P_u$ chính là $(v,u)$, điều này mâu thuẫn với $v\notin Z$; nếu cạnh $(u,v)$ không phải cạnh ghép, thì ta có thể kéo dài $P_u$ dọc theo cạnh $(u,v)$ để thu được một đường xen kẽ đi tới $v$, cũng mâu thuẫn với $v\notin Z$. Các mâu thuẫn này chứng tỏ mọi cạnh đều chứa ít nhất một đầu mút thuộc $C$, nên $C$ là một tập phủ đỉnh.
    
    Tiếp theo, cần chứng minh $C$ là tập phủ đỉnh cực tiểu. Để phủ toàn bộ các cạnh của cặp ghép cực đại $M$, bất kỳ tập phủ đỉnh nào cũng cần ít nhất $|M|$ đỉnh. Do đó, chỉ cần chứng minh $|C|=|M|$ thì nó chắc chắn là tập phủ đỉnh cực tiểu. Điều này tương đương với việc chứng minh rằng ngoài việc chứa đúng một đầu mút của mỗi cạnh ghép, $C$ không chứa thêm đỉnh nào khác; tức là $C$ không chứa đỉnh chưa ghép. Giả sử ngược lại, tồn tại đỉnh chưa ghép $v\in C$. Nếu $v\in X$, thì chắc chắn có $v\in U\subseteq Z$, mâu thuẫn với cách xây dựng $C$; nếu $v\in Y$, thì một đường xen kẽ đi tới $v$ chính là một đường mở đối với $M$, theo Bổ đề Berge, điều này mâu thuẫn với việc $M$ là cặp ghép cực đại. Các mâu thuẫn này chứng tỏ không tồn tại đỉnh chưa ghép như vậy, suy ra $C$ là tập phủ đỉnh cực tiểu.

Từ góc độ luồng trên mạng, bài toán tập phủ đỉnh cực tiểu chính là bài toán lát cắt cực tiểu: chọn một đỉnh phía trái tương đương với việc cắt cạnh nối giữa nó và đỉnh nguồn; chọn một đỉnh phía phải tương đương với việc cắt cạnh nối giữa nó và đỉnh đích. Từ góc độ quy hoạch tuyến tính, bài toán tập phủ đỉnh cực tiểu chính là bài toán đối ngẫu của bài toán cặp ghép cực đại. Do đó, định lý Kőnig có thể được xem là trường hợp đặc biệt của [Định lý Luồng cực đại - Lát cắt cực tiểu](../flow/max-flow.md#định-lý-luồng-cực-đại---lát-cắt-cực-tiểu), hoặc tổng quát hơn, là trường hợp đặc biệt của định lý đối ngẫu mạnh trong quy hoạch tuyến tính.

### Tập độc lập cực đại trên đồ thị hai phía

Bài toán tập độc lập cực đại là chọn nhiều đỉnh nhất trong một đồ thị vô hướng sao cho các đỉnh đôi một không kề nhau.

Đối với đồ thị tổng quát, ta có định lý sau:

???+ note "Định lý"
    Trong đồ thị $G=(V,E)$, tập đỉnh $C\subseteq V$ là tập phủ đỉnh khi và chỉ khi phần bù của nó $V\setminus C$ là tập độc lập.

??? note "Chứng minh"
    Tập đỉnh $C$ là tập phủ đỉnh khi và chỉ khi với mọi cạnh $e$ trong $E$, ít nhất một trong hai đầu mút của nó xuất hiện trong tập $C$, khi và chỉ khi trong $E$ không có cạnh nào mà cả hai đầu mút đều xuất hiện trong tập $V\setminus C$, khi và chỉ khi $V\setminus C$ là tập độc lập.

???+ note "Hệ quả"
    Trong đồ thị $G=(V,E)$, tổng kích thước của tập phủ đỉnh cực tiểu và tập độc lập cực đại bằng số lượng đỉnh.

Do đó, giống như bài toán tập phủ đỉnh cực tiểu, bài toán tập độc lập cực đại là NP-khó đối với đồ thị tổng quát, nhưng đối với đồ thị hai phía, nó có thể quy về bài toán cặp ghép cực đại để giải quyết hiệu quả.

### Phủ đường đi cực tiểu trên đồ thị có hướng không chu trình (DAG)

Bài toán phủ đường đi cực tiểu là chọn ít đường đi đơn nhất trong một đồ thị có hướng sao cho mọi đỉnh đều xuất hiện trong đúng một đường đi.

Bài toán phủ đường đi cực tiểu trên đồ thị có hướng tổng quát là NP-khó, nhưng đối với đồ thị có hướng không chu trình (DAG), bài toán này có thể quy về bài toán cặp ghép cực đại trên đồ thị hai phía. Với đồ thị có hướng không chu trình $G=(V,E)$, ta có thể dựng đồ thị hai phía $G'=(V^\text{in},V^\text{out},E')$ như sau:

-   Với mỗi đỉnh $v\in V$, lần lượt tạo một đỉnh vào $v^\text{in}$ và một đỉnh ra $v^\text{out}$. Gọi tập hợp toàn bộ đỉnh vào và đỉnh ra lần lượt là $V^\text{in}$ và $V^\text{out}$. Chúng lần lượt trở thành phía trái và phía phải của đồ thị mới.
-   Với mỗi cạnh có hướng $(u,v)\in E$, tạo cạnh vô hướng $(u^\text{out},v^\text{in})$. Tập hợp toàn bộ các cạnh vô hướng này chính là $E'$.

Từ đó, ta có kết luận sau:

???+ note "Định lý"
    Tổng kích thước của phủ đường đi cực tiểu trên đồ thị có hướng không chu trình $G=(V,E)$ và cặp ghép cực đại của đồ thị hai phía tương ứng $G'=(V^\text{in},V^\text{out},E')$ bằng số lượng đỉnh.

??? note "Chứng minh"
    Mỗi cặp ghép $M'$ của đồ thị hai phía $G'$ đều tương ứng với một đồ thị con $F$ của đồ thị $G$, sao cho bậc vào và bậc ra của mỗi đỉnh trong đồ thị con $F$ đều không quá một; nói cách khác, đồ thị con $F$ thực chất là tập hợp của một số đường đi hoặc chu trình đôi một không giao nhau trong đồ thị có hướng $G$. Nhưng vì đã giả sử trong $G$ không tồn tại chu trình, nên $F$ chỉ chứa các đường đi rời nhau. Ngược lại, với mỗi đồ thị con $F$ như vậy, ta đều có thể dựng được cặp ghép tương ứng. Vì kích thước của cặp ghép $M'$ chính là hiệu giữa số lượng đỉnh và số lượng đường đi trong $F$, nên bài toán phủ đường đi cực tiểu của đồ thị $G$ tương ứng với bài toán cặp ghép cực đại của đồ thị $G'$.

Chứng minh mang tính kiến thiết, do đó rất dễ dàng dựng lại được phủ đường đi cực tiểu tương ứng dựa trên cặp ghép cực đại thu được. Hơn nữa, cách dựng này cho thấy đối với đồ thị có hướng tổng quát, phép quy về này không còn đúng nữa, chính là vì cặp ghép trong đồ thị hai phía có thể tương ứng với chu trình trong đồ thị có hướng.

Đặc biệt, với tập hợp $X$ và quan hệ thứ tự bộ phận $P$ trên nó, ta có thể dựng đồ thị có hướng không chu trình $G=(X,P)$. Khi đó, theo [Định lý Dilworth](../../math/order-theory.md#định-lý-dilworth-và-định-lý-mirsky), kích thước của phủ đường đi cực tiểu trên đồ thị $G$ bằng độ dài của phản xích dài nhất của nó, tức là độ rộng của tập thứ tự bộ phận $(X,P)$. Vì vậy, mục này thực chất đã cung cấp một phương pháp tính hiệu quả độ rộng của một tập thứ tự bộ phận bất kỳ.

## Bài tập ví dụ

Điểm khó khi áp dụng cặp ghép trên đồ thị hai phía nằm ở khâu dựng đồ thị; mục này sẽ minh họa các kỹ thuật dựng đồ thị thông qua một số bài tập ví dụ.

???+ example "[Luogu P1129 矩阵游戏 (Trò chơi ma trận)](https://www.luogu.com.cn/problem/P1129)"
    Cho một ma trận vuông nhị phân 01, mỗi lần có thể hoán đổi hai hàng hoặc hai cột, hỏi có thể hoán đổi sao cho đường chéo chính (từ trên trái xuống dưới phải) toàn là số 1 hay không.

??? note "Lời giải"
    Nhận thấy rằng nếu tồn tại $n$ số $1$ sao cho chúng đôi một không nằm trên cùng một hàng và không nằm trên cùng một cột, thì chắc chắn có đáp án, ngược lại chắc chắn vô nghiệm. Bài toán chuyển thành kiểm tra xem có thể tìm được $n$ số $1$ như vậy hay không.
    
    Xét đối với một số $1$, việc chọn số $1$ này trong phương án cuối cùng đồng nghĩa với việc hàng và cột của số $1$ này bị chiếm dụng. Vì vậy ta có thể dựng một đồ thị hai phía gồm $n$ đỉnh phía trái và $n$ đỉnh phía phải, trong đó với mỗi phần tử bằng $1$, ta nối một cạnh giữa đỉnh phía trái ứng với hàng của nó và đỉnh phía phải ứng với cột của nó. Từ đó có thể giải bằng cặp ghép trên đồ thị hai phía.

??? note "Mã nguồn"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-match/bigraph-match_3.cpp"
    ```

???+ example "[Gym 104427B Lawyers](https://codeforces.com/gym/104427/problem/B)"
    Có $n$ luật sư đều bị buộc tội gian lận. Do đó, họ cần bào chữa cho nhau để đảm bảo mọi luật sư đều được trả tự do. Giữa $n$ luật sư này có $m$ cặp quan hệ tin cậy; một quan hệ tin cậy $(a, b)$ nghĩa là $a$ có thể bào chữa cho $b$. Bất kỳ luật sư nào được bào chữa đều sẽ được tuyên trắng án, ngoại trừ một trường hợp: nếu $a$ và $b$ bào chữa cho nhau, cả hai đều sẽ bị kết tội.
    
    Hỏi có thể làm cho mọi luật sư đều được trả tự do hay không.

??? note "Lời giải"
    Với mỗi **cặp không có thứ tự** $(a, b)$, khi $a$ có thể bào chữa cho $b$, ta nối cạnh từ cặp không có thứ tự này tới $b$, và ngược lại.
    
    Chỉ giữ lại các cặp $(a, b)$ có cạnh nối, bài toán chuyển thành tìm cặp ghép cực đại trên đồ thị hai phía gồm $m$ đỉnh phía trái và $n$ đỉnh phía phải.

??? note "Mã nguồn"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-match/bigraph-match_4.cpp"
    ```

???+ example "[Codeforces 1404E Bricks](https://codeforces.com/problemset/problem/1404/E)"
    Dùng các viên gạch kích thước $1 \times x$ để phủ khít một lưới $n \times m$, các viên gạch có thể xoay, trong đó có một số ô không thể phủ.

??? note "Lời giải"
    Xét xem phương án cuối cùng được cấu thành như thế nào:
    
    Trước hết đặt các viên gạch $1 \times 1$ lên toàn bộ các ô có thể phủ của lưới. Một viên gạch $1 \times x$ có thể được tạo thành bằng cách lần lượt «gộp hàng» $x$ viên gạch $1 \times 1$ liên tiếp trên cùng một hàng. Tương tự, một viên gạch $x \times 1$ có thể được tạo thành bằng cách lần lượt «gộp cột» $x$ viên gạch $1 \times 1$ liên tiếp trên cùng một cột.
    
    Rõ ràng, một lần gộp hàng và một lần gộp cột không thể can thiệp vào cùng một viên gạch, hơn nữa số lần gộp càng nhiều thì số lượng viên gạch càng ít. Do đó, ta có thể lấy các phép gộp hàng làm đỉnh phía trái, các phép gộp cột làm đỉnh phía phải, và các xung đột nói trên làm cạnh để dựng nên một đồ thị hai phía. Nhờ vậy, bài toán ban đầu trở thành bài toán tập độc lập cực đại trên đồ thị hai phía.

??? note "Mã nguồn"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-match/bigraph-match_5.cpp"
    ```

???+ example "[Codeforces 1139E - Maximize Mex](https://codeforces.com/problemset/problem/1139/E)"
    Có $m$ đa tập hợp chứa tổng cộng $n$ phần tử, mỗi lần xóa một phần tử khỏi một đa tập hợp nào đó, rồi truy vấn «khi chọn tối đa một phần tử trong mỗi đa tập hợp, giá trị $\operatorname{mex}$ lớn nhất có thể đạt được là bao nhiêu».

??? note "Lời giải"
    Trước tiên xét xem nếu không có thao tác xóa phần tử thì làm thế nào.
    
    Với mỗi đa tập hợp, tạo một đỉnh mới; với mỗi đáp án khả dĩ, tạo một đỉnh mới. Sau đó, với một phần tử $a$ thuộc đa tập hợp tương ứng với đỉnh $l_i$, nối một cạnh từ $l_i$ tới $r_a$. Lúc này phiên bản đơn giản hơn này trở thành một bài toán cặp ghép cực đại trên đồ thị hai phía.
    
    Bây giờ thêm lại thao tác xóa phần tử, ta thấy hoàn toàn không thể xử lý trực tiếp: việc xóa một cạnh có thể gây ra biến động lớn cho cặp ghép, độ phức tạp không thể chấp nhận được. Do đó, chi bằng làm ngược lại: mỗi lần ta thêm một cạnh vào, rồi tiếp tục tìm đường mở để tăng cặp ghép lại từ đó. Vì vậy bài toán này chỉ có thể sử dụng thuật toán Kuhn.

??? note "Mã nguồn"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-match/bigraph-match_6.cpp"
    ```

???+ example "[Luogu P3355 - 骑士共存问题 (Bài toán quân mã cùng tồn tại)](https://www.luogu.com.cn/problem/P3355)"
    Cho một bàn cờ vua kích thước $n \times n$, trong đó một số vị trí không thể đặt quân cờ, hỏi có thể đặt tối đa bao nhiêu quân mã sao cho các quân mã này không tấn công lẫn nhau.

??? note "Lời giải"
    Có thể nhận thấy rằng nếu tô màu toàn bộ bàn cờ sao cho các ô đen và ô trắng không liền kề nhau (kiểu bàn cờ vua), thì quân mã chỉ có thể tấn công tới ô khác màu với nó.
    
    Sau đó ta có thể giải trực tiếp bằng tập độc lập cực đại trên đồ thị hai phía.

??? note "Mã nguồn"
    ```cpp
    --8<-- "docs/graph/code/graph-matching/bigraph-match/bigraph-match_7.cpp"
    ```

## Bài tập luyện thêm

-   [Codeforces 1765A - Access Levels](https://codeforces.com/problemset/problem/1765/A)
-   [AtCoder abc274G - Security Camera 3](https://atcoder.jp/contests/abc274/tasks/abc274_g)
-   [Codeforces 1773D - Dominoes](https://codeforces.com/problemset/problem/1773/D)
-   [Luogu P5030 - 长脖子鹿放置](https://www.luogu.com.cn/problem/P5030)
-   [Luogu P2071 - 座位安排](https://www.luogu.com.cn/problem/P2071)
-   [LibreOJ 6002 - 最小路径覆盖](https://loj.ac/p/6002)

## Tài liệu tham khảo

-   [Kuhn's Algorithm - Maximum Bipartite Matching](https://cp-algorithms.com/graph/kuhn_maximum_bipartite_matching.html)
-   [二分图最大匹配的 König 定理及其证明](https://matrix67.com/blog/archives/116)
-   [Implementing Dinitz on bipartite graphs by adamant - Codeforces blogs](https://codeforces.com/blog/entry/118098)
-   Bondy, John Adrian, and Uppaluri Siva Ramachandra Murty. Graph theory with applications. Vol. 290. London: Macmillan, 1976.
-   Trần Dận Bá (陈胤伯). Bàn sơ lược về thuật toán cặp ghép trên đồ thị và ứng dụng (浅谈图的匹配算法及其应用). Tuyển tập luận văn thí sinh dự tuyển Đội tuyển Quốc gia Tin học Trung Quốc năm 2015.
-   [Dulmage–Mendelsohn decomposition - Wikipedia](https://en.wikipedia.org/wiki/Dulmage%E2%80%93Mendelsohn_decomposition)
-   [Notes on Dulmage–Mendelsohn decomposition](https://www.cse.iitm.ac.in/~meghana/matchings/bip-decomp.pdf)

[^hk-comp-ref]: Bast, Holger; Mehlhorn, Kurt; Schäfer, Guido; Tamaki, Hisao (2006), "Matching algorithms are fast in sparse random graphs", Theory of Computing Systems, 39 (1): 3–14.
