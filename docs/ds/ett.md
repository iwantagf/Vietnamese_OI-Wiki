author: Backl1ght

Euler Tour Tree (Cây hành trình Euler, sau đây gọi tắt là ETT) là một cấu trúc dữ liệu có thể giải quyết các bài toán **cây động**. ETT chuyển đổi các thao tác trên cây động thành các thao tác trên đoạn của dãy DFS tương ứng, sau đó dùng các cấu trúc dữ liệu khác để duy trì. Ví dụ, ETT chuyển thao tác thêm cạnh trên cây động thành nhiều thao tác tách dãy và gộp dãy; nếu có thể duy trì được thao tác tách dãy và gộp dãy thì cũng có thể duy trì được thao tác thêm cạnh trên cây động.

LCT cũng là một cấu trúc dữ liệu có thể giải quyết bài toán cây động; so với ETT thì LCT phổ biến hơn. Thực tế, LCT phù hợp hơn để duy trì thông tin trên đường đi (chuỗi) của cây, còn ETT phù hợp hơn để duy trì thông tin của **cây con**. Ví dụ, ETT có thể duy trì giá trị nhỏ nhất trong cây con còn LCT thì không thể.

ETT có thể được duy trì bằng bất kỳ cấu trúc dữ liệu nào hỗ trợ các thao tác trên đoạn của dãy tương ứng và có độ phức tạp đáp ứng yêu cầu. Thông thường người ta sử dụng các cây tìm kiếm nhị phân cân bằng như Splay, Treap để duy trì dãy; độ phức tạp duy trì các thao tác trên đoạn của các cấu trúc dữ liệu này đều là $O(\log n)$, nhờ đó cũng có thể duy trì các thao tác của cây động trong thời gian $O(\log n)$. Nếu sử dụng cây tìm kiếm cân bằng nhiều nhánh chẳng hạn như cây B (B-tree) để duy trì các thao tác trên đoạn, ta còn có thể đạt được độ phức tạp tốt hơn nữa.

ETT có thể được hiểu như một tư tưởng: duy trì một dãy tương ứng 1-1 với cây ban đầu, qua đó duy trì cây ban đầu. Bài viết này giới thiệu một số cách cài đặt khả thi và ứng dụng của tư tưởng này.

## Biểu diễn chu trình Euler của cây

Nếu xem một cạnh của cây như hai cạnh có hướng, ta có thể biểu diễn một cây thành một chu trình Euler của đồ thị có hướng, gọi là biểu diễn chu trình Euler của cây (Euler tour representation, ETR).

Dãy cần duy trì ở phần sau thực chất là một biến thể của ETR, trong đó các đỉnh của cây được xem như các khuyên (self-loop) và cũng được thêm vào ETR; tuy nhiên vì trong bài báo gốc tác giả không đặt tên mới cho nó nên ta vẫn gọi nó là ETR.

Có thể thu được biểu diễn chu trình Euler của cây $T$ thông qua thuật toán sau:

$$
\begin{array}{ll}
1 & \textbf{Input. } \text{A rooted tree }T\\
2 & \textbf{Output. } \text{The dfs sequence of rooted tree }T\\
3 & \operatorname{ET}(u)\\
4 & \qquad \text{visit vertex }u\\
5 & \qquad \text{for all children } v \text{ of } u\\
6 & \qquad \qquad \text{visit directed edge } u \to v\\
7 & \qquad \qquad \operatorname{ET}(v)\\
8 & \qquad \qquad \text{visit directed edge } v \to u\\
\end{array}
$$

Biểu diễn chu trình Euler $\operatorname{ETR}(T)$ của cây $T$ ban đầu rỗng; trong quá trình DFS, mỗi khi thăm một đỉnh hoặc một cạnh có hướng thì thêm nó vào cuối $\operatorname{ETR}(T)$, như vậy sẽ thu được $\operatorname{ETR}(T)$.

Nếu $T$ gồm $n$ đỉnh, thì trong đó có $2n - 2$ cạnh có hướng, và trong quá trình DFS mỗi đỉnh và mỗi cạnh có hướng đều được thăm đúng một lần, nên độ dài của $\operatorname{ETR}(T)$ là $3n - 2$.

Khi xem đỉnh $u$ như một khuyên, $\operatorname{ETR}(T)$ có thể được xem như một chu trình Euler trong đồ thị có hướng. Ta có thể cắt đứt tại một vị trí nào đó trên chu trình Euler, xem nó như một dây xích gồm các cạnh nối tiếp đầu-đuôi; cũng có thể dán lại dây xích đó tại chỗ bị cắt để biến thành chu trình Euler trở lại; hoặc thông qua việc thêm một số cạnh mới để ghép hai dây xích như vậy thành một chu trình Euler mới.

