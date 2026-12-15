## Giới thiệu

???+ note "[Luogu 4097 \[HEOI2013\]Segment](https://www.luogu.com.cn/problem/P4097)"
    Yêu cầu duy trì hai thao tác trên hệ tọa độ Descartes vuông góc (bắt buộc xử lý trực tuyến):
    
    1.  Thêm một đoạn thẳng vào mặt phẳng. Gọi chỉ số của đoạn thẳng thứ $i$ được thêm vào là $i$, hai đầu mút của đoạn thẳng đó lần lượt là $(x_0,y_0)$ và $(x_1,y_1)$.
    2.  Cho trước một số $k$, truy vấn trong số các đoạn thẳng cắt đường thẳng $x = k$, chỉ số của đoạn thẳng có tung độ giao điểm lớn nhất (nếu có nhiều đoạn thẳng có tung độ giao điểm với đường thẳng truy vấn đều đạt giá trị lớn nhất, thì xuất ra chỉ số nhỏ nhất). Đặc biệt, nếu không tồn tại đoạn thẳng nào cắt đường thẳng đã cho, xuất ra $0$.
    
    Dữ liệu thỏa mãn: tổng số thao tác $1 \leq n \leq 10^5$, $1 \leq k, x_0, x_1 \leq 39989$, $1 \leq y_0, y_1 \leq 10^9$.

Chúng ta nhận thấy Segment Tree truyền thống không thể duy trì tốt thông tin như vậy. Trong tình huống này, **Li Chao Tree** (Segment Tree Li Chao) ra đời.

## Quá trình

Ta có thể chuyển bài toán về việc duy trì các thao tác sau:

-   Thêm một hàm bậc nhất có miền xác định là $[l,r]$;
-   Cho trước $k$, tìm trong tất cả các hàm bậc nhất có miền xác định chứa $k$, hàm nào có giá trị lớn nhất tại $x=k$; nếu có nhiều hàm có cùng giá trị, chọn hàm có chỉ số nhỏ nhất.

???+ warning "Lưu ý"
    Khi đoạn thẳng vuông góc với trục $x$, sẽ xảy ra trường hợp chia cho $0$. Giả sử hai đầu mút của đoạn thẳng lần lượt là $(x,y_0)$ và $(x,y_1)$ với $y_0<y_1$, khi đó ta thêm hàm bậc nhất $f(x)=0\cdot x+y_1$ có miền xác định là $[x,x]$.

Khi gặp thao tác cập nhật đoạn, theo phương pháp quen thuộc của Segment Tree để giải quyết các bài toán trên đoạn, ta gán cho mỗi nút một lazy tag. Lazy tag của mỗi nút $i$ là một đoạn thẳng, ký hiệu là $l_i$, biểu thị việc cần dùng $l_i$ để cập nhật toàn bộ đoạn mà nút đó đại diện.

Bây giờ ta cần thêm một đoạn thẳng $f$, xét một đoạn trên Segment Tree được đoạn thẳng mới $f$ phủ hoàn toàn. Nếu đoạn đó chưa có nhãn, ta gắn trực tiếp nhãn cập nhật bằng đoạn thẳng này.

Nếu đoạn đó đã có nhãn rồi, vì các nhãn khó gộp lại với nhau, ta chỉ có thể đẩy nhãn xuống dưới. Tuy nhiên, các nút con cũng có nhãn riêng của chúng và cũng có thể xảy ra xung đột, nên ta phải đẩy nhãn xuống một cách đệ quy.

![](images/li-chao-tree-1.svg)

Như hình vẽ, dựa vào việc giá trị của đoạn thẳng mới $f$ có lớn hơn nhãn cũ $g$ hay không, ta có thể chia đoạn hiện tại thành hai đoạn con. Trong đó **chắc chắn có một đoạn con nằm hoàn toàn trong nửa trái hoặc nửa phải**, nói cách khác, trong hai đoạn thẳng, chắc chắn có một đoạn thẳng chỉ có thể trở thành đáp án của nửa trái, hoặc chỉ có thể trở thành đáp án của nửa phải. Ta dùng đoạn thẳng này cập nhật đệ quy xuống cây con tương ứng, còn đoạn thẳng kia dùng làm lazy tag để cập nhật toàn bộ đoạn hiện tại; điều này đảm bảo độ phức tạp của việc đẩy nhãn đệ quy. Một đoạn thẳng chỉ bị đẩy xuống khi nó chỉ có thể trở thành đáp án của nửa trái hoặc nửa phải, nên không cần lo lắng về việc bỏ sót đoạn thẳng nào.

