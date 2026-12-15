Trang này tóm tắt một số khái niệm trong lý thuyết đồ thị. Một số khái niệm trong đó ít gặp trong OI; người học OI chỉ cần nắm vững phần cơ bản, khi gặp khái niệm chưa hiểu trong quá trình học có thể quay lại tra cứu.

??? warning "Warning"
    Định nghĩa lý thuyết đồ thị trong các giáo trình khác nhau thường khác nhau, cần phán đoán dựa theo ngữ cảnh.

## Đồ thị

**Đồ thị (graph)** là một cặp có thứ tự $G=(V(G), E(G))$. Trong đó $V(G)$ là một tập hợp khác rỗng, được gọi là **tập đỉnh (vertex set)**; mỗi phần tử trong $V$ được gọi là một **đỉnh (vertex)** hoặc **nút (node)**, gọi tắt là **đỉnh**; $E(G)$ là tập hợp các cạnh nối giữa các nút trong $V(G)$, được gọi là **tập cạnh (edge set)**.

Thường dùng $G=(V,E)$ để biểu diễn đồ thị.

Khi $V, E$ đều là tập hữu hạn, ta gọi $G$ là **đồ thị hữu hạn**.

Khi $V$ hoặc $E$ là tập vô hạn, ta gọi $G$ là **đồ thị vô hạn**.

Đồ thị có nhiều loại, bao gồm **đồ thị vô hướng (undirected graph)**, **đồ thị có hướng (directed graph)**, **đồ thị hỗn hợp (mixed graph)**, v.v.

Nếu $G$ là đồ thị vô hướng, mỗi phần tử trong $E$ là một cặp không có thứ tự $(u, v)$, gọi là **cạnh vô hướng (undirected edge)**, gọi tắt là **cạnh (edge)**, trong đó $u, v \in V$. Giả sử $e = (u, v)$, khi đó $u$ và $v$ được gọi là **đầu mút (endpoint)** của $e$.

Nếu $G$ là đồ thị có hướng, mỗi phần tử trong $E$ là một cặp có thứ tự $(u, v)$, đôi khi cũng viết là $u \to v$, gọi là **cạnh có hướng (directed edge)** hoặc **cung (arc)**; khi không gây nhầm lẫn cũng có thể gọi là **cạnh (edge)**. Giả sử $e = u \to v$, khi đó $u$ được gọi là **đỉnh đầu (tail)** của $e$, $v$ được gọi là **đỉnh cuối (head)** của $e$; đỉnh đầu và đỉnh cuối cũng được gọi là **đầu mút (endpoint)** của $e$. Đồng thời gọi $u$ là tiền nhiệm trực tiếp của $v$, $v$ là kế nhiệm trực tiếp của $u$.

???+ note "Tại sao đỉnh đầu là tail, đỉnh cuối là head?"
    Cạnh thường được biểu diễn bằng mũi tên, mà mũi tên hướng từ "đuôi" (tail) tới "đầu" (head).

Nếu $G$ là đồ thị hỗn hợp, trong $E$ có cả **cạnh có hướng** và **cạnh vô hướng**.

Nếu mỗi cạnh $e_k=(u_k,v_k)$ của $G$ được gán một số làm **trọng số** của cạnh đó, ta gọi $G$ là **đồ thị có trọng số**. Nếu các trọng số này đều là số thực dương, ta gọi $G$ là **đồ thị có trọng số dương**.

Số đỉnh $\left| V(G) \right|$ của đồ thị $G$ cũng được gọi là **bậc (order)** của đồ thị $G$.

Một cách trực quan, đồ thị được cấu thành từ một số đỉnh và các cạnh nối giữa các đỉnh.

## Tính kề

Trong đồ thị vô hướng $G = (V, E)$, nếu đỉnh $v$ là một đầu mút của cạnh $e$, ta gọi $v$ và $e$ là **liên thuộc (incident)** hoặc **kề nhau (adjacent)**. Đối với hai đỉnh $u$ và $v$, nếu tồn tại cạnh $(u, v)$, ta gọi $u$ và $v$ là **kề nhau (adjacent)**.

**Lân cận (neighborhood)** của một đỉnh $v \in V$ là tập hợp tất cả các đỉnh kề với nó, ký hiệu là $N(v)$.

Lân cận của một tập đỉnh $S$ là tập hợp tất cả các đỉnh kề với ít nhất một đỉnh trong $S$, ký hiệu là $N(S)$, tức là:

$$
N(S) = \bigcup_{v \in S} N(v)
$$

## Đơn đồ thị

**Khuyên (loop)**: Đối với cạnh $e = (u, v)$ trong $E$, nếu $u = v$, ta gọi $e$ là một khuyên.

**Cạnh bội (multiple edge)**: Nếu trong $E$ tồn tại hai phần tử (cạnh) hoàn toàn giống nhau $e_1, e_2$, ta gọi chúng là (một nhóm) cạnh bội.

**Đơn đồ thị (simple graph)**: Nếu một đồ thị không có khuyên và không có cạnh bội, ta gọi nó là đơn đồ thị. Trong một đơn đồ thị vô hướng có ít nhất hai đỉnh chắc chắn tồn tại các nút có bậc bằng nhau. ([Nguyên lý Dirichlet](../math/combinatorics/drawer-principle.md))

