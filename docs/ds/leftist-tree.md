author: JiZiQian, llleixx, firefly-zjyjoe

## Cây thiên lệch trái (Leftist Tree) là gì?

**Cây thiên lệch trái (Leftist Tree)**, giống như [**Pairing Heap**](./pairing-heap.md), là một loại **heap có thể hợp nhất (mergeable heap)**, có tính chất của heap và có thể hợp nhất một cách nhanh chóng.

## Định nghĩa và tính chất của cây thiên lệch trái

Đối với một cây nhị phân, ta định nghĩa **nút ngoài (external node)** là nút có số lượng nút con nhỏ hơn hai, và định nghĩa $\mathrm{dist}$ của một nút là số lượng cạnh đi qua đến nút ngoài gần nhất trong cây con của nó cộng thêm một. $\mathrm{dist}$ của nút rỗng là $0$.

???+ note "Lưu ý"
    Trong một số tài liệu, định nghĩa $\mathrm{dist}$ là $\mathrm{dist}$ trong bài viết này trừ đi $1$; cách định nghĩa này giúp lược bỏ một số bước kiểm tra nút rỗng khi viết code, nhưng cần lưu ý phải đặt trước $\mathrm{dist}$ của nút rỗng bằng $-1$. Trong tất cả các đoạn code của bài viết này, định nghĩa về $\mathrm{dist}$ **đều là định nghĩa nút rỗng có $\mathrm{dist}$ bằng $-1$**, xin lưu ý sự khác biệt với định nghĩa $\mathrm{dist}$ trong phần văn bản.

Cây thiên lệch trái là một cây nhị phân, nó không chỉ có tính chất của heap mà còn «thiên lệch trái»: $\mathrm{dist}$ của con trái của mỗi nút đều lớn hơn hoặc bằng $\mathrm{dist}$ của con phải.

Do đó, $\mathrm{dist}$ của mỗi nút trong cây thiên lệch trái đều bằng $\mathrm{dist}$ của con phải cộng thêm một.

Cần lưu ý rằng, $\mathrm{dist}$ không phải là độ sâu, **độ sâu của cây thiên lệch trái không được đảm bảo**, một chuỗi thẳng hướng sang trái cũng thỏa mãn định nghĩa của cây thiên lệch trái.

## Thao tác cốt lõi: Hợp nhất (merge)

Khi hợp nhất hai heap, vì cần thỏa mãn tính chất heap, trước tiên lấy gốc có giá trị nhỏ hơn (để thuận tiện, bài viết này xét min-heap) làm nút gốc của heap sau khi hợp nhất, sau đó giữ nguyên con trái của gốc này làm con trái của heap mới, và đệ quy hợp nhất con phải của nó với heap còn lại để làm con phải của heap mới. Để thỏa mãn tính chất thiên lệch trái, sau khi hợp nhất nếu $\mathrm{dist}$ của con trái nhỏ hơn $\mathrm{dist}$ của con phải, ta hoán đổi hai nút con.

Code tham khảo:

???+ note "Cài đặt"
    ```cpp
    int merge(int x, int y) {
      if (!x || !y) return x | y;  // Nếu một heap rỗng thì trả về heap còn lại
      if (t[x].val > t[y].val) swap(x, y);  // Chọn nút có giá trị nhỏ hơn làm gốc
      t[x].rs = merge(t[x].rs, y);  // Đệ quy hợp nhất con phải với heap còn lại
      if (t[t[x].rs].d > t[t[x].ls].d)
        swap(t[x].ls, t[x].rs);  // Nếu không thỏa mãn tính chất thiên lệch trái thì
                                 // đổi chỗ hai con
      t[x].d = t[t[x].rs].d + 1;  // Cập nhật dist
      return x;
    }
    ```

Do tính chất thiên lệch trái, mỗi tầng đệ quy, $\mathrm{dist}$ của nút gốc của một trong hai heap sẽ giảm đi $1$, mà trong một cây nhị phân có $n$ nút, $\mathrm{dist}$ của gốc không vượt quá $\left\lceil\log (n+1)\right\rceil$, nên độ phức tạp để hợp nhất hai heap có kích thước lần lượt là $n$ và $m$ là $O(\log n+\log m)$.

