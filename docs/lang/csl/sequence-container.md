author: MingqiHuang, Xeonacid, greyqz, i-Yirannn, ChenZ01

## `vector`

`std::vector` là cấu trúc dữ liệu mảng (còn gọi là danh sách) **liền kề trong bộ nhớ** và **có độ dài thay đổi được** do STL cung cấp. Nó cung cấp thao tác chèn và xóa với độ phức tạp tuyến tính, cùng với truy cập ngẫu nhiên trong độ phức tạp hằng số.

### Tại sao nên sử dụng `vector`

Là một OIer, việc theo đuổi hiệu suất chương trình quan trọng hơn nhiều so với tính ổn định ở mức độ kỹ thuật phần mềm, trong khi `vector` do xử lý bộ nhớ động nên hiệu suất thời gian trong một số trường hợp thấp hơn mảng tĩnh, và càng tệ hơn khi máy chủ OJ không bật tối ưu hóa toàn phần. Vì vậy, khi lưu trữ dữ liệu thông thường, người ta thường không chọn `vector`. Dưới đây là một vài đặc tính xuất sắc của `vector`; khi cần các đặc tính này, `vector` sẽ giúp ích cho chúng ta rất nhiều.

#### `vector` có thể cấp phát bộ nhớ động

Trong nhiều trường hợp, chúng ta không thể mở sẵn không gian lớn như vậy từ trước (ví dụ: tiền xử lý các ước của mọi số từ 1\~n). Dù biết tổng lượng dữ liệu nằm trong mức bộ nhớ cho phép, nhưng từng phần dữ liệu đơn lẻ có thể rất lớn; lúc này cần dùng `vector` để kiểm soát lượng bộ nhớ tiêu thụ trong phạm vi phù hợp. `vector` cũng hỗ trợ mở rộng dung lượng động; khi bộ nhớ rất eo hẹp, đặc tính này sẽ phát huy tác dụng.

#### `vector` nạp chồng các toán tử so sánh và toán tử gán

`vector` nạp chồng sáu toán tử so sánh, thực hiện theo thứ tự từ điển, giúp chúng ta dễ dàng kiểm tra hai container có bằng nhau hay không (độ phức tạp tuyến tính theo kích thước container). Ví dụ, có thể dùng `vector<char>` để so sánh string (tất nhiên, dùng `std::string` vẫn nhanh và tiện hơn). Ngoài ra, `vector` cũng nạp chồng toán tử gán, giúp việc sao chép mảng trở nên thuận tiện hơn.

#### Khởi tạo `vector` tiện lợi