Nếu một đồ thị có khuyên hoặc cạnh bội, ta gọi nó là **đa đồ thị (multigraph)**.

??? warning "Warning"
    Trong đồ thị vô hướng, $(u, v)$ và $(v, u)$ được tính là một cặp cạnh bội, còn trong đồ thị có hướng, $u \to v$ và $v \to u$ không phải là cạnh bội.

??? warning "Warning"
    Trong các bài toán, nếu không có chú thích đặc biệt thì có thể tồn tại khuyên và cạnh bội, cần xem xét kỹ khi làm bài.

## Bậc

Số lượng cạnh liên thuộc với một đỉnh $v$ được gọi là **bậc (degree)** của đỉnh đó, ký hiệu là $d(v)$. Đặc biệt, đối với cạnh $(v, v)$, mỗi cạnh như vậy đóng góp $2$ vào $d(v)$.

Đối với đơn đồ thị vô hướng, ta có $d(v) = \left| N(v) \right|$.

Định lý bắt tay (còn gọi là định lý cơ bản của lý thuyết đồ thị): Đối với mọi đồ thị vô hướng $G = (V, E)$, ta có $\sum_{v \in V} d(v) = 2 \left| E \right|$.

Hệ quả: Trong một đồ thị bất kỳ, số đỉnh có bậc lẻ chắc chắn là một số chẵn.

Nếu $d(v) = 0$, ta gọi $v$ là **đỉnh cô lập (isolated vertex)**.

Nếu $d(v) = 1$, ta gọi $v$ là **đỉnh lá (leaf vertex)** / **đỉnh treo (pendant vertex)**.

Nếu $2 \mid d(v)$, ta gọi $v$ là **đỉnh bậc chẵn (even vertex)**.

Nếu $2 \nmid d(v)$, ta gọi $v$ là **đỉnh bậc lẻ (odd vertex)**. Số lượng đỉnh bậc lẻ trong đồ thị là số chẵn.

Nếu $d(v) = \left| V \right| - 1$, ta gọi $v$ là **đỉnh phổ quát (universal vertex)**.

Đối với một đồ thị, giá trị nhỏ nhất của bậc các nút được gọi là **bậc nhỏ nhất (minimum degree)** của $G$, ký hiệu là $\delta (G)$; giá trị lớn nhất được gọi là **bậc lớn nhất (maximum degree)**, ký hiệu là $\Delta (G)$. Tức là: $\delta (G) = \min_{v \in G} d(v)$, $\Delta (G) = \max_{v \in G} d(v)$.

Trong đồ thị có hướng $G = (V, E)$, số cạnh có điểm đầu là đỉnh $v$ được gọi là **bậc ra (out-degree)** của đỉnh đó, ký hiệu là $d^+(v)$. Số cạnh có điểm cuối là đỉnh $v$ được gọi là **bậc vào (in-degree)** của nút đó, ký hiệu là $d^-(v)$. Hiển nhiên $d^+(v)+d^-(v)=d(v)$.

Đối với mọi đồ thị có hướng $G = (V, E)$, ta có:

$$
\sum_{v \in V} d^+(v) = \sum_{v \in V} d^-(v) = \left| E \right|
$$

Nếu đối với một đồ thị vô hướng $G = (V, E)$, bậc của mọi đỉnh đều là một hằng số cố định $k$, ta gọi $G$ là **đồ thị $k$-chính quy ($k$-regular graph)**.

Nếu cho trước một dãy a, có thể tìm được một đồ thị G nhận nó làm dãy bậc, thì gọi a là **có thể đồ thị hóa**.

Nếu cho trước một dãy a, có thể tìm được một đơn đồ thị G nhận nó làm dãy bậc, thì gọi a là **có thể đơn đồ thị hóa**.

## Đường đi

**Hành trình (walk)**: Hành trình là một dãy các cạnh nối một chuỗi các đỉnh, có thể có độ dài hữu hạn hoặc vô hạn. Phát biểu hình thức: một hành trình hữu hạn $w$ là một dãy cạnh $e_1, e_2, \ldots, e_k$ sao cho tồn tại một dãy đỉnh $v_0, v_1, \ldots, v_k$ thỏa mãn $e_i = (v_{i-1}, v_i)$, với $i \in [1, k]$. Hành trình như vậy có thể viết tắt là $v_0 \to v_1 \to v_2 \to \cdots \to v_k$. Thông thường, số lượng cạnh $k$ được gọi là **độ dài** của hành trình này (nếu cạnh có trọng số, độ dài thường chỉ tổng trọng số các cạnh trên hành trình, trong bài toán cũng có thể định nghĩa khác).

**Vết (trail)**: Đối với một hành trình $w$, nếu $e_1, e_2, \ldots, e_k$ đôi một khác nhau, ta gọi $w$ là một vết.

**Đường đi (path)** (còn gọi là **đường đi đơn (simple path)**): Đối với một vết $w$, nếu các đỉnh trong dãy đỉnh mà nó nối đôi một khác nhau, ta gọi $w$ là một đường đi.