Trong phần sau, nếu không nói gì thêm thì mặc định dãy được duy trì là biểu diễn chu trình Euler của cây.

## Các thao tác cơ bản của ETT

3 thao tác dưới đây được coi là các thao tác cơ bản của ETT, đều có thể chuyển đổi thành số lượng hằng số lần thao tác trên dãy, nên độ phức tạp của 3 thao tác này cùng bậc với thao tác trên dãy.

Cách được nêu ở đây chỉ là một cài đặt khả thi; miễn sao có thể dùng số lượng hằng số lần thao tác trên dãy để ghép ra được dãy tương ứng sau khi sửa đổi là được.

### MakeRoot(u)

Tức thao tác đổi gốc. Thao tác đổi gốc trong ETT được chuyển thành 1 thao tác tách dãy và 1 thao tác gộp dãy, cũng có thể hiểu là 1 thao tác tịnh tiến đoạn.

Ký hiệu cây chứa đỉnh $u$ là $T$, gốc hiện tại của nó là $r$, nay muốn đổi gốc cây thành $u$. Dãy tương ứng với cây $T$ là $L$; tách $L$ tại $(u, u)$ thành hai dãy $L^1$ và $L^2$, trong đó $L^1$ chứa các phần tử đứng trước $(u, u)$ trong $L$ cùng với $(u, u)$, còn $L^2$ chứa các phần tử còn lại. Khi đó, dãy thu được bằng cách gộp lần lượt $L^2$ và $L^1$ chính là dãy tương ứng với cây sau khi đổi gốc.

Ở đây có thể hiểu là xoay một chu trình Euler: chu trình Euler là một vòng tròn, việc xoay không làm thay đổi cấu trúc của chu trình Euler, tức là không làm thay đổi cấu trúc của cây, chỉ là xoay đỉnh $u$ về vị trí gốc mà thôi.

### Insert(u, v)

Tức thao tác thêm cạnh. Thao tác thêm cạnh trong ETT được chuyển thành 2 thao tác tách dãy và 5 thao tác gộp dãy.

Ký hiệu cây chứa đỉnh $u$ là $T_1$, cây chứa đỉnh $v$ là $T_2$; sau khi thêm cạnh hai cây gộp thành một cây $T$. Dãy tương ứng với cây $T_1$ là $L_1$, dãy tương ứng với cây $T_2$ là $L_2$.

Tách $L_1$ tại $(u, u)$ thành hai dãy $L_1^1$ và $L_1^2$, trong đó $L_1^1$ chứa các phần tử đứng trước $(u, u)$ trong $L_1$ cùng với $(u, u)$, còn $L_1^2$ chứa các phần tử còn lại. Tương tự, tách $L_2$ tại $(v, v)$ thành hai dãy $L_2^1$ và $L_2^2$. Khi đó, gộp lần lượt $L_1^2, L_1^1, [(u, v)], L_2^2, L_2^1, [(v, u)]$ sẽ thu được dãy $L$ tương ứng với cây $T$.

Ở đây có thể hiểu là thực hiện hai lần thao tác đổi gốc, sau đó cắt hai chu trình Euler tại vị trí gốc hiện tại, rồi dùng hai cạnh có hướng mới thêm vào để ghép hai chu trình Euler thành một chu trình Euler mới.

### Delete(u, v)

Tức thao tác xóa cạnh. Thao tác xóa cạnh trong ETT được chuyển thành 4 thao tác tách dãy và 1 thao tác gộp dãy.

Ký hiệu cây chứa cạnh $(u, v)$ và cạnh $(v, u)$ là $T$, dãy tương ứng của nó là $L$. Sau khi xóa cạnh, $T$ tách thành hai cây.

Tách $L$ thành $L_1, [(u, v)], L_2, [(v, u)], L_3$; hai cây hình thành sau khi xóa cạnh có dãy tương ứng lần lượt là $L_2$ và $L_1, L_3$. Lưu ý, trong dãy $L$ có khả năng $[(u, v)]$ xuất hiện sau $[(v, u)]$; khi đó có thể hoán đổi giá trị của $u$ và $v$ trước rồi mới thao tác.

Ở đây có thể hiểu là cắt một chu trình Euler tại hai cạnh có hướng để tạo thành hai dây xích, sau đó hai dây xích tự nối đầu-đuôi với nhau tạo thành hai chu trình Euler mới.

