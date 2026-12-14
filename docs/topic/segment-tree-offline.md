author: xiezheyuan

Các bài toán kết hợp giữa Segment Tree và truy vấn ngoại tuyến (offline) cũng xuất hiện trong lĩnh vực OI. Kỹ thuật này còn được gọi là Chia để trị trên Segment Tree (Segment Tree Divide and Conquer).

Giả sử bạn cần duy trì một số thông tin; các thông tin này xuất hiện trong một khoảng thời gian nào đó và yêu cầu ở chế độ ngoại tuyến phải trả lời hợp thông tin tại một thời điểm nhất định, khi đó có thể cân nhắc sử dụng kỹ thuật Chia để trị trên Segment Tree.

Trên thực tế, Chia để trị trên Segment Tree thường có các công dụng sau:

1.  Dùng cấu trúc dữ liệu không hỗ trợ xóa nhưng hỗ trợ hoàn tác (rollback) để mô phỏng thao tác xóa. Ví dụ DSU cơ bản không thể hỗ trợ hiệu quả thao tác xóa cạnh.
2.  Tính riêng dữ liệu có các thuộc tính khác nhau. Ví dụ cần tính đáp án của dữ liệu thuộc tất cả các màu ngoại trừ một màu nào đó.

Nếu hiện tại bạn chưa hiểu cũng không sao, cả hai công dụng này chúng tôi đều sẽ trình bày rõ trong các bài tập ví dụ.

## Quy trình

Trước tiên, ta dựng một Segment Tree để quản lý các mốc thời điểm, mỗi nút duy trì một `vector` để lưu các thông tin nằm trong khoảng thời điểm đó.

Việc chèn một thông tin vào Segment Tree tương tự như thao tác cập nhật đoạn trên Segment Tree thông thường.

Sau đó ta xét cách xử lý hợp thông tin ở từng khoảng thời gian. Bắt đầu chia để trị từ nút gốc, duy trì hợp thông tin hiện tại; mỗi khi đi tới một nút thì gộp tất cả thông tin tại nút đó vào. Khi quay lui thì hoàn tác phần đóng góp này. Cuối cùng khi đi tới nút lá, hợp thông tin hiện tại chính là đáp án tương ứng.

Nếu độ phức tạp thời gian của việc thay đổi thông tin là $O(T(n))$, ta có thể dùng một ngăn xếp (stack) để lưu lại các thay đổi, từ đó hoàn tác với độ phức tạp thời gian $O(T(n))$. Lưu ý phép hoàn tác không duy trì độ phức tạp khấu hao (amortized complexity).

Tổng độ phức tạp thời gian của toàn bộ quá trình chia để trị là $O(n\log n(T(n) + M(n)))$, trong đó $O(M(n))$ là độ phức tạp thời gian gộp thông tin, độ phức tạp không gian là $O(n\log n)$.

??? note "Cài đặt"
    ```cpp
    #define ls (i << 1)
    #define rs (i << 1 | 1)
    #define mid ((l + r) >> 1)
    
    vector<Object> tree[N << 2];  // Segment Tree
    
    void update(int ql, int qr, Object obj, int i, int l, int r) {  // Chèn thông tin
      if (ql <= l && r <= qr) {
        tree[i].push_back(obj);
        return;
      }
      if (ql <= mid) update(ql, qr, obj, ls, l, mid);
      if (qr > mid) update(ql, qr, obj, rs, mid + 1, r);
    }
    
    stack<Object> sta;  // Ngăn xếp dùng để hoàn tác
    Object now;         // Hợp thông tin hiện tại
    Object ans[N];      // Đáp án
    
    void solve(int i, int l, int r) {
      auto lvl = sta.size();  // Ghi lại vị trí cần hoàn tác về
      for (Object x : tree[i]) sta.push(now), now = Merge(now, x);  // Gộp thông tin
      if (l == r)
        ans[l] = now;  // Ghi lại đáp án tại thời điểm l
      else
        solve(ls, l, mid), solve(rs, mid + 1, r);  // Chia để trị
      while (sta.size() != lvl) {                  // Hoàn tác thông tin
        now = sta.top();
        sta.pop();
      }
    }
    ```

## Bài tập ví dụ

???+ note "[luogu P5787 Đồ thị hai phía /【Mẫu】Chia để trị trên Segment Tree](https://www.luogu.com.cn/problem/P5787)"
    Bạn cần duy trì một đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh. Cạnh thứ $i$ là $(x_i,y_i)$, xuất hiện trong khoảng thời gian $[l_i,r_i)$ và biến mất ở các thời điểm còn lại.
    
    Với mỗi thời điểm, nếu đồ thị lúc đó là đồ thị hai phía (bipartite graph), xuất `Yes`, ngược lại xuất `No`.
    
    ??? note "Ý tưởng giải"
        Sử dụng DSU phân loại (hoặc DSU lưu tính chẵn lẻ) để kiểm tra một đồ thị có phải là đồ thị hai phía hay không, sau đó có thể áp dụng Chia để trị trên Segment Tree.
        
        Lưu ý rằng DSU có thể hoàn tác (rollback) không được nén đường đi, chỉ được hợp nhất theo hạng.
    
    ??? note "Mã tham khảo"
        ```cpp
        --8<-- "docs/topic/code/segment-tree-offline/segment-tree-offline_1.cpp"
        ```