**Chu trình (circuit)**: Đối với một vết $w$, nếu $v_0 = v_k$, ta gọi $w$ là một chu trình.

**Vòng / Chu trình đơn (cycle)** (còn gọi là **chu trình đơn (simple circuit)**): Đối với một chu trình $w$, nếu $v_0 = v_k$ là cặp đỉnh duy nhất xuất hiện lặp lại trong dãy đỉnh, ta gọi $w$ là một vòng.

??? warning "Warning"
    Định nghĩa về đường đi ở các tài liệu khác nhau có thể khác nhau, ví dụ "đường đi" có thể chỉ "hành trình" trong bài viết này, "vòng" có thể chỉ "chu trình" trong bài viết này. Nếu gặp các từ ngữ tương tự trong đề bài mà không có giải thích đặc biệt như "đường đi đơn" / "đường đi không đơn" (tức "hành trình" trong bài này), tốt nhất nên hỏi lại xem đề bài cụ thể chỉ khái niệm nào.

## Đồ thị con

Đối với một đồ thị $G = (V, E)$, nếu tồn tại một đồ thị khác $H = (V', E')$ thỏa mãn $V' \subseteq V$ và $E' \subseteq E$, ta gọi $H$ là **đồ thị con (subgraph)** của $G$, ký hiệu là $H \subseteq G$.

Nếu với $H \subseteq G$, thỏa mãn $\forall u, v \in V'$, hễ $(u, v) \in E$ thì đều có $(u, v) \in E'$, ta gọi $H$ là **đồ thị con cảm sinh (induced subgraph)** của $G$.

Dễ thấy, đồ thị con cảm sinh của một đồ thị chỉ được quyết định bởi tập đỉnh của đồ thị con, do đó đồ thị con cảm sinh có tập đỉnh là $V'$ ($V' \subseteq V$) được gọi là đồ thị con cảm sinh bởi $V'$, ký hiệu là $G \left[ V' \right]$.

Nếu $H \subseteq G$ thỏa mãn $V' = V$, ta gọi $H$ là **đồ thị con bao trùm (spanning subgraph)** của $G$.

