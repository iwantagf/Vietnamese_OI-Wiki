author: Xeonacid, ksyx, Early0v0

## Ngăn xếp

[Ngăn xếp](../../ds/stack.md) trong STL (`std::stack`) là một container adapter hoạt động theo nguyên tắc vào sau ra trước (Last In, First Out - LIFO), chỉ hỗ trợ truy vấn hoặc xóa phần tử được thêm vào sau cùng (phần tử đỉnh ngăn xếp), không hỗ trợ truy cập ngẫu nhiên, và để đảm bảo tính thứ tự nghiêm ngặt của dữ liệu, nó không hỗ trợ iterator.

### Tệp tiêu đề

```cpp
#include <stack>
```

### Định nghĩa

```cpp
std::stack<TypeName>
    s;  // Sử dụng container nền mặc định là deque, kiểu dữ liệu là TypeName
std::stack<TypeName, Container> s;  // Sử dụng Container làm container nền
std::stack<TypeName> s2(s1);        // Sao chép s1 để khởi tạo s2
```

### Hàm thành viên

**Tất cả các hàm sau đều có độ phức tạp hằng số**

-   `top()` Truy cập phần tử ở đỉnh ngăn xếp (nếu ngăn xếp rỗng sẽ gây lỗi tại đây)
-   `push(x)` Chèn phần tử x vào ngăn xếp
-   `pop()` Xóa phần tử ở đỉnh ngăn xếp
-   `size()` Truy vấn số lượng phần tử trong container
-   `empty()` Kiểm tra container có rỗng hay không

### Ví dụ đơn giản

```cpp
std::stack<int> s1;
s1.push(2);
s1.push(1);
std::stack<int> s2(s1);
s1.pop();
std::cout << s1.size() << " " << s2.size() << std::endl;  // 1 2
std::cout << s1.top() << " " << s2.top() << std::endl;    // 2 1
s1.pop();
std::cout << s1.empty() << " " << s2.empty() << std::endl;  // 1 0
```

## Hàng đợi

[Hàng đợi](../../ds/queue.md) trong STL (`std::queue`) là một container adapter hoạt động theo nguyên tắc vào trước ra trước (First In, First Out - FIFO), chỉ hỗ trợ truy vấn hoặc xóa phần tử được thêm vào đầu tiên (phần tử đầu hàng đợi), không hỗ trợ truy cập ngẫu nhiên, và để đảm bảo tính thứ tự nghiêm ngặt của dữ liệu, nó không hỗ trợ iterator.

### Tệp tiêu đề

```cpp
#include <queue>
```

### Định nghĩa

```cpp
std::queue<TypeName>
    q;  // Sử dụng container nền mặc định là deque, kiểu dữ liệu là TypeName
std::queue<TypeName, Container> q;  // Sử dụng Container làm container nền

std::queue<TypeName> q2(q1);  // Sao chép q1 để khởi tạo q2
```

### Hàm thành viên

**Tất cả các hàm sau đều có độ phức tạp hằng số**

-   `front()` Truy cập phần tử đầu hàng đợi (nếu hàng đợi rỗng sẽ gây lỗi tại đây)
-   `push(x)` Chèn phần tử x vào hàng đợi
-   `pop()` Xóa phần tử đầu hàng đợi
-   `size()` Truy vấn số lượng phần tử trong container
-   `empty()` Kiểm tra container có rỗng hay không

### Ví dụ đơn giản

```cpp
std::queue<int> q1;
q1.push(2);
q1.push(1);
std::queue<int> q2(q1);
q1.pop();
std::cout << q1.size() << " " << q2.size() << std::endl;    // 1 2
std::cout << q1.front() << " " << q2.front() << std::endl;  // 1 2
q1.pop();
std::cout << q1.empty() << " " << q2.empty() << std::endl;  // 1 0
```

## Hàng đợi ưu tiên

Hàng đợi ưu tiên `std::priority_queue` là một loại [Heap](../../ds/heap.md), thường là [Binary Heap](../../ds/binary-heap.md).

### Tệp tiêu đề

```cpp
#include <queue>
```

### Định nghĩa

```cpp
std::priority_queue<TypeName> q;  // Kiểu dữ liệu là TypeName
std::priority_queue<TypeName, Container>
    q;  // Sử dụng Container làm container nền
std::priority_queue<TypeName, Container, Compare> q;
// Sử dụng Container làm container nền, sử dụng Compare làm kiểu so sánh

// Mặc định sử dụng container nền là vector
// Kiểu so sánh là less<TypeName> (lúc này top() trả về giá trị lớn nhất)
// Nếu muốn top() trả về giá trị nhỏ nhất, có thể đặt kiểu so sánh là
// greater<TypeName> Lưu ý: không được bỏ qua Container để truyền trực tiếp
// Compare

// Từ C++11 trở đi, nếu dùng hàm lambda để tùy chỉnh Compare
// thì cần truyền nó làm tham số cho hàm tạo, ví dụ:
auto cmp = [](const std::pair<int, int> &l, const std::pair<int, int> &r) {
  return l.second < r.second;
};
std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>,
                    decltype(cmp)>
    pq(cmp);
```

### Hàm thành viên

**Tất cả các hàm sau đều có độ phức tạp hằng số**

-   `top()` Truy cập phần tử ở đỉnh heap (lúc này hàng đợi ưu tiên không được rỗng)
-   `empty()` Kiểm tra container có rỗng hay không
-   `size()` Truy vấn số lượng phần tử trong container

**Tất cả các hàm sau đều có độ phức tạp logarit**

-   `push(x)` Chèn phần tử và sắp xếp lại container nền
-   `pop()` Xóa phần tử ở đỉnh heap (lúc này hàng đợi ưu tiên không được rỗng)

### Ví dụ đơn giản

```cpp
std::priority_queue<int> q1;
std::priority_queue<int, std::vector<int>> q2;
// Từ C++11 có thể bỏ khoảng trắng
std::priority_queue<int, std::deque<int>, std::greater<int>> q3;
// q3 là min-heap
for (int i = 1; i <= 5; i++) q1.push(i);
// Các phần tử trong q1 : [1, 2, 3, 4, 5]
std::cout << q1.top() << std::endl;
// Kết quả đầu ra : 5
q1.pop();
// Các phần tử trong heap : [1, 2, 3, 4]
std::cout << q1.size() << std::endl;
// Kết quả đầu ra : 4
for (int i = 1; i <= 5; i++) q3.push(i);
// Các phần tử trong q3 : [1, 2, 3, 4, 5]
std::cout << q3.top() << std::endl;
// Kết quả đầu ra : 1
```
