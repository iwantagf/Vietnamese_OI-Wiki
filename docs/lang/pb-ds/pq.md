author: Xeonacid, ouuan, Ir1d, WAAutoMaton, Chrogeek, abc1763613206, Planet6174, i-Yirannn, opsiff, GoodCoder666

## `__gnu_pbds::priority_queue`

Đính kèm: [Địa chỉ tài liệu chính thức——Kiểm thử độ phức tạp và hằng số](https://gcc.gnu.org/onlinedocs/libstdc++/ext/pb_ds/pq_performance_tests.html#std_mod1)

```cpp
#include <ext/pb_ds/priority_queue.hpp>
using namespace __gnu_pbds;
__gnu_pbds::priority_queue<T, Compare, Tag, Allocator>
```

## Tham số khuôn mẫu (Template Parameters)

-   `T`: Kiểu phần tử được lưu trữ
-   `Compare`: Kiểu so sánh cung cấp thứ tự yếu nghiêm ngặt (strict weak ordering)
-   `Tag`: Năm loại heap khác nhau được cung cấp bởi `__gnu_pbds`, tham số Tag mặc định là `pairing_heap_tag`. Năm loại lần lượt là:
    -   `pairing_heap_tag`: Pairing Heap
        Tài liệu chính thức cho rằng đối với các phần tử không nguyên thủy (như struct tự định nghĩa/`std::string`/`pair`), Pairing Heap cho hiệu năng tốt nhất
    -   `binary_heap_tag`: Binary Heap
        Tài liệu chính thức cho rằng đối với các phần tử nguyên thủy, Binary Heap cho hiệu năng tốt nhất, nhưng kết quả thử nghiệm của tác giả không được tốt đến vậy
    -   `binomial_heap_tag`: Binomial Heap
        Binomial Heap vượt trội hơn Binary Heap ở thao tác hợp nhất (merge), nhưng độ phức tạp của thao tác lấy phần tử đầu heap cao hơn Binary Heap
    -   `rc_binomial_heap_tag`: Binomial Heap đếm dư (Redundant Counter Binomial Heap)
    -   `thin_heap_tag`: Một tag có độ phức tạp mọi thao tác giống Fibonacci Heap ngoại trừ thao tác hợp nhất
-   `Allocator`: Bộ cấp phát bộ nhớ, do rất ít khi xuất hiện trong OI nên không giải thích ở đây

Vì bài viết này chỉ dành cho các bạn học lập trình thi đấu, nên đối với bốn tag sau chỉ giới thiệu sơ lược về độ phức tạp, còn tag đầu tiên sẽ giới thiệu các hàm thành viên và cách sử dụng.

Qua thử nghiệm các thao tác cơ bản của heap trên máy cá nhân của tác giả (Core i5 @3.1 GHz trên macOS), kết hợp với kiểm thử độ phức tạp và kiểm thử Dijkstra chính thức của GNU, đều cho thấy:
Ít nhất đối với các OIer, bốn tag ngoài Pairing Heap đều khá vô dụng — hoặc là không dùng được, hoặc là hằng số lớn đến mức thua cả `std`, thậm chí có khả năng gây MLE, vì vậy ở đây chỉ khuyến nghị dùng Pairing Heap mặc định. Tương tự, Pairing Heap cũng ưu việt hơn `make_heap()` trong thư viện `algorithm`.

## Cách khởi tạo

Cần chỉ rõ namespace vì tên lớp trùng với `std`.

```cpp
// __gnu_pbds::priority_queue<int>;
// __gnu_pbds::priority_queue<int, greater<int>>;
// __gnu_pbds::priority_queue<int, greater<int>, pairing_heap_tag>;
__gnu_pbds::priority_queue<int>::point_iterator id;  // Point-type iterator
// Cả khi modify và push đều trả về một point_iterator, phần dưới sẽ trình bày
// chi tiết cách dùng
id = q.push(1);
```

## Hàm thành viên

-   `push()`: Đẩy một phần tử vào heap, trả về iterator tại vị trí của phần tử đó.
-   `pop()`: Xóa phần tử ở đỉnh heap.
-   `top()`: Trả về phần tử ở đỉnh heap.
-   `size()` Trả về số lượng phần tử.
-   `empty()` Trả về heap có rỗng hay không.
-   `modify(point_iterator, const key)`: Sửa `key` tại vị trí iterator thành `key` được truyền vào, và sắp xếp lại cấu trúc lưu trữ bên dưới.
-   `erase(point_iterator)`: Xóa khóa tại vị trí iterator khỏi heap.
-   `join(__gnu_pbds::priority_queue &other)`: Hợp nhất `other` vào `*this` và làm rỗng `other`.

Tag được sử dụng quyết định độ phức tạp thời gian của từng thao tác:

|                        | push                                           | pop                                            | modify                                         | erase                                          | Join              |
| ---------------------- | ---------------------------------------------- | :--------------------------------------------- | ---------------------------------------------- | ---------------------------------------------- | ----------------- |
| `pairing_heap_tag`     | $O(1)$                                         | Tệ nhất $\Theta(n)$ Khấu hao $\Theta(\log(n))$ | Tệ nhất $\Theta(n)$ Khấu hao $\Theta(\log(n))$ | Tệ nhất $\Theta(n)$ Khấu hao $\Theta(\log(n))$ | $O(1)$            |
| `binary_heap_tag`      | Tệ nhất $\Theta(n)$ Khấu hao $\Theta(\log(n))$ | Tệ nhất $\Theta(n)$ Khấu hao $\Theta(\log(n))$ | $\Theta(n)$                                    | $\Theta(n)$                                    | $\Theta(n)$       |
| `binomial_heap_tag`    | Tệ nhất $\Theta(\log(n))$ Khấu hao $O(1)$      | $\Theta(\log(n))$                              | $\Theta(\log(n))$                              | $\Theta(\log(n))$                              | $\Theta(\log(n))$ |
| `rc_binomial_heap_tag` | $O(1)$                                         | $\Theta(\log(n))$                              | $\Theta(\log(n))$                              | $\Theta(\log(n))$                              | $\Theta(\log(n))$ |
| `thin_heap_tag`        | $O(1)$                                         | Tệ nhất $\Theta(n)$ Khấu hao $\Theta(\log(n))$ | Tệ nhất $\Theta(\log(n))$ Khấu hao $O(1)$      | Tệ nhất $\Theta(n)$ Khấu hao $\Theta(\log(n))$ | $\Theta(n)$       |

## Ví dụ

```cpp
#include <algorithm>
#include <cstdio>
#include <ext/pb_ds/priority_queue.hpp>
#include <iostream>
using namespace __gnu_pbds;
// Do hướng tới OIer, bài viết lấy heap thường dùng: pairing_heap_tag làm ví dụ
// mẫu Để trải nghiệm đọc tốt hơn, định nghĩa alias như sau:
using pair_heap = __gnu_pbds::priority_queue<int>;
pair_heap q1;  // Max-heap, Pairing Heap
pair_heap q2;
pair_heap::point_iterator id;  // Một iterator

int main() {
  id = q1.push(1);
  // Các phần tử trong heap: [1];
  for (int i = 2; i <= 5; i++) q1.push(i);
  // Các phần tử trong heap: [1, 2, 3, 4, 5];
  std::cout << q1.top() << std::endl;
  // Kết quả in ra: 5;
  q1.pop();
  // Các phần tử trong heap: [1, 2, 3, 4];
  id = q1.push(10);
  // Các phần tử trong heap: [1, 2, 3, 4, 10];
  q1.modify(id, 1);
  // Các phần tử trong heap: [1, 1, 2, 3, 4];
  std::cout << q1.top() << std::endl;
  // Kết quả in ra: 4;
  q1.pop();
  // Các phần tử trong heap: [1, 1, 2, 3];
  id = q1.push(7);
  // Các phần tử trong heap: [1, 1, 2, 3, 7];
  q1.erase(id);
  // Các phần tử trong heap: [1, 1, 2, 3];
  q2.push(1), q2.push(3), q2.push(5);
  // Phần tử trong q1: [1, 1, 2, 3], phần tử trong q2: [1, 3, 5];
  q2.join(q1);
  // q1 không còn phần tử, phần tử trong q2: [1, 1, 1, 2, 3, 3, 5];
}
```

## Đảm bảo tính hợp lệ của iterator trong \_\_gnu\_pbds（invalidation\_guarantee）

Trong ví dụ trên cũng như trong một số ứng dụng thực tế (chẳng hạn dùng heap của pb-ds trong chương này để cài đặt các thuật toán như đường đi ngắn nhất một nguồn), thường xuyên cần lưu trữ và sử dụng iterator của heap (như `__gnu_pbds::priority_queue<int>::point_iterator`, v.v.).

Các tham số Tag khác nhau của `__gnu_pbds::priority_queue` tương ứng với các cách cài đặt bên dưới khác nhau, nên điều kiện mất hiệu lực của iterator cũng khác nhau. Theo thiết kế của thư viện \_\_gnu\_pbds, có ba trường hợp dẫn xuất từ trên xuống dưới như sau:

1.  Đảm bảo vô hiệu hóa cơ bản（basic\_invalidation\_guarantee）: tức là khi không chỉnh sửa container, point-type iterator（point\_iterator）, con trỏ và tham chiếu（key/value）**vẫn giữ** hiệu lực.

2.  Đảm bảo vô hiệu hóa theo điểm（point\_invalidation\_guarantee）: tức là sau khi **chỉnh sửa** container, point-type iterator（point\_iterator）, con trỏ và tham chiếu（key/value）chỉ cần phần tử tương ứng chưa bị xóa khỏi container thì **vẫn giữ** hiệu lực.

3.  Đảm bảo vô hiệu hóa theo phạm vi（range\_invalidation\_guarantee）: tức là sau khi **chỉnh sửa** container, ngoài tính chất của（2）, mọi range-type iterator（bao gồm giá trị trả về của `begin()` và `end()`）đều đúng; các Tag có đảm bảo vô hiệu hóa theo phạm vi gồm `rb_tree_tag` và `splay_tree_tag` dùng cho `__gnu_pbds::tree`, cũng như `pat_trie_tag` dùng cho `__gnu_pbds::trie`.

Từ kết quả chạy đoạn mã dưới đây có thể thấy, ngoại trừ `binary_heap_tag` thuộc `basic_invalidation_guarantee` khiến iterator bị mất hiệu lực sau khi chỉnh sửa, các loại còn lại đều thuộc `point_invalidation_guarantee`, đáp ứng được yêu cầu point-type iterator (point\_iterator) không bị mất hiệu lực sau khi chỉnh sửa.

```cpp
#include <iostream>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/priority_queue.hpp>
using namespace __gnu_pbds;
#include <cxxabi.h>

template <typename T>
void print_invalidation_guarantee() {
  using gute = typename __gnu_pbds::container_traits<T>::invalidation_guarantee;
  cout << abi::__cxa_demangle(typeid(gute).name(), 0, 0, 0) << endl;
}

int main() {
  using pairing =
      __gnu_pbds::priority_queue<int, greater<int>, pairing_heap_tag>;
  using binary = __gnu_pbds::priority_queue<int, greater<int>, binary_heap_tag>;
  using binomial =
      __gnu_pbds::priority_queue<int, greater<int>, binomial_heap_tag>;
  using rc_binomial =
      __gnu_pbds::priority_queue<int, greater<int>, rc_binomial_heap_tag>;
  using thin = __gnu_pbds::priority_queue<int, greater<int>, thin_heap_tag>;
  print_invalidation_guarantee<pairing>();
  print_invalidation_guarantee<binary>();
  print_invalidation_guarantee<binomial>();
  print_invalidation_guarantee<rc_binomial>();
  print_invalidation_guarantee<thin>();
  return 0;
}
```
