Trang này giới thiệu các cấu trúc dữ liệu liên quan đến hàng đợi và ứng dụng của chúng.

![](./images/queue.svg)

## Giới thiệu

Hàng đợi (queue) là một danh sách có tính chất "phần tử vào hàng đợi trước chắc chắn sẽ ra khỏi hàng đợi trước". Do tính chất này, hàng đợi thường được gọi là danh sách vào trước ra trước (first in first out), viết tắt là danh sách FIFO.

## Cài đặt

### Mô phỏng hàng đợi bằng mảng

Thông thường ta dùng một mảng để mô phỏng hàng đợi và dùng hai biến để đánh dấu đầu và cuối của hàng đợi.

```cpp
int q[SIZE], ql = 1, qr;
```

Mã nguồn tương ứng với các thao tác trên hàng đợi như sau:

-   Chèn phần tử: `q[++qr] = x;`
-   Xóa phần tử: `ql++;`
-   Truy cập đầu hàng đợi: `q[ql]`
-   Truy cập cuối hàng đợi: `q[qr]`
-   Làm rỗng hàng đợi: `ql = 1; qr = 0;`

??? example "[Luogu B3616【Mẫu】Hàng đợi](https://www.luogu.com.cn/problem/B3616) Cài đặt tham khảo mô phỏng bằng mảng"
    ```cpp
    --8<-- "docs/ds/code/queue/queue_1.cpp"
    ```

### Mô phỏng hàng đợi bằng hai ngăn xếp

Còn một phương pháp ít phổ biến hơn là sử dụng hai [ngăn xếp](./stack.md) để mô phỏng một hàng đợi.

Phương pháp này sử dụng hai ngăn xếp $F$ và $S$ để mô phỏng một hàng đợi, trong đó $F$ là ngăn xếp ở cuối hàng đợi, $S$ đại diện cho ngăn xếp ở đầu hàng đợi, hỗ trợ thao tác push (chèn vào cuối hàng đợi) và pop (lấy ra từ đầu hàng đợi):

-   push: chèn vào ngăn xếp $F$.
-   pop: nếu $S$ không rỗng, lấy phần tử ra khỏi $S$; nếu không, chuyển ngược các phần tử của $F$ sang $S$ (thực chất là lần lượt lấy từng phần tử ra khỏi $F$ rồi đẩy vào $S$, sau khi xong thứ tự đầu cuối sẽ đảo ngược), rồi lấy phần tử ra khỏi $S$.

Dễ dàng chứng minh rằng mỗi phần tử chỉ được đưa vào/chuyển sang/lấy ra một lần, độ phức tạp khấu hao là $O(1)$.

??? example "[Luogu B3616【Mẫu】Hàng đợi](https://www.luogu.com.cn/problem/B3616) Cài đặt tham khảo mô phỏng bằng hai ngăn xếp"
    ```cpp
    --8<-- "docs/ds/code/queue/queue_2.cpp"
    ```

## Hàng đợi trong C++ STL

C++ cung cấp một container `std::queue` trong STL, trước khi sử dụng cần khai báo thư viện `<queue>`.

???+ info "Định nghĩa `queue` trong STL"
    ```cpp
    // clang-format off
    template<
        class T,
        class Container = std::deque<T>
    > class queue;
    ```
    
    `T` là kiểu dữ liệu cần lưu trữ trong queue.
    
    `Container` là kiểu container nền được dùng để lưu trữ các phần tử. Container này phải cung cấp các hàm sau với ngữ nghĩa thông thường:
    
    -   `back()`
    -   `front()`
    -   `push_back()`
    -   `pop_front()`
    
    Các container STL `std::deque` và `std::list` đáp ứng các yêu cầu này. Nếu không chỉ định, mặc định sẽ sử dụng `std::deque` làm container nền.

Container `queue` trong STL cung cấp một loạt các hàm thành viên để gọi. Trong đó các hàm thường dùng gồm:

-   Truy cập phần tử
    -   `q.front()` trả về phần tử ở đầu hàng đợi
    -   `q.back()` trả về phần tử ở cuối hàng đợi
-   Chỉnh sửa
    -   `q.push()` chèn phần tử vào cuối hàng đợi
    -   `q.pop()` loại bỏ phần tử ở đầu hàng đợi
-   Dung lượng
    -   `q.empty()` hàng đợi có rỗng hay không
    -   `q.size()` trả về số lượng phần tử trong hàng đợi

Ngoài ra, `queue` còn cung cấp một số toán tử. Thường dùng nhất là sử dụng toán tử gán `=` để gán giá trị cho `queue`, ví dụ:

```cpp
std::queue<int> q1, q2;

// Chèn 1 vào cuối hàng đợi q1
q1.push(1);

// Gán q1 cho q2
q2 = q1;

// Xuất phần tử đầu hàng đợi q2
std::cout << q2.front() << std::endl;
// Kết quả: 1
```

## Hàng đợi đặc biệt

### Hàng đợi hai đầu

Hàng đợi hai đầu (deque) là một hàng đợi có thể chèn hoặc xóa phần tử ở cả đầu và cuối hàng đợi. Nó tương đương với sự kết hợp chức năng của ngăn xếp và hàng đợi. Cụ thể, hàng đợi hai đầu hỗ trợ 4 thao tác:

-   Chèn một phần tử vào đầu hàng đợi
-   Chèn một phần tử vào cuối hàng đợi
-   Xóa một phần tử ở đầu hàng đợi
-   Xóa một phần tử ở cuối hàng đợi

Cách mô phỏng hàng đợi hai đầu bằng mảng giống với hàng đợi thông thường.

Tương tự, cũng có thể sử dụng ý tưởng mô phỏng hàng đợi bằng hai ngăn xếp để duy trì hàng đợi hai đầu, nhưng cần lưu ý rằng khi một ngăn xếp rỗng, việc truy vấn xen kẽ đầu và cuối hàng đợi sẽ làm phân tích khấu hao bị mất hiệu lực. Hãy xét việc khi di chuyển, chỉ chuyển một nửa số phần tử của ngăn xếp không rỗng sang ngăn xếp rỗng và giữ nguyên tính chất của ngăn xếp đầu và ngăn xếp cuối; khi xử lý như vậy vẫn có thể đạt được thời gian khấu hao hằng số cho việc chèn và xóa.

??? note "Chứng minh ngắn gọn"
    Do thao tác chèn chỉ đóng góp độ phức tạp hằng số, bây giờ ta xét thao tác lấy phần tử ra. Giả sử ban đầu trong hàng đợi có $m$ phần tử, dưới đây ta tính độ phức tạp thời gian để lấy tất cả phần tử ra (bất kể ở đầu hay cuối). Khi đó độ phức tạp của lần cân bằng đầu tiên là $O(m)$. Sau đó hai ngăn xếp mỗi bên có $\frac{m}{2}$ phần tử. Lúc này cần thời gian $O(\frac{m}{2})$ để làm rỗng một trong hai ngăn xếp, rồi lại có thể kích hoạt một thao tác cân bằng có độ phức tạp $O(\frac{m}{2})$, cứ tiếp tục như vậy cho đến khi tất cả phần tử được lấy ra. Do đó, tổng độ phức tạp của cách làm này là
    
    $$
    T(m)=T\left(\frac{m}{2}\right)+O(m)
    $$
    
    Theo định lý thợ, giải được $T(m)=O(m)$. Vì vậy, độ phức tạp của cách duy trì này vẫn là hằng số khấu hao.

??? example "[Luogu B3656【Mẫu】Hàng đợi hai đầu 1](https://www.luogu.com.cn/problem/B3656) Cài đặt tham khảo"
    ```cpp
    --8<-- "docs/ds/code/queue/queue_3.cpp"
    ```

#### Hàng đợi hai đầu trong C++ STL

