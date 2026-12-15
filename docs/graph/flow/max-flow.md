Trang này chủ yếu giới thiệu các kiến thức thuật toán liên quan đến bài toán luồng cực đại.

## Tổng quan

Các khái niệm cơ bản về luồng trên mạng xem tại [Giới thiệu về Luồng trên mạng](../flow.md).

Cho $G=(V,E)$ là một mạng có đỉnh nguồn và đỉnh thu, ta muốn chỉ định một luồng $f$ thích hợp trên $G$ để cực đại hóa tổng lưu lượng $|f|$ của toàn mạng (tức $\sum_{x \in V} f(s, x) - \sum_{x \in V} f(x, s)$). Bài toán này được gọi là bài toán luồng cực đại (Maximum flow problem).

## Tăng luồng Ford–Fulkerson

Tăng luồng Ford–Fulkerson là tên gọi chung cho một lớp thuật toán tính luồng cực đại. Phương pháp này vận dụng tư tưởng tham lam, thông qua việc tìm các đường tăng luồng để cập nhật và giải bài toán luồng cực đại.

### Tổng quan

Cho mạng $G$ và luồng $f$ trên $G$, ta định nghĩa như sau.

Đối với cạnh $(u, v)$, ta gọi hiệu giữa dung lượng và lưu lượng của nó là dung lượng còn lại $c_f(u,v)$ (Residual Capacity), tức $c_f(u,v)=c(u,v)-f(u,v)$.

Ta gọi đồ thị con gồm tất cả các đỉnh của $G$ và các cạnh có dung lượng còn lại lớn hơn $0$ là mạng thặng dư $G_f$ (Residual Network), tức $G_f=(V,E_f)$, trong đó $E_f=\left\{(u,v) \mid c_f(u,v)>0\right\}$.

???+ warning "Warning"
    Như chúng ta sắp đề cập ngay sau đây, lưu lượng có thể nhận giá trị âm, do đó các cạnh của $E_f$ có thể không nằm trong $E$. Sau khi đưa vào khái niệm tăng luồng, phần dưới sẽ giải thích cụ thể điều này.

Ta gọi một đường đi từ đỉnh nguồn $s$ đến đỉnh thu $t$ trên $G_f$ là đường tăng luồng (Augmenting Path). Đối với một đường tăng luồng, ta cộng thêm cùng một lượng lưu lượng vào mỗi cạnh $(u, v)$ trên đó để làm tăng tổng lưu lượng của toàn mạng; quá trình này gọi là tăng luồng (Augment). Do đó, việc tìm luồng cực đại có thể xem là sự chồng chất các luồng thu được từ nhiều lần tăng luồng.

Ngoài ra, trong quá trình tăng luồng Ford–Fulkerson, đối với mỗi cạnh $(u, v)$, ta đều tạo thêm một cạnh ngược $(v, u)$. Ta quy ước $f(u, v) = -f(v, u)$, mỗi lần tăng luồng ta thực hiện thao tác hoàn luồng (tức khi $f(u, v)$ tăng lên thì $f(v, u)$ giảm đi một lượng tương đương) để đảm bảo tính chất này.

???+ tip "Tip"
    Trong cài đặt code của thuật toán luồng cực đại, ta thường cần hỗ trợ thao tác truy cập nhanh cạnh ngược. Trong ma trận kề, thao tác này rất tầm thường ($g_{u, v} \leftrightarrow g_{v, u}$). Nhưng cài đặt phổ biến và tối ưu hơn là danh sách kề dạng mảng liên kết (chained forward star). Trong đó, một mẹo thường dùng là đánh số cạnh bắt đầu từ số chẵn (thường là $0$), và khi thêm cạnh luôn thêm ngay cạnh ngược của nó liền kề nhau để chỉ số của chúng đứng cạnh nhau. Nhờ vậy, cạnh có chỉ số $i$ và cạnh có chỉ số $i \oplus 1$ luôn giữ quan hệ là cạnh ngược của nhau.

Độc giả lần đầu tiếp xúc với phương pháp này có thể nhận thấy một điều hơi trái trực giác — lưu lượng trên cạnh ngược $f(v, u)$ có thể là một số âm. Thực tế, ta có thể nhận thấy rằng trong quá trình tăng luồng Ford–Fulkerson, thứ thực sự có ý nghĩa là dung lượng còn lại $c_f$, còn giá trị tuyệt đối của $f(v, u)$ không quan trọng. Ta có thể coi việc giảm lưu lượng trên cạnh ngược là việc tăng dung lượng còn lại $c_f(v, u)$ của cạnh ngược — điều này cũng khớp với ý nghĩa của việc hoàn luồng — dung lượng còn lại của cạnh ngược tăng lên nghĩa là sau này ta có thể đi qua cạnh ngược để triệt tiêu phần tăng luồng xuôi trước đó, đại diện cho một thao tác “hối hận” (quay lui).

Ví dụ sau có thể giúp bạn hiểu quá trình này. Giả sử $G$ là một mạng có dung lượng đơn vị, ta xét quá trình sau:

-   Trên $G$ có nhiều đường tăng luồng, trong đó ta chọn thực hiện một lần tăng luồng đi qua $u, v$ theo thứ tự đó (như hình bên trái), lưu lượng tăng thêm $1$.
-   Ta nhận thấy nếu thực hiện tăng luồng như hình ở giữa, lưu lượng cực đại cục bộ này không phải $1$ mà là $2$. Nhưng do cạnh hướng vào $u$ và cạnh xuất phát từ $v$ đã dùng hết dung lượng ở lần tăng luồng đầu tiên, lúc này ta không thể thực hiện tăng luồng như hình ở giữa. Điều này có nghĩa là luồng hiện tại của ta chưa đủ tối ưu, nhưng cục bộ có thể không còn đường tăng luồng nào khác (chỉ đi qua các cạnh trong đồ thị gốc mà không qua cạnh ngược).
-   Bây giờ đưa vào thao tác hoàn luồng. Sau lần tăng luồng đầu tiên, việc hoàn luồng nghĩa là $c_f(v, u)$ tăng thêm $1$ dung lượng còn lại, tức tương đương với việc thêm mới cạnh $(v, u)$, do đó ta có thể thực hiện thêm một lần tăng luồng đi qua $p, v, u, q$ theo thứ tự đó (như đường màu cam ở hình bên phải). Lưu lượng trên cạnh vô hướng $(u, v)$ triệt tiêu nhau qua hai lần tăng luồng, và ta ngạc nhiên phát hiện kết quả chồng chất của hai lần tăng luồng thực chất tương đương với hình ở giữa.

![](./images/max-flow-augment.svg)

Ví dụ trên cho thấy hiệu ứng “triệt tiêu” của hoàn luồng giúp ta không cần lo lắng về việc chọn đường tăng luồng theo thứ tự “sai”.

Dễ thấy, chỉ cần trên $G_f$ còn tồn tại đường tăng luồng, việc tăng luồng trên đó sẽ làm tăng tổng lưu lượng; ngược lại, điều đó chứng tỏ tổng lưu lượng đã đạt giá trị lớn nhất có thể, quá trình giải kết thúc. Đó chính là quá trình tăng luồng Ford–Fulkerson.

### Định lý Luồng cực đại - Lát cắt cực tiểu

Ta đã nắm sơ lược tư tưởng của tăng luồng Ford–Fulkerson, nhưng làm thế nào để chứng minh tính đúng đắn của phương pháp này? Tại sao luồng $f$ sau khi kết thúc tăng luồng lại là luồng cực đại?

Thực tế, tính đúng đắn của tăng luồng Ford–Fulkerson tương đương với Định lý Luồng cực đại - Lát cắt cực tiểu (The Maxflow-Mincut Theorem). Định lý này chỉ ra rằng, với mọi mạng $G = (V, E)$, luồng cực đại $f$ và lát cắt cực tiểu $\{S, T\}$ trên đó luôn thỏa mãn $|f| = ||S, T||$.

Để chứng minh định lý Luồng cực đại - Lát cắt cực tiểu, trước tiên ta xuất phát từ một bổ đề: đối với mạng $G = (V, E)$, lấy bất kỳ một luồng $f$ và một lát cắt $\{S, T\}$, ta luôn có $|f| \leq ||S, T||$, trong đó dấu bằng xảy ra khi và chỉ khi mọi cạnh thuộc $\{(u, v) | u \in S, v \in T\}$ đều bão hòa (đầy luồng), và mọi cạnh thuộc $\{(u, v) | u \in T, v \in S\}$ đều rỗng luồng.

???+ note "Chứng minh"
    $$
    \begin{aligned}
    |f| & = f(s) \\
        & = \sum_{u \in S} f(u) \\
        & = \sum_{u \in S} \left( \sum_{v \in V} f(u, v) - \sum_{v \in V} f(v, u) \right) \\
        & = \sum_{u \in S} \left( \sum_{v \in T} f(u, v) + \sum_{v \in S} f(u, v) - \sum_{v \in T} f(v, u) - \sum_{v \in S} f(v, u) \right) \\
        & = \sum_{u \in S} \left( \sum_{v \in T} f(u, v) - \sum_{v \in T} f(v, u) \right) + \sum_{u \in S} \sum_{v \in S} f(u, v) - \sum_{u \in S} \sum_{v \in S} f(v, u) \\
        & = \sum_{u \in S} \left( \sum_{v \in T} f(u, v) - \sum_{v \in T} f(v, u) \right) \\
        & \leq \sum_{u \in S} \sum_{v \in T} f(u, v) \\
        & \leq \sum_{u \in S} \sum_{v \in T} c(u, v) \\
        & = ||S, T|| \\
    \end{aligned}
    $$
    
    Để dấu bằng xảy ra, dấu bất đẳng thức thứ nhất đòi hỏi mọi cạnh thuộc $\{(u, v) \mid u \in T, v \in S\}$ đều rỗng luồng, dấu bất đẳng thức thứ hai đòi hỏi mọi cạnh thuộc $\{(u, v) \mid u \in S, v \in T\}$ đều đầy luồng. Bổ đề ban đầu được chứng minh.

Vậy đối với mạng bất kỳ, liệu điều kiện dấu bằng trên có luôn thỏa mãn hay không? Nếu câu trả lời là có, thì định lý Luồng cực đại - Lát cắt cực tiểu được chứng minh. Dưới đây ta thử chứng minh.

