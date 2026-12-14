## Phân loại

![](images/container-1.svg)

### Container tuần tự

-   **Vector** (`vector`) Danh sách tuần tự có thể thêm phần tử hiệu quả ở cuối.
-   **Mảng** (`array`) **C++11**, danh sách tuần tự có độ dài cố định, lớp bọc đơn giản cho mảng kiểu C.
-   **Hàng đợi hai đầu** (`deque`) Danh sách tuần tự có thể thêm phần tử hiệu quả ở cả hai đầu.
-   **Danh sách liên kết đôi** (`list`) Danh sách liên kết có thể duyệt theo cả hai chiều.
-   **Danh sách liên kết đơn** (`forward_list`) Danh sách liên kết chỉ có thể duyệt theo một chiều.

### Container liên kết

-   **Tập hợp** (`set`) Container dùng để lưu trữ có thứ tự các phần tử **phân biệt**. Cài đặt của nó là cây đỏ-đen (Red-Black Tree) gồm các nút, mỗi nút chứa một phần tử, các nút được sắp xếp theo một vị từ (predicate) so sánh kích thước phần tử nào đó.
-   **Đa tập hợp** (`multiset`) Container dùng để lưu trữ có thứ tự các phần tử. Cho phép tồn tại các phần tử bằng nhau.
-   **Ánh xạ** (`map`) Tập hợp gồm các cặp {khóa, giá trị}, được sắp xếp theo một vị từ so sánh quan hệ thứ tự của khóa.
-   **Đa ánh xạ** (`multimap`) Đa tập hợp gồm các cặp {khóa, giá trị}, tức là ánh xạ cho phép các khóa có trường hợp bằng nhau.

???+ note "Vị từ ([**Predicate**](https://en.wikipedia.org/wiki/Predicate_%28mathematical_logic%29)) là gì?"
    Vị từ là hàm có giá trị trả về là đúng (true) hoặc sai (false). Trong các container của STL thường xuyên sử dụng vị từ, dùng làm tham số template.

### Container (liên kết) không có thứ tự

-   **(Đa) tập hợp không có thứ tự** (`unordered_set`/`unordered_multiset`) **C++11**, khác với `set`/`multiset` ở chỗ các phần tử không có thứ tự, chỉ quan tâm "phần tử có tồn tại hay không", được cài đặt bằng bảng băm (Hash).
-   **(Đa) ánh xạ không có thứ tự** (`unordered_map`/`unordered_multimap`) **C++11**, khác với `map`/`multimap` ở chỗ khóa (key) không có thứ tự, chỉ quan tâm đến "quan hệ tương ứng giữa khóa và giá trị", được cài đặt bằng bảng băm (Hash).

### Bộ điều hợp container

Bộ điều hợp container thực chất không phải là container. Chúng không có một số đặc điểm của container (ví dụ: có iterator, có hàm `clear()`...).

> "Bộ điều hợp là một cơ chế làm cho hành vi của một sự vật giống với hành vi của một sự vật khác", bộ điều hợp bọc lấy container, khiến nó thể hiện ra một hành vi khác.

-   **Ngăn xếp** (`stack`) Container vào sau ra trước (LIFO), mặc định là lớp bọc của hàng đợi hai đầu (`deque`).
-   **Hàng đợi** (`queue`) Container vào trước ra trước (FIFO), mặc định là lớp bọc của hàng đợi hai đầu (`deque`).
-   **Hàng đợi ưu tiên** (`priority_queue`) Một loại hàng đợi mà thứ tự của các phần tử được quyết định bởi một vị từ tác động lên các giá trị được lưu trữ, mặc định là lớp bọc của vector (`vector`).

## Điểm chung

### Khai báo container

Đều có dạng `containerName<typeName,...> name`, nhưng số lượng và hình thức của các tham số template (các tham số bên trong `<>`) sẽ thay đổi tùy theo từng container cụ thể.

Nguyên nhân bản chất: STL chính là "Thư viện mẫu chuẩn" (Standard Template Library), nên các container đều là lớp mẫu (template class).

### Iterator

Vui lòng tham khảo [Iterator](./iterator.md).

### Các hàm chung

`=`: Có toán tử gán và hàm tạo sao chép (copy constructor).

`begin()`: Trả về iterator trỏ tới phần tử đầu tiên.

`end()`: Trả về iterator trỏ tới phần tử đứng sau phần tử cuối cùng. `end()` không trỏ tới một phần tử nào, nhưng nó là phần tử kế tiếp của phần tử cuối cùng.

`size()`: Trả về số lượng phần tử bên trong container.

`max_size()`: Trả về số lượng phần tử tối đa mà container **về mặt lý thuyết** có thể lưu trữ. Thay đổi tùy theo loại container và kiểu biến được lưu trữ.

`empty()`: Trả về container có rỗng hay không.

`swap()`: Hoán đổi hai container.

`clear()`: Xóa sạch container.

`==`/`!=`/`<`/`>`/`<=`/`>=`: So sánh kích thước hai container theo **thứ tự từ điển**. (Khi so sánh kích thước phần tử, kiểu phần tử của `map` và `multimap` là `pair<const key, value>`; các container không có thứ tự không hỗ trợ `<`/`>`/`<=`/`>=`.)
