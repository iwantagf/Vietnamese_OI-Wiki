author: Ir1d, greyqz, yjl9903, partychicken, ChungZH, qq1010903229, Marcythm, Acfboy, shenshuaijie, Craneplayz

## Giới thiệu

DFS là viết tắt của [Depth First Search](https://en.wikipedia.org/wiki/Depth-first_search) (Tìm kiếm theo chiều sâu), là một thuật toán dùng để duyệt hoặc tìm kiếm trên cây hoặc đồ thị. "Ưu tiên chiều sâu" có nghĩa là mỗi bước đều cố gắng đi tới các đỉnh sâu hơn.

Thuật toán này thường được giảng dạy song song với BFS, nhưng ngoại trừ việc cả hai đều có thể duyệt các thành phần liên thông của đồ thị, công dụng của chúng hoàn toàn khác nhau và rất hiếm trường hợp có thể dùng lẫn lộn hai thuật toán.

DFS thường được dùng để chỉ phép tìm kiếm được cài đặt bằng hàm đệ quy, nhưng thực tế hai khái niệm này không giống nhau. Về tư tưởng tìm kiếm loại đó, vui lòng tham khảo [DFS (Tìm kiếm)](../search/dfs.md).

## Quy trình

Đặc trưng nổi bật nhất của DFS nằm ở việc **tự gọi đệ quy chính nó**. Đồng thời tương tự như BFS, DFS sẽ đánh dấu các đỉnh đã thăm, bỏ qua những đỉnh đã được đánh dấu khi duyệt đồ thị, nhằm đảm bảo **mỗi đỉnh chỉ được thăm đúng một lần**. Bất kỳ hàm nào thỏa mãn hai quy tắc trên đều là DFS theo nghĩa rộng.

Cụ thể, cấu trúc tổng quát của DFS như sau:

    DFS(v) // v có thể là một đỉnh trong đồ thị, hoặc một khái niệm trừu tượng như trạng thái DP, v.v.
      Đánh dấu đã thăm v
      for u in các đỉnh kề của v
        if u chưa được đánh dấu đã thăm then
          DFS(u)
        end
      end
    end

Đoạn mã trên chỉ bao gồm cấu trúc chính yếu bắt buộc của DFS. Trong ứng dụng thực tế, người ta thường mở rộng dựa trên cấu trúc này, tận dụng các tính chất của DFS để thực hiện những thao tác khác.

## Tính chất

Độ phức tạp thời gian thông thường của thuật toán là $O(n+m)$ và độ phức tạp không gian là $O(n)$, trong đó $n$ là số đỉnh và $m$ là số cạnh. Lưu ý rằng độ phức tạp không gian đã bao gồm không gian ngăn xếp (stack), với độ phức tạp là $O(n)$. Độ phức tạp thời gian này chỉ đạt được với điều kiện duyệt một cạnh mất trung bình $O(1)$, chẳng hạn khi lưu đồ thị bằng Forward Star hoặc danh sách kề; nếu dùng ma trận kề thì chưa chắc đạt được độ phức tạp này.

> Lưu ý: Hiện nay phần lớn các kỳ thi lập trình thuật toán (bao gồm NOIP, hầu hết các kỳ thi chọn đội tuyển cấp tỉnh và các giải đấu do CCF tổ chức) đều hỗ trợ **không gian ngăn xếp không giới hạn**, tức là bộ nhớ stack không bị giới hạn riêng, nhưng tổng bộ nhớ vẫn chịu giới hạn theo đề bài. Tuy nhiên, đa số hệ điều hành sẽ đặt giới hạn riêng cho không gian stack, do đó khi debug trên máy cá nhân cần một số cách để gỡ bỏ giới hạn stack.
>
> -   Trên Windows, cách thông thường là thêm `-Wl,--stack=1000000000` vào **tùy chọn biên dịch**, nghĩa là đặt giới hạn không gian stack thành 1000000000 byte.
> -   Trên Linux, cách thông thường là chạy lệnh `ulimit -s unlimited` **trong terminal** trước khi chạy chương trình, nghĩa là không giới hạn không gian stack. Mỗi terminal chỉ cần chạy một lần và có hiệu lực cho mọi lần chạy chương trình sau đó.

## Cài đặt

### Cài đặt bằng Stack

DFS có thể được cài đặt bằng cách sử dụng [Ngăn xếp (Stack)](../ds/stack.md) làm nơi lưu trữ tạm thời các đỉnh trong quá trình duyệt; điều này tạo nên sự tương ứng chặt chẽ với BFS cài đặt bằng [Hàng đợi (Queue)](../ds/queue.md).

=== "C++"
    ```cpp
    vector<vector<int>> adj;  // Danh sách kề
    vector<bool> vis;         // Ghi nhận đỉnh đã được duyệt hay chưa
    
    void dfs(int s) {
      stack<int> st;
      st.push(s);
      vis[s] = true;
    
      while (!st.empty()) {
        int u = st.top();
        st.pop();
    
        for (int v : adj[u]) {
          if (!vis[v]) {
            vis[v] = true;  // Đảm bảo không có phần tử trùng lặp trong stack
            st.push(v);
          }
        }
      }
    }
    ```

=== "Python"
    ```python
    # adj : List[List[int]] Danh sách kề
    # vis : List[bool] Ghi nhận đỉnh đã được duyệt hay chưa
    
    
    def dfs(s: int) -> None:
        stack = [s]  # Dùng list để mô phỏng stack, đưa đỉnh xuất phát vào stack
        vis[s] = True  # Đỉnh xuất phát được duyệt
    
        while stack:  # Tiếp tục thực hiện khi stack khác rỗng
            u = (
                stack.pop()
            )  # Lấy ra và xóa phần tử cuối cùng (đỉnh stack), có thể hiểu là đi tới đỉnh u
    
            for v in adj[u]:  # Với mỗi đỉnh v kề với u
                if not vis[v]:  # Nếu v chưa từng được đi qua trước đó
                    vis[v] = True  # Đảm bảo không có phần tử trùng lặp trong stack
                    stack.append(v)  # Đưa v vào stack
    ```

### Cài đặt bằng đệ quy

Thứ tự tính toán khi hàm gọi đệ quy giống hệt thứ tự thêm và xóa phần tử của ngăn xếp, vì vậy vùng địa chỉ ảo mà các lời gọi hàm chiếm giữ được gọi là ngăn xếp lời gọi hàm (Call Stack), và DFS có thể được cài đặt bằng đệ quy.

Sử dụng [Danh sách kề (Adjacency List)](./save.md#danh-sách-kề) để lưu trữ đồ thị:

=== "C++"
    ```cpp
    vector<vector<int>> adj;  // Danh sách kề
    vector<bool> vis;         // Ghi nhận đỉnh đã được duyệt hay chưa
    
    void dfs(const int u) {
      vis[u] = true;
      for (int v : adj[u])
        if (!vis[v]) dfs(v);
    }
    ```

=== "Python"
    ```python
    # adj : List[List[int]] Danh sách kề
    # vis : List[bool] Ghi nhận đỉnh đã được duyệt hay chưa
    
    
    def dfs(u: int) -> None:
        vis[u] = True
        for v in adj[u]:
            if not vis[v]:
                dfs(v)
    ```

Lấy [Linked Forward Star](./save.md#forward-star-liên-kết) làm ví dụ:

=== "C++"
    ```cpp
    void dfs(int u) {
      vis[u] = 1;
      for (int i = head[u]; i; i = e[i].x) {
        if (!vis[e[i].t]) {
          dfs(e[i].t);
        }
      }
    }
    ```

=== "Java"
    ```Java
    public void dfs(int u) {
        vis[u] = true;
        for (int i = head[u]; i != 0; i = e[i].x) {
            if (!vis[e[i].t]) {
                dfs(e[i].t);
            }
        }
    }
    ```

=== "Python"
    ```python
    def dfs(u):
        vis[u] = True
        i = head[u]
        while i:
            if vis[e[i].t] == False:
                dfs(e[i].t)
            i = e[i].x
    ```

### Thứ tự DFS (DFS Sequence)

Thứ tự DFS là dãy chỉ số các đỉnh được thăm trong quá trình gọi DFS.

Ta nhận thấy mỗi cây con đều tương ứng với một đoạn liên tiếp (một khoảng) trong dãy thứ tự DFS.

### Dãy ngoặc (Bracket Sequence)

Khi DFS đi vào một đỉnh thì ghi lại một dấu ngoặc mở `(`, khi thoát khỏi đỉnh đó thì ghi lại một dấu ngoặc đóng `)`.

Mỗi đỉnh sẽ xuất hiện hai lần. Độ sâu của hai đỉnh liền kề nhau chênh lệch 1.

### DFS trên đồ thị tổng quát

Đối với đồ thị không liên thông, chỉ có thể thăm được thành phần liên thông chứa đỉnh xuất phát.

Đối với đồ thị liên thông, thứ tự DFS thường không duy nhất.

Lưu ý: Thứ tự DFS của cây cũng không duy nhất.

Trong quá trình DFS, nếu ghi lại mỗi đỉnh được thăm từ đỉnh nào tới, cấu trúc cây thu được gọi là cây DFS. Cây DFS là một cây khung của đồ thị ban đầu.

[Cây DFS](./scc.md#cây-khung-dfs) có nhiều tính chất, ví dụ như có thể dùng để tìm [Thành phần liên thông mạnh (SCC)](./scc.md).
