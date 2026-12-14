Đống gộp được bền bỉ (Persistent Mergeable Heap) thường được sử dụng để giải bài toán $k$ đường đi ngắn nhất.

Nếu độ phức tạp thời gian của một loại đống gộp được không phải là độ phức tạp khấu hao, thì sau khi bền bỉ hóa, độ phức tạp thời gian cho mỗi thao tác của nó được đảm bảo là $O(\log n)$, tức là độ phức tạp sẽ không bị suy biến do dữ liệu đặc biệt.

## Cây thiên lệch trái bền bỉ

Trước khi học nội dung này, vui lòng tìm hiểu trước các kiến thức liên quan đến [Cây thiên lệch trái](./leftist-tree.md).

### Quy trình

Nhắc lại quá trình gộp cây thiên lệch trái: giả sử ta cần gộp hai cây thiên lệch trái có nút gốc lần lượt là $x, y$, và các cây thiên lệch trái được duy trì thỏa mãn tính chất min-heap:

1.  Nếu một trong hai nút $x, y$ rỗng, trả về $x+y$.

2.  Chọn nút có giá trị nhỏ hơn trong hai nút $x, y$ làm gốc của cây thiên lệch trái sau khi gộp.

3.  Đệ quy gộp cây con phải của $x$ với $y$, lấy nút gốc sau khi gộp làm con phải của $x$.

4.  Duy trì tính chất thiên lệch trái của cây thiên lệch trái hiện tại sau khi gộp, cập nhật giá trị `dist`, và trả về nút gốc đã chọn.

Do mỗi lần đệ quy đều làm `dist[x]+dist[y]` giảm đi 1, mà `dist[x]` có độ lớn $O(\log n)$, nên một lần gộp nhiều nhất chỉ sửa đổi $O(\log n)$ nút, vì vậy độ phức tạp thời gian của cách làm này là $O(\log n)$.

Tính bền bỉ yêu cầu phải lưu giữ thông tin lịch sử, cho phép truy cập lại các phiên bản trước đó về sau. Để bền bỉ hóa cây thiên lệch trái, ta cần sao chép lại toàn bộ đường đi bị sửa đổi dọc theo quá trình thực hiện.

Do đó, quá trình gộp của cây thiên lệch trái bền bỉ diễn ra như sau:

1.  Nếu một trong hai nút $x, y$ rỗng, trả về $x+y$.

2.  Chọn nút có giá trị nhỏ hơn trong hai nút $x, y$, tạo mới một bản sao $p$ của nút đó làm gốc của cây thiên lệch trái sau khi gộp.

3.  Đệ quy gộp cây con phải của $p$ với $y$, lấy nút gốc sau khi gộp làm con phải của $p$.

4.  Duy trì tính chất thiên lệch trái của cây thiên lệch trái có gốc $p$, cập nhật giá trị `dist` của nó, và trả về $p$.

Vì mỗi lần thao tác trên cây thiên lệch trái nhiều nhất chỉ sửa đổi và tạo mới $O(\log n)$ nút, đặt số lần thao tác là $m$, thì cả độ phức tạp thời gian và độ phức tạp không gian của cây thiên lệch trái bền bỉ đều là $O(m\log n)$.

### Cài đặt tham khảo

```cpp
int merge(int x, int y) {
  if (!x || !y) return x + y;
  if (v[x] > v[y]) swap(x, y);
  int p = ++cnt;
  lc[p] = lc[x];
  v[p] = v[x];
  rc[p] = merge(rc[x], y);
  if (dist[lc[p]] < dist[rc[p]]) swap(lc[p], rc[p]);
  dist[p] = dist[rc[p]] + 1;
  return p;
}
```
