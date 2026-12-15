author: HeRaNO, konnyakuxzy, littlefrog

![](./images/block-list.svg)

Danh sách liên kết khối trông đại khái như thế này……

Danh sách liên kết khối là một danh sách liên kết mà mỗi nút trỏ đến một mảng.
Chúng ta chia mảng ban đầu có độ dài $n$ thành $\sqrt{n}$ nút, mỗi nút tương ứng với một mảng có kích thước $\sqrt{n}$.
Vì vậy, chúng ta định nghĩa cấu trúc (struct) như sau, xem mã nguồn bên dưới.
Trong đó `sqn` biểu thị `sqrt(n)` tức $\sqrt{n}$, `pb` biểu thị `push_back`, tức là thêm một phần tử vào trong `node` này.

???+ note "Cài đặt"
    ```cpp
    struct node {
      node* nxt;
      int size;
      char d[(sqn << 1) + 5];
    
      node() { size = 0, nxt = NULL, memset(d, 0, sizeof(d)); }
    
      void pb(char c) { d[size++] = c; }
    };
    ```

Danh sách liên kết khối ít nhất phải hỗ trợ: tách (split), chèn (insert), tìm kiếm (find).
Tách là gì? Tách là chia một `node` thành hai `node` nhỏ hơn để đảm bảo kích thước của mỗi `node` đều gần bằng $\sqrt{n}$ (nếu không có thể suy biến thành mảng thông thường). Khi kích thước của một `node` vượt quá $2\times \sqrt{n}$, ta thực hiện thao tác tách.

Thao tác tách thực hiện như thế nào? Đầu tiên tạo một nút mới, sau đó `copy` $\sqrt{n}$ giá trị cuối của nút bị tách sang nút mới, rồi xóa $\sqrt{n}$ giá trị cuối của nút bị tách (`size--`), cuối cùng chèn nút mới vào ngay sau nút bị tách là được.

Độ phức tạp của mọi thao tác trên danh sách liên kết khối đều là $\sqrt{n}$.

Còn một điều nữa cần nói.
Khi các phần tử được chèn (hoặc xóa), $n$ sẽ thay đổi và $\sqrt{n}$ cũng sẽ thay đổi. Như vậy kích thước khối sẽ biến đổi, chẳng lẽ chúng ta lại phải duy trì kích thước khối mỗi lần hay sao?

Thực ra không cần thiết, chỉ cần đặt $\sqrt{n}$ là một giá trị cố định. Ví dụ, giới hạn của đề bài là $10^6$, vậy thì đặt $\sqrt{n}$ là một hằng số có kích thước $10^3$ và không cần thay đổi nó.

```cpp
list<vector<char>> orz_list;
```

## `rope` trong libstdc++

### Giới thiệu và thư viện

`rope` trong libstdc++ cũng đóng vai trò như danh sách liên kết khối, nó được cài đặt bằng Persistent Balanced Tree, có thể thực hiện truy cập ngẫu nhiên cũng như các thao tác chèn, xóa phần tử.

Do `rope` không được cài đặt bằng danh sách liên kết khối nên độ phức tạp thời gian của nó khác với danh sách liên kết khối mà giống với Persistent Balanced Tree (tức $O(\log n)$).

Cách khai báo thư viện như sau:

```cpp
#include <ext/rope>
using namespace __gnu_cxx;
```

???+ warning "Về các hàm thư viện bắt đầu bằng dấu gạch dưới kép"
    Trong OI, việc có được phép sử dụng các hàm thư viện bắt đầu bằng dấu gạch dưới kép hay không từng không chắc chắn. Trong [Thông báo bổ sung về giới hạn sử dụng ngôn ngữ lập trình trong các hoạt động thuộc chuỗi giải NOI](https://www.noi.cn/xw/2021-09-01/735729.shtml) do CCF công bố năm 2021 có đề cập: "Cho phép sử dụng các hàm thư viện hoặc macro bắt đầu bằng dấu gạch dưới, ngoại trừ các hàm thư viện và macro có thao tác bị cấm rõ ràng". Do đó, `rope` hiện có thể sử dụng bình thường trong OI.

### Các thao tác cơ bản

|           Thao tác           |                          Tác dụng                          |
| :--------------------------: | :--------------------------------------------------------: |
|         `rope<int> a`        | Khởi tạo `rope` (rất giống với các container như `vector`) |
|       `a.push_back(x)`       |                Thêm phần tử `x` vào cuối `a`               |
|      `a.insert(pos, x)`      |        Thêm phần tử `x` vào vị trí thứ `pos` của `a`       |
|       `a.erase(pos, x)`      |        Xóa `x` phần tử tại vị trí thứ `pos` của `a`        |
|     `a.at(x)` hoặc `a[x]`    |              Truy cập phần tử thứ `x` của `a`              |
| `a.length()` hoặc `a.size()` |                   Lấy kích thước của `a`                   |

## Bài tập ví dụ

[POJ2887 Big String](http://poj.org/problem?id=2887)

Lời giải:
Bài mẫu rất đơn giản. Mã nguồn như sau:

```cpp
--8<-- "docs/ds/code/block-list/block-list_1.cpp"
```
