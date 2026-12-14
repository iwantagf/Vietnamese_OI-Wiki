author: marscheng1

## Định nghĩa

Sắp xếp Topo (Topological sorting) giải quyết bài toán làm thế nào để sắp xếp tất cả các đỉnh của một đồ thị có hướng không chu trình.

Lấy ví dụ về việc xếp lịch học mỗi học kỳ ở đại học, các môn học gồm có: "Lập trình", "Ngôn ngữ thuật toán", "Toán cao cấp", "Toán rời rạc", "Kỹ thuật biên dịch", "Vật lý đại cương", "Cấu trúc dữ liệu", "Hệ cơ sở dữ liệu", v.v. Theo cách xếp lịch trong ví dụ, khi muốn học môn "Cấu trúc dữ liệu", trước hết phải học xong "Toán rời rạc"; sau khi học xong môn này thì mới đủ điều kiện tiên quyết để học "Kỹ thuật biên dịch". Tất nhiên, "Kỹ thuật biên dịch" còn có một môn tiên quyết nữa là "Ngôn ngữ thuật toán". Các môn học này tương ứng với các đỉnh $u$, còn cạnh có hướng $(u,v)$ giữa các đỉnh tương ứng với thứ tự học các môn. Việc phòng đào tạo sắp xếp các môn học sao cho thời khóa biểu thỏa mãn các mối quan hệ logic chính là quá trình sắp xếp Topo.

![topo](images/topo-example-1.svg)

Tuy nhiên, nếu một ngày nào đó giáo viên xếp lịch ngủ gật và nói rằng muốn học Cấu trúc dữ liệu thì phải học Hệ điều hành trước, mà môn tiên quyết của Hệ điều hành lại là Cấu trúc dữ liệu, vậy rốt cuộc nên học môn nào trước (không xét trường hợp học song song)? Ở đây, giữa Cấu trúc dữ liệu và Hệ điều hành đã xuất hiện một chu trình, rõ ràng sinh viên sẽ không thể biết mình cần học môn nào trước và cũng không thể thực hiện sắp xếp Topo. Bởi vì nếu trong đồ thị có hướng tồn tại chu trình, chúng ta sẽ không thể thực hiện sắp xếp Topo.

Do đó, trong một [DAG (Đồ thị có hướng không chu trình)](./dag.md), việc sắp xếp các đỉnh thành một dãy tuyến tính sao cho với mọi cạnh có hướng $(u,v)$ từ đỉnh $u$ đến $v$, $u$ đều đứng trước $v$ gọi là sắp xếp Topo.

Ngoài ra, cho một DAG, nếu có cạnh từ $i$ đến $j$ thì coi như $j$ phụ thuộc vào $i$. Nếu có đường đi từ $i$ đến $j$ ($i$ đi tới được $j$) thì gọi $j$ phụ thuộc gián tiếp vào $i$.

Mục tiêu của sắp xếp Topo là sắp xếp tất cả các đỉnh sao cho đỉnh đứng trước không phụ thuộc vào đỉnh đứng sau.

## Mạng AOV

Trong đời sống hằng ngày, một dự án lớn có thể được xem là tập hợp của nhiều công việc con, giữa các công việc con này tất yếu tồn tại một thứ tự trước sau nhất định, tức là một số công việc con chỉ có thể bắt đầu sau khi một số công việc con khác đã hoàn thành.

Ta dùng đồ thị có hướng để biểu diễn quan hệ trước sau giữa các công việc con, trong đó quan hệ trước sau giữa các công việc con là các cạnh có hướng; đồ thị có hướng như vậy gọi là mạng hoạt động trên đỉnh, tức **Mạng AOV (Activity On Vertex Network)**. Một mạng AOV chắc chắn là một đồ thị có hướng không chu trình, tức không chứa chu trình. Khác với DAG thông thường, các hoạt động của AOV đều được biểu diễn trên các đỉnh. (Hình ví dụ ở trên chính là một mạng AOV).

