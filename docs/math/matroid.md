## Giới thiệu

**Matroid** là một cấu trúc đại số trừu tượng do Hassler Whitney đề xuất vào năm 1935, nhằm thống nhất và tổng quát hóa các khái niệm về tính độc lập, chẳng hạn như tính độc lập tuyến tính trong đại số tuyến tính và tính không chứa chu trình trong lý thuyết đồ thị.

Matroid cung cấp một công cụ lý thuyết mạnh mẽ để giải quyết các bài toán tối ưu liên quan đến tính độc lập, được ứng dụng rộng rãi trong toán tổ hợp, lý thuyết đồ thị, thiết kế thuật toán và các lĩnh vực khác, đặc biệt đóng vai trò quan trọng trong việc cung cấp cơ sở lý thuyết toán học cho các phương pháp tối ưu như thuật toán tham lam.

## Định nghĩa

### Matroid

Một **Matroid** có thể được biểu diễn là $M = (E, \mathcal{I})$, trong đó:

-   $E$ là một tập hữu hạn, gọi là **Tập nền (Ground Set)**.
-   $\mathcal{I}$ là một họ các tập con của $E$, gọi là **Họ tập độc lập (Family of Independent Sets)**, các tập hợp trong đó gọi là **Tập độc lập (Independent Set)**. Họ này thỏa mãn ba tính chất sau:

    -   **Tính không rỗng**: Tập rỗng là độc lập, tức là $\emptyset \in \mathcal{I}$.

    -   **Tính di truyền**: Mọi tập con của một tập độc lập cũng là tập độc lập. Nếu $I \in \mathcal{I}$, thì với mọi $I' \subseteq I$, ta đều có $I' \in \mathcal{I}$.

    -   **Tính mở rộng**: Nếu $I, J \in \mathcal{I}$ và $|I| < |J|$, thì tồn tại $j \in J \setminus I$ sao cho $I \cup \{j\} \in \mathcal{I}$.

Nếu một cấu trúc có dạng $(E, \mathcal{I})$ thỏa mãn ba tính chất trên, thì nó được gọi là một matroid.

### Cơ sở

**Cơ sở (Basis)** là tập độc lập cực đại trong matroid, tức là tập độc lập không thể thêm phần tử nào nữa mà vẫn giữ nguyên tính độc lập. Tập hợp tất cả các cơ sở được gọi là **họ cơ sở**, ký hiệu là $\mathcal{B}$.

**Tính chất**:

1.  **Tính đồng lực lượng**: Mọi cơ sở đều có cùng kích thước, được gọi là **Hạng (Rank)** của matroid.

2.  **Tính mở rộng**: Mọi tập độc lập đều có thể được mở rộng thành một cơ sở bằng cách thêm các phần tử từ một cơ sở.

### Chu trình

**Chu trình (Circuit)** là tập phụ thuộc nhỏ nhất trong matroid, tức là mọi tập con thực sự của nó đều độc lập, nhưng bản thân nó không phải là tập độc lập; giữa hai chu trình bất kỳ không tồn tại quan hệ bao hàm.

### Hạng

**Hàm hạng (Rank Function)** $r: 2^E \rightarrow \mathbb{Z}_{\geq 0}$ ánh xạ các tập con của tập nền $E$ sang số nguyên không âm. Với mọi $S \subseteq E$, $r(S)$ được định nghĩa là kích thước của tập độc lập lớn nhất trong $S$, tức là

$$
r(S) = \max \{ |I| \mid I \subseteq S \wedge I \in \mathcal{I} \}.
$$

**Tính chất**:

1.  **Tính không âm**: Với mọi $S \subseteq E$, ta có $0 \leq r(S) \leq |S|$.

2.  **Tính đơn điệu**: Nếu $A \subseteq B \subseteq E$, thì $r(A) \leq r(B)$.

3.  **Tính dưới mô-đun**: Với mọi $A, B \subseteq E$, ta có $r(A \cup B) + r(A \cap B) \leq r(A) + r(B)$.

## Các ví dụ điển hình

### 1. Matroid đều (Uniform Matroid)