???+ note "Chứng minh tính chất của $\mathrm{dist}$"
    Một cây nhị phân có $\mathrm{dist}$ của gốc bằng $x$ thì có ít nhất $x-1$ tầng là cây nhị phân đầy đủ, do đó có ít nhất $2^x-1$ nút. Lưu ý rằng tính chất này đúng với mọi cây nhị phân chứ không chỉ riêng cây thiên lệch trái.

Cây thiên lệch trái còn một cách viết khác không cần hoán đổi con trái và con phải: coi con có $\mathrm{dist}$ lớn hơn là con trái, con có $\mathrm{dist}$ nhỏ hơn là con phải:

???+ note "Cài đặt"
    ```cpp
    int& rs(int x) { return t[x].ch[t[t[x].ch[1]].d < t[t[x].ch[0]].d]; }
    
    int merge(int x, int y) {
      if (!x || !y) return x | y;
      if (t[x].val < t[y].val) swap(x, y);
      int& rs_ref = rs(x);
      rs_ref = merge(rs_ref, y);
      t[x].d = t[rs(x)].d + 1;
      return x;
    }
    ```

## Các thao tác khác của cây thiên lệch trái

### Chèn một nút

Một nút đơn lẻ cũng có thể xem như một heap, chỉ cần hợp nhất là được.

### Xóa gốc

Chỉ cần hợp nhất con trái và con phải của gốc.

### Xóa một nút bất kỳ

#### Cách làm

Trước tiên hợp nhất con trái và con phải, sau đó cập nhật $\mathrm{dist}$ từ dưới lên trên, nếu không thỏa mãn tính chất thiên lệch trái thì hoán đổi hai con, khi $\mathrm{dist}$ không cần cập nhật nữa thì kết thúc đệ quy:

???+ note "Cài đặt"
    ```cpp
    int& rs(int x) { return t[x].ch[t[t[x].ch[1]].d < t[t[x].ch[0]].d]; }
    
    // Có pushup rồi, chỉ cần merge trực tiếp hai con trái phải là xóa được nút và
    // giữ nguyên tính chất thiên lệch trái
    int merge(int x, int y) {
      if (!x || !y) return x | y;
      if (t[x].val < t[y].val) swap(x, y);
      int& rs_ref = rs(x);
      rs_ref = merge(rs_ref, y);
      t[rs_ref].fa = x;
      t[x].d = t[rs(x)].d + 1;
      return x;
    }
    
    void pushup(int x) {
      if (!x) return;
      if (t[x].d != t[rs(x)].d + 1) {
        t[x].d = t[rs(x)].d + 1;
        pushup(t[x].fa);
      }
    }
    
    void erase(int x) {
      int y = merge(t[x].ch[0], t[x].ch[1]);
      t[y].fa = t[x].fa;
      if (t[t[x].fa].ch[0] == x)
        t[t[x].fa].ch[0] = y;
      else if (t[t[x].fa].ch[1] == x)
        t[t[x].fa].ch[1] = y;
      pushup(t[y].fa);
    }
    ```

#### Chứng minh độ phức tạp

Trước hết xét quá trình `merge`: mỗi bước đều đưa $x$ hoặc $y$ đi xuống một tầng, tức là trong trường hợp xấu nhất, ta luôn chọn nút phải của cây thiên lệch trái (nút có $\mathrm{dist}$ nhỏ nhất) để đi xuống một tầng, khi đó $\mathrm{dist}$ giảm đi $1$.

Tiếp theo xét quá trình `pushup`: gọi nút đang `pushup` là $x$, cha của nó là $y$, và «$\mathrm{dist}$ ban đầu» của một nút là $\mathrm{dist}$ của nó trước khi `pushup`. Bắt đầu đệ quy từ cha của nút bị xóa, có hai trường hợp:

1.  $x$ là con phải của $y$, khi đó $\mathrm{dist}$ ban đầu của $y$ bằng $\mathrm{dist}$ ban đầu của $x$ cộng một.
2.  $x$ là con trái của $y$, vì $\mathrm{dist}$ của một nút giảm tối đa một, nên chỉ khi $\mathrm{dist}$ ban đầu của con trái và con phải của $y$ bằng nhau (lúc này $\mathrm{dist}$ của con trái giảm một sẽ dẫn đến việc đổi chỗ con trái và con phải) thì mới tiếp tục đệ quy lên trên, do đó $\mathrm{dist}$ ban đầu của $y$ vẫn bằng $\mathrm{dist}$ ban đầu của $x$ cộng một.