???+ note "Chứng minh"
    Giả sử sau một vòng tăng luồng nào đó, ta thu được luồng $f$ sao cho trên $G_f$ không còn đường tăng luồng, tức trên $G_f$ không tồn tại đường đi từ $s$ đến $t$. Lúc này ta ký hiệu tập các đỉnh có thể đi tới từ $s$ là $S$, và đặt $T = V \setminus S$.
    
    Hiển nhiên, $\{S, T\}$ là một lát cắt của $G_f$, và $||S, T|| = \sum_{u \in S} \sum_{v \in T} c_f(u, v) = 0$. Do dung lượng còn lại là không âm, điều này cũng có nghĩa là với mọi $u \in S, v \in T, (u, v) \in E_f$, đều có $c_f(u, v) = 0$. Dưới đây ta chia các cạnh này thành hai trường hợp: cạnh tồn tại trong đồ thị gốc và cạnh ngược để xét:
    
    -   $(u, v) \in E$: Lúc này, $c_f(u, v) = c(u, v) - f(u, v) = 0$, do đó có $c(u, v) = f(u, v)$, tức mọi cạnh thuộc $\{(u, v) \mid u \in S, v \in T\}$ đều đầy luồng;
    -   $(v, u) \in E$: Lúc này, $c_f(u, v) = c(u, v) - f(u, v) = 0 - f(u, v) = f(v, u) = 0$, tức mọi cạnh thuộc $\{(v, u) \mid u \in S, v \in T\}$ đều rỗng luồng.
    
    Do đó, sau khi dừng tăng luồng, luồng $f$ nói trên thỏa mãn điều kiện dấu bằng. Theo quan hệ độ lớn đã chỉ ra trong bổ đề, một cách tự nhiên, $f$ là một luồng cực đại của $G$, và $\{S, T\}$ là một lát cắt cực tiểu của $G$.

Dễ thấy, định lý Kőnig là trường hợp đặc biệt của định lý Luồng cực đại - Lát cắt cực tiểu. Thực chất, chúng đều liên quan đến tính đối ngẫu trong quy hoạch tuyến tính.

### Phân tích độ phức tạp thời gian

Trên mạng $G = (V, E)$ có lưu lượng nguyên, một cách tầm thường, giả sử lưu lượng mỗi lần tăng luồng đều là số nguyên, thì một cận trên cho độ phức tạp thời gian của tăng luồng Ford–Fulkerson là $O(|E||f|)$, trong đó $f$ là luồng cực đại trên $G$. Đó là vì độ phức tạp thời gian của một vòng tăng luồng đơn lẻ là $O(|E|)$, và việc tăng luồng sẽ làm tăng tổng lưu lượng, nên số vòng tăng luồng không thể vượt quá $|f|$.

Với các cách cài đặt khác nhau của tăng luồng Ford–Fulkerson, độ phức tạp thời gian cũng khác nhau. Các cài đặt phổ biến hơn gồm có các thuật toán như Edmonds–Karp, Dinic, SAP, ISAP, chúng ta sẽ lần lượt giới thiệu dưới đây.

### Thuật toán Edmonds–Karp

#### Tư tưởng thuật toán

Làm thế nào để tìm đường tăng luồng trong $G_f$? Khi xét cài đặt cụ thể của tăng luồng Ford–Fulkerson, phương án tự nhiên nhất là sử dụng BFS. Lúc này, tăng luồng Ford–Fulkerson biểu hiện thành thuật toán Edmonds–Karp. Quy trình cụ thể như sau:

-   Nếu trên $G_f$ ta có thể BFS từ $s$ đến được $t$, thì ta đã tìm thấy một đường tăng luồng mới.

-   Với đường tăng luồng $p$, ta tính giá trị nhỏ nhất của dung lượng còn lại trên các cạnh mà $p$ đi qua: $\Delta = \min_{(u, v) \in p} c_f(u, v)$. Ta cộng thêm $\Delta$ lưu lượng cho mỗi cạnh trên $p$, và hoàn lại $\Delta$ lưu lượng cho các cạnh ngược của chúng, làm luồng cực đại tăng thêm $\Delta$.

-   Vì ta đã thay đổi lưu lượng, nên ta thu được $G_f$ mới, ta lặp lại quá trình trên với $G_f$ mới cho đến khi không còn đường tăng luồng, khi đó lưu lượng không tăng nữa.

Thuật toán trên chính là thuật toán Edmonds–Karp.

#### Phân tích độ phức tạp thời gian

Tiếp theo hãy thử phân tích độ phức tạp thời gian của thuật toán Edmonds–Karp.

Hiển nhiên, độ phức tạp thời gian của một vòng tăng luồng bằng BFS là $O(|E|)$.

Cận trên của tổng số vòng tăng luồng là $O(|V||E|)$. Khẳng định này trong các tài liệu trên mạng thường bị chứng minh sai (hoặc bị lướt qua một cách mập mờ). Dưới đây ta thử đưa ra một chứng minh tương đối chặt chẽ[^ref_ek].