## Cài đặt

Dưới đây lấy Treap không xoay làm ví dụ để giới thiệu cách cài đặt ETT; người đọc cần nắm trước các nội dung liên quan đến việc dùng Treap không xoay để duy trì các thao tác trên đoạn.

`Split` và `Merge` đều là các thao tác cơ bản của Treap không xoay, ở đây không nhắc lại nữa.

### SplitUp2(u)

Giả sử dãy chứa $u$ là $L$; tách $L$ tại $u$ thành hai dãy $L^1$ và $L^2$, trong đó $L^1$ chứa các phần tử đứng trước $u$ trong $L$ cùng với $u$, còn $L^2$ chứa các phần tử còn lại.

Nếu mỗi nút của Treap duy trì thêm nút cha, ta có thể tính vị trí trong dãy của phần tử tương ứng với một nút Treap trong thời gian $O(\log n)$, rồi `Split` theo vị trí để thực hiện chức năng trên.

Cũng có thể tách từ dưới lên trên để thực hiện chức năng trên với hiệu suất cao hơn. Cụ thể, khi nhảy từ nút tương ứng với $u$ lên gốc, dựa vào tính chất của cây tìm kiếm nhị phân có thể xác định mỗi nút nằm trước hay sau $u$ trong $L$, từ đó tính được vị trí của $u$ trong dãy và xác định mỗi nút thuộc về cây nào sau khi tách.

```cpp
/*
 * Bottom up split treap p into 2 treaps a and b.
 *   - a: a treap containing nodes with position less than or equal to p.
 *   - b: a treap containing nodes with position greater than p.
 *
 * In the other word, split sequence containing p into two sequences, the first
 * one contains elements before p and element p, the second one contains
 * elements after p.
 */
static std::pair<Node*, Node*> SplitUp2(Node* p) {
  Node *a = nullptr, *b = nullptr;
  b = p->right_;
  if (b) b->parent_ = nullptr;
  p->right_ = nullptr;

  bool is_p_left_child_of_parent = false;
  bool is_from_left_child = false;
  while (p) {
    Node* parent = p->parent_;

    if (parent) {
      is_p_left_child_of_parent = (parent->left_ == p);
      if (is_p_left_child_of_parent) {
        parent->left_ = nullptr;
      } else {
        parent->right_ = nullptr;
      }
      p->parent_ = nullptr;
    }

    if (!is_from_left_child) {
      a = Merge(p, a);
    } else {
      b = Merge(b, p);
    }

    is_from_left_child = is_p_left_child_of_parent;
    p->Maintain();
    p = parent;
  }

  return {a, b};
}
```

### SplitUp3(u)

Giả sử dãy chứa $u$ là $L$; tách $L$ tại $u$ thành các dãy $L^1$, $u$ và $L^2$, trong đó $L^1$ chứa các phần tử đứng trước $u$ trong $L$, còn $L^2$ chứa các phần tử còn lại.

Chỉ cần sửa đổi một chút dựa trên `SplitUp2` là được.

### MakeRoot(u)

Dễ dàng suy ra dựa trên `SplitUp2` và `Merge`.

```cpp
void MakeRoot(int u) {
  Node* vertex_u = vertices_[u];
  auto [L1, L2] = Treap::SplitUp2(vertex_u);
  Treap::Merge(L2, L1);
}
```

### Insert(u, v)

Dễ dàng suy ra dựa trên `SplitUp2` và `Merge`.

```cpp
void Insert(int u, int v) {
  Node* vertex_u = vertices_[u];
  Node* vertex_v = vertices_[v];

  Node* edge_uv = AllocateNode(u, v);
  Node* edge_vu = AllocateNode(v, u);
  tree_edges_[u][v] = edge_uv;
  tree_edges_[v][u] = edge_vu;

  auto [L11, L12] = Treap::SplitUp2(vertex_u);
  auto [L21, L22] = Treap::SplitUp2(vertex_v);

  Node* L = L12;
  L = Treap::Merge(L, L11);
  L = Treap::Merge(L, edge_uv);
  L = Treap::Merge(L, L22);
  L = Treap::Merge(L, L21);
  L = Treap::Merge(L, edge_vu);
}
```

### Delete(u, v)

Dễ dàng suy ra dựa trên `SplitUp3` và `Merge`.