**Định nghĩa**: Cho tập nền $E$ và số nguyên không âm $k$, họ tập độc lập của matroid đều $U_{k,E}$ là tất cả các tập con có kích thước không vượt quá $k$, được biểu diễn là:

$$
\mathcal{I} = \{ I \subseteq E \mid |I| \leq k \}.
$$

-   **Cơ sở (Bases)**: Tất cả các tập con có kích thước bằng $k$.

-   **Chu trình (Circuits)**: Tất cả các tập con có kích thước bằng $k + 1$.

-   **Hạng (Rank)**: $r(E) = \min(k, |E|)$, tức là trong tập độc lập có thể có tối đa $k$ phần tử.

### 2. Matroid đồ thị (Graphical Matroid)

**Định nghĩa**: Cho một đồ thị vô hướng $G = (V, E)$, tập nền của matroid đồ thị $M(G)$ là tập cạnh $E$, họ tập độc lập của nó là tất cả các tập cạnh không chứa chu trình, tức là tất cả các rừng.

-   **Cơ sở**: Cây khung trong đồ thị (trong trường hợp đồ thị liên thông). Cây khung là tập độc lập cực đại, không thể thêm cạnh nào nữa mà không tạo thành chu trình.

-   **Chu trình**: Chu trình đơn trong đồ thị; bỏ đi bất kỳ cạnh nào trong chu trình thì phần còn lại đều là tập độc lập.

-   **Hạng**: $r(E) = |V| - c$, trong đó $c$ là số thành phần liên thông của đồ thị. Đối với một đồ thị vô hướng liên thông, hạng của nó bằng số đỉnh trừ một, tức là $|V| - 1$.

### 3. Matroid tuyến tính (Linear Matroid)

**Định nghĩa**: Matroid tuyến tính dựa trên không gian vector. Cho không gian vector $V$, tập nền $E$ là một tập hữu hạn các vector trong $V$, họ tập độc lập của nó là tất cả các tập con gồm các vector độc lập tuyến tính trong $E$.

-   **Cơ sở**: Tập hợp các vector độc lập tuyến tính cực đại, kích thước của nó bằng số chiều của không gian con sinh bởi $E$.

-   **Chu trình**: Tập hợp các vector phụ thuộc tuyến tính nhỏ nhất, mọi tập con thực sự của nó đều độc lập, còn bản thân nó thì phụ thuộc tuyến tính.

-   **Hạng**: Hạng của matroid tuyến tính là $r(E) = \dim(\operatorname{span}E)$, tức là số chiều của không gian con sinh bởi $E$. Kích thước của tập độc lập không thể vượt quá số chiều của không gian vector.

### 4. Matroid phân hoạch (Partition Matroid)

**Định nghĩa**: Chia tập nền $E$ thành các tập con rời nhau $E_1, E_2, \dots, E_m$, và gán cho mỗi tập con $E_i$ một số nguyên không âm $k_i$. Họ tập độc lập của matroid phân hoạch gồm các tập con thỏa mãn số phần tử được chọn ở mỗi phần không vượt quá $k_i$, được biểu diễn là:

$$
\mathcal{I} = \left\{ I \subseteq E \mid \forall i,\, |I \cap E_i|  \leq k_i \right\}.
$$

-   **Cơ sở**: Tập độc lập thỏa mãn $|I \cap E_i| = \min(k_i, |E_i|)$ là cơ sở của matroid phân hoạch. Mỗi cơ sở chọn đúng $\min(k_i, |E_i|)$ phần tử trong mỗi tập con.

-   **Chu trình**: Chu trình của matroid phân hoạch là tập phụ thuộc nhỏ nhất, tức là một tập con gồm $k_i+1$ phần tử nằm trong một tập $E_i$ nào đó.

-   **Hạng**: Hạng của matroid phân hoạch là $r(E) = \sum_{i=1}^m \min(k_i, |E_i|)$, tức là kích thước của tập độc lập lớn nhất bằng tổng số phần tử tối đa có thể chọn trong mỗi tập con.

### 5. Matroid tô màu (Colored Matroid)