C++ trong STL cũng cung cấp một container `std::deque`, trước khi sử dụng cần khai báo thư viện `<deque>`.

??? info "Định nghĩa `deque` trong STL"
    ```cpp
    // clang-format off
    template<
        class T,
        class Allocator = std::allocator<T>
    > class deque;
    ```
    
    `T` là kiểu dữ liệu cần lưu trữ trong deque.
    
    `Allocator` là bộ cấp phát, ở đây không giải thích thêm, thông thường giữ nguyên mặc định là được.

Container `deque` trong STL cung cấp một loạt các hàm thành viên để gọi. Trong đó các hàm thường dùng gồm:

-   Truy cập phần tử
    -   `q.front()` trả về phần tử ở đầu hàng đợi
    -   `q.back()` trả về phần tử ở cuối hàng đợi
-   Chỉnh sửa
    -   `q.push_back()` chèn phần tử vào cuối hàng đợi
    -   `q.pop_back()` loại bỏ phần tử ở cuối hàng đợi
    -   `q.push_front()` chèn phần tử vào đầu hàng đợi
    -   `q.pop_front()` loại bỏ phần tử ở đầu hàng đợi
    -   `q.insert()` chèn phần tử vào trước vị trí chỉ định (truyền vào iterator và phần tử)
    -   `q.erase()` xóa phần tử tại vị trí chỉ định (truyền vào iterator)
-   Dung lượng
    -   `q.empty()` hàng đợi có rỗng hay không
    -   `q.size()` trả về số lượng phần tử trong hàng đợi

Ngoài ra, `deque` còn cung cấp một số toán tử. Trong đó các toán tử thường dùng gồm:

-   Sử dụng toán tử gán `=` để gán giá trị cho `deque`, tương tự `queue`.
-   Sử dụng `[]` để truy cập phần tử, tương tự `vector`.

Thư viện `<queue>` còn cung cấp hàng đợi ưu tiên `std::priority_queue`, vì nó gần giống với [Heap](./heap.md) hơn nên không giới thiệu chi tiết ở đây.

#### Hàng đợi hai đầu trong Python

Trong Python, container cho hàng đợi hai đầu được cung cấp bởi `collections.deque`.

Ví dụ như sau:

???+ note "Cài đặt"
    ```python
    from collections import deque
    
    # Tạo mới một deque và khởi tạo nội dung là [1, 2, 3]
    queue = deque([1, 2, 3])
    
    # Chèn phần tử 4 vào cuối hàng đợi
    queue.append(4)
    
    # Chèn phần tử 0 vào đầu hàng đợi
    queue.appendleft(0)
    
    # Truy cập hàng đợi
    # >>> queue
    # deque([0, 1, 2, 3, 4])
    ```

### Hàng đợi vòng

Việc mô phỏng hàng đợi bằng mảng dẫn đến một vấn đề: theo thời gian, toàn bộ hàng đợi sẽ dịch chuyển về phía cuối mảng; một khi chạm tới phần cuối cùng của mảng, ngay cả khi phần đầu mảng vẫn còn vị trí trống, việc đưa thêm phần tử vào hàng đợi vẫn sẽ gây ra tràn (hiện tượng trong mảng thực tế vẫn còn chỗ trống nhưng lại xảy ra tràn trên này gọi là "tràn giả").

Để giải quyết tràn giả, có thể tổ chức mảng lưu trữ các phần tử của hàng đợi thành một vòng tròn, coi vị trí có chỉ số 0 là phần tử kế tiếp của vị trí cuối cùng. Như vậy tạo thành hàng đợi vòng, phần tử kế tiếp của chỉ số `x` là `(x + 1) % SIZE`.

## Tài liệu tham khảo

1.  [std::queue - zh.cppreference.com](https://zh.cppreference.com/w/cpp/container/queue)
2.  [std::deque - zh.cppreference.com](https://zh.cppreference.com/w/cpp/container/deque)
