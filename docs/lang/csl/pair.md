author: sbofgayschool

`std::pair` là một class template (khuôn mẫu lớp) được định nghĩa trong thư viện chuẩn. Nó được dùng để liên kết hai biến lại với nhau tạo thành một "cặp" (pair), và kiểu dữ liệu của hai biến này có thể khác nhau.

??? note "Class template"
    Class template (khuôn mẫu lớp) bản thân nó không phải là một lớp, mà là một "khuôn mẫu" có thể tạo ra **các lớp khác nhau** dựa trên **các kiểu dữ liệu khác nhau**.
    
    Khi sử dụng, trình biên dịch sẽ sinh ra lớp tương ứng dựa trên kiểu dữ liệu được truyền vào, sau đó mới tạo thực thể (instance) tương ứng.
    
    Template là một tính năng ngôn ngữ tương đối nâng cao của C++, hầu như không xuất hiện trong các kỳ thi tin học. Nếu bạn quan tâm đến chủ đề này, có thể đọc thêm cuốn *C++ Primer* để tìm hiểu kiến thức C++ sâu hơn.

Bằng cách sử dụng `pair` một cách linh hoạt, bạn có thể dễ dàng xử lý các tình huống **cần đóng gói để lưu trữ và xử lý các dữ liệu có liên quan với nhau**.

??? note "Struct"
    So với `struct` tự định nghĩa, `pair` không cần định nghĩa thêm cấu trúc hay nạp chồng toán tử, do đó việc sử dụng đơn giản hơn nhiều.
    
    Tuy nhiên, việc đặt tên biến trong `struct` tự định nghĩa thường rõ ràng hơn (`pair` chỉ có thể truy cập hai biến chứa bên trong bằng `first` và `second`). Đồng thời, nếu cần liên kết từ ba biến trở lên, sử dụng `struct` tự định nghĩa sẽ phù hợp hơn.

## Cách sử dụng

### Khởi tạo

Có thể khởi tạo trực tiếp `pair` ngay khi khai báo.

```cpp
pair<int, double> p0(1, 2.0);
```

Cũng có thể khai báo trước rồi gán giá trị sau để hoàn thành việc khởi tạo `pair`.

```cpp
pair<int, double> p1;
p1.first = 1;
p1.second = 2.0;
```

Ngoài ra có thể dùng hàm `std::make_pair`. Hàm này nhận vào hai biến và trả về một `pair` gồm hai biến đó.

```cpp
pair<int, double> p2 = make_pair(1, 2.0);
```

Một cách thường dùng là sử dụng macro `#define mp make_pair` để rút gọn `make_pair` vốn hơi dài thành `mp`.

Từ C++11 trở về sau, `make_pair` có thể kết hợp với `auto` để tránh việc phải khai báo kiểu dữ liệu tường minh.

```cpp
auto p3 = make_pair(1, 2.0);
```

Về cách sử dụng `auto` trong lập trình thi đấu, xem phần giải thích tại [Iterator](./iterator.md).

### Truy cập

Thông qua hai biến thành viên `first` và `second`, có thể truy cập hai biến được chứa trong `pair`.

```cpp
int i = p0.first;
double d = p0.second;
```

Cũng có thể thay đổi giá trị của chúng.

```cpp
p1.first++;
```

### So sánh

`pair` đã định nghĩa sẵn tất cả các toán tử so sánh, bao gồm `<`, `>`, `<=`, `>=`, `==`, `!=`. Tất nhiên, điều này đòi hỏi kiểu dữ liệu của hai biến tạo nên `pair` phải có định nghĩa toán tử `==` và/hoặc `<`.

Trong đó, bốn toán tử `<`, `>`, `<=`, `>=` sẽ so sánh biến thứ nhất của hai `pair` trước; nếu biến thứ nhất bằng nhau thì mới so sánh tiếp biến thứ hai.

```cpp
if (p2 >= p3) {
  cout << "do something here" << endl;
}
```

Vì `pair` đã định nghĩa sẵn `<` và `==` thường dùng trong STL, nó có thể phối hợp rất tốt với các hàm hoặc cấu trúc dữ liệu STL khác. Ví dụ, `pair` có thể dùng làm kiểu dữ liệu cho `priority_queue`.

```cpp
priority_queue<pair<int, double>> q;
```

### Gán và hoán đổi

Có thể gán giá trị của một `pair` cho một `pair` khác có cùng kiểu.

```cpp
p0 = p1;
```

Cũng có thể dùng hàm `swap` để hoán đổi giá trị của hai `pair`.

```cpp
swap(p0, p1);
p2.swap(p3);
```

## Ví dụ ứng dụng

### Rời rạc hóa (Discretization)

`pair` có thể thực hiện rời rạc hóa một cách dễ dàng.

Ta có thể tạo một mảng `pair`, đặt giá trị dữ liệu gốc làm biến thứ nhất của mỗi `pair` và vị trí ban đầu của dữ liệu gốc làm biến thứ hai. Sau khi sắp xếp, ta gán thứ hạng của giá trị dữ liệu gốc (vị trí của giá trị đó sau khi sắp xếp) vào đúng vị trí ban đầu của nó.

```cpp
// a là dữ liệu gốc
pair<int, int> a[MAXN];
// ai là dữ liệu sau khi rời rạc hóa
int ai[MAXN];
for (int i = 0; i < n; i++) {
  // first là giá trị dữ liệu gốc, second là vị trí ban đầu của dữ liệu gốc
  scanf("%d", &a[i].first);
  a[i].second = i;
}
// Sắp xếp
sort(a, a + n);
for (int i = 0; i < n; i++) {
  // Gán thứ hạng của giá trị đó vào vị trí ban đầu của nó
  ai[a[i].second] = i;
}
```

### Dijkstra

Như đã đề cập trước đó, `pair` có thể dùng làm kiểu dữ liệu cho `priority_queue`.

Do đó, trong thuật toán Dijkstra tối ưu bằng heap, ta có thể dùng `pair` cùng `priority_queue` để quản lý các đỉnh, với khoảng cách hiện tại từ đỉnh xuất phát đến đỉnh đó làm biến thứ nhất và chỉ số đỉnh làm biến thứ hai.

```cpp
priority_queue<pair<int, int>, std::vector<pair<int, int>>,
               std::greater<pair<int, int>>>
    q;
... while (!q.empty()) {
  // dis là khoảng cách từ đỉnh xuất phát đến đỉnh khi đưa vào heap, i là chỉ số
  // đỉnh
  int dis = q.top().first, i = q.top().second;
  q.pop();
  ...
}
```

### pair và map

`map` là cấu trúc dữ liệu lưu trữ các cặp khóa-giá trị (key-value) trong C++. Trong nhiều trường hợp, các cặp khóa-giá trị lưu trong `map` được biểu diễn ra bên ngoài thông qua `pair`.

```cpp
map<int, double> m;
m.insert(make_pair(1, 2.0));
```

Để biết thêm thông tin về `map`, vui lòng xem các phần liên quan trong [Associative Container](./associative-container.md) và [Unordered Associative Container](./unordered-container.md).
