author: Ir1d, greyqz, yjl9903, Anguei, Marcythm, ChungZH, Xeonacid, ylxmf2005

BFS là viết tắt của [Breadth First Search](https://en.wikipedia.org/wiki/Breadth-first_search), tên tiếng Việt là tìm kiếm theo chiều rộng (hay tìm kiếm theo bề rộng).

Đây là một trong những thuật toán tìm kiếm cơ bản và quan trọng nhất trên đồ thị.

Tìm kiếm theo chiều rộng nghĩa là mỗi lần đều cố gắng thăm các đỉnh ở cùng một tầng.
Sau khi đã thăm hết các đỉnh ở tầng hiện tại, mới chuyển sang thăm tầng tiếp theo.

Kết quả của cách làm này là đường đi mà thuật toán BFS tìm được sẽ là đường đi hợp lệ **ngắn nhất** tính từ đỉnh xuất phát. Nói cách khác, đường đi này chứa ít cạnh nhất.

Khi BFS kết thúc, mỗi đỉnh đều được thăm thông qua đường đi ngắn nhất từ đỉnh xuất phát đến đỉnh đó.

Thuật toán có thể được hình dung như ngọn lửa lan truyền trên đồ thị: ban đầu chỉ có đỉnh xuất phát bốc cháy, ở mỗi thời điểm, các đỉnh đang cháy đều lan lửa sang tất cả các đỉnh kề với nó.

## Cài đặt

Các đoạn mã cài đặt C++ và Python dưới đây dựa trên cách lưu trữ đồ thị bằng danh sách kề dạng forward star, chi tiết cài đặt có thể tham khảo trang [Lưu trữ đồ thị](./save.md).

=== "Mã giả"
    ```text
    bfs(s) {
      q = new queue()
      q.push(s), visited[s] = true
      while (!q.empty()) {
        u = q.pop()
        for each edge(u, v) {
          if (!visited[v]) {
            q.push(v)
            visited[v] = true
          }
        }
      }
    }
    ```

=== "C++"
    ```cpp
    void bfs(int u) {
      while (!Q.empty()) Q.pop();
      Q.push(u);
      vis[u] = 1;
      d[u] = 0;
      p[u] = -1;
      while (!Q.empty()) {
        u = Q.front();
        Q.pop();
        for (int i = head[u]; i; i = e[i].nxt) {
          if (!vis[e[i].to]) {
            Q.push(e[i].to);
            vis[e[i].to] = 1;
            d[e[i].to] = d[u] + 1;
            p[e[i].to] = u;
          }
        }
      }
    }
    
    void restore(int x) {
      vector<int> res;
      for (int v = x; v != -1; v = p[v]) {
        res.push_back(v);
      }
      std::reverse(res.begin(), res.end());
      for (int i = 0; i < res.size(); ++i) printf("%d", res[i]);
      puts("");
    }
    ```

=== "Python"
    ```python
    from queue import Queue
    
    
    def bfs(u):
        Q = Queue()
        Q.put(u)
        vis[u] = True
        d[u] = 0
        p[u] = -1
        while Q.qsize() != 0:
            u = Q.get()
            i = head[u]
            while i:
                if vis[e[i].to] == False:
                    Q.put(e[i].to)
                    vis[e[i].to] = True
                    d[e[i].to] = d[u] + 1
                    p[e[i].to] = u
                i = e[i].nxt
    
    
    def restore(x):
        res = []
        v = x
        while v != -1:
            res.append(v)
            v = p[v]
        res.reverse()
        for i in range(0, len(res)):
            print(res[i])
    ```

Cụ thể, ta dùng một hàng đợi Q để lưu các đỉnh cần xử lý, sau đó khai báo một mảng boolean `vis[]` để đánh dấu xem một đỉnh đã được thăm hay chưa.

Ban đầu, ta đặt giá trị `vis` của tất cả các đỉnh bằng 0, biểu thị chưa được thăm; sau đó đưa đỉnh xuất phát s vào hàng đợi Q và đặt `vis[s]` bằng 1.

Sau đó, mỗi lần ta lấy đỉnh u ở đầu hàng đợi Q ra, rồi đánh dấu tất cả các đỉnh v kề với u mà chưa được thăm là đã thăm và đưa vào hàng đợi Q.

Lặp lại cho đến khi hàng đợi Q rỗng, tức là BFS kết thúc.

Trong quá trình BFS, ta cũng có thể ghi nhận thêm một số thông tin bổ sung. Ví dụ trong đoạn mã trên, mảng d dùng để lưu khoảng cách ngắn nhất từ đỉnh xuất phát đến một đỉnh nào đó (số cạnh ít nhất phải đi qua), còn mảng p lưu lại đỉnh trước đó đã đi tới đỉnh hiện tại.

Với mảng d, ta có thể dễ dàng lấy được khoảng cách từ đỉnh xuất phát đến một đỉnh bất kỳ.

Với mảng p, ta có thể dễ dàng khôi phục lại đường đi ngắn nhất từ đỉnh xuất phát đến một đỉnh. Hàm `restore` trong đoạn mã trên sử dụng mảng này để lần lượt in ra các đỉnh mà đường đi ngắn nhất từ đỉnh xuất phát đến đỉnh x đi qua.

Độ phức tạp thời gian: $O(n + m)$

Độ phức tạp không gian: $O(n)$ (mảng `vis` và hàng đợi)

## Danh sách open-closed

Khi cài đặt BFS, về bản chất ta đặt các đỉnh chưa được thăm vào một tập chứa gọi là open, còn các đỉnh đã được thăm vào một tập chứa gọi là closed.

## BFS trên cây / đồ thị

### Thứ tự duyệt BFS

Tương tự thứ tự duyệt DFS, thứ tự duyệt BFS là dãy chỉ số các đỉnh được thăm trong quá trình BFS.

### BFS trên đồ thị tổng quát

Nếu đồ thị ban đầu không liên thông, ta chỉ có thể thăm được các đỉnh có thể đi tới từ đỉnh xuất phát.

Thứ tự duyệt BFS thường cũng không duy nhất.

Tương tự, nếu trong quá trình BFS ta ghi lại mỗi đỉnh được thăm từ đỉnh nào tới, cấu trúc cây thu được gọi là cây BFS.

## Ứng dụng

-   Tìm đường đi ngắn nhất từ đỉnh xuất phát đến tất cả các đỉnh khác trên đồ thị không trọng số.
-   Tìm tất cả các thành phần liên thông trong thời gian $O(n+m)$. (Ta chỉ cần bắt đầu BFS từ mỗi đỉnh chưa được thăm; hiển nhiên mỗi lần BFS sẽ duyệt hết một thành phần liên thông)
-   Nếu coi mỗi hành động trong trò chơi là một cạnh (một phép chuyển trạng thái) trên đồ thị trạng thái, thì BFS có thể dùng để tìm số bước ít nhất cần thiết để đi từ một trạng thái này đến trạng thái khác trong trò chơi.
-   Tìm chu trình nhỏ nhất trong đồ thị có hướng không trọng số. (Bắt đầu BFS từ mỗi đỉnh; khi sắp quay lại đỉnh xuất phát, ta biết đã gặp một chu trình. Chu trình nhỏ nhất của đồ thị là giá trị nhỏ nhất trong các chu trình nhỏ nhất tìm được ở mỗi lần BFS.)
-   Tìm các cạnh nằm trên một đường đi ngắn nhất nào đó giữa $(a, b)$. (Thực hiện BFS lần lượt từ a và b để thu được hai mảng d. Sau đó với mỗi cạnh $(u, v)$, nếu $d_a[u]+1+d_b[v]=d_a[b]$ thì cạnh đó nằm trên một đường đi ngắn nhất)
-   Tìm các đỉnh nằm trên một đường đi ngắn nhất nào đó giữa $(a, b)$. (Thực hiện BFS lần lượt từ a và b để thu được hai mảng d. Sau đó với mỗi đỉnh v, nếu $d_a[v]+d_b[v]=d_a[b]$ thì đỉnh đó nằm trên một đường đi ngắn nhất)
-   Tìm một đường đi ngắn nhất có độ dài chẵn. (Ta cần dựng một đồ thị mới bằng cách tách mỗi đỉnh thành hai đỉnh mới, mỗi cạnh $(u, v)$ của đồ thị ban đầu trở thành $((u, 0), (v, 1))$ và $((u, 1), (v, 0))$. Thực hiện BFS trên đồ thị mới, đường đi ngắn nhất giữa $(s, 0)$ và $(t, 0)$ chính là kết quả cần tìm)
-   Tìm đường đi ngắn nhất trên đồ thị có trọng số cạnh là 0/1, xem phần BFS hàng đợi hai đầu (0-1 BFS) bên dưới.

## BFS hàng đợi hai đầu (0-1 BFS)

Nếu bạn chưa biết về hàng đợi hai đầu `deque`, vui lòng tham khảo [chương liên quan đến deque](../lang/csl/sequence-container.md#deque).

BFS hàng đợi hai đầu còn được gọi là 0-1 BFS.

### Phạm vi áp dụng

Các bài toán đường đi ngắn nhất mà trọng số cạnh có thể có hoặc không có (do BFS áp dụng cho đồ thị có trọng số bằng 1, nên thông thường trọng số là 0 hoặc 1), hoặc có thể quy về dạng trọng số cạnh này.

Ví dụ trong bài toán đi mê cung, bạn có thể tốn 1 đồng xu để đi 5 bước, hoặc không tốn đồng xu nào để đi 1 bước; bài toán này có thể giải bằng 0-1 BFS.

### Cài đặt

Thông thường, ta đưa đỉnh được mở rộng qua cạnh có trọng số 0 vào đầu hàng đợi, còn đỉnh được mở rộng qua cạnh có trọng số 1 vào cuối hàng đợi. Như vậy có thể đảm bảo toàn bộ hàng đợi từ đầu đến cuối có trọng số đơn điệu không giảm giống như BFS thông thường.

Dưới đây là mã giả:

```cpp
while (hàng đợi không rỗng) {
  int u = phần tử đầu hàng đợi;
  xóa phần tử đầu hàng đợi;
  for (duyệt các đỉnh kề của u) {
    cập nhật dữ liệu
    if (...)
      thêm vào đầu hàng đợi;
    else
      thêm vào cuối hàng đợi;
  }
}
```

### Bài tập ví dụ

### [Codeforces 173B](http://codeforces.com/problemset/problem/173/B)

Cho một lưới $n \times m$, có một tia laser bắn từ góc trên bên trái sang phải. Mỗi khi gặp '#', bạn có thể chọn cho tia sáng bắn ra cả bốn hướng hoặc không làm gì cả. Hỏi cần ít nhất bao nhiêu ô '#' bắn ra bốn hướng để tia sáng đi ra khỏi hàng thứ $n$ theo hướng sang phải.

Lời giải chuẩn của bài này không phải 0-1 BFS, nhưng 0-1 BFS vẫn áp dụng được và giúp giảm nhẹ tư duy; trong lúc thi rất nhiều cao thủ đều làm theo cách này.

Cách làm rất đơn giản: đi tiếp theo một hướng không mất chi phí (0), còn bắn ra bốn hướng tốn chi phí (1), sau đó chạy trực tiếp là được.

#### Mã nguồn

```cpp
--8<-- "docs/graph/code/bfs/bfs_1.cpp"
```

## BFS hàng đợi ưu tiên

Hàng đợi ưu tiên tương đương với một đống nhị phân (binary heap); thư viện STL cung cấp [`std::priority_queue`](../lang/csl/container-adapter.md) giúp ta sử dụng hàng đợi ưu tiên một cách thuận tiện.

Trong BFS dựa trên hàng đợi ưu tiên, mỗi lần ta lấy ra đỉnh có chi phí nhỏ nhất ở đầu hàng đợi để tiếp tục tìm kiếm. Dễ dàng chứng minh tư tưởng tham lam này là đúng đắn, bởi phép tìm kiếm mở rộng từ đỉnh này chắc chắn sẽ không cập nhật các đỉnh có chi phí cao hơn ban đầu. Nói cách khác, đối với các đỉnh có chi phí cao hơn còn lại, ta sẽ không cần xét đến việc cập nhật chúng.

Tất nhiên, mỗi đỉnh có thể được đưa vào hàng đợi nhiều lần, chỉ khác là chi phí mỗi lần đưa vào khác nhau. Sau lần đầu tiên lấy đỉnh đó ra khỏi hàng đợi ưu tiên, ta không cần tìm kiếm từ đỉnh đó thêm lần nào nữa mà có thể bỏ qua trực tiếp. Vì vậy, trong BFS hàng đợi ưu tiên, mỗi đỉnh chỉ được xử lý đúng một lần.

So với BFS dùng hàng đợi thông thường, độ phức tạp thời gian tăng thêm một thừa số $\log n$ do phải duy trì hàng đợi ưu tiên. Tuy nhiên, BFS thông thường có thể khiến mỗi đỉnh vào và ra khỏi hàng đợi nhiều lần, làm độ phức tạp thời gian lên tới $O(n^2)$ chứ không phải $O(n)$. Vì vậy BFS hàng đợi ưu tiên thường vẫn nhanh hơn.

Ơ? Nghe sao giống thuật toán [Dijkstra](./shortest-path.md#thuật-toán-dijkstra) tối ưu bằng heap thế nhỉ? Thực tế, Dijkstra tối ưu bằng heap chính là BFS hàng đợi ưu tiên.

## Bài tập

-   [「NOIP2017」Phô mai](https://uoj.ac/problem/332)

BFS hàng đợi hai đầu:

-   [CF1063B. Labyrinth](https://codeforces.com/problemset/problem/1063/B)
-   [CF173B. Chamber of Secrets](https://codeforces.com/problemset/problem/173/B)
-   [「BalticOI 2011 Day1」Bật bóng đèn (Switch the Lamp On)](https://loj.ac/p/2632)

## Tài liệu tham khảo

<https://cp-algorithms.com/graph/breadth-first-search.html>