```cpp
void Delete(int u, int v) {
  Node* edge_uv = tree_edges_[u][v];
  Node* edge_vu = tree_edges_[v][u];
  tree_edges_[u].erase(v);
  tree_edges_[v].erase(u);

  int position_uv = Treap::GetPosition(edge_uv);
  int position_vu = Treap::GetPosition(edge_vu);
  if (position_uv > position_vu) {
    std::swap(edge_uv, edge_vu);
    std::swap(position_uv, position_vu);
  }

  auto [L1, uv, _] = Treap::SplitUp3(edge_uv);
  auto [L2, vu, L3] = Treap::SplitUp3(edge_vu);
  Treap::Merge(L1, L3);

  FreeNode(edge_uv);
  FreeNode(edge_vu);
}
```

## Duy trì tính liên thông

Đỉnh $u$ và đỉnh $v$ liên thông khi và chỉ khi hai đỉnh thuộc cùng một cây $T$, tức là $(u, u)$ và $(v, v)$ cùng thuộc $\operatorname{ETR}(T)$; điều này có thể kiểm tra dựa vào việc gốc của cây Treap chứa nút Treap tương ứng với đỉnh $u$ và đỉnh $v$ có giống nhau hay không.

### Bài tập ví dụ [P2147\[SDOI2008\] Khảo sát hang động](https://www.luogu.com.cn/problem/P2147)

Bài toán mẫu về duy trì tính liên thông.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/ds/code/ett/ett_connectivity.cpp"
    ```

## Duy trì thông tin cây con

Dưới đây lấy số lượng nút trong cây con làm ví dụ để minh họa.

Với mỗi phần tử trong $\operatorname{ETR}(T)$, nếu phần tử này tương ứng với một đỉnh trong cây thì gán trọng số của nó là $1$; nếu phần tử này tương ứng với một cạnh trong cây thì gán trọng số của nó là $0$. Lúc này số lượng nút của cây $T$ có thể xem như tổng trọng số của các phần tử trong $\operatorname{ETR}(T)$, chỉ cần duy trì thêm tổng trọng số của dãy là có thể thực hiện việc duy trì số lượng nút trong cây con. Mà việc duy trì tổng trọng số của dãy là thao tác kinh điển của Treap không xoay.

Tương tự, có thể chuyển các thao tác như tìm giá trị nhỏ nhất trong cây con thành các thao tác kinh điển trên cây cân bằng như tìm giá trị nhỏ nhất trên dãy để duy trì.

### Bài tập ví dụ [LOJ #2230.「BJOI2014」Đại dung hợp](https://loj.ac/p/2230)

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/ds/code/ett/ett_subtree_size.cpp"
    ```

## Duy trì thông tin đường đi trên cây

Một kỹ thuật phổ biến là lợi dụng tính chất của thứ tự ngoặc (bracket sequence) để chuyển thông tin đường đi trên cây thành thông tin trên đoạn, rồi dùng cấu trúc dữ liệu duy trì dãy để duy trì thông tin đường đi trên cây. Tuy nhiên kỹ thuật này yêu cầu thông tin cần duy trì phải thỏa mãn **tính chất có thể trừ được**.

Các thao tác dãy tương ứng với thao tác cây động được giới thiệu ở trên có thể làm dịch chuyển dấu ngoặc đóng ra trước dấu ngoặc mở trong thứ tự ngoặc, do đó khi duy trì các thông tin như tổng trọng số đỉnh trên đường đi cần chú ý thêm: khi thao tác không được làm thay đổi thứ tự trước sau của cặp ngoặc mở-đóng tương ứng, và điều này có thể đòi hỏi phải suy nghĩ lại về thao tác dãy tương ứng với thao tác cây động, thậm chí phải suy nghĩ lại xem nên duy trì loại dãy DFS nào.

Ngoài ra, ETT rất khó duy trì thao tác sửa đổi trên đường đi của cây.

### Bài tập ví dụ [「Khám phá liên sao」](https://hydro.ac/p/bzoj-P3786)

Thao tác cây động trong bài này chỉ có đổi nút cha, có thể xem như xóa cạnh rồi thêm cạnh, nhưng làm vậy có thể làm thay đổi thứ tự trước sau của các dấu ngoặc tương ứng.

Có thể chuyển trọng số đỉnh thành trọng số cạnh, duy trì thứ tự ngoặc của cây; thao tác đổi nút cha chuyển thành tịnh tiến toàn bộ dãy ngoặc tương ứng với cây con ra ngay sau dấu ngoặc mở của nút cha.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/ds/code/ett/ett_1.cpp"
    ```

## Tài liệu tham khảo

-   Dynamic trees as search trees via euler tours, applied to the network simplex algorithm - Robert E. Tarjan
-   Randomized fully dynamic graph algorithms with polylogarithmic time per operation - Henzinger et al.