Cụ thể, gọi trung điểm của đoạn hiện tại là $m$, ta đem giá trị của đoạn thẳng mới $f$ tại trung điểm so sánh với giá trị của đoạn thẳng tối ưu cũ $g$ tại trung điểm.

Nếu đoạn thẳng mới $f$ tốt hơn, thì hoán đổi $f$ và $g$. Bây giờ ta xét trường hợp tại trung điểm $f$ không tốt bằng $g$:

1.  Nếu tại đầu mút trái $f$ tốt hơn, thì $f$ và $g$ chắc chắn có giao điểm nằm trong nửa đoạn trái, $f$ chỉ có thể tốt hơn $g$ ở nửa trái, nên đẩy đệ quy xuống nút con trái;
2.  Nếu tại đầu mút phải $f$ tốt hơn, thì $f$ và $g$ chắc chắn có giao điểm nằm trong nửa đoạn phải, $f$ chỉ có thể tốt hơn $g$ ở nửa phải, nên đẩy đệ quy xuống nút con phải;
3.  Nếu ở cả hai đầu mút trái và phải $g$ đều tốt hơn, thì $f$ không thể trở thành đáp án, không cần đẩy xuống tiếp.

Ngoài ba trường hợp trên, còn một trường hợp nữa là $f$ và $g$ cắt nhau đúng tại trung điểm; khi cài đặt có thể gộp vào trường hợp tại trung điểm $f$ không tốt bằng $g$, sau đó đẩy đệ quy về phía đầu mút mà $f$ tốt hơn.

Cuối cùng gán $g$ làm lazy tag của đoạn hiện tại.

Đẩy nhãn xuống:

???+ note "Cài đặt"
    ```cpp
    constexpr double eps = 1e-9;
    
    int cmp(double x, double y) {  // Vì sử dụng số thực dấu phẩy động nên sẽ có sai
                                   // số độ chính xác
      if (x - y > eps) return 1;
      if (y - x > eps) return -1;
      return 0;
    }
    
    //...
    
    void upd(int root, int cl, int cr,
             int u) {  // Cập nhật đoạn được đoạn thẳng phủ hoàn toàn
      int &v = s[root], mid = (cl + cr) >> 1;
      int bmid = cmp(calc(u, mid), calc(v, mid));
      if (bmid == 1 ||
          (!bmid && u < v))  // Trong bài này nhớ kiểm tra chỉ số đoạn thẳng
        swap(u, v);
      int bl = cmp(calc(u, cl), calc(v, cl)), br = cmp(calc(u, cr), calc(v, cr));
      if (bl == 1 || (!bl && u < v)) upd(root << 1, cl, mid, u);
      if (br == 1 || (!br && u < v)) upd(root << 1 | 1, mid + 1, cr, u);
      // Tối đa chỉ một trong hai điều kiện if trên thỏa mãn, điều này đảm bảo độ
      // phức tạp thời gian của Li Chao Tree
    }
    ```

Chia nhỏ đoạn thẳng:

???+ note "Cài đặt"
    ```cpp
    void update(
        int root, int cl, int cr, int l, int r,
        int u) {  // Xác định các đoạn được đoạn thẳng cần chèn phủ hoàn toàn
      if (l <= cl && cr <= r) {
        upd(root, cl, cr,
            u);  // Phủ hoàn toàn đoạn hiện tại, cập nhật nhãn của đoạn hiện tại
        return;
      }
      int mid = (cl + cr) >> 1;
      if (l <= mid) update(root << 1, cl, mid, l, r, u);  // Chia nhỏ đoạn đệ quy
      if (mid < r) update(root << 1 | 1, mid + 1, cr, l, r, u);
    }
    ```

Chú ý rằng lazy tag không tương đương với đoạn thẳng có giá trị lớn nhất tại trung điểm của đoạn.

![](images/li-chao-tree-2.svg)

Như hình vẽ, sau khi thêm đoạn thẳng màu vàng, chỉ có nhãn của nút màu đỏ được cập nhật, còn nhãn của các nút màu xanh lá vẫn chưa thay đổi. Nhưng tại trung điểm của các đoạn màu xanh lá thứ hai, thứ ba và thứ tư, rõ ràng đoạn thẳng màu vàng có giá trị lớn nhất.