**Định nghĩa**: Matroid tô màu là một dạng đặc biệt của matroid phân hoạch, trong đó mỗi phần tử được gán một màu. Cho tập nền $E$ và tập màu $C$, mỗi phần tử $e \in E$ đều liên kết với một màu $c \in C$. Tập độc lập của matroid tô màu không chỉ cần thỏa mãn điều kiện độc lập của matroid thông thường mà còn phải tuân thủ giới hạn quy định trên màu sắc, chẳng hạn như các phần tử cùng một màu chỉ được chọn tối đa một số lượng nhất định trong tập độc lập.

-   **Cơ sở**: Cơ sở của matroid tô màu là tập độc lập cực đại thỏa mãn cả giới hạn màu sắc và điều kiện độc lập.

-   **Chu trình**: Chu trình là tập phụ thuộc nhỏ nhất, bao gồm ít nhất một tập hợp phần tử vi phạm tính độc lập hoặc giới hạn màu sắc.

-   **Hạng**: Hạng của matroid tô màu là kích thước tập độc lập lớn nhất thỏa mãn điều kiện giới hạn màu sắc. Nó vừa phụ thuộc vào cấu trúc của matroid, vừa phụ thuộc vào quy định cụ thể của giới hạn màu sắc.

## Xây dựng và phép toán

### Đối ngẫu

Cho matroid $M = (E, \mathcal{I})$, **matroid đối ngẫu** $M^* = (E, \mathcal{I}^*)$ của nó được định nghĩa là:

$$
\mathcal{I}^* = \{ I^* \subseteq E \mid \exists B \in \mathcal{I}, |B| = r(E), B \subseteq E \setminus I^* \}.
$$

**Tính chất**:

-   **Cơ sở**: Cơ sở của matroid đối ngẫu $M^*$ là phần bù của cơ sở của $M$ trong tập nền $E$. Nói cách khác, nếu $B$ là cơ sở của $M$, thì $E \setminus B$ chính là cơ sở của $M^*$.

-   **Hàm hạng**: Hàm hạng của matroid đối ngẫu là $r^*(S) = |S| - r(E) + r(E \setminus S)$, trong đó $S$ là tập con của $E$. Điều này có nghĩa là hạng của matroid đối ngẫu có thể được tính thông qua kích thước tập nền, hạng của matroid ban đầu và hạng sau khi loại bỏ $S$ khỏi tập nền.

-   **Tính phản xạ**: Đối ngẫu của matroid đối ngẫu vẫn là matroid ban đầu, tức là $(M^*)^* = M$.

**Ví dụ**:

Đối với một đồ thị vô hướng $G = (V, E)$, đối ngẫu $M(G)^*$ của matroid đồ thị $M(G)$ là matroid được tạo thành từ các tập cắt của đồ thị. Cơ sở của matroid đồ thị $M(G)$ là các cây khung trong đồ thị, còn cơ sở của đối ngẫu $M(G)^*$ là phần bù của các cây khung này; chu trình của đối ngẫu $M(G)^*$ chính là tập cắt nhỏ nhất của đồ thị, tức là tập cạnh nhỏ nhất chia đồ thị thành hai phần không liên thông.

Ví dụ, xét một đồ thị tam giác đơn giản $G$, có tập cạnh là $E = \{e_1, e_2, e_3\}$. Cơ sở của matroid đồ thị $M(G)$ là tập gồm hai cạnh (như $\{e_1, e_2\}$), còn cơ sở của matroid đối ngẫu $M(G)^*$ là tập gồm một cạnh (như $\{e_3\}$), chu trình của $M(G)^*$ là tập gồm hai cạnh (tức tập cắt nhỏ nhất, như $\{e_2,e_3\}$), vì việc loại bỏ hai cạnh này sẽ chia đồ thị thành hai thành phần liên thông.

### Xóa và co

**Xóa (Deletion)**:

Với $A \subseteq E$, matroid $M$ sau khi xóa $A$ thu được matroid mới $M \setminus A$, họ tập độc lập $\mathcal{I}'$ của nó được định nghĩa là:

$$
\mathcal{I}' = \{ I \subseteq E \setminus A \mid I \in \mathcal{I} \}.
$$