Trong mạng AOV, đỉnh biểu diễn hoạt động, cung biểu diễn quan hệ ưu tiên giữa các hoạt động. Trong mạng AOV không nên xuất hiện chu trình, như vậy mới có thể tìm được một dãy đỉnh sao cho mọi hoạt động tiền nhiệm của hoạt động tại mỗi đỉnh đều đứng trước đỉnh đó; dãy như vậy gọi là dãy Topo (dãy Topo của một mạng AOV không phải là duy nhất), quá trình xây dựng dãy Topo từ mạng AOV gọi là sắp xếp Topo. Do đó, sắp xếp Topo cũng có thể được hiểu là sắp xếp tất cả các hoạt động trong mạng AOV thành một dãy sao cho mọi hoạt động tiền nhiệm của mỗi hoạt động đều đứng trước hoạt động đó (thứ tự Topo trong một mạng AOV cũng không phải là duy nhất).

-   Hoạt động tiền nhiệm: Hoạt động ở điểm đầu của cạnh có hướng được gọi là hoạt động tiền nhiệm của điểm cuối (chỉ khi tất cả các hoạt động tiền nhiệm của một hoạt động đều hoàn thành thì hoạt động này mới có thể tiến hành).

-   Hoạt động kế nhiệm: Hoạt động ở điểm cuối của cạnh có hướng được gọi là hoạt động kế nhiệm của điểm đầu.

Cách kiểm tra xem mạng AOV có chứa chu trình hay không là xây dựng dãy Topo và xem nó có chứa tất cả các đỉnh hay không.

### Các bước xây dựng thứ tự Topo

1.  Chọn một đỉnh có bậc vào bằng 0 từ đồ thị.
2.  Xuất đỉnh đó ra, xóa đỉnh này cùng toàn bộ các cạnh đi ra từ nó khỏi đồ thị.

Lặp lại hai bước trên cho đến khi tất cả các đỉnh đều được xuất ra (sắp xếp Topo hoàn thành), hoặc trong đồ thị không còn đỉnh nào có bậc vào bằng 0 — lúc này chứng tỏ đồ thị có chu trình, sắp xếp Topo không thể hoàn thành và rơi vào bế tắc (deadlock).

## Đường găng và mạng AOE

Tương ứng với mạng AOV là **Mạng AOE (Activity On Edge Network)**, tức mạng biểu diễn hoạt động trên cạnh. Mạng AOE là một đồ thị có hướng có trọng số không chu trình, trong đó đỉnh biểu diễn sự kiện, trọng số của cung biểu diễn thời gian kéo dài của hoạt động. Thông thường, mạng AOE có thể dùng để ước lượng thời gian hoàn thành của một dự án. Mạng AOE phải không có chu trình, đồng thời tồn tại duy nhất một đỉnh bắt đầu có bậc vào bằng 0 (đỉnh nguồn) và duy nhất một đỉnh kết thúc có bậc ra bằng 0 (đỉnh đích).

![topo](images/topo-example-2.svg)

Một số hoạt động trong mạng AOE có thể thực hiện song song, nên thời gian ngắn nhất để hoàn thành toàn bộ dự án là độ dài đường đi dài nhất từ điểm bắt đầu đến điểm kết thúc (độ dài đường đi ở đây là tổng thời gian kéo dài của các hoạt động trên đường đi, tức tổng trọng số các cung, không phải số lượng cung trên đường đi). Vì một dự án cần hoàn thành tất cả các hoạt động bên trong nó, nên đường đi dài nhất này cũng chính là đường găng (critical path), nó quyết định tổng thời gian hoàn thành dự án.

### Các khái niệm cơ bản liên quan đến mạng AOE

-   Hoạt động: Trong mạng AOE, cung biểu diễn hoạt động. Trọng số của cung biểu diễn thời gian kéo dài của hoạt động; hoạt động bắt đầu sau khi sự kiện tiền nhiệm của nó (tức điểm đầu của cung) được kích hoạt.