Hiển nhiên, $G$ là đồ thị con, đồ thị con bao trùm, đồ thị con cảm sinh của chính nó; [đồ thị không cạnh](#các-đồ-thị-đặc-biệt) là đồ thị con bao trùm của $G$. Đồ thị gốc $G$ và đồ thị không cạnh đều là các đồ thị con tầm thường của $G$.

Nếu một đồ thị con bao trùm $F$ của đồ thị vô hướng $G$ là đồ thị $k$-chính quy, ta gọi $F$ là một **$k$-nhân tử ($k$-factor)** của $G$.

Nếu đồ thị con cảm sinh $H = G \left[ V^\ast \right]$ của đồ thị có hướng $G = (V, E)$ thỏa mãn $\forall v \in V^\ast, (v, u) \in E$ thì $u \in V^\ast$, ta gọi $H$ là một **đồ thị con đóng (closed subgraph)** của $G$.

## Tính liên thông

### Đồ thị vô hướng

Đối với một đồ thị vô hướng $G = (V, E)$, với $u, v \in V$, nếu tồn tại một hành trình sao cho $v_0 = u, v_k = v$, ta gọi $u$ và $v$ **liên thông (connected)**. Theo định nghĩa, mọi đỉnh đều liên thông với chính nó, hai đầu mút của một cạnh bất kỳ đều liên thông.

Nếu đồ thị vô hướng $G = (V, E)$ thỏa mãn hai đỉnh bất kỳ trong đó đều liên thông, ta gọi $G$ là **đồ thị liên thông (connected graph)**, tính chất này của $G$ được gọi là **tính liên thông (connectivity)**.

Nếu $H$ là một đồ thị con liên thông của $G$, và không tồn tại $F$ thỏa mãn $H\subsetneq F \subseteq G$ với $F$ là đồ thị liên thông, thì $H$ là một **thành phần liên thông (connected component)** của $G$ (đồ thị con liên thông cực đại).

### Đồ thị có hướng

Đối với một đồ thị có hướng $G = (V, E)$, với $u, v \in V$, nếu tồn tại một hành trình sao cho $v_0 = u, v_k = v$, ta gọi $u$ **đi tới được (reachable)** $v$. Theo định nghĩa, mọi đỉnh đều đi tới được chính nó, đỉnh đầu của một cạnh bất kỳ đều đi tới được đỉnh cuối. (Tính liên thông trong đồ thị vô hướng cũng có thể coi là đi tới được theo cả hai chiều.)

Nếu các nút của một đồ thị có hướng đôi một đi tới được lẫn nhau, ta gọi đồ thị đó là **liên thông mạnh (strongly connected)**.

Nếu sau khi thay thế các cạnh của một đồ thị có hướng bằng cạnh vô hướng mà thu được một đồ thị liên thông, ta gọi đồ thị có hướng ban đầu là **liên thông yếu (weakly connected)**.

Tương tự thành phần liên thông, cũng có **thành phần liên thông yếu (weakly connected component)** (đồ thị con liên thông yếu cực đại) và **thành phần liên thông mạnh (strongly connected component)** (đồ thị con liên thông mạnh cực đại).

Các thuật toán liên quan vui lòng xem [Thành phần liên thông mạnh](./scc.md).

### Tập cắt

Các thuật toán liên quan vui lòng xem [Khớp và Cầu](./cut.md) cũng như [Thành phần song liên thông](./bcc.md).

Trong phần này, "liên thông" của đồ thị có hướng thường chỉ "liên thông mạnh".

Đối với đồ thị liên thông $G = (V, E)$, nếu $V'\subseteq V$ và $G\left[V\setminus V'\right]$ (tức là xóa các đỉnh trong $V'$ khỏi $G$) không phải là đồ thị liên thông, thì $V'$ là một **tập cắt đỉnh (vertex cut/separating set)** của đồ thị $G$. Tập cắt đỉnh có kích thước bằng 1 còn được gọi là **khớp (cut vertex)**.

Đối với đồ thị liên thông $G = (V, E)$ và số nguyên $k$, nếu $|V|\ge k+1$ và $G$ không tồn tại tập cắt đỉnh có kích thước $k-1$, ta gọi đồ thị $G$ là **$k$-liên thông đỉnh ($k$-vertex-connected)**, và giá trị $k$ lớn nhất làm cho bất đẳng thức trên đúng được gọi là **độ liên thông đỉnh (vertex connectivity)** của đồ thị $G$, ký hiệu là $\kappa(G)$. (Đối với đồ thị không đầy đủ, độ liên thông đỉnh chính là kích thước của tập cắt đỉnh nhỏ nhất, còn độ liên thông đỉnh của đồ thị đầy đủ $K_n$ là $n-1$.)

Đối với đồ thị $G = (V, E)$ và $u, v\in V$ thỏa mãn $u\ne v$, $u$ và $v$ không kề nhau, $u$ đi tới được $v$, nếu $V'\subseteq V$, $u, v\notin V'$, và trong $G\left[V\setminus V'\right]$ thì $u$ và $v$ không liên thông, thì $V'$ được gọi là tập cắt đỉnh từ $u$ đến $v$. Kích thước của tập cắt đỉnh nhỏ nhất từ $u$ đến $v$ được gọi là **độ liên thông đỉnh cục bộ (local connectivity)** từ $u$ đến $v$, ký hiệu là $\kappa(u, v)$.

Cũng có thể định nghĩa tương tự trên cạnh:

Đối với đồ thị liên thông $G = (V, E)$, nếu $E'\subseteq E$ và $G' = (V, E\setminus E')$ (tức là xóa các cạnh trong $E'$ khỏi $G$) không phải là đồ thị liên thông, thì $E'$ là một **tập cắt cạnh (edge cut)** của đồ thị $G$. Tập cắt cạnh có kích thước bằng 1 còn được gọi là **cầu (bridge)**.

Đối với đồ thị liên thông $G = (V, E)$ và số nguyên $k$, nếu $G$ không tồn tại tập cắt cạnh có kích thước $k-1$, ta gọi đồ thị $G$ là **$k$-liên thông cạnh ($k$-edge-connected)**, và giá trị $k$ lớn nhất làm cho điều kiện trên đúng được gọi là **độ liên thông cạnh (edge connectivity)** của đồ thị $G$, ký hiệu là $\lambda(G)$. (Đối với mọi đồ thị, độ liên thông cạnh chính là kích thước của tập cắt cạnh nhỏ nhất.)

Đối với đồ thị $G = (V, E)$ và $u, v\in V$ thỏa mãn $u\ne v$, $u$ đi tới được $v$, nếu $E'\subseteq E$, và trong $G'=(V, E\setminus E')$ thì $u$ và $v$ không liên thông, thì $E'$ được gọi là tập cắt cạnh từ $u$ đến $v$. Kích thước của tập cắt cạnh nhỏ nhất từ $u$ đến $v$ được gọi là **độ liên thông cạnh cục bộ (local edge-connectivity)** từ $u$ đến $v$, ký hiệu là $\lambda(u, v)$.

**Song liên thông đỉnh (biconnected)** gần như hoàn toàn trùng khớp với $2$-liên thông đỉnh, ngoại trừ đồ thị gồm một cạnh nối hai đỉnh: nó song liên thông đỉnh, nhưng không $2$-liên thông đỉnh. Nói cách khác, đồ thị liên thông không có khớp là đồ thị song liên thông đỉnh.

**Song liên thông cạnh ($2$-edge-connected)** hoàn toàn trùng khớp với $2$-liên thông cạnh. Nói cách khác, đồ thị liên thông không có cầu là đồ thị song liên thông cạnh.

Tương tự thành phần liên thông, cũng có **thành phần song liên thông đỉnh (biconnected component)** (đồ thị con song liên thông đỉnh cực đại) và **thành phần song liên thông cạnh ($2$-edge-connected component)** (đồ thị con song liên thông cạnh cực đại).

**Định lý Whitney**: Với mọi đồ thị $G$, ta có $\kappa(G)\le \lambda(G)\le \delta(G)$. (Ba đại lượng trong bất đẳng thức lần lượt là độ liên thông đỉnh, độ liên thông cạnh và bậc nhỏ nhất.)

## Đồ thị thưa / Đồ thị dày

Nếu số cạnh của một đồ thị nhỏ hơn rất nhiều so với bình phương số đỉnh của nó, thì nó là một **đồ thị thưa (sparse graph)**.

Nếu số cạnh của một đồ thị xấp xỉ bình phương số đỉnh của nó, thì nó là một **đồ thị dày (dense graph)**.

Hai khái niệm này không có định nghĩa chặt chẽ, thường dùng để thảo luận về sự khác biệt hiệu năng giữa các thuật toán có [độ phức tạp thời gian](../basic/complexity.md) là $O(|V|^2)$ và $O(|E|)$ (trên đồ thị dày, hai loại thuật toán này có hiệu năng tương đương, còn trên đồ thị thưa, thuật toán $O(|E|)$ hiệu quả hơn rõ rệt).

## Đồ thị bù

Đối với đơn đồ thị vô hướng $G = (V, E)$, **đồ thị bù (complement graph)** của nó là một đồ thị ký hiệu là $\bar G$, thỏa mãn $V \left( \bar G \right) = V \left( G \right)$, và với mọi cặp nút $(u, v)$, $(u, v) \in E \left( \bar G \right)$ khi và chỉ khi $(u, v) \notin E \left( G \right)$.

## Đồ thị chuyển vị

Đối với đồ thị có hướng $G = (V, E)$, **đồ thị chuyển vị (transpose graph)** của nó là đồ thị thu được bằng cách giữ nguyên tập đỉnh và đảo ngược chiều mọi cạnh, tức là: nếu đồ thị chuyển vị của $G$ là $G'=(V, E')$, thì $E'=\{(v, u)|(u, v)\in E\}$.

## Các đồ thị đặc biệt

Nếu đơn đồ thị vô hướng $G$ thỏa mãn hai đỉnh khác nhau bất kỳ đều có cạnh nối, ta gọi $G$ là **đồ thị đầy đủ (complete graph)**, đồ thị đầy đủ bậc $n$ ký hiệu là $K_n$. Nếu đồ thị có hướng $G$ thỏa mãn giữa hai đỉnh khác nhau bất kỳ đều có hai cạnh ngược chiều nhau, ta gọi $G$ là **đồ thị có hướng đầy đủ (complete digraph)**.

Đồ thị có tập cạnh rỗng được gọi là **đồ thị không cạnh (edgeless graph)**, **đồ thị rỗng (empty graph)** hoặc **đồ thị không (null graph)**, đồ thị không cạnh bậc $n$ ký hiệu là $\overline{K}_n$ hoặc $N_n$. $N_n$ và $K_n$ là đồ thị bù của nhau.

??? warning "Warning"
    **Đồ thị không (null graph)** cũng có thể chỉ **đồ thị bậc không (order-zero graph)** $K_0$, tức là đồ thị có cả tập đỉnh và tập cạnh đều rỗng.

Nếu đơn đồ thị có hướng $G$ thỏa mãn giữa hai đỉnh khác nhau bất kỳ có đúng một cạnh (một chiều), ta gọi $G$ là **đồ thị giải đấu (tournament graph)**.

Nếu đơn đồ thị vô hướng $G = \left( V, E \right)$ có tất cả các cạnh tạo thành đúng một vòng, ta gọi $G$ là **đồ thị vòng (cycle graph)**, đồ thị vòng bậc $n$ ($n \geq 3$) ký hiệu là $C_n$. Dễ thấy, điều kiện cần và đủ để một đồ thị là đồ thị vòng là nó là đồ thị $2$-chính quy liên thông.

Nếu đơn đồ thị vô hướng $G = \left( V, E \right)$ thỏa mãn tồn tại một đỉnh $v$ là đỉnh phổ quát, còn giữa các đỉnh khác không có cạnh nối, ta gọi $G$ là **đồ thị hình sao (star graph)**, đồ thị hình sao bậc $n + 1$ ($n \geq 1$) ký hiệu là $S_n$.

Nếu đơn đồ thị vô hướng $G = \left( V, E \right)$ thỏa mãn tồn tại một đỉnh $v$ là đỉnh phổ quát, còn các đỉnh khác tạo thành một vòng, ta gọi $G$ là **đồ thị bánh xe (wheel graph)**, đồ thị bánh xe bậc $n + 1$ ($n \geq 3$) ký hiệu là $W_n$.

Nếu đơn đồ thị vô hướng $G = \left( V, E \right)$ có tất cả các cạnh tạo thành đúng một đường đi đơn, ta gọi $G$ là **xích / đồ thị đường đi (chain/path graph)**, xích bậc $n$ ký hiệu là $P_n$. Dễ thấy, một xích thu được bằng cách xóa một cạnh khỏi đồ thị vòng.

Nếu một đồ thị vô hướng liên thông không chứa vòng, ta gọi nó là một **cây (tree)**. Nội dung liên quan xem chi tiết tại [Cơ bản về cây](./tree-basic.md).

Nếu một đồ thị vô hướng liên thông chứa đúng một vòng, ta gọi nó là một **cây có một chu trình / giả cây (pseudotree)**.

Nếu một đồ thị có hướng liên thông yếu có bậc vào của mọi đỉnh đều bằng $1$, ta gọi nó là một **cây có một chu trình hướng ra**.

Nếu một đồ thị có hướng liên thông yếu có bậc ra của mọi đỉnh đều bằng $1$, ta gọi nó là một **cây có một chu trình hướng vào**.

Nhiều cây có thể hợp thành một **rừng (forest)**, nhiều giả cây có thể hợp thành **giả rừng (pseudoforest)**, nhiều cây có một chu trình hướng ra có thể hợp thành **rừng cây có một chu trình hướng ra**, nhiều cây có một chu trình hướng vào có thể hợp thành **rừng cây có một chu trình hướng vào (functional graph)**.

Nếu mỗi cạnh của một đồ thị vô hướng liên thông nằm trong tối đa một vòng, ta gọi nó là một **đồ thị xương rồng (cactus)**. Nhiều đồ thị xương rồng có thể hợp thành **sa mạc**.

Nếu tập đỉnh của một đồ thị có thể chia làm hai phần, bên trong mỗi phần đều không có cạnh nối, thì đồ thị này là một **đồ thị hai phía (bipartite graph)**. Nếu trong đồ thị hai phía, giữa hai đỉnh bất kỳ không thuộc cùng một phần đều có cạnh nối, thì đồ thị này là một **đồ thị hai phía đầy đủ (complete bipartite graph/biclique)**; một đồ thị hai phía đầy đủ có hai phần lần lượt gồm $n$ đỉnh và $m$ đỉnh ký hiệu là $K_{n, m}$. Nội dung liên quan xem chi tiết tại [Đồ thị hai phía](./bi-graph.md).

Nếu một đồ thị có thể vẽ trên một mặt phẳng sao cho không có hai cạnh nào cắt nhau tại điểm không phải đầu mút, thì đồ thị này là một **đồ thị phẳng (planar graph)**. Đối với đồ thị phẳng liên thông đơn $G=(V, E)$ và $|V|\ge 3$, ta có $|E|\le 3|V|-6$.  
**Định lý Kuratowski**: Một đồ thị là đồ thị phẳng khi và chỉ khi nó không tồn tại đồ thị con nào **đồng phôi (homeomorphism)** với $K_5$ hoặc $K_{3, 3}$. Trong đó, đồ thị $G$ và đồ thị $G'$ đồng phôi nghĩa là cả hai đồ thị đều có thể biến đổi thành cùng một đồ thị thông qua việc thêm một số đỉnh bậc $2$ lên các cạnh[^ref1].

## Đẳng cấu

Hai đồ thị $G$ và $H$, nếu tồn tại một song ánh $f : V(G) \to V(H)$ thỏa mãn $(u,v)\in E(G)$ khi và chỉ khi $(f(u),f(v))\in E(H)$, thì ta gọi $f$ là một **đẳng cấu (isomorphism)** từ $G$ đến $H$, và đồ thị $G$ với đồ thị $H$ là **đẳng cấu (isomorphic)**, ký hiệu là $G \cong H$.

Từ định nghĩa có thể thấy, nếu $G \cong H$, nhất thiết phải thỏa mãn:

-   $|V(G)|=|V(H)|,|E(G)|=|E(H)|$
-   Dãy bậc không tăng của các nút trong $G$ và $H$ giống nhau
-   $G$ và $H$ tồn tại các đồ thị con cảm sinh đẳng cấu với nhau

## Các phép toán hai ngôi trên đơn đồ thị vô hướng

Đối với đơn đồ thị vô hướng, ta có thể định nghĩa các phép toán hai ngôi sau:

**Giao (intersection)**: Giao của đồ thị $G = \left( V_1, E_1 \right), H = \left( V_2, E_2 \right)$ được định nghĩa là đồ thị $G \cap H = \left( V_1 \cap V_2, E_1 \cap E_2 \right)$.

Dễ dàng chứng minh giao của hai đơn đồ thị vô hướng vẫn là đơn đồ thị vô hướng.

**Hợp (union)**: Hợp của đồ thị $G = \left( V_1, E_1 \right), H = \left( V_2, E_2 \right)$ được định nghĩa là đồ thị $G \cup H = \left( V_1 \cup V_2, E_1 \cup E_2 \right)$.

**Tổng (sum) / Tổng trực tiếp (direct sum)**: Đối với $G = \left( V_1, E_1 \right), H = \left( V_2, E_2 \right)$, dựng tùy ý $H' \cong H$ sao cho $V \left( H' \right) \cap V_1 = \varnothing$ ($H'$ có thể bằng $H$). Khi đó mọi đồ thị đẳng cấu với $G \cup H'$ được gọi là tổng / tổng trực tiếp / hợp rời của $G$ và $H$, ký hiệu là $G + H$ hoặc $G \oplus H$.

Nếu tập đỉnh của $G$ và $H$ bản thân đã rời nhau, thì $G \cup H = G + H$.

Ví dụ, rừng có thể được định nghĩa là tổng của một số cây.

???+ note "Sự khác biệt giữa Hợp và Tổng"
    Có thể hiểu rằng, "Hợp" sẽ gộp các đỉnh và cạnh "cùng tên" trong hai đồ thị lại với nhau, còn "Tổng" thì không.

## Các tập đỉnh / tập cạnh đặc biệt

### Tập thống trị

Đối với đồ thị vô hướng $G=(V, E)$, nếu $V'\subseteq V$ và $\forall v\in(V\setminus V')$ tồn tại cạnh $(u, v)\in E$ thỏa mãn $u\in V'$, thì $V'$ là một **tập thống trị (dominating set)** của đồ thị $G$.

Kích thước của tập thống trị nhỏ nhất của đồ thị vô hướng $G$ ký hiệu là $\gamma(G)$. Tìm tập thống trị nhỏ nhất của một đồ thị là bài toán [NP-khó](../misc/cc-basic.md#np-hard).

Đối với đồ thị có hướng $G=(V, E)$, nếu $V'\subseteq V$ và $\forall v\in(V\setminus V')$ tồn tại cạnh $(u, v)\in E$ thỏa mãn $u\in V'$, thì $V'$ là một **tập thống trị ra (out-dominating set)** của đồ thị $G$. Tương tự, có thể định nghĩa **tập thống trị vào (in-dominating set)** của đồ thị có hướng.

Kích thước của tập thống trị ra nhỏ nhất của đồ thị có hướng $G$ ký hiệu là $\gamma^+(G)$, kích thước của tập thống trị vào nhỏ nhất ký hiệu là $\gamma^-(G)$.

### Tập thống trị cạnh

Đối với đồ thị $G=(V, E)$, nếu $E'\subseteq E$ và $\forall e\in(E\setminus E')$ tồn tại cạnh trong $E'$ có điểm chung với nó, ta gọi $E'$ là một **tập thống trị cạnh (edge dominating set)** của đồ thị $G$.

