## `__gnu_pbds::tree`

Đính kèm: [Địa chỉ tài liệu chính thức](https://gcc.gnu.org/onlinedocs/libstdc++/ext/pb_ds/tree_based_containers.html)

```cpp
#include <ext/pb_ds/assoc_container.hpp>  // Vì tree được định nghĩa ở đây nên cần include tệp tiêu đề này
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
__gnu_pbds::tree<Key, Mapped, Cmp_Fn = std::less<Key>, Tag = rb_tree_tag,
                 Node_Update = null_tree_node_update,
                 Allocator = std::allocator<char>>
```

## Tham số mẫu

-   `Key`: Kiểu phần tử được lưu trữ. Nếu muốn lưu nhiều phần tử `Key` giống nhau, cần sử dụng phương pháp tương tự như `std::pair` và `struct`, kết hợp với các hàm thành viên `lower_bound` và `upper_bound` để tìm kiếm.
-   `Mapped`: Kiểu quy tắc ánh xạ (Mapped-Policy). Nếu muốn chỉ định bộ chứa liên kết là **tập hợp** (tương tự lưu phần tử trong `std::set`), điền `null_type` vào đây (ở các phiên bản `g++` cũ hơn là `null_mapped_type`); nếu muốn chỉ định bộ chứa liên kết là **tập hợp có giá trị đi kèm** (tương tự lưu phần tử trong `std::map`), điền kiểu `Value` tương tự như trong `std::map<Key, Value>` vào đây.
-   `Cmp_Fn`: Functor so sánh khóa, ví dụ `std::less<Key>`.
-   `Tag`: Chọn loại cấu trúc dữ liệu nền tảng được sử dụng, mặc định là `rb_tree_tag`. `__gnu_pbds` cung cấp ba loại cây cân bằng khác nhau, lần lượt là:
    -   `rb_tree_tag`: Cây đỏ-đen (Red-Black Tree), thường dùng loại này, hai loại sau nhìn chung có hiệu năng kém hơn cây đỏ-đen.
    -   `splay_tree_tag`: Cây Splay (Splay Tree).
    -   `ov_tree_tag`: Cây vector có thứ tự (Ordered-Vector Tree), chỉ là một cấu trúc có thứ tự được cài đặt bằng `vector`, tương tự dùng `vector` đã sắp xếp để cài đặt cây cân bằng, hiệu năng phụ thuộc vào việc bộ test có cố tình đánh bẫy bạn hay không.
-   `Node_Update`: Chiến lược dùng để cập nhật nút, mặc định sử dụng `null_node_update`. Nếu muốn sử dụng các phương thức `order_of_key` và `find_by_order`, cần sử dụng `tree_order_statistics_node_update`.
-   `Allocator`: Kiểu bộ cấp phát bộ nhớ (Allocator).

## Cách khởi tạo

```cpp
__gnu_pbds::tree<std::pair<int, int>, __gnu_pbds::null_type,
                 std::less<std::pair<int, int>>, __gnu_pbds::rb_tree_tag,
                 __gnu_pbds::tree_order_statistics_node_update>
    trr;
```

## Các hàm thành viên

-   `insert(x)`: Chèn một phần tử `x` vào cây, trả về `std::pair<point_iterator, bool>`, trong đó phần tử đầu tiên là iterator trỏ đến vị trí chèn, phần tử thứ hai cho biết việc chèn có thành công hay không.
-   `erase(x)`: Xóa một phần tử hoặc iterator `x` khỏi cây. Nếu `x` là iterator, trả về iterator trỏ đến phần tử tiếp theo của `x` (nếu `x` là `end()` thì trả về `end()`); nếu `x` là `Key`, trả về việc xóa có thành công hay không (nếu không tồn tại thì xóa thất bại).
-   `order_of_key(x)`: Trả về số lượng phần tử nhỏ hơn hẳn `x` (theo logic so sánh của `Cmp_Fn`), tức là thứ hạng (rank) bắt đầu từ $0$.
-   `find_by_order(x)`: Trả về iterator của phần tử tương ứng với thứ hạng `x` theo phép so sánh `Cmp_Fn`.
-   `lower_bound(x)`: Trả về iterator tương ứng với phần tử đầu tiên không nhỏ hơn `x` (theo logic so sánh của `Cmp_Fn`).
-   `upper_bound(x)`: Trả về iterator tương ứng với phần tử đầu tiên lớn hơn hẳn `x` (theo logic so sánh của `Cmp_Fn`).
-   `join(x)`: Gộp cây `x` vào cây hiện tại, cây `x` bị làm rỗng (phải đảm bảo **hàm so sánh** và **kiểu phần tử** của hai cây giống nhau).
-   `split(x,b)`: Tách theo phép so sánh `Cmp_Fn`, các phần tử nhỏ hơn hoặc bằng `x` thuộc về cây hiện tại, phần còn lại thuộc về cây `b`.
-   `empty()`: Trả về cây có rỗng hay không.
-   `size()`: Trả về kích thước của cây.

???+ warning "Lưu ý"
    Hàm `join(x)` yêu cầu miền giá trị khóa của cây được gộp vào và miền giá trị khóa của cây nhận gộp phải **rời nhau** (nghĩa là mọi giá trị trong cây được gộp vào phải hoàn toàn lớn hơn hoặc hoàn toàn nhỏ hơn mọi giá trị trong cây hiện tại), nếu không sẽ ném ra ngoại lệ `join_error`.
    
    Nếu muốn gộp hai cây có miền giá trị giao nhau, cần chèn lần lượt từng phần tử của cây này vào cây kia.

## Ví dụ

```cpp
// Common Header Simple over C++11
#include <iostream>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
__gnu_pbds::tree<pair<int, int>, __gnu_pbds::null_type, less<pair<int, int>>,
                 __gnu_pbds::rb_tree_tag,
                 __gnu_pbds::tree_order_statistics_node_update>
    trr;

int main() {
  int cnt = 0;
  trr.insert(make_pair(1, cnt++));
  trr.insert(make_pair(5, cnt++));
  trr.insert(make_pair(4, cnt++));
  trr.insert(make_pair(3, cnt++));
  trr.insert(make_pair(2, cnt++));
  // Các phần tử trên cây {(1,0), (2,4), (3,3), (4,2), (5,1)}

  auto it = trr.lower_bound(make_pair(2, 0));
  trr.erase(it);
  // Các phần tử trên cây {(1,0), (3,3), (4,2), (5,1)}

  // In ra first của phần tử có thứ hạng 1 trong các thứ hạng 0 1 2 3
  auto it2 = trr.find_by_order(1);
  cout << (*it2).first << endl;  // Kết quả: 3

  // In ra thứ hạng của nó
  int pos = trr.order_of_key(*it2);
  cout << pos << endl;  // Kết quả: 1

  // Tách trr theo it2
  decltype(trr) newtr;
  trr.split(*it2, newtr);
  for (auto i = newtr.begin(); i != newtr.end(); ++i) {
    cout << (*i).first << ' ';  // Kết quả: 4 5
  }
  cout << endl;

  // Gộp cây newtr vào cây trr, cây newtr bị làm rỗng.
  trr.join(newtr);
  for (auto i = trr.begin(); i != trr.end(); ++i) {
    cout << (*i).first << ' ';  // Kết quả: 1 3 4 5
  }
  cout << endl;
  cout << newtr.size() << endl;  // Kết quả: 0

  return 0;
}
```

## Tài liệu tham khảo

-   [Tree-Based Containers](https://gcc.gnu.org/onlinedocs/libstdc++/ext/pb_ds/tree_based_containers.html)
-   [Cài đặt hàm `join` trong GCC 14.1.0](https://gcc.gnu.org/onlinedocs/gcc-14.1.0/libstdc++/api/a18391_source.html#l00043)
-   [Cài đặt hàm `erase` trong GCC 14.1.0](https://gcc.gnu.org/onlinedocs/gcc-14.1.0/libstdc++/api/a18211_source.html#l00043)