-   Sự kiện: Trong mạng AOE, đỉnh biểu diễn sự kiện; sự kiện được kích hoạt sau khi tất cả các hoạt động tiền nhiệm của nó (tức các cung hướng vào đỉnh này) đều hoàn thành.

-   Thời điểm xảy ra sớm nhất của sự kiện (đỉnh) $v_i$: Thời điểm sớm nhất có thể xảy ra của sự kiện này, ký hiệu là $ve(i)$, nó quyết định thời điểm bắt đầu sớm nhất của các hoạt động xuất phát từ đỉnh này; hiển nhiên thời điểm xảy ra sớm nhất của đỉnh nguồn là 0. Vì một sự kiện chỉ xảy ra khi tất cả các hoạt động tiền nhiệm của nó hoàn thành, nên nó bằng giá trị lớn nhất của độ dài đường đi từ điểm bắt đầu đến đỉnh đó, viết dưới dạng công thức truy hồi: $ve(i) = \max\{ve(j) + val^j_i ~\vert~ j \in pre_i\}$, trong đó $val^j_i$ biểu thị trọng số cạnh từ $j$ đến $i$ (tức thời gian kéo dài của hoạt động từ $j$ đến $i$), $pre_i$ biểu thị tập hợp tất cả các sự kiện tiền nhiệm của $i$.

-   Thời điểm xảy ra muộn nhất của sự kiện (đỉnh) $v_i$: Với tiền đề không làm chậm trễ toàn bộ tiến độ dự án, thời điểm muộn nhất có thể chấp nhận được để sự kiện này xảy ra, ký hiệu là $vl(i)$; nó quyết định thời điểm bắt đầu muộn nhất của tất cả các hoạt động kết thúc tại trạng thái này, và bằng giá trị nhỏ nhất của thời điểm bắt đầu muộn nhất của mọi hoạt động kế nhiệm sự kiện đó, tức là $vl(i) = \min\{vl(j) - val^i_j ~\vert~ j \in nxt_i\}$, trong đó $val^i_j$ biểu thị trọng số cạnh từ $i$ đến $j$ (tức thời gian kéo dài của hoạt động từ $i$ đến $j$), $nxt_i$ biểu thị tập hợp tất cả các sự kiện kế nhiệm của $i$.

-   Thời điểm bắt đầu sớm nhất của hoạt động (cung) $(u, v)$: Thời điểm sớm nhất có thể bắt đầu của hoạt động này, ký hiệu là $e(u,v)$; hiển nhiên nó bằng thời điểm xảy ra sớm nhất của sự kiện tiền nhiệm, tức là $e(u,v)=ve(u)$.

-   Thời điểm bắt đầu muộn nhất của hoạt động (cung) $(u, v)$: Với tiền đề không làm chậm trễ toàn bộ tiến độ dự án, thời điểm muộn nhất có thể chấp nhận được để hoạt động bắt đầu, ký hiệu là $l(u,v)$; nó bằng thời điểm xảy ra muộn nhất của sự kiện kế nhiệm trừ đi thời gian kéo dài (trọng số) của hoạt động đó, tức là $l(u,v)=vl(v)-val^u_v$, trong đó $val^u_v$ biểu thị trọng số cạnh từ $u$ đến $v$ (tức thời gian kéo dài của hoạt động từ $u$ đến $v$).

-   Đường găng: Đường đi dài nhất từ đỉnh nguồn đến đỉnh đích trong mạng AOE.

-   Hoạt động găng: Tức các hoạt động nằm trên đường găng, có thời điểm bắt đầu sớm nhất và thời điểm bắt đầu muộn nhất bằng nhau.

### Truy hồi tìm thời điểm xảy ra sớm nhất và muộn nhất