Tìm tập thống trị cạnh nhỏ nhất của một đồ thị là bài toán [NP-khó](../misc/cc-basic.md#np-hard).

### Tập độc lập

Đối với đồ thị $G=(V, E)$, nếu $V'\subseteq V$ và hai đỉnh bất kỳ trong $V'$ đều không kề nhau, thì $V'$ là một **tập độc lập (independent set)** của đồ thị $G$.

Kích thước của tập độc lập lớn nhất của đồ thị $G$ ký hiệu là $\alpha(G)$. Tìm tập độc lập lớn nhất của một đồ thị là bài toán [NP-khó](../misc/cc-basic.md#np-hard).

### Cặp ghép

Đối với đồ thị $G=(V, E)$, nếu $E'\subseteq E$ và hai cạnh khác nhau bất kỳ trong $E'$ đều không có đầu mút chung, đồng thời không có cạnh nào trong $E'$ là khuyên, thì $E'$ là một **cặp ghép (matching)** của đồ thị $G$, cũng có thể gọi là **tập cạnh độc lập (independent edge set)**. Nếu một đỉnh là đầu mút của một cạnh nào đó trong cặp ghép, ta gọi đỉnh đó là **đã được ghép (matched) / bão hòa (saturated)**, ngược lại gọi đỉnh đó là **chưa được ghép (unmatched)**.

Cặp ghép có số cạnh nhiều nhất được gọi là **cặp ghép cực đại (maximum-cardinality matching)** của đồ thị. Kích thước cặp ghép cực đại của đồ thị $G$ ký hiệu là $\nu(G)$.

Nếu cạnh có trọng số, thì cặp ghép có tổng trọng số lớn nhất được gọi là **cặp ghép trọng số lớn nhất (maximum-weight matching)** của đồ thị.

Nếu một cặp ghép sau khi thêm bất kỳ cạnh nào vào đều không còn là cặp ghép nữa, thì cặp ghép đó là một **cặp ghép tối đại (maximal matching)**. Cặp ghép tối đại lớn nhất chính là cặp ghép cực đại, mọi cặp ghép cực đại đều là cặp ghép tối đại. Cặp ghép tối đại chắc chắn là tập thống trị cạnh, nhưng tập thống trị cạnh chưa chắc là cặp ghép. Cặp ghép tối đại nhỏ nhất và tập thống trị cạnh nhỏ nhất có kích thước bằng nhau, nhưng tập thống trị cạnh nhỏ nhất chưa chắc là cặp ghép. Tìm cặp ghép tối đại nhỏ nhất là bài toán NP-khó.

Nếu trong một cặp ghép mọi đỉnh đều đã được ghép, thì cặp ghép đó là một **cặp ghép hoàn hảo (perfect matching)**. Nếu trong một cặp ghép chỉ có một đỉnh chưa được ghép, thì cặp ghép đó là một **cặp ghép gần hoàn hảo (near-perfect matching)**.

Đếm số lượng cặp ghép hoặc cặp ghép hoàn hảo của một đồ thị thông thường hoặc đồ thị hai phía đều là bài toán [#P-đầy đủ](../misc/cc-basic.md#p_1).

Đối với một cặp ghép $M$, nếu một đường đi bắt đầu từ đỉnh chưa được ghép, cứ hai cạnh liên tiếp thì một cạnh nằm trong cặp ghép và cạnh kia không nằm trong cặp ghép, thì đường đi đó được gọi là **đường đi xen kẽ (alternating path)**; một đường đi xen kẽ kết thúc tại một đỉnh chưa được ghép được gọi là **đường tăng (augmenting path)**.

**Định lý Tutte**: Đồ thị vô hướng $G$ bậc $n$ có cặp ghép hoàn hảo khi và chỉ khi với mọi $V' \subset V(G)$, $p_{\text{odd}}(G-V')\leq |V'|$, trong đó $p_{\text{odd}}$ biểu thị số thành phần liên thông có bậc lẻ.

**Định lý Tutte (Hệ quả)**: Mọi đồ thị $3$-chính quy không có cầu đều có cặp ghép hoàn hảo.

### Tập phủ đỉnh

Đối với đồ thị $G=(V, E)$, nếu $V'\subseteq V$ và $\forall e\in E$ thỏa mãn ít nhất một đầu mút của $e$ nằm trong $V'$, ta gọi $V'$ là một **tập phủ đỉnh (vertex cover)** của đồ thị $G$.

Trong đồ thị không có đỉnh cô lập, tập phủ đỉnh chắc chắn là tập thống trị, nhưng tập phủ đỉnh tối tiểu chưa chắc là tập thống trị tối tiểu.

Điều kiện cần và đủ để một tập đỉnh là tập phủ đỉnh là phần bù của nó là tập độc lập, do đó phần bù của tập phủ đỉnh nhỏ nhất là tập độc lập lớn nhất. Tìm tập phủ đỉnh nhỏ nhất của một đồ thị là bài toán [NP-khó](../misc/cc-basic.md#np-hard).

Kích thước của bất kỳ cặp ghép nào của một đồ thị đều không vượt quá kích thước của bất kỳ tập phủ đỉnh nào của nó. Cặp ghép cực đại và tập phủ đỉnh nhỏ nhất của đồ thị hai phía đầy đủ $K_{n, m}$ đều có kích thước bằng $\min(n, m)$.

### Tập phủ cạnh

Đối với đồ thị $G=(V, E)$, nếu $E'\subseteq E$ và $\forall v\in V$ thỏa mãn $v$ kề với ít nhất một cạnh trong $E'$, ta gọi $E'$ là một **tập phủ cạnh (edge cover)** của đồ thị $G$.

Kích thước của tập phủ cạnh nhỏ nhất ký hiệu là $\rho(G)$, có thể tìm được bằng cách mở rộng tham lam từ cặp ghép cực đại: đối với tất cả các đỉnh chưa được ghép, thêm một cạnh kề với nó vào cặp ghép cực đại, ta sẽ thu được một tập phủ cạnh nhỏ nhất.

Cặp ghép cực đại cũng có thể tìm được từ tập phủ cạnh nhỏ nhất: đối với mỗi cặp cạnh có đỉnh chung trong tập phủ cạnh nhỏ nhất, xóa đi một cạnh trong số đó.

Tổng kích thước tập phủ cạnh nhỏ nhất và kích thước cặp ghép cực đại của một đồ thị bằng số đỉnh của đồ thị, tức là $\rho(G)+\nu(G)=|V(G)|$.

Kích thước cặp ghép cực đại của một đồ thị không vượt quá kích thước tập phủ cạnh nhỏ nhất, tức là $\nu(G)\le\rho(G)$. Đặc biệt, cặp ghép hoàn hảo chắc chắn là một tập phủ cạnh nhỏ nhất, đây cũng là trường hợp duy nhất xảy ra dấu bằng ở bất đẳng thức trên.

Kích thước của bất kỳ tập độc lập nào của một đồ thị đều không vượt quá kích thước của bất kỳ tập phủ cạnh nào của nó. Tập độc lập lớn nhất và tập phủ cạnh nhỏ nhất của đồ thị hai phía đầy đủ $K_{n, m}$ đều có kích thước bằng $\max(n, m)$.

### Đoàn

Đối với đồ thị $G=(V, E)$, nếu $V'\subseteq V$ và hai đỉnh khác nhau bất kỳ trong $V'$ đều kề nhau, thì $V'$ là một **đoàn (clique)** của đồ thị $G$. Đồ thị con cảm sinh của đoàn là đồ thị đầy đủ.

Nếu một đoàn sau khi thêm bất kỳ đỉnh nào vào đều không còn là đoàn nữa, thì đoàn đó là một **đoàn tối đại (maximal clique)**.

Kích thước của đoàn lớn nhất của một đồ thị ký hiệu là $\omega(G)$; kích thước đoàn lớn nhất bằng kích thước tập độc lập lớn nhất của đồ thị bù của nó, tức là $\omega(G)=\alpha(\bar{G})$. Tìm đoàn lớn nhất của một đồ thị là bài toán [NP-khó](../misc/cc-basic.md#np-hard).

## Tài liệu tham khảo

[OI 中转站 - 图论概念梳理](https://yhx-12243.github.io/OI-transit/memos/14.html)

[Wikipedia](https://en.wikipedia.org/wiki/Glossary_of_graph_theory_terms) (và các mục từ tương ứng của các khái niệm liên quan)

离散数学（修订版），田文成 周禄新 编著，天津文学出版社，P184-187

戴一奇，胡冠章，陈卫．图论与代数结构 \[M]. 北京：清华大学出版社，1995.

[^ref1]: Thao tác này còn gọi là làm mịn (subdivision).