???+ note "Chứng minh cận trên của tổng số vòng tăng luồng"
    Trước tiên, ta đưa vào một bổ đề — Bổ đề đường đi ngắn nhất không giảm. Cụ thể, ta ký hiệu $d_f(u)$ là khoảng cách từ đỉnh $u$ đến đỉnh nguồn $s$ trên $G_f$ (tức độ dài đường đi ngắn nhất, dưới đây cũng vậy). Đối với một vòng tăng luồng nào đó, ta dùng $f$ và $f'$ lần lượt biểu diễn luồng trước khi tăng và luồng sau khi tăng; ta khẳng định rằng với mọi đỉnh $u$, việc tăng luồng luôn làm cho $d_{f'}(u) \geq d_f(u)$. Ta sẽ chứng minh bổ đề này ngay sau đây.
    
    Ta gọi cạnh có dung lượng còn lại nhỏ nhất trên đường tăng luồng là cạnh bão hòa (nếu có nhiều cạnh cùng nhỏ nhất thì lấy bất kỳ một cạnh). Nếu một cạnh có hướng $(u, v)$ được chọn làm cạnh bão hòa, việc tăng luồng sẽ làm cạn kiệt dung lượng còn lại của nó dẫn đến cạnh bão hòa biến mất, đồng thời việc hoàn luồng dẫn đến cạnh ngược được thêm mới (nếu trước đó cạnh ngược chưa tồn tại), tức $(u, v) \not \in E_{f'}$ và $(v, u) \in E_{f'}$. Phân tích trên cho ta biết rằng đối với cạnh vô hướng $(u, v)$, hai chiều được tăng luồng của nó luôn xuất hiện luân phiên.
    
    Khi tăng luồng dọc theo $(u, v)$ trên $G_f$, ta có $d_f(u) + 1 = d_f(v)$, sau đó mạng thặng dư trở thành $G_{f'}$. Khi tăng luồng dọc theo $(v, u)$ trên $G_{f'}$, ta có $d_{f'}(v) + 1 = d_{f'}(u)$. Theo bổ đề đường đi ngắn nhất không giảm lại có $d_{f'}(v) \geq d_f(v)$, nối tất cả các biểu thức lại, ta thu được $d_{f'}(u) \geq d_{f}(u) + 2$. Nói cách khác, nếu cạnh có hướng $(u, v)$ được chọn làm cạnh bão hòa, thì so với lần trước đó nó được chọn làm cạnh bão hòa, khoảng cách từ $u$ đến $s$ tăng thêm ít nhất $2$.
    
    Khoảng cách từ $s$ đến một đỉnh bất kỳ không thể vượt quá $|V|$; kết hợp với tính chất trên, ta thấy số lần mỗi cạnh được chọn làm cạnh bão hòa là $O(|V|)$, nhân với số cạnh sẽ thu được cận trên của tổng số vòng tăng luồng là $O(|V||E|)$.
    
    Tiếp theo ta chứng minh bổ đề đường đi ngắn nhất không giảm, tức $d_{f'}(u) \geq d_f(u)$. Chứng minh này không khó, nhưng có thể hơi lắt léo, độc giả có thể dừng lại suy nghĩ kỹ một chút.
    
    ???+ note "Chứng minh bổ đề đường đi ngắn nhất không giảm"
        Xét phản chứng. Đối với một vòng tăng luồng nào đó, giả sử tồn tại một số đỉnh mà sau vòng tăng luồng này khoảng cách từ chúng đến $s$ giảm đi so với trước khi tăng luồng. Ta gọi $v$ là đỉnh có khoảng cách đến $s$ nhỏ nhất trong số đó (tức $v = \arg \min_{x \in V, d_{f'}(x) < d_f(x)} d_{f'}(x)$). Chú ý rằng theo giả thiết phản chứng, lúc này $d_{f'}(v) < d_f(v)$ là điều kiện đã biết.
        
        Trên đường đi ngắn nhất từ $s$ đến $v$ trong $G_{f'}$, ta gọi $u$ là đỉnh đứng ngay trước $v$, tức $d_{f'}(u) + 1 = d_{f'}(v)$.
        
        Để $u$ không phá vỡ tính chất “khoảng cách nhỏ nhất” của $v$, $u$ phải thỏa mãn $d_{f'}(u) \geq d_f(u)$.
        
        Với bất đẳng thức trên, ta cộng thêm $1$ vào hai vế, được $d_{f'}(v) \geq d_f(u) + 1$. Áp dụng giả thiết phản chứng để nới rộng, ta thu được $d_f(v) > d_f(u) + 1$.
        
        Dưới đây ta thử xét chiều tăng luồng trên $(u, v)$.
        
        -   Giả sử cạnh có hướng $(u, v) \in E_f$. Theo tính chất của BFS “tìm kiếm theo chiều rộng”, ta có $d_f(u) + 1 \geq d_f(v)$. Biểu thức này xung đột với kết quả nới rộng ở trên, dẫn đến mâu thuẫn.
        -   Giả sử cạnh có hướng $(u, v) \not \in E_f$. Theo định nghĩa của $u$ ta đã biết $(u, v) \in E_{f'}$, do đó sự tồn tại của cạnh này bắt buộc phải là kết quả của việc vòng tăng luồng hiện tại đi qua $(v, u)$ và hoàn luồng sinh ra cạnh ngược, tức là $d_f(v) + 1 = d_f(u)$. Biểu thức này xung đột với kết quả nới rộng ở trên, dẫn đến mâu thuẫn.
        
        Do tăng luồng theo bất kỳ chiều nào trên $(u, v)$ đều dẫn đến mâu thuẫn, ta biết giả thiết phản chứng không đúng, bổ đề đường đi ngắn nhất không giảm được chứng minh.

Nhân độ phức tạp của một vòng tăng luồng BFS với cận trên của số vòng tăng luồng, ta thu được độ phức tạp thời gian của thuật toán Edmonds–Karp là $O(|V||E|^2)$.

#### Cài đặt code

Một cách cài đặt khả dĩ của thuật toán Edmonds–Karp như sau.

??? note "Mã tham khảo"
    ```cpp
    constexpr int MAXN = 250;
    constexpr int INF = 0x3f3f3f3f;
    
    struct Edge {
      int from, to, cap, flow;
    
      Edge(int u, int v, int c, int f) : from(u), to(v), cap(c), flow(f) {}
    };
    
    struct EK {
      int n, m;            // n: số đỉnh, m: số cạnh
      vector<Edge> edges;  // edges: tập hợp tất cả các cạnh
      vector<int>
          G[MAXN];  // G: đỉnh x -> chỉ số trong edges của tất cả các cạnh của x
      int a[MAXN], p[MAXN];  // a: đỉnh x -> luồng tối đa mà cạnh gần nhất tới x cấp
                             // cho nó trong quá trình BFS p: đỉnh x -> cạnh gần
                             // nhất tới x trong quá trình BFS
    
      void init(int n) {
        for (int i = 0; i < n; i++) G[i].clear();
        edges.clear();
      }
    
      void AddEdge(int from, int to, int cap) {
        edges.push_back(Edge(from, to, cap, 0));
        edges.push_back(Edge(to, from, 0, 0));
        m = edges.size();
        G[from].push_back(m - 2);
        G[to].push_back(m - 1);
      }
    
      int Maxflow(int s, int t) {
        int flow = 0;
        for (;;) {
          memset(a, 0, sizeof(a));
          queue<int> Q;
          Q.push(s);
          a[s] = INF;
          while (!Q.empty()) {
            int x = Q.front();
            Q.pop();
            for (int i = 0; i < G[x].size();
                 i++) {  // Duyệt các cạnh xuất phát từ x
              Edge& e = edges[G[x][i]];
              if (!a[e.to] && e.cap > e.flow) {
                p[e.to] = G[x][i];  // G[x][i] là cạnh gần nhất tới đỉnh e.to
                a[e.to] = min(
                    a[x],
                    e.cap - e.flow);  // Luồng mà cạnh gần nhất tới e.to cấp cho nó
                Q.push(e.to);
              }
            }
            if (a[t]) break;  // Nếu đỉnh thu đã nhận được luồng, thoát BFS
          }
          if (!a[t])
            break;  // Nếu đỉnh thu không nhận được luồng, chứng tỏ nguồn và thu
                    // không cùng thành phần liên thông
          for (int u = t; u != s;
               u = edges[p[u]].from) {  // Truy vết ngược qua u đường đi s -> t
                                        // trong quá trình BFS
            edges[p[u]].flow +=
                a[t];  // Tăng giá trị flow trên các cạnh thuộc đường đi
            edges[p[u] ^ 1].flow -= a[t];  // Giảm giá trị flow trên đường đi ngược
          }
          flow += a[t];
        }
        return flow;
      }
    };
    ```

### Thuật toán Dinic

#### Tư tưởng thuật toán

Xét việc phân tầng $G_f$ bằng BFS trước khi tăng luồng, tức dựa vào khoảng cách $d(u)$ từ đỉnh $u$ đến đỉnh nguồn $s$ để chia các đỉnh thành nhiều tầng. Quy định luồng đi qua $u$ chỉ có thể chảy sang đỉnh $v$ ở tầng kế tiếp, tức xóa bỏ các cạnh ra từ $u$ tới các đỉnh có chỉ số tầng bằng hoặc nhỏ hơn, ta gọi phần còn lại của $G_f$ là đồ thị phân tầng (Level Graph). Một cách hình thức, ta gọi $G_L = (V, E_L)$ là đồ thị phân tầng của $G_f = (V, E_f)$, trong đó $E_L = \left\{ (u, v) \mid (u, v) \in E_f, d(u) + 1 = d(v) \right\}$.

Nếu trên đồ thị phân tầng $G_L$ ta tìm được một luồng tăng $f_b$ cực đại (theo nghĩa bao hàm), sao cho chỉ xét trên $G_L$ thì không thể mở rộng luồng $f_b$ thêm được nữa, thì ta gọi $f_b$ là luồng chặn (Blocking Flow) của $G_L$.

??? warning "Warning"
    Mặc dù ở phần trên ta chỉ định nghĩa tăng luồng / luồng tăng trên một đường tăng luồng đơn lẻ, nhưng theo nghĩa rộng, thuật ngữ “tăng luồng” không chỉ dùng cho luồng tăng trên một đường đi đơn lẻ, mà còn có thể dùng cho hợp của nhiều luồng tăng — nghĩa thứ hai này mới chính là nghĩa được sử dụng khi ta định nghĩa luồng chặn.

Sau khi định nghĩa đồ thị phân tầng và luồng chặn, quy trình của thuật toán Dinic như sau.

1.  Dùng BFS trên $G_f$ để tạo đồ thị phân tầng $G_L$.
2.  Dùng DFS trên $G_L$ để tìm luồng chặn $f_b$.
3.  Gộp $f_b$ vào luồng $f$ ban đầu, tức $f \leftarrow f + f_b$.
4.  Lặp lại quá trình trên cho đến khi không còn đường đi từ $s$ đến $t$.

Lúc này $f$ chính là luồng cực đại.

Trước khi phân tích độ phức tạp của thuật toán này, ta cần giải thích đặc biệt về quá trình “Dùng DFS trên $G_L$ để tìm luồng chặn $f_b$”. Mặc dù việc BFS tạo đồ thị phân tầng đối với độc giả của trang này là điều hiển nhiên, nhưng quá trình DFS tìm luồng chặn lại đòi hỏi một chút kỹ thuật — ta cần đưa vào tối ưu hóa cung hiện tại.

Nhận thấy trong quá trình DFS trên $G_L$, nếu đỉnh $u$ đồng thời có rất nhiều cạnh vào và cạnh ra, và mỗi lần $u$ nhận luồng từ cạnh vào đều duyệt lại danh sách cạnh ra để quyết định truyền luồng cho cạnh ra nào, thì độ phức tạp thời gian cục bộ tại $u$ trong trường hợp xấu nhất có thể đạt $O(|E|^2)$. Để tránh nhược điểm này, nếu tại một thời điểm nào đó ta đã biết cạnh $(u, v)$ đã tăng luồng tới giới hạn (cạnh $(u, v)$ không còn dung lượng còn lại hoặc phía sau $v$ đã tăng luồng tới mức tắc nghẽn), thì luồng của $u$ không cần thử đi qua cạnh ra $(u, v)$ nữa. Dựa vào đó, đối với mỗi đỉnh $u$, ta duy trì cạnh ra đầu tiên trong danh sách cạnh ra của $u$ mà vẫn còn cần phải thử. Theo thói quen, ta gọi con trỏ được duy trì này là cung hiện tại (current arc), và gọi cách làm này là tối ưu hóa cung hiện tại.

??? note "Tăng luồng đa nhánh"
    Tăng luồng đa nhánh là một tối ưu hằng số của thuật toán Dinic — nếu trên đồ thị phân tầng ta tìm được một đường tăng luồng $p$ từ $s$ đến $t$, thì tiếp theo ta không nhất thiết phải xuất phát lại từ $s$ để tìm đường tăng luồng kế tiếp, mà có thể xuất phát từ vị trí cuối cùng trên $p$ vẫn còn dung lượng còn lại để tìm một nhánh rẽ nhằm tăng luồng. Xét tính nhất quán với dạng quay lui, tối ưu này cũng rất tự nhiên trong cài đặt code DFS.
    
    ??? failure "Ngộ nhận thường gặp"
        Có lẽ do nhiều tài liệu trên mạng diễn đạt sai lệch dẫn đến truyền tai nhau sai sự thật, khá nhiều thí sinh thích gộp chung tối ưu hóa cung hiện tại và tăng luồng đa nhánh thành hai tối ưu của thuật toán Dinic. Thực chất, tối ưu hóa cung hiện tại là một phần dùng để đảm bảo tính đúng đắn về độ phức tạp thời gian của Dinic, còn tăng luồng đa nhánh chỉ là một tối ưu hằng số không làm thay đổi độ phức tạp.

#### Phân tích độ phức tạp thời gian

Sau khi áp dụng tối ưu hóa cung hiện tại, phân tích độ phức tạp thời gian của thuật toán Dinic như sau.

Trước tiên, ta thử chứng minh độ phức tạp thời gian của DFS tìm luồng chặn trong một vòng tăng luồng là $O(|V||E|)$.

???+ note "Chứng minh độ phức tạp thời gian của một vòng tăng luồng"
    Xét mỗi đường tăng luồng trong luồng chặn $f_b$, chúng đều là kết quả thu được bằng cách mỗi lần nhảy theo cung hiện tại trên $G_L$, trong đó số bước nhảy mà mỗi đường tăng luồng trải qua không thể nhiều hơn $|V|$.
    
    Mỗi khi tìm được một đường tăng luồng thì có một cạnh bão hòa biến mất (dung lượng còn lại về 0). Xét mỗi đường tăng luồng trong luồng chặn $f_b$, ta ký hiệu tập các cạnh bão hòa bị chúng đưa về 0 là $E_1$. Xét tính chất phân tầng của $G_L$, sau khi cạnh bão hòa biến mất thì cạnh ngược của nó không thể bị các đường tăng luồng khác đi qua trong cùng một vòng tăng luồng, do đó $E_1$ là tập con của $E_L$.
    
    Ngoài ra, đối với trường hợp nhảy theo cung hiện tại nhưng do một vị trí nào đó bị tắc nghẽn nên không tìm được đường tăng luồng thành công, ta ký hiệu tập các cạnh cuối cùng trên những đường đi không hoàn chỉnh này là $E_2$. Các phần tử của $E_2$ chưa bão hòa, nên $E_1$ và $E_2$ rời nhau, và $E_1 \cup E_2$ vẫn là tập con của $E_L$.
    
    Do mỗi phần tử của $E_1 \cup E_2$ đều không tiêu tốn quá $|V|$ bước nhảy (và sau khi dùng tối ưu tăng luồng đa nhánh thì một số bước nhảy sẽ được tính lặp), nên tổng hợp lại, tổng số bước nhảy trong quá trình DFS không thể nhiều hơn $|V||E_L|$.
    
    ??? failure "Một chứng minh sai thường gặp"
        Với mỗi đỉnh, ta duy trì cạnh tiếp theo có thể tăng luồng, mà cung hiện tại thay đổi tối đa $|E|$ lần, từ đó độ phức tạp thời gian xấu nhất của một vòng tăng luồng là $O(|V||E|)$.
    
    ??? bug "Bug"
        “Cung hiện tại thay đổi tối đa $|E|$ lần” không suy ra được “mỗi đỉnh truy cập các cạnh ra của nó tối đa $|E|$ lần”. Đó là vì việc truy cập cung hiện tại không nhất thiết làm cạn kiệt dung lượng còn lại trên đó, đỉnh $u$ có thể truy cập cùng một cung hiện tại nhiều lần.

Nhận thấy số tầng của đồ thị phân tầng hiển nhiên không thể vượt quá $|V|$; nếu ta chứng minh được số tầng của đồ thị phân tầng tăng nghiêm ngặt trong quá trình tăng luồng, thì số vòng tăng luồng của thuật toán Dinic là $O(|V|)$. Tiếp theo ta thử chứng minh kết luận này[^ref_dinic].

???+ note "Chứng minh tính đơn điệu của số tầng đồ thị phân tầng"
    Ta cần đưa vào một khái niệm trong lớp thuật toán đẩy tiền luồng (một lớp thuật toán luồng cực đại khác) — nhãn độ cao. Để diễn đạt chứng minh thuận tiện hơn khi kết hợp với nhãn độ cao, trong quá trình chứng minh, ta đặt $d_f(u)$ là khoảng cách từ đỉnh $u$ đến **đỉnh thu** $t$ trên $G_f$, thực hiện phân tầng xuất phát từ **đỉnh thu** thay vì đỉnh nguồn (điều này không có sự khác biệt về bản chất). Đối với một vòng tăng luồng nào đó, ta dùng $f$ và $f'$ lần lượt biểu diễn luồng trước và sau khi tăng luồng. Sau khi giải và cộng luồng chặn trong vòng tăng luồng đó, ký hiệu đồ thị phân tầng biến đổi từ $G_L = (V, E_L)$ thành $G'_{L} = (V, E'_L)$.
    
    Ta đưa ra một định nghĩa tạm thời không quá chặt chẽ cho nhãn độ cao — trên mạng $G = (V, E)$, gọi $h$ là hàm ánh xạ từ tập đỉnh $V$ vào tập số nguyên $N$, $h$ là một nhãn độ cao hợp lệ trên $G$ khi và chỉ khi $h(u) \leq h(v) + 1$ luôn đúng với mọi $(u, v) \in E$.
    
    Xét tất cả các phần tử $(u, v)$ của $E_{f'}$, ta thấy lý do $(u, v) \in E_{f'}$ là một trong hai trường hợp sau.
    
    -   $(u, v) \in E_f$, và dung lượng còn lại chưa cạn kiệt trong vòng tăng luồng này — theo định nghĩa đường đi ngắn nhất, lúc này ta có $d_f(u) \leq d_f(v) + 1$;
    -   $(u, v) \not \in E_f$, nhưng trong vòng tăng luồng này luồng chặn đi qua $(v, u)$ và hoàn luồng sinh ra cạnh ngược — theo định nghĩa đồ thị phân tầng và luồng chặn, lúc này ta có $d_f(u) + 1 = d_f(v)$.
    
    Quan sát trên cho ta một kết luận — $d_f$ là một nhãn độ cao hợp lệ trên $G_{f'}$. Tất nhiên, trên đồ thị con $G'_L$ của $G_{f'}$ cũng vậy.
    
    Bây giờ, xét một đường tăng luồng $p = (s, \dots, u, v, \dots, t)$ trên $G'_L$, theo thứ tự ngược lại của các đỉnh trên $p$ (từ $t$ đến $s$), ta xét quá trình bắt đầu từ đường đi rỗng và mỗi lần thêm một đỉnh. Giả sử đỉnh $v$ đã được thêm vào, đỉnh $u$ đang được thêm vào, ta thấy rằng sau khi thêm đỉnh $u$, theo định nghĩa đồ thị phân tầng, giá trị $d_{f'}(u)$ tăng thêm $1$ so với $d_{f'}(v)$; đồng thời, do $d_f$ là nhãn độ cao hợp lệ trên $G'_L$, giá trị $d_f(u)$ có thể tăng thêm $1$ so với $d_f(v)$, cũng có thể giữ nguyên hoặc giảm đi. Do đó, sau khi thêm toàn bộ đường đi, ta thu được $d_{f'}(s) \geq d_f(s)$, trong đó điều kiện cần và đủ để xảy ra dấu bằng là $d_f(u) = d_f(v) + 1$ luôn đúng với mọi $(u, v) \in p$. Nếu bất đẳng thức này không thể xảy ra dấu bằng, thì ta có $d_{f'}(s) > d_f(s)$ — tức là kết luận ta mong muốn “số tầng của đồ thị phân tầng tăng nghiêm ngặt trong quá trình tăng luồng”. Dưới đây ta thử chứng minh bất đẳng thức này không thể xảy ra dấu bằng.
    
    Xét phản chứng, ta giả sử $d_{f'}(s) = d_f(s)$ đúng, và thử suy ra mâu thuẫn. Bây giờ ta khẳng định rằng trên $G'_L$, $p$ chứa ít nhất một cạnh $(u, v)$ thỏa mãn $(u, v)$ không tồn tại trên $G_L$. Nếu không có cạnh như vậy, xét $d_f(s) = d_{f'}(s)$, kết hợp với định nghĩa đồ thị phân tầng và luồng chặn, việc tăng luồng trên $G_L$ lẽ ra vẫn chưa hoàn thành. Để không phát sinh mâu thuẫn trên, khẳng định của ta buộc phải đúng.
    
    Gọi $(u, v)$ là cạnh thỏa mãn điều kiện của khẳng định, lý do nó thỏa mãn khẳng định chỉ có thể là một trong hai trường hợp sau.
    
    -   $(u, v) \in E_f$ nhưng $d_f(u) \leq d_f(v) + 1$ không xảy ra dấu bằng, nên theo định nghĩa đồ thị phân tầng suy ra $(u, v) \not \in E_L$, và nó được thêm vào $E'_L$ trong lần phân tầng lại mới sau khi tăng luồng;
    -   $(u, v) \not \in E_f$, điều này nghĩa là việc sinh ra cạnh $(u, v)$ là kết quả của việc luồng chặn trong vòng tăng luồng hiện tại đi qua $(v, u)$ và hoàn luồng sinh ra cạnh ngược, tức là $d_f(u) = d_f(v) - 1$.
    
    Vì dù thỏa mãn khẳng định theo cách nào ta đều thu được $d_f(u) \neq d_f(v) + 1$, tức là điều kiện cần và đủ để $d_{f'}(s) \geq d_f(s)$ xảy ra dấu bằng không thể thỏa mãn, điều này xung đột với giả thiết phản chứng $d_{f'}(s) = d_f(s)$, mệnh đề ban đầu được chứng minh.
    
    ??? failure "Một chứng minh sai thường gặp khác"
        Xét phản chứng. Giả sử số tầng của đồ thị phân tầng sau khi kết thúc một vòng tăng luồng bằng với ban đầu, thì trên đồ thị phân tầng vẫn phải tồn tại ít nhất một đường tăng luồng từ $s$ đến $t$ thỏa mãn hiệu số tầng giữa hai đỉnh kề nhau bằng $1$. Đường tăng luồng này chưa được tăng luồng chứng tỏ vòng tăng luồng đó chưa kết thúc. Để không phát sinh mâu thuẫn trên, mệnh đề ban đầu đúng.
    
    ??? bug "Bug"
        “Đường đi ngắn nhất $s$-$t$ trên đồ thị phân tầng mới sau khi kết thúc một vòng tăng luồng bằng với ban đầu” không thể suy ra “vòng tăng luồng đó trên đồ thị phân tầng cũ chưa kết thúc”. Đó là vì không có lý do gì để khẳng định tập cạnh của hai đồ thị phân tầng là giống nhau, đường đi ngắn nhất $s$-$t$ trên đồ thị phân tầng mới có thể đi qua cạnh không tồn tại trên đồ thị phân tầng cũ.

Nhân độ phức tạp thời gian một vòng tăng luồng $O(|V||E|)$ với số vòng tăng luồng $O(|V|)$, độ phức tạp thời gian của thuật toán Dinic là $O(|V|^2|E|)$.

Nếu muốn làm cho thời gian chạy thực tế của thuật toán Dinic tiệm cận cận trên lý thuyết của nó, ta cần tạo ra các mạng có tính chất đặc biệt làm đầu vào. Các kỳ thi lập trình thi đấu khi khảo sát luồng trên mạng thường chú trọng vào kỹ năng mô hình hóa bài toán gốc thành bài toán luồng trên mạng. Lúc này, mô hình của ta thường không chứa những tính chất đặc biệt khiến thuật toán Dinic chạy chậm; ngược lại, thuật toán Dinic có hiệu suất rất xuất sắc trên phần lớn các đồ thị. Do đó, giới hạn dữ liệu của các bài toán luồng trên mạng thường khá lớn, cách làm “thay giá trị $|V|, |E|$ vào $|V|^2|E|$ để ước lượng thời gian chạy” là không phù hợp. Thực tế, để ước lượng chính xác đòi hỏi thí sinh phải có nhất định kinh nghiệm về hiệu suất thực tế của thuật toán Dinic, độc giả có thể luyện tập thêm nhiều.

#### Phân tích độ phức tạp thời gian trong các trường hợp đặc biệt

Trên một số đồ thị có tính chất tốt, thuật toán Dinic có độ phức tạp thời gian tốt hơn.

Đối với mạng $G = (V, E)$, nếu mọi cạnh của nó đều có dung lượng bằng $1$, tức $c(u, v) \in \{0, 1\}$ luôn đúng với mọi $(u, v) \in E$, thì ta gọi $G$ có dung lượng đơn vị (Unit Capacity).

Trong mạng có dung lượng đơn vị, độ phức tạp thời gian của một vòng tăng luồng trong thuật toán Dinic là $O(|E|)$.

???+ note "Chứng minh"
    Đó là vì mỗi lần tăng luồng đều khiến tất cả các cạnh trên đường tăng luồng bão hòa và biến mất, nên trong một vòng tăng luồng mỗi cạnh chỉ có thể được tăng luồng một lần.

Trong mạng có dung lượng đơn vị, số vòng tăng luồng của thuật toán Dinic là $O(|E|^{\frac{1}{2}})$.

???+ note "Chứng minh"
    Lấy đỉnh nguồn $s$ làm tâm để phân tầng, gọi $d_f(u)$ là khoảng cách từ đỉnh $u$ đến đỉnh nguồn $s$ trên $G_f$. Ngoài ra, ta định nghĩa tập đỉnh $\left\{u \mid u \in V, d_f(u) = k \right\}$ là tầng thứ $k$ ký hiệu là $D_k$, và đặt $S_k = \cup_{i \leq k} D_i$.
    
    Giả sử ta đã thực hiện $|E|^{\frac{1}{2}}$ vòng tăng luồng. Theo nguyên lý Dirichlet (nguyên lý chuồng bồ câu), tồn tại ít nhất một $k$ thỏa mãn kích thước của tập cạnh $\left\{ (u, v) \mid u \in D_k, v \in D_{k+1}, (u, v) \in E_f \right\}$ không vượt quá $\frac {|E|} {|E|^{\frac{1}{2}}} \approx |E|^{\frac{1}{2}}$. Hiển nhiên, $\{S_k, V - S_k\}$ là một lát cắt $s$-$t$ trên $G_f$, và dung lượng lát cắt của nó không vượt quá $|E|^{\frac{1}{2}}$. Theo định lý Luồng cực đại - Lát cắt cực tiểu, luồng cực đại trên $G_f$ không vượt quá $|E|^{\frac{1}{2}}$, tức là trên $G_f$ chỉ có thể thực hiện thêm tối đa $|E|^{\frac{1}{2}}$ vòng tăng luồng nữa. Do đó, tổng số vòng tăng luồng là $O(|E|^{\frac{1}{2}})$.

Trong mạng có dung lượng đơn vị, số vòng tăng luồng của thuật toán Dinic là $O(|V|^{\frac{2}{3}})$.

???+ note "Chứng minh"
    Giả sử ta đã thực hiện $2 |V|^{\frac{2}{3}}$ vòng tăng luồng. Do có tối đa một nửa số tầng ($|V|^{\frac{2}{3}}$ tầng) chứa nhiều hơn $|V|^{\frac{1}{3}}$ đỉnh, nên dù ta phân bố kích thước của tất cả các tầng như thế nào, tồn tại ít nhất một $k$ thỏa mãn hai tầng kề nhau đồng thời chứa không quá $|V|^{\frac{1}{3}}$ đỉnh, tức $|D_k| \leq |V|^{\frac{1}{3}}$ và $|D_{k+1}| \leq |V|^{\frac{1}{3}}$.
    
    Để cực đại hóa số cạnh giữa $D_k$ và $D_{k+1}$, ta giả định đây là một đồ thị hai phía đầy đủ, lúc này kích thước của tập cạnh $\left\{ (u, v) \mid u \in D_k, v \in D_{k+1}, (u, v) \in E_f \right\}$ không vượt quá $|V|^{\frac{2}{3}}$. Hiển nhiên, $\{S_k, V - S_k\}$ là một lát cắt $s$-$t$ trên $G_f$, và dung lượng lát cắt của nó không vượt quá $|V|^{\frac{2}{3}}$. Theo định lý Luồng cực đại - Lát cắt cực tiểu, luồng cực đại trên $G_f$ không vượt quá $|V|^{\frac{2}{3}}$, tức là trên $G_f$ chỉ có thể thực hiện thêm tối đa $|V|^{\frac{2}{3}}$ vòng tăng luồng nữa. Do đó, tổng số vòng tăng luồng là $O(|V|^{\frac{2}{3}})$.

Trong mạng có dung lượng đơn vị, nếu ngoại trừ đỉnh nguồn và đỉnh thu, mọi đỉnh $u$ đều thỏa mãn $\mathit{deg}_{\mathit{in}}(u) = 1$ hoặc $\mathit{deg}_{\mathit{out}}(u) = 1$, thì số vòng tăng luồng của thuật toán Dinic là $O(|V|^{\frac{1}{2}})$. Trong đó, $\mathit{deg}_{\mathit{in}}(u)$ và $\mathit{deg}_{\mathit{out}}(u)$ lần lượt đại diện cho bậc vào và bậc ra của đỉnh $u$.

???+ note "Chứng minh"
    Ta đưa vào bổ đề sau — đối với mạng có dạng này, một luồng bất kỳ trên nó luôn có thể phân rã thành một số đường tăng luồng có lưu lượng đơn vị và **rời nhau theo đỉnh**.
    
    Giả sử ta đã thực hiện $|V|^{\frac{1}{2}}$ vòng tăng luồng. Theo định nghĩa đồ thị phân tầng, lúc này độ dài của bất kỳ đường tăng luồng mới nào ít nhất là $|V|^{\frac{1}{2}}$.
    
    Xét phép phân rã đường tăng luồng của luồng cực đại trên $G_f$, số lượng đường tăng luồng ta thu được không thể nhiều hơn $\frac {|V|} {|V|^{\frac{1}{2}}} \approx |V|^{\frac{1}{2}}$, điều này có nghĩa là trên $G_f$ chỉ có thể thực hiện thêm tối đa $|V|^{\frac{1}{2}}$ vòng tăng luồng nữa. Do đó, tổng số vòng tăng luồng là $O(|V|^{\frac{1}{2}})$.

Tổng hợp lại, ta rút ra một số hệ quả.

-   Trên mạng có dung lượng đơn vị, tổng độ phức tạp thời gian của thuật toán Dinic là $O(|E| \min(|E|^\frac{1}{2}, |V|^{\frac{2}{3}}))$.
-   Trên mạng có dung lượng đơn vị, nếu ngoại trừ đỉnh nguồn và đỉnh thu, mọi đỉnh $u$ đều thỏa mãn $\mathit{deg}_{\mathit{in}}(u) = 1$ hoặc $\mathit{deg}_{\mathit{out}}(u) = 1$, thì tổng độ phức tạp thời gian của thuật toán Dinic là $O(|E||V|^{\frac{1}{2}})$. Đối với bài toán cặp ghép cực đại trên đồ thị hai phía, ta thường dùng thuật toán Hopcroft–Karp để giải, và thuật toán này thực chất là trường hợp đặc biệt của thuật toán Dinic trên mạng dung lượng đơn vị thỏa mãn giới hạn bậc nói trên.

#### Cài đặt code

??? note "Mã tham khảo"
    ```cpp
    struct MF {
      struct edge {
        int v, nxt, cap, flow;
      } e[N];
    
      int fir[N], cnt = 0;
    
      int n, S, T;
      ll maxflow = 0;
      int dep[N], cur[N];
    
      void init() {
        memset(fir, -1, sizeof fir);
        cnt = 0;
      }
    
      void addedge(int u, int v, int w) {
        e[cnt] = {v, fir[u], w, 0};
        fir[u] = cnt++;
        e[cnt] = {u, fir[v], 0, 0};
        fir[v] = cnt++;
      }
    
      bool bfs() {
        queue<int> q;
        memset(dep, 0, sizeof(int) * (n + 1));
    
        dep[S] = 1;
        q.push(S);
        while (q.size()) {
          int u = q.front();
          q.pop();
          for (int i = fir[u]; ~i; i = e[i].nxt) {
            int v = e[i].v;
            if ((!dep[v]) && (e[i].cap > e[i].flow)) {
              dep[v] = dep[u] + 1;
              q.push(v);
            }
          }
        }
        return dep[T];
      }
    
      int dfs(int u, int flow) {
        if ((u == T) || (!flow)) return flow;
    
        int ret = 0;
        for (int& i = cur[u]; ~i; i = e[i].nxt) {
          int v = e[i].v, d;
          if ((dep[v] == dep[u] + 1) &&
              (d = dfs(v, min(flow - ret, e[i].cap - e[i].flow)))) {
            ret += d;
            e[i].flow += d;
            e[i ^ 1].flow -= d;
            if (ret == flow) return ret;
          }
        }
        return ret;
      }
    
      void dinic() {
        while (bfs()) {
          memcpy(cur, fir, sizeof(int) * (n + 1));
          maxflow += dfs(S, INF);
        }
      }
    } mf;
    ```

### Thuật toán MPM

Thuật toán **MPM** (Malhotra, Pramodh-Kumar và Maheshwari) có hai cách để tìm luồng cực đại: sử dụng hàng đợi ưu tiên dựa trên heap với độ phức tạp thời gian $O(n^3\log n)$; và cách giải thông dụng bằng BFS với độ phức tạp thời gian $O(n^3)$. Lưu ý rằng chương này chỉ tập trung phân tích thuật toán $O(n^3)$ tốt hơn và gọn gàng hơn.

Cấu trúc tổng thể của thuật toán MPM tương tự thuật toán Dinic, cũng chạy theo từng pha (phase). Trong mỗi pha, nó tìm đường tăng luồng trong mạng phân tầng của mạng thặng dư của $G$. Điểm khác biệt chính giữa nó và thuật toán Dinic nằm ở cách tìm đường tăng luồng: thuật toán MPM chỉ mất $O(n^2)$ để tìm đường tăng luồng, độ phức tạp thời gian tốt hơn thuật toán Dinic.

Thuật toán MPM cần xét dung lượng của đỉnh thay vì cạnh. Trong mạng phân tầng $L$, nếu định nghĩa dung lượng $p(v)$ của đỉnh $v$ là giá trị nhỏ nhất giữa lượng thặng dư đi vào và lượng thặng dư đi ra của nó, thì ta có:

$$
\begin{aligned}
p_{in}(v) &= \sum\limits_{(u,v) \in L} (c(u, v) - f(u, v)) \\
p_{out}(v) &= \sum\limits_{(v,u) \in L} (c(v, u) - f(v, u)) \\
p(v) &= \min (p_{in}(v), p_{out}(v))
\end{aligned}
$$

Ta gọi đỉnh $r$ là đỉnh tham chiếu (reference node) khi và chỉ khi $p(r) = \min {p(v)}$. Đối với một đỉnh tham chiếu $r$, ta chắc chắn có thể làm cho lưu lượng đi qua $r$ tăng thêm $p(r)$ để dung lượng của nó trở thành $0$. Đó là vì $L$ là đồ thị có hướng không chu trình (DAG) và dung lượng các đỉnh trong $L$ ít nhất là $p(r)$, nên ta chắc chắn tìm được một đường đi có hướng từ $s$ qua $r$ đến $t$. Khi đó ta chỉ cần cho lưu lượng các cạnh trên đường đi này tăng thêm $p(r)$. Đường đi này chính là đường tăng luồng của pha này. Việc tìm đường tăng luồng có thể dùng BFS. Sau khi tăng luồng xong, mọi cạnh đầy luồng đều có thể xóa khỏi $L$, vì sau pha này sẽ không sử dụng chúng nữa. Tương tự, mọi đỉnh khác $s$ và $t$ mà không có cạnh ra hoặc cạnh vào đều có thể bị xóa.

#### Phân tích độ phức tạp thời gian

Mỗi pha của thuật toán MPM đều cần $O(V^2)$, vì có tối đa $V$ lần lặp (do ít nhất đỉnh tham chiếu được chọn bị xóa), và trong mỗi lần lặp, ta xóa tất cả các cạnh đi qua ngoại trừ tối đa $V$ cạnh. Lấy tổng lại, ta thu được $O(V^2+E)=O(V^2)$. Do tổng số pha nhỏ hơn $V$, nên tổng thời gian chạy của thuật toán MPM là $O(V^3)$.

???+ note "Chứng minh tổng số pha nhỏ hơn V"
    Thuật toán MPM kết thúc trong ít hơn $V$ pha. Để chứng minh điều này, trước tiên ta phải chứng minh hai bổ đề.
    
    **Bổ đề 1**: Sau mỗi lần lặp, khoảng cách từ $s$ đến mỗi đỉnh không giảm, tức là $level_{i+1}[v] \ge level_{i}[v]$.
    
    **Chứng minh**: Cố định một pha $i$ và đỉnh $v$. Xét một đường đi ngắn nhất bất kỳ $P$ từ $s$ đến $v$ trong $G_{i+1}^R$. Độ dài của $P$ bằng $level_{i+1}[v]$. Chú ý rằng $G_{i+1}^R$ chỉ có thể chứa các cạnh ngược và cạnh xuôi của $G_{i}^R$. Nếu $P$ không có cạnh ngược của $G_{i}^R$, thì $level_{i+1}[v] \ge level_{i}[v]$, vì $P$ cũng là một đường đi trong $G_{i}^R$. Bây giờ, giả sử $P$ có ít nhất một cạnh ngược và cạnh đầu tiên như vậy là $(u,w)$, khi đó $level_{i+1}[u] \ge level_{i}[u]$ (theo trường hợp thứ nhất). Cạnh $(u,w)$ không thuộc $G_{i}^R$, do đó $(w,u)$ đã chịu tác động từ đường tăng luồng của lần lặp trước. Điều này có nghĩa là $level_{i}[u] = level_{i}[w]+1$. Ngoài ra, $level_{i+1}[w] = level_{i+1}[u]+1$. Từ hai phương trình này và $level_{i+1}[u] \ge level_{i}[u]$ ta thu được $level_{i+1}[w] \ge level_{i}[w]+2$. Phần còn lại của đường đi cũng có thể áp dụng tư tưởng tương tự.
    
    **Bổ đề 2**: $level_{i+1}[t] > level_{i}[t]$.
    
    **Chứng minh**: Từ Bổ đề 1 ta rút ra $level_{i+1}[t] \ge level_{i}[t]$. Giả sử $level_{i+1}[t] = level_{i}[t]$, chú ý rằng $G_{i+1}^R$ chỉ có thể chứa các cạnh ngược và cạnh xuôi của $G_{i}^R$. Điều này có nghĩa là trong $G_{i}^R$ có một đường đi ngắn nhất chưa bị chặn bởi đường tăng luồng. Điều này tạo thành mâu thuẫn.

#### Cài đặt

??? note "Mã tham khảo"
    ```cpp
    struct MPM {
      struct FlowEdge {
        int v, u;
        long long cap, flow;
    
        FlowEdge() {}
    
        FlowEdge(int _v, int _u, long long _cap, long long _flow)
            : v(_v), u(_u), cap(_cap), flow(_flow) {}
    
        FlowEdge(int _v, int _u, long long _cap)
            : v(_v), u(_u), cap(_cap), flow(0ll) {}
      };
    
      constexpr static long long flow_inf = 1e18;
      vector<FlowEdge> edges;
      vector<char> alive;
      vector<long long> pin, pout;
      vector<list<int>> in, out;
      vector<vector<int>> adj;
      vector<long long> ex;
      int n, m = 0;
      int s, t;
      vector<int> level;
      vector<int> q;
      int qh, qt;
    
      void resize(int _n) {
        n = _n;
        ex.resize(n);
        q.resize(n);
        pin.resize(n);
        pout.resize(n);
        adj.resize(n);
        level.resize(n);
        in.resize(n);
        out.resize(n);
      }
    
      MPM() {}
    
      MPM(int _n, int _s, int _t) {
        resize(_n);
        s = _s;
        t = _t;
      }
    
      void add_edge(int v, int u, long long cap) {
        edges.push_back(FlowEdge(v, u, cap));
        edges.push_back(FlowEdge(u, v, 0));
        adj[v].push_back(m);
        adj[u].push_back(m + 1);
        m += 2;
      }
    
      bool bfs() {
        while (qh < qt) {
          int v = q[qh++];
          for (int id : adj[v]) {
            if (edges[id].cap - edges[id].flow < 1) continue;
            if (level[edges[id].u] != -1) continue;
            level[edges[id].u] = level[v] + 1;
            q[qt++] = edges[id].u;
          }
        }
        return level[t] != -1;
      }
    
      long long pot(int v) { return min(pin[v], pout[v]); }
    
      void remove_node(int v) {
        for (int i : in[v]) {
          int u = edges[i].v;
          auto it = find(out[u].begin(), out[u].end(), i);
          out[u].erase(it);
          pout[u] -= edges[i].cap - edges[i].flow;
        }
        for (int i : out[v]) {
          int u = edges[i].u;
          auto it = find(in[u].begin(), in[u].end(), i);
          in[u].erase(it);
          pin[u] -= edges[i].cap - edges[i].flow;
        }
      }
    
      void push(int from, int to, long long f, bool forw) {
        qh = qt = 0;
        ex.assign(n, 0);
        ex[from] = f;
        q[qt++] = from;
        while (qh < qt) {
          int v = q[qh++];
          if (v == to) break;
          long long must = ex[v];
          auto it = forw ? out[v].begin() : in[v].begin();
          while (true) {
            int u = forw ? edges[*it].u : edges[*it].v;
            long long pushed = min(must, edges[*it].cap - edges[*it].flow);
            if (pushed == 0) break;
            if (forw) {
              pout[v] -= pushed;
              pin[u] -= pushed;
            } else {
              pin[v] -= pushed;
              pout[u] -= pushed;
            }
            if (ex[u] == 0) q[qt++] = u;
            ex[u] += pushed;
            edges[*it].flow += pushed;
            edges[(*it) ^ 1].flow -= pushed;
            must -= pushed;
            if (edges[*it].cap - edges[*it].flow == 0) {
              auto jt = it;
              ++jt;
              if (forw) {
                in[u].erase(find(in[u].begin(), in[u].end(), *it));
                out[v].erase(it);
              } else {
                out[u].erase(find(out[u].begin(), out[u].end(), *it));
                in[v].erase(it);
              }
              it = jt;
            } else
              break;
            if (!must) break;
          }
        }
      }
    
      long long flow() {
        long long ans = 0;
        while (true) {
          pin.assign(n, 0);
          pout.assign(n, 0);
          level.assign(n, -1);
          alive.assign(n, true);
          level[s] = 0;
          qh = 0;
          qt = 1;
          q[0] = s;
          if (!bfs()) break;
          for (int i = 0; i < n; i++) {
            out[i].clear();
            in[i].clear();
          }
          for (int i = 0; i < m; i++) {
            if (edges[i].cap - edges[i].flow == 0) continue;
            int v = edges[i].v, u = edges[i].u;
            if (level[v] + 1 == level[u] && (level[u] < level[t] || u == t)) {
              in[u].push_back(i);
              out[v].push_back(i);
              pin[u] += edges[i].cap - edges[i].flow;
              pout[v] += edges[i].cap - edges[i].flow;
            }
          }
          pin[s] = pout[t] = flow_inf;
          while (true) {
            int v = -1;
            for (int i = 0; i < n; i++) {
              if (!alive[i]) continue;
              if (v == -1 || pot(i) < pot(v)) v = i;
            }
            if (v == -1) break;
            if (pot(v) == 0) {
              alive[v] = false;
              remove_node(v);
              continue;
            }
            long long f = pot(v);
            ans += f;
            push(v, s, f, false);
            push(v, t, f, true);
            alive[v] = false;
            remove_node(v);
          }
        }
        return ans;
      }
    };
    ```

### ISAP

Trong thuật toán Dinic, mỗi lần tìm xong đường tăng luồng ta đều phải chạy BFS để phân tầng lại, liệu có phương pháp nào hiệu quả hơn không?

Câu trả lời chính là thuật toán ISAP được giới thiệu dưới đây.

#### Quy trình

Giống như thuật toán Dinic, trước tiên dùng BFS để phân tầng các đỉnh trên đồ thị, nhưng ở đây ta chọn chạy BFS trên đồ thị ngược từ đỉnh $t$ về đỉnh $s$.

Sau khi thực hiện xong quá trình phân tầng, ta dùng DFS để tìm đường tăng luồng.

Quá trình tăng luồng tương tự Dinic, ta chỉ chọn các đỉnh có số tầng nhỏ hơn tầng hiện tại $1$ đơn vị để tăng luồng.

Khác với Dinic, ta không chạy lại BFS để phân tầng lại các đỉnh trên đồ thị, mà hoàn thành quá trình phân tầng lại ngay trong khi tăng luồng.

Cụ thể, đặt tầng của đỉnh số $i$ là $d_i$; khi ta kết thúc quá trình tăng luồng tại đỉnh số $i$, ta duyệt tất cả các cạnh ra của $i$ trên mạng thặng dư, tìm đỉnh ra $j$ có tầng nhỏ nhất, sau đó gán $d_i \gets d_j+1$. Đặc biệt, nếu $i$ không có cạnh ra trên mạng thặng dư, thì $d_i \gets n$.

Dễ thấy, khi $d_s \geq n$, trên đồ thị không còn đường tăng luồng, lúc này có thể kết thúc thuật toán.

Tương tự Dinic, trong ISAP cũng có **tối ưu hóa cung hiện tại**.

Và ISAP còn có thêm một tối ưu khác: ta ghi nhận số lượng đỉnh có tầng bằng $i$ là $num_i$; mỗi khi cập nhật số tầng của một đỉnh từ $x$ sang $y$, đồng thời cập nhật giá trị mảng $num$; nếu sau khi cập nhật mà $num_x=0$, thì nghĩa là trên đồ thị đã xuất hiện khoảng trống (đứt tầng), không thể tìm thấy đường tăng luồng nữa, lúc này có thể kết thúc trực tiếp thuật toán (khi cài đặt có thể gán thẳng $d_s$ thành $n$). Tối ưu này gọi là **tối ưu hóa GAP**.

#### Cài đặt

??? note "Mã tham khảo"
    ```cpp
    struct Edge {
      int from, to, cap, flow;
    
      Edge(int u, int v, int c, int f) : from(u), to(v), cap(c), flow(f) {}
    };
    
    bool operator<(const Edge& a, const Edge& b) {
      return a.from < b.from || (a.from == b.from && a.to < b.to);
    }
    
    struct ISAP {
      int n, m, s, t;
      vector<Edge> edges;
      vector<int> G[MAXN];
      bool vis[MAXN];
      int d[MAXN];
      int cur[MAXN];
      int p[MAXN];
      int num[MAXN];
    
      void AddEdge(int from, int to, int cap) {
        edges.push_back(Edge(from, to, cap, 0));
        edges.push_back(Edge(to, from, 0, 0));
        m = edges.size();
        G[from].push_back(m - 2);
        G[to].push_back(m - 1);
      }
    
      bool BFS() {
        memset(vis, 0, sizeof(vis));
        queue<int> Q;
        Q.push(t);
        vis[t] = true;
        d[t] = 0;
        while (!Q.empty()) {
          int x = Q.front();
          Q.pop();
          for (int i = 0; i < G[x].size(); i++) {
            Edge& e = edges[G[x][i] ^ 1];
            if (!vis[e.from] && e.cap > e.flow) {
              vis[e.from] = true;
              d[e.from] = d[x] + 1;
              Q.push(e.from);
            }
          }
        }
        return vis[s];
      }
    
      void init(int n) {
        this->n = n;
        for (int i = 0; i < n; i++) G[i].clear();
        edges.clear();
      }
    
      int Augment() {
        int x = t, a = INF;
        while (x != s) {
          Edge& e = edges[p[x]];
          a = min(a, e.cap - e.flow);
          x = edges[p[x]].from;
        }
        x = t;
        while (x != s) {
          edges[p[x]].flow += a;
          edges[p[x] ^ 1].flow -= a;
          x = edges[p[x]].from;
        }
        return a;
      }
    
      int Maxflow(int s, int t) {
        this->s = s;
        this->t = t;
        int flow = 0;
        BFS();
        memset(num, 0, sizeof(num));
        for (int i = 0; i < n; i++) num[d[i]]++;
        int x = s;
        memset(cur, 0, sizeof(cur));
        while (d[s] < n) {
          if (x == t) {
            flow += Augment();
            x = s;
          }
          int ok = 0;
          for (int i = cur[x]; i < G[x].size(); i++) {
            Edge& e = edges[G[x][i]];
            if (e.cap > e.flow && d[x] == d[e.to] + 1) {
              ok = 1;
              p[e.to] = G[x][i];
              cur[x] = i;
              x = e.to;
              break;
            }
          }
          if (!ok) {
            int m = n - 1;
            for (int i = 0; i < G[x].size(); i++) {
              Edge& e = edges[G[x][i]];
              if (e.cap > e.flow) m = min(m, d[e.to]);
            }
            if (--num[d[x]] == 0) break;
            num[d[x] = m + 1]++;
            cur[x] = 0;
            if (x != s) x = edges[p[x]].from;
          }
        }
        return flow;
      }
    };
    ```

## Thuật toán Đẩy tiền luồng Push-Relabel

Phương pháp này bỏ qua tính bảo toàn luồng trong quá trình giải, và mỗi lần cập nhật thông tin cho một đỉnh, nhằm tìm luồng cực đại.

### Thuật toán Đẩy tiền luồng tổng quát

Trước tiên ta giới thiệu tư tưởng chính của thuật toán Đẩy tiền luồng, cùng với một thuật toán cài đặt vét cạn khả thi.

Thuật toán Đẩy tiền luồng cập nhật từng đỉnh một cho đến khi không còn đỉnh nào cần cập nhật, từ đó tìm được luồng cực đại.

Hàm luồng được duy trì trong quá trình thuật toán không nhất thiết phải giữ tính bảo toàn luồng; đối với một đỉnh, ta cho phép luồng đi vào đỉnh vượt quá luồng đi ra khỏi đỉnh, phần vượt quá được gọi là **luồng dư** $e(u)$ của đỉnh $u(u\in V-\{s,t\})$:

$$
e(u)=\sum_{(x,u)\in E}f(x,u)-\sum_{(u,y)\in E}f(u,y)
$$

Nếu $e(u)>0$, ta gọi đỉnh $u$ bị **tràn**[^note1]; lưu ý rằng khi ta nhắc đến đỉnh tràn, không bao gồm $s$ và $t$.

Thuật toán Đẩy tiền luồng duy trì độ cao $h(u)$ của mỗi đỉnh, và quy định nếu đỉnh tràn $u$ muốn đẩy luồng dư đi, thì chỉ có thể đẩy tới các đỉnh có độ cao nhỏ hơn $u$; nếu $u$ không có đỉnh kề nào có độ cao nhỏ hơn $u$, thì sửa lại độ cao của $u$ (gán lại nhãn).

#### Hàm độ cao[^note2]

Chính xác mà nói, thuật toán Đẩy tiền luồng duy trì một ánh xạ $h:V\to \mathbf{N}$ như sau:

-   $h(s)=|V|,h(t)=0$
-   $\forall (u,v)\in E_f,h(u)\leq h(v)+1$

Gọi $h$ là hàm độ cao của mạng thặng dư $G_f=(V_f,E_f)$.

Bổ đề 1: Cho hàm độ cao trên $G_f$ là $h$, với hai đỉnh bất kỳ $u,v\in V$, nếu $h(u)>h(v)+1$, thì $(u,v)$ không phải là cạnh trong $G_f$.

Thuật toán chỉ thực hiện đẩy luồng trên các cạnh có $h(u)=h(v)+1$.

#### Đẩy luồng (Push)

Điều kiện áp dụng: Đỉnh $u$ bị tràn, và tồn tại đỉnh $v((u,v)\in E_f,c(u,v)-f(u,v)>0,h(u)=h(v)+1)$, khi đó thao tác push áp dụng được cho $(u,v)$.

Khi đó, ta đẩy tối đa lượng luồng dư từ $u$ sang $v$, trong quá trình đẩy ta chỉ quan tâm đến giá trị nhỏ nhất giữa luồng dư và $c(u,v)-f(u,v)$, không quan tâm $v$ có bị tràn hay không.

Nếu $(u,v)$ đầy luồng sau khi đẩy, ta xóa nó khỏi mạng thặng dư.

#### Gán lại nhãn (Relabel)

Điều kiện áp dụng: Nếu đỉnh $u$ bị tràn, và $\forall (u,v)\in E_f,h(u)\leq h(v)$, khi đó thao tác relabel áp dụng được cho $u$.

Khi đó chỉ cần cập nhật $h(u)$ thành $\min_{(u,v)\in E_f}h(v)+1$.

#### Khởi tạo

$$
\forall (u,v)\in E,~~f(u,v)=\begin{cases}
c(u,v),&u=s\\
0,&u\neq s
\end{cases}
$$

$$
\forall u\in V,~~h(u)=\begin{cases}
|V|,&u=s\\
0,&u\neq s
\end{cases}
$$

$$
e(u)=\sum_{(x,u)\in E}f(x,u)-\sum_{(u,y)\in E}f(u,y)
$$

Cách trên làm đầy luồng các cạnh $(s,v)\in E$ và nâng cao $h(s)$, khiến $(s,v)\notin E_f$, bởi vì $h(s)>h(v)$, hơn nữa $(s,v)$ dù sao cũng đã đầy luồng nên không cần giữ lại trong mạng thặng dư; cách trên cũng khởi tạo $e(s)$ bằng số đối của $\sum_{(s,v)\in E}f(s,v)$.

#### Quy trình

Mỗi lần ta quét toàn bộ đồ thị, hễ tồn tại đỉnh $u$ thỏa mãn điều kiện của thao tác push hoặc relabel thì thực hiện thao tác tương ứng.

Như hình dưới, đỉnh nguồn là $0$, đỉnh thu là $6$, có tổng cộng $7$ đỉnh. Chính giữa mỗi đỉnh ghi chỉ số đỉnh, góc dưới trái ghi giá trị độ cao $h(u)$, góc dưới phải ghi luồng dư $e(u)$, độ đậm nhạt màu của đỉnh cũng biểu thị độ cao của đỉnh; trọng số cạnh biểu thị dung lượng còn lại $c_f(u,v)$, trong hình chỉ vẽ các cạnh có dung lượng còn lại dương, trong đó các cạnh màu xanh lá thỏa mãn điều kiện độ cao khi đẩy luồng $h(u)=h(v)+1$:

![](./images/push-relabel-initial.svg)

Ta xem qua sơ lược quá trình của toàn bộ thuật toán; ở đây tác giả sử dụng một thuật toán vét cạn, tức quét vét cạn xem có đỉnh nào bị tràn không, có thì cập nhật

![](./images/push-relabel.svg)

Kết quả cuối cùng

![](./images/push-relabel-final.svg)

Có thể thấy, luồng dư cuối cùng một phần quay trở về $s$, và ngoài đỉnh nguồn và đỉnh thu, các đỉnh khác đều không còn tràn; hàm luồng $f$ lúc này thỏa mãn tính bảo toàn luồng, là luồng cực đại, với lưu lượng chính là $e(t)$.

Nhưng thực tế bài báo[^ref1] chỉ ra rằng chỉ xử lý các đỉnh tràn có độ cao nhỏ hơn $n$ cũng có thể thu được giá trị luồng cực đại chính xác, tuy nhiên làm như vậy thì khi thuật toán kết thúc tiền luồng vẫn chưa thỏa mãn tính chất hàm luồng, không thể biết lưu lượng thực sự trên mỗi cạnh.

#### Cài đặt

???+ note "Code cốt lõi"
    ```cpp
    constexpr int N = 1e4 + 4, M = 1e5 + 5, INF = 0x3f3f3f3f;
    int n, m, s, t, maxflow, tot;
    int ht[N], ex[N];
    
    void init() {  // Khởi tạo
      for (int i = h[s]; i; i = e[i].nex) {
        const int &v = e[i].t;
        ex[v] = e[i].v, ex[s] -= ex[v], e[i ^ 1].v = e[i].v, e[i].v = 0;
      }
      ht[s] = n;
    }
    
    bool push(int ed) {
      const int &u = e[ed ^ 1].t, &v = e[ed].t;
      int flow = min(ex[u], e[ed].v);
      ex[u] -= flow, ex[v] += flow, e[ed].v -= flow, e[ed ^ 1].v += flow;
      return ex[u];  // Nếu u vẫn tràn, trả về 1
    }
    
    void relabel(int u) {
      ht[u] = INF;
      for (int i = h[u]; i; i = e[i].nex)
        if (e[i].v) ht[u] = min(ht[u], ht[e[i].t]);
      ++ht[u];
    }
    ```

### Thuật toán HLPP

Thuật toán Đẩy tiền luồng nhãn cao nhất (Highest Label Preflow Push) trong thuật toán đẩy tiền luồng tổng quát nói trên, ở mỗi lần chọn đỉnh, đều ưu tiên chọn đỉnh tràn có độ cao lớn nhất; độ phức tạp thuật toán của nó là $O(n^2\sqrt m)$.

#### Quy trình

Cụ thể, quy trình thuật toán HLPP như sau:

1.  Khởi tạo (dựa trên thuật toán Đẩy tiền luồng);
2.  Chọn đỉnh $u$ có độ cao lớn nhất trong số các đỉnh bị tràn, và đẩy luồng trên tất cả các cạnh có thể đẩy được của nó;
3.  Nếu $u$ vẫn bị tràn, gán lại nhãn cho nó, quay lại bước 2;
4.  Nếu không còn đỉnh bị tràn, thuật toán kết thúc.

Một bài báo kiểm thử hiệu năng thực tế của các thuật toán luồng cực đại[^ref2] chỉ ra rằng, thực chất các thuật toán dựa trên tiền luồng tốn khá nhiều thời gian vào bước gán lại nhãn. Dưới đây giới thiệu hai tối ưu hóa từ bài báo[^ref3] có thể giảm đáng kể số lần gán lại nhãn.

#### Tối ưu hóa BFS

Cận trên của HLPP là $O(n^2\sqrt m)$, nhưng khi sử dụng thường bị siết khá chặt; ta có thể tối ưu việc khởi tạo độ cao. Cụ thể, ta khởi tạo $h(u)$ bằng khoảng cách ngắn nhất từ $u$ đến $t$; đặc biệt, $h(s)=n$.

Trong khi chạy BFS ta tiện thể kiểm tra tính liên thông của đồ thị, loại trừ trường hợp vô nghiệm.

#### Tối ưu hóa GAP

Điều kiện đẩy luồng của HLPP là $h(u)=h(v)+1$, mà nếu tại một thời điểm nào đó của thuật toán, tồn tại một giá trị $k$ sao cho số lượng đỉnh có $h(u)=k$ bằng $0$, thì đối với các đỉnh có $h(u)>k$ sẽ vĩnh viễn không thể đẩy luồng dư tới $t$, do đó chỉ có thể đẩy trả về $s$; vậy lúc này ta trực tiếp cho độ cao của chúng thành ít nhất $n+1$ để đẩy nhanh về $s$, giảm các thao tác gán lại nhãn.

Cài đặt dưới đây áp dụng phương pháp cài đặt trong bài báo[^ref2], sử dụng $N*2-1$ thùng `B`, trong đó `B[i]` ghi nhận tất cả các đỉnh tràn hiện có độ cao bằng $i$. Đã thêm hai tối ưu hóa đề cập ở trên, và chỉ xử lý các đỉnh tràn có độ cao nhỏ hơn $n$.

Đáng chú ý là thùng được sử dụng trong bài báo[^ref2] là ngăn xếp dựa trên danh sách liên kết, còn container mặc định của `stack` trong STL là `deque`. Qua kiểm thử đơn giản thấy rằng `vector`, `deque`, `list` có sự khác biệt hiệu năng không đáng kể trong bài toán này.

#### Cài đặt

??? note "LuoguP4722【Mẫu】Luồng cực đại bản tăng cường / Đẩy tiền luồng"
    ```cpp
    #include <cstdio>
    #include <cstring>
    #include <queue>
    #include <stack>
    using namespace std;
    constexpr int N = 1200, M = 120000, INF = 0x3f3f3f3f;
    int n, m, s, t;
    
    struct qxx {
      int nex, t;
      long long v;
    };
    
    qxx e[M * 2 + 1];
    int h[N + 1], cnt = 1;
    
    void add_path(int f, int t, long long v) {
      e[++cnt] = qxx{h[f], t, v}, h[f] = cnt;
    }
    
    void add_flow(int f, int t, long long v) {
      add_path(f, t, v);
      add_path(t, f, 0);
    }
    
    int ht[N + 1];        // Độ cao;
    long long ex[N + 1];  // Luồng dư;
    int gap[N];  // Tối ưu gap. gap[i] là số lượng đỉnh có độ cao bằng i
    stack<int> B[N];  // Thùng B[i] ghi nhận tất cả các v có ht[v]==i
    int level = 0;    // Độ cao lớn nhất của các đỉnh tràn
    
    int push(int u) {  // Đẩy tối đa luồng dư qua các cạnh có thể đẩy được
      bool init = u == s;  // Có đang ở bước khởi tạo hay không
      for (int i = h[u]; i; i = e[i].nex) {
        const int &v = e[i].t;
        const long long &w = e[i].v;
        // Khi khởi tạo không xét chênh lệch độ cao bằng 1
        if (!w || (init == false && ht[u] != ht[v] + 1) || ht[v] == INF) continue;
        long long k = init ? w : min(w, ex[u]);
        // Lấy giá trị nhỏ nhất giữa dung lượng còn lại và luồng dư, khi khởi tạo có
        // thể làm lượng dư của nguồn âm.
        if (v != s && v != t && !ex[v]) B[ht[v]].push(v), level = max(level, ht[v]);
        ex[u] -= k, ex[v] += k, e[i].v -= k, e[i ^ 1].v += k;  // push
        if (!ex[u]) return 0;  // Nếu đã đẩy hết thì trả về
      }
      return 1;
    }
    
    void relabel(int u) {  // Gán lại nhãn (độ cao)
      ht[u] = INF;
      for (int i = h[u]; i; i = e[i].nex)
        if (e[i].v) ht[u] = min(ht[u], ht[e[i].t]);
      if (++ht[u] < n) {  // Chỉ xử lý các đỉnh có độ cao nhỏ hơn n
        B[ht[u]].push(u);
        level = max(level, ht[u]);
        ++gap[ht[u]];  // Độ cao mới, cập nhật gap
      }
    }
    
    bool bfs_init() {
      memset(ht, 0x3f, sizeof(ht));
      queue<int> q;
      q.push(t), ht[t] = 0;
      while (q.size()) {  // BFS ngược, gặp đỉnh chưa thăm thì đẩy vào hàng đợi
        int u = q.front();
        q.pop();
        for (int i = h[u]; i; i = e[i].nex) {
          const int &v = e[i].t;
          if (e[i ^ 1].v && ht[v] > ht[u] + 1) ht[v] = ht[u] + 1, q.push(v);
        }
      }
      return ht[s] != INF;  // Nếu đồ thị không liên thông, trả về 0
    }
    
    // Chọn một trong các đỉnh có độ cao lớn nhất hiện tại, nếu không còn đỉnh tràn
    // trả về 0
    int select() {
      while (level > -1 && B[level].size() == 0) level--;
      return level == -1 ? 0 : B[level].top();
    }
    
    long long hlpp() {            // Trả về luồng cực đại
      if (!bfs_init()) return 0;  // Đồ thị không liên thông
      memset(gap, 0, sizeof(gap));
      for (int i = 1; i <= n; i++)
        if (ht[i] != INF) gap[ht[i]]++;  // Khởi tạo gap
      ht[s] = n;
      push(s);  // Khởi tạo tiền luồng
      int u;
      while ((u = select())) {
        B[level].pop();
        if (push(u)) {  // Vẫn bị tràn
          if (!--gap[ht[u]])
            for (int i = 1; i <= n; i++)
              if (i != s && ht[i] > ht[u] && ht[i] < n + 1)
                ht[i] = n + 1;  // Các đỉnh được gán lại thành n+1 ở đây đều không
                                // phải đỉnh tràn
          relabel(u);
        }
      }
      return ex[t];
    }
    
    int main() {
      scanf("%d%d%d%d", &n, &m, &s, &t);
      for (int i = 1, u, v, w; i <= m; i++) {
        scanf("%d%d%d", &u, &v, &w);
        add_flow(u, v, w);
      }
      printf("%lld", hlpp());
      return 0;
    }
    ```

Cảm nhận quá trình chạy

![](./images/hlpp.svg)

Trong đó từ pic13 đến pic14 đã thực hiện Relabel(4), và áp dụng tối ưu hóa GAP.

## Chú thích

[^ref_ek]: <http://pisces.ck.tp.edu.tw/~peng/index.php?action=showfile&file=f6cdf7ef750d7dc79c7d599b942acbaaee86a2e3e>

[^ref_dinic]: <https://people.orie.cornell.edu/dpw/orie633/LectureNotes/lecture9.pdf>

[^ref1]: Cherkassky B V, Goldberg A V. On implementing push-relabel method for the maximum flow problem\[C]//International Conference on Integer Programming and Combinatorial Optimization. Springer, Berlin, Heidelberg, 1995: 157-171.

[^ref2]: Ahuja R K, Kodialam M, Mishra A K, et al. Computational investigations of maximum flow algorithms\[J]. European Journal of Operational Research, 1997, 97(3): 509-542.

[^ref3]: Derigs U, Meier W. Implementing Goldberg's max-flow-algorithm—A computational investigation\[J]. Zeitschrift für Operations Research, 1989, 33(6): 383-403.

[^note1]: Trong tài liệu tiếng Anh thường gọi là “active”.

[^note2]: Trong tài liệu tiếng Anh, độ cao của một đỉnh thường được gọi là “distance label”. Thuật ngữ “độ cao” được sử dụng ở đây bắt nguồn từ các chương liên quan trong cuốn Introduction to Algorithms (CLRS). Bạn có thể tìm thấy lý do làm vậy ở chú thích trang 432 trong bản dịch tiếng Trung của Nhà xuất bản Công nghiệp Cơ khí (bản gốc ấn bản lần thứ 3).