Vì vậy, ta thu được kết quả là mỗi khi đệ quy lên một tầng thì $\mathrm{dist}$ ban đầu của $x$ lại tăng thêm một, nên đệ quy tối đa $O(\log n)$ tầng.

### Cộng/trừ một giá trị, nhân với một số dương cho toàn bộ heap

Thực ra mọi thao tác có thể gắn nhãn (lazy tag) và không làm thay đổi thứ tự tương đối đều thực hiện được.

Chỉ cần gắn nhãn tại gốc, khi xóa gốc/hợp nhất heap (truy cập vào các nút con) thì đẩy nhãn xuống dưới:

???+ note "Cài đặt"
    ```cpp
    int merge(int x, int y) {
      if (!x || !y) return x | y;
      if (t[x].val > t[y].val) swap(x, y);
      pushdown(x);
      t[x].rs = merge(t[x].rs, y);
      if (t[t[x].rs].d > t[t[x].ls].d) swap(t[x].ls, t[x].rs);
      t[x].d = t[t[x].rs].d + 1;
      return x;
    }
    
    int pop(int x) {
      pushdown(x);
      return merge(t[x].ls, t[x].rs);
    }
    ```

## Các heap có thể hợp nhất khác

### Heap ngẫu nhiên (Randomized Heap)

???+ note "Cài đặt"
    ```cpp
    int merge(int x, int y) {
      if (!x || !y) return x | y;
      if (t[y].val < t[x].val) swap(x, y);
      if (rand() & 1)  // Chọn ngẫu nhiên có đổi chỗ hai nút con trái phải hay không
        swap(t[x].ls, t[x].rs);
      t[x].ls = merge(t[x].ls, y);
      return x;
    }
    ```