Khi truy vấn, ta có thể vận dụng tư tưởng giữ cố định nhãn (persistent tag), so sánh các đoạn thẳng được gắn nhãn trong tất cả các đoạn trên Segment Tree chứa $x$ (không quá $O(\log n)$ đoạn) để rút ra đáp án cuối cùng.

Truy vấn:

???+ note "Cài đặt"
    ```cpp
    pdi query(int root, int l, int r, int d) {  // Truy vấn
      if (r < d || d < l) return {0, 0};
      int mid = (l + r) >> 1;
      double res = calc(s[root], d);
      if (l == r) return {res, s[root]};
      return pmax({res, s[root]}, pmax(query(root << 1, l, mid, d),
                                       query(root << 1 | 1, mid + 1, r, d)));
    }
    ```

Từ mô tả trên có thể thấy, độ phức tạp thời gian của truy vấn là $O(\log n)$. Khi chèn, cần chia đoạn thẳng ban đầu vào $O(\log n)$ đoạn, mỗi đoạn lại tốn $O(\log n)$ thời gian để đẩy đệ quy xuống, do đó độ phức tạp thời gian của thao tác chèn là $O(\log^2 n)$.

??? note "Mã tham khảo [\[HEOI2013\]Segment](https://www.luogu.com.cn/problem/P4097)"
    ```cpp
    --8<-- "docs/ds/code/li-chao-tree/li-chao-tree_1.cpp"
    ```

## Hợp nhất

Tương tự như việc hợp nhất Segment Tree thông thường, ta định nghĩa quy trình sau để hợp nhất hai nút $u,v$ của Li Chao Tree, và lấy $u$ làm gốc mới.

1.  Nếu $v$ rỗng, kết thúc quy trình.

2.  Nếu $u$ rỗng, sao chép $v$ sang $u$.

3.  Chèn đoạn thẳng tương ứng với $v$ vào cây con có gốc là $u$.

4.  Đệ quy hợp nhất cây con trái và cây con phải tương ứng của $u,v$.

Nếu tổng số nút liên quan khi hợp nhất nhiều Li Chao Tree là $n$, thì độ phức tạp của quy trình này là $O(n\log n)$: đối với bất kỳ nút nào trên cây tương ứng với một đoạn thẳng, mỗi lần di chuyển nó, ta hoặc tăng độ sâu của nó lên $+1$, hoặc xóa trực tiếp khỏi cây; chi phí của cả hai thao tác này đều là $O(1)$, mà độ sâu mỗi nút tối đa là $O(\log n)$, do đó độ phức tạp như trên.

???+ note "Cài đặt"
    ```cpp
    void upd(int &root, int cl, int cr,
             int u) {  // Liên quan đến hợp nhất nhiều Li Chao Tree, sử dụng cấp
                       // phát nút động.
      static int idx = 0;
      if (!root) {
        s[root = ++idx] = u;
        return;
      }
      int &v = s[root], mid = (cl + cr) >> 1;
      int bmid = cmp(calc(u, mid), calc(v, mid));
      if (bmid == 1 || (!bmid && u < v)) swap(u, v);
      int bl = cmp(calc(u, cl), calc(v, cl)), br = cmp(calc(u, cr), calc(v, cr));
      if (bl == 1 || (!bl && u < v)) upd(ls[root], cl, mid, u);
      if (br == 1 || (!br && u < v)) upd(rs[root], mid + 1, cr, u);
    }
    
    int merge(int &u, int &v, int l, int r) {
      if (!u || !v) {
        return u + v;
      }
      if (l == r) {
        int b = cmp(calc(s[v], l), calc(s[u], l));
        if (b == 1 || (!b && s[v] < s[u])) return v;
        return u;
      }
      upd(u, l, r, s[v]);
      int mid = (l + r) >> 1;
      ls[u] = merge(ls[u], ls[v], l, mid);
      rs[u] = merge(rs[u], rs[v], mid + 1, r);
      return u;
    }
    ```

## Bài tập

[「JSOI2008」Blue Mary 开公司](https://www.luogu.com.cn/problem/P4254)

[「CodeChef」TSUM2 Sum on Tree](https://www.codechef.com/problems/TSUM2)

[「USACO13MAR」Hill Walk G](https://www.luogu.com.cn/problem/P3081)

[「CF932F」Escape Through Leaf](https://codeforces.com/problemset/problem/932/F)