Tính theo thứ tự Topo: thời điểm xảy ra sớm nhất được truy hồi từ trước ra sau, thời điểm xảy ra muộn nhất được truy hồi từ sau ra trước, công thức truy hồi như đã nêu ở mục **Các khái niệm cơ bản liên quan đến mạng AOE**.

## Thuật toán Kahn

### Quy trình

Ở trạng thái ban đầu, tập hợp $S$ chứa tất cả các đỉnh có bậc vào bằng $0$, $L$ là một danh sách rỗng.

Mỗi lần lấy ra một đỉnh $u$ từ $S$ (có thể lấy tùy ý) đưa vào $L$, sau đó xóa toàn bộ các cạnh $(u, v_1), (u, v_2), (u, v_3) \cdots$ của $u$. Đối với cạnh $(u, v)$, nếu sau khi xóa cạnh này mà bậc vào của đỉnh $v$ trở thành $0$, thì đưa $v$ vào $S$.

Lặp lại quá trình trên liên tục cho đến khi tập hợp $S$ rỗng. Kiểm tra xem trong đồ thị còn cạnh nào hay không: nếu còn, đồ thị này chắc chắn có chu trình; ngược lại trả về $L$, thứ tự các đỉnh trong $L$ chính là kết quả dãy Topo vừa dựng được.