Có thể thấy, phép xóa chính là loại bỏ một số phần tử khỏi matroid và giữ lại các tập độc lập tạo bởi các phần tử còn lại; nó giữ nguyên các tập độc lập ban đầu, chỉ loại bỏ các phần tử thuộc $A$.

**Co (Contraction)**:

Với $A \subseteq E$, matroid $M$ sau khi co $A$ thu được matroid $M / A$, họ tập độc lập $\mathcal{I}''$ của nó được định nghĩa là:

$$
\mathcal{I}'' = \left\{ I \subseteq E \setminus A \,\bigg|\, \exists B \subseteq A,\, B \in \mathcal{I},\, r(B) = r(A),\, I \cup B \in \mathcal{I} \right\}
$$

Phép co có thể hiểu là rút gọn các phần tử trong tập $A$ và xét các tập độc lập được tạo bởi các phần tử còn lại cùng với cơ sở của $A$. Kết quả của phép co phụ thuộc vào cơ sở của tập $A$; tập độc lập sau khi co thực chất là tập độc lập thu được sau khi giản ước các tập con có hạng cao hơn trong matroid ban đầu.

**Ví dụ - Matroid đồ thị**:

-   **Xóa**: Trong matroid đồ thị, phép xóa tức là xóa một số cạnh khỏi đồ thị. Sau khi một đồ thị $G$ xóa đi một cạnh nào đó, ta xét các tập độc lập tạo bởi các cạnh còn lại, tức là những tập cạnh không chứa chu trình. Ví dụ, nếu xóa một cạnh khỏi đồ thị tam giác, hai cạnh còn lại vẫn là một rừng.

-   **Co**: Phép co tức là co một cạnh nào đó thành một đỉnh. Đối với matroid đồ thị, việc co một cạnh tương đương với việc gộp hai đỉnh của cạnh đó thành một đỉnh và xóa cạnh đó đi; sau khi gộp đỉnh, các cạnh khác trong đồ thị vẫn có thể tạo thành tập độc lập. Ví dụ, trong một đồ thị tam giác, co bất kỳ một cạnh nào sẽ gộp hai đỉnh thành một, hai cạnh còn lại sẽ tạo thành một matroid mới.

## Matroid và Tham lam

**Mô tả bài toán**:

Một trong những ứng dụng của matroid là giải quyết các bài toán tối ưu trong thuật toán tham lam. Cụ thể, cho một matroid $M = (S, \mathcal{I})$, trong đó $S$ là tập nền, $\mathcal{I}$ là họ tập độc lập. Với mỗi phần tử $x \in S$, gán một trọng số nguyên dương $w(x)$, mục tiêu là tìm tập độc lập có tổng trọng số lớn nhất, được hình thức hóa là:

$$
\max_{A \in \mathcal{I}} w(A) = \max_{A \in \mathcal{I}} \sum_{x \in A} w(x)
$$

Hiển nhiên, tập độc lập có trọng số lớn nhất phải là tập độc lập cực đại. Nếu một tập độc lập $A$ không phải là tập độc lập cực đại, thì tồn tại một phần tử $x$ có thể thêm vào $A$, và vì $w(x) > 0$, sau khi thêm phần tử này tổng trọng số sẽ tăng lên, chứng tỏ $A$ không phải là tập độc lập có trọng số lớn nhất.

### Các bước thực hiện

Các bước của thuật toán tham lam để tìm tập độc lập có trọng số lớn nhất như sau:

1.  **Sắp xếp phần tử**: Sắp xếp tập nền $S$ theo thứ tự trọng số giảm dần, ký hiệu là dãy $e_1, e_2, \dots, e_n$.
2.  **Khởi tạo**: Đặt tập độc lập $A = \emptyset$.
3.  **Xây dựng tập độc lập**: Lần lượt xét các phần tử $e_i$ đã sắp xếp, nếu $A \cup \{ e_i \} \in \mathcal{I}$, thì cập nhật $A = A \cup \{ e_i \}$.
4.  **Xuất kết quả**: Tập hợp $A$ cuối cùng chính là tập độc lập có trọng số lớn nhất.

**Phân tích độ phức tạp**:

Đặt $n = |S|$ là kích thước của tập nền, $f(n)$ biểu thị độ phức tạp của việc kiểm tra xem một tập hợp có phải là tập độc lập hay không. Độ phức tạp thời gian của thuật toán tham lam là:

$$
O(n \log n + n f(n))
$$

Trong đó, $O(n \log n)$ là độ phức tạp sắp xếp, $O(n f(n))$ là độ phức tạp kiểm tra tính độc lập cho từng phần tử.

???+ note "Ghi chú"
    -   Trong matroid đồ thị, có thể sử dụng [DSU (Disjoint Set Union)](../ds/dsu.md) để kiểm tra hiệu quả xem có tạo thành chu trình hay không, nhờ đó đưa $f(n)$ về gần thời gian hằng số.
    -   Trong matroid tuyến tính, việc kiểm tra tính độc lập thường liên quan đến các phép toán ma trận, độ phức tạp của nó phụ thuộc vào cách cài đặt cụ thể.

**Chứng minh tính đúng đắn**:

Giả sử $M = (S, \mathcal{I})$ là một matroid, $A \in \mathcal{I}$ là một tập độc lập, và $A$ là tập con của một tập độc lập có trọng số lớn nhất $T$ nào đó. Định nghĩa tập $P = \{ x \in S \setminus A \mid A \cup \{x\} \in \mathcal{I} \}$, tức là tập hợp tất cả các phần tử mà khi thêm vào $A$ vẫn giữ cho $A$ là tập độc lập.

Gọi $y$ là phần tử có trọng số lớn nhất trong $P$, khi đó $A' = A \cup \{ y \}$ cũng là tập con của một tập độc lập có trọng số lớn nhất nào đó, chứng minh như sau:

Giả sử $A' = A \cup \{ y \}$ không phải là tập con của bất kỳ tập độc lập có trọng số lớn nhất nào, khi đó tồn tại một tập độc lập có trọng số lớn nhất $T$ sao cho $|A'| < |T|$.

Vì $|A'| < |T|$, theo **tính mở rộng** của matroid, tồn tại $x \in T \setminus A'$ sao cho $A' \cup \{ x \} \in \mathcal{I}$.

Sử dụng **tính mở rộng**, liên tục thêm $x$ vào $A'$, cuối cùng xây dựng được một tập độc lập mới $A''$ sao cho $|A''| = |T|$.

Đặt $K = A'' \cap T$, lúc này ta có $x = T \setminus K$, $y = A'' \setminus K$. Vì $y$ là phần tử có trọng số lớn nhất trong $P$, nên ta có $w(x) \leq w(y)$.

Do đó, $w(A'') = w(K) + w(y) \geq w(K) + w(x) = w(T)$, khi đó:

-   Nếu $w(A'') > w(T)$, thì $T$ không phải là tập độc lập có trọng số lớn nhất, mâu thuẫn với giả thiết.
-   Nếu $w(A'') = w(T)$, thì $A''$ là tập độc lập có trọng số lớn nhất, và $A'$ là tập con của nó, mâu thuẫn với giả thiết $A'$ không phải là tập con của bất kỳ tập độc lập có trọng số lớn nhất nào.

Tóm lại, giả thiết sai, tức là $A' = A \cup \{ y \}$ bắt buộc phải là tập con của một tập độc lập có trọng số lớn nhất nào đó; do đó bằng cách liên tục sử dụng chiến lược tham lam, cuối cùng ta có thể tìm được tập độc lập có trọng số lớn nhất.

### Ví dụ

**Cây khung nhỏ nhất (MST)**:

Cho một đồ thị vô hướng liên thông $G = (V, E)$, mỗi cạnh $e \in E$ đều có trọng số $w(e)$. Mục tiêu là tìm một cây khung sao cho nó chứa tất cả các đỉnh và có tổng trọng số nhỏ nhất.

**Xây dựng matroid**:

Để hình thức hóa bài toán cây khung nhỏ nhất thành bài toán matroid, ta có thể xây dựng matroid đồ thị $M(G)$:

-   **Tập nền**: $S = E$, tức là tất cả các cạnh trong đồ thị.
-   **Họ tập độc lập**: $\mathcal{I}$ là tất cả các tập cạnh không chứa chu trình (tức là tất cả các rừng).

**Thuật toán tham lam**:

Trong khuôn khổ matroid đồ thị, [thuật toán Kruskal](../graph/mst.md#thuật-toán-kruskal) là một thuật toán tham lam điển hình dựa trên lý thuyết matroid, có thể dùng để xây dựng cây khung nhỏ nhất. Mặc dù [thuật toán Prim](../graph/mst.md#thuật-toán-prim) cũng là một thuật toán tham lam hiệu quả, tương tự có thể tìm được cây khung nhỏ nhất, nhưng nó không phụ thuộc chặt chẽ vào tham lam trên matroid. Do đó, trong các thảo luận về lý thuyết matroid, thuật toán Kruskal là ví dụ thuật toán tham lam chính.

-   **Thuật toán Kruskal**:
    1.  **Sắp xếp cạnh**: Sắp xếp tất cả các cạnh theo thứ tự trọng số tăng dần.
    2.  **Chọn dần**: Lần lượt chọn cạnh có trọng số nhỏ nhất, nếu sau khi thêm vào không tạo thành chu trình thì thêm nó vào cây khung.
    3.  **Điều kiện dừng**: Lặp lại quá trình trên cho đến khi cây khung chứa $|V| - 1$ cạnh.

-   **Thuật toán Prim**:
    -   **Nguyên lý**: Thuật toán Prim bắt đầu từ một đỉnh xuất phát, mở rộng dần cây khung, mỗi lần chọn cạnh có trọng số nhỏ nhất nối giữa đỉnh trong cây và đỉnh ngoài cây.
    -   Mặc dù thuật toán Prim cũng là tham lam, nhưng chiến lược lựa chọn của nó khác với các thuật toán tham lam dựa trên tính chất mở rộng của matroid. Do đó, theo nghĩa chặt chẽ của lý thuyết matroid, thuật toán Prim không được coi là một thuật toán tham lam matroid điển hình.

## Giao matroid

Đối với hai matroid $M_1 = (S, \mathcal{I}_1)$ và $M_2 = (S, \mathcal{I}_2)$ được định nghĩa trên cùng một tập nền $S$, nếu $\mathcal{I} = \mathcal{I}_1 \cap \mathcal{I}_2$ thỏa mãn ba tính chất của họ tập độc lập matroid, thì $M = (S, \mathcal{I})$ được gọi là **giao** của $M_1$ và $M_2$.

**Lưu ý**: Không phải giao của hai matroid bất kỳ cũng là một matroid; chỉ khi giao của hai họ tập độc lập thỏa mãn ba tính chất trong định nghĩa họ tập độc lập của matroid thì giao của chúng mới tạo thành một matroid.

### Mô tả bài toán

1.  **Tập độc lập lớn nhất**: Tìm tập độc lập lớn nhất (tức tập độc lập có lực lượng lớn nhất) trong $\mathcal{I}_1 \cap \mathcal{I}_2$.
2.  **Tập độc lập lớn nhất có trọng số**: Cho hàm trọng số $w: S \to \mathbb{R}$, tìm tập độc lập có tổng trọng số lớn nhất trong $\mathcal{I}_1 \cap \mathcal{I}_2$.

### Thuật toán

**Phiên bản không trọng số**:

1.  **Khởi tạo**: Chọn một tập độc lập ban đầu $I \in \mathcal{I}_1 \cap \mathcal{I}_2$, thông thường đặt $I = \emptyset$.
2.  **Lặp**:
    -   **Xây dựng đồ thị trao đổi**: Dựa vào tập độc lập hiện tại $I$ để xây dựng đồ thị trao đổi $D_{M_1, M_2}(I)$.
    -   **Chọn đường đi**: Trong đồ thị trao đổi, tìm đường tăng $P$ từ đỉnh nguồn $s$ đến đỉnh thu $t$.
    -   **Tăng luồng**: Duyệt từng đỉnh dọc theo đường đi $P$ từ $s$ đến $t$:
        -   Nếu đỉnh thuộc tập đỉnh bên trái (tức phần tử trong $I$), thì loại bỏ phần tử đó khỏi $I$.
        -   Nếu đỉnh thuộc tập đỉnh bên phải (tức phần tử trong $S \setminus I$), thì thêm phần tử đó vào $I$.
    -   **Lặp lại**: Sau khi cập nhật tập độc lập $I$, lặp lại các bước trên cho đến khi không thể tìm thấy đường tăng mới nữa.
3.  **Kết quả**: Tập độc lập $I$ thu được cuối cùng chính là một tập độc lập lớn nhất trong giao matroid $M = M_1 \cap M_2$.

**Phiên bản có trọng số**:

Để tìm tập độc lập có tổng trọng số lớn nhất, thuật toán cần tối ưu hóa việc lựa chọn đường tăng.

1.  **Thiết lập trọng số**: Với mỗi phần tử $e \in S$, định nghĩa trọng số $w'(e)$ của nó trong đồ thị trao đổi:
    -   **Đỉnh bên trái** (phần tử trong $I$): $w'(e) = -w(e)$.
    -   **Đỉnh bên phải** (phần tử trong $S \setminus I$): $w'(e) = w(e)$.
2.  **Chọn đường đi**: Trong đồ thị trao đổi $D_{M_1, M_2}(I)$, tìm một **đường tăng** $P$ từ đỉnh nguồn $s$ đến đỉnh thu $t$ sao cho sau khi thực hiện thao tác tăng dọc theo đường đi, tổng trọng số của tập độc lập $I$ tăng lên nhiều nhất.
    -   **Điều kiện tăng**: Tổng trọng số các phần tử được thêm vào trên đường đi $P$ lớn hơn tổng trọng số các phần tử bị loại bỏ, tức là $\sum_{y \in \text{các phần tử được thêm vào}} w(y) > \sum_{x \in \text{các phần tử bị loại bỏ}} w(x)$
3.  **Thao tác tăng**: Duyệt từng đỉnh dọc theo đường đi $P$ từ $s$ đến $t$:
    -   Nếu đỉnh thuộc tập đỉnh bên trái (tức phần tử trong $I$), thì loại bỏ phần tử đó khỏi $I$.
    -   Nếu đỉnh thuộc tập đỉnh bên phải (tức phần tử trong $S \setminus I$), thì thêm phần tử đó vào $I$.
4.  **Lặp**: Lặp lại các bước 1 đến 3, liên tục xây dựng đồ thị trao đổi và tìm đường tăng để tối ưu dần tổng trọng số của tập độc lập $I$.
5.  **Điều kiện dừng**: Khi không thể tìm thấy đường đi thỏa mãn điều kiện tăng trong đồ thị trao đổi, thuật toán dừng lại.
6.  **Kết quả**: Tập độc lập $I$ thu được cuối cùng chính là một **tập độc lập có trọng số lớn nhất** trong giao matroid $M = M_1 \cap M_2$.

**Độ phức tạp**:

-   **Số lần tăng**: Giả sử hạng lớn nhất của hai matroid lần lượt là $r_1$ và $r_2$, khi đó số lần tăng tối đa là $\min(r_1, r_2)$.

-   **Độ phức tạp của mỗi lần tăng**:
    -   Độ phức tạp xây dựng đồ thị trao đổi là $O(n^2)$, trong đó $n = |S|$.
    -   Độ phức tạp tìm đường tăng phụ thuộc vào chiến lược tìm kiếm đường đi, thường là $O(n^2)$, chẳng hạn như sử dụng tìm kiếm theo chiều rộng (BFS).

-   **Tổng độ phức tạp thời gian**: Tổng độ phức tạp thời gian là $O(r \cdot n^2)$, trong đó $r = \min(r_1, r_2)$.

## Bài tập ví dụ

**Cây khung nhỏ nhất (MST)**:

Cho một đồ thị vô hướng $G = (V, E)$, mỗi cạnh $e \in E$ đều có một trọng số $w(e)$. Tìm một cây khung sao cho nó chứa tất cả các đỉnh và có tổng trọng số nhỏ nhất.

-   Giới thiệu chi tiết: [Cây khung nhỏ nhất (MST)](../graph/mst.md).
-   Bài tập mẫu: [Luogu P3366【Mẫu】Cây khung nhỏ nhất](https://www.luogu.com.cn/problem/P3366).

??? note "Ý tưởng giải"
    Sử dụng thuật toán Kruskal, sắp xếp tất cả các cạnh theo trọng số tăng dần, sau đó chọn dần các cạnh; nếu sau khi thêm vào không tạo thành chu trình thì thêm vào cây khung, cây khung thu được cuối cùng chính là cây khung nhỏ nhất.

**Colorful Graph**:

Cho một đồ thị vô hướng có nhiều màu $G = (V, E)$, mỗi cạnh có một thuộc tính màu. Tìm một tập cạnh lớn nhất sao cho:

1.  Các cạnh được chọn không tạo thành bất kỳ chu trình nào.
2.  Số cạnh của mỗi màu không vượt quá $k$ cạnh ($k$ là số nguyên dương cho trước).

??? note "Ý tưởng giải"
    1.  **Mô hình hóa bằng matroid**:
    
        -   **Matroid đồ thị ($M_1$)**: Được định nghĩa là tất cả các tập cạnh không tạo thành chu trình, tức là họ tập độc lập $\mathcal{I}_1$ chứa tất cả các tập cạnh không cấu thành chu trình.
        -   **Matroid màu sắc ($M_2$)**: Được định nghĩa là các tập cạnh có số cạnh mỗi màu không vượt quá $k$, tức là họ tập độc lập $\mathcal{I}_2$ chứa tất cả các tập cạnh thỏa mãn số cạnh của mỗi màu $\leq k$.
    2.  **Giải giao matroid**: Thông qua việc giải $M = M_1 \cap M_2$, tìm tập cạnh lớn nhất vừa không tạo thành chu trình vừa thỏa mãn số cạnh mỗi màu không vượt quá $k$.

**Bài toán phân bổ tài nguyên có ràng buộc**:

Trong một bài toán phân bổ tài nguyên, có một tập tài nguyên $R = \{r_1, r_2, \dots, r_n\}$ và một tập dự án $P = \{p_1, p_2, \dots, p_m\}$. Mỗi dự án $p_i$ cần được phân bổ một lượng tài nguyên nhất định, và tổng lượng phân bổ của mỗi loại tài nguyên không được vượt quá lượng cung cấp của nó.

**Mục tiêu**: Tìm một phương án phân bổ tài nguyên sao cho đáp ứng được toàn bộ nhu cầu của các dự án và không vượt quá lượng cung cấp tài nguyên.

??? note "Ý tưởng giải"
    1.  **Mô hình hóa bằng matroid**:
    
        -   **Matroid nhu cầu ($M_1$)**: Được định nghĩa là các phương án phân bổ đáp ứng nhu cầu tài nguyên của các dự án, tức là họ tập độc lập $\mathcal{I}_1$ chứa tất cả các tập phân bổ tài nguyên thỏa mãn nhu cầu dự án.
        -   **Matroid cung cấp ($M_2$)**: Được định nghĩa là các phương án phân bổ không vượt quá lượng cung cấp của mỗi loại tài nguyên, tức là họ tập độc lập $\mathcal{I}_2$ chứa tất cả các tập phân bổ tài nguyên thỏa mãn giới hạn cung cấp tài nguyên.
    2.  **Giải giao matroid**: Thông qua việc giải $M = M_1 \cap M_2$, tìm phương án phân bổ tài nguyên vừa đáp ứng mọi nhu cầu dự án vừa không vượt quá lượng cung cấp tài nguyên.

## Tài liệu tham khảo và chú thích

1.  [Wikipedia - Matroid](https://en.wikipedia.org/wiki/Matroid)
2.  [Baidu Baike - Matroid](https://baike.baidu.com/item/%E6%8B%9F%E9%98%B5)
3.  [Luogu - Matroid và bài toán tối ưu](https://www.luogu.com.cn/article/87d02q9f)
4.  [Luogu - Từ cơ bản về Matroid đến trò chơi Shannon Switching](https://www.luogu.com.cn/article/fuj3x886)
