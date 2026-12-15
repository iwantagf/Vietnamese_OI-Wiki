## Giới thiệu

Cây Chtholly (Chtholly Tree), còn gọi là Old Driver Tree (ODT), bắt nguồn từ bài [CF896C](https://codeforces.com/problemset/problem/896/C).

Tên gọi này dùng để chỉ một kỹ thuật «sử dụng cây cân bằng (`std::set`, `std::map`, v.v.) hoặc danh sách liên kết (`std::list`, danh sách liên kết tự cài đặt, v.v.) để duy trì các đoạn màu theo kiểu khấu hao», chứ không phải là một cấu trúc dữ liệu cụ thể. Ý tưởng cốt lõi của nó là gộp một đoạn có cùng giá trị thành một nút để xử lý. So với các cấu trúc dữ liệu truyền thống như Segment Tree, đối với các bài toán có thao tác gán đoạn (interval assignment / phủ đoạn), ODT có thể duy trì giá trị của từng đoạn được phủ một cách thuận tiện hơn nhiều.

## Cài đặt (`std::set`)

### Kiểu nút

```cpp
struct Node_t {
  int l, r;
  mutable int v;

  Node_t(const int &il, const int &ir, const int &iv) : l(il), r(ir), v(iv) {}

  bool operator<(const Node_t &o) const { return l < o.l; }
};
```

Trong đó, `int v` là dữ liệu bổ sung do bạn tự chỉ định.

???+ note "Ý nghĩa của từ khóa `mutable` là gì?"
    `mutable` có nghĩa là «có thể thay đổi», cho phép các thao tác sau này sửa đổi giá trị của `v`. Trong C++, `mutable` được dùng để vượt qua giới hạn của `const`. Biến được khai báo với `mutable` (`mutable` chỉ có thể dùng cho các thành viên dữ liệu phi tĩnh trong lớp) sẽ luôn ở trạng thái có thể thay đổi, ngay cả trong một hàm `const`.
    
    Điều này có nghĩa là chúng ta có thể sửa trực tiếp giá trị `v` của phần tử đã được chèn vào `set`, mà không cần phải lấy phần tử đó ra rồi chèn lại vào `set`.

### Lưu trữ nút

Chúng ta muốn duy trì tất cả các nút sao cho đầu mút trái của các đoạn mà chúng đại diện tăng dần chặt và đôi một không giao nhau, tốt nhất là đảm bảo hợp của tất cả các đoạn là một phạm vi liên tục lớn nhất có thể. Ở đây lấy `std::set` làm ví dụ, dùng `set<Node_t> odt;` để duy trì tất cả các nút.

Khi khởi tạo, chèn một đoạn cực đại vào ODT (ví dụ đề bài yêu cầu duy trì thông tin tại các vị trí từ $1$ đến $n$, ta chèn đoạn $[1,n+1]$).

### Thao tác `split`

Thao tác `split` là cốt lõi của ODT. Nó nhận vào một vị trí $x$, tách đoạn ban đầu chứa điểm $x$ (giả sử là $[l, r]$) thành hai đoạn $[l, x)$ và $[x, r]$, rồi trả về iterator trỏ tới đoạn sau.

Mã tham khảo như sau:

```cpp
auto split(int x) {
  auto it = odt.lower_bound(Node_t(x, 0, 0));
  if (it != odt.end() && it->l == x) return it;
  --it;
  int l = it->l, r = it->r, v = it->v;
  odt.erase(it);
  odt.insert(Node_t(l, x - 1, v));
  return odt.insert(Node_t(x, r, v)).first;
}
```

Trên các trình biên dịch không hỗ trợ suy diễn kiểu trả về bằng `auto`, có thể đổi kiểu trả về của hàm thành `set<Node_t>::iterator`.

### Thao tác `assign`

Một thao tác quan trọng khác là `assign`, dùng để gán giá trị cho một đoạn. Giả sử cần gán đoạn $[l,r]$ thành giá trị $v$.

Trước tiên, tách đoạn $[l, r]$ ra. Lần lượt gọi `split(r + 1), split(l)`, ký hiệu hai iterator trả về lần lượt là $itr, itl$, khi đó phạm vi iterator $[itl, itr)$ sẽ trỏ tới tất cả các đoạn nằm trong $[l,r]$ của ODT.

Sau đó, xóa thông tin cũ đi. `std::set` có phương thức thành viên `erase` với chữ ký `iterator erase( const_iterator first, const_iterator last );`, có thể xóa các phần tử trong phạm vi `[first; last)`. Vì vậy ta gọi `odt.erase(itl, itr);` để xóa các thông tin cũ.

Cuối cùng, chèn giá trị mới của đoạn $[l,r]$. Chỉ cần gọi `odt.insert(Node_t(l, r, v))` là được.

Mã tham khảo như sau:

```cpp
void assign(int l, int r, int v) {
  auto itr = split(r + 1), itl = split(l);
  odt.erase(itl, itr);
  odt.insert(Node_t(l, r, v));
}
```

???+ note "Tại sao cần gọi `split(r + 1)` trước rồi mới gọi `split(l)`?"
    1.  Phương thức `std::set::erase` sẽ làm vô hiệu hóa (invalidate) các tham chiếu và iterator trỏ tới phần tử bị xóa, còn các tham chiếu và iterator khác không bị ảnh hưởng.
    2.  Phương thức `std::set::insert` không làm vô hiệu hóa bất kỳ iterator hay tham chiếu nào.
    3.  Thao tác `split` sẽ tách đoạn ra. Sau khi gọi `split(r + 1)`, $r + 1$ sẽ trở thành đầu mút trái của đoạn bên phải trong hai đoạn mới; lúc này khi `split` đoạn bên trái, chắc chắn sẽ không truy cập vào đoạn có đầu mút trái là $r + 1$, do đó sẽ không tách hay xóa đoạn có đầu mút trái là $r + 1$ và không làm iterator bị vô hiệu hóa. Ngược lại, nếu gọi `split(l)` trước rồi mới `split(r + 1)`, có thể sẽ xóa mất đoạn có đầu mút trái là $l$, khiến iterator bị vô hiệu hóa.

### Thao tác `perform`

Trích xuất một đoạn trên ODT ra và thực hiện thao tác. Tương tự như thao tác `assign`, chỉ khác là thay việc xóa đoạn bằng việc duyệt qua đoạn.

Mã tham khảo như sau:

```cpp
void perform(int l, int r) {
  auto itr = split(r + 1), itl = split(l);
  for (; itl != itr; ++itl) {
    // Perform Operations here
  }
}
```

Lưu ý không nên lạm dụng thao tác trích xuất như vậy, vì có thể khiến độ phức tạp thời gian bị sai. Xem mục «Phân tích độ phức tạp» bên dưới.

## Cài đặt (`std::map`)

So với cách cài đặt bằng `std::set`, cách viết thao tác `split` khi cài đặt bằng `std::map` đơn giản hơn. Ngoài ra, các thao tác còn lại không có gì khác biệt so với `std::set`.

### Lưu trữ nút

Do các đoạn mà ODT lưu trữ là liên tiếp nhau, ta không nhất thiết phải ghi lại đầu mút phải là gì. Có thể dùng `map<int, int> mp;` để lưu tất cả các đoạn, trong đó khóa (key) duy trì đầu mút trái, còn giá trị (value) duy trì giá trị từ đầu mút trái tương ứng cho đến trước đầu mút trái tiếp theo.

Khi khởi tạo, nếu đề bài yêu cầu duy trì thông tin tại các vị trí từ $1$ đến $n$, ta gọi `mp[1] = -1, mp[n + 1] = -1` để đặt toàn bộ $[1,n+1)$ tức $[1, n]$ thành giá trị đặc biệt $-1$, đoạn $[n+1, +\infty)$ được dùng làm lính canh (sentinel), và cũng có thể khởi tạo cho nó.

### Thao tác `split`

Mã tham khảo: (bản thứ nhất)

```cpp
void split(int x) {
  auto it =
      prev(mp.upper_bound(x));  // Tìm đoạn có đầu mút trái nhỏ hơn hoặc bằng x.
  mp[x] = it->second;  // Tạo đoạn mới và sao chép giá trị lưu ở đoạn trước sang
                       // đoạn này.
}
```

Mã tham khảo: (bản thứ hai)

```cpp
auto split(int pos) {
  auto it = prev(
      mp.upper_bound(pos));  // Tìm đoạn có đầu mút trái nhỏ hơn hoặc bằng x.
  return mp.insert(it, make_pair(pos, it->second));
  // Tạo đoạn mới và sao chép giá trị lưu ở đoạn trước sang đoạn này.
}
```

Ở đây sử dụng nạp chồng của `std::map::insert` là `iterator insert( const_iterator pos, const value_type& value );`, giúp chèn `value` vào vị trí gần nhất có thể ngay trước `pos`. Nếu việc chèn xảy ra ngay trước `pos`, độ phức tạp là hằng số khấu hao; ngược lại độ phức tạp tỉ lệ theo logarit kích thước container.

### Thao tác `assign`

Đối với thao tác `assign`, chúng ta cần xóa toàn bộ đầu mút trái của các đoạn trong $[l,r−1]$, sau đó tạo đoạn mới.

```cpp
void assign(int l, int r,
            int v) {  // Lưu ý: r ở đây là đầu mút phải của đoạn + 1
  split(l);
  split(r);
  auto it = mp.find(l);
  while (it->first != r) {
    it = mp.erase(it);
  }
  mp[l] = v;
}
```

### Thao tác `perform`

```cpp
void perform(int l, int r) {  // Lưu ý: r ở đây là đầu mút phải của đoạn + 1
  split(l);
  split(r);
  auto it = mp.find(l);
  while (it->first != r) {
    // Perform Operations here
    it = next(it);
  }
}
```

## Cài đặt (Danh sách liên kết)

Hiện nay cách cài đặt phổ biến là dùng `set` để duy trì các nút, nhưng do số lượng đoạn trung bình cần duy trì rất nhỏ nên ưu thế của `set` không rõ rệt. Ngược lại, danh sách liên kết (hoặc mảng) có thể duy trì thao tác tách và gộp gọn gàng hơn.

### Lưu trữ nút

```cpp
using i64 = int64_t;

struct Block {
  Block *next;  // Nút tiếp theo trong danh sách liên kết
  int l, r;     // Phạm vi đoạn
  i64 val;      // Giá trị trên đoạn

  Block(Block *next, int l, int r, i64 val)
      : next(next), l(l), r(r), val(val) {}

  bool operator<(const Block &b) const { return val < b.val; }
} *root;
```

### Thao tác `split`

```cpp
// Trả về đoạn có đầu mút trái là mid+1
Block *split(int mid) {
  for (Block *b = root; b; b = b->next) {  // Duyệt danh sách liên kết
    if (b->l == mid + 1) {                 // Đầu mút trái là mid+1
      return b;
    }
    // Tìm đoạn [l, r] chứa cả mid và mid+1, tách thành [l, mid] và [mid+1, r]
    if (b->l <= mid && mid + 1 <= b->r) {
      b->next = new Block(b->next, mid + 1, b->r, b->val);
      b->r = mid;
      return b->next;
    }
  }
  return nullptr;  // Không tìm thấy, trả về rỗng
}
```

Khi thao tác trên đoạn, do không thể chỉ duy trì một phần của đoạn, nên trước các thao tác sau đều cần tách đoạn rồi mới thực hiện thao tác tương ứng.

```cpp
Block *lb, *rb;

// Tách trước, đảm bảo các thao tác sau nằm gọn bên trong [l, r]
void prepare(int l, int r) {
  lb = split(l - 1);
  rb = split(r);
}
```

### Thao tác `assign`

```cpp
void assign(int l, int r, i64 val) {
  prepare(l, r);
  lb->r = r;  // Sửa đoạn [lb.l, lb.r] thành [lb.l, r]
  lb->val = val;
  lb->next = rb;  // Nối [lb.l, r] tới đoạn kề bên phải của nó
}

// Chú thích: ở đây chưa giải phóng bộ nhớ của các nút bị xóa, nếu cần có thể tự
// bổ sung
```

### Thao tác `perform`

```cpp
void perform(int l, int r) {
  prepare(l, r);
  for (Block *b = lb; b != rb; b = b->next) {
    // Perform Operations here
  }
}
```

## Phân tích độ phức tạp

### Gọi `assign` trên cùng đoạn ngay sau `perform`

Lúc này quan sát thấy hai lần `split` nhiều nhất chỉ làm tăng thêm hai đoạn; một lần `assign` sẽ xóa toàn bộ các đoạn trong phạm vi và thêm một đoạn mới, đồng thời duyệt qua đúng các đoạn bị xóa đó. Do đó, số đoạn mà ta duyệt qua tỉ lệ tuyến tính với số đoạn bị xóa, mà mỗi thao tác chỉ làm tăng thêm $O(1)$ đoạn, nên số lượng đoạn mà ta thao tác tỉ lệ tuyến tính theo số lần thao tác (bao gồm cả khởi tạo). Độ phức tạp thời gian là $O(m\log n)$ khấu hao, trong đó $m$ là số lần thao tác, $n$ là số lượng đoạn tối đa trong ODT (có thể coi $n\leq m$).

### Không thực hiện `assign` sau `perform`

Nếu cho phép tạo dữ liệu đặc biệt (hack), cách làm này chắc chắn sẽ bị đánh rớt: chỉ cần làm cho ODT có đủ nhiều đoạn khác nhau rồi lặp đi lặp lại việc duyệt qua chúng, độ phức tạp của ODT có thể đạt tới hoặc thậm chí vượt quá bậc bình phương.

Để đảm bảo độ phức tạp đúng, bắt buộc dữ liệu phải ngẫu nhiên. Xem chi tiết tại [Chứng minh về độ phức tạp của ODT trên Codeforces](http://codeforces.com/blog/entry/56135?#comment-398940). Chứng minh chặt chẽ và chi tiết hơn xem tại [Phân tích độ phức tạp của ODT](https://zhuanlan.zhihu.com/p/102786071). Kết luận chứng minh chỉ ra rằng: độ phức tạp của ODT cài đặt bằng `std::set` là $O(n \log \log n)$, còn cài đặt bằng danh sách liên kết là $O(n \log n)$.

## Bài tập

-   [「Luogu 1840」Color the Axis](https://www.luogu.com.cn/problem/P1840)
-   ~~[「SCOI2010」序列操作](https://www.luogu.com.cn/problem/P2572)~~ (Nguồn bài tập này đã thêm bộ test Hack)
-   [「SHOI2015」脑洞治疗仪](https://loj.ac/problem/2037)
-   [「Luogu 4979」矿洞：坍塌](https://www.luogu.com.cn/problem/P4979)
-   [「Luogu 8146」risrqnis](https://www.luogu.com.cn/problem/P8146)

## Đọc thêm

[ODT 的映射思想的推广 - 洛谷专栏 (luogu.com.cn)](https://www.luogu.com.cn/article/0mys9qkh)

## Tài liệu tham khảo và chú thích

-   [Problem - 896C - Codeforces](https://codeforces.com/problemset/problem/896/C) (Nguồn gốc của ODT)
-   [CF896C Willem, Chtholly and Seniorious 题解 - 洛谷专栏 (luogu.com.cn)](https://www.luogu.com.cn/article/gyxbe23s) (Tham khảo cài đặt `std::set`)
-   [珂朵莉树的 map 实现 - 知乎 (zhihu.com)](https://zhuanlan.zhihu.com/p/469794466) (Tham khảo cài đặt `std::map`)
-   [题解 CF896C【Willem, Chtholly and Seniorious】- 洛谷专栏 (luogu.com.cn)](https://www.luogu.com.cn/article/umiw1fwp) (Tham khảo cài đặt danh sách liên kết)
-   [Codeforces Round #449 Editorial - Codeforces](https://codeforces.com/blog/entry/56135?#comment-398940) (Chứng minh về độ phức tạp của ODT)
-   [珂朵莉树的复杂度分析 - 知乎 (zhihu.com)](https://zhuanlan.zhihu.com/p/102786071) (Phân tích độ phức tạp của ODT)