Trước hết hãy xem mã giả từ [Wikipedia](https://en.wikipedia.org/wiki/Topological_sorting#Kahn's_algorithm):

???+ note "Cài đặt"
    ```text
    L ← Empty list that will contain the sorted elements
    S ← Set of all nodes with no incoming edges
    while S is not empty do
        remove a node n from S
        insert n into L
        for each node m with an edge e from n to m do
            remove edge e from the graph
            if m has no other incoming edges then
                insert m into S
    if graph has edges then
        return error (graph has at least one cycle)
    else
        return L (a topologically sorted order)
    ```

Cốt lõi của mã nguồn là duy trì một tập hợp các đỉnh có bậc vào bằng 0.

Có thể tham khảo đồ thị sau:

![topo](images/topo-example.svg)

Kết quả sắp xếp đối với nó là: 2 -> 8 -> 0 -> 3 -> 7 -> 1 -> 5 -> 6 -> 9 -> 4 -> 11 -> 10 -> 12

### Độ phức tạp thời gian

Giả sử đồ thị $G = (V, E)$ khi khởi tạo tập hợp $S$ gồm các đỉnh có bậc vào bằng $0$ cần duyệt toàn bộ đồ thị và kiểm tra từng cạnh, do đó có độ phức tạp $O(E+V)$. Sau đó thao tác trên tập hợp này hiển nhiên cũng cần độ phức tạp thời gian $O(E+V)$.

Vì vậy tổng độ phức tạp thời gian là $O(E+V)$.

### Cài đặt

=== "C++"
    ```cpp
    int n, m;
    vector<int> G[MAXN];
    int in[MAXN];  // Lưu bậc vào của mỗi đỉnh
    
    bool toposort() {
      vector<int> L;
      queue<int> S;
      for (int i = 1; i <= n; i++)
        if (in[i] == 0) S.push(i);
      while (!S.empty()) {
        int u = S.front();
        S.pop();
        L.push_back(u);
        for (auto v : G[u]) {
          if (--in[v] == 0) {
            S.push(v);
          }
        }
      }
      if (L.size() == n) {
        for (auto i : L) cout << i << ' ';
        return true;
      }
      return false;
    }
    ```

=== "Python"
    ```python
    from collections import defaultdict, deque
    
    
    def topo_sort(graph):
        lst = []
        in_degree = defaultdict(int)
        for u in graph:
            for v in graph[u]:
                in_degree[v] += 1
    
        s = deque([u for u in graph if in_degree[u] == 0])
        while s:
            u = s.popleft()
            lst.append(u)
            for v in graph.get(u, []):
                in_degree[v] -= 1
                if in_degree[v] == 0:
                    s.append(v)
    
        return None if any(in_degree.values()) else lst
    ```

## Thuật toán DFS

### Cài đặt

=== "C++"
    ```cpp
    using Graph = vector<vector<int>>;  // Danh sách kề
    
    struct TopoSort {
      enum class Status : uint8_t { to_visit, visiting, visited };
    
      const Graph& graph;
      const int n;
      vector<Status> status;
      vector<int> order;
      vector<int>::reverse_iterator it;
    
      TopoSort(const Graph& graph)
          : graph(graph),
            n(graph.size()),
            status(n, Status::to_visit),
            order(n),
            it(order.rbegin()) {}
    
      bool sort() {
        for (int i = 0; i < n; ++i) {
          if (status[i] == Status::to_visit && !dfs(i)) return false;
        }
        return true;
      }
    
      bool dfs(const int u) {
        status[u] = Status::visiting;
        for (const int v : graph[u]) {
          if (status[v] == Status::visiting) return false;
          if (status[v] == Status::to_visit && !dfs(v)) return false;
        }
        status[u] = Status::visited;
        *it++ = u;
        return true;
      }
    };
    ```

=== "Python"
    ```python
    from enum import Enum, auto
    
    
    class Status(Enum):
        to_visit = auto()
        visiting = auto()
        visited = auto()
    
    
    def topo_sort(graph: list[list[int]]) -> list[int] | None:
        n = len(graph)
        status = [Status.to_visit] * n
        order = []
    
        def dfs(u: int) -> bool:
            status[u] = Status.visiting
            for v in graph[u]:
                if status[v] == Status.visiting:
                    return False
                if status[v] == Status.to_visit and not dfs(v):
                    return False
            status[u] = Status.visited
            order.append(u)
            return True
    
        for i in range(n):
            if status[i] == Status.to_visit and not dfs(i):
                return None
    
        return order[::-1]
    ```

Độ phức tạp thời gian: $O(E+V)$ Độ phức tạp không gian: $O(V)$

### Chứng minh tính đúng đắn

Xét một đồ thị, sau khi xóa đi một đỉnh nào đó có bậc vào bằng $0$, nếu đồ thị mới có thể sắp xếp Topo thì đồ thị ban đầu chắc chắn cũng có thể. Ngược lại, nếu đồ thị ban đầu có thể sắp xếp Topo thì sau khi xóa đi cũng vẫn có thể.

### Ứng dụng

Sắp xếp Topo có thể kiểm tra xem trong đồ thị có chu trình hay không, cũng có thể dùng để kiểm tra xem đồ thị có phải là một chuỗi (chain) hay không. Sắp xếp Topo có thể dùng để tìm đường găng trong mạng AOE, ước lượng thời gian ngắn nhất để hoàn thành dự án.

### Tìm thứ tự Topo có thứ tự từ điển lớn nhất / nhỏ nhất

Chỉ cần thay thế hàng đợi (queue) trong thuật toán Kahn bằng hàng đợi ưu tiên (priority queue) cài đặt bằng max-heap / min-heap, khi đó tổng độ phức tạp thời gian là $O(E+V \log{V})$.

## Bài tập

[CF 1385E](https://codeforces.com/problemset/problem/1385/E): Cần xây dựng thông qua sắp xếp Topo.

[Luogu P1347](https://www.luogu.com.cn/problem/P1347): Bài mẫu sắp xếp Topo.

## Tham khảo

1.  Toán rời rạc và ứng dụng (离散数学及其应用). ISBN:9787111555391
2.  [Topological sorting - Wikipedia](https://en.wikipedia.org/wiki/Topological_sorting)
3.  [Bài giảng 9 Cấu trúc dữ liệu (Đồ thị: Sắp xếp Topo, Đường găng, Đường đi ngắn nhất) - Chuyên mục Zhihu](https://zhuanlan.zhihu.com/p/164751109)