Điểm khác biệt duy nhất của cách cài đặt này là dùng số ngẫu nhiên khi hợp nhất, nhờ đó lược bỏ được việc tính toán liên quan đến $\mathrm{dist}$. Độ phức tạp thời gian trung bình cũng là $O(\log n)$, chứng minh chi tiết có thể tham khảo [Randomized Heap](https://cp-algorithms.com/data_structures/randomized_heap.html).

### Skew Heap

Skew Heap là dạng tự điều chỉnh của cây thiên lệch trái. Khi hợp nhất hai heap, nó hoán đổi vô điều kiện tất cả các nút trên đường đi hợp nhất nhằm cố gắng duy trì sự cân bằng. Theo phân tích khấu hao (amortized analysis), độ phức tạp của việc chèn, hợp nhất và xóa phần tử nhỏ nhất trên top-down skew heap là $O(\log n)$[^ref1].

## Bài tập ví dụ

### Bài tập mẫu

[luogu P3377【模板】左偏树（可并堆）](https://www.luogu.com.cn/problem/P3377)

[Monkey King](https://www.luogu.com.cn/problem/P1456)

[罗马游戏](https://www.luogu.com.cn/problem/P2713)

Cần lưu ý rằng:

1.  Trước khi hợp nhất cần kiểm tra xem chúng đã nằm trong cùng một heap hay chưa.

2.  Độ sâu của cây thiên lệch trái có thể đạt tới $O(n)$, vì vậy để tìm đỉnh của heap chứa một nút cần dùng DSU để quản lý, không thể nhảy thẳng lên cha một cách vét cạn. (Mặc dù bộ test nhiều bài khá yếu, nhảy cha trực tiếp vẫn có thể qua...) (Khi dùng DSU để quản lý gốc cần đảm bảo gốc cũ trỏ về gốc mới, còn gốc mới trỏ về chính nó.)

??? note "Mã nguồn tham khảo bài Trò chơi La Mã"
    ```cpp
    --8<-- "docs/ds/code/leftist-tree/leftist-tree_1.cpp"
    ```

### Bài toán trên cây

[「APIO2012」派遣](https://www.luogu.com.cn/problem/P1552)

[「JLOI2015」城池攻占](https://loj.ac/problem/2107)

Dạng bài này thường là mỗi nút duy trì một heap, hợp nhất với các con, rồi tùy theo yêu cầu đề bài mà đẩy ra, sửa đổi, tính đáp án, khá giống với các bài tập dùng hợp nhất Segment Tree (Segment Tree Merging).

??? note "Mã nguồn tham khảo bài Công chiếm thành trì"
    ```cpp
    --8<-- "docs/ds/code/leftist-tree/leftist-tree_2.cpp"
    ```

### [「SCOI2011」棘手的操作](https://loj.ac/problem/2441)

Trước tiên, để tìm đỉnh của heap chứa một nút phải dùng DSU, không được nhảy lên trên một cách vét cạn.

Tiếp theo xét truy vấn một điểm: nếu dùng cách gắn nhãn thông thường thì phải truy vấn tổng các nhãn trên đường đi từ nút đến gốc, trong trường hợp xấu nhất độ phức tạp có thể lên tới $O(n)$. Nếu chỉ có đỉnh heap mang nhãn thì có thể truy vấn rất nhanh, nhưng làm thế nào để làm được như vậy?

Ta có thể làm tương tự như kỹ thuật gộp theo kích thước (small-to-large / heuristic merging): mỗi lần hợp nhất, ta đẩy nhãn của heap nhỏ hơn xuống từng nút một cách trực tiếp, sau đó lấy nhãn của heap lớn hơn làm nhãn cho heap sau khi hợp nhất. Vì sau khi hợp nhất sẽ mang nhãn của heap kia, nên khi heap nhỏ hơn đẩy nhãn xuống cần đẩy giá trị nhãn của nó trừ đi nhãn của heap kia. Do mỗi lần một nút được hợp nhất thì kích thước heap chứa nó tăng ít nhất gấp đôi, nên mỗi nút nhận nhãn bị đẩy xuống tối đa $O(\log n)$ lần, tổng độ phức tạp của việc đẩy nhãn trực tiếp là $O(n\log n)$.

Tiếp theo xét thao tác cộng vào một điểm: chỉ cần xóa đi, cập nhật lại giá trị rồi chèn lại là được.

Cuối cùng là giá trị lớn nhất toàn cục: có thể dùng một cây cân bằng / heap hỗ trợ xóa nút bất kỳ (như cây thiên lệch trái) / multiset để quản lý đỉnh của mỗi heap.

Do đó, từng thao tác cụ thể như sau:

1.  Đẩy trực tiếp nhãn của heap có ít nút hơn xuống các nút của nó, hợp nhất hai heap, cập nhật size, tag, xóa khỏi multiset đỉnh heap cũ không còn là đỉnh sau khi hợp nhất.
2.  Xóa nút, cập nhật giá trị, chèn lại vào, cập nhật multiset. Cần chia trường hợp nút bị xóa có phải là gốc hay không để xử lý.
3.  Gắn nhãn cho đỉnh heap, cập nhật multiset.
4.  Gắn nhãn toàn cục.
5.  Truy vấn giá trị + nhãn đỉnh heap + nhãn toàn cục.
6.  Truy vấn giá trị gốc + nhãn đỉnh heap + nhãn toàn cục.
7.  Truy vấn giá trị lớn nhất trong multiset + nhãn toàn cục.

??? note "Mã nguồn tham khảo bài Thao tác hóc búa"
    ```cpp
    --8<-- "docs/ds/code/leftist-tree/leftist-tree_3.cpp"
    ```

### [「BOI2004」Sequence 数字序列](https://www.luogu.com.cn/problem/P4331)

Đây là một bài toán từ luận văn, xem chi tiết tại [《黄源河 -- 左偏树的特点及其应用》](https://github.com/OI-wiki/libs/blob/master/%E9%9B%86%E8%AE%AD%E9%98%9F%E5%8E%86%E5%B9%B4%E8%AE%BA%E6%96%87/%E5%9B%BD%E5%AE%B6%E9%9B%86%E8%AE%AD%E9%98%9F2005%E8%AE%BA%E6%96%87%E9%9B%86/%E9%BB%84%E6%BA%90%E6%B2%B3--%E5%B7%A6%E5%81%8F%E6%A0%91%E7%9A%84%E7%89%B9%E7%82%B9%E5%8F%8A%E5%85%B6%E5%BA%94%E7%94%A8/%E9%BB%84%E6%BA%90%E6%B2%B3.pdf).

## Tài liệu tham khảo

[^ref1]: [Self-Adjusting Heaps](https://epubs.siam.org/doi/10.1137/0215004)