???+ note "Giới hạn màu sắc (restriction)"
    Cho một đồ thị vô hướng gồm $n$ đỉnh và $m$ cạnh, có $k$ màu được đánh số $0\sim k-1$, mỗi cạnh có một màu.
    
    Với mỗi màu, hãy xác định xem nếu xóa tất cả các cạnh có màu đó thì đồ thị thu được có liên thông không? Có phải là một cây không?
    
    Xuất ra số lượng màu mà sau khi xóa đồ thị vẫn liên thông và số lượng màu mà sau khi xóa đồ thị là một cây.
    
    ??? note "Ý tưởng giải"
        Với mỗi màu, tạo một mốc thời điểm sao cho tại thời điểm này không có các cạnh màu đó, còn các cạnh khác đều có. Dùng DSU để duy trì là được.
    
    ??? note "Mã tham khảo"
        ```cpp
        --8<-- "docs/topic/code/segment-tree-offline/segment-tree-offline_2.cpp"
        ```

???+ note "[luogu P4219 \[BJOI2014\] Đại dung hợp](https://www.luogu.com.cn/problem/P4219)"
    Cần duy trì một rừng gồm $n$ đỉnh, ban đầu là các đỉnh rời rạc.
    
    Có $q$ thao tác, hỗ trợ:
    
    -   `A x y`: Nối cạnh $(x,y)$.
    -   `Q x y`: Xuất ra số lượng đường đi đi qua cạnh $(x,y)$.
    
    Cho phép xử lý ngoại tuyến (offline).
    
    ??? note "Ý tưởng giải"
        Vì cho phép xử lý ngoại tuyến, có thể nghĩ tới Chia để trị trên Segment Tree.
        
        Sau đó xét cách hỗ trợ thao tác `Q`. Nếu không tồn tại cạnh $(x,y)$, đáp án chính là kích thước thành phần liên thông chứa $x$ nhân với kích thước thành phần liên thông chứa $y$. Có thể duy trì bằng DSU.
        
        Do đó bạn có thể tách `Q` thành ba thời điểm $k-1,k,k+1$. Trong đó $k-1$ là thời điểm kết thúc của cạnh này, $k+1$ là thời điểm bắt đầu của cạnh này. Như vậy tại thời điểm $k$ sẽ không có cạnh này, vừa khớp để trả lời truy vấn.
    
    ??? note "Mã tham khảo"
        ```cpp
        --8<-- "docs/topic/code/segment-tree-offline/segment-tree-offline_3.cpp"
        ```

???+ note "[luogu P2056 \[ZJOI2007\] Trốn tìm](https://www.luogu.com.cn/problem/P2056)"
    Cho một cây gồm $n$ đỉnh, mỗi đỉnh có hai màu đen hoặc trắng. Ban đầu mọi đỉnh đều màu đen. Có $q$ thao tác, hỗ trợ:
    
    -   `C x`: Đảo ngược màu của đỉnh thứ $x$.
    -   `G`: Hỏi khoảng cách xa nhất giữa hai đỉnh màu đen trên cây. Đặc biệt, nếu không tồn tại đỉnh màu đen, xuất $-1$.
    
    Cho phép xử lý ngoại tuyến (offline).
    
    ??? note "Ý tưởng giải"
        Trước tiên xét cách duy trì đường kính của một tập đỉnh trên cây, ta có hệ quả sau:
        
        > Với một tập hợp $S$ và tập hợp chỉ có một đỉnh $\{P\}$. Nếu đường kính của tập $S$ là $(U,V)$, thì đường kính của tập đỉnh $S\cup\{P\}$ chỉ có thể là $(U,V)$, $(U,P)$ hoặc $(V,P)$.
        
        Quay lại bài toán gốc, ta có thể duy trì tập đỉnh đen và các khoảng thời gian mà mỗi đỉnh thuộc tập đỉnh đen (cụ thể có thể mở một mảng đánh dấu thời điểm gần nhất đỉnh đó vào tập đỉnh đen).
        
        Từ đó tự nhiên nghĩ tới xử lý ngoại tuyến, chèn tất cả các khoảng thời gian vào Segment Tree. Sau đó chia để trị trên Segment Tree, mỗi nút trên Segment Tree sẽ lưu các đỉnh mới thêm vào trong khoảng thời gian hiện tại; với các đỉnh mới thêm vào có thể dùng hệ quả trên để tìm hai đầu mút của đường kính tập đỉnh mới.
        
        Việc hoàn tác rất đơn giản, chỉ cần mở một ngăn xếp lưu lại sự thay đổi của hai đầu mút đường kính là được.
    
    ??? note "Mã tham khảo"
        ```cpp
        --8<-- "docs/topic/code/segment-tree-offline/segment-tree-offline_4.cpp"
        ```

## Bài tập luyện tập

-   [CF601E A Museum Robbery](https://codeforces.com/problemset/problem/601/E) Chia để trị trên Segment Tree + Quy hoạch động cái túi (Knapsack DP).
-   [CF19E Fairy](https://codeforces.com/problemset/problem/19/E) Chia để trị trên Segment Tree + DSU phân loại.
-   [luogu P5227 \[AHOI2013\] Đồ thị liên thông](https://www.luogu.com.cn/problem/P5227) Chia để trị trên Segment Tree + DSU.
-   [luogu P4319 Con đường biến đổi](https://www.luogu.com.cn/problem/P4319) Chia để trị trên Segment Tree + Link-Cut Tree (LCT) duy trì MST.
-   [luogu P3733 \[HAOI2017\] Bát tung bát hoành](https://www.luogu.com.cn/problem/P3733) Chia để trị trên Segment Tree + Cơ sở tuyến tính (Linear Basis).

**Một phần nội dung trang này tham khảo từ bài viết [Deleting from a data structure](https://cp-algorithms.com/data_structures/deleting_in_log_n.html), phát hành theo giấy phép CC-BY-SA 4.0.**