Do `vector` nạp chồng toán tử `=`, ta có thể dễ dàng gán toàn bộ `vector`. Ngoài ra, từ C++11 trở đi `vector` còn hỗ trợ [khởi tạo bằng danh sách](https://zh.cppreference.com/w/cpp/language/list_initialization), ví dụ `vector<int> data {1, 2, 3};`.

### Cách sử dụng `vector`

Dưới đây giới thiệu các cách dùng phổ biến, chi tiết [vui lòng xem tài liệu C++](https://zh.cppreference.com/w/cpp/container/vector).

#### Hàm tạo (Constructor)

Tham khảo các ví dụ trong đoạn mã sau (giả sử bạn đã `using` các kiểu liên quan trong không gian tên `std`):

```cpp
// 1. Tạo vector rỗng; độ phức tạp hằng số
vector<int> v0;
// 1+. Câu lệnh này đảm bảo khi chèn 3 phần tử đầu tiên vào vector sẽ có độ phức
// tạp thời gian hằng số
v0.reserve(3);
// 2. Tạo một vector có kích thước ban đầu là 3, giá trị mặc định của các phần
// tử là 0; độ phức tạp tuyến tính
vector<int> v1(3);
// 3. Tạo một vector có kích thước ban đầu là 3, giá trị mặc định của các phần
// tử là 2; độ phức tạp tuyến tính
vector<int> v2(3, 2);
// 4. Tạo một vector có kích thước ban đầu là 3, giá trị mặc định của các phần
// tử là 1, và sử dụng bộ cấp phát (allocator) của v2; độ phức tạp tuyến tính
vector<int> v3(3, 1, v2.get_allocator());
// 5. Tạo một vector v4 là bản sao của v2, các phần tử giống hệt v2; độ phức tạp
// tuyến tính
vector<int> v4(v2);
// 6. Tạo một vector v5 là bản sao của v4, nội dung là {v4[1], v4[2]}; độ phức
// tạp tuyến tính
vector<int> v5(v4.begin() + 1, v4.begin() + 3);
// 7. Di chuyển v2 sang vector v6 mới tạo mà không sao chép; độ phức tạp hằng
// số; cần C++11
vector<int> v6(std::move(v2));  // hoặc v6 = std::move(v2);
```

??? note "Mã kiểm thử"
    ```cpp
    // Dưới đây là mã kiểm thử, các bạn quan tâm có thể tự biên dịch và chạy thử
    // đoạn mã này.
    cout << "v1 = ";
    copy(v1.begin(), v1.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
    cout << "v2 = ";
    copy(v2.begin(), v2.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
    cout << "v3 = ";
    copy(v3.begin(), v3.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
    cout << "v4 = ";
    copy(v4.begin(), v4.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
    cout << "v5 = ";
    copy(v5.begin(), v5.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
    cout << "v6 = ";
    copy(v6.begin(), v6.end(), ostream_iterator<int>(cout, " "));
    cout << endl;
    ```

Có thể dùng các cách trên để khởi tạo một `vector`, đủ cho nhu cầu sử dụng của chúng ta.

#### Truy cập phần tử

`vector` cung cấp các phương thức truy cập phần tử sau:

1.  `at()`

    `v.at(pos)` trả về tham chiếu đến phần tử có chỉ số `pos` trong container. Nếu vượt quá giới hạn mảng sẽ ném ra ngoại lệ kiểu `std::out_of_range`.

2.  `operator[]`

    `v[pos]` trả về tham chiếu đến phần tử có chỉ số `pos` trong container. Không kiểm tra vượt quá giới hạn.

3.  `front()`

    `v.front()` trả về tham chiếu đến phần tử đầu tiên.

4.  `back()`

    `v.back()` trả về tham chiếu đến phần tử cuối cùng.

5.  `data()`

    `v.data()` trả về con trỏ tới phần tử đầu tiên trong vùng nhớ liên tục dùng để lưu trữ dữ liệu bên trong `v`.

#### Trình lặp (Iterator)

`vector` cung cấp các loại [trình lặp](./iterator.md) sau:

1.  `begin()/cbegin()`

    Trả về trình lặp trỏ đến phần tử đầu tiên, trong đó `*begin = front`.

2.  `end()/cend()`

    Trả về trình lặp trỏ đến vị trí đánh dấu cuối container, lưu ý là không có phần tử tại vị trí này.

3.  `rbegin()/crbegin()`

    Trả về trình lặp ngược trỏ đến phần tử đầu tiên của mảng đảo ngược, có thể hiểu là phần tử cuối cùng của container theo chiều xuôi.

4.  `rend()/crend()`

    Trả về trình lặp trỏ đến vị trí ngay sau phần tử cuối cùng của mảng đảo ngược, tương ứng với vị trí ngay trước phần tử đầu của container, không có phần tử.

Trong các trình lặp liệt kê ở trên, những trình lặp có chữ `c` là trình lặp chỉ đọc (const iterator), bạn không thể sửa đổi giá trị phần tử trong `vector` thông qua trình lặp chỉ đọc. Nếu bản thân một `vector` là chỉ đọc (`const`), thì trình lặp thông thường và trình lặp chỉ đọc của nó hoàn toàn tương đương. Trình lặp chỉ đọc được hỗ trợ từ C++11.

#### Độ dài và dung lượng

`vector` có các hàm liên quan đến độ dài và dung lượng container sau đây. Lưu ý, độ dài (`size`) của `vector` chỉ số lượng phần tử hợp lệ, còn dung lượng (`capacity`) chỉ độ dài bộ nhớ thực tế đã cấp phát; chi tiết liên quan vui lòng xem phần chi tiết cài đặt bên dưới.

**Liên quan đến độ dài**:

-   `empty()` trả về một giá trị `bool`, tức `v.begin() == v.end()`, `true` là rỗng, `false` là không rỗng.

-   `size()` trả về độ dài container (số lượng phần tử), tức `std::distance(v.begin(), v.end())`.

-   `resize(n)` thay đổi độ dài của `vector` thành `n`. Nếu `n` lớn hơn độ dài hiện tại, sẽ bổ sung thêm phần tử (nếu tham số có cung cấp giá trị bổ sung thì dùng giá trị đó, ngược lại dùng giá trị mặc định); nếu `n` nhỏ hơn độ dài hiện tại, giữ lại `n` phần tử đầu tiên và xóa các phần tử phía sau.

-   `max_size()` trả về độ dài tối đa có thể có của container.

    **Liên quan đến dung lượng**:

-   `reserve()` yêu cầu `vector` dự trữ trước một lượng không gian bộ nhớ nhất định, tránh việc cấp phát và sao chép bộ nhớ không cần thiết.

-   `capacity()` trả về dung lượng của container, tức `vector` hiện tại đã cấp phát không gian cho bao nhiêu phần tử.

-   `shrink_to_fit()` làm cho dung lượng của `vector` khớp với độ dài, giải phóng phần dung lượng chưa được sử dụng của `vector` đó.

### Thêm, xóa và sửa đổi phần tử

-   `clear()` xóa toàn bộ phần tử.
-   `insert()` hỗ trợ chèn phần tử tại một vị trí trình lặp nào đó, có thể chèn nhiều phần tử. **Độ phức tạp tuyến tính theo khoảng cách từ `pos` đến cuối, chứ không phải hằng số.**
-   `erase()` xóa một phần tử hoặc một đoạn phần tử theo trình lặp, trả về trình lặp của phần tử sau phần tử cuối cùng bị xóa. Độ phức tạp giống với `insert`.
-   `push_back()` chèn một phần tử vào cuối, độ phức tạp khấu hao là **hằng số**, trường hợp xấu nhất là độ phức tạp tuyến tính.
-   `pop_back()` xóa phần tử cuối cùng, độ phức tạp hằng số.
-   `swap()` hoán đổi với một container khác, thao tác này có **độ phức tạp hằng số** chứ không phải tuyến tính.

### Chi tiết cài đặt của `vector`

Bên dưới `vector` thực chất vẫn là một mảng có kích thước cố định; lý do nó có thể mở rộng dung lượng động là nhờ bổ sung thao tác xử lý tránh tràn số lượng. Trước hết cần lưu ý, số lượng phần tử (độ dài) $n$ trong `vector` và số lượng phần tử tối đa mà bộ nhớ đã cấp phát có thể chứa (dung lượng) $N$ là khác nhau, `vector` sẽ lưu trữ riêng hai đại lượng này. Khi thêm phần tử vào `vector`, nếu phát hiện $n>N$, container sẽ cấp phát một mảng mới có kích thước $2N$, sau đó sao chép dữ liệu cũ từ vị trí ban đầu sang mảng mới, rồi giải phóng vùng nhớ cũ. Mặc dù độ phức tạp tiệm cận của thao tác này là $O(n)$, nhưng có thể chứng minh độ phức tạp khấu hao của nó là $O(1)$. Trong khi đó, việc xóa phần tử ở cuối và truy cập phần tử vẫn giữ chi phí $O(1)$.
Do đó, chỉ cần ước lượng kích thước của `vector` hợp lý và tận dụng tốt `resize()` cùng `reserve()`, hiệu suất của `vector` sẽ không chênh lệch nhiều so với mảng kích thước cố định.

### `vector<bool>`

Thư viện chuẩn cung cấp một bản đặc biệt hóa (specialization) riêng của `vector` cho kiểu `bool`, mỗi "`bool`" chỉ chiếm 1 bit và hỗ trợ tăng trưởng động. Tuy nhiên, kiểu trả về của `operator[]` không phải là `bool&` mà là `vector<bool>::reference`. Vì vậy, cần thận trọng khi sử dụng `vector<bool>`, có thể cân nhắc dùng `deque<bool>` hoặc `vector<char>` để thay thế. Còn nếu bạn cần tiết kiệm không gian, hãy dùng trực tiếp [`bitset`](./bitset.md).

## `array` (C++11)

`std::array` là cấu trúc dữ liệu mảng **liền kề trong bộ nhớ** và **có độ dài cố định** do STL cung cấp. Bản chất của nó là lớp bao bọc trực tiếp cho mảng nguyên thủy.

### Tại sao nên dùng `array`

`array` thực chất là lớp bao bọc của STL cho mảng. So với `vector`, nó hy sinh tính năng mở rộng dung lượng động, nhưng đổi lại hiệu năng gần như tương đồng với mảng nguyên thủy (trong điều kiện bật tối ưu hóa toàn phần). Vì vậy, nếu có thể dùng các tính năng C++11, hầu như mọi nơi dùng mảng nguyên thủy kích thước cố định đều có thể thay trực tiếp bằng `array`, còn mảng cấp phát động có thể thay bằng `vector`.

### Hàm thành viên

#### Hàm thành viên được định nghĩa ngầm định

| Hàm         | Tác dụng                                                                       |
| ----------- | ------------------------------------------------------------------------------ |
| `operator=` | Ghi đè từng phần tử của `array` bằng các phần tử tương ứng từ một `array` khác |

#### Truy cập phần tử

| Hàm          | Tác dụng                                                        |
| ------------ | --------------------------------------------------------------- |
| `at`         | Truy cập phần tử chỉ định, đồng thời kiểm tra vượt quá giới hạn |
| `operator[]` | Truy cập phần tử chỉ định, **không** kiểm tra vượt quá giới hạn |
| `front`      | Truy cập phần tử đầu tiên                                       |
| `back`       | Truy cập phần tử cuối cùng                                      |
| `data`       | Trả về con trỏ trỏ tới phần tử đầu tiên của mảng trong bộ nhớ   |

`at` sẽ ném ra `std::out_of_range` nếu gặp trường hợp `pos >= size()`.

#### Dung lượng

| Hàm        | Tác dụng                                   |
| ---------- | ------------------------------------------ |
| `empty`    | Kiểm tra container có rỗng không           |
| `size`     | Trả về số lượng phần tử đang chứa          |
| `max_size` | Trả về số lượng phần tử tối đa có thể chứa |

Vì mỗi `array` đều là container có kích thước cố định, giá trị trả về của `size()` bằng giá trị trả về của `max_size()`.

### Thao tác

| Hàm    | Tác dụng                                 |
| ------ | ---------------------------------------- |
| `fill` | Điền đầy container bằng giá trị chỉ định |
| `swap` | Hoán đổi nội dung                        |

**Lưu ý, việc hoán đổi hai `array` có độ phức tạp $\Theta(\text{size})$, chứ không phải $O(1)$ như các container STL thông thường.**

### Hàm không phải thành viên

| Hàm               | Tác dụng                                              |
| ----------------- | ----------------------------------------------------- |
| `operator==` v.v. | So sánh các giá trị trong `array` theo thứ tự từ điển |
| `std::get`        | Truy cập một phần tử của `array`                      |
| `std::swap`       | Thuật toán `std::swap` được đặc biệt hóa              |

Dưới đây là một ví dụ sử dụng `array`:

```cpp
// 1. Tạo array rỗng, độ dài là 3; độ phức tạp hằng số
std::array<int, 3> v0;
// 2. Tạo array với các hằng số chỉ định; độ phức tạp hằng số
std::array<int, 3> v1{1, 2, 3};

v0.fill(1);  // Điền đầy mảng

// Truy cập mảng
for (int i = 0; i != v0.size(); ++i) cout << v0[i] << " ";
```

## `deque`

`std::deque` là cấu trúc dữ liệu [hàng đợi hai đầu](../../ds/queue.md#hàng-đợi-hai-đầu) do STL cung cấp. Nó cung cấp thao tác chèn và xóa với độ phức tạp tuyến tính, cùng với truy cập ngẫu nhiên trong độ phức tạp hằng số.

### Cách sử dụng `deque`

Dưới đây giới thiệu các cách dùng phổ biến, chi tiết [vui lòng xem tài liệu C++](https://zh.cppreference.com/w/cpp/container/deque). Các hàm trình lặp của `deque` giống với `vector`, do đó không giới thiệu chi tiết ở đây.

#### Hàm tạo (Constructor)

Tham khảo đoạn mã sau (giả sử bạn đã `using` các kiểu liên quan trong không gian tên `std`):

```cpp
// 1. Định nghĩa một hàng đợi hai đầu kiểu int rỗng v0
deque<int> v0;
// 2. Định nghĩa một hàng đợi hai đầu kiểu int v1, đặt kích thước ban đầu là 10;
// độ phức tạp tuyến tính
deque<int> v1(10);
// 3. Định nghĩa một hàng đợi hai đầu kiểu int v2, khởi tạo gồm 10 số 1; độ phức
// tạp tuyến tính
deque<int> v2(10, 1);
// 4. Sao chép hàng đợi hai đầu v1 đã có; độ phức tạp tuyến tính
deque<int> v3(v1);
// 5. Tạo một deque v4 là bản sao của v2, nội dung là từ v4[0] đến v4[2]; độ
// phức tạp tuyến tính
deque<int> v4(v2.begin(), v2.begin() + 3);
// 6. Di chuyển v2 sang deque v5 mới tạo mà không sao chép; độ phức tạp hằng số;
// cần C++11
deque<int> v5(std::move(v2));
```

#### Truy cập phần tử

Giống với `vector`, nhưng không thể truy cập trực tiếp bộ nhớ bên dưới. Tốc độ truy cập phần tử hiệu quả của nó có thể tham khảo ở phần chi tiết cài đặt.

-   `at()` trả về tham chiếu đến phần tử tại vị trí chỉ định trong container, có kiểm tra vượt quá giới hạn, **độ phức tạp hằng số**.
-   `operator[]` trả về tham chiếu đến phần tử tại vị trí chỉ định trong container. Không kiểm tra vượt quá giới hạn, **độ phức tạp hằng số**.
-   `front()` trả về tham chiếu đến phần tử đầu tiên.
-   `back()` trả về tham chiếu đến phần tử cuối cùng.

#### Trình lặp (Iterator)

Giống với `vector`.

#### Độ dài

Giống với `vector`, nhưng không có hàm `reserve()` và `capacity()` (vẫn có hàm `shrink_to_fit()`).

#### Thêm, xóa và sửa đổi phần tử

Giống với `vector`, và có thêm các hàm thêm phần tử vào đầu hàng đợi.

-   `clear()` xóa toàn bộ phần tử.
-   `insert()` hỗ trợ chèn phần tử tại một vị trí trình lặp nào đó, có thể chèn nhiều phần tử. **Độ phức tạp tuyến tính theo khoảng cách nhỏ hơn từ `pos` đến hai đầu.**
-   `erase()` xóa một phần tử hoặc một đoạn phần tử theo trình lặp, trả về trình lặp của phần tử sau phần tử cuối cùng bị xóa. Độ phức tạp giống với `insert`.
-   `push_front()` chèn một phần tử vào đầu, **độ phức tạp hằng số**.
-   `pop_front()` xóa phần tử ở đầu, **độ phức tạp hằng số**.
-   `push_back()` chèn một phần tử vào cuối, **độ phức tạp hằng số**.
-   `pop_back()` xóa phần tử ở cuối, **độ phức tạp hằng số**.
-   `swap()` hoán đổi với một container khác, thao tác này có **độ phức tạp hằng số** chứ không phải tuyến tính.

### Chi tiết cài đặt của `deque`

Cách cài đặt bên dưới thông thường của `deque` là nhiều vùng đệm (buffer) không liên tiếp nhau, trong khi bộ nhớ bên trong mỗi vùng đệm là liên tiếp. Mỗi vùng đệm cũng lưu con trỏ đầu và con trỏ cuối để đánh dấu khoảng dữ liệu hợp lệ. Khi một vùng đệm đầy, một vùng đệm mới sẽ được cấp phát ở phía trước hoặc phía sau nó để lưu thêm dữ liệu. Giải thích chi tiết hơn có thể tham khảo [Nguyên lý cài đặt deque trong "STL Source Code Analysis"](https://www.cnblogs.com/q1076452761/p/16903229.html).

## `list`

`std::list` là cấu trúc dữ liệu [danh sách liên kết đôi](../../ds/linked-list.md) do STL cung cấp. Nó cung cấp truy cập ngẫu nhiên với độ phức tạp tuyến tính, cùng với thao tác chèn và xóa trong độ phức tạp hằng số.

### Cách sử dụng `list`

Cách sử dụng `list` cơ bản giống với `deque`, nhưng độ phức tạp của thao tác thêm, xóa và truy cập là khác nhau. Chi tiết [vui lòng xem tài liệu C++](https://zh.cppreference.com/w/cpp/container/list). Các hàm liên quan đến trình lặp, độ dài, thêm, xóa và sửa đổi phần tử của `list` giống với `deque`, nên không giới thiệu chi tiết ở đây.

#### Truy cập phần tử

Do `list` được cài đặt bằng danh sách liên kết, nó không cung cấp giao diện truy cập ngẫu nhiên. Nếu cần truy cập các phần tử ở giữa, phải sử dụng trình lặp.

-   `front()` trả về tham chiếu đến phần tử đầu tiên.
-   `back()` trả về tham chiếu đến phần tử cuối cùng.

#### Thao tác

Kiểu `list` cũng cung cấp một số hàm thuật toán STL được cài đặt riêng cho đặc tính của nó. Do các thuật toán chuẩn này yêu cầu [trình lặp truy cập ngẫu nhiên](./iterator.md), `list` đã cung cấp bản cài đặt đặc biệt để thuận tiện sử dụng. Các thuật toán này gồm `splice()`, `remove()`, `sort()`, `unique()`, `merge()`, v.v.

## `forward_list` (C++11)

`std::forward_list` là cấu trúc dữ liệu [danh sách liên kết đơn](../../ds/linked-list.md) do STL cung cấp, giúp giảm chi phí không gian so với `std::list`.

### Cách sử dụng `forward_list`

Cách sử dụng `forward_list` gần như giống hệt `list`, nhưng trình lặp chỉ đi theo một chiều, do đó không giới thiệu chi tiết cách dùng cụ thể ở đây. Chi tiết [vui lòng xem tài liệu C++](https://zh.cppreference.com/w/cpp/container/forward_list).
